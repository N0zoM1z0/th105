#include <stddef.h>
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/RosterFighters.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);

} // namespace th105

using namespace th105;

void Youmu::update_control_mode()
{
    --control_delay;

    primary_command_flags = 0;
    secondary_command_flags = 0;
    input_horizontal = 0;
    input_vertical = 0;
    input_a = 0;
    input_b = 0;
    input_c = 0;
    input_d = 0;
    input_ab = 0;
    input_bc = 0;

    if (current_action > FighterLastBeforeHitReaction && current_action < FighterStandingGuardFirst) {
        control_step = 0;
        control_phase = 0;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
    }
    if (current_action <= FighterGuardOrRecoveryEnd - 1) {
        control_step = 0;
        cpu_combo_roll = 0;
    }

    if (hand_count >= 1) {
        const short record_id = (&hand[0])->record_id;
        switch (record_id) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (control_phase == 0) {
            if (current_action == 700 || current_action == FighterStand) {
                set_action(770);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
            if (current_action == 700 || current_action == FighterStand) {
                face_opponent_and_flip_horizontal_velocity();
                policy_x = static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(20)));
                policy_y = static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                policy_scale = 0.5f;
                set_action(701);
                control_phase = 2;
                return;
            }
        }
        if (control_phase == 2) {
            if (attack_state.opponent->attack_state.health <= 0) {
                control_phase = 1;
                return;
            }
            if (current_action == 700 || current_action == FighterStand) {
                face_opponent_and_flip_horizontal_velocity();
                set_action(710);
                control_phase = 1;
            }
        }
        return;

    case 4:
    case 5:
    case 6:
    case 7:
        if (control_phase == 0) {
            if (current_action == 700 || current_action == FighterStand) {
                set_action(770);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && (current_action == 700 || current_action == FighterStand)) {
            set_action(720);
            control_phase = 1;
        }
        return;

    case 8:
    case 9:
    case 10:
    case 11:
        if (control_phase == 0) {
            if (current_action == 700 || current_action == FighterStand) {
                set_action(770);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
            if (current_action == 700 || current_action == FighterStand) {
                face_opponent_and_flip_horizontal_velocity();
                policy_x = static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(20)));
                policy_y = static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                policy_scale = 0.5f;
                set_action(701);
                control_phase = 2;
                return;
            }
        }
        if (control_phase == 2) {
            if (attack_state.opponent->attack_state.health <= 0) {
                control_phase = 1;
                return;
            }
            if (current_action == 700 || current_action == FighterStand) {
                face_opponent_and_flip_horizontal_velocity();
                if (static_cast<unsigned int>(selector_random_roll(100)) <= 50)
                    set_action(731);
                else
                    set_action(730);
                control_phase = 1;
            }
        }
        return;

    case 248:
    case 249:
    case 250:
    case 251:
    case 252:
    case 253:
    case 254:
    case 255:
        if (current_action == 700)
            set_action(FighterStand);
        update_cpu_action_policy();
        return;

    case 12:
    case 13:
    case 14:
    case 15:
        if (control_phase == 0) {
            if (current_action == 700 || current_action == FighterStand) {
                set_action(770);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && (current_action == 700 || current_action == FighterStand)) {
            control_phase = 2;
            set_action(740);
        }
        return;

        }
    }
}
