#include "ui/select/UiSelectionState.hpp"
#include "ui/menu/Menu.hpp"

namespace th105 {

// Native CRT entry: 0x006C034C calls 0x006BED50 on the list at
// 0x006FD288. Its size field at +8 is the profile selection depth.
UiSelectionMenuStack g_ui_selection_menu_stack;
unsigned char g_ui_selection_active;
unsigned char g_ui_selection_snapshot;
unsigned char g_ui_selection_fade;
extern "C" { CInputManager *g_active_menu_input; }

void push_ui_selection_menu(Menu *menu)
{
    g_ui_selection_menu_stack.push_back(menu);
}

} // namespace th105
