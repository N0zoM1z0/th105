// Complete graphics singleton worker, including the target-pinned catch(int).
// Native EH layout: docs/APPLICATION_GRAPHICS_WORKER_2026_10_16.md.
#include "platform/ApplicationState.hpp"
#include "engine/RenderModeManager.hpp"
#include "engine/SceneBase.hpp"
#include "ui/Fade.hpp"

namespace th105 {
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);

extern "C" void __cdecl application_graphics_worker()
{
    ApplicationState &self = g_application_state;
    void *const event = CreateEventA(0, 0, 0, 0);
    try {
        self.event_060 = event;
        if (self.options_08.graphics_flag_25) {
            bool wait = false;
            while (self.running_04c) {
                if (TryEnterCriticalSection(&self.scene_lock_094.critical_section_04) > 0) {
                    bool rendered = false;
                    if (self.previous_scene_07c) {
                        rendered = self.previous_scene_07c->render();
                        if (rendered && self.fade_078)
                            rendered = self.fade_078->render();
                    }
                    if (rendered) {
                        present_d3d_frame();
                        ++self.render_count_044;
                    } else {
                        wait = true;
                    }
                    LeaveCriticalSection(&self.scene_lock_094.critical_section_04);
                    if (!wait)
                        continue;
                }
                WaitForSingleObject(self.event_060, 1);
                wait = false;
            }
        } else {
            void *pause_event = CreateEventA(0, 0, 0, 0);
            WaitForSingleObject(self.event_060, 0xffffffffu);
            while (self.running_04c) {
                for (int attempt = 0; attempt < 16; ++attempt) {
                    if (g_render_mode_manager.reset_flag_2a
                            && TryEnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04) > 0) {
                        if (g_d3d_backend.swap_chain_024->Present(0, 0, 0, 0, 1) != 0) {
                            LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                        } else {
                            g_render_mode_manager.reset_flag_2a = 0;
                            LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                            ++self.present_count_048;
                            break;
                        }
                    }
                    unsigned long (__stdcall &wait)(void *, unsigned long) = WaitForSingleObject;
                    wait(pause_event, 1);
                }
                WaitForSingleObject(self.event_060, 0xffffffffu);
            }
            CloseHandle(pause_event);
        }
    } catch (int) {
        self.running_04c = false;
    }
    CloseHandle(self.event_060);
}
typedef char GraphicsWorkerRenderCountOffset[offsetof(ApplicationState, render_count_044) == 0x44 ? 1 : -1];
typedef char GraphicsWorkerPresentCountOffset[offsetof(ApplicationState, present_count_048) == 0x48 ? 1 : -1];
typedef char GraphicsWorkerRunOffset[offsetof(ApplicationState, running_04c) == 0x4c ? 1 : -1];
typedef char GraphicsWorkerEventOffset[offsetof(ApplicationState, event_060) == 0x60 ? 1 : -1];
typedef char GraphicsWorkerSceneOffset[offsetof(ApplicationState, previous_scene_07c) == 0x7c ? 1 : -1];
} // namespace th105
