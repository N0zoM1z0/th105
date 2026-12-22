#include "battle/collision/Collision.hpp"
#include <stddef.h>
#include "characters/CharacterEx.hpp"

namespace th105 {

void Character::update_movement_action_state()
{
    Character *fighter = reinterpret_cast<Character *>(this);
    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter))) {
        air_action_count = 0;
        unread_airborne_latch = 0;
    }

    if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)))
        return;

    if (current_action == FighterNeutralJump || current_action == FighterForwardJump || current_action == FighterBackwardJump)
        return;

    if (input_vertical < 0) {
        update_fighter_facing_from_other_x(fighter);
        if (input_horizontal == 0) {
            if (current_action != FighterNeutralJump)
                set_action(FighterNeutralJump);
            return;
        }

        int const direction = static_cast<signed char>(facing) * input_horizontal;
        if (direction > 0) {
            if (current_action != FighterForwardJump)
                set_action(FighterForwardJump);
            return;
        }
        if (direction < 0 && current_action != FighterBackwardJump)
            set_action(FighterBackwardJump);
        return;
    }

    if (input_vertical > 0) {
        if (current_action != FighterCrouch) {
            if (current_action != FighterCrouchDown) {
                set_action(FighterCrouchDown);
                update_fighter_facing_from_other_x(fighter);
                return;
            }
        }
        if (current_action != FighterCrouchDown) {
            set_action(FighterCrouch);
            update_fighter_facing_from_other_x(fighter);
            return;
        }
    } else if (input_horizontal != 0) {
        update_fighter_facing_from_other_x(fighter);
        int const direction = static_cast<signed char>(facing) * input_horizontal;
        if (direction > 0) {
            if (current_action != FighterWalkForward) {
                set_action(FighterWalkForward);
                update_fighter_facing_from_other_x(fighter);
                return;
            }
        } else {
            if (current_action != FighterWalkBackward) {
                set_action(FighterWalkBackward);
                update_fighter_facing_from_other_x(fighter);
                return;
            }
        }
    } else {
        if (current_action == FighterCrouchDown || current_action == FighterCrouch) {
            set_action(FighterStandUp);
        } else if (current_action != FighterStand && current_action != FighterStandUp && current_action != FighterLand) {
            set_action(FighterStand);
            update_fighter_facing_from_other_x(fighter);
            return;
        }
    }
    update_fighter_facing_from_other_x(fighter);
}

} // namespace th105
