#include "audio/BgmService.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#ifndef TH105_WAVE_MERGED
#include "audio/BgmServiceLookup.cpp"
#endif

#if !defined(TH105_WAVE_MERGED) && !defined(TH105_BGM_BUFFER_VOLUME_ELSEWHERE)
#include "audio/BgmBufferVolume.cpp"
#include <math.h>
#pragma function(log10)

namespace th105 {
extern const float logarithmic_volume_scale, direct_sound_volume_units;
int __stdcall linear_gain_to_ds_volume(float gain)
{
    gain = static_cast<float>(log10(static_cast<double>(gain)));
    int volume = static_cast<int>(direct_sound_volume_units * logarithmic_volume_scale * gain);
    if (volume < -10000) return -10000;
    if (volume > 0) return 0;
    return volume;
}
}
#endif

namespace th105 {

static void play_looping(BgmBufferRuntime &buffer)
{
    if (buffer.resource_04)
        buffer.resource_04->play(0, 0, 1);
}

static bool is_playing(BgmBufferRuntime &buffer)
{
    ULong status;
    buffer.resource_04->get_status(&status);
    return (status & 1) != 0;
}

static void stop_buffer(BgmBufferRuntime &buffer)
{
    buffer.resource_04->stop();
}

void BgmStreamRuntime::transition(int delay, float level, int retire, int duration)
{
    if (duration <= 0) {
        __declspec(align(8)) const float requested_gain = level;
        gain_1358 = requested_gain;
        float effective = requested_gain * master_1364;
        int volume;
        if (effective <= bgm_minimum_gain)
            volume = -10000;
        else
            volume = linear_gain_to_ds_volume(effective);
        buffer_24.set_volume(volume);
    } else {
        transition_1350 = timeGetTime() + delay;
        start_135c = gain_1358;
        duration_1354 = duration;
        target_1360 = level;
        flag_1368 = static_cast<unsigned char>(retire);
    }
}

void BgmLoadServiceView::schedule_or_start(unsigned handle, int delay)
{
    EnterCriticalSection(&lock_1c.critical_section_04);
    BgmStreamRuntime *stream = manager_38.lookup(handle);
    if (stream != 0) {
        stream->state_1c = 0;
        if (delay != 0) {
            stream->scheduled_134c = timeGetTime() + delay;
        } else if (stream->active_20 != 0) {
            stream->scheduled_134c = 0;
            play_looping(stream->buffer_24);
        } else {
            stream->scheduled_134c = timeGetTime();
        }
    }
    LeaveCriticalSection(&lock_1c.critical_section_04);
}

void BgmLoadServiceView::stop(unsigned handle)
{
    EnterCriticalSection(&lock_1c.critical_section_04);
    BgmStreamRuntime *stream = manager_38.lookup(handle);
    if (stream != 0) {
        stream->state_1c = 3;
        if (stream->active_20 != 0 && stream->buffer_24.resource_04 != 0 &&
            is_playing(stream->buffer_24))
            stop_buffer(stream->buffer_24);
    }
    LeaveCriticalSection(&lock_1c.critical_section_04);
}

void BgmLoadServiceView::fade(unsigned handle, int duration, int delay, int retire)
{
    EnterCriticalSection(&lock_1c.critical_section_04);
    BgmStreamRuntime *stream = manager_38.lookup(handle);
    if (stream != 0)
        stream->transition(delay, 0.0f, retire, duration);
    LeaveCriticalSection(&lock_1c.critical_section_04);
}

void BgmLoadServiceView::set_level(unsigned handle, int duration, int delay, float gain)
{
    EnterCriticalSection(&lock_1c.critical_section_04);
    BgmStreamRuntime *stream = manager_38.lookup(handle);
    if (stream != 0)
        stream->transition(delay, gain, 0, duration);
    LeaveCriticalSection(&lock_1c.critical_section_04);
}

} // namespace th105
