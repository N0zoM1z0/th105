#include "ui/select/UiMenuStackControl.hpp"
#include "ui/scene/UiSceneStateFacades.hpp"

namespace th105 {

void __cdecl install_menu_object(void *menu)
{
    push_ui_menu(static_cast<Menu *>(menu));
}

extern "C" void __cdecl clear_menu_objects()
{
    trim_profile_ui_menu_stack();
}

void __cdecl set_menu_stack_suspended_facade(char enabled)
{
    set_menu_stack_suspended(enabled);
}

} // namespace th105
