#include "input/InputButtonIndex.hpp"
#include "ProfileMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/SystemSounds.hpp"
#include "input/MenuInput.hpp"
#include "ProfileMenuController.hpp"

#include "input/InputManager.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

bool CProfileMenu::update_primary()
{
    HoldCounters *input = &g_active_menu_input->hold;
    guides[GUIDE_ACTION_LIST].visible = true;

    if (cursor.update())
        play_system_sound(SystemSoundCursor);

    if (input->buttons[InputButtonA] == 1) {
        play_system_sound(SystemSoundConfirm);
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
            g_profile_menu_controller.set_editing(true);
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
    } else if (input->buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, false, false, false)) {
        play_system_sound(SystemSoundCancel);
        return false;
    }
    return true;
}

} // namespace th105
