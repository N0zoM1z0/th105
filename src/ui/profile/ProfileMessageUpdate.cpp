#include "input/InputButtonIndex.hpp"
#include "ProfileUiInfrastructure.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/SystemSounds.hpp"
#include "input/MenuInput.hpp"
#include "ui/menu/Menu.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

static void hide_message()
{
    g_profile_message_main->enabled = false;
    g_profile_second_choice_selected->enabled = false;
    g_profile_first_choice_idle->enabled = false;
    g_profile_first_choice_selected->enabled = false;
    g_profile_second_choice_idle->enabled = false;
}
int Menu::update_profile_message()
{
    if (g_profile_message_cursor.update()) {
        play_system_sound(SystemSoundCursor);
        if (g_profile_message_cursor.selection == 0) {
            g_profile_second_choice_selected->enabled = false;
            g_profile_first_choice_idle->enabled = false;
            g_profile_first_choice_selected->enabled = true;
            g_profile_second_choice_idle->enabled = true;
        } else {
            g_profile_second_choice_selected->enabled = true;
            g_profile_first_choice_idle->enabled = true;
            g_profile_first_choice_selected->enabled = false;
            g_profile_second_choice_idle->enabled = false;
        }
    } else if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
        play_system_sound(SystemSoundConfirm);
        hide_message();
        return (g_profile_message_cursor.selection != 0) + MESSAGE_FIRST_CHOICE;
    } else if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, false, false, false)) {
        play_system_sound(SystemSoundCancel);
        hide_message();
        return MESSAGE_CANCELLED;
    }
    return MESSAGE_PENDING;
}
}
