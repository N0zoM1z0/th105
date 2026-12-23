#include "input/InputButtonIndex.hpp"
#include "ProfileUiInfrastructure.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/SystemSounds.hpp"
#include "input/MenuInput.hpp"
#include "ui/menu/Menu.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

int Menu::update_profile_confirmation()
{
    if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
        play_system_sound(SystemSoundConfirm);
        th105::g_profile_message_main->enabled = false;
        return MESSAGE_ACKNOWLEDGED;
    }
    if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
        is_menu_initial_press(ScanEscape, false, false, false)) {
        play_system_sound(SystemSoundCancel);
        th105::g_profile_message_main->enabled = false;
        return MESSAGE_CANCELLED;
    }
    return MESSAGE_PENDING;
}

} // namespace th105
