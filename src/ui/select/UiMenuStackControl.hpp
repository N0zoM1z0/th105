#pragma once

#include <list>

class CInputManager;

namespace th105 {

class Menu;
typedef std::list<Menu *> UiMenuStack;

extern UiMenuStack g_ui_menu_stack;
extern unsigned char g_ui_menu_close_pending;
extern unsigned char g_ui_suspended_menu_count;
extern unsigned char g_ui_menu_fade;
extern "C" CInputManager *g_active_menu_input;

extern "C" bool __cdecl has_menu_above_suspended();
extern "C" void __cdecl set_menu_stack_suspended(char enabled);
extern "C" void __cdecl clear_menu_objects();
void __cdecl set_menu_stack_suspended_facade(char enabled);
void __cdecl install_menu_object(void *menu);
void push_ui_menu(Menu *menu);
void __cdecl trim_profile_ui_menu_stack();
void __cdecl pop_profile_ui_menu();
void __cdecl update_ui_menu_stack();

} // namespace th105
