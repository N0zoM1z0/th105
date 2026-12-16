#include "MenuConnect.hpp"
#include "MenuConnectStateRuntime.hpp"
#include "ProfileUiFont.hpp"

extern "C" const char connect_ctor_initial_text[] =
    "\x82\x4f\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58"
    "<br>\x81\xa3<br>\x81\x40\x81\x40\x81\x40.\x81\x40\x81\x40\x81\x40."
    "\x81\x40\x81\x40\x81\x40.\x81\x40\x81\x40\x81\x40:";
extern "C" const char connect_ctor_design_path[] = "data/menu/connect/connect.dat";

namespace th105 {

CMenuConnect::CMenuConnect()
{
    network_004 = get_network_session();

    texture_060.value = g_title_resource_manager.create_text_texture(
        connect_ctor_initial_text,
        &profile_editor_records,
        256,
        256,
        0,
        0).value;
    tile_064.set_texture(texture_060, 0, 0, 256, 16);

    number_108.initialize(texture_060, 1, 0, 15, 16, 10, 0.0f, 0, 0, 0);
    number_108.bind_value(&cursor_3bc.selection);

    sprite_1d4.set_texture_options(texture_060, 0, 16, 16, 16, 15, -13);
    sprite_268.set_texture(texture_060, 0, 32, 256, 16);

    design_00c.load(connect_ctor_design_path);
    for (int i = 0; i < 7; ++i) {
        design_00c.bind_object_alt(&items_040[i], i + 100);
        items_040[i]->enabled = true;
    }

    if (g_active_menu_input != 0)
        cursor_3bc.input_counter = &g_active_menu_input->hold.vertical;
    else
        cursor_3bc.input_counter = 0;
    cursor_3bc.selection = 0;
    cursor_3bc.window_start = 0;
    cursor_3bc.item_count = 7;
    cursor_3bc.page_size = 0;

    hide_profile_message_43f8d0();
    state_008 = 0;
    initialize_profile_menu();

    config_c48 = get_game_config();
    guides_c4c[0].load(8);
    guides_c4c[1].load(11);
    guides_c4c[2].load(0);
    guides_c4c[3].load(2);
    guides_c4c[4].load(1);
    guides_c4c[5].load(2);
    guides_c4c[6].load(5);
    guides_c4c[7].load(10);
    g_scene_mode = 22;
}

} // namespace th105
