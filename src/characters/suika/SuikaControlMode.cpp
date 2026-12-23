#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include <stdlib.h>
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
namespace th105 {

static __forceinline void publish_launch_motion(Suika &fighter, short phase)
{
    fighter.policy_scale = 0.5f;
    fighter.set_action(FighterStoryJump);
    fighter.control_phase = phase;
}

} // namespace th105

void Suika::update_control_mode()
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
    if (current_action > FighterLastBeforeHitReaction &&
        current_action < FighterStandingGuardFirst) {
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
    if (current_action >= FighterHitReactionFirst && current_action <= FighterHitReactionLast &&
        color_alpha != 255)
        color_alpha = 255;
    if (hand_count < 1)
        return;
    switch (hand[0].record_id) {
    case SuikaStoryOniDeepBreath + DifficultyEasy:
    case SuikaStoryOniDeepBreath + DifficultyNormal:
    case SuikaStoryOniDeepBreath + DifficultyHard:
    case SuikaStoryOniDeepBreath + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(SuikaOniDeepBreathPatternA);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x < 320.0f) {
                if (facing == 1) {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 5.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    publish_launch_motion(*this, 3);
                } else {
                    policy_x = -5.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    publish_launch_motion(*this, 3);
                }
            } else if (position_x > 960.0) {
                if (facing == 1) {
                    policy_x = -5.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    publish_launch_motion(*this, 3);
                } else {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 5.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                    publish_launch_motion(*this, 3);
                }
            } else {
                policy_x = 5.0 - static_cast<float>(RANDOM_BELOW(10));
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                publish_launch_motion(*this, 3);
                return;
            }
        }
        if (control_phase == 3 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(SuikaOniDeepBreathPatternB);
            control_phase = 4;
            return;
        }
        if (control_phase == 4 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x < 320.0f) {
                if (facing == 1) {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 5.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x = -5.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (position_x > 960.0) {
                if (facing == 1) {
                    policy_x = -5.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 5.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                policy_x = 5.0 - static_cast<float>(RANDOM_BELOW(10));
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    case SuikaStoryActiveJirei + DifficultyEasy:
    case SuikaStoryActiveJirei + DifficultyNormal:
    case SuikaStoryActiveJirei + DifficultyHard:
    case SuikaStoryActiveJirei + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(SuikaActiveJireiPattern);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x < 320.0f) {
                if (facing == 1) {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 10.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x = -10.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (position_x > 960.0) {
                if (facing == 1) {
                    policy_x = -10.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 10.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                policy_x = 10.0 - static_cast<float>(RANDOM_BELOW(20));
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    case SuikaStoryMissingPurplePower + DifficultyEasy:
    case SuikaStoryMissingPurplePower + DifficultyNormal:
    case SuikaStoryMissingPurplePower + DifficultyHard:
    case SuikaStoryMissingPurplePower + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(SuikaMissingPurplePowerPattern);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            current_action == SuikaMissingPurplePowerPattern && sequence_index == 1 &&
            control_delay <= 0) {
            face_opponent_and_flip_horizontal_velocity();
            if (RANDOM_BELOW(100) < 50) {
                select_sequence(2);
                control_phase = 3;
                control_delay = selector_random_roll(60) + 60;
                return;
            } else {
                select_sequence(3);
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
                control_phase = 4;
                return;
            }
        }
        if (control_phase == 3 && control_delay <= 0 && sequence_index == 2) {
            face_opponent_and_flip_horizontal_velocity();
            select_sequence(1);
            velocity_x = 0.0f;
            control_phase = 5;
            if (RANDOM_BELOW(100) <= 20) {
                select_sequence(3);
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
                control_phase = 4;
            }
            return;
        }
        if (control_phase == 4 && current_action == SuikaMissingPurplePowerPattern &&
            sequence_index == 1) {
            control_phase = 5;
            if (RANDOM_BELOW(100) < 20) {
                select_sequence(2);
                control_phase = 3;
                control_delay = selector_random_roll(60) + 60;
                return;
            }
        }
        if (control_phase == 5) {
            face_opponent_and_flip_horizontal_velocity();
            if (attack_state.opponent->position_y >= 200.0 &&
                abs(position_x - attack_state.opponent->position_x <= 350.0) &&
                RANDOM_BELOW(100) <= 80) {
                control_phase = 2;
                select_sequence(9);
                zero_velocity_acceleration();
                return;
            }
            control_phase = 2;
            select_sequence(7);
            zero_velocity_acceleration();
            return;
        }
        return;
    case SuikaStoryMouMouMeiMu + DifficultyEasy:
    case SuikaStoryMouMouMeiMu + DifficultyNormal:
    case SuikaStoryMouMouMeiMu + DifficultyHard:
    case SuikaStoryMouMouMeiMu + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            control_phase = 1;
            set_action(SuikaMouMouMeiMuPattern);
            return;
        }
        return;
    case StoryNoSpellFirst + DifficultyEasy:
    case StoryNoSpellFirst + DifficultyNormal:
    case StoryNoSpellFirst + DifficultyHard:
    case StoryNoSpellFirst + DifficultyLunatic:
    case StoryNoSpellSecond + DifficultyEasy:
    case StoryNoSpellSecond + DifficultyNormal:
    case StoryNoSpellSecond + DifficultyHard:
    case StoryNoSpellSecond + DifficultyLunatic:
        if (current_action == FighterStoryIdle)
            set_action(FighterStand);
        update_cpu_action_policy();
        return;
    case SuikaStoryMillionOni + DifficultyEasy:
    case SuikaStoryMillionOni + DifficultyNormal:
    case SuikaStoryMillionOni + DifficultyHard:
    case SuikaStoryMillionOni + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            break;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            control_phase = 2;
            set_action(SuikaMillionOniPattern);
            return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (position_x < 320.0f) {
                if (facing == 1) {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 3.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x = -3.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else if (position_x > 960.0) {
                if (facing == 1) {
                    policy_x = -3.0 - static_cast<float>(RANDOM_BELOW(5));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                } else {
                    policy_x = static_cast<float>(RANDOM_BELOW(5)) + 3.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
                    publish_launch_motion(*this, 1);
                    return;
                }
            } else {
                policy_x = 6.0 - static_cast<float>(RANDOM_BELOW(12));
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 12.0;
                publish_launch_motion(*this, 1);
                return;
            }
        }
        return;
    default:
        return;
    }
    control_phase = 1;
}
