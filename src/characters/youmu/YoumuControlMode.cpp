#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/Collision.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/youmu/YoumuActions.hpp"
#include "battle/collision/OutcomeRandom.hpp"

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

    if (hand_count >= 1) {
        const short record_id = (&hand[0])->record_id;
        switch (record_id) {
        case YoumuStoryTennyoGaeshi + DifficultyEasy:
        case YoumuStoryTennyoGaeshi + DifficultyNormal:
        case YoumuStoryTennyoGaeshi + DifficultyHard:
        case YoumuStoryTennyoGaeshi + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = static_cast<unsigned int>(selector_random_roll(20));
                    policy_y = (static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                    policy_scale = 0.5f;
                    set_action(FighterStoryJump);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2) {
                if (attack_state.opponent->attack_state.health <= 0) {
                    control_phase = 1;
                    return;
                }
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(YoumuTennyoGaeshiPattern);
                    control_phase = 1;
                }
            }
            return;

        case YoumuStorySenSenSanka + DifficultyEasy:
        case YoumuStorySenSenSanka + DifficultyNormal:
        case YoumuStorySenSenSanka + DifficultyHard:
        case YoumuStorySenSenSanka + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 &&
                (current_action == FighterStoryIdle || current_action == FighterStand)) {
                set_action(YoumuSenSenSankaPattern);
                control_phase = 1;
            }
            return;

        case YoumuStorySoumokuJoubutsuZan + DifficultyEasy:
        case YoumuStorySoumokuJoubutsuZan + DifficultyNormal:
        case YoumuStorySoumokuJoubutsuZan + DifficultyHard:
        case YoumuStorySoumokuJoubutsuZan + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 && attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x = static_cast<unsigned int>(selector_random_roll(20));
                    policy_y = (static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                    policy_scale = 0.5f;
                    set_action(FighterStoryJump);
                    control_phase = 2;
                    return;
                }
            }
            if (control_phase == 2) {
                if (attack_state.opponent->attack_state.health <= 0) {
                    control_phase = 1;
                    return;
                }
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    if (static_cast<unsigned int>(selector_random_roll(100)) <= 50)
                        set_action(YoumuSoumokuJoubutsuZanPatternB);
                    else
                        set_action(YoumuSoumokuJoubutsuZanPatternA);
                    control_phase = 1;
                }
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

        case YoumuStoryRoukanMindsEye + DifficultyEasy:
        case YoumuStoryRoukanMindsEye + DifficultyNormal:
        case YoumuStoryRoukanMindsEye + DifficultyHard:
        case YoumuStoryRoukanMindsEye + DifficultyLunatic:
            if (control_phase == 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(FighterStorySpellDeclare);
                    control_phase = 1;
                    return;
                }
            }
            if (control_phase == 1 &&
                (current_action == FighterStoryIdle || current_action == FighterStand)) {
                control_phase = 2;
                set_action(YoumuRoukanMindsEyePattern);
            }
            return;
        }
    }
}
