// Complete singleton control loop; target/EH facts and residuals in
// docs/APPLICATION_CONTROL_WORKER_2026_10_16.md.
#include "platform/ApplicationState.hpp"
#include "engine/RenderModeManager.hpp"
#include "engine/SceneBase.hpp"
#include "engine/SceneManager.hpp"
#include "input/InputManager.hpp"
#include "ui/Fade.hpp"
#include <float.h>
#include <string.h>

// The worker inlines start(), but calls the separate wait_for_exit entry.
#define TH105_SEPARATE_BATTLE_THREAD_WAIT
#include "platform/BattleThreadHandleRuntime.cpp"
#undef TH105_SEPARATE_BATTLE_THREAD_WAIT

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

struct ControlInputDevice {
    virtual long __stdcall QueryInterface(const void *, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetCapabilities(void *) = 0;
    virtual long __stdcall EnumObjects(void *, void *, unsigned) = 0;
    virtual long __stdcall GetProperty(const void *, void *) = 0;
    virtual long __stdcall SetProperty(const void *, const void *) = 0;
    virtual long __stdcall Acquire() = 0;
    virtual long __stdcall Unacquire() = 0;
    virtual long __stdcall GetDeviceState(unsigned, void *) = 0;
};
struct ControlMouseState20 {
    long x, y, wheel;
    unsigned char buttons[8];
};
extern ControlMouseState20 g_control_mouse_state;
extern ApplicationState g_application_state;

extern "C" void __cdecl application_control_worker()
{
    struct WorkerState {
        unsigned char ready;
        ApplicationState *owner;
        unsigned fp_state;
        void *listener;
        char title[260];
    };
    WorkerState state;
    state.owner = &g_application_state;
    state.listener = create_audio_scheduler_listener_event();
    ApplicationState &self = g_application_state;
    _controlfp_s(&state.fp_state, 0, 0);
    _controlfp_s(&state.fp_state, _RC_UP, _MCW_RC);
    try {
        while (self.running_04c) {
            unsigned long previous_time = self.timestamp_038;
            if (timeGetTime() - previous_time >= 1000) {
                const int control_count = self.control_count_034;
                const int render_count = self.render_count_044;
                const int present_count = self.present_count_048;
                self.control_fps_030 = control_count;
                self.render_fps_03c = render_count;
                self.present_fps_040 = present_count;
                self.timestamp_038 = previous_time + 1000;
                self.control_count_034 = 0;
                self.render_count_044 = 0;
                self.present_count_048 = 0;
                if (self.options_08.flag_26) {
                    wsprintfA(state.title, control_fps_format, control_fps_prefix,
                        self.control_fps_030, self.render_fps_03c, self.present_fps_040);
                    SetWindowTextA(self.window_00, state.title);
                }
            }
            if (self.options_08.input_enabled_21) {
                poll_direct_input_gamepads();
                if (g_direct_input_backend.keyboard_device
                        && static_cast<ControlInputDevice *>(g_direct_input_backend.keyboard_device)->GetDeviceState(
                            sizeof(g_direct_input_backend.raw_keyboard_state), g_direct_input_backend.raw_keyboard_state) < 0) {
                    static_cast<ControlInputDevice *>(g_direct_input_backend.keyboard_device)->Acquire();
                    memset(g_direct_input_backend.raw_keyboard_state, 0, sizeof(g_direct_input_backend.raw_keyboard_state));
                }
                if (g_direct_input_backend.mouse_device
                        && static_cast<ControlInputDevice *>(g_direct_input_backend.mouse_device)->GetDeviceState(
                            sizeof(g_control_mouse_state), &g_control_mouse_state) < 0)
                    static_cast<ControlInputDevice *>(g_direct_input_backend.mouse_device)->Acquire();
            }
            self.manager_074->update();
            if (self.active_state_0b4 == self.requested_state_0b0) {
                if (self.fade_078)
                    self.fade_078->update_fade();
                if (self.previous_scene_07c) {
                    self.requested_state_0b0 = self.previous_scene_07c->update();
                    if (self.requested_state_0b0 == -1) {
                        self.running_04c = false;
                        goto frame_pacing;
                    }
                    ++self.control_count_034;
                }
                if (self.requested_state_0b0 != self.active_state_0b4) {
                    self.scene_creation_064.start(bootstrap_scene_creation_thread, 0);
                }
            } else if (!self.fade_078 || self.fade_078->advance_to_midpoint()) {
                application_commit_pending_scene();
            }
        frame_pacing:
            if (self.options_08.graphics_flag_25)
                goto frame_wait;
            if (g_render_mode_manager.reset_flag_2a)
                goto notify_graphics;

            EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
            g_render_mode_manager.reset_flag_2a = 0;
            LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
            {
                state.ready = 1;
                if (self.previous_scene_07c)
                    state.ready &= static_cast<unsigned char>(self.previous_scene_07c->render());
                else
                    state.ready = 0;
                state.ready &= self.manager_074->render();
                if (self.fade_078)
                    state.ready &= static_cast<unsigned char>(self.fade_078->render());
                if (!state.ready)
                    goto frame_wait;
            }

            EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
            g_render_mode_manager.reset_flag_2a = 1;
            LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
            if (present_d3d_frame()) {
                ++self.render_count_044;
                wait_audio_scheduler_listener_event(state.listener);
                continue;
            }
        notify_graphics:
            SetEvent(self.event_060);
        frame_wait:
            wait_audio_scheduler_listener_event(state.listener);
        }
    } catch (int) {
        state.owner->running_04c = false;
    }
    _controlfp_s(&state.fp_state, _CW_DEFAULT, 0xffffffffu);
    remove_audio_scheduler_listener_event(state.listener);
}
typedef char ControlWorkerMouseSize[sizeof(ControlMouseState20) == 20 ? 1 : -1];
typedef char ControlWorkerTimestampOffset[offsetof(ApplicationState, timestamp_038) == 0x38 ? 1 : -1];
typedef char ControlWorkerRunningOffset[offsetof(ApplicationState, running_04c) == 0x4c ? 1 : -1];
typedef char ControlWorkerSceneThreadOffset[offsetof(ApplicationState, scene_creation_064) == 0x64 ? 1 : -1];
typedef char ControlWorkerManagerOffset[offsetof(ApplicationState, manager_074) == 0x74 ? 1 : -1];
typedef char ControlWorkerSceneOffset[offsetof(ApplicationState, previous_scene_07c) == 0x7c ? 1 : -1];
typedef char ControlWorkerStateOffset[offsetof(ApplicationState, requested_state_0b0) == 0xb0 ? 1 : -1];
} // namespace th105
