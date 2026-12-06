#include "platform/ApplicationState.hpp"
#include "engine/RenderModeManager.hpp"
#include "engine/SceneBase.hpp"
#include "engine/SceneManager.hpp"
#include "ui/Fade.hpp"

struct HWND__;
namespace th105 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *handle);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();
extern "C" int __stdcall ImmReleaseContext(HWND__ *window, void *context);
extern HWND__ *g_main_window;
struct ApplicationImePrefix { void *context_00; };
extern "C" ApplicationImePrefix g_application_ime_prefix;
void __cdecl shutdown_direct_sound();
void __cdecl shutdown_direct_input();
extern "C" void __stdcall remove_application_reset_listener(DeviceResetListener *listener);

void ApplicationState::shutdown()
{
    running_04c = false;
    scene_creation_064.wait_for_exit();
    SetEvent(retired_event_090);
    scene_disposal_06c.wait_for_exit();
    SetEvent(event_060);
    graphics_058.wait_for_exit();
    control_050.wait_for_exit();
    EnterCriticalSection(&scene_lock_094.critical_section_04);
    if (previous_scene_07c) {
        delete previous_scene_07c;
        previous_scene_07c = 0;
    }
    if (pending_scene_080) {
        delete pending_scene_080;
        pending_scene_080 = 0;
    }
    LeaveCriticalSection(&scene_lock_094.critical_section_04);
    manager_074->shutdown();
    if (manager_074) {
        delete manager_074;
        manager_074 = 0;
    }
    if (fade_078) {
        fade_078->shutdown();
        if (fade_078) {
            delete fade_078;
            fade_078 = 0;
        }
    }
    if (options_08.ime_enabled_23)
        ImmReleaseContext(g_main_window, g_application_ime_prefix.context_00);
    shutdown_direct_sound();
    shutdown_direct_input();
    remove_application_reset_listener(&g_render_mode_manager);
    shutdown_d3d_backend();
    CoUninitialize();
}
typedef char ApplicationShutdownRunningOffset[offsetof(ApplicationState, running_04c) == 0x4c ? 1 : -1];
typedef char ApplicationShutdownThreadsOffset[offsetof(ApplicationState, scene_creation_064) == 0x64 ? 1 : -1];
typedef char ApplicationShutdownEventOffset[offsetof(ApplicationState, retired_event_090) == 0x90 ? 1 : -1];
} // namespace th105
