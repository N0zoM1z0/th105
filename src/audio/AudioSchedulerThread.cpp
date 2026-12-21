#include "AudioSchedulerRuntime.hpp"
// Preserve the native repeated drift evaluation and single-precision rounding
// even when this callback is included in a whole-owner LTCG translation unit.
#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#pragma float_control(except, off)
namespace th105 {
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *,int,int,const char *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *,unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
unsigned long __stdcall AudioScheduler_thread_main(void *)
{
    void *wait_event = CreateEventA(0, 0, 0, 0);
    float correction_per_tick_ms = 0.0f;
    float window_correction_ms = 0.0f;
    float pending_fraction_ms = 0.0f;
    int correction_limit_ms = 1000 - g_audio_scheduler_state.tick_wait_ms * 60;
    int scheduled_wait_ms = 0;
    bool used_wait_adjustment = false;
    unsigned long window_start_ms = timeGetTime();

    while (g_audio_scheduler_state.running) {
        int past_window_ms = static_cast<int>(timeGetTime() - window_start_ms - 1000);
        if (past_window_ms >= 0) {
            if (used_wait_adjustment) {
                used_wait_adjustment = false;
            } else {
                // The target repeats the calculation and rounds each comparison to float.
                float selected_drift_ms;
                if (window_correction_ms > static_cast<float>(
                        scheduled_wait_ms - g_audio_scheduler_state.tick_wait_ms * 60.0f - past_window_ms))
                    selected_drift_ms = window_correction_ms;
                else
                    selected_drift_ms = scheduled_wait_ms - g_audio_scheduler_state.tick_wait_ms * 60.0f - past_window_ms;
                if (correction_limit_ms < selected_drift_ms)
                    window_correction_ms = static_cast<float>(correction_limit_ms);
                else if (!(window_correction_ms > static_cast<float>(
                        scheduled_wait_ms - g_audio_scheduler_state.tick_wait_ms * 60.0f - past_window_ms)))
                    window_correction_ms = scheduled_wait_ms - g_audio_scheduler_state.tick_wait_ms * 60.0f - past_window_ms;
                correction_per_tick_ms = window_correction_ms / 60.0f;
            }
            scheduled_wait_ms = 0;
            window_start_ms += 1000;
        }

        pending_fraction_ms += correction_per_tick_ms;
        scheduled_wait_ms += g_audio_scheduler_state.tick_wait_ms;
        int extra_wait_ms = 0;
        if (pending_fraction_ms >= 1.0f) {
            pending_fraction_ms -= 1.0f;
            extra_wait_ms = 1;
            scheduled_wait_ms += extra_wait_ms;
        }
        if (g_audio_scheduler_state.next_wait_adjustment_ms) {
            WaitForSingleObject(wait_event, g_audio_scheduler_state.next_wait_adjustment_ms +
                                g_audio_scheduler_state.tick_wait_ms + extra_wait_ms);
            g_audio_scheduler_state.next_wait_adjustment_ms = 0;
            used_wait_adjustment = true;
        } else {
            WaitForSingleObject(wait_event, g_audio_scheduler_state.tick_wait_ms + extra_wait_ms);
        }

        EnterCriticalSection(&g_audio_scheduler_state.listener_lock.critical_section_04);
        std::list<void *>::const_iterator it = g_audio_scheduler_state.listener_events.begin();
        std::list<void *>::const_iterator end = g_audio_scheduler_state.listener_events.end();
        for (; it != end; ++it)
            SetEvent(*it);
        LeaveCriticalSection(&g_audio_scheduler_state.listener_lock.critical_section_04);
    }
    CloseHandle(wait_event);
    return 0;
}
}

#pragma fenv_access(off)
#pragma float_control(pop)
