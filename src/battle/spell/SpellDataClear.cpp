#include "battle/spell/SpellData.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

void ProfileDeckResourceGroupNative20::clear_spell_entries()
{
    for (SpellTextureHandles::iterator it = handles.begin(); it != handles.end(); ++it)
        g_title_resource_manager.release_title_resource_handle(*it);
    handles.clear();
    tree.clear();
}

} // namespace th105
