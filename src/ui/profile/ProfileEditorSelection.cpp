#include "ui/profile/ProfileMenu.hpp"
#include "ui/scene/Title.hpp"
#include "ui/profile/ProfileMenuControllerRuntime.hpp"

namespace th105 {

signed char ProfileEditor168::update_selection()
{
    if (g_profile_menu_controller.editing) {
        ++caret_blink_tick;
        if (g_profile_menu_controller.consume_submit_request()) {
            if (texture_secondary)
                g_title_resource_manager.release_texture(texture_secondary);
            if (texture_primary)
                g_title_resource_manager.release_texture(texture_primary);
            caret_blink_tick = 0;
            g_profile_menu_controller.set_editing(0);
            return 1;
        }
        char *edit_text = g_profile_menu_controller.read_edit_text();
        if (edit_text) {
            g_title_resource_manager.release_title_resource_handle(texture_primary);
            texture_primary = g_title_resource_manager.create_text_texture(
                edit_text, source, 512, 32, 0, 0).value;
            primary_tile.set_texture(
                texture_primary, x_158, y_15c, width / 2, width);
        }
        char *composition = g_profile_menu_controller.take_composition_update();
        if (composition) {
            g_title_resource_manager.release_title_resource_handle(texture_secondary);
            texture_secondary = g_title_resource_manager.create_text_texture(
                composition, source, 512, 32, 0, 0).value;
            secondary_tile.set_texture(
                texture_secondary, x_158, y_15c, width / 2, width);
        }
        return 0;
    }
    return -1;
}

} // namespace th105
