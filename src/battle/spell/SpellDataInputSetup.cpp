#include "SpellData.hpp"

#include <deque>

namespace th105 {

// A side's deck, when it has one, is both the loaded and the selectable list.
void SpellDeck::initialize_side_payload(const std::deque<short> *payload)
{
    if (payload) {
        loaded_spell_ids = *payload;
        selection_ids = *payload;
    }
}

void SpellDeck::set_sequence_mode(unsigned char value)
{
    selection_ids = loaded_spell_ids;
    if (value != 0)
        shuffle_selection();
}

} // namespace th105
