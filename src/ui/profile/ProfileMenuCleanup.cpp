#include "ProfileMenu.hpp"

namespace th105 {

void PlayerSlotRecord::release_name_texture()
{
    if (name_texture != 0)
        g_title_resource_manager.release_texture(name_texture);
}

} // namespace th105
