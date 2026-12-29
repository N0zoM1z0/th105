#include "ReplayMenu.hpp"
#include "input/MenuInput.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

bool CMenuReplay::update()
{
    guides[ACTION_GUIDE].update();
    guides[BROWSE_GUIDE].update();
    if (view == CHOOSE_ACTION) {
        guides[ACTION_GUIDE].visible = true;
        guides[BROWSE_GUIDE].visible = false;
    } else {
        guides[ACTION_GUIDE].visible = false;
        guides[BROWSE_GUIDE].visible = true;
    }

    if (is_menu_initial_press(ScanEscape, false, false, false))
        return false;

    switch (view) {
    case CHOOSE_ACTION:
        return update_mode_state();
    case BROWSE_REPLAYS:
        return update_browse_state();
    case DELETE_REPLAYS:
        return update_delete_state();
    default:
        return true;
    }
}

} // namespace th105
