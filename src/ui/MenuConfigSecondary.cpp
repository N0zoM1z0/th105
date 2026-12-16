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
        secondary_278.bind_horizontal(g_active_menu_input, 4, 0);
        secondary_278.selection = TH105_CLAMP(config_004->default_game_type_64, 0, 3);
        return;
    }
    case 1: {
        secondary_278.bind_horizontal(g_active_menu_input, 21, 0);
        secondary_278.selection = TH105_CLAMP(config_004->volume_bgm_68 / 5, 0, 20);
        sprites_b8[0].set_texture(
            texture_b4, 0, 0,
            static_cast<int>(grid_width_1e0 *
                static_cast<unsigned>(config_004->volume_bgm_68) / 100),
            grid_height_1e4);
        return;
    }
    case 2: {
        secondary_278.bind_horizontal(g_active_menu_input, 21, 0);
        secondary_278.selection = TH105_CLAMP(config_004->volume_se_6c / 5, 0, 20);
        sprites_b8[1].set_texture(
            texture_b4, 0, 0,
            static_cast<int>(grid_width_1e0 *
                static_cast<unsigned>(config_004->volume_se_6c) / 100),
            grid_height_1e4);
        return;
    }
    case 3:
        secondary_278.bind_horizontal(g_active_menu_input, 2, 0);
        secondary_278.selection = !config_004->flag_70;
        return;
    case 4:
        secondary_278.bind_horizontal(g_active_menu_input, 2, 0);
        secondary_278.selection = !config_004->continue_flag_71;
        return;
    default:
        return;
    }
}
}
