#include "input/InputButtonIndex.hpp"
#include "ProfileUiInfrastructure.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInput.hpp"
#include "ui/menu/Menu.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

static void hide_message()
{
    g_profile_message_main->enabled = false;
    g_profile_message_choice_b->enabled = false;
    g_profile_message_choice_c->enabled = false;
    g_profile_message_choice_a->enabled = false;
    g_profile_message_choice_d->enabled = false;
}
int Menu::update_profile_message()
{
    if (g_profile_message_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
        if (g_profile_message_cursor.selection == 0) {
            g_profile_message_choice_b->enabled = false;
            g_profile_message_choice_c->enabled = false;
            g_profile_message_choice_a->enabled = true;
            g_profile_message_choice_d->enabled = true;
        } else {
            g_profile_message_choice_b->enabled = true;
            g_profile_message_choice_c->enabled = true;
            g_profile_message_choice_a->enabled = false;
            g_profile_message_choice_d->enabled = false;
        }
    } else if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        hide_message();
        return (g_profile_message_cursor.selection != 0) + MESSAGE_FIRST_CHOICE;
    } else if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, false, false, false)) {
        dispatch_indexed_event(SystemSoundCancel);
        hide_message();
        return MESSAGE_CANCELLED;
    }
    return MESSAGE_PENDING;
}
}
