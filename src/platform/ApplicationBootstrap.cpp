// Complete caller/private-helper island; keep these definitions in one TU.
// Target ABI and nonexact residuals: docs/APPLICATION_BOOTSTRAP_2026_10_16.md.
#include "platform/ApplicationState.hpp"
#include "platform/SystemUtilities.hpp"
#include "engine/D3DBackend.hpp"
#include "engine/D3DRenderStates.hpp"
#include "engine/SceneBase.hpp"
#include "engine/SceneManager.hpp"
#include "ui/scene/Fade.hpp"
#include "audio/DirectSound.hpp"
#include "assets/PaletteData.hpp"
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

extern HWND__ *g_main_window;
extern HINSTANCE__ *g_bootstrap_instance;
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
    virtual D3DHResult __stdcall GetAdapterDisplayMode(unsigned, D3DDisplayMode *) = 0;
    virtual D3DHResult __stdcall CheckDeviceType(unsigned, unsigned, unsigned, unsigned, int) = 0;
    virtual D3DHResult __stdcall CheckDeviceFormat(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned) = 0;
    virtual D3DHResult __stdcall CheckDeviceMultiSampleType(unsigned, unsigned, unsigned, int, unsigned, unsigned *) = 0;
    virtual D3DHResult __stdcall CheckDepthStencilMatch(unsigned, unsigned, unsigned, unsigned, unsigned) = 0;
    virtual D3DHResult __stdcall CheckDeviceFormatConversion(unsigned, unsigned, unsigned, unsigned) = 0;
    virtual D3DHResult __stdcall GetDeviceCaps(unsigned, unsigned, void *) = 0;
    virtual void *__stdcall GetAdapterMonitor(unsigned) = 0;
    virtual D3DHResult __stdcall CreateDevice(unsigned, unsigned, void *, unsigned,
        D3DPresentParameters *, D3DDevice9 **) = 0;
};
extern "C" BootstrapDirect3D9 *__stdcall Direct3DCreate9(unsigned);

struct BootstrapSoundCaps96 { unsigned size; unsigned fields[23]; };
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
static bool __stdcall initialize_graphics(HWND__ *window, int width, int height, bool vsync_enabled);
static bool __stdcall initialize_audio(HWND__ *window, BootstrapAudioOptions flags);

bool ApplicationState::initialize(const ApplicationStartupOptions *options)
{
    options_08 = *options;
    void *const window = options_08.window_00;
    void *const instance = options_08.instance_04;
    window_00 = window;
    instance_04 = instance;
    const bool mode = options_08.flag_27 != 0;
    memcpy(&g_bootstrap_mode.encoded, &mode, sizeof(mode));
    manager = static_cast<CSceneManager *>(options_08.application_callbacks);
    fade = static_cast<CFade *>(options_08.secondary_callbacks);
    timeBeginPeriod(1);
    mt19937_seed_u32(timeGetTime());
    if (CoInitialize(0) < 0)
        return false;
    initialize_window_paths(static_cast<HINSTANCE__ *>(instance_04), static_cast<HWND__ *>(window_00));
    if (!options_08.cursor_visible)
        ShowCursor(0);
    running = true;
    if (options_08.graphics_enabled) {
        if (!initialize_graphics(static_cast<HWND__ *>(window_00),
                options_08.requested_back_buffer_width, options_08.requested_back_buffer_height,
                options_08.vsync_enabled))
            return false;
        graphics.start(bootstrap_graphics_thread, 0);
        graphics.set_priority(-15);
        initialize_render_mode_manager();
    }
    if (options_08.input_enabled) {
        if (!initialize_direct_input(static_cast<HWND__ *>(window_00), static_cast<HINSTANCE__ *>(instance_04)))
            return false;
        if (!initialize_keyboard_device())
            return false;
        if (!initialize_gamepad_devices())
            return false;
        initialize_mouse_device();
    }
    if (options_08.audio_enabled) {
        if (!initialize_audio(static_cast<HWND__ *>(window_00), options_08.audio_option))
            return false;
    }
    if (options_08.ime_enabled)
        initialize_ime_window_state();
    timestamp = timeGetTime();
    manager->initialize();
    if (fade)
        fade->initialize();
    requested_scene_id = options_08.initial_state;
    active_scene = pending_scene = 0;
    active_scene_id = -1;
    pending_scene = manager->create_scene(requested_scene_id);
    scene_disposal.start(bootstrap_scene_thread, 0);
    scene_disposal.set_priority(-15);
    control.start(bootstrap_control_thread, 0);
    return true;
}

