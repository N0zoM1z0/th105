#include "ProfileMenuController.cpp"
#include "ui/profile/ProfileIme.hpp"
#include <windows.h>
#include <imm.h>
namespace th105 {

// WM_IME_NOTIFY commands whose default windows the menu suppresses.
enum {
    ImeCloseStatusWindow = 1,
    ImeOpenStatusWindow = 2,
    ImeChangeCandidate = 3,
    ImeCloseCandidate = 4,
    ImeOpenCandidate = 5,
};

static const unsigned DefaultImeUiFlags = 0xc000000fu;

void __cdecl commit_profile_ime_composition()
{
    LONG length = ImmGetCompositionStringA(g_profile_menu_controller.ime_context, ImeResultString,
                                           g_profile_menu_controller.composition_text, 0xff);
    g_profile_menu_controller.composition_text[length] = 0;
    char suffix[1024];
    strcpy_s(suffix, sizeof(suffix),
             &g_profile_menu_controller.edit_text[g_profile_menu_controller.cursor_byte]);
    unsigned count;
    if (int(1024 - g_profile_menu_controller.cursor_byte) <
        (int)strlen(g_profile_menu_controller.composition_text))
        count = 1024 - g_profile_menu_controller.cursor_byte;
    else
        count = strlen(g_profile_menu_controller.composition_text);
    strncpy_s(&g_profile_menu_controller.edit_text[g_profile_menu_controller.cursor_byte],
              1024 - g_profile_menu_controller.cursor_byte,
              g_profile_menu_controller.composition_text, count);
    g_profile_menu_controller.cursor_byte += length;
    if (int(1024 - g_profile_menu_controller.cursor_byte) < (int)strlen(suffix))
        count = 1024 - g_profile_menu_controller.cursor_byte;
    else
        count = strlen(suffix);
    strncpy_s(&g_profile_menu_controller.edit_text[g_profile_menu_controller.cursor_byte],
              1024 - g_profile_menu_controller.cursor_byte, suffix, count);
    if (g_profile_menu_controller.cursor_byte > g_profile_menu_controller.max_text_bytes)
        g_profile_menu_controller.cursor_byte -= length;
    char *const last =
        &g_profile_menu_controller.edit_text[g_profile_menu_controller.max_text_bytes - 1];
    if (!is_single_byte_character(*last)) {
        *last = 0;
        g_profile_menu_controller.edit_text[g_profile_menu_controller.max_text_bytes] = 0;
    } else
        last[1] = 0;
    memset(g_profile_menu_controller.composition_text, 0,
           sizeof(g_profile_menu_controller.composition_text));
    g_profile_menu_controller.edit_pending = 1;
}
static void __stdcall move_profile_input_cursor(int direction)
{
    if (direction < 0) {
        if (g_profile_menu_controller.cursor_byte < 2)
            g_profile_menu_controller.cursor_byte = 0;
        else if (!is_single_byte_character(
                     g_profile_menu_controller
                         .edit_text[g_profile_menu_controller.cursor_byte - 2]))
            g_profile_menu_controller.cursor_byte -= 2;
        else
            --g_profile_menu_controller.cursor_byte;
    } else if (direction > 0 &&
               g_profile_menu_controller.edit_text[g_profile_menu_controller.cursor_byte]) {
        if (g_profile_menu_controller.cursor_byte >= 1022)
            g_profile_menu_controller.cursor_byte = 1023;
        if (!is_single_byte_character(
                g_profile_menu_controller.edit_text[g_profile_menu_controller.cursor_byte]))
            g_profile_menu_controller.cursor_byte += 2;
        else
            ++g_profile_menu_controller.cursor_byte;
        if (g_profile_menu_controller.cursor_byte > g_profile_menu_controller.max_text_bytes)
            g_profile_menu_controller.cursor_byte = g_profile_menu_controller.max_text_bytes;
    }
}
static bool __stdcall process_ime_window_message(::HWND window, UINT message, WPARAM wparam,
                                                 LPARAM lparam)
{
    if (!g_profile_menu_controller.editing)
        return false;
    switch (message) {
    case WM_IME_STARTCOMPOSITION:
    case WM_IME_COMPOSITION:
        if (lparam & ImeCompositionString)
            refresh_profile_ime_composition();
        return true;
    case WM_CHAR:
        switch (wparam) {
        case '\b':
        case '\t':
            return true;
        case '\x1b':
            g_profile_menu_controller.editing = 0;
            return true;
        case '\r':
            request_profile_text_submit();
            break;
        default:
            insert_profile_input_character(static_cast<char>(wparam));
            break;
        }
        break;
    case WM_KEYDOWN:
        switch (wparam) {
        case VK_RETURN:
            request_profile_text_submit();
            return true;
        case VK_LEFT:
            move_profile_input_cursor(-1);
            return true;
        case VK_RIGHT:
            move_profile_input_cursor(1);
            return true;
        case VK_BACK:
            if (g_profile_menu_controller.cursor_byte > 0) {
                move_profile_input_cursor(-1);
                delete_profile_input_character();
            }
            return true;
        case VK_DELETE:
            delete_profile_input_character();
            return true;
        default:
            unsigned short output[10];
            memset(output, 0, sizeof(output));
            if (ToAscii(wparam, lparam >> 16, 0, output, 1) > 0)
                return false;
            return true;
        }
    case WM_IME_ENDCOMPOSITION:
        commit_profile_ime_composition();
        return true;
    case WM_IME_SETCONTEXT:
        DefWindowProcA(window, WM_IME_SETCONTEXT, wparam, lparam & ~DefaultImeUiFlags);
        return true;
    case WM_IME_NOTIFY:
        switch (wparam) {
        case ImeCloseStatusWindow:
        case ImeOpenStatusWindow:
        case ImeChangeCandidate:
        case ImeCloseCandidate:
        case ImeOpenCandidate:
            return true;
        }
        break;
    }
    return false;
}
}