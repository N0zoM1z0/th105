#include <string.h>
#include "ProfileMenuControllerRuntime.hpp"

namespace th105 {

void __cdecl commit_profile_ime_composition();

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
    g_profile_menu_controller.unknown_004 = 0;
    g_profile_menu_controller.max_length = 1023;
    memset(g_profile_menu_controller.primary, 0,
        sizeof(g_profile_menu_controller.primary));
    memset(g_profile_menu_controller.composition, 0,
        sizeof(g_profile_menu_controller.composition));
    g_profile_menu_controller.reset = 0;
    g_profile_menu_controller.primary_pending = 0;
    g_profile_menu_controller.secondary_pending = 0;
    g_profile_menu_controller.mode_a0f = 0;
    return &g_profile_menu_controller;
}

void ProfileMenuControllerRuntime::set_mode(unsigned char mode)
{
    if (mode_a0f == mode)
        return;
    mode_a0f = mode;
    if (!mode)
        return;
    memset(primary, 0, sizeof(primary));
    memset(composition, 0, sizeof(composition));
    cursor_a10 = 0;
}

LONG __cdecl refresh_profile_ime_composition()
{
    if (ImmGetCompositionStringA(
            g_profile_menu_controller.ime_context, 0x200, 0, 0))
        commit_profile_ime_composition();

    LONG length = ImmGetCompositionStringA(
        g_profile_menu_controller.ime_context,
        8,
        g_profile_menu_controller.composition,
        0xff);
    g_profile_menu_controller.composition[length] = 0;

    ImmGetCompositionStringA(
        g_profile_menu_controller.ime_context,
        0x10,
        g_profile_menu_controller.attributes,
        0xff);

    LONG result = ImmGetCompositionStringA(
        g_profile_menu_controller.ime_context, 0x80, 0, 0);
    g_profile_menu_controller.secondary_pending = 1;
    return result;
}

void __stdcall insert_profile_input_character(char value)
{
    if (strlen(g_profile_menu_controller.composition) != 0)
        return;

    char suffix[1024];
    g_profile_menu_controller.composition[1] = 0;
    strcpy_s(suffix, sizeof(suffix),
        &g_profile_menu_controller.primary[
            g_profile_menu_controller.cursor_a10]);
    g_profile_menu_controller.primary[
        g_profile_menu_controller.cursor_a10++] = value;

    unsigned suffix_length;
    if ((int)(1024 - g_profile_menu_controller.cursor_a10) <
        (int)strlen(suffix))
        suffix_length = 1024 - g_profile_menu_controller.cursor_a10;
    else
        suffix_length = strlen(suffix);
    strncpy_s(
        &g_profile_menu_controller.primary[
            g_profile_menu_controller.cursor_a10],
        1024 - g_profile_menu_controller.cursor_a10,
        suffix,
        suffix_length);

    if (g_profile_menu_controller.cursor_a10 >
        g_profile_menu_controller.max_length)
        --g_profile_menu_controller.cursor_a10;

    char last = g_profile_menu_controller.primary[
        g_profile_menu_controller.max_length - 1];
    if (!profile_non_lead(last)) {
        g_profile_menu_controller.primary[
            g_profile_menu_controller.max_length - 1] = 0;
        g_profile_menu_controller.primary[
            g_profile_menu_controller.max_length] = 0;
    } else {
        g_profile_menu_controller.primary[
            g_profile_menu_controller.max_length] = 0;
    }
    g_profile_menu_controller.primary_pending = 1;
}

char *ProfileMenuControllerRuntime::take_primary_text()
{
    primary_pending = 0;
    return primary;
}

char *ProfileMenuControllerRuntime::take_secondary_text()
{
    if (!secondary_pending)
        return 0;
    secondary_pending = 0;
    return composition;
}

void ProfileMenuControllerRuntime::select_profile(const char *text)
{
    strcpy_s(primary, sizeof(primary), text);
    cursor_a10 = 0;
}

void __cdecl delete_profile_input_character()
{
    char current = g_profile_menu_controller.primary[
        g_profile_menu_controller.cursor_a10];
    if (!current)
        return;

    char suffix[1024];
    if (!profile_non_lead(current))
        strcpy_s(suffix, sizeof(suffix),
            &g_profile_menu_controller.primary[
                g_profile_menu_controller.cursor_a10 + 2]);
    else
        strcpy_s(suffix, sizeof(suffix),
            &g_profile_menu_controller.primary[
                g_profile_menu_controller.cursor_a10 + 1]);
    g_profile_menu_controller.primary[
        g_profile_menu_controller.cursor_a10] = 0;

    unsigned copy_length;
    if ((int)(1023 - g_profile_menu_controller.cursor_a10) >=
        (int)(strlen(suffix) + 2))
        copy_length = strlen(suffix) + 2;
    else
        copy_length = 1023 - g_profile_menu_controller.cursor_a10;
    strncpy_s(
        &g_profile_menu_controller.primary[
            g_profile_menu_controller.cursor_a10],
        1024 - g_profile_menu_controller.cursor_a10,
        suffix,
        copy_length);

    char last = g_profile_menu_controller.primary[
        g_profile_menu_controller.max_length - 1];
    if (!profile_non_lead(last)) {
        g_profile_menu_controller.primary[
            g_profile_menu_controller.max_length - 1] = 0;
        g_profile_menu_controller.primary[
            g_profile_menu_controller.max_length] = 0;
    } else {
        g_profile_menu_controller.primary[
            g_profile_menu_controller.max_length] = 0;
    }
    g_profile_menu_controller.primary_pending = 1;
}

void __cdecl request_profile_input_reset()
{
    if (!g_profile_menu_controller.primary_pending &&
        !g_profile_menu_controller.secondary_pending) {
        memset(g_profile_menu_controller.composition,
            0,
            sizeof(g_profile_menu_controller.composition));
        g_profile_menu_controller.reset = 1;
    }
}

unsigned char ProfileMenuControllerRuntime::consume_reset()
{
    if (reset) {
        reset = 0;
        return 1;
    }
    return 0;
}


} // namespace th105