static void __stdcall initialize_window_paths(HINSTANCE__ *instance, HWND__ *window)
{
    g_main_window = window;
    g_bootstrap_instance = instance;
    char path[260];
    GetModuleFileNameA(0, path, sizeof(path));
    char *last = strrchr(path, '/');
    if (!last)
        last = strrchr(path, '\\');
    last[1] = 0;
    strcpy_s(g_module_path_text.path, sizeof(g_module_path_text.path), path);
}

static bool __stdcall initialize_graphics(HWND__ *window, int width, int height, bool vsync_enabled)
{
    g_d3d_backend.saved_window_style = GetWindowLongA(window, -16);
    g_d3d_backend.direct3d = Direct3DCreate9(D3DSdkVersion);
    if (!g_d3d_backend.direct3d) {
        MessageBoxA(0, graphics_create_error, graphics_error_title, 0);
        return false;
    }
    if (static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d)->GetAdapterDisplayMode(D3DDefaultAdapter, &g_d3d_backend.adapter_display_mode) < 0) {
        MessageBoxA(0, graphics_display_error, graphics_error_title, 0);
        return false;
    }
    memset(&g_d3d_backend.presentation, 0, sizeof(g_d3d_backend.presentation));
    D3DPresentParameters &parameters = g_d3d_backend.presentation;
    int buffer_height;
    if (width > 0 && height > 0) {
        parameters.back_buffer_width = width;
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
        parameters.back_buffer_width = client.width;
        buffer_height = info.client.bottom - info.client.top;
    }
    parameters.back_buffer_format = g_d3d_backend.adapter_display_mode.format;
    parameters.back_buffer_height = buffer_height;
    parameters.back_buffer_count = 1;
    parameters.multisample_type = D3DMultisampleNone;
    parameters.swap_effect = D3DSwapDiscard;
    parameters.device_window = window;
    parameters.windowed = 1;
    parameters.enable_auto_depth_stencil = 1;
    parameters.auto_depth_stencil_format = D3DFormatD24S8;
    parameters.flags = D3DPresentDiscardDepthStencil;
    parameters.fullscreen_refresh_rate = 0;
    parameters.presentation_interval = vsync_enabled ? D3DPresentIntervalOne : D3DPresentIntervalImmediate;
    if (static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d)->CreateDevice(
            D3DDefaultAdapter, D3DDeviceHal, window, D3DCreateMultithreaded | D3DCreateHardwareVertexProcessing,
            &parameters, &g_d3d_backend.device) < 0
        && static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d)->CreateDevice(
            D3DDefaultAdapter, D3DDeviceHal, window, D3DCreateMultithreaded | D3DCreateSoftwareVertexProcessing,
            &parameters, &g_d3d_backend.device) < 0
        && static_cast<BootstrapDirect3D9 *>(g_d3d_backend.direct3d)->CreateDevice(
            D3DDefaultAdapter, D3DDeviceReference, window, D3DCreateMultithreaded | D3DCreateSoftwareVertexProcessing,
            &parameters, &g_d3d_backend.device) < 0) {
        MessageBoxA(0, graphics_device_error, graphics_error_title, 0);
        return false;
    }
    memset(&g_d3d_backend.caps, 0, sizeof(g_d3d_backend.caps));
    g_d3d_backend.device->GetDeviceCaps(&g_d3d_backend.caps);
    g_d3d_backend.device->GetSwapChain(0, &g_d3d_backend.swap_chain);
    g_d3d_backend.device->Clear(0, 0, D3DClearTarget | D3DClearDepth, 0, 1.0f, 0);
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
    description.flags = (DsCapsPrimaryBuffer | DsCapsSoftware) +
        (listener ? DsCapsControl3D : 0);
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
    g_direct_sound_globals.primary_sound_buffer->play(0, 0, DsPlayLooping);
    return true;
}

typedef char BootstrapWindowInfoSize[sizeof(BootstrapWindowInfo60) == 60 ? 1 : -1];
typedef char BootstrapSoundCapsSize[sizeof(BootstrapSoundCaps96) == 96 ? 1 : -1];
typedef char BootstrapRunningOffset[offsetof(ApplicationState, running) == 0x4c ? 1 : -1];
typedef char BootstrapManagerOffset[offsetof(ApplicationState, manager) == 0x74 ? 1 : -1];
typedef char BootstrapRequestedStateOffset[offsetof(ApplicationState, requested_scene_id) == 0xb0 ? 1 : -1];
}
