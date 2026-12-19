#include "ProfileUiInfrastructure.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/menu/Menu.hpp"

namespace th105 {

int Menu::update_profile_confirmation()
{
    CInputManager *input = g_active_menu_input;
    if (input->hold.buttons[0] == 1) {
        dispatch_indexed_event(0x28);
        th105::g_profile_message_main->enabled = false;
        return 1;
    }
    if (input->hold.buttons[1] == 1 ||
        is_menu_initial_press(1, false, false, false)) {
        dispatch_indexed_event(0x29);
        th105::g_profile_message_main->enabled = false;
        return 2;
    }
    return 0;
}

} // namespace th105
