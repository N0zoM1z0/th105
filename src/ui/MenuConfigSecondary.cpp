#include "ui/MenuConfig.hpp"
#include "ui/UiSelectionState.hpp"
#include "config/GameConfig.hpp"
#include "ui/UiPrimitives.hpp"
#include "input/InputManager.hpp"
#include "engine/MinMax.hpp"

namespace th105 {
void CMenuConfig::update_secondary_for_primary(int primary)
{
    switch (primary) {
    case 0: {
        secondary.bind_horizontal(g_active_menu_input, 4, 0);
        secondary.selection = TH105_CLAMP(config_004->difficulty, 0, 3);
        return;
    }
    case 1: {
        secondary.bind_horizontal(g_active_menu_input, 21, 0);
        secondary.selection = TH105_CLAMP(config_004->volume_bgm / 5, 0, 20);
        sprites[0].set_texture(
            texture, 0, 0,
            static_cast<int>(grid_width *
                static_cast<unsigned>(config_004->volume_bgm) / 100),
            grid_height);
        return;
    }
    case 2: {
        secondary.bind_horizontal(g_active_menu_input, 21, 0);
        secondary.selection = TH105_CLAMP(config_004->volume_se / 5, 0, 20);
        sprites[1].set_texture(
            texture, 0, 0,
            static_cast<int>(grid_width *
                static_cast<unsigned>(config_004->volume_se) / 100),
            grid_height);
        return;
    }
    case 3:
        secondary.bind_horizontal(g_active_menu_input, 2, 0);
        secondary.selection = !config_004->flag_70;
        return;
    case 4:
        secondary.bind_horizontal(g_active_menu_input, 2, 0);
        secondary.selection = !config_004->continue_flag;
        return;
    default:
        return;
    }
}
}
