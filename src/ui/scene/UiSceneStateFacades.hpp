#pragma once

namespace th105 {
extern "C" void __cdecl clear_menu_objects();
void __cdecl install_menu_object(void *object);
void __cdecl set_menu_stack_suspended_facade(char enabled);
} // namespace th105
