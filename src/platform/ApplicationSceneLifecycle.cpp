// Scene handoff and retirement use a real native checked list.
// Reproduce with cross-v106a-application-scene-lifecycle (VC8 LTCG).
#include "engine/SceneBase.hpp"
#include "platform/ApplicationState.hpp"
#include "platform/Win32Constants.hpp"
#include "platform/ApplicationSceneLifecycle.hpp"

namespace th105 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

extern "C" void __cdecl application_commit_pending_scene()
{
    ApplicationState &self = g_application_state;
    if (!self.pending_scene)
        return;
    // Publish the incoming pointer under the render lock. The callbacks
    // get the old and new IDs before active_scene_id is advanced.
    EnterCriticalSection(&self.scene_lock.native);
    IScene *outgoing_scene = self.active_scene;
    self.active_scene = self.pending_scene;
    self.pending_scene = 0;
    LeaveCriticalSection(&self.scene_lock.native);
    if (outgoing_scene) {
        outgoing_scene->on_scene_exit(self.requested_scene_id);
        self.retired_scenes.push_back(outgoing_scene);
        SetEvent(self.scene_disposal_event);
    }
    if (self.active_scene)
        self.active_scene->on_scene_enter(self.active_scene_id);
    self.active_scene_id = self.requested_scene_id;
}
extern "C" unsigned long __stdcall bootstrap_scene_thread(void *)
{
    ApplicationState &self = g_application_state;
    if (CoInitialize(0) >= 0) {
        self.scene_disposal_event = CreateEventA(0, 0, 0, 0);
        while (self.running) {
            WaitForSingleObject(self.scene_disposal_event, Win32Infinite);
            while (!self.retired_scenes.empty()) {
                if (self.retired_scenes.front()) {
                    delete self.retired_scenes.front();
                    self.retired_scenes.front() = 0;
                }
                self.retired_scenes.pop_front();
            }
        }
        CoUninitialize();
        CloseHandle(self.scene_disposal_event);
    }
    return 0;
}
typedef char SceneCommitListSize[sizeof(std::list<IScene *>) == 12 ? 1 : -1];
typedef char SceneCommitActiveOffset[offsetof(ApplicationState, active_scene) == 0x7c ? 1 : -1];
typedef char SceneCommitPendingOffset[offsetof(ApplicationState, pending_scene) == 0x80 ? 1 : -1];
typedef char SceneCommitEventOffset[offsetof(ApplicationState, scene_disposal_event) == 0x90 ? 1 : -1];
typedef char SceneCommitLockOffset[offsetof(ApplicationState, scene_lock) == 0x94 ? 1 : -1];
} // namespace th105
