#include "characters/FighterCommandBits.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/sakuya/SakuyaActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
void Sakuya::update_control_mode()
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
    if (hand_count < 1)
        return;
    switch (hand[0].record_id) {
    case SakuyaStorySilverBound + DifficultyEasy:
    case SakuyaStorySilverBound + DifficultyNormal:
    case SakuyaStorySilverBound + DifficultyHard:
    case SakuyaStorySilverBound + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (RANDOM_BELOW(100) <= 50) {
                set_action(SakuyaSilverBoundPatternA);
                control_phase = 2;
                return;
            }
            set_action(SakuyaSilverBoundPatternB);
            policy_x = static_cast<float>(RANDOM_BELOW(6)) - 3.0;
            policy_y = static_cast<float>(RANDOM_BELOW(3)) + 12.0;
            control_phase = 2;
            policy_scale = 0.5f;
            return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            if (facing == 1) {
                if (position_x < 180.0f) {
                    set_action(FighterStoryWalkForward);
                    motion_x = 6.0f;
                    control_delay = selector_random_roll(60) + 60;
                    return;
                }
                if (RANDOM_BELOW(100) > 50) {
                    set_action(FighterStoryWalkForward);
                    motion_x = 6.0f;
                    control_delay = selector_random_roll(60) + 90;
                    return;
                } else {
                    set_action(FighterStoryWalkBackward);
                    motion_y = -6.0f;
                    control_delay = selector_random_roll(60) + 90;
                    return;
                }
            } else {
                if (position_x > 1100.0f) {
                    set_action(FighterStoryWalkForward);
                    motion_x = 6.0f;
                    control_delay = selector_random_roll(60) + 60;
                    return;
                }
                if (RANDOM_BELOW(100) > 50) {
                    set_action(FighterStoryWalkForward);
                    motion_x = 6.0f;
                    control_delay = selector_random_roll(60) + 90;
                    return;
                } else {
                    set_action(FighterStoryWalkBackward);
                    motion_y = -6.0f;
                    control_delay = selector_random_roll(60) + 90;
                    return;
                }
            }
        }

        if (current_action == FighterStoryWalkForward ||
            current_action == FighterStoryWalkBackward) {
            if (facing == 1 && position_x > 1220.0f && velocity_x > 0.0f)
                facing = -1;
            if (facing == -1 && position_x < 60.0 && velocity_x > 0.0f)
                facing = 1;
            if (control_delay <= 0) {
                control_phase = 1;
                set_action(FighterStoryIdle);
                return;
            }
        }
        return;
    case SakuyaStoryStopwatch + DifficultyEasy:
    case SakuyaStoryStopwatch + DifficultyNormal:
    case SakuyaStoryStopwatch + DifficultyHard:
    case SakuyaStoryStopwatch + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            set_action(SakuyaStopwatchPatternA);
            control_phase = 2;
            face_opponent_and_flip_horizontal_velocity();
            return;
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            set_action(SakuyaStopwatchPatternB);
            policy_x = static_cast<float>(RANDOM_BELOW(6)) - 3.0;
            policy_y = static_cast<float>(RANDOM_BELOW(3)) + 12.0;
            policy_scale = 0.5f;
            control_phase = 3;
            face_opponent_and_flip_horizontal_velocity();
            return;
        }
        if (control_phase == 3 && IDLE_OR_STANDING) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                control_delay = 10;
                control_phase = 4;
                break;
            case DifficultyHard:
                control_delay = 15;
                control_phase = 4;
                break;
            case DifficultyNormal:
                control_delay = 20;
                control_phase = 4;
                break;
            case DifficultyEasy:
                control_delay = 30;
                control_phase = 4;
                break;
            default:
                control_phase = 4;
                break;
            }
        }
        if (control_phase == 4 && control_delay <= 0 && IDLE_OR_STANDING) {
            set_action(SakuyaStopwatchPatternC);
            face_opponent_and_flip_horizontal_velocity();
            control_phase = 1;
        }
        return;
    case SakuyaStoryMyKnifeRecursion + DifficultyEasy:
    case SakuyaStoryMyKnifeRecursion + DifficultyNormal:
    case SakuyaStoryMyKnifeRecursion + DifficultyHard:
    case SakuyaStoryMyKnifeRecursion + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            set_action(SakuyaMyKnifeRecursionPattern);
            control_phase = 2;
            face_opponent_and_flip_horizontal_velocity();
            return;
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                control_delay = 10;
                break;
            case DifficultyHard:
                control_delay = 15;
                break;
            case DifficultyNormal:
                control_delay = 20;
                break;
            case DifficultyEasy:
                control_delay = 30;
                break;
            }
            control_phase = 3;
        }
        if (control_phase == 3 && control_delay <= 0 && IDLE_OR_STANDING) {
            set_action(SakuyaStopwatchPatternC);
            face_opponent_and_flip_horizontal_velocity();
            control_phase = 1;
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
    case SakuyaStorySilverAcute360 + DifficultyEasy:
    case SakuyaStorySilverAcute360 + DifficultyNormal:
    case SakuyaStorySilverAcute360 + DifficultyHard:
    case SakuyaStorySilverAcute360 + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            set_action(SakuyaSilverAcute360Pattern);
            control_phase = 2;
            face_opponent_and_flip_horizontal_velocity();
            return;
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                control_delay = 10;
                break;
            case DifficultyHard:
                control_delay = 15;
                break;
            case DifficultyNormal:
                control_delay = 20;
                break;
            case DifficultyEasy:
                control_delay = 30;
                break;
            }
            control_phase = 3;
        }
        if (control_phase == 3 && control_delay <= 0 && IDLE_OR_STANDING) {
            set_action(SakuyaStopwatchPatternC);
            face_opponent_and_flip_horizontal_velocity();
            control_phase = 1;
        }
        return;
    }
}
