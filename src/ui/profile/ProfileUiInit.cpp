#include "ProfileUiInfrastructure.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ProfileUiFont.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "ui/scene/Title.hpp"

#include "input/InputManager.hpp"

#include <string.h>
#include "ui/profile/PlayerSlotStorage.hpp"
#include "ui/profile/ProfileUiStorage.hpp"
#include "ui/profile/ProfileUiInit.hpp"

namespace th105 {

bool __cdecl initialize_profile_ui(CInputManager *input)
{
    g_active_menu_input = input;

    TextFontConfig config;
    config.set_face(profile_ui_effect_label);
    config.height = 14;
    config.weight = 300;
    config.gradient.top_red = 0xff;
    config.gradient.bottom_red = 0xa0;
    config.gradient.top_green = 0xff;
    config.gradient.bottom_green = 0xa0;
    config.gradient.top_blue = 0xff;
    config.gradient.bottom_blue = 0xff;
    config.spacing_x = 0;
    config.spacing_y = 2;
    config.outline = 1;
    g_profile_ui_font.configure(&config);

    g_profile_back_design.CDesignBase::load(profile_menu_back_path);
    g_profile_player_design.CDesignBase::load(profile_menu_profile_path);
    g_profile_player_design.bind_object_alt(&g_profile_name_anchors[0], 100);
    g_profile_player_design.bind_object_alt(&g_profile_name_anchors[1], 101);
    g_profile_name_anchors[0]->enabled = true;
    g_profile_name_anchors[1]->enabled = true;

    g_profile_window_design.CDesignBase::load(profile_menu_window_path);
    g_profile_window_design.bind_object_alt(&g_profile_message_main, 21);
    g_profile_window_design.bind_object_alt(&g_profile_first_choice_idle, 122);
    g_profile_window_design.bind_object_alt(&g_profile_second_choice_idle, 222);
    g_profile_window_design.bind_object_alt(&g_profile_first_choice_selected, 123);
    g_profile_window_design.bind_object_alt(&g_profile_second_choice_selected, 223);

    g_profile_edit_design.CDesignBase::load(profile_menu_profile_edit_path);
    g_profile_edit_design.bind_object_alt(&g_profile_edit_name_anchor, 100);
    g_profile_edit_name_anchor->enabled = true;

    unsigned int width;
    unsigned int height;
    g_profile_cursor_texture =
        g_title_resource_manager.load_texture(profile_cursor_path, &width, &height);
    g_menu_cursor_sprite.set_texture(g_profile_cursor_texture, 0, 0, width, height);

    g_profile_message_cursor.input_counter =
        g_active_menu_input ? &g_active_menu_input->hold.horizontal : 0;
    g_profile_message_cursor.selection = 0;
    g_profile_message_cursor.window_start = 0;
    g_profile_message_cursor.item_count = 2;
    g_profile_message_cursor.page_size = 0;

    g_profile_list_seat_texture =
        g_title_resource_manager.load_texture(profile_list_seat_path, &width, &height);
    g_profile_list_seat.set_texture(g_profile_list_seat_texture, 0, 0, width, height);
    return true;
}

} // namespace th105
