// Complete graphics singleton worker, including the target-pinned catch(int).
// Native EH layout: docs/APPLICATION_GRAPHICS_WORKER_2026_10_16.md.
#include "platform/ApplicationState.hpp"
#include "engine/RenderModeManager.hpp"
#include "engine/SceneBase.hpp"
#include "ui/scene/Fade.hpp"

namespace th105 {
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);

extern "C" void __cdecl application_graphics_worker()
{
    ApplicationState &self = g_application_state;
    void *const event = CreateEventA(0, 0, 0, 0);
    try {
        self.graphics_wake_event = event;
        if (self.options_08.vsync_enabled) {
            bool wait = false;
            while (self.running) {
                if (TryEnterCriticalSection(&self.scene_lock.critical_section_04) > 0) {
                    bool rendered = false;
                    if (self.previous_scene) {
                        rendered = self.previous_scene->render();
                        if (rendered && self.fade)
                            rendered = self.fade->render();
                    }
                    if (rendered) {
                        present_d3d_frame();
                        ++self.render_count;
                    } else {
                        wait = true;
                    }
                    LeaveCriticalSection(&self.scene_lock.critical_section_04);
                    if (!wait)
                        continue;
                }
                WaitForSingleObject(self.graphics_wake_event, 1);
                wait = false;
            }
        } else {
            void *pause_event = CreateEventA(0, 0, 0, 0);
            WaitForSingleObject(self.graphics_wake_event, 0xffffffffu);
            while (self.running) {
                for (int attempt = 0; attempt < 16; ++attempt) {
                    if (g_render_mode_manager.frame_pending_present
                            && TryEnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04) > 0) {
                        if (g_d3d_backend.swap_chain->Present(0, 0, 0, 0, 1) != 0) {
                            LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                        } else {
                            g_render_mode_manager.frame_pending_present = 0;
                            LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                            ++self.present_count;
                            break;
                        }
                    }
                    unsigned long (__stdcall &wait)(void *, unsigned long) = WaitForSingleObject;
                    wait(pause_event, 1);
                }
                WaitForSingleObject(self.graphics_wake_event, 0xffffffffu);
            }
            CloseHandle(pause_event);
        }
    } catch (int) {
        self.running = false;
    }
    CloseHandle(self.graphics_wake_event);
}
typedef char GraphicsWorkerRenderCountOffset[offsetof(ApplicationState, render_count) == 0x44 ? 1 : -1];
typedef char GraphicsWorkerPresentCountOffset[offsetof(ApplicationState, present_count) == 0x48 ? 1 : -1];
typedef char GraphicsWorkerRunOffset[offsetof(ApplicationState, running) == 0x4c ? 1 : -1];
typedef char GraphicsWorkerEventOffset[offsetof(ApplicationState, graphics_wake_event) == 0x60 ? 1 : -1];
typedef char GraphicsWorkerSceneOffset[offsetof(ApplicationState, previous_scene) == 0x7c ? 1 : -1];
} // namespace th105
