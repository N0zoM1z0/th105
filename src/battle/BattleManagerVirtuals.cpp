#include "BattleManagerVirtuals.hpp"
#include "battle/GameMode.hpp"
#include "battle/info/InfoManager.hpp"

namespace th105 {

extern "C" void __cdecl play_bgm(const char *path);
unsigned __cdecl get_session_setup_option();

namespace {


} // namespace

void CBattleManager::advance_round_resolution()
{
    Character *first = fighters[0];
    if (first->defeat_state != FighterDefeatNone) {
        Character *second = fighters[1];
        if (second->defeat_state != FighterDefeatNone) {
            ++first->round_marks;
            ++fighters[1]->round_marks;
            round_intro_index = 2;

            second = fighters[1];
            first = fighters[0];
            if (first->round_marks == second->round_marks) {
                second->round_marks = 1;
                fighters[0]->round_marks = 1;
                enter_battle_phase(BattlePhaseKnockout);
                return;
            }
            if (first->round_marks == 2)
                second->lost_match = 1;
            else
                first->lost_match = 1;
            enter_battle_phase(BattlePhaseMatchEnd);
            return;
        }

        ++second->round_marks;
        if (fighters[1]->round_marks == 2) {
            fighters[0]->lost_match = 1;
            round_intro_index = 2;
            enter_battle_phase(BattlePhaseMatchEnd);
            return;
        }
        ++round_intro_index;
        enter_battle_phase(BattlePhaseKnockout);
        return;
    }

    if (fighters[1]->defeat_state != FighterDefeatNone) {
        ++first->round_marks;
        if (fighters[0]->round_marks == 2) {
            fighters[1]->lost_match = 1;
            round_intro_index = 2;
            enter_battle_phase(BattlePhaseMatchEnd);
            return;
        }
        ++round_intro_index;
        enter_battle_phase(BattlePhaseKnockout);
    }
}

int CBattleManager::constant_one()
{
    return 1;
}

void CBattleManager::on_fighter_defeated(Character *fighter)
{
    if (fighter->fighter_category != FighterCategoryPracticeDummy)
        fighter->defeat_state = FighterDefeatRegular;
}

void CBattleManager::render_battle()
{
    CBattleManagerBase::render_battle();
    if (battle_phase == BattlePhaseResult || battle_phase == BattlePhaseEndMenu)
        win_quote_scenario.render();
}

int CBattleManager::run_pipeline_and_transition()
{
    run_fighter_action_phase();
    resolve_fighter_body_collision();
    run_fighter_physics_phase();
    finish_frame();
    if (frame_counter > 60) {
        play_bgm(0);
        enter_battle_phase(BattlePhaseRoundIntro);
    }
    return BattleFrameContinue;
}

int CBattleManager::run_reset_pipeline()
{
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

int CBattleManager::run_full_pipeline()
{
    update_battle_input();
    run_fighter_action_phase();
    run_attack_projectile_collision_phase();
    resolve_fighter_body_collision();
    run_fighter_physics_phase();
    finish_frame();
    advance_round_resolution();
    return BattleFrameContinue;
}

int CBattleManager::run_120_frame_pipeline()
{
    unsigned frame = frame_counter;
    if (frame > 120 || (static_cast<unsigned char>(frame) & 3) == 0) {
        update_battle_input();
        if (frame_counter > 120)
            clear_fighter_attack_input(this);
        run_fighter_action_phase();
        if (fighters[0]->phase_ready == 0 || fighters[1]->phase_ready == 0)
            run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_fighter_physics_phase();
    }
    finish_frame();
    if (fighters[0]->phase_ready != 0 && fighters[1]->phase_ready != 0)
        enter_battle_phase(BattlePhaseRoundIntro);
    return BattleFrameContinue;
}

int CBattleManager::run_180_frame_pipeline()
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
        unsigned option = get_session_setup_option();
        if (option == SESSION_REPLAY_PLAYBACK)
            return option;
        enter_battle_phase(BattlePhaseResult);
    }
    return BattleFrameContinue;
}

int CBattleManager::run_info_phase_pipeline()
{
    update_battle_input();
    clear_fighter_input(this);
    if (g_info_manager->slide_progress < 30) {
        g_info_manager->slide_progress += 1;
    }
    if (win_quote_scenario.update() <= 0)
        enter_battle_phase(BattlePhaseEndMenu);
    run_fighter_action_phase();
    resolve_fighter_body_collision();
    run_fighter_physics_phase();
    finish_frame();
    return BattleFrameContinue;
}

} // namespace th105
