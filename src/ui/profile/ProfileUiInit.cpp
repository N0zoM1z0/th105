#include "ProfileUiInfrastructure.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ProfileUiFont.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"

#include "input/InputManager.hpp"

#include <string.h>

namespace th105 {

extern "C" const char profile_ui_effect_label[];
extern "C" const char profile_menu_back_path[];
extern "C" const char profile_menu_profile_path[];
extern "C" const char profile_menu_window_path[];
extern "C" const char profile_menu_profile_edit_path[];
extern "C" const char profile_cursor_path[];
extern "C" const char profile_list_seat_path[];

bool __cdecl initialize_profile_ui(CInputManager *input)
{
    g_active_menu_input = input;

    TextFontConfig128 config;
    config.set_face(profile_ui_effect_label);
    config.height_108 = 14;
    config.weight = 300;
    config.colors[0] = 0xff;
    config.colors[1] = 0xa0;
    config.colors[2] = 0xff;
    config.colors[3] = 0xa0;
    config.colors[4] = 0xff;
    config.colors[5] = 0xff;
    config.spacing_x = 0;
    config.spacing_y = 2;
    config.outline = 1;
    profile_editor_records.configure(&config);

    g_profile_overlay_list.CDesignBase::load(profile_menu_back_path);
    g_profile_menu_background.CDesignBase::load(profile_menu_profile_path);
    g_profile_menu_background.bind_object_alt(&g_profile_player_buttons[0], 100);
    g_profile_menu_background.bind_object_alt(&g_profile_player_buttons[1], 101);
    g_profile_player_buttons[0]->enabled = true;
    g_profile_player_buttons[1]->enabled = true;

    g_profile_footer_background.CDesignBase::load(profile_menu_window_path);
    g_profile_footer_background.bind_object_alt(&g_profile_message_main, 21);
    g_profile_footer_background.bind_object_alt(&g_profile_message_choice_c, 122);
    g_profile_footer_background.bind_object_alt(&g_profile_message_choice_d, 222);
    g_profile_footer_background.bind_object_alt(&g_profile_message_choice_a, 123);
    g_profile_footer_background.bind_object_alt(&g_profile_message_choice_b, 223);

    g_profile_player_list.CDesignBase::load(profile_menu_profile_edit_path);
    g_profile_player_list.bind_object_alt(&g_profile_player_anchor, 100);
    g_profile_player_anchor->enabled = true;

    unsigned int token;
    unsigned int width;
    unsigned int height;
    g_profile_cursor_texture = *g_title_resource_manager.load_texture(
        &token, profile_cursor_path, &width, &height);
    g_menu_cursor_sprite.set_texture(
        g_profile_cursor_texture, 0, 0, width, height);

    g_profile_message_cursor.input_counter =
        g_active_menu_input ? &g_active_menu_input->hold.horizontal : 0;
    g_profile_message_cursor.selection = 0;
    g_profile_message_cursor.window_start = 0;
    g_profile_message_cursor.item_count = 2;
    g_profile_message_cursor.page_size = 0;

    g_profile_list_seat_texture = *g_title_resource_manager.load_texture(
        &token, profile_list_seat_path, &width, &height);
    g_profile_character_background.set_texture(
        g_profile_list_seat_texture, 0, 0, width, height);
    return true;
}

} // namespace th105
