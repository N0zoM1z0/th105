#include "ui/select/UiSelectionState.hpp"
#include "ui/menu/Menu.hpp"
#include "input/MenuInputRuntime.hpp"

namespace th105 {

void __cdecl update_profile_ui_selection()
{
    if (g_ui_selection_menu_stack.size() - g_ui_selection_snapshot != 0) {
        if (g_ui_selection_fade < 255)
            g_ui_selection_fade += 15;
    } else if (g_ui_selection_fade != 0) {
        g_ui_selection_fade -= 15;
    }
    if (g_ui_selection_menu_stack.size() != 0) {
        if (g_ui_selection_active) {
            if (!g_active_menu_input->hold.buttons[0] && !g_active_menu_input->hold.buttons[1] &&
                !is_menu_initial_press(1, false, false, false)) {
                pop_profile_ui_menu();
                g_ui_selection_active = 0;
            }
        } else if (g_ui_selection_snapshot < g_ui_selection_menu_stack.size() && g_scene_mode == 22) {
            if (!g_ui_selection_menu_stack.back()->update())
                g_ui_selection_active = 1;
        }
    }
}

} // namespace th105
