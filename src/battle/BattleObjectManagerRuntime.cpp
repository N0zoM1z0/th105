#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/EventEffectState.hpp"
#include "battle/effects/EventEffectStateData.hpp"

#include <objbase.h>

namespace th105 {

BattleObjectManager::BattleObjectManager()
    : render_requests(),
      worker_a(),
      worker_b(),
      renderers(),
      owned(),
      effect()
{
    effect.initialize(battle_object_effect_blob, sizeof battle_object_effect_blob);

    running = 1;
    event_a = CreateEventA(0, FALSE, FALSE, 0);
    event_b = CreateEventA(0, FALSE, FALSE, 0);
    worker_a.start(battle_object_render_worker_proc, this);
    worker_b.start(battle_object_manager_worker_proc, this);
    worker_b.set_priority(-15);
}

BattleObjectManager::~BattleObjectManager()
{
    running = 0;
    SetEvent(event_a);
    SetEvent(event_b);
    worker_a.wait_for_exit();
    worker_b.wait_for_exit();
    CloseHandle(event_a);
    CloseHandle(event_b);

    while (owned.size() != 0) {
        delete owned.front();
        owned.pop_front();
    }
    while (!renderers.empty()) {
        delete renderers.front();
        renderers.pop_front();
    }
    effect.shutdown();
}

void BattleObjectManager::render_back_layer()
{
    g_event_effect_state->render_background_effects();
    g_event_effect_state->dispatch_emitter_state(-2);
    for (std::list<BackgroundBase *>::iterator it = renderers.begin();
         it != renderers.end(); ++it)
        (*it)->render_back();
    render_tail();
}

void BattleObjectManager::render_middle_layer()
{
    for (std::list<BackgroundBase *>::iterator it = renderers.begin();
         it != renderers.end(); ++it)
        (*it)->render_middle();
    g_event_effect_state->dispatch_emitter_state(-1);
}

void BattleObjectManager::render_front_layer()
{
    for (std::list<BackgroundBase *>::iterator it = renderers.begin();
         it != renderers.end(); ++it)
        (*it)->render_front();
    g_event_effect_state->dispatch_emitter_state(1);
}

void BattleObjectManager::manager_worker_loop()
{
    while (running) {
        WaitForSingleObject(event_b, INFINITE);
        while (!owned.empty()) {
            delete owned.front();
            owned.pop_front();
        }
    }
}

void BattleObjectManager::render_worker_loop()
{
    while (running) {
        WaitForSingleObject(event_a, INFINITE);
        while (!render_requests.empty()) {
            dispatch_request(
                render_requests.front().background_id,
                render_requests.front().fade_in_delta);
            render_requests.pop_front();
        }
    }
}

DWORD WINAPI battle_object_render_worker_proc(void *argument)
{
    if (CoInitialize(0) >= 0) {
        static_cast<BattleObjectManager *>(argument)->render_worker_loop();
        CoUninitialize();
    }
    return 0;
}

DWORD WINAPI battle_object_manager_worker_proc(void *argument)
{
    if (CoInitialize(0) >= 0) {
        static_cast<BattleObjectManager *>(argument)->manager_worker_loop();
        CoUninitialize();
    }
    return 0;
}

} // namespace th105

namespace th105 {

void __cdecl update_weather_emission(int event);

void BattleObjectManager::update_background_runtime()
{
    if (overlay_transparency_delta != 0) {
        int level = overlay_transparency + overlay_transparency_delta;
        if (level > 255)
            overlay_transparency = 255;
        else if (level < 60)
            overlay_transparency = 60;
        else
            overlay_transparency = static_cast<unsigned char>(level);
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
        background_red_adjustment = static_cast<float>(
            next < g_event_effect_state->target_background_red
                ? next
                : g_event_effect_state->target_background_red);
    } else if (background_red_adjustment > g_event_effect_state->target_background_red) {
        const double next = background_red_adjustment - 0.01f;
        background_red_adjustment = static_cast<float>(
            next > g_event_effect_state->target_background_red
                ? next
                : g_event_effect_state->target_background_red);
    }

    if (background_green_adjustment < g_event_effect_state->target_background_green) {
        const double next = background_green_adjustment + 0.01f;
        background_green_adjustment = static_cast<float>(
            next < g_event_effect_state->target_background_green
                ? next
                : g_event_effect_state->target_background_green);
    } else if (background_green_adjustment > g_event_effect_state->target_background_green) {
        const double next = background_green_adjustment - 0.01f;
        background_green_adjustment = static_cast<float>(
            next > g_event_effect_state->target_background_green
                ? next
                : g_event_effect_state->target_background_green);
    }

    if (background_blue_adjustment < g_event_effect_state->target_background_blue) {
        const double next = background_blue_adjustment + 0.01f;
        background_blue_adjustment = static_cast<float>(
            next < g_event_effect_state->target_background_blue
                ? next
                : g_event_effect_state->target_background_blue);
    } else if (background_blue_adjustment > g_event_effect_state->target_background_blue) {
        const double next = background_blue_adjustment - 0.01f;
        background_blue_adjustment = static_cast<float>(
            next > g_event_effect_state->target_background_blue
                ? next
                : g_event_effect_state->target_background_blue);
    }

    g_event_effect_state
        ->update_background_entries();

    if (!renderers.empty()) {
        if (renderers.size() > 1) {
            std::list<BackgroundBase *>::iterator it = renderers.begin();
            while (it != renderers.end()) {
                {
                    BackgroundBase *background = *it;
                    background->set_rgb_adjustment(
                        background_red_adjustment, background_green_adjustment,
                        background_blue_adjustment);
                }
                {
                    BackgroundBase *background = *it;
                    background->set_draw_offset(
                        background_offset_x, background_offset_y);
                }
                (*it)->step_transition();

                if ((*it)->fade_state == BackgroundBase::FADE_TRANSPARENT) {
                    owned.push_back(*it);
                    SetEvent(event_b);
                    it = renderers.erase(it);
                } else {
                    (*it)->update();
                    ++it;
                }
            }
        } else {
            renderers.front()->set_rgb_adjustment(
                background_red_adjustment, background_green_adjustment,
                background_blue_adjustment);
            renderers.front()->set_draw_offset(
                background_offset_x, background_offset_y);
            renderers.front()->step_transition();
            renderers.front()->update();
        }
    }

    ++runtime_tick;
}

} // namespace th105
