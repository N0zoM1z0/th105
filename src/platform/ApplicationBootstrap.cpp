// Complete caller/private-helper island; keep these definitions in one TU.
// Target ABI and nonexact residuals: docs/APPLICATION_BOOTSTRAP_2026_10_16.md.
#include "platform/ApplicationState.hpp"
#include "platform/SystemUtilities.hpp"
#include "engine/D3DBackend.hpp"
#include "engine/SceneBase.hpp"
#include "engine/SceneManager.hpp"
#include "ui/Fade.hpp"
#include "audio/DirectSound.hpp"
#include <string.h>

// A link with ApplicationLifecycle.cpp uses its real thread-handle methods.
#ifndef TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE
#define TH105_SEPARATE_BATTLE_THREAD_WAIT
#include "platform/BattleThreadHandleRuntime.cpp"
#undef TH105_SEPARATE_BATTLE_THREAD_WAIT
#endif

namespace th105 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void *, char *, unsigned long);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(void *, int);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void *, const char *, const char *, unsigned);
extern "C" __declspec(dllimport) int __stdcall GetWindowInfo(void *, void *);
extern "C" __declspec(dllimport) unsigned __stdcall timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *);
extern "C" __declspec(dllimport) int __stdcall ShowCursor(int);
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const Guid &, void *, unsigned long, const Guid &, void **);

extern HWND__ *g_bootstrap_window;
extern HINSTANCE__ *g_bootstrap_instance;
extern bool g_bootstrap_mode;
extern const char graphics_error_title[], graphics_create_error[];
extern const char graphics_display_error[], graphics_device_error[];
extern const char sound_error_title[], sound_create_error[], sound_initialize_error[];
extern const char sound_cooperative_error[], sound_buffer_error[], sound_listener_error[];
extern const Guid sound_class_id, sound_interface_id, sound_listener_id;
void __cdecl mt19937_seed_u32(unsigned);
bool initialize_render_mode_manager();
unsigned char initialize_gamepad_devices();
void __cdecl initialize_ime_window_state();
extern "C" unsigned long __stdcall bootstrap_control_thread(void *);
extern "C" unsigned long __stdcall bootstrap_graphics_thread(void *);
extern "C" unsigned long __stdcall bootstrap_scene_thread(void *);

struct BootstrapRect16 { long left, top, right, bottom; };
struct BootstrapWindowInfo60 {
    unsigned size;
    BootstrapRect16 window, client;
    unsigned style, extended_style, status, border_x, border_y;
    unsigned short window_type, creator_version;
};
struct BootstrapDirect3D9 : D3DUnknown {
    virtual D3DHResult __stdcall RegisterSoftwareDevice(void *) = 0;
    virtual unsigned __stdcall GetAdapterCount() = 0;
    virtual D3DHResult __stdcall GetAdapterIdentifier(unsigned, unsigned, void *) = 0;
    virtual unsigned __stdcall GetAdapterModeCount(unsigned, unsigned) = 0;
    virtual D3DHResult __stdcall EnumAdapterModes(unsigned, unsigned, unsigned, void *) = 0;
    virtual D3DHResult __stdcall GetAdapterDisplayMode(unsigned, D3DDisplayMode16 *) = 0;
    virtual D3DHResult __stdcall CheckDeviceType(unsigned, unsigned, unsigned, unsigned, int) = 0;
    virtual D3DHResult __stdcall CheckDeviceFormat(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned) = 0;
    virtual D3DHResult __stdcall CheckDeviceMultiSampleType(unsigned, unsigned, unsigned, int, unsigned, unsigned *) = 0;
    virtual D3DHResult __stdcall CheckDepthStencilMatch(unsigned, unsigned, unsigned, unsigned, unsigned) = 0;
    virtual D3DHResult __stdcall CheckDeviceFormatConversion(unsigned, unsigned, unsigned, unsigned) = 0;
    virtual D3DHResult __stdcall GetDeviceCaps(unsigned, unsigned, void *) = 0;
    virtual void *__stdcall GetAdapterMonitor(unsigned) = 0;
    virtual D3DHResult __stdcall CreateDevice(unsigned, unsigned, void *, unsigned,
        D3DPresentParameters38 *, D3DDevice9 **) = 0;
};
extern "C" BootstrapDirect3D9 *__stdcall Direct3DCreate9(unsigned);

struct DirectSoundBufferDescription {
    unsigned size, flags, bytes, reserved;
    void *format;
    Guid algorithm;
};
struct BootstrapSoundCaps96 { unsigned size; unsigned fields_004[23]; };
struct BootstrapDirectSound8 : DirectSound8 {
    virtual HResult __stdcall get_caps(BootstrapSoundCaps96 *) = 0;
    virtual HResult __stdcall duplicate_buffer(DirectSoundBuffer *, DirectSoundBuffer **) = 0;
    virtual HResult __stdcall set_cooperative_level(void *, ULong) = 0;
    virtual HResult __stdcall compact() = 0;
    virtual HResult __stdcall get_speaker_config(ULong *) = 0;
    virtual HResult __stdcall set_speaker_config(ULong) = 0;
    virtual HResult __stdcall initialize(const Guid *) = 0;
    virtual HResult __stdcall verify_certification(ULong *) = 0;
};

