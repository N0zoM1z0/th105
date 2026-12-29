#include "ui/profile/ProfileSubmenus.hpp"

namespace th105 {

CProfileCharacterSelect::~CProfileCharacterSelect()
{
    g_title_resource_manager.release_title_resource_handle(stand_texture);
    design.virtual_cleanup();
}

CProfileKeyConfig::~CProfileKeyConfig()
{
    g_title_resource_manager.release_title_resource_handle(keyboard_labels);
    g_title_resource_manager.release_title_resource_handle(gamepad_labels);
    design.virtual_cleanup();
}

} // namespace th105
