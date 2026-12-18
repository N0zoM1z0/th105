#include "Collision.hpp"
#include <stdlib.h>

namespace th105 {

void Fighter::adjust_capped_counter_558(short amount)
{
    if (state_72c != 2 && state_55a < state_55b) {
        if (state_55a == state_55b - 2) {
            amount = static_cast<short>((amount * 2) / 3);
        } else if (state_55a == state_55b - 1) {
            amount = static_cast<short>(amount / 2);
        }

        counter_558 = static_cast<short>(__min(counter_558 + amount, 500));
    }
}

void Fighter::apply_deferred_counter_558(short amount)
{
    if (state_72c != 2) {
        short before = counter_558;
        if (before < amount) {
            if (state_55a > 0) {
                counter_558 = static_cast<short>(before - amount + 500);
                emit_fighter_effect_433cc0(
                    0xa0, position_x, position_y + 100.0, facing, 1);
                advance_fighter_sequence_55c();
                return;
            }
            counter_558 = 0;
            return;
        }
        counter_558 = static_cast<short>(before - amount);
    }
}

} // namespace th105
