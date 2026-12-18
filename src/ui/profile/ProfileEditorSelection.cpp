#include "ui/profile/ProfileMenu.hpp"
#include "ui/scene/Title.hpp"
#include "ui/profile/ProfileMenuControllerRuntime.hpp"

namespace th105 {

signed char ProfileEditor168::update_selection()
{
    if (g_profile_menu_controller.mode_a0f) {
        ++state_160;
        if (g_profile_menu_controller.consume_reset()) {
            if (texture_secondary)
                g_title_resource_manager.release_texture(texture_secondary);
            if (texture_primary)
                g_title_resource_manager.release_texture(texture_primary);
            state_160 = 0;
            g_profile_menu_controller.set_mode(0);
            return 1;
        }
        char *primary = g_profile_menu_controller.take_primary_text();
        if (primary) {
            g_title_resource_manager.release_title_resource_handle(texture_primary);
            texture_primary = g_title_resource_manager.create_text_texture(
                primary, source, 512, 32, 0, 0).value;
            primary_tile.set_texture(
                texture_primary, x_158, y_15c, width / 2, width);
        }
        char *secondary = g_profile_menu_controller.take_secondary_text();
        if (secondary) {
            g_title_resource_manager.release_title_resource_handle(texture_secondary);
            texture_secondary = g_title_resource_manager.create_text_texture(
                secondary, source, 512, 32, 0, 0).value;
            secondary_tile.set_texture(
                texture_secondary, x_158, y_15c, width / 2, width);
        }
        return 0;
    }
    return -1;
}

} // namespace th105
