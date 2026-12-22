#include "ui/select/UiMenuStackControl.hpp"
#include "ui/menu/Menu.hpp"

namespace th105 {

extern "C" bool __cdecl has_menu_above_suspended()
{
    return g_ui_menu_stack.size() - g_ui_suspended_menu_count > 0;
}

extern "C" void __cdecl set_menu_stack_suspended(char enabled)
{
    if (enabled) {
        g_ui_suspended_menu_count = static_cast<unsigned char>(g_ui_menu_stack.size());
        g_ui_menu_fade = 0;
        return;
    }

    g_ui_suspended_menu_count = 0;
    g_ui_menu_fade = 0xff;
    if (g_ui_menu_stack.size() == 0)
        return;

    g_ui_menu_stack.back()->on_resume();
}

} // namespace th105
