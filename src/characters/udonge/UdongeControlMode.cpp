#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/udonge/UdongeActions.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

} // namespace th105

void Udonge::update_control_mode()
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
        int record_id = (&hand[0])->record_id;
        if (record_id <= UdongeStoryParallelCross + DifficultyLunatic) {
            if (record_id < UdongeStoryParallelCross) {
                switch (record_id) {
                case UdongeStoryObsessioner + DifficultyEasy: case UdongeStoryObsessioner + DifficultyNormal:
                case UdongeStoryObsessioner + DifficultyHard: case UdongeStoryObsessioner + DifficultyLunatic:
                    if (control_phase == 0 &&
                        (current_action == FighterStoryIdle || current_action == FighterStand)) {
                        set_action(FighterStorySpellDeclare);
                        control_phase = 1;
                        return;
                    }
                    if (control_phase == 1) {
                        if (attack_state.opponent->attack_state.health > 0) {
                            if (current_action == FighterStoryIdle || current_action == FighterStand) {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action(UdongeObsessionerPattern);
                                control_phase = 2;
                                return;
                            }
                        } else {
                            control_phase = 1;
                        }
                    }
                    if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
                        (current_action == FighterStoryIdle || current_action == FighterStand)) {
                        face_opponent_and_flip_horizontal_velocity();
                        policy_x = static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(15)));
                        policy_y = static_cast<float>(
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(4))) + 8.0);
                        policy_scale = 0.30000001192092896f;
                        set_action(FighterStoryJump);
                        control_phase = 1;
                    }
                    return;

                case UdongeStoryBluffBarrage + DifficultyEasy: case UdongeStoryBluffBarrage + DifficultyNormal:
                case UdongeStoryBluffBarrage + DifficultyHard: case UdongeStoryBluffBarrage + DifficultyLunatic:
                    {
                    if (control_phase == 0) {
                        if (current_action == FighterStoryIdle || current_action == FighterStand) {
                            set_action(FighterStorySpellDeclare);
                            control_phase = 1;
                            control_step = 0;
                            return;
                        }
                    }

                    if (control_phase >= 1 && current_action != FighterStorySpellDeclare) {
                        ++control_step;
                        if ((control_step % 3) == 0) {
                            const float phase = static_cast<float>(
                                static_cast<unsigned int>(selector_random_roll(360)));
                            const float radius = static_cast<float>(
                                static_cast<float>(static_cast<unsigned int>(selector_random_roll(200))) + 100.0);
                            float params[3];
                            params[0] = static_cast<float>(
                                static_cast<unsigned int>(selector_random_roll(360)));
                            params[1] = static_cast<float>(
                                static_cast<float>(static_cast<unsigned int>(selector_random_roll(8))) + 5.0);
                            params[2] = 4.0f;
                            spawn_owned_object_via_manager(
                                UdongeStoryObjectBluffBarrage,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(phase) * radius +
                                    attack_state.opponent->position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(phase) * radius +
                                    attack_state.opponent->position_y + 100.0f),
                                static_cast<unsigned char>(facing), 1,
                                params, 3);
                            dispatch_character_wave_handle(2);
                        }
                    }

                    if (control_phase == 1) {
                        if (current_action == FighterStoryIdle || current_action == FighterStand) {
                            if (static_cast<unsigned int>(selector_random_roll(100)) < 50u) {
                                face_opponent_and_flip_horizontal_velocity();
                                policy_x = static_cast<float>(
                                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) + 5.0);
                                policy_y = static_cast<float>(
                                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(4))) + 12.0);
                                policy_scale = 0.30000001192092896f;
                                set_action(FighterStoryJump);
                                control_phase = 3;
                                return;
                            }
                            if (facing == 1) {
                                if (position_x < 180.0f) {
                                    set_action(FighterStoryWalkForward);
                                    motion_x = 6.0f;
                                    control_delay = static_cast<short>(selector_random_roll(30) + 60);
                                    return;
                                }
                                if (static_cast<unsigned int>(selector_random_roll(100)) > 50u) {
                                    set_action(FighterStoryWalkForward);
                                    motion_x = 5.0f;
                                    control_delay = static_cast<short>(selector_random_roll(30) + 60);
                                    return;
                                }
                                set_action(FighterStoryWalkBackward);
                                motion_y = -5.0f;
                                control_delay = static_cast<short>(selector_random_roll(30) + 60);
                                return;
                            }
                            if (position_x > 1100.0f) {
                                set_action(FighterStoryWalkForward);
                                motion_x = 5.0f;
                                control_delay = static_cast<short>(selector_random_roll(30) + 60);
                                return;
                            }
                            if (static_cast<unsigned int>(selector_random_roll(100)) <= 50u) {
                                set_action(FighterStoryWalkBackward);
                                motion_y = -6.0f;
                            } else {
                                set_action(FighterStoryWalkForward);
                                motion_x = 6.0f;
                            }
                            control_delay = static_cast<short>(selector_random_roll(30) + 60);
                            return;
                        }
                        if ((current_action == FighterStoryWalkForward || current_action == FighterStoryWalkBackward) &&
                            control_delay <= 0) {
                            set_action(FighterStoryIdle);
                            control_phase = 3;
                            return;
                        }
                    }

                    if (control_phase == 3) {
                        if (attack_state.opponent->attack_state.health <= 0) {
                            control_phase = 1;
                            return;
                        }
                        if (current_action == FighterStoryIdle || current_action == FighterStand) {
                            face_opponent_and_flip_horizontal_velocity();
                            if (static_cast<unsigned int>(selector_random_roll(100)) <= 60u)
                                set_action(UdongeBluffBarragePatternA);
                            else
                                set_action(UdongeBluffBarragePatternB);
                            control_phase = 1;
                        }
                    }
                    return;
                }

                default:
                    return;
                }
            } else {
                    if (control_phase == 0 &&
                        (current_action == FighterStoryIdle || current_action == FighterStand)) {
                        set_action(FighterStorySpellDeclare);
                        control_phase = 1;
                        return;
                    }
                    if (control_phase == 1) {
                        if (attack_state.opponent->attack_state.health > 0) {
                            if (current_action == FighterStoryIdle || current_action == FighterStand) {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action(UdongeParallelCrossPattern);
                                control_phase = 2;
                                return;
                            }
                        } else {
                            control_phase = 1;
                        }
                    }
                    if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
                        control_delay <= 0 &&
                        (current_action == FighterStoryIdle || current_action == FighterStand)) {
                        face_opponent_and_flip_horizontal_velocity();
                        policy_x = static_cast<float>(
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) + 10.0);
                        policy_y = static_cast<float>(
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(4))) + 8.0);
                        policy_scale = 0.5f;
                        set_action(FighterStoryJump + 1);
                        control_phase = 1;
                    }
                    return;
            }
        } else {
                record_id -= 248;
                if (static_cast<unsigned int>(record_id) <= 7u) {
                    if (current_action == FighterStoryIdle)
                        set_action(FighterStand);
                    update_cpu_action_policy();
                }
                return;
        }
    }
}
