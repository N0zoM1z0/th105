#include "ui/UiSelectionState.hpp"
#include "ui/Menu.hpp"

namespace th105 {

void __cdecl pop_profile_ui_menu_43ff40()
{
    Menu *menu = g_ui_selection_menu_stack.back();
    if (menu != 0)
        delete menu;
    g_ui_selection_menu_stack.pop_back();
}

} // namespace th105
