#include "battle/collision/Collision.hpp"
#include <stddef.h>

namespace th105 {

struct FighterMovementActionStateView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void set_action(int action);

    unsigned char reserved_004[0x100];
    signed char facing;
    unsigned char reserved_105[0x37];
    unsigned short current_action;
    unsigned char reserved_13e[0x341];
    unsigned char repeat_47f;
    unsigned char repeat_480;
    unsigned char reserved_481[0x233];
    int input_horizontal;
    int input_vertical;

    void update_movement_action_state();
};

typedef char CheckFacing[(offsetof(FighterMovementActionStateView, facing) == 0x104) ? 1 : -1];
typedef char CheckState[(offsetof(FighterMovementActionStateView, current_action) == 0x13c) ? 1 : -1];
typedef char CheckRepeat[(offsetof(FighterMovementActionStateView, repeat_47f) == 0x47f) ? 1 : -1];
typedef char CheckField6b4[(offsetof(FighterMovementActionStateView, input_horizontal) == 0x6b4) ? 1 : -1];

void FighterMovementActionStateView::update_movement_action_state()
{
    Character *fighter = reinterpret_cast<Character *>(this);
    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter))) {
        repeat_47f = 0;
        repeat_480 = 0;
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