static void __stdcall initialize_window_paths(HINSTANCE__ *instance, HWND__ *window);
static bool __stdcall initialize_graphics(HWND__ *window, int width, int height, bool synchronized);
struct BootstrapAudioOptions { unsigned value; };
typedef char BootstrapAudioOptionsSize[sizeof(BootstrapAudioOptions) == 4 ? 1 : -1];
static bool __stdcall initialize_audio(HWND__ *window, BootstrapAudioOptions flags);

bool ApplicationState::initialize(const ApplicationStartupOptions *options)
{
    options_08 = *options;
    void *const window = options_08.window_00;
    void *const instance = options_08.instance_04;
    window_00 = window;
    instance_04 = instance;
    const bool mode = options_08.flag_27 != 0;
    memcpy(&g_bootstrap_mode, &mode, sizeof(mode));
    manager_074 = static_cast<CSceneManager *>(options_08.application_callbacks_14);
    fade_078 = static_cast<CFade *>(options_08.secondary_callbacks_1c);
    timeBeginPeriod(1);
    mt19937_seed_u32(timeGetTime());
    if (CoInitialize(0) < 0)
        return false;
    initialize_window_paths(static_cast<HINSTANCE__ *>(instance_04), static_cast<HWND__ *>(window_00));
    if (!options_08.cursor_visible_24)
        ShowCursor(0);
    running_04c = true;
    if (options_08.graphics_enabled_20) {
        if (!initialize_graphics(static_cast<HWND__ *>(window_00), options_08.graphics_option_08,
                options_08.graphics_option_0c, options_08.graphics_flag_25))
            return false;
        graphics_058.start(bootstrap_graphics_thread, 0);
        graphics_058.set_priority(-15);
        initialize_render_mode_manager();
    }
    if (options_08.input_enabled_21) {
        HWND__ *const window = static_cast<HWND__ *>(window_00);
        if (!initialize_direct_input(window, static_cast<HINSTANCE__ *>(instance_04)))
            return false;
        if (!initialize_keyboard_device())
            return false;
        if (!initialize_gamepad_devices())
            return false;
        initialize_mouse_device();
    }
    if (options_08.audio_enabled_22) {
        const BootstrapAudioOptions audio_options = {options_08.audio_option_10};
        if (!initialize_audio(static_cast<HWND__ *>(window_00), audio_options))
            return false;
    }
    if (options_08.ime_enabled_23)
        initialize_ime_window_state();
    timestamp_038 = timeGetTime();
    manager_074->initialize();
    if (fade_078)
        fade_078->initialize();
    requested_state_0b0 = options_08.initial_state_18;
    previous_scene_07c = pending_scene_080 = 0;
    active_state_0b4 = -1;
    pending_scene_080 = static_cast<IScene *>(manager_074->create_scene(requested_state_0b0));
    scene_disposal_06c.start(bootstrap_scene_thread, 0);
    scene_disposal_06c.set_priority(-15);
    control_050.start(bootstrap_control_thread, 0);
    return true;
}

static void __stdcall initialize_window_paths(HINSTANCE__ *instance, HWND__ *window)
{
    g_bootstrap_window = window;
    g_bootstrap_instance = instance;
    char path[260];
    GetModuleFileNameA(0, path, sizeof(path));
    char *last = strrchr(path, '/');
    if (!last)
        last = strrchr(path, '\\');
    last[1] = 0;
    strcpy_s(g_module_path_text.path, sizeof(g_module_path_text.path), path);
}

