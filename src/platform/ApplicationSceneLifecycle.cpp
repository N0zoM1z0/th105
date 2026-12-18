// Scene handoff and retirement use a real native checked list.
// Reproduce with cross-v106a-application-scene-lifecycle (VC8 LTCG).
#include "engine/SceneBase.hpp"
#include "platform/ApplicationState.hpp"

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
    EnterCriticalSection(&self.scene_lock.critical_section_04);
    IScene *old_scene = self.previous_scene;
    self.previous_scene = self.pending_scene;
    self.pending_scene = 0;
    LeaveCriticalSection(&self.scene_lock.critical_section_04);
    if (old_scene) {
        old_scene->on_scene_exit(self.requested_state);
        self.retired_scenes.push_back(old_scene);
        SetEvent(self.retired_event);
    }
    if (self.previous_scene)
        self.previous_scene->on_scene_enter(self.active_state);
    self.active_state = self.requested_state;
}
extern "C" unsigned long __stdcall bootstrap_scene_thread(void *)
{
    ApplicationState &self = g_application_state;
    if (CoInitialize(0) >= 0) {
        self.retired_event = CreateEventA(0, 0, 0, 0);
        while (self.running) {
            WaitForSingleObject(self.retired_event, 0xffffffffu);
            while (!self.retired_scenes.empty()) {
                if (self.retired_scenes.front()) {
                    delete self.retired_scenes.front();
                    self.retired_scenes.front() = 0;
                }
                self.retired_scenes.pop_front();
            }
        }
        CoUninitialize();
        CloseHandle(self.retired_event);
    }
    return 0;
}
typedef char SceneCommitListSize[sizeof(std::list<IScene *>) == 12 ? 1 : -1];
typedef char SceneCommitPreviousOffset[offsetof(ApplicationState, previous_scene) == 0x7c ? 1 : -1];
typedef char SceneCommitPendingOffset[offsetof(ApplicationState, pending_scene) == 0x80 ? 1 : -1];
typedef char SceneCommitEventOffset[offsetof(ApplicationState, retired_event) == 0x90 ? 1 : -1];
typedef char SceneCommitLockOffset[offsetof(ApplicationState, scene_lock) == 0x94 ? 1 : -1];
} // namespace th105
