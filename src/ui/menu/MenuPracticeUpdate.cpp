#include "input/InputButtonIndex.hpp"
#include "battle/BattleManagerBase.hpp"
#include "ui/menu/MenuPractice.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/InputManager.hpp"
#include "input/DirectInputScanCodes.hpp"
extern "C" th105::CInputManager *g_active_menu_input;
namespace th105 {
bool CMenuPractice::update()
{
    if (battle->scene_result)
        return true;
    guide.update();
    HoldCounters *input = &g_active_menu_input->hold;
    if (cursors[RowCursor].update()) {
        dispatch_indexed_event(SystemSoundCursor);
        configure_subcursor(cursors[RowCursor].selection);
    } else if (cursors[OptionCursor].update() && !input->vertical) {
        dispatch_indexed_event(SystemSoundCursor);
        int row = cursors[RowCursor].selection;
        if (row >= WeatherRow && row <= RecoveryRow)
            settings->menu_options[row - WeatherRow] = cursors[OptionCursor].selection;
    } else if (input->buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        int row = cursors[RowCursor].selection;
        if (row == ExitToSelectRow)
            battle->scene_result = BattleFrameLeave;
        else if (row == ExitToTitleRow)
            battle->scene_result = BattleFrameQuit;
        else
            return false;
    } else if (input->buttons[InputButtonB] == 1 || is_menu_initial_press(ScanEscape, 0, 0, 0)) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }
    for (int row = SpiritRow; row < ExitToSelectRow; ++row) {
        for (unsigned int i = 0; i < option_items[row].size(); ++i) {
            if (i == static_cast<unsigned int>(settings->menu_options[row - WeatherRow]))
                option_items[row][i]->set_color(0xffffffffu);
            else
                option_items[row][i]->set_color(0xff808080u);
        }
    }
    return true;
}
}
