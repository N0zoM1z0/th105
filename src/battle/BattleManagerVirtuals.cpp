#include "BattleManagerVirtuals.hpp"
#include "battle/info/InfoManager.hpp"

namespace th105 {

extern "C" void __cdecl play_bgm(const char *path);
void __fastcall run_post_update_callbacks_and_global_state(void *context);
unsigned __cdecl get_session_setup_option();

namespace {


} // namespace

void CBattleManager::advance_round_resolution()
{
    Character *first = fighters[0];
    if (first->defeated != 0) {
        Character *second = fighters[1];
        if (second->defeated != 0) {
            ++first->round_marks;
            ++fighters[1]->round_marks;
            transition_state_5b0() = 2;

            second = fighters[1];
            first = fighters[0];
            if (first->round_marks == second->round_marks) {
                second->round_marks = 1;
                fighters[0]->round_marks = 1;
                enter_battle_phase(3);
                return;
            }
            if (first->round_marks == 2)
                second->lost_match = 1;
            else
                first->lost_match = 1;
            enter_battle_phase(4);
            return;
        }

        ++second->round_marks;
        if (fighters[1]->round_marks == 2) {
            fighters[0]->lost_match = 1;
            transition_state_5b0() = 2;
            enter_battle_phase(4);
            return;
        }
        ++transition_state_5b0();
        enter_battle_phase(3);
        return;
    }

    if (fighters[1]->defeated != 0) {
        ++first->round_marks;
        if (fighters[0]->round_marks == 2) {
            fighters[1]->lost_match = 1;
            transition_state_5b0() = 2;
            enter_battle_phase(4);
            return;
        }
        ++transition_state_5b0();
        enter_battle_phase(3);
    }
}

int CBattleManager::constant_one()
{
    return 1;
}

void CBattleManager::on_fighter_defeated(Character *fighter)
{
    if (fighter->fighter_category != 3)
        fighter->defeated = 1;
}

void CBattleManager::render_battle()
{
    CBattleManagerBase::render_battle();
    if (battle_phase == 5 || battle_phase == 6)
        phase_object.render();
}

int CBattleManager::run_pipeline_and_transition()
{
    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_and_global_state(this);
    if (frame_counter > 60) {
        play_bgm(0);
        enter_battle_phase(1);
    }
    return 0;
}

int CBattleManager::run_reset_pipeline()
{
    update_battle_input();
    clear_fighter_attack_input(this);
    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_and_global_state(this);
    if (pending != 0)
        enter_battle_phase(2);
    return 0;
}

int CBattleManager::run_full_pipeline()
{
    update_battle_input();
    run_global_action_owned_phase_view();
    run_attack_projectile_collision_phase();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_and_global_state(this);
    advance_round_resolution();
    return 0;
}

int CBattleManager::run_120_frame_pipeline()
{
    unsigned frame = frame_counter;
    if (frame > 120 || (static_cast<unsigned char>(frame) & 3) == 0) {
        update_battle_input();
        if (frame_counter > 120)
            clear_fighter_attack_input(this);
        run_global_action_owned_phase_view();
        if (fighters[0]->phase_ready == 0 || fighters[1]->phase_ready == 0)
            run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_global_position_status_timer_phase_view();
    }
    run_post_update_callbacks_and_global_state(this);
    if (fighters[0]->phase_ready != 0 && fighters[1]->phase_ready != 0)
        enter_battle_phase(1);
    return 0;
}

int CBattleManager::run_180_frame_pipeline()
{
    unsigned frame = frame_counter;
    if (frame > 180 || (static_cast<unsigned char>(frame) & 3) == 0) {
        update_battle_input();
        if (frame_counter >= 180)
            clear_fighter_input(this);
        run_global_action_owned_phase_view();
        run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_global_position_status_timer_phase_view();
    }
    run_post_update_callbacks_and_global_state(this);
    if (frame_counter > 300) {
        unsigned option = get_session_setup_option();
        if (option == 2)
            return option;
        enter_battle_phase(5);
    }
    return 0;
}

int CBattleManager::run_info_phase_pipeline()
{
    update_battle_input();
    clear_fighter_input(this);
    if (g_info_manager->slide_progress < 30) {
        g_info_manager->slide_progress += 1;
    }
    if (phase_object.update() <= 0)
        enter_battle_phase(6);
    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_and_global_state(this);
    return 0;
}

} // namespace th105
