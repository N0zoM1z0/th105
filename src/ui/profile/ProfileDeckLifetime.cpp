#include "ProfileDeckEdit.hpp"

namespace th105 {

CProfileDeckEdit::~CProfileDeckEdit()
{
    g_title_resource_manager.release_title_resource_handle(description_texture);
    g_title_resource_manager.release_title_resource_handle(digit_atlas_texture);
    g_title_resource_manager.release_title_resource_handle(character_name_texture);
    design.virtual_cleanup();
    resources.clear_spell_entries();

    ProfileDeckRefreshFacade refresh;
    refresh.clear_common_resources();
    refresh.reload_common_resources(255, 96, 96);
}

} // namespace th105
