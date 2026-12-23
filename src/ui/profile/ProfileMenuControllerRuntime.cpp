#include <string.h>
#include "ProfileMenuControllerRuntime.hpp"
#include "ui/profile/ProfileImeRuntime.hpp"
#include "ui/profile/ProfileMenuControllerRuntime.hpp"

namespace th105 {

enum {
    ImeCompositionString = 0x0008,
    ImeCompositionAttributes = 0x0010,
    ImeCursorPosition = 0x0080,
    ImeResultReading = 0x0200,
    ImeResultString = 0x0800
};

static bool profile_non_lead(unsigned char value)
{
    if (value < 0x81)
        return true;
    if (value < 0xa0)
        return false;
    if (value < 0xe0)
        return true;
    if (value < 0xff)
        return false;
    return true;
}

ProfileMenuControllerRuntime *__cdecl initialize_profile_menu_controller()
{
    g_profile_menu_controller.ime_context = 0;
    g_profile_menu_controller.unread_reset_value = 0;
    g_profile_menu_controller.max_text_bytes = 1023;
    memset(g_profile_menu_controller.edit_text, 0,
        sizeof(g_profile_menu_controller.edit_text));
    memset(g_profile_menu_controller.composition_text, 0,
        sizeof(g_profile_menu_controller.composition_text));
    g_profile_menu_controller.submit_requested = 0;
    g_profile_menu_controller.edit_pending = 0;
    g_profile_menu_controller.composition_pending = 0;
    g_profile_menu_controller.editing = 0;
    return &g_profile_menu_controller;
}

void ProfileMenuControllerRuntime::set_editing(unsigned char enabled)
{
    if (editing == enabled)
        return;
    editing = enabled;
    if (!enabled)
        return;
    memset(edit_text, 0, sizeof(edit_text));
    memset(composition_text, 0, sizeof(composition_text));
    cursor_byte = 0;
}

LONG __cdecl refresh_profile_ime_composition()
{
    if (ImmGetCompositionStringA(
            g_profile_menu_controller.ime_context, ImeResultReading, 0, 0))
        commit_profile_ime_composition();

    LONG length = ImmGetCompositionStringA(
        g_profile_menu_controller.ime_context,
        ImeCompositionString,
        g_profile_menu_controller.composition_text,
        0xff);
    g_profile_menu_controller.composition_text[length] = 0;

    ImmGetCompositionStringA(
        g_profile_menu_controller.ime_context,
        ImeCompositionAttributes,
        g_profile_menu_controller.composition_attributes,
        0xff);

    LONG result = ImmGetCompositionStringA(
        g_profile_menu_controller.ime_context, ImeCursorPosition, 0, 0);
    g_profile_menu_controller.composition_pending = 1;
    return result;
}

void __stdcall insert_profile_input_character(char value)
{
    if (strlen(g_profile_menu_controller.composition_text) != 0)
        return;

    char suffix[1024];
    g_profile_menu_controller.composition_text[1] = 0;
    strcpy_s(suffix, sizeof(suffix),
        &g_profile_menu_controller.edit_text[
            g_profile_menu_controller.cursor_byte]);
    g_profile_menu_controller.edit_text[
        g_profile_menu_controller.cursor_byte++] = value;

    unsigned suffix_length;
    if ((int)(1024 - g_profile_menu_controller.cursor_byte) <
        (int)strlen(suffix))
        suffix_length = 1024 - g_profile_menu_controller.cursor_byte;
    else
        suffix_length = strlen(suffix);
    strncpy_s(
        &g_profile_menu_controller.edit_text[
            g_profile_menu_controller.cursor_byte],
        1024 - g_profile_menu_controller.cursor_byte,
        suffix,
        suffix_length);

    if (g_profile_menu_controller.cursor_byte >
        g_profile_menu_controller.max_text_bytes)
        --g_profile_menu_controller.cursor_byte;

    char last = g_profile_menu_controller.edit_text[
        g_profile_menu_controller.max_text_bytes - 1];
    if (!profile_non_lead(last)) {
        g_profile_menu_controller.edit_text[
            g_profile_menu_controller.max_text_bytes - 1] = 0;
        g_profile_menu_controller.edit_text[
            g_profile_menu_controller.max_text_bytes] = 0;
    } else {
        g_profile_menu_controller.edit_text[
            g_profile_menu_controller.max_text_bytes] = 0;
    }
    g_profile_menu_controller.edit_pending = 1;
}

char *ProfileMenuControllerRuntime::read_edit_text()
{
    edit_pending = 0;
    return edit_text;
}

char *ProfileMenuControllerRuntime::take_composition_update()
{
    if (!composition_pending)
        return 0;
    composition_pending = 0;
    return composition_text;
}

void ProfileMenuControllerRuntime::set_edit_text(const char *text)
{
    strcpy_s(edit_text, sizeof(edit_text), text);
    cursor_byte = 0;
}

void __cdecl delete_profile_input_character()
{
    char current = g_profile_menu_controller.edit_text[
        g_profile_menu_controller.cursor_byte];
    if (!current)
        return;

    char suffix[1024];
    if (!profile_non_lead(current))
        strcpy_s(suffix, sizeof(suffix),
            &g_profile_menu_controller.edit_text[
                g_profile_menu_controller.cursor_byte + 2]);
    else
        strcpy_s(suffix, sizeof(suffix),
            &g_profile_menu_controller.edit_text[
                g_profile_menu_controller.cursor_byte + 1]);
    g_profile_menu_controller.edit_text[
        g_profile_menu_controller.cursor_byte] = 0;

    unsigned copy_length;
    if ((int)(1023 - g_profile_menu_controller.cursor_byte) >=
        (int)(strlen(suffix) + 2))
        copy_length = strlen(suffix) + 2;
    else
        copy_length = 1023 - g_profile_menu_controller.cursor_byte;
    strncpy_s(
        &g_profile_menu_controller.edit_text[
            g_profile_menu_controller.cursor_byte],
        1024 - g_profile_menu_controller.cursor_byte,
        suffix,
        copy_length);

    char last = g_profile_menu_controller.edit_text[
        g_profile_menu_controller.max_text_bytes - 1];
    if (!profile_non_lead(last)) {
        g_profile_menu_controller.edit_text[
            g_profile_menu_controller.max_text_bytes - 1] = 0;
        g_profile_menu_controller.edit_text[
            g_profile_menu_controller.max_text_bytes] = 0;
    } else {
        g_profile_menu_controller.edit_text[
            g_profile_menu_controller.max_text_bytes] = 0;
    }
    g_profile_menu_controller.edit_pending = 1;
}

void __cdecl request_profile_text_submit()
{
    if (!g_profile_menu_controller.edit_pending &&
        !g_profile_menu_controller.composition_pending) {
        memset(g_profile_menu_controller.composition_text,
            0,
            sizeof(g_profile_menu_controller.composition_text));
        g_profile_menu_controller.submit_requested = 1;
    }
}

unsigned char ProfileMenuControllerRuntime::consume_submit_request()
{
    if (submit_requested) {
        submit_requested = 0;
        return 1;
    }
    return 0;
}

} // namespace th105
