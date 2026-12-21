#include "ui/menu/MenuConfig.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "config/GameConfig.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "input/InputManager.hpp"
#include "engine/MinMax.hpp"

namespace th105 {
void CMenuConfig::refresh_setting_value(int row)
{
    switch (row) {
    case DIFFICULTY_ROW: {
        value_cursor.bind_horizontal(g_active_menu_input, 4, 0);
        value_cursor.selection = TH105_CLAMP(config->difficulty, 0, 3);
        return;
    }
    case BGM_VOLUME_ROW: {
        value_cursor.bind_horizontal(g_active_menu_input, 21, 0);
        value_cursor.selection = TH105_CLAMP(config->volume_bgm / 5, 0, 20);
        volume_meters[0].set_texture(
            meter_texture, 0, 0,
            static_cast<int>(meter_texture_width *
                static_cast<unsigned>(config->volume_bgm) / 100),
            meter_texture_height);
        return;
    }
    case SE_VOLUME_ROW: {
        value_cursor.bind_horizontal(g_active_menu_input, 21, 0);
        value_cursor.selection = TH105_CLAMP(config->volume_se / 5, 0, 20);
        volume_meters[1].set_texture(
            meter_texture, 0, 0,
            static_cast<int>(meter_texture_width *
                static_cast<unsigned>(config->volume_se) / 100),
            meter_texture_height);
        return;
    }
    case DISPLAY_MODE_ROW:
        value_cursor.bind_horizontal(g_active_menu_input, 2, 0);
        value_cursor.selection = !config->fullscreen;
        return;
    case REPLAY_SAVE_ROW:
        value_cursor.bind_horizontal(g_active_menu_input, 2, 0);
        value_cursor.selection = !config->auto_save_replay;
        return;
    default:
        return;
    }
}
}
