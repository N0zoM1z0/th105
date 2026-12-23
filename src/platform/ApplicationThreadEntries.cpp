// Native application thread callbacks.
#include "platform/ApplicationState.hpp"
#include "engine/SceneManager.hpp"
#include "platform/ApplicationControlWorker.hpp"
#include "platform/ApplicationGraphicsWorker.hpp"
#include "platform/ApplicationThreadEntries.hpp"

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

namespace th105 {

extern "C" unsigned long __stdcall bootstrap_control_thread(void *)
{
    if (CoInitialize(0) >= 0) {
        application_control_worker();
        CoUninitialize();
    }
    return 0;
}

extern "C" unsigned long __stdcall bootstrap_graphics_thread(void *)
{
    if (CoInitialize(0) >= 0) {
        application_graphics_worker();
        CoUninitialize();
    }
    return 0;
}

extern "C" unsigned long __stdcall bootstrap_scene_creation_thread(void *)
{
    if (CoInitialize(0) >= 0) {
        ApplicationState &self = g_application_state;
        self.pending_scene = self.manager->create_scene(self.requested_scene_id);
        CoUninitialize();
    }
    return 0;
}
typedef char SceneCreationManagerOffset[offsetof(ApplicationState, manager) == 0x74 ? 1 : -1];
typedef char SceneCreationPendingOffset[offsetof(ApplicationState, pending_scene) == 0x80 ? 1 : -1];
typedef char SceneCreationStateOffset[offsetof(ApplicationState, requested_scene_id) == 0xb0 ? 1 : -1];
} // namespace th105
