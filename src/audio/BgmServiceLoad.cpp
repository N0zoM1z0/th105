// Actual stream providers and checked handle lookup used by service4036E0.
#include "assets/ResourceHandleManager.hpp"
#include <string.h>
#ifndef TH105_WAVE_MERGED
#include "audio/BgmStreamRuntime.cpp"
#endif
#include "audio/BgmServiceLookup.cpp"

namespace th105 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
void BgmStreamRuntime::prepare(std::string path, float master, float gain)
{
    initialized = false;
    source_path = path;
    stream_gain = gain;
    start_mode = BgmWaitForStart;
    master_gain_scale = master;
    retire_requested = false;
    fade_start_ms = 0;
    fade_target_gain = gain;
    fade_duration_ms = 0;
    fade_initial_gain = gain;
    handoff_source = 0;
}
#ifdef TH105_BGM_PLAY_LOCAL_OPTIMIZATION
// Keep the immediate-start caller visible without making start inherit its alignment.
#pragma optimize("g", off)
#endif
bool BgmService::play(BgmHandleResult handle, const char *path, bool queued, float gain)
{
    BgmStreamRuntime *stream = manager.lookup(handle.value);
    if (stream) {
        stream->prepare(path, gain_ac * gain_b0, gain);
        if (queued) {
            pending_94.push_front(handle);
            SetEvent(loading_event);
            return true;
        }
        if (stream->start()) {
            EnterCriticalSection(&lock.critical_section_04);
            active_88.push_back(handle);
            LeaveCriticalSection(&lock.critical_section_04);
            return true;
        }
        retired_a0.push_back(handle);
        SetEvent(loading_event);
    }
    return true;
}
#ifdef TH105_BGM_PLAY_LOCAL_OPTIMIZATION
#pragma optimize("", on)
#endif
}

namespace th105 {
#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#pragma float_control(except, off)
void BgmService::set_master_gain(float requested_gain)
{
    __declspec(align(8)) const float gain = requested_gain;
    if (gain < 0.0f) gain_ac = 0.0f;
    else if (gain > 1.0f) gain_ac = 1.0f;
    else gain_ac = gain;
    EnterCriticalSection(&lock.critical_section_04);
    for (std::list<BgmHandleResult>::iterator it = active_88.begin(); it != active_88.end(); ++it) {
        BgmStreamRuntime *stream = manager.lookup(it->value);
        if (stream) {
            float master = gain_ac * gain_b0;
            stream->master_gain_scale = master;
            if (stream->initialized) {
                float effective = master * stream->stream_gain;
                long volume = effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective);
                stream->playback_buffer.set_volume(volume);
            }
        }
    }
    LeaveCriticalSection(&lock.critical_section_04);
}
#pragma fenv_access(off)
#pragma float_control(pop)
}
