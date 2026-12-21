#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/FighterCommandBits.hpp"

using namespace th105;

// 0x0058C170: Yukari's own forward/back dash gate (actions 200 and 201).
// It hides Character::try_dispatch_mirrored_gate_actions_200_201 for her
// input policy.
unsigned char Yukari::try_dispatch_mirrored_gate_actions_200_201(
    int window_value,
    int action_201_override)
{
    int const first_flags = primary_command_flags;
    if ((((first_flags & COMMAND_DOUBLE_TAP_RIGHT) != 0 && facing == 1) ||
         ((first_flags & COMMAND_DOUBLE_TAP_LEFT) != 0 && facing == -1) ||
         (input_d > 0 && input_vertical == 0 &&
          input_horizontal * facing > 0)) &&
        current_action != 204 &&
        window_value <= lookup_command_gate_value(200)) {
        short const state = current_action;
        if ((state > 299 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < 300) {
            reset_input_history(this);
            set_action(200);
            return 1;
        }
    }

    int const second_flags = primary_command_flags;
    if ((((second_flags & COMMAND_DOUBLE_TAP_LEFT) != 0 && facing == 1) ||
         ((second_flags & COMMAND_DOUBLE_TAP_RIGHT) != 0 && facing == -1) ||
         (input_d > 0 && input_vertical == 0 &&
          input_horizontal * facing < 0)) &&
        (window_value <= lookup_command_gate_value(201) ||
         action_201_override != 0)) {
        short const state = current_action;
        if ((state > 299 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < 300) {
            reset_input_history(this);
            set_action(201);
            if (classify_fighter_x_boundary() == facing) {
                select_sequence(4);
            }
            return 1;
        }
    }
    return 0;
}
