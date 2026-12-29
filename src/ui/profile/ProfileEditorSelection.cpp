#include "ui/profile/ProfileMenu.hpp"
#include "ui/scene/Title.hpp"
#include "ui/profile/ProfileMenuController.hpp"

namespace th105 {

signed char ProfileEditor::update_selection()
{
    if (g_profile_menu_controller.editing) {
        ++caret_blink_tick;
        if (g_profile_menu_controller.consume_submit_request()) {
            if (composition_texture)
                g_title_resource_manager.release_texture(composition_texture);
            if (edit_texture)
                g_title_resource_manager.release_texture(edit_texture);
            caret_blink_tick = 0;
            g_profile_menu_controller.set_editing(false);
            return 1;
        }
        char *edit_text = g_profile_menu_controller.read_edit_text();
        if (edit_text) {
            g_title_resource_manager.release_title_resource_handle(edit_texture);
            edit_texture =
                g_title_resource_manager.create_text_texture(edit_text, font, 512, 32, 0, 0).value;
            edit_tile.set_texture(edit_texture, atlas_x, atlas_y, cell_size / 2, cell_size);
        }
        char *composition = g_profile_menu_controller.take_composition_update();
        if (composition) {
            g_title_resource_manager.release_title_resource_handle(composition_texture);
            composition_texture =
                g_title_resource_manager.create_text_texture(composition, font, 512, 32, 0, 0)
                    .value;
            composition_tile.set_texture(composition_texture, atlas_x, atlas_y, cell_size / 2,
                                         cell_size);
        }
        return 0;
    }
    return -1;
}

} // namespace th105
