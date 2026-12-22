#include <stddef.h>
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);

} // namespace th105

void Komachi::update_control_mode()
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
        const short record_id = hand[0].record_id;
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
                    set_action(710);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == 700 || current_action == FighterStand) {
                    set_action(711);
                    control_phase = 3;
                    return;
                }
            }
            if (control_phase == 3) {
                if (attack_state.opponent->attack_state.health > 0 &&
                    (current_action == 700 || current_action == FighterStand)) {
                    face_opponent_and_flip_horizontal_velocity();
                if (facing == 1) {
                    if (position_x < 180.0f) {
                        set_action(705);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                } else {
                    if (position_x > 1100.0f) {
                        set_action(705);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                }
                }
                if ((current_action == 705 || current_action == 706) && control_delay <= 0) {
                    control_phase = 1;
                    set_action(700);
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
            if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == 700 || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = static_cast<float>(
                        10.0 - static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(20))));
                    policy_y = static_cast<float>(
                        static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                    policy_scale = 0.5f;
                    set_action(701);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == 700 || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(720);
                    control_phase = 1;
                }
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
                    set_action(730);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2) {
                if (attack_state.opponent->attack_state.health > 0 &&
                    (current_action == 700 || current_action == FighterStand)) {
                    face_opponent_and_flip_horizontal_velocity();
                if (static_cast<unsigned int>(selector_random_roll(100)) < 50) {
                    control_phase = 1;
                    set_action(732);
                } else if (facing == 1) {
                    if (position_x < 180.0f) {
                        set_action(705);
                        motion_x = 5.0f;
                        control_delay = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                } else if (position_x > 1100.0f) {
                    set_action(705);
                    motion_x = 5.0f;
                    control_delay = static_cast<short>(selector_random_roll(30) + 60);
                    return;
                } else {
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x = 4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y = -4.0f;
                        control_delay = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                }
                }
                if ((current_action == 705 || current_action == 706) && control_delay <= 0) {
                    control_phase = 1;
                    set_action(700);
                }
            }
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

        case 16:
        case 17:
        case 18:
        case 19:
            if (current_action != 750)
                secondary_command_flags = 750;
            return;
        }
    }
}
