#pragma once

#include <stddef.h>

class CSceneManager;
class CFade;

namespace th105 {
// Passed by value to the native DirectSound initializer.
struct BootstrapAudioOptions {
    unsigned value;
};
typedef char BootstrapAudioOptionsSize[sizeof(BootstrapAudioOptions) == 4 ? 1 : -1];

// 0x28-byte application startup value copied by 0x00407DA0. The WinMain
// caller supplies HWND/HINSTANCE, the scene manager and the fade controller.
struct ApplicationStartupOptions {
    ApplicationStartupOptions();

    void *window;
    void *instance;
    unsigned requested_back_buffer_width;
    unsigned requested_back_buffer_height;
    BootstrapAudioOptions audio_option;
    CSceneManager *scene_manager;
    unsigned initial_scene_id;
    CFade *fade_controller;
    bool graphics_enabled;
    bool input_enabled;
    bool audio_enabled;
    bool ime_enabled;
    bool cursor_visible;
    bool vsync_enabled; // Also selects rendering on the graphics worker.
    bool show_fps_in_title;
    bool encoded_assets;
};

typedef char ApplicationStartupOptionsSize[sizeof(ApplicationStartupOptions) == 0x28 ? 1 : -1];
typedef char
    ApplicationStartupOptionsAudio[offsetof(ApplicationStartupOptions, audio_option) == 0x10 ? 1
                                                                                             : -1];
typedef char ApplicationStartupOptionsScene
    [offsetof(ApplicationStartupOptions, scene_manager) == 0x14 &&
             offsetof(ApplicationStartupOptions, initial_scene_id) == 0x18 &&
             offsetof(ApplicationStartupOptions, fade_controller) == 0x1c
         ? 1
         : -1];
typedef char ApplicationStartupOptionsFlags
    [offsetof(ApplicationStartupOptions, graphics_enabled) == 0x20 &&
             offsetof(ApplicationStartupOptions, vsync_enabled) == 0x25 &&
             offsetof(ApplicationStartupOptions, show_fps_in_title) == 0x26
         ? 1
         : -1];
} // namespace th105
