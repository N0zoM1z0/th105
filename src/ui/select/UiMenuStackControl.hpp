#pragma once

#include <list>
#include "input/MenuInputRuntime.hpp"
#include "ui/profile/ProfileUiPop.hpp"
#include "ui/profile/ProfileUiTrim.hpp"
#include "ui/profile/UiMenuStackUpdate.hpp"
#include "ui/scene/UiSceneStateFacades.hpp"
#include "ui/select/UiMenuStack.hpp"

class CInputManager;

namespace th105 {

class Menu;
typedef std::list<Menu *> UiMenuStack;

extern UiMenuStack g_ui_menu_stack;
extern unsigned char g_ui_menu_close_pending;
extern unsigned char g_ui_suspended_menu_count;
extern unsigned char g_ui_menu_fade;

extern "C" bool __cdecl has_menu_above_suspended();
extern "C" void __cdecl set_menu_stack_suspended(char enabled);
} // namespace th105
