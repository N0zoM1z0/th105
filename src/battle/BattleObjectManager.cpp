#include "battle/BattleObjectManager.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/EventEffectState.hpp"
#include "battle/effects/EventEffectStateData.hpp"

#include <objbase.h>
#include "battle/effects/WeatherEmission.hpp"

namespace th105 {

BattleObjectManager::BattleObjectManager()
    : background_load_requests(), background_load_thread(), background_release_thread(),
      active_backgrounds(), retired_backgrounds(), effect()
{
    effect.initialize(battle_object_effect_blob, sizeof battle_object_effect_blob);

    running = 1;
    background_load_event = CreateEventA(0, FALSE, FALSE, 0);
    background_release_event = CreateEventA(0, FALSE, FALSE, 0);
    background_load_thread.start(battle_background_load_worker_entry, this);
    background_release_thread.start(battle_background_release_worker_entry, this);
    background_release_thread.set_priority(THREAD_PRIORITY_IDLE);
}

BattleObjectManager::~BattleObjectManager()
{
    running = 0;
    SetEvent(background_load_event);
    SetEvent(background_release_event);
    background_load_thread.wait_for_exit();
    background_release_thread.wait_for_exit();
    CloseHandle(background_load_event);
    CloseHandle(background_release_event);

    while (retired_backgrounds.size() != 0) {
        delete retired_backgrounds.front();
        retired_backgrounds.pop_front();
    }
    while (!active_backgrounds.empty()) {
        delete active_backgrounds.front();
        active_backgrounds.pop_front();
    }
    effect.shutdown();
}

void BattleObjectManager::render_back_layer()
{
    g_event_effect_state->render_background_effects();
    g_event_effect_state->dispatch_emitter_state(-2);
    for (std::list<BackgroundBase *>::iterator it = active_backgrounds.begin();
         it != active_backgrounds.end(); ++it)
        (*it)->render_back();
    render_tail();
}

void BattleObjectManager::render_middle_layer()
{
    for (std::list<BackgroundBase *>::iterator it = active_backgrounds.begin();
         it != active_backgrounds.end(); ++it)
        (*it)->render_middle();
    g_event_effect_state->dispatch_emitter_state(-1);
}

void BattleObjectManager::render_front_layer()
{
    for (std::list<BackgroundBase *>::iterator it = active_backgrounds.begin();
         it != active_backgrounds.end(); ++it)
        (*it)->render_front();
    g_event_effect_state->dispatch_emitter_state(1);
}

void BattleObjectManager::background_release_worker_loop()
{
    while (running) {
        WaitForSingleObject(background_release_event, INFINITE);
        while (!retired_backgrounds.empty()) {
            delete retired_backgrounds.front();
            retired_backgrounds.pop_front();
        }
    }
}

void BattleObjectManager::background_load_worker_loop()
{
    while (running) {
        WaitForSingleObject(background_load_event, INFINITE);
        while (!background_load_requests.empty()) {
            dispatch_request(background_load_requests.front().background_id,
                             background_load_requests.front().fade_in_delta);
            background_load_requests.pop_front();
        }
    }
}

DWORD WINAPI battle_background_load_worker_entry(void *argument)
{
    if (CoInitialize(0) >= 0) {
        static_cast<BattleObjectManager *>(argument)->background_load_worker_loop();
        CoUninitialize();
    }
    return 0;
}

DWORD WINAPI battle_background_release_worker_entry(void *argument)
{
    if (CoInitialize(0) >= 0) {
        static_cast<BattleObjectManager *>(argument)->background_release_worker_loop();
        CoUninitialize();
    }
    return 0;
}

} // namespace th105

namespace th105 {

void BattleObjectManager::update_background_runtime()
{
    if (overlay_transparency_delta != 0) {
        int level = overlay_transparency + overlay_transparency_delta;
        if (level > 255)
            overlay_transparency = 255;
        else if (level < 60)
            overlay_transparency = 60;
        else
            overlay_transparency = level;
        overlay_transparency_delta = 0;
        update_weather_emission(WEATHER_NONE);
    } else {
        if (overlay_transparency < 245)
            overlay_transparency += 10;
        else
            overlay_transparency = 255;
        update_weather_emission(g_event_effect_state->current_event_id);
    }

    overlay_u0_scroll += 0.005f;
    overlay_v0_scroll += 0.005f;
    overlay_u1_scroll += 0.005f;
    overlay_v1_scroll += 0.005f;

    if (background_red_adjustment < g_event_effect_state->target_background_red) {
        const double next = background_red_adjustment + 0.01f;
        background_red_adjustment = next < g_event_effect_state->target_background_red
                                        ? next
                                        : g_event_effect_state->target_background_red;
    } else if (background_red_adjustment > g_event_effect_state->target_background_red) {
        const double next = background_red_adjustment - 0.01f;
        background_red_adjustment = next > g_event_effect_state->target_background_red
                                        ? next
                                        : g_event_effect_state->target_background_red;
    }

    if (background_green_adjustment < g_event_effect_state->target_background_green) {
        const double next = background_green_adjustment + 0.01f;
        background_green_adjustment = next < g_event_effect_state->target_background_green
                                          ? next
                                          : g_event_effect_state->target_background_green;
    } else if (background_green_adjustment > g_event_effect_state->target_background_green) {
        const double next = background_green_adjustment - 0.01f;
        background_green_adjustment = next > g_event_effect_state->target_background_green
                                          ? next
                                          : g_event_effect_state->target_background_green;
    }

    if (background_blue_adjustment < g_event_effect_state->target_background_blue) {
        const double next = background_blue_adjustment + 0.01f;
        background_blue_adjustment = next < g_event_effect_state->target_background_blue
                                         ? next
                                         : g_event_effect_state->target_background_blue;
    } else if (background_blue_adjustment > g_event_effect_state->target_background_blue) {
        const double next = background_blue_adjustment - 0.01f;
        background_blue_adjustment = next > g_event_effect_state->target_background_blue
                                         ? next
                                         : g_event_effect_state->target_background_blue;
    }

    g_event_effect_state->update_background_entries();

    if (!active_backgrounds.empty()) {
        if (active_backgrounds.size() > 1) {
            std::list<BackgroundBase *>::iterator it = active_backgrounds.begin();
            while (it != active_backgrounds.end()) {
                {
                    BackgroundBase *background = *it;
                    background->set_rgb_adjustment(background_red_adjustment,
                                                   background_green_adjustment,
                                                   background_blue_adjustment);
                }
                {
                    BackgroundBase *background = *it;
                    background->set_draw_offset(background_offset_x, background_offset_y);
                }
                (*it)->step_transition();

                if ((*it)->fade_state == BackgroundBase::FADE_TRANSPARENT) {
                    retired_backgrounds.push_back(*it);
                    SetEvent(background_release_event);
                    it = active_backgrounds.erase(it);
                } else {
                    (*it)->update();
                    ++it;
                }
            }
        } else {
            active_backgrounds.front()->set_rgb_adjustment(
                background_red_adjustment, background_green_adjustment, background_blue_adjustment);
            active_backgrounds.front()->set_draw_offset(background_offset_x, background_offset_y);
            active_backgrounds.front()->step_transition();
            active_backgrounds.front()->update();
        }
    }

    ++background_update_tick;
}

} // namespace th105
