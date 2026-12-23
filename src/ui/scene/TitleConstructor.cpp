#include "ui/scene/TitleScene.hpp"
#include "battle/GameMode.hpp"
#include "input/MenuInput.hpp"
#include "ui/menu/MenuSceneData.hpp"

namespace th105 {

CTitle::CTitle()
{
    unsigned int width;
    unsigned int height;

    {
        background_texture.value =
            g_title_resource_manager.load_texture(title_base_path, &width, &height);
        background_sprite.set_texture(background_texture, 0, 0, 640, 480);
    }

    {
        menu_item_texture.value =
            g_title_resource_manager.load_texture(title_menu_item_path, &width, &height);
        menu_item_sprite.set_texture_options(menu_item_texture, 0, 0, width, 16, width >> 1, 0);
        menu_item_tile.set_texture_options(menu_item_texture, 0, 16, width, 24, width >> 1, 0);
    }

    design.load(title_design_path);

    CInputManagerCluster *input = get_combined_menu_input();
    if (input)
        cursor.input_counter = &input->hold.vertical;
    else
        cursor.input_counter = 0;
    cursor.selection = 0;
    cursor.window_start = 0;
    cursor.page_size = 0;
    cursor.item_count = TitleExit + 1;

    for (int i = 0; i < 12; ++i) {
        design.find_object(&menu_items[i], i + 100);
        menu_item_wave_offsets[i] = 0.0f;
    }

    unread_constructor_value = 0;
    menu_item_wave_counter = 0;

    if (get_session_replay_option() == SESSION_REPLAY_PLAYBACK &&
        get_game_mode() != GAME_MODE_NETWORK_WATCH) {
        cursor.selection = TitleReplay;
    } else {
        switch (get_game_mode()) {
        case GAME_MODE_STORY:
            cursor.selection = TitleStory;
            break;
        case GAME_MODE_ARCADE:
            cursor.selection = TitleArcade;
            break;
        case GAME_MODE_VS_COM:
            cursor.selection = TitleVsCom;
            break;
        case GAME_MODE_VS_PLAYER:
            cursor.selection = TitleVsPlayer;
            break;
        case GAME_MODE_NETWORK_SERVER:
        case GAME_MODE_NETWORK_CLIENT:
        case GAME_MODE_NETWORK_WATCH:
            cursor.selection = TitleNetwork;
            break;
        case GAME_MODE_PRACTICE:
            cursor.selection = TitlePractice;
            break;
        case GAME_MODE_SPELL_PRACTICE:
            cursor.selection = TitleResult;
            break;
        default:
            break;
        }
    }
}

}
