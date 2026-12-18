#include "Collision.hpp"
#include <stdlib.h>

namespace th105 {

void Character::add_card_gauge(short amount)
{
    if (fighter_category != 2 && hand_count < hand_size) {
        if (hand_count == hand_size - 2) {
            amount = static_cast<short>((amount * 2) / 3);
        } else if (hand_count == hand_size - 1) {
            amount = static_cast<short>(amount / 2);
        }

        card_gauge = static_cast<short>(__min(card_gauge + amount, 500));
    }
}

void Character::reduce_card_gauge(short amount)
{
    if (fighter_category != 2) {
        short before = card_gauge;
        if (before < amount) {
            if (hand_count > 0) {
                card_gauge = static_cast<short>(before - amount + 500);
                emit_fighter_effect_433cc0(
                    0xa0, position_x, position_y + 100.0, facing, 1);
                advance_fighter_sequence_55c();
                return;
            }
            card_gauge = 0;
            return;
        }
        card_gauge = static_cast<short>(before - amount);
    }
}

} // namespace th105
