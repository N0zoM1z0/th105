#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/FighterCommandBits.hpp"

using namespace th105;

// 0x0058C170: Yukari's own forward/back dash gate (actions 200 and 201).
// It hides Character::try_ground_dash for her
// input policy.
unsigned char Yukari::try_ground_dash(
    int window_value,
    int bypass_back_dash_window)
{
    int const first_flags = primary_command_flags;
    if ((((first_flags & COMMAND_DOUBLE_TAP_RIGHT) != 0 && facing == 1) ||
         ((first_flags & COMMAND_DOUBLE_TAP_LEFT) != 0 && facing == -1) ||
         (input_d > 0 && input_vertical == 0 &&
          input_horizontal * facing > 0)) &&
        current_action != FighterGroundDashForwardBrake &&
        window_value <= lookup_command_gate_value(FighterGroundDashForward)) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 &&
             attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FighterGroundDashForward);
            return 1;
        }
    }

    int const second_flags = primary_command_flags;
    if ((((second_flags & COMMAND_DOUBLE_TAP_LEFT) != 0 && facing == 1) ||
         ((second_flags & COMMAND_DOUBLE_TAP_RIGHT) != 0 && facing == -1) ||
         (input_d > 0 && input_vertical == 0 &&
          input_horizontal * facing < 0)) &&
        (window_value <= lookup_command_gate_value(FighterGroundDashBack) ||
         bypass_back_dash_window != 0)) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 &&
             attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FighterGroundDashBack);
            // The boundary sign equals facing at the wall behind Yukari.
            if (classify_fighter_x_boundary() == facing) {
                select_sequence(BACK_DASH_WALL_ENTRY);
            }
            return 1;
        }
    }
    return 0;
}
