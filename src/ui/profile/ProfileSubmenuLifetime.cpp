#include "ui/profile/ProfileSubmenus.hpp"

namespace th105 {

CProfileCharacterSelect::~CProfileCharacterSelect()
{
    g_title_resource_manager.release_title_resource_handle(texture);
    design.virtual_cleanup();
}

CProfileKeyConfig::~CProfileKeyConfig()
{
    g_title_resource_manager.release_title_resource_handle(texture_3c);
    g_title_resource_manager.release_title_resource_handle(texture_e4);
    design.virtual_cleanup();
}

} // namespace th105
