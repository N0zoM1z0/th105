#include "characters/FighterCommandBits.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
void Alice::update_control_mode()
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
    if (current_action <= FighterGuardOrRecoveryLast) {
        control_step = 0;
        cpu_combo_roll = 0;
    }
    if (hand_count < 1)
        return;
    switch (hand[0].record_id) {
    case AliceStorySuicideSquad + DifficultyEasy:
    case AliceStorySuicideSquad + DifficultyNormal:
    case AliceStorySuicideSquad + DifficultyHard:
    case AliceStorySuicideSquad + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(AliceSuicideSquadPatternA);
                    control_phase = 2;
                    return;
                }
            } else
                control_phase = 2;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = 10.0 - static_cast<float>(RANDOM_BELOW(20));
            policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
            policy_scale = 0.5f;
            set_action(FighterStoryJump);
            control_phase = 3;
            return;
        }
        if (control_phase == 3) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(AliceSuicideSquadPatternB);
                    control_phase = 4;
                    return;
                }
            } else
                control_phase = 2;
        }
        if (control_phase == 4 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = 10.0 - static_cast<float>(RANDOM_BELOW(20));
            policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
            policy_scale = 0.5f;
            set_action(FighterStoryJump);
            control_phase = 1;
            return;
        }
        return;
    case AliceStorySoldierOfCross + DifficultyEasy:
    case AliceStorySoldierOfCross + DifficultyNormal:
    case AliceStorySoldierOfCross + DifficultyHard:
    case AliceStorySoldierOfCross + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(AliceSoldierOfCrossPatternA);
                    control_phase = 2;
                    return;
                }
            } else
                control_phase = 1;
        }
        if (control_phase == 2) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(AliceSoldierOfCrossPatternB);
                    control_phase = 3;
                    return;
                }
            } else
                control_phase = 1;
        }
        if (control_phase == 3 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = 10.0 - static_cast<float>(RANDOM_BELOW(20));
            policy_y = static_cast<float>(RANDOM_BELOW(4)) + 10.0;
            policy_scale = 0.5f;
            set_action(FighterStoryJump);
            control_phase = 1;
            return;
        }
        return;
    case AliceStorySoullessFolkDance + DifficultyEasy:
    case AliceStorySoullessFolkDance + DifficultyNormal:
    case AliceStorySoullessFolkDance + DifficultyHard:
    case AliceStorySoullessFolkDance + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            control_phase = 2;
            set_action(AliceSoullessFolkDancePattern);
            return;
        }
        if (control_phase == 2 && IDLE_OR_STANDING) {
            control_step = selector_random_roll(3);
            if (control_step == 0) {
                policy_x = -static_cast<float>(RANDOM_BELOW(8)) - 10.0;
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_scale = 0.5f;
                set_action(FighterStoryJumpBack);
                control_phase = 3;
                return;
            }
            if (control_step == 1) {
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_scale = 0.5f;
                policy_x = static_cast<float>(RANDOM_BELOW(8)) + 10.0;
                set_action(FighterStoryJumpForward);
                control_phase = 3;
                return;
            }
            if (control_step == 2) {
                if (position_x <= 640.0f) {
                    facing = 1;
                    policy_x = static_cast<float>(RANDOM_BELOW(12)) + 8.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                } else {
                    facing = -1;
                    policy_x = static_cast<float>(RANDOM_BELOW(12)) + 8.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                }
                policy_scale = 0.5f;
                set_action(FighterStoryJumpForward);
                control_phase = 3;
                return;
            }
        }
        if (control_phase == 3 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            control_phase = 4;
            set_action(AliceSoullessFolkDancePattern);
            return;
        }
        if (control_phase == 4 && IDLE_OR_STANDING) {
            control_step = selector_random_roll(3);
            if (control_step == 0) {
                policy_x = -static_cast<float>(RANDOM_BELOW(8)) - 10.0;
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_scale = 0.5f;
                set_action(FighterStoryJumpBack);
                control_phase = 1;
                return;
            }
            if (control_step == 1) {
                policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                policy_scale = 0.5f;
                policy_x = static_cast<float>(RANDOM_BELOW(8)) + 10.0;
                set_action(FighterStoryJumpForward);
                control_phase = 1;
                return;
            }
            if (control_step == 2) {
                if (position_x <= 640.0f) {
                    facing = 1;
                    policy_x = static_cast<float>(RANDOM_BELOW(12)) + 8.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                } else {
                    facing = -1;
                    policy_x = static_cast<float>(RANDOM_BELOW(12)) + 8.0;
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 8.0;
                }
                policy_scale = 0.5f;
                set_action(FighterStoryJumpForward);
                control_phase = 1;
                return;
            }
        }
        return;
    case FighterStoryUnusedSpell4Record + DifficultyEasy:
    case FighterStoryUnusedSpell4Record + DifficultyNormal:
    case FighterStoryUnusedSpell4Record + DifficultyHard:
    case FighterStoryUnusedSpell4Record + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            control_phase = 2;
            set_action(FighterStoryUnusedSpell4Pattern);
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
    case FighterStoryUnusedSpell5Record + DifficultyEasy:
    case FighterStoryUnusedSpell5Record + DifficultyNormal:
    case FighterStoryUnusedSpell5Record + DifficultyHard:
    case FighterStoryUnusedSpell5Record + DifficultyLunatic:
        if (current_action != FighterStoryUnusedSpell5Pattern)
            secondary_command_flags = FighterStoryUnusedSpell5Pattern;
        return;
    }
}
