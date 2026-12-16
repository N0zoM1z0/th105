#include "battle/SpellData.hpp"
#include "ui/Title.hpp"

namespace th105 {

void ProfileDeckResourceGroupNative20::clear_spell_entries()
{
    for (SpellTextureHandles::iterator it = handles_00.begin(); it != handles_00.end(); ++it)
        g_title_resource_manager.release_title_resource_handle(*it);
    handles_00.clear();
    tree_14.clear();
}

} // namespace th105
