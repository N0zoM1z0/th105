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

    if (current_action == 6 || current_action == 7 || current_action == 8)
        return;

    if (input_vertical < 0) {
        update_fighter_facing_from_other_x(fighter);
        if (input_horizontal == 0) {
            if (current_action != 6)
                set_action(6);
            return;
        }

        int const direction = static_cast<signed char>(facing) * input_horizontal;
        if (direction > 0) {
            if (current_action != 7)
                set_action(7);
            return;
        }
        if (direction < 0 && current_action != 8)
            set_action(8);
        return;
    }

    if (input_vertical > 0) {
        if (current_action != 2) {
            if (current_action != 1) {
                set_action(1);
                update_fighter_facing_from_other_x(fighter);
                return;
            }
        }
        if (current_action != 1) {
            set_action(2);
            update_fighter_facing_from_other_x(fighter);
            return;
        }
    } else if (input_horizontal != 0) {
        update_fighter_facing_from_other_x(fighter);
        int const direction = static_cast<signed char>(facing) * input_horizontal;
        if (direction > 0) {
            if (current_action != 4) {
                set_action(4);
                update_fighter_facing_from_other_x(fighter);
                return;
            }
        } else {
            if (current_action != 5) {
                set_action(5);
                update_fighter_facing_from_other_x(fighter);
                return;
            }
        }
    } else {
        if (current_action == 1 || current_action == 2) {
            set_action(3);
        } else if (current_action != 0 && current_action != 3 && current_action != 10) {
            set_action(0);
            update_fighter_facing_from_other_x(fighter);
            return;
        }
    }
    update_fighter_facing_from_other_x(fighter);
}

} // namespace th105
