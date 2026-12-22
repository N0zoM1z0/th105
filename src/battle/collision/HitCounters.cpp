#include "battle/effects/EffectIds.hpp"
#include "Collision.hpp"
#include <stdlib.h>

namespace th105 {

void Character::add_card_gauge(short award)
{
    if (fighter_category != FighterCategoryStoryOpponent && hand_count < hand_capacity) {
        if (hand_count == hand_capacity - 2) {
            award = static_cast<short>((award * 2) / 3);
        } else if (hand_count == hand_capacity - 1) {
            award = static_cast<short>(award / 2);
        }

        card_gauge = static_cast<short>(__min(card_gauge + award, CardChargePerDraw));
    }
}

void Character::reduce_card_gauge(short drain)
{
    if (fighter_category != FighterCategoryStoryOpponent) {
        short before = card_gauge;
        if (before < drain) {
            if (hand_count > 0) {
                // Pay the shortfall with one front card, not a loop over the hand.
                card_gauge = static_cast<short>(before - drain + CardChargePerDraw);
                emit_effect(
                    CommonEffectCardCrash1, position_x, position_y + 100.0, facing, 1);
                discard_front_hand_entry();
                return;
            }
            card_gauge = 0;
            return;
        }
        card_gauge = static_cast<short>(before - drain);
    }
}

} // namespace th105
