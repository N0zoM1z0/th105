#pragma once

#include <stddef.h>

namespace th105 {
// Passed by value to the native DirectSound initializer.
struct BootstrapAudioOptions { unsigned value; };
typedef char BootstrapAudioOptionsSize[sizeof(BootstrapAudioOptions) == 4 ? 1 : -1];

// 0x28-byte application startup value copied by 0x00407DA0. The WinMain
// caller supplies HWND/HINSTANCE and two callback objects after construction.
// Unresolved option words and flag purposes keep offset-based names.
struct ApplicationStartupOptions {
    ApplicationStartupOptions();

    void *window_00;
    void *instance_04;
    unsigned graphics_option_08;
    unsigned graphics_option_0c;
    BootstrapAudioOptions audio_option;
    void *application_callbacks;
    unsigned initial_state;
    void *secondary_callbacks;
    bool graphics_enabled;
    bool input_enabled;
    bool audio_enabled;
    bool ime_enabled;
    bool cursor_visible;
    bool graphics_flag;
    bool flag_26;
    bool flag_27;
};

typedef char ApplicationStartupOptionsSize[
    sizeof(ApplicationStartupOptions) == 0x28 ? 1 : -1];
typedef char ApplicationStartupOptionsAudio[
    offsetof(ApplicationStartupOptions, audio_option) == 0x10 ? 1 : -1];
typedef char ApplicationStartupOptionsFlags[
    offsetof(ApplicationStartupOptions, graphics_enabled) == 0x20 ? 1 : -1];
} // namespace th105
