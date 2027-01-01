#include "PlayerSlotRecord.hpp"
#include "characters/tomori/TomoriActions.hpp"

namespace th105 {

std::deque<short> *PlayerSlotRecord::saved_deck(std::deque<short> *copy_to, int slot)
{
    // Profiles of the original game have no deck for her.
    if (slot == CharacterTomori && saved_decks[slot].empty())
        load_default_deck(&saved_decks[slot], slot);
    if (copy_to != 0)
        *copy_to = saved_decks[slot];
    return &saved_decks[slot];
}

} // namespace th105
