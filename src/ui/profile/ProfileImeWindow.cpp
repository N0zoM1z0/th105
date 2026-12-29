#include "ProfileMenuController.hpp"
#include <stddef.h>
#include "platform/ApplicationStartupData.hpp"
#include "ui/profile/ProfileImeWindow.hpp"
#include <windows.h>
#include <imm.h>

struct HWND__;

namespace th105 {

void initialize_ime_window_state()
{
    g_profile_menu_controller.ime_context = ImmGetContext(g_main_window);
    RECT rect;
    CANDIDATEFORM form;
    form.dwIndex = 0;
    form.dwStyle = CFS_EXCLUDE;
    GetWindowRect(g_main_window, &rect);
    form.rcArea.left = 0;
    form.rcArea.top = 0;
    form.rcArea.right = rect.right - rect.left;
    form.rcArea.bottom = rect.bottom - rect.top;
    ImmSetCandidateWindow(g_profile_menu_controller.ime_context, &form);
}

}
