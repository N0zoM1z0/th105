#include "battle/animation/PatResourceContracts.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/CharacterEx.hpp"

#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"

namespace th105 {

unsigned char Character::try_high_jump_from_direction()
{
    if (input_vertical < 0) {
        int const product =
            input_horizontal * facing;
        if (product > 0) {
            reset_input_history(this);
            set_action(FighterHighJumpForward);
            return 1;
        }
        if (product < 0) {
            reset_input_history(this);
            set_action(FighterHighJumpBack);
            return 1;
        }
        if (input_horizontal == 0) {
            reset_input_history(this);
            set_action(FighterHighJumpNeutral);
            return 1;
        }
    }
    return 0;
}

unsigned char CharacterEx::try_ground_border_escape()
{
    if ((primary_command_flags & COMMAND_DOUBLE_D) == 0 ||
        opponent_in_spell_action != 0 ||
        current_action < FighterGuardOrRecoveryFirst || current_action > FighterGroundGuardLast ||
        (max_spirit < SpiritPerOrb && weather != WEATHER_SUNNY)) {
        return 0;
    }

    if (input_vertical > 0) {
        int const horizontal = input_horizontal;
        int const relative_horizontal =
            facing * horizontal;
        if (relative_horizontal <= 0) {
            if (relative_horizontal < 0) {
                reset_input_history(this);
                set_action(FighterBorderEscapeJumpBack);
                if (weather != WEATHER_SUNNY) {
                    crush_spirit_orbs(1);
                    return 1;
                }
                goto escape_started;
            }
            if (horizontal != 0) {
                return 0;
            }
        }
        reset_input_history(this);
        // Down-forward and straight down both choose the vertical jump.
        set_action(FighterBorderEscapeJump);
        if (weather != WEATHER_SUNNY) {
            crush_spirit_orbs(1);
        }
escape_started:
        return 1;
    }

    if (facing * input_horizontal > 0) {
        reset_input_history(this);
        set_action(FighterGroundBorderEscapeForward);
    } else {
        reset_input_history(this);
        set_action(FighterGroundBorderEscapeBack);
    }

    if (weather != WEATHER_SUNNY) {
        crush_spirit_orbs(1);
    }
    return 1;
}

unsigned char CharacterEx::try_air_border_escape()
{
    if ((primary_command_flags & COMMAND_DOUBLE_D) != 0 &&
        opponent_in_spell_action == 0 &&
        current_action == FighterAirGuard &&
        (max_spirit >= SpiritPerOrb || weather == WEATHER_SUNNY)) {
        int const relative_horizontal =
            facing * input_horizontal;
        if (relative_horizontal > 0) {
            reset_input_history(this);
            set_action(FighterAirBorderEscapeForward);
            if (weather != WEATHER_SUNNY) {
                crush_spirit_orbs(1);
            }
            return 1;
        }

        reset_input_history(this);
        set_action(FighterAirBorderEscapeBack);
        if (weather != WEATHER_SUNNY) {
            crush_spirit_orbs(1);
        }
        return 1;
    }
    return 0;
}

void Character::dispatch_spell_card_action(
    int action_id,
    int window_value)
{
    if (window_value >= ComboCancelWindowThreshold) {
        combo_modifiers |= ComboSpellCardCancel;
    }
    set_action(action_id);
    reset_input_history(this);
    rotation_z = 0.0f;
}

short Character::lookup_command_gate_value(short command_key)
{
    int const signed_command_key = command_key;
    return attack_state.action_tree->find(signed_command_key)->second->command_gate_or_clash_value;
}

unsigned char Character::try_high_jump_cancel(
    int window_value,
    int bypass_window_gate)
{
    if (((primary_command_flags & COMMAND_HIGH_JUMP_NEUTRAL) != 0 ||
         (input_d > 0 &&
          input_vertical < 0 && input_horizontal == 0) ||
         (input_vertical < 0 && input_horizontal == 0 && window_value >= 40)) &&
        (window_value <= lookup_command_gate_value(FighterHighJumpNeutral) ||
         bypass_window_gate != 0)) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FighterHighJumpNeutral);
            return 1;
        }
    }

    if (((primary_command_flags & COMMAND_HIGH_JUMP_FORWARD) != 0 ||
         (input_d > 0 && input_vertical < 0 &&
          input_horizontal * facing > 0) ||
         (input_vertical < 0 &&
          input_horizontal * facing > 0 &&
          window_value >= 40)) &&
        (window_value <= lookup_command_gate_value(FighterHighJumpForward) ||
         bypass_window_gate != 0)) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FighterHighJumpForward);
            return 1;
        }
    }

    if (((primary_command_flags & COMMAND_HIGH_JUMP_BACK) != 0 ||
         (input_d > 0 && input_vertical < 0 &&
          input_horizontal * facing < 0) ||
         (input_vertical < 0 &&
          input_horizontal * facing < 0 &&
          window_value >= 40)) &&
        (window_value <= lookup_command_gate_value(FighterHighJumpBack) ||
         bypass_window_gate != 0)) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FighterHighJumpBack);
            return 1;
        }
    }
    return 0;
}

