#include "SpellData.hpp"
#include <deque>
#include <cstring>

namespace th105 {
void SpellDeck::finalize_loaded_spell_data()
{
    std::memset(selected_skill_card_ids, 0, sizeof(selected_skill_card_ids));
    for (std::deque<short>::iterator it =
             starting_card_ids.begin();
         it != starting_card_ids.end();
         ++it) {
        int spell_id = *it;
        SpellCardRecord *record = find_local_then_common_spell_record(spell_id);
        if (record != 0 && record->kind == SPELL_RECORD_SKILL_CARD)
            selected_skill_card_ids[static_cast<unsigned short>(record->kind_payload)] = static_cast<unsigned char>(*it);
    }
}
}
