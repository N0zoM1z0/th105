#pragma once

#include <list>

class CInputManager;

namespace th105 {

class Menu;
typedef std::list<Menu *> UiSelectionMenuStack;

extern UiSelectionMenuStack g_ui_selection_menu_stack;
extern unsigned char g_ui_selection_active;
extern unsigned char g_ui_selection_snapshot;
extern unsigned char g_ui_selection_fade;
extern "C" CInputManager *g_active_menu_input;

extern "C" bool __cdecl has_ui_selection_state_changed();
extern "C" void __cdecl set_ui_selection_state_tracking(char enabled);
extern "C" void __cdecl clear_menu_objects();
void __cdecl set_ui_selection_state_tracking_facade(char enabled);
void __cdecl install_menu_object(void *menu);
void push_ui_selection_menu(Menu *menu);
void __cdecl trim_profile_ui_menu_stack();
void __cdecl pop_profile_ui_menu_43ff40();
void __cdecl update_profile_ui_selection();

} // namespace th105
