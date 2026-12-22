#include "input/InputButtonIndex.hpp"
#include "ProfileMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ProfileMenuControllerRuntime.hpp"

#include "input/InputManager.hpp"
#include "input/DirectInputScanCodes.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

bool CProfileMenu::update_primary()
{
    HoldCounters *input = &g_active_menu_input->hold;
    guides[GUIDE_ACTION_LIST].visible = true;

    if (cursor.update())
        dispatch_indexed_event(SystemSoundCursor);

    if (input->buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        phase = PHASE_BEGIN;
        switch (cursor.selection) {
        case ROW_EDIT_DECK:
            operation = OP_EDIT_DECK;
            break;
        case ROW_CONFIGURE_KEYS:
            operation = OP_CONFIGURE_KEYS;
            break;
        case ROW_CREATE:
            operation = OP_CREATE;
            label->enabled = true;
            g_profile_menu_controller.set_editing(1);
            break;
        case ROW_COPY:
            operation = OP_COPY;
            break;
        case ROW_DELETE:
            operation = OP_DELETE;
            break;
        case ROW_RENAME:
            operation = OP_RENAME;
            break;
        case ROW_EXIT:
            return false;
        }
    } else if (input->buttons[InputButtonB] == 1 || is_menu_initial_press(ScanEscape, 0, 0, 0)) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }
    return true;
}

} // namespace th105
