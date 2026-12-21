// Complete singleton control loop; target/EH facts and residuals in
// docs/APPLICATION_CONTROL_WORKER_2026_10_16.md.
#include "platform/ApplicationState.hpp"
#include "engine/RenderModeManager.hpp"
#include "engine/SceneBase.hpp"
#include "engine/SceneManager.hpp"
#include "input/DirectInputInterfaces.hpp"
#include "input/InputManager.hpp"
#include "ui/scene/Fade.hpp"
#include <float.h>
#include <string.h>

// The worker inlines start(), but calls the separate wait_for_exit entry.
// A combined LTCG context that already compiles the thread-handle methods
// in another translation unit defines TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE.
#ifndef TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE
#define TH105_SEPARATE_BATTLE_THREAD_WAIT
#include "platform/BattleThreadHandleRuntime.cpp"
#undef TH105_SEPARATE_BATTLE_THREAD_WAIT
#else
#include "platform/BattleThreadHandle.hpp"
#endif

namespace th105 {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(void *, const char *);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" unsigned long __stdcall bootstrap_scene_creation_thread(void *);
extern "C" void __cdecl application_commit_pending_scene();
void *__cdecl create_audio_scheduler_listener_event();
int __stdcall wait_audio_scheduler_listener_event(void *);
int __stdcall remove_audio_scheduler_listener_event(void *);
extern const char control_fps_format[], control_fps_prefix[];

extern ApplicationState g_application_state;

extern "C" void __cdecl application_control_worker()
{
    unsigned char ready;
    ApplicationState *owner;
    unsigned fp_state;
    void *listener;
    char title[256];
    owner = &g_application_state;
    listener = create_audio_scheduler_listener_event();
    ApplicationState &self = g_application_state;
    _controlfp_s(&fp_state, 0, 0);
    _controlfp_s(&fp_state, _RC_UP, _MCW_RC);
    try {
        while (self.running) {
            unsigned long previous_time = self.timestamp;
            if (timeGetTime() - previous_time >= 1000) {
                self.control_fps = self.control_count;
                self.render_fps = self.render_count;
                self.present_fps = self.present_count;
                self.timestamp = previous_time + 1000;
                self.control_count = 0;
                self.render_count = 0;
                self.present_count = 0;
                if (self.options_08.show_fps_in_title) {
                    wsprintfA(title, control_fps_format, control_fps_prefix,
                        self.control_fps, self.render_fps, self.present_fps);
                    SetWindowTextA(self.window_00, title);
                }
            }
            if (self.options_08.input_enabled) {
                poll_direct_input_gamepads();
                IDirectInputDevice8 *keyboard = static_cast<IDirectInputDevice8 *>(
                    g_direct_input_backend.keyboard_device);
                if (keyboard && keyboard->get_device_state(
                        sizeof(g_direct_input_backend.raw_keyboard_state),
                        g_direct_input_backend.raw_keyboard_state) < 0) {
                    static_cast<IDirectInputDevice8 *>(g_direct_input_backend.keyboard_device)->acquire();
                    memset(g_direct_input_backend.raw_keyboard_state, 0,
                        sizeof(g_direct_input_backend.raw_keyboard_state));
                }
                IDirectInputDevice8 *mouse = static_cast<IDirectInputDevice8 *>(
                    g_direct_input_backend.mouse_device);
                if (mouse && mouse->get_device_state(
                        sizeof(g_control_mouse_state), &g_control_mouse_state) < 0)
                    static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device)->acquire();
            }
            self.manager->update();
            if (self.active_scene_id == self.requested_scene_id) {
                if (self.fade)
                    self.fade->update_fade();
                if (self.active_scene) {
                    self.requested_scene_id = self.active_scene->update();
                    if (self.requested_scene_id == -1) {
                        self.running = false;
                        goto frame_pacing;
                    }
                    ++self.control_count;
                }
                if (self.requested_scene_id != self.active_scene_id) {
                    self.scene_creation.start(bootstrap_scene_creation_thread, 0);
                }
            } else if (!self.fade || self.fade->advance_to_midpoint()) {
                application_commit_pending_scene();
            }
        frame_pacing:
            if (!self.options_08.vsync_enabled) {
                if (!g_render_mode_manager.frame_pending_present) {
                    EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                    g_render_mode_manager.frame_pending_present = 0;
                    LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                    IScene *const scene = self.active_scene;
                    ready = scene ? static_cast<unsigned char>(scene->render()) & 1 : 0;
                    ready &= self.manager->render();
                    if (self.fade)
                        ready &= static_cast<unsigned char>(self.fade->render());
                    if (ready) {
                        EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                        g_render_mode_manager.frame_pending_present = 1;
                        LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
                        if (present_d3d_frame())
                            ++self.render_count;
                        else
                            SetEvent(self.graphics_wake_event);
                    }
                } else {
                    SetEvent(self.graphics_wake_event);
                }
            }
            wait_audio_scheduler_listener_event(listener);
        }
    } catch (int) {
        owner->running = false;
    }
    _controlfp_s(&fp_state, _CW_DEFAULT, 0xffffffffu);
    remove_audio_scheduler_listener_event(listener);
}
typedef char ControlWorkerTimestampOffset[offsetof(ApplicationState, timestamp) == 0x38 ? 1 : -1];
typedef char ControlWorkerRunningOffset[offsetof(ApplicationState, running) == 0x4c ? 1 : -1];
typedef char ControlWorkerSceneThreadOffset[offsetof(ApplicationState, scene_creation) == 0x64 ? 1 : -1];
typedef char ControlWorkerManagerOffset[offsetof(ApplicationState, manager) == 0x74 ? 1 : -1];
typedef char ControlWorkerSceneOffset[offsetof(ApplicationState, active_scene) == 0x7c ? 1 : -1];
typedef char ControlWorkerStateOffset[offsetof(ApplicationState, requested_scene_id) == 0xb0 ? 1 : -1];
} // namespace th105
