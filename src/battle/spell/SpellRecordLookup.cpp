#include "battle/spell/SpellData.hpp"

namespace th105 {

SpellCardRecord *ProfileDeckResourceGroupNative20::find_local_then_common_spell_record(int key)
{
    SpellRecordMap::iterator it = tree.find(key);
    if (it != tree.end())
        return &it->second;

    it = g_common_spell_tree.find(key);
    if (it != g_common_spell_tree.end())
        return &it->second;
    return 0;
}

} // namespace th105
