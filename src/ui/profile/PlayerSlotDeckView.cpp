#include "PlayerSlotRecord.hpp"

namespace th105 {


std::deque<short> *PlayerSlotRecord::saved_deck(
    std::deque<short> *copy_to,
    int slot)
{
    if (copy_to != 0)
        *copy_to = saved_decks[slot];
    return &saved_decks[slot];
}

} // namespace th105
