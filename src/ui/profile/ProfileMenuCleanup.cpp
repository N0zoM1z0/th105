#include "ProfileMenu.hpp"

namespace th105 {

void PlayerSlotRecord::cleanup()
{
    if (name_texture != 0)
        g_title_resource_manager.release_texture(name_texture);
}

} // namespace th105
