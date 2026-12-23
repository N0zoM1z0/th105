#include "platform/ApplicationState.hpp"
#include "engine/D3DBackendListenerRuntime.hpp"
#include "engine/CRenderer.hpp"
#include "engine/SceneBase.hpp"
#include "engine/SceneManager.hpp"
#include "ui/scene/Fade.hpp"
#include "ui/profile/ProfileMenuControllerRuntime.hpp"
#include "audio/DirectSoundDevice.hpp"
#include "input/DirectInputShutdown.hpp"
#include "platform/ApplicationStartupData.hpp"

struct HWND__;
namespace th105 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *handle);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();
extern "C" int __stdcall ImmReleaseContext(HWND__ *window, void *context);

void ApplicationState::shutdown()
{
    running = false;
    scene_creation.wait_for_exit();
    SetEvent(scene_disposal_event);
    scene_disposal.wait_for_exit();
    SetEvent(graphics_wake_event);
    graphics.wait_for_exit();
    control.wait_for_exit();
    EnterCriticalSection(&scene_lock.native);
    if (active_scene) {
        delete active_scene;
        active_scene = 0;
    }
    if (pending_scene) {
        delete pending_scene;
        pending_scene = 0;
    }
    LeaveCriticalSection(&scene_lock.native);
    manager->shutdown();
    if (manager) {
        delete manager;
        manager = 0;
    }
    if (fade) {
        fade->shutdown();
        if (fade) {
            delete fade;
            fade = 0;
        }
    }
    if (options.ime_enabled)
        ImmReleaseContext(g_main_window, g_profile_menu_controller.ime_context);
    shutdown_direct_sound();
    shutdown_direct_input();
    remove_reset_listener(&g_renderer);
    shutdown_d3d_backend();
    CoUninitialize();
}
typedef char ApplicationShutdownRunningOffset[offsetof(ApplicationState, running) == 0x4c ? 1 : -1];
typedef char ApplicationShutdownThreadsOffset[offsetof(ApplicationState, scene_creation) == 0x64 ? 1 : -1];
typedef char ApplicationShutdownEventOffset[offsetof(ApplicationState, scene_disposal_event) == 0x90 ? 1 : -1];
} // namespace th105
