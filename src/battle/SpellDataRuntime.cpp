#include "SpellData.hpp"

namespace th105 {

short SpellDataOwner::select_spell_record_id()
{
    if (!selection_ids.empty()) {
        short result = selection_ids.front();
        selection_ids.pop_front();
        return result;
    }
    return -1;
}

} // namespace th105
