#include "battle/BattleObjectManagerRuntime.hpp"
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
                render_requests.front().kind_00,
                render_requests.front().value_04);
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
    if (effect_level_delta != 0) {
        int level = effect_level + effect_level_delta;
        if (level > 255)
            effect_level = 255;
        else if (level < 60)
            effect_level = 60;
        else
            effect_level = static_cast<unsigned char>(level);
        effect_level_delta = 0;
        update_weather_emission(16);
    } else {
        if (effect_level < 245)
            effect_level += 10;
        else
            effect_level = 255;
        update_weather_emission(g_event_effect_state->current_event_id);
    }

    drift_e0 += 0.005f;
    drift_e8 += 0.005f;
    drift_e4 += 0.005f;
    drift_ec += 0.005f;

    if (background_x < g_event_effect_state->runtime_x) {
        const double next = background_x + 0.01f;
        background_x = static_cast<float>(
            next < g_event_effect_state->runtime_x
                ? next
                : g_event_effect_state->runtime_x);
    } else if (background_x > g_event_effect_state->runtime_x) {
        const double next = background_x - 0.01f;
        background_x = static_cast<float>(
            next > g_event_effect_state->runtime_x
                ? next
                : g_event_effect_state->runtime_x);
    }

    if (background_y < g_event_effect_state->runtime_y) {
        const double next = background_y + 0.01f;
        background_y = static_cast<float>(
            next < g_event_effect_state->runtime_y
                ? next
                : g_event_effect_state->runtime_y);
    } else if (background_y > g_event_effect_state->runtime_y) {
        const double next = background_y - 0.01f;
        background_y = static_cast<float>(
            next > g_event_effect_state->runtime_y
                ? next
                : g_event_effect_state->runtime_y);
    }

    if (background_z < g_event_effect_state->runtime_z) {
        const double next = background_z + 0.01f;
        background_z = static_cast<float>(
            next < g_event_effect_state->runtime_z
                ? next
                : g_event_effect_state->runtime_z);
    } else if (background_z > g_event_effect_state->runtime_z) {
        const double next = background_z - 0.01f;
        background_z = static_cast<float>(
            next > g_event_effect_state->runtime_z
                ? next
                : g_event_effect_state->runtime_z);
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
                        background_x, background_y, background_z);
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
                background_x, background_y, background_z);
            renderers.front()->set_draw_offset(
                background_offset_x, background_offset_y);
            renderers.front()->step_transition();
            renderers.front()->update();
        }
    }

    ++runtime_tick;
}

} // namespace th105
