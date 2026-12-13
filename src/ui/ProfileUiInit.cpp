#include "ProfileUiInfrastructure.hpp"
#include "DesignBaseLifetime.hpp"
#include "ProfileUiFont.hpp"
#include "assets/TextFontOwner.hpp"
#include "ProfileMenu.hpp"
#include "Title.hpp"
#include "UiPrimitives.hpp"

#include "../input/InputManager.hpp"

#include <string.h>

namespace th105 {

extern "C" CInputManager *g_active_menu_input;

extern UiDesignObject *g_profile_player_buttons[2];
extern UiDesignObject *g_profile_message_main;
extern UiDesignObject *g_profile_message_choice_a;
extern UiDesignObject *g_profile_message_choice_b;
extern UiDesignObject *g_profile_message_choice_c;
extern UiDesignObject *g_profile_message_choice_d;
extern UiDesignObject *g_profile_player_anchor;
extern MenuCursorState g_profile_message_cursor;
extern DesignTextureHandle g_profile_cursor_texture;
extern DesignTextureHandle g_profile_list_seat_texture;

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
    config.weight_10c = 300;
    config.colors_100[0] = 0xff;
    config.colors_100[1] = 0xa0;
    config.colors_100[2] = 0xff;
    config.colors_100[3] = 0xa0;
    config.colors_100[4] = 0xff;
    config.colors_100[5] = 0xff;
    config.spacing_x_120 = 0;
    config.spacing_y_124 = 2;
    config.outline_111 = 1;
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

extern "C" {
TextFontOwner194 profile_editor_records;
}

// The native CRT table initializes the overlay before the other designs.
CDesignBase g_profile_overlay_list;
CDesignBase g_profile_menu_background;
CDesignBase g_profile_player_list;
CDesignBase g_profile_footer_background;

} // namespace th105
