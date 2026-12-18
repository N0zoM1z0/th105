#include "MenuConfig.hpp"
#include "ConfigAudioHelpers.hpp"
#include "UiPrimitives.hpp"
#include "UiSelectionState.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "config/GameConfig.hpp"
#include "engine/D3DBackend.hpp"
#include "input/MenuInputRuntime.hpp"

#include <windows.h>

namespace th105 {

extern HWND g_main_window;

bool CMenuConfig::update()
{
    guide.update();
    HoldCounters *input = &g_active_menu_input->hold;

    if (primary_264.update()) {
        dispatch_indexed_event(0x27);
        update_secondary_for_primary(primary_264.selection);
    } else if (secondary.update() && input->vertical == 0) {
        dispatch_indexed_event(0x27);
        switch (primary_264.selection) {
        case 0:
            config_004->difficulty = secondary.selection;
            break;
        case 1:
            config_004->volume_bgm = 5 * secondary.selection;
            apply_bgm_percent(config_004->volume_bgm);
            sprites[0].set_texture(
                texture, 0, 0,
                static_cast<int>(
                    grid_width * config_004->volume_bgm / 100),
                grid_height);
            break;
        case 2:
            config_004->volume_se = 5 * secondary.selection;
            apply_se_percent(config_004->volume_se);
            sprites[1].set_texture(
                texture, 0, 0,
                static_cast<int>(
                    grid_width * config_004->volume_se / 100),
                grid_height);
            break;
        case 3:
            config_004->flag_70 = !config_004->flag_70;
            SendMessageA(g_main_window, 0x104, 0x0d, 0);
            break;
        case 4:
            config_004->continue_flag = !config_004->continue_flag;
            break;
        default:
            break;
        }
    } else {
        if (input->buttons[0] == 1 && primary_264.selection == 5) {
            dispatch_indexed_event(0x28);
            close_config_menu();
            return false;
        }
        if (input->buttons[1] == 1 ||
            is_menu_initial_press(1, false, false, false)) {
            dispatch_indexed_event(0x29);
            close_config_menu();
            return false;
        }
    }

    for (int i = 0; i < 4; ++i) {
        if (config_004->difficulty == i)
            option_objects[i]->set_color(0xffffffffu);
        else
            option_objects[i]->set_color(0xff808080u);
    }

    config_004->flag_70 = (g_d3d_backend.presentation.windowed == 0);
    if (config_004->flag_70) {
        window_objects[2]->set_color(0xffffffffu);
        window_objects[3]->set_color(0xff808080u);
    } else {
        window_objects[2]->set_color(0xff808080u);
        window_objects[3]->set_color(0xffffffffu);
    }
    if (config_004->continue_flag) {
        option_toggle_objects[0]->set_color(0xffffffffu);
        option_toggle_objects[1]->set_color(0xff808080u);
    } else {
        option_toggle_objects[0]->set_color(0xff808080u);
        option_toggle_objects[1]->set_color(0xffffffffu);
    }
    return true;
}

} // namespace th105
