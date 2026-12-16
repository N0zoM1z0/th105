#include "battle/SpellData.hpp"

namespace th105 {

SpellRecordView *ProfileDeckResourceGroupNative20::find_local_then_common_spell_record(int key)
{
    SpellRecordMap::iterator it = tree_14.find(key);
    if (it != tree_14.end())
        return &it->second;

    it = g_common_spell_tree.find(key);
    if (it != g_common_spell_tree.end())
        return &it->second;
    return 0;
}

} // namespace th105
