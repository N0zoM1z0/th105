#include "ui/select/UiMenuStackControl.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/profile/ProfileUiPop.hpp"

namespace th105 {

void __cdecl pop_profile_ui_menu()
{
    Menu *menu = g_ui_menu_stack.back();
    if (menu != 0)
        delete menu;
    g_ui_menu_stack.pop_back();
}

} // namespace th105
