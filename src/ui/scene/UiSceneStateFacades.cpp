#include "ui/select/UiSelectionState.hpp"

namespace th105 {

void __cdecl install_menu_object(void *menu)
{
    push_ui_selection_menu(static_cast<Menu *>(menu));
}

extern "C" void __cdecl clear_menu_objects()
{
    trim_profile_ui_menu_stack();
}

void __cdecl set_ui_selection_state_tracking_facade(char enabled)
{
    set_ui_selection_state_tracking(enabled);
}

} // namespace th105
