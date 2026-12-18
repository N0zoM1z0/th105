#include "ui/select/UiSelectionState.hpp"
#include "ui/menu/Menu.hpp"

namespace th105 {

extern "C" bool __cdecl has_ui_selection_state_changed()
{
    return g_ui_selection_menu_stack.size() - g_ui_selection_snapshot > 0;
}

extern "C" void __cdecl set_ui_selection_state_tracking(char enabled)
{
    if (enabled) {
        g_ui_selection_snapshot = static_cast<unsigned char>(g_ui_selection_menu_stack.size());
        g_ui_selection_fade = 0;
        return;
    }

    g_ui_selection_snapshot = 0;
    g_ui_selection_fade = 0xff;
    if (g_ui_selection_menu_stack.size() == 0)
        return;

    g_ui_selection_menu_stack.back()->unknown_menu_method();
}

} // namespace th105
