#include "SpellData.hpp"

#include <deque>

namespace th105 {

void SpellDeck::initialize_side_deck(const std::deque<short> *cards)
{
    if (cards) {
        starting_card_ids = *cards;
        draw_queue = *cards;
    }
}

void SpellDeck::reset_draw_queue(unsigned char shuffle)
{
    draw_queue = starting_card_ids;
    if (shuffle != 0)
        shuffle_draw_queue();
}

} // namespace th105
