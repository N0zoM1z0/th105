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
    active_20 = false;
    name_00 = path;
    gain_1358 = gain;
    state_1c = 3;
    master_1364 = master;
    flag_1368 = false;
    transition_1350 = 0;
    target_1360 = gain;
    duration_1354 = 0;
    start_135c = gain;
    next_136c = 0;
}
#ifdef TH105_BGM_PLAY_LOCAL_OPTIMIZATION
// Keep the immediate-start caller visible without making start inherit its alignment.
#pragma optimize("g", off)
#endif
bool BgmLoadServiceView::play(BgmHandleResult handle, const char *path, bool queued, float gain)
{
    BgmStreamRuntime *stream = manager_38.lookup(handle.value);
    if (stream) {
        stream->prepare(path, gain_ac * gain_b0, gain);
        if (queued) {
            pending_94.push_front(handle);
            SetEvent(loading_event_14);
            return true;
        }
        if (stream->start()) {
            EnterCriticalSection(&lock_1c.critical_section_04);
            active_88.push_back(handle);
            LeaveCriticalSection(&lock_1c.critical_section_04);
            return true;
        }
        retired_a0.push_back(handle);
        SetEvent(loading_event_14);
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
void BgmLoadServiceView::set_master_gain(float requested_gain)
{
    __declspec(align(8)) const float gain = requested_gain;
    if (gain < 0.0f) gain_ac = 0.0f;
    else if (gain > 1.0f) gain_ac = 1.0f;
    else gain_ac = gain;
    EnterCriticalSection(&lock_1c.critical_section_04);
    for (std::list<BgmHandleResult>::iterator it = active_88.begin(); it != active_88.end(); ++it) {
        BgmStreamRuntime *stream = manager_38.lookup(it->value);
        if (stream) {
            float master = gain_ac * gain_b0;
            stream->master_1364 = master;
            if (stream->active_20) {
                float effective = master * stream->gain_1358;
                long volume = effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective);
                stream->buffer_24.set_volume(volume);
            }
        }
    }
    LeaveCriticalSection(&lock_1c.critical_section_04);
}
#pragma fenv_access(off)
#pragma float_control(pop)
}
