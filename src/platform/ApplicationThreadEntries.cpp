// Native application thread callbacks.
#include "platform/ApplicationState.hpp"
#include "engine/SceneManager.hpp"

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

namespace th105 {
extern "C" void __cdecl application_control_worker();
extern "C" void __cdecl application_graphics_worker();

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
        self.pending_scene_080 = static_cast<IScene *>(
            self.manager_074->create_scene(self.requested_state_0b0));
        CoUninitialize();
    }
    return 0;
}
typedef char SceneCreationManagerOffset[offsetof(ApplicationState, manager_074) == 0x74 ? 1 : -1];
typedef char SceneCreationPendingOffset[offsetof(ApplicationState, pending_scene_080) == 0x80 ? 1 : -1];
typedef char SceneCreationStateOffset[offsetof(ApplicationState, requested_state_0b0) == 0xb0 ? 1 : -1];
} // namespace th105
