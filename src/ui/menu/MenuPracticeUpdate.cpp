#include "input/InputButtonIndex.hpp"
#include "battle/BattleManagerBase.hpp"
#include "ui/menu/MenuPractice.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/SystemSounds.hpp"
#include "input/MenuInput.hpp"
#include "input/InputManager.hpp"
#include "input/DirectInputScanCodes.hpp"
namespace th105 {
bool CMenuPractice::update()
{
    if (battle->scene_result)
        return true;
    guide.update();
    HoldCounters *input = &g_active_menu_input->hold;
    if (cursors[RowCursor].update()) {
        play_system_sound(SystemSoundCursor);
        configure_subcursor(cursors[RowCursor].selection);
    } else if (cursors[OptionCursor].update() && !input->vertical) {
        play_system_sound(SystemSoundCursor);
        int row = cursors[RowCursor].selection;
        if (row >= WeatherRow && row <= RecoveryRow)
            settings->menu_options[row - WeatherRow] = cursors[OptionCursor].selection;
    } else if (input->buttons[InputButtonA] == 1) {
        play_system_sound(SystemSoundConfirm);
        int row = cursors[RowCursor].selection;
        if (row == ExitToSelectRow)
            battle->scene_result = BattleFrameLeave;
        else if (row == ExitToTitleRow)
            battle->scene_result = BattleFrameQuit;
        else
            return false;
    } else if (input->buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, false, false, false)) {
        play_system_sound(SystemSoundCancel);
        return false;
    }
    for (int row = SpiritRow; row < ExitToSelectRow; ++row) {
        for (unsigned int i = 0; i < option_items[row].size(); ++i) {
            if (i == settings->menu_options[row - WeatherRow])
                option_items[row][i]->set_color(0xffffffffu);
            else
                option_items[row][i]->set_color(0xff808080u);
        }
    }
    return true;
}
}
