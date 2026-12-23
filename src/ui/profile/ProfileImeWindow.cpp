#include "ProfileMenuControllerRuntime.hpp"
#include <stddef.h>
#include "platform/ApplicationStartupData.hpp"
#include "ui/profile/ProfileImeWindow.hpp"

struct HWND__;

namespace th105 {

struct ImeRect { long left, top, right, bottom; };
struct ImePoint { long x, y; };
struct ImeCandidateForm {
    unsigned index, style;
    ImePoint position;
    ImeRect area;
};

extern "C" void *__stdcall ImmGetContext(HWND__ *window);
extern "C" int __stdcall ImmSetCandidateWindow(void *context, const ImeCandidateForm *form);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(HWND__ *window, ImeRect *rect);

void initialize_ime_window_state()
{
    g_profile_menu_controller.ime_context = ImmGetContext(g_main_window);
    ImeRect rect;
    ImeCandidateForm form;
    form.index = 0;
    form.style = 0x80;
    GetWindowRect(g_main_window, &rect);
    form.area.left = 0;
    form.area.top = 0;
    form.area.right = rect.right - rect.left;
    form.area.bottom = rect.bottom - rect.top;
    ImmSetCandidateWindow(g_profile_menu_controller.ime_context, &form);
}

typedef char ImeCandidateSize[sizeof(ImeCandidateForm) == 32 ? 1 : -1];
typedef char ImeCandidateAreaOffset[offsetof(ImeCandidateForm, area) == 16 ? 1 : -1];
}