static bool __stdcall initialize_graphics(HWND__ *window, int width, int height, bool synchronized)
{
    g_d3d_backend.saved_window_style_1a0 = GetWindowLongA(window, -16);
    g_d3d_backend.direct3d_01c = Direct3DCreate9(32);
    if (!g_d3d_backend.direct3d_01c) {
        MessageBoxA(0, graphics_create_error, graphics_error_title, 0);
        return false;
    }
    if (static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d_01c)->GetAdapterDisplayMode(0, &g_d3d_backend.display_mode_190) < 0) {
        MessageBoxA(0, graphics_display_error, graphics_error_title, 0);
        return false;
    }
    memset(&g_d3d_backend.presentation_158, 0, sizeof(g_d3d_backend.presentation_158));
    D3DPresentParameters38 &parameters = g_d3d_backend.presentation_158;
    int buffer_height;
    if (width > 0 && height > 0) {
        parameters.back_buffer_width_00 = width;
        buffer_height = height;
    } else {
        struct __declspec(align(16)) ClientAreaQuery {
            long width;
            BootstrapWindowInfo60 info;
        } client;
        BootstrapWindowInfo60 &info = client.info;
        memset(&info, 0, sizeof(info));
        GetWindowInfo(window, &info);
        client.width = info.client.right - info.client.left;
        parameters.back_buffer_width_00 = client.width;
        buffer_height = info.client.bottom - info.client.top;
    }
    parameters.back_buffer_format_08 = g_d3d_backend.display_mode_190.format_0c;
    parameters.back_buffer_height_04 = buffer_height;
    parameters.back_buffer_count_0c = 1;
    parameters.multisample_type_10 = 0;
    parameters.swap_effect_18 = 1;
    parameters.device_window_1c = window;
    parameters.windowed_20 = 1;
    parameters.enable_auto_depth_stencil_24 = 1;
    parameters.auto_depth_stencil_format_28 = 75;
    parameters.flags_2c = 2;
    parameters.fullscreen_refresh_rate_30 = 0;
    parameters.presentation_interval_34 = synchronized ? 1 : 0x80000000u;
    if (static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d_01c)->CreateDevice(0, 1, window, 0x44, &parameters, &g_d3d_backend.device_020) < 0
        && static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d_01c)->CreateDevice(0, 1, window, 0x24, &parameters, &g_d3d_backend.device_020) < 0
        && static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d_01c)->CreateDevice(0, 2, window, 0x24, &parameters, &g_d3d_backend.device_020) < 0) {
        MessageBoxA(0, graphics_device_error, graphics_error_title, 0);
        return false;
    }
    memset(&g_d3d_backend.caps_028, 0, sizeof(g_d3d_backend.caps_028));
    g_d3d_backend.device_020->GetDeviceCaps(&g_d3d_backend.caps_028);
    g_d3d_backend.device_020->GetSwapChain(0, reinterpret_cast<void **>(&g_d3d_backend.swap_chain_024));
    g_d3d_backend.device_020->Clear(0, 0, 3, 0, 1.0f, 0);
    return true;
}

static bool __stdcall initialize_audio(HWND__ *window, BootstrapAudioOptions flags)
{
    BootstrapSoundCaps96 caps;
    if (CoCreateInstance(sound_class_id, 0, 3, sound_interface_id,
            reinterpret_cast<void **>(&g_direct_sound_globals.direct_sound)) < 0) {
        MessageBoxA(0, sound_create_error, sound_error_title, 0);
        return false;
    }
    if (static_cast<BootstrapDirectSound8 *>(g_direct_sound_globals.direct_sound)->initialize(0) < 0) {
        MessageBoxA(0, sound_initialize_error, sound_error_title, 0);
        return false;
    }
    if (static_cast<BootstrapDirectSound8 *>(g_direct_sound_globals.direct_sound)->set_cooperative_level(window, 2) < 0 && static_cast<BootstrapDirectSound8 *>(g_direct_sound_globals.direct_sound)->set_cooperative_level(window, 1) < 0) {
        MessageBoxA(0, sound_cooperative_error, sound_error_title, 0);
        return false;
    }
    memset(&caps, 0, sizeof(caps));
    caps.size = sizeof(caps);
    static_cast<BootstrapDirectSound8 *>(g_direct_sound_globals.direct_sound)->get_caps(&caps);
    unsigned listener = flags.value & 1;
    DirectSoundBufferDescription description = {};
    description.size = sizeof(description);
    description.flags = 9 + (listener ? 16 : 0);
    if (static_cast<BootstrapDirectSound8 *>(g_direct_sound_globals.direct_sound)->create_sound_buffer(&description,
            reinterpret_cast<DirectSoundBuffer **>(&g_direct_sound_globals.primary_sound_buffer), 0) < 0) {
        MessageBoxA(0, sound_buffer_error, sound_error_title, 0);
        return false;
    }
    if (listener) {
        if (g_direct_sound_globals.primary_sound_buffer->query_interface(
                &sound_listener_id, reinterpret_cast<void **>(&g_direct_sound_globals.direct_sound_listener)) < 0) {
            MessageBoxA(0, sound_listener_error, sound_error_title, 0);
            return false;
        }
        g_direct_sound_globals.primary_sound_buffer->release();
    }
    g_direct_sound_globals.primary_sound_buffer->play(0, 0, 1);
    return true;
}

typedef char BootstrapWindowInfoSize[sizeof(BootstrapWindowInfo60) == 60 ? 1 : -1];
typedef char BootstrapSoundCapsSize[sizeof(BootstrapSoundCaps96) == 96 ? 1 : -1];
typedef char BootstrapSoundDescriptionSize[sizeof(DirectSoundBufferDescription) == 36 ? 1 : -1];
typedef char BootstrapRunningOffset[offsetof(ApplicationState, running_04c) == 0x4c ? 1 : -1];
typedef char BootstrapManagerOffset[offsetof(ApplicationState, manager_074) == 0x74 ? 1 : -1];
typedef char BootstrapRequestedStateOffset[offsetof(ApplicationState, requested_state_0b0) == 0xb0 ? 1 : -1];
}
