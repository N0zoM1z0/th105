#include "battle/spell/SpellData.hpp"

namespace th105 {

SpellCardRecord *SpellCardResources::find_local_then_common_spell_record(int key)
{
    SpellRecordMap::iterator it = local_records.find(key);
    if (it != local_records.end())
        return &it->second;

    it = g_common_spell_tree.find(key);
    if (it != g_common_spell_tree.end())
        return &it->second;
    return 0;
}

} // namespace th105
