#pragma once

#include <stddef.h>

namespace th105 {

typedef void *HWND;
typedef void *HIMC;
typedef long LONG;
typedef unsigned long DWORD;

extern "C" LONG __stdcall ImmGetCompositionStringA(
    HIMC context, DWORD index, void *buffer, DWORD size);

struct ProfileMenuControllerRuntime {
    HIMC ime_context;
    unsigned unread_reset_value;
    char edit_text[0x400];
    char unused_text_buffer[0x400];
    char composition_text[0x100];
    signed char composition_attributes[0x100];
    int max_text_bytes;
    unsigned char submit_requested;
    unsigned char edit_pending;
    unsigned char composition_pending;
    unsigned char editing;
    int cursor_byte;

    void set_editing(unsigned char enabled);
    char *read_edit_text();
    char *take_composition_update();
    void set_edit_text(const char *text);
    unsigned char consume_submit_request();
};

extern "C" ProfileMenuControllerRuntime g_profile_menu_controller;
ProfileMenuControllerRuntime *__cdecl initialize_profile_menu_controller();

typedef char ProfileMenuControllerRuntime_size_must_be_0xa14[
    sizeof(ProfileMenuControllerRuntime) == 0xa14 ? 1 : -1];

} // namespace th105
