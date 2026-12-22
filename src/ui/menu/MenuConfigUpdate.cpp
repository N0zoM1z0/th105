#include "input/InputButtonIndex.hpp"
#include "MenuConfig.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ConfigAudioHelpers.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "config/GameConfig.hpp"
#include "engine/D3DBackend.hpp"
#include "input/MenuInputRuntime.hpp"

#include <windows.h>
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

extern HWND g_main_window;

bool CMenuConfig::update()
{
    guide.update();
    HoldCounters *input = &g_active_menu_input->hold;

    if (setting_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
        refresh_setting_value(setting_cursor.selection);
    } else if (value_cursor.update() && input->vertical == 0) {
        dispatch_indexed_event(SystemSoundCursor);
        switch (setting_cursor.selection) {
        case DIFFICULTY_ROW:
            config->difficulty = value_cursor.selection;
            break;
        case BGM_VOLUME_ROW:
            config->volume_bgm = 5 * value_cursor.selection;
            apply_bgm_percent(config->volume_bgm);
            volume_meters[0].set_texture(
                meter_texture, 0, 0,
                static_cast<int>(
                    meter_texture_width * config->volume_bgm / 100),
                meter_texture_height);
            break;
        case SE_VOLUME_ROW:
            config->volume_se = 5 * value_cursor.selection;
            apply_se_percent(config->volume_se);
            volume_meters[1].set_texture(
                meter_texture, 0, 0,
                static_cast<int>(
                    meter_texture_width * config->volume_se / 100),
                meter_texture_height);
            break;
        case DISPLAY_MODE_ROW:
            config->fullscreen = !config->fullscreen;
            SendMessageA(g_main_window, WM_SYSKEYDOWN, VK_RETURN, 0);
            break;
        case REPLAY_SAVE_ROW:
            config->auto_save_replay = !config->auto_save_replay;
            break;
        default:
            break;
        }
    } else {
        if (input->buttons[InputButtonA] == 1 && setting_cursor.selection == EXIT_ROW) {
            dispatch_indexed_event(SystemSoundConfirm);
            close_config_menu();
            return false;
        }
        if (input->buttons[InputButtonB] == 1 ||
            is_menu_initial_press(ScanEscape, false, false, false)) {
            dispatch_indexed_event(SystemSoundCancel);
            close_config_menu();
            return false;
        }
    }

    for (int i = 0; i < 4; ++i) {
        if (config->difficulty == i)
            difficulty_labels[i]->set_color(0xffffffffu);
        else
            difficulty_labels[i]->set_color(0xff808080u);
    }

    config->fullscreen = (g_d3d_backend.presentation.windowed == 0);
    if (config->fullscreen) {
        meter_and_display_objects[FULLSCREEN_LABEL]->set_color(0xffffffffu);
        meter_and_display_objects[WINDOWED_LABEL]->set_color(0xff808080u);
    } else {
        meter_and_display_objects[FULLSCREEN_LABEL]->set_color(0xff808080u);
        meter_and_display_objects[WINDOWED_LABEL]->set_color(0xffffffffu);
    }
    if (config->auto_save_replay) {
        replay_save_labels[0]->set_color(0xffffffffu);
        replay_save_labels[1]->set_color(0xff808080u);
    } else {
        replay_save_labels[0]->set_color(0xff808080u);
        replay_save_labels[1]->set_color(0xffffffffu);
    }
    return true;
}

} // namespace th105
