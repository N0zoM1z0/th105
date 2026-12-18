#include "ui/select/UiSelectionState.hpp"
#include "ui/menu/Menu.hpp"

namespace th105 {

void __cdecl trim_profile_ui_menu_stack()
{
    unsigned char remove_count = static_cast<unsigned char>(
        static_cast<unsigned char>(g_ui_selection_menu_stack.size()) -
        g_ui_selection_snapshot);
    while (remove_count != 0) {
        Menu *menu = g_ui_selection_menu_stack.back();
        if (menu != 0)
            delete menu;
        g_ui_selection_menu_stack.pop_back();
        --remove_count;
    }
    if (g_ui_selection_menu_stack.empty()) {
        g_ui_selection_fade = 0;
        g_ui_selection_active = 0;
    }
}

} // namespace th105
