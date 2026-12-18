#include "SpellData.hpp"
#include <deque>
#include <cstring>

namespace th105 {
void SpellDataOwner::finalize_loaded_spell_data()
{
    std::memset(selected_value_by_index, 0, sizeof(selected_value_by_index));
    for (std::deque<short>::iterator it =
             loaded_spell_ids.begin();
         it != loaded_spell_ids.end();
         ++it) {
        int spell_id = *it;
        SpellRecordView *record = find_local_then_common_spell_record(spell_id);
        if (record != 0 && record->selector == 1)
            selected_value_by_index[static_cast<unsigned short>(record->value_1e)] = static_cast<unsigned char>(*it);
    }
}
}
