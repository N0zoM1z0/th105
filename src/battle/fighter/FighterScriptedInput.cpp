#include "input/InputButtonIndex.hpp"
#include "battle/collision/Collision.hpp"
#include "characters/Character.hpp"
#include <deque>
#include "characters/FighterCommandBits.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"

namespace th105 {

// 0x00463E40: sample the player's input, or let the CPU policy choose it.
void Character::update_scripted_input_state()
{
    if (input_binding) {
        update_input();
        // From high to low: BC, AB, D, C, B, A edges, then the direction
        // nibble with horizontal input relative to facing.
        short sample = input_bc == 1;
        sample = (sample << 1) | (input_ab == 1);
        sample = (sample << 1) | (input_d == 1);
        sample = (sample << 1) | (input_c == 1);
        sample = (sample << 1) | (input_b == 1);
        sample = (sample << 1) | (input_a == 1);
        sample = (sample << 1) | (input_vertical > 0);
        sample = (sample << 1) | (input_vertical < 0);
        sample = (sample << 1) | (input_horizontal * facing > 0);
        sample = (sample << 1) | (input_horizontal * facing < 0);
        if (current_action >= FighterHitCancelOnlyFirst &&
            (input_a == 1 || input_b == 1 || input_c == 1 || input_d == 1 || input_ab == 1 ||
             input_bc == 1)) {
            previous_input.horizontal = input_horizontal;
            buffered_press_frames = 10;
            previous_input.vertical = input_vertical;
            previous_input.buttons[InputButtonA] = input_a == 1;
            previous_input.buttons[InputButtonB] = input_b == 1;
            previous_input.buttons[InputButtonC] = input_c == 1;
            previous_input.buttons[InputButtonD] = input_d == 1;
            previous_input.buttons[InputButtonAB] = input_ab == 1;
            previous_input.buttons[InputButtonBC] = input_bc == 1;
        } else if (current_action < FighterHitCancelOnlyFirst || buffered_press_frames <= 0) {
            previous_input.horizontal = 0;
            previous_input.vertical = 0;
            previous_input.buttons[InputButtonA] = 0;
            previous_input.buttons[InputButtonB] = 0;
            previous_input.buttons[InputButtonC] = 0;
            previous_input.buttons[InputButtonD] = 0;
            previous_input.buttons[InputButtonAB] = 0;
            previous_input.buttons[InputButtonBC] = 0;
            buffered_press_frames = 0;
        }
        if (buffered_press_frames != 0)
            --buffered_press_frames;
        input_history.push_back(sample);
        input_history.pop_front();
        build_command_flags();
        return;
    }
    switch (fighter_category) {
    case FighterCategoryStoryOpponent:
        update_control_mode();
        break;
    case FighterCategoryPracticeDummy:
        update_cpu_input();
        break;
    default:
        update_cpu_action_policy();
        break;
    }
    switch (g_battle_difficulty) {
    case DifficultyEasy:
        if (static_cast<unsigned>(selector_random_roll(100)) >= 90)
            return;
        break;
    case DifficultyNormal:
        if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
            return;
        break;
    case DifficultyHard:
        if (static_cast<unsigned>(selector_random_roll(100)) >= 25)
            return;
        break;
    default:
        return;
    }
    released_a = 0;
    input_a = 0;
    released_b = 0;
    input_b = 0;
    released_c = 0;
    input_c = 0;
    released_d = 0;
    input_d = 0;
    released_ab = 0;
    input_ab = 0;
    released_bc = 0;
    input_bc = 0;
    secondary_command_flags = 0;
}
}
