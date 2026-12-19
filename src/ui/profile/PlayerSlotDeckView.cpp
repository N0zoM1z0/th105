#include "PlayerSlotRecord.hpp"

namespace th105 {


std::deque<short> *PlayerSlotRecord::copy_deck(
    std::deque<short> *output,
    int index)
{
    if (output != 0)
        *output = decks_1ac[index];
    return &decks_1ac[index];
}

} // namespace th105
