#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/EventEffectState.hpp"
#include "battle/EventEffectStateData.hpp"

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
    effect.initialize(battle_object_effect_blob_6c2db8, sizeof battle_object_effect_blob_6c2db8);

    running = 1;
    event_a = CreateEventA(0, FALSE, FALSE, 0);
    event_b = CreateEventA(0, FALSE, FALSE, 0);
    worker_a.start(battle_object_render_worker_proc_4678d0, this);
    worker_b.start(battle_object_manager_worker_proc_466cf0, this);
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

void BattleObjectManager::phase_466980()
{
    g_event_effect_state->render_background_effects();
    g_event_effect_state->dispatch_emitter_state(-2);
    for (std::list<BackgroundBase *>::iterator it = renderers.begin();
         it != renderers.end(); ++it)
        (*it)->slot_10();
    render_tail_4666a0();
}

void BattleObjectManager::phase_4669f0()
{
    for (std::list<BackgroundBase *>::iterator it = renderers.begin();
         it != renderers.end(); ++it)
        (*it)->slot_0c();
    g_event_effect_state->dispatch_emitter_state(-1);
}

void BattleObjectManager::phase_466a50()
{
    for (std::list<BackgroundBase *>::iterator it = renderers.begin();
         it != renderers.end(); ++it)
        (*it)->slot_08();
    g_event_effect_state->dispatch_emitter_state(1);
}

void BattleObjectManager::manager_worker_loop_466c70()
{
    while (running) {
        WaitForSingleObject(event_b, INFINITE);
        while (!owned.empty()) {
            delete owned.front();
            owned.pop_front();
        }
    }
}

void BattleObjectManager::render_worker_loop_4677b0()
{
    while (running) {
        WaitForSingleObject(event_a, INFINITE);
        while (!render_requests.empty()) {
            dispatch_request_467380(
                render_requests.front().kind_00,
                render_requests.front().value_04);
            render_requests.pop_front();
        }
    }
}

DWORD WINAPI battle_object_render_worker_proc_4678d0(void *argument)
{
    if (CoInitialize(0) >= 0) {
        static_cast<BattleObjectManager *>(argument)->render_worker_loop_4677b0();
        CoUninitialize();
    }
    return 0;
}

DWORD WINAPI battle_object_manager_worker_proc_466cf0(void *argument)
{
    if (CoInitialize(0) >= 0) {
        static_cast<BattleObjectManager *>(argument)->manager_worker_loop_466c70();
        CoUninitialize();
    }
    return 0;
}

} // namespace th105

namespace th105 {

void __cdecl update_background_pattern_660b30(int background_id);

void BattleObjectManager::update_background_runtime_466f40()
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
        update_background_pattern_660b30(16);
    } else {
        if (effect_level < 245)
            effect_level += 10;
        else
            effect_level = 255;
        update_background_pattern_660b30(g_event_effect_state->current_event_id);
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
        ->update_background_entries_469b70();

    if (!renderers.empty()) {
        if (renderers.size() > 1) {
            std::list<BackgroundBase *>::iterator it = renderers.begin();
            while (it != renderers.end()) {
                {
                    BackgroundBase *background = *it;
                    background->set_runtime_position(
                        background_x, background_y, background_z);
                }
                {
                    BackgroundBase *background = *it;
                    background->set_runtime_offset(
                        background_offset_x, background_offset_y);
                }
                (*it)->step_transition_4656a0();

                if ((*it)->transition_state == 3) {
                    owned.push_back(*it);
                    SetEvent(event_b);
                    it = renderers.erase(it);
                } else {
                    (*it)->slot_04();
                    ++it;
                }
            }
        } else {
            renderers.front()->set_runtime_position(
                background_x, background_y, background_z);
            renderers.front()->set_runtime_offset(
                background_offset_x, background_offset_y);
            renderers.front()->step_transition_4656a0();
            renderers.front()->slot_04();
        }
    }

    ++runtime_tick;
}

} // namespace th105
