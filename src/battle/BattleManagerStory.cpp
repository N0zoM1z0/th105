#include "BattleManagerStory.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "BattleManagerBase.hpp"
#include "BattleController.hpp"
#include "GameMode.hpp"
#include "../ui/scene/SceneTransitionState.hpp"

namespace th105 {

extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *, int, int, const char *);
extern "C" __declspec(dllimport) unsigned __stdcall WaitForSingleObject(
    void *, unsigned);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

struct StoryEventWait {
    void *handle;
    unsigned wait_ms;

    StoryEventWait() : handle(CreateEventA(0, 0, 0, 0)), wait_ms(0x10) {}
    ~StoryEventWait() { CloseHandle(handle); }
    void wait() { WaitForSingleObject(handle, wait_ms); }
};

struct BattlePhaseStoryView {
    signed char current_594() const
    {
        return *reinterpret_cast<const signed char *>(
            reinterpret_cast<const unsigned char *>(this) + 0x594);
    }

    signed char limit_595() const
    {
        return *reinterpret_cast<const signed char *>(
            reinterpret_cast<const unsigned char *>(this) + 0x595);
    }
};

extern short g_weather_timer;

void CBattleManagerStory::update_presentation()
{
    g_weather_timer = 0;
    CBattleManagerBase::update_presentation();
}

int CBattleManagerStory::run_pipeline_and_transition()
{
    reset_fighter_fields_6b4_728_view();
    if (!g_battle_phase_block->run_scenario_step())
        enter_battle_phase(1);
    run_global_action_owned_phase_view();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    return 0;
}

int CBattleManagerStory::run_reset_pipeline()
{
    if (info_manager->slide_progress != 0)
        --info_manager->slide_progress;
    update_battle_input();
    reset_fighter_fields_6bc_728_view();
    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    if (pending != 0)
        enter_battle_phase(2);
    return 0;
}

int CBattleManagerStory::run_120_frame_pipeline()
{
    unsigned threshold;
    switch (mode_90) {
    case 0:
        threshold = 0;
        break;
    case 1:
        threshold = 120;
        break;
    case 2:
        threshold = 180;
        break;
    }

    unsigned frame = frame_counter;
    if (frame >= threshold || (static_cast<unsigned char>(frame) & 3) == 0) {
        update_battle_input();
        if (mode_90 == 2 && frame_counter > threshold)
            reset_fighter_fields_6b4_728_view();

        unsigned char was_pending = fighters[0]->terminal_pending;
        run_global_action_owned_phase_view();
        if (was_pending != 0 && fighters[0]->terminal_pending == 0)
            fighters[0]->attack_state.health = fighters[0]->attack_state.max_health;

        reinterpret_cast<CollisionContext *>(this)->run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_global_position_status_timer_phase_view();
    }

    run_post_update_callbacks_view();
    if ((fighters[1]->byte_4ec & fighters[0]->byte_4ec) != 0)
        enter_battle_phase(2);
    return 0;
}

int CBattleManagerStory::run_180_frame_pipeline()
{
    unsigned frame = frame_counter;
    if (frame > 180 || (static_cast<unsigned char>(frame) & 3) == 0) {
        update_battle_input();
        if (frame_counter >= 180)
            reset_fighter_fields_6b4_728_view();
        run_global_action_owned_phase_view();
        reinterpret_cast<CollisionContext *>(this)->run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_global_position_status_timer_phase_view();
    }

    run_post_update_callbacks_view();
    if (frame_counter > 300) {
        if (get_session_setup_option() == 2) {
            if (fighters[0]->terminal_finalize == 0) {
                BattlePhaseStoryView *phase =
                    reinterpret_cast<BattlePhaseStoryView *>(g_battle_phase_block);
                if (phase->current_594() < phase->limit_595()) {
                    // Both Story terminal gates are still open.
                } else {
                    return 2;
                }
            } else {
                return 2;
            }
        }
        if (static_cast<int>(get_game_mode()) == 7)
            return 2;
        enter_battle_phase(5);
    }
    return 0;
}

int CBattleManagerStory::run_info_phase_pipeline()
{
    reset_fighter_fields_6b4_728_view();

    if (info_manager->slide_progress < 30)
        ++info_manager->slide_progress;

    if (g_battle_phase_block->run_scenario_step() <= 0) {
        if (fighters[0]->terminal_finalize != 0) {
            enter_battle_phase(6);
            return 0;
        }
        if (reinterpret_cast<BattlePhaseStoryView *>(g_battle_phase_block)
                ->current_594() >=
            reinterpret_cast<BattlePhaseStoryView *>(g_battle_phase_block)
                ->limit_595())
            return 3;

        StoryEventWait event;
        while (get_async_scene_load_request() != 0)
            event.wait();
        prepare_match_roster();
    }

    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    return 0;
}

} // namespace th105
