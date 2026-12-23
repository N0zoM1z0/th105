// The profile input code declares its own IMM imports.
#define NOIME
#include <windows.h>
#undef NOIME

#include "platform/ApplicationState.hpp"
#include "engine/D3DBackend.hpp"
#include "ui/profile/ProfileIme.cpp"
#include "engine/D3DBackendReset.hpp"
#include "platform/ApplicationWindowMessages.hpp"

namespace th105 {

static bool __stdcall change_application_window_mode(ApplicationState *owner,
                                                     bool expected_current_fullscreen)
{
    bool was_fullscreen = !g_d3d_backend.presentation.windowed;
    if (!expected_current_fullscreen) {
        if (was_fullscreen)
            return false;
    } else if (!was_fullscreen)
        return false;
    EnterCriticalSection(&owner->scene_lock.native);
    toggle_application_window_mode();
    LeaveCriticalSection(&owner->scene_lock.native);
    if (owner->options.cursor_visible) {
        if (!was_fullscreen) {
            if (!g_d3d_backend.presentation.windowed) {
                ShowCursor(0);
                return false;
            }
        } else if (g_d3d_backend.presentation.windowed) {
            ShowCursor(1);
            return true;
        }
    }
    // This fallback reports the inverse of the old mode even if Reset failed.
    return !was_fullscreen;
}

LRESULT __stdcall dispatch_application_window_message(ApplicationState *owner, ::HWND window,
                                                      UINT message, WPARAM wparam, LPARAM lparam)
{
    if (owner->options.ime_enabled && process_ime_window_message(window, message, wparam, lparam))
        return 0;
    switch (message) {
    case WM_CREATE:
    case WM_QUIT:
    case WM_SYSKEYUP:
    case WM_IME_NOTIFY:
        return 0;
    case WM_DESTROY:
        g_application_state.running = false;
        PostQuitMessage(0);
        return 0;
    case WM_SYSKEYDOWN:
        switch (wparam) {
        case VK_F4:
            return DefWindowProcA(window, message, wparam, lparam);
        case VK_RETURN:
            change_application_window_mode(owner, !g_d3d_backend.presentation.windowed);
            return 0;
        default:
            return 0;
        }
    case WM_SYSCOMMAND:
        switch (wparam) {
        case SC_SCREENSAVE:
        case SC_MONITORPOWER:
            return 1;
        default:
            return DefWindowProcA(window, message, wparam, lparam);
        }
    default:
        return DefWindowProcA(window, message, wparam, lparam);
    }
}

extern "C" LRESULT __stdcall application_window_proc(::HWND window, UINT message, WPARAM wparam,
                                                     LPARAM lparam)
{
    return dispatch_application_window_message(&g_application_state, window, message, wparam,
                                               lparam);
}

} // namespace th105
