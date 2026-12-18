#include "ProfileMenu.hpp"

namespace th105 {

void ProfileMenuBaseData::cleanup()
{
    if (texture != 0)
        g_title_resource_manager.release_texture(texture);
}

} // namespace th105
