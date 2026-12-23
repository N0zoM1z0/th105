#include "characters/FighterCommandBits.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/reimu/ReimuActions.hpp"
#include "characters/CpuPolicyMacros.hpp"

using namespace th105;
void Reimu::update_control_mode()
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
    case ReimuStoryYakuyokeKigan + DifficultyEasy:
    case ReimuStoryYakuyokeKigan + DifficultyNormal:
    case ReimuStoryYakuyokeKigan + DifficultyHard:
    case ReimuStoryYakuyokeKigan + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = static_cast<float>(RANDOM_BELOW(6)) + 3.0;
            policy_y = static_cast<float>(RANDOM_BELOW(3)) + 10.0;
            policy_scale = 0.2f;
            set_action(FighterStoryJump);
            control_phase = 2;
            return;
        }
        if (control_phase == 2) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = 5.0 - static_cast<float>(RANDOM_BELOW(10));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 13.0;
                    policy_scale = 0.5f;
                    set_action(ReimuYakuyokeKiganPatternA);
                    control_phase = 3;
                    return;
                }
            } else
                control_phase = 1;
        }
        if (control_phase == 3) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = 10.0 - static_cast<float>(RANDOM_BELOW(20));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 13.0;
                    policy_scale = 0.5f;
                    set_action(ReimuYakuyokeKiganPatternA);
                    control_phase = 4;
                    return;
                }
            } else
                control_phase = 1;
        }
        if (control_phase == 4) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (IDLE_OR_STANDING) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = 2.0 - static_cast<float>(RANDOM_BELOW(4));
                    policy_y = static_cast<float>(RANDOM_BELOW(4)) + 22.0;
                    policy_scale = 0.5f;
                    set_action(ReimuYakuyokeKiganPatternB);
                    control_phase = 1;
                }
            } else
                control_phase = 1;
        }
        return;
    case ReimuStoryOdoruOnmyouDama + DifficultyEasy:
    case ReimuStoryOdoruOnmyouDama + DifficultyNormal:
    case ReimuStoryOdoruOnmyouDama + DifficultyHard:
    case ReimuStoryOdoruOnmyouDama + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(ReimuOdoruOnmyouDamaPattern);
            control_phase = 1;
        }
        return;
    case ReimuStoryNijuuDaiKekkai + DifficultyEasy:
    case ReimuStoryNijuuDaiKekkai + DifficultyNormal:
    case ReimuStoryNijuuDaiKekkai + DifficultyHard:
    case ReimuStoryNijuuDaiKekkai + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1) {
            facing = -1;
            if (IDLE_OR_STANDING) {
                control_phase = 1;
                set_action(CAST_STORY_BOUNDARY_PATTERN);
            }
        }
        return;
    case ReimuStoryShinreiHouju + DifficultyEasy:
    case ReimuStoryShinreiHouju + DifficultyNormal:
    case ReimuStoryShinreiHouju + DifficultyHard:
    case ReimuStoryShinreiHouju + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(FighterStorySpellDeclare);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            control_phase = 2;
            set_action(ReimuShinreiHoujuPattern);
            return;
        }
        if (control_phase == 2 && attack_state.opponent->attack_state.health > 0 &&
            IDLE_OR_STANDING) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = ((attack_state.opponent->position_x - position_x) / 56.0) * facing;
            policy_y = 14.0f;
            policy_scale = 0.5f;
            set_action(FighterStoryJump);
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
    case ReimuStoryKyoukaiMiko + DifficultyEasy:
    case ReimuStoryKyoukaiMiko + DifficultyNormal:
    case ReimuStoryKyoukaiMiko + DifficultyHard:
    case ReimuStoryKyoukaiMiko + DifficultyLunatic:
        if (control_phase == 0 && IDLE_OR_STANDING) {
            set_action(ReimuKyoukaiMikoPattern);
            control_phase = 1;
            return;
        }
        if (control_phase == 1 && IDLE_OR_STANDING) {
            set_action(ReimuKyoukaiMikoPattern);
            return;
        }
        return;
    }
}
