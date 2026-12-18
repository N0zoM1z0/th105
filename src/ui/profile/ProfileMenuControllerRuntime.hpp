#pragma once

namespace th105 {

typedef void *HWND;
typedef void *HIMC;
typedef long LONG;
typedef unsigned long DWORD;

extern "C" LONG __stdcall ImmGetCompositionStringA(
    HIMC context, DWORD index, void *buffer, DWORD size);

struct ProfileMenuControllerRuntime {
    HIMC ime_context;
    unsigned unknown_004;
    char primary[0x400];
    char work[0x400];
    char composition[0x100];
    signed char attributes[0x100];
    int max_length;
    unsigned char reset;
    unsigned char primary_pending;
    unsigned char secondary_pending;
    unsigned char mode_a0f;
    int cursor_a10;

    void set_mode(unsigned char mode);
    char *take_primary_text();
    char *take_secondary_text();
    void select_profile(const char *text);
    unsigned char consume_reset();
};

extern "C" ProfileMenuControllerRuntime g_profile_menu_controller;
ProfileMenuControllerRuntime *__cdecl initialize_profile_menu_controller();

typedef char ProfileMenuControllerRuntime_size_must_be_0xa14[
    sizeof(ProfileMenuControllerRuntime) == 0xa14 ? 1 : -1];

} // namespace th105