unsigned char Character::try_ground_dash(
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
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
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
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FighterGroundDashBack);
            return 1;
        }
    }
    return 0;
}

unsigned char Character::try_air_dash_forward(
    int window_value,
    int bypass_window_gate,
    int air_movement_limit,
    int repeat_from_sequence)
{
    if (static_cast<signed char>(air_action_count) >= air_movement_limit ||
        (current_action == FighterAirDashForward &&
         sequence_index <
             repeat_from_sequence)) {
        return 0;
    }

    int const flags = primary_command_flags;
    if ((((flags & COMMAND_DOUBLE_TAP_RIGHT) == 0 || facing != 1) &&
         ((flags & COMMAND_DOUBLE_TAP_LEFT) == 0 || facing != -1)) ||
        (window_value > lookup_command_gate_value(FighterAirDashForward) &&
         bypass_window_gate == 0) ||
        (!(velocity_y <= 0.0f) && !(position_y > 100.0))) {
        return 0;
    }

    short const state = current_action;
    if ((state <= FighterHitCancelOnlyFirst - 1 || attack_state.collision_result == 0 || attack_state.collision_result == th105::CollisionReversalContact) &&
        state >= FighterHitCancelOnlyFirst) {
        return 0;
    }

    reset_input_history(this);
    ++air_action_count;
    set_action(FighterAirDashForward);
    return 1;
}

unsigned char Character::try_air_dash_back(
    int window_value,
    int bypass_window_gate,
    int air_movement_limit,
    int repeat_from_sequence)
{
    if (static_cast<signed char>(air_action_count) >= air_movement_limit ||
        (current_action == FighterAirDashBack &&
         sequence_index <
             repeat_from_sequence)) {
        return 0;
    }

    int const flags = primary_command_flags;
    if ((((flags & COMMAND_DOUBLE_TAP_LEFT) == 0 || facing != 1) &&
         ((flags & COMMAND_DOUBLE_TAP_RIGHT) == 0 || facing != -1)) ||
        (window_value > lookup_command_gate_value(FighterAirDashBack) &&
         bypass_window_gate == 0) ||
        (!(velocity_y <= 0.0f) && !(position_y > 100.0))) {
        return 0;
    }

    short const state = current_action;
    if ((state <= FighterHitCancelOnlyFirst - 1 || attack_state.collision_result == 0 || attack_state.collision_result == th105::CollisionReversalContact) &&
        state >= FighterHitCancelOnlyFirst) {
        return 0;
    }

    reset_input_history(this);
    ++air_action_count;
    set_action(FighterAirDashBack);
    return 1;
}

