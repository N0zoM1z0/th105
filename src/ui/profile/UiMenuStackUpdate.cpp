#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "ui/menu/Menu.hpp"
#include "input/MenuInput.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "ui/profile/UiMenuStackUpdate.hpp"

namespace th105 {

void __cdecl update_ui_menu_stack()
{
    if (g_ui_menu_stack.size() - g_ui_suspended_menu_count != 0) {
        if (g_ui_menu_fade < 255)
            g_ui_menu_fade += 15;
    } else if (g_ui_menu_fade != 0) {
        g_ui_menu_fade -= 15;
    }
    if (g_ui_menu_stack.size() != 0) {
        if (g_ui_menu_close_pending) {
            if (!g_active_menu_input->hold.buttons[InputButtonA] &&
                !g_active_menu_input->hold.buttons[InputButtonB] &&
                !is_menu_initial_press(ScanEscape, false, false, false)) {
                pop_profile_ui_menu();
                g_ui_menu_close_pending = 0;
            }
        } else if (g_ui_suspended_menu_count < g_ui_menu_stack.size() &&
                   g_scene_mode == SceneNoRequest) {
            if (!g_ui_menu_stack.back()->update())
                g_ui_menu_close_pending = 1;
        }
    }
}

} // namespace th105
