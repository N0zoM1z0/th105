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

extern short g_weather_timer;

void CBattleManagerStory::update_presentation()
{
    g_weather_timer = 0;
    CBattleManagerBase::update_presentation();
}

int CBattleManagerStory::run_pipeline_and_transition()
{
    clear_fighter_input(this);
    if (!g_battle_phase_block->run_scenario_step())
        enter_battle_phase(BattlePhaseRoundIntro);
    run_fighter_action_phase();
    run_fighter_physics_phase();
    finish_frame();
    return BattleFrameContinue;
}

int CBattleManagerStory::run_reset_pipeline()
{
    if (info_manager->slide_progress != 0)
        --info_manager->slide_progress;
    update_battle_input();
    clear_fighter_attack_input(this);
    run_fighter_action_phase();
    resolve_fighter_body_collision();
    run_fighter_physics_phase();
    finish_frame();
    if (round_start_request != 0)
        enter_battle_phase(BattlePhaseFight);
    return BattleFrameContinue;
}

int CBattleManagerStory::run_120_frame_pipeline()
{
    unsigned full_rate_from_frame;
    switch (round_transition_code) {
    case StoryRoundTransitionFullRate:
        full_rate_from_frame = 0;
        break;
    case StoryRoundTransitionQuarterRate120:
        full_rate_from_frame = 120;
        break;
    case StoryRoundTransitionQuarterRate180:
        full_rate_from_frame = 180;
        break;
    }

    unsigned frame = frame_counter;
    // Slow only the battle pipeline; the frame clock still advances.
    if (frame >= full_rate_from_frame || (static_cast<unsigned char>(frame) & 3) == 0) {
        update_battle_input();
        if (round_transition_code == StoryRoundTransitionQuarterRate180 &&
            frame_counter > full_rate_from_frame)
            clear_fighter_input(this);

        unsigned char previous_defeat_state = fighters[0]->defeat_state;
        run_fighter_action_phase();
        if (previous_defeat_state != FighterDefeatNone &&
            fighters[0]->defeat_state == FighterDefeatNone)
            fighters[0]->attack_state.health = fighters[0]->attack_state.max_health;

        run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_fighter_physics_phase();
    }

    finish_frame();
    if ((fighters[1]->phase_ready & fighters[0]->phase_ready) != 0)
        enter_battle_phase(BattlePhaseFight);
    return BattleFrameContinue;
}

int CBattleManagerStory::run_180_frame_pipeline()
{
    unsigned frame = frame_counter;
    if (frame > 180 || (static_cast<unsigned char>(frame) & 3) == 0) {
        update_battle_input();
        if (frame_counter >= 180)
            clear_fighter_input(this);
        run_fighter_action_phase();
        run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_fighter_physics_phase();
    }

    finish_frame();
    if (frame_counter > 300) {
        if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
            if (fighters[0]->lost_match == 0) {
                BattlePhaseBlock *phase = g_battle_phase_block;
                if (phase->page_index < phase->page_count) {
                    // Both Story terminal gates are still open.
                } else {
                    return BattleFrameQuit;
                }
            } else {
                return BattleFrameQuit;
            }
        }
        if (static_cast<int>(get_game_mode()) == GAME_MODE_SPELL_PRACTICE)
            return BattleFrameQuit;
        enter_battle_phase(BattlePhaseResult);
    }
    return BattleFrameContinue;
}

int CBattleManagerStory::run_info_phase_pipeline()
{
    clear_fighter_input(this);

    if (info_manager->slide_progress < 30)
        ++info_manager->slide_progress;

    if (g_battle_phase_block->run_scenario_step() <= 0) {
        if (fighters[0]->lost_match != 0) {
            enter_battle_phase(BattlePhaseEndMenu);
            return BattleFrameContinue;
        }
        if (g_battle_phase_block->page_index >= g_battle_phase_block->page_count)
            return BattleFrameEnding;

        StoryEventWait event;
        while (get_async_scene_load_request() != 0)
            event.wait();
        prepare_match_roster();
    }

    run_fighter_action_phase();
    resolve_fighter_body_collision();
    run_fighter_physics_phase();
    finish_frame();
    return BattleFrameContinue;
}

} // namespace th105