unsigned char CharacterEx::try_start_flight(
    int window_value,
    int bypass_window_gate,
    int air_movement_limit)
{
    if (static_cast<signed char>(air_action_count) >= air_movement_limit || input_d < 1 ||
        (input_horizontal == 0 && input_vertical == 0) ||
        (!(velocity_y <= 0.0f) && !(position_y > 100.0)) ||
        (window_value > lookup_command_gate_value(FighterFlight) && bypass_window_gate == 0) ||
        ((current_action <= FighterHitCancelOnlyFirst - 1 || attack_state.collision_result == 0 ||
          attack_state.collision_result == th105::CollisionReversalContact) &&
         current_action >= FighterHitCancelOnlyFirst)) {
        return 0;
    }

    int const vertical = input_vertical;
    if (vertical > 0) {
        int const horizontal =
            input_horizontal * facing;
        if (horizontal > 0) {
            work_float_1 = -45.0f;
        }
        if (horizontal < 0) {
            work_float_1 = -135.0f;
        }
        if (horizontal == 0) {
            work_float_1 = -90.0f;
        }
    }
    if (vertical < 0) {
        int const horizontal =
            input_horizontal * facing;
        if (horizontal > 0) {
            work_float_1 = 45.0f;
        }
        if (horizontal < 0) {
            work_float_1 = 135.0f;
        }
        if (horizontal == 0) {
            work_float_1 = 90.0f;
        }
    }
    if (vertical == 0) {
        int const horizontal =
            input_horizontal * facing;
        if (horizontal > 0) {
            work_float_1 = 0.0f;
        }
        if (horizontal < 0) {
            work_float_1 = 180.0f;
        }
        if (horizontal == 0) {
            work_float_1 = 0.0f;
        }
    }

    reset_input_history(this);
    ++air_action_count;
    set_action(FighterFlight);
    return 1;
}

unsigned char Character::try_use_skill_or_system_card(
    int window_value)
{
    PatGroup *found = attack_state.action_tree->find(FIGHTER_USE_SKILL_CARD)->second;

    if (window_value <= found->command_gate_or_clash_value &&
        (&hand[0])->record_id >= SKILL_CARD_FIRST_ID &&
        (&hand[0])->record_id <= SKILL_CARD_LAST_ID) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FIGHTER_USE_SKILL_CARD);
            return 1;
        }
    }

    found = attack_state.action_tree->find(FIGHTER_USE_WEATHER_CARD)->second;

    if (window_value <= found->command_gate_or_clash_value &&
        (&hand[0])->record_id == SYSTEM_CARD_WEATHER) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FIGHTER_USE_WEATHER_CARD);
            return 1;
        }
    }

    found = attack_state.action_tree->find(FIGHTER_USE_SPIRITUAL_STRIKE_CARD)->second;

    if (window_value <= found->command_gate_or_clash_value &&
        (&hand[0])->record_id == SYSTEM_CARD_SPIRITUAL_STRIKE) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FIGHTER_USE_SPIRITUAL_STRIKE_CARD);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(FIGHTER_USE_GUARD_REVERSAL_CARD) &&
        (&hand[0])->record_id == SYSTEM_CARD_GUARD_REVERSAL) {
        if (current_action >= FighterGuardOrRecoveryFirst &&
            current_action <= FighterGroundGuardLast &&
            ((current_action > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 &&
              attack_state.collision_result != th105::CollisionReversalContact) ||
             current_action < FighterHitCancelOnlyFirst)) {
            reset_input_history(this);
            set_action(FIGHTER_USE_GUARD_REVERSAL_CARD);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(FIGHTER_USE_GAUGE_CARD) &&
        (&hand[0])->record_id == SYSTEM_CARD_GAUGE) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FIGHTER_USE_GAUGE_CARD);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(FIGHTER_USE_HEALING_CARD) &&
        (&hand[0])->record_id == SYSTEM_CARD_HEALING) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FIGHTER_USE_HEALING_CARD);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(FIGHTER_USE_SPIRIT_REPAIR_CARD) &&
        (&hand[0])->record_id == SYSTEM_CARD_SPIRIT_REPAIR) {
        short const state = current_action;
        if ((state > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 && attack_state.collision_result != th105::CollisionReversalContact) ||
            state < FighterHitCancelOnlyFirst) {
            reset_input_history(this);
            set_action(FIGHTER_USE_SPIRIT_REPAIR_CARD);
            return 1;
        }
    }
    return 0;
}

} // namespace th105
