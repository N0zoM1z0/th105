#include "input/InputButtonIndex.hpp"
#include "ProfileUiInfrastructure.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/menu/Menu.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

int Menu::update_profile_confirmation()
{
    CInputManager *input = g_active_menu_input;
    if (input->hold.buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        th105::g_profile_message_main->enabled = false;
        return MESSAGE_ACKNOWLEDGED;
    }
    if (input->hold.buttons[InputButtonB] == 1 ||
        is_menu_initial_press(ScanEscape, false, false, false)) {
        dispatch_indexed_event(SystemSoundCancel);
        th105::g_profile_message_main->enabled = false;
        return MESSAGE_CANCELLED;
    }
    return MESSAGE_PENDING;
}

} // namespace th105
