#include "engine/SceneIds.hpp"
#include "MenuConnect.hpp"
#include "ui/design/DesignObjects.hpp"
#include "MenuConnectStateRuntime.hpp"
#include "ui/profile/ProfileUiFont.hpp"

extern "C" const char connect_ctor_initial_text[] =
    "\x82\x4f\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58"
    "<br>\x81\xa3<br>\x81\x40\x81\x40\x81\x40.\x81\x40\x81\x40\x81\x40."
    "\x81\x40\x81\x40\x81\x40.\x81\x40\x81\x40\x81\x40:";
extern "C" const char connect_ctor_design_path[] = "data/menu/connect/connect.dat";

namespace th105 {

CMenuConnect::CMenuConnect()
{
    network = get_network_session();

    glyph_texture.value = g_title_resource_manager.create_text_texture(
        connect_ctor_initial_text,
        &g_profile_ui_font,
        256,
        256,
        0,
        0).value;
    glyph_tile.set_texture(glyph_texture, 0, 0, 256, 16);

    number.initialize(glyph_texture, 1, 0, 15, 16, 10, 0.0f, 0, 0, 0);
    number.bind_value(&main_cursor.selection);

    column_marker.set_texture_options(glyph_texture, 0, 16, 16, 16, 15, -13);
    address_frame.set_texture(glyph_texture, 0, 32, 256, 16);

    design.load(connect_ctor_design_path);
    for (int i = 0; i < 7; ++i) {
        design.bind_object_alt(&items[i], i + 100);
        items[i]->enabled = true;
    }

    if (g_active_menu_input != 0)
        main_cursor.input_counter = &g_active_menu_input->hold.vertical;
    else
        main_cursor.input_counter = 0;
    main_cursor.selection = 0;
    main_cursor.window_start = 0;
    main_cursor.item_count = 7;
    main_cursor.page_size = 0;

    hide_profile_message();
    state = ConnectMain;
    initialize_profile_menu();

    config = get_game_config();
    guides[0].load(8);
    guides[1].load(11);
    guides[2].load(0);
    guides[3].load(2);
    guides[4].load(1);
    guides[5].load(2);
    guides[6].load(5);
    guides[7].load(10);
    g_scene_mode = SceneNoRequest;
}

} // namespace th105
