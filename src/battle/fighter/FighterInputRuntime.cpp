#include "characters/Character.hpp"
#include "input/InputManager.hpp"
#include <stdlib.h>

namespace th105 {

// 0x004631C0: read the bound input device into the fighter's held and
// released button counters.
void Character::update_input()
{
    PlayerInputLink *binding = input_binding;
    if (!binding)
        return;

    CInputManagerEx *source = binding->manager;
    source->update_player_input_counters_from_raw();

    unsigned old_a = input_a;
    unsigned old_b = input_b;
    unsigned old_c = input_c;
    unsigned old_d = input_d;
    unsigned old_ab = input_ab;
    unsigned old_bc = input_bc;

    input_horizontal = source->hold.horizontal;
    input_vertical = source->hold.vertical;
    input_a = source->hold.buttons[InputButtonA];
    input_b = source->hold.buttons[InputButtonB];
    input_c = source->hold.buttons[InputButtonC];
    input_d = source->hold.buttons[InputButtonD];

    if (!input_binding->direct_combo_buttons) {
        unsigned first = input_a;
        unsigned second = input_b;
        if (abs(static_cast<int>(first - second)) < 2) {
            if (first >= second)
                first = second;
            input_ab = first;
        }

        unsigned third = input_c;
        if (abs(static_cast<int>(second - third)) < 2) {
            if (second >= third)
                second = third;
            input_bc = second;
        }

        unsigned next = input_ab;
        if (next <= source->hold.buttons[InputButtonAB])
            next = source->hold.buttons[InputButtonAB];
        input_ab = next;

        next = input_bc;
        if (next <= source->hold.buttons[InputButtonBC])
            next = source->hold.buttons[InputButtonBC];
        input_bc = next;
    } else {
        input_ab = source->hold.buttons[InputButtonAB];
        input_bc = source->hold.buttons[InputButtonBC];
    }

    if (input_a != 0 || old_a == 0)
        released_a = 0;
    else
        released_a = old_a;
    if (input_b != 0 || old_b == 0)
        released_b = 0;
    else
        released_b = old_b;
    if (input_c != 0 || old_c == 0)
        released_c = 0;
    else
        released_c = old_c;
    if (input_d != 0 || old_d == 0)
        released_d = 0;
    else
        released_d = old_d;
    if (input_ab != 0 || old_ab == 0)
        released_ab = 0;
    else
        released_ab = old_ab;
    if (input_bc != 0 || old_bc == 0)
        released_bc = 0;
    else
        released_bc = old_bc;
}
}
