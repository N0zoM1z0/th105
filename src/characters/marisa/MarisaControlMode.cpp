#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/marisa/MarisaActions.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);

} // namespace th105

void Marisa::update_control_mode()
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

    if (hand_count < 1)
        return;

    const short record_id = (&hand[0])->record_id;
    switch (record_id) {
    case MarisaStoryPolarisUnique + DifficultyEasy: case MarisaStoryPolarisUnique + DifficultyNormal:
    case MarisaStoryPolarisUnique + DifficultyHard: case MarisaStoryPolarisUnique + DifficultyLunatic:
        {
        if (control_phase == 0) {
            if (current_action == FighterStoryIdle || current_action == FighterStand) {
                set_action(FighterStorySpellDeclare);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0 &&
            (current_action == FighterStoryIdle || current_action == FighterStand)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = -static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) - 10.0;
            policy_y = 12.0f;
            policy_scale = 0.5f;
            set_action(FighterStoryJump + 2);
            control_phase = 2;
            return;
        }
        if (control_phase == 2) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    set_action(MarisaPolarisUniquePatternA);
                    control_phase = 3;
                    if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                        control_phase = 4;
                    return;
                }
            } else {
                control_phase = 1;
            }
        }
        if (control_phase == 3 && attack_state.opponent->attack_state.health > 0 &&
            (current_action == FighterStoryIdle || current_action == FighterStand)) {
            if (position_x > 640.0f) facing = -1;
            else facing = 1;
            policy_x = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) + 10.0;
            policy_y = 12.5f;
            policy_scale = 0.4f;
            set_action(FighterStoryJump + 1);
            control_phase = 2;
            return;
        }
        if (control_phase == 4 && attack_state.opponent->attack_state.health > 0 &&
            (current_action == FighterStoryIdle || current_action == FighterStand)) {
            set_action(MarisaPolarisUniquePatternB);
            control_phase = 3;
        }
        return;
    }

    case MarisaStoryOrrerysUniverse + DifficultyEasy: case MarisaStoryOrrerysUniverse + DifficultyNormal:
    case MarisaStoryOrrerysUniverse + DifficultyHard: case MarisaStoryOrrerysUniverse + DifficultyLunatic:
        {
        if (control_phase == 0) {
            if (current_action == FighterStoryIdle || current_action == FighterStand) {
                set_action(FighterStorySpellDeclare);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && (current_action == FighterStoryIdle || current_action == FighterStand)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(MarisaOrrerysUniversePattern);
            control_phase = 2;
            return;
        }
        if (control_phase == 2 && current_action == MarisaOrrerysUniversePattern && sequence_index == 4) {
            control_phase = 3;
            return;
        }
        if (control_phase == 3 && current_action == MarisaOrrerysUniversePattern && sequence_index == 4 &&
            control_delay <= 0) {
            control_phase = static_cast<short>(
                static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(3))) + 4.0);
            select_sequence(control_phase + 1);
            if (control_phase == 4)
                control_delay = 80;
            if (control_phase == 5)
                control_delay = 150;
            if (control_phase == 6)
                control_delay = 240;
        }
        if (control_phase == 4 && current_action == MarisaOrrerysUniversePattern && sequence_index == 5 &&
            control_delay <= 0) {
            control_phase = 7;
            select_sequence(4);
            control_delay = 80;
        }
        if (control_phase == 5 && current_action == MarisaOrrerysUniversePattern && sequence_index == 6 &&
            control_delay <= 0) {
            control_phase = 7;
            select_sequence(4);
            control_delay = 80;
        }
        if (control_phase == 6 && current_action == MarisaOrrerysUniversePattern && sequence_index == 7 &&
            control_delay <= 0) {
            control_phase = 7;
            select_sequence(4);
            control_delay = 80;
        }
        if (control_phase == 7 && current_action == MarisaOrrerysUniversePattern && sequence_index == 4 &&
            control_delay <= 0) {
            control_phase = 3;
            select_sequence(2);
            control_delay = 30;
        }
        return;
    }

    case MarisaStoryFruitfulMasterSpark + DifficultyEasy: case MarisaStoryFruitfulMasterSpark + DifficultyNormal:
    case MarisaStoryFruitfulMasterSpark + DifficultyHard: case MarisaStoryFruitfulMasterSpark + DifficultyLunatic:
        {
        if (control_phase == 0) {
            if (current_action == FighterStoryIdle || current_action == FighterStand) {
                set_action(FighterStorySpellDeclare);
                control_phase = 1;
                return;
            }
        }
        if (control_phase == 1 && attack_state.opponent->attack_state.health > 0 &&
            (current_action == FighterStoryIdle || current_action == FighterStand)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x = -static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(10))) - 10.0;
            policy_y = 12.0f;
            policy_scale = 0.5f;
            set_action(FighterStoryJump + 2);
            control_phase = 2;
            return;
        }
        if (control_phase == 2) {
            if (attack_state.opponent->attack_state.health > 0) {
                if (current_action == FighterStoryIdle || current_action == FighterStand) {
                    face_opponent_and_flip_horizontal_velocity();
                    if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                        set_action(MarisaFruitfulMasterSparkPatternA);
                    else
                        set_action(MarisaFruitfulMasterSparkPatternB);
                    control_phase = 3;
                    return;
                }
            } else {
                control_phase = 1;
            }
        }
        if (control_phase == 3 && attack_state.opponent->attack_state.health > 0 &&
            (current_action == FighterStoryIdle || current_action == FighterStand)) {
            if (position_x > 640.0f) facing = -1;
            else facing = 1;
            policy_x = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(5))) + 5.0;
            policy_y = 12.5f;
            policy_scale = 0.4f;
            set_action(FighterStoryJump + 1);
            control_phase = 2;
            return;
        }
        if (control_phase == 4 && attack_state.opponent->attack_state.health > 0 &&
            (current_action == FighterStoryIdle || current_action == FighterStand)) {
            face_opponent_and_flip_horizontal_velocity();
            if (static_cast<unsigned int>(selector_random_roll(100)) < 50)
                set_action(MarisaFruitfulMasterSparkPatternA);
            else
                set_action(MarisaFruitfulMasterSparkPatternB);
            control_phase = 3;
        }
        return;
    }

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

    default:
        return;
    }
}
