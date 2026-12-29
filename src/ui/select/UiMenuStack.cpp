#include "ui/select/UiMenuStackControl.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/select/UiMenuStack.hpp"

namespace th105 {

// The list at 0x006FD288, built by the CRT; its size at +8 is the profile
// selection depth.
UiMenuStack g_ui_menu_stack;
unsigned char g_ui_menu_close_pending;
unsigned char g_ui_suspended_menu_count;
unsigned char g_ui_menu_fade;
extern "C" {
CInputManager *g_active_menu_input;
}

void push_ui_menu(Menu *menu)
{
    g_ui_menu_stack.push_back(menu);
}

} // namespace th105
