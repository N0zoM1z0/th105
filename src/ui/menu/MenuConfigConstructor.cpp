#include "ui/menu/MenuConfig.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/scene/Title.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "config/GameConfig.hpp"
#include "engine/MinMax.hpp"

#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/design/DesignObjectLookup.cpp"
#endif

#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif

namespace th105 {

CMenuConfig::CMenuConfig() : meter_texture(0)
{
    config = get_game_config();
    design.load("data/menu/config/config.dat");
    setting_cursor.bind_vertical(g_active_menu_input, SETTING_ROW_COUNT, 0);
    for (int i = 0; i < SETTING_ROW_COUNT; ++i) {
        design.bind_object_alt(&setting_rows[i], i + 100);
        setting_rows[i]->enabled = true;
    }
    for (int i = 0; i < 4; ++i) {
        design.bind_object_alt(&difficulty_labels[i], i + 200);
        difficulty_labels[i]->enabled = true;
    }
    for (int i = 0; i < 2; ++i) {
        design.bind_object_alt(&meter_and_display_objects[i + FULLSCREEN_LABEL], i + 500);
        meter_and_display_objects[i + FULLSCREEN_LABEL]->enabled = true;
    }
    for (int i = 0; i < 2; ++i) {
        design.bind_object_alt(&replay_save_labels[i], i + 600);
        replay_save_labels[i]->enabled = true;
    }
    design.find_object(&meter_and_display_objects[BGM_METER_ANCHOR], 300);
    meter_and_display_objects[BGM_METER_ANCHOR]->enabled = true;
    design.find_object(&meter_and_display_objects[SE_METER_ANCHOR], 400);
    meter_and_display_objects[SE_METER_ANCHOR]->enabled = true;
    meter_texture =
        g_title_resource_manager
            .load_texture("data/menu/config/mater.bmp", &meter_texture_width, &meter_texture_height)
            .value;
    volume_meters[0].set_texture(
        meter_texture, 0, 0, meter_texture_width * config->volume_bgm / 100, meter_texture_height);
    volume_meters[1].set_texture(meter_texture, 0, 0, meter_texture_width * config->volume_se / 100,
                                 meter_texture_height);
    guide.load(20);
    guide.visible = true;
    option = false;
    value_cursor.bind_horizontal(g_active_menu_input, 4, 0);
    value_cursor.selection = TH105_CLAMP(config->difficulty, 0, 3);
}
}
