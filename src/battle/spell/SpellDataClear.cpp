#include "battle/spell/SpellData.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

void SpellCardResources::clear_spell_entries()
{
    for (SpellTextureHandles::iterator it = owned_textures.begin(); it != owned_textures.end();
         ++it)
        g_title_resource_manager.release_title_resource_handle(*it);
    owned_textures.clear();
    local_records.clear();
}

} // namespace th105
