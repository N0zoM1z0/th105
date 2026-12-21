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
    if (buffer.sound_buffer)
        buffer.sound_buffer->play(0, 0, DsPlayLooping);
}

static bool is_playing(BgmBufferRuntime &buffer)
{
    ULong status;
    buffer.sound_buffer->get_status(&status);
    return (status & DsStatusPlaying) != 0;
}

static void stop_buffer(BgmBufferRuntime &buffer)
{
    buffer.sound_buffer->stop();
}

void BgmStreamRuntime::transition(int delay_ms, float target_gain, int retire_after_fade, int duration_ms)
{
    if (duration_ms <= 0) {
        __declspec(align(8)) const float requested_gain = target_gain;
        stream_gain = requested_gain;
        float effective = requested_gain * master_gain_scale;
        int volume;
        if (effective <= bgm_minimum_gain)
            volume = -10000;
        else
            volume = linear_gain_to_ds_volume(effective);
        playback_buffer.set_volume(volume);
    } else {
        fade_start_ms = timeGetTime() + delay_ms;
        fade_initial_gain = stream_gain;
        fade_duration_ms = duration_ms;
        fade_target_gain = target_gain;
        retire_requested = static_cast<unsigned char>(retire_after_fade);
    }
}

void BgmService::schedule_or_start(unsigned handle, int delay_ms)
{
    EnterCriticalSection(&lock.critical_section_04);
    BgmStreamRuntime *stream = manager.lookup(handle);
    if (stream != 0) {
        stream->start_mode = BgmStartWhenReady;
        if (delay_ms != 0) {
            stream->start_deadline_ms = timeGetTime() + delay_ms;
        } else if (stream->initialized != 0) {
            stream->start_deadline_ms = 0;
            play_looping(stream->playback_buffer);
        } else {
            stream->start_deadline_ms = timeGetTime();
        }
    }
    LeaveCriticalSection(&lock.critical_section_04);
}

void BgmService::stop(unsigned handle)
{
    EnterCriticalSection(&lock.critical_section_04);
    BgmStreamRuntime *stream = manager.lookup(handle);
    if (stream != 0) {
        stream->start_mode = BgmWaitForStart;
        if (stream->initialized != 0 && stream->playback_buffer.sound_buffer != 0 &&
            is_playing(stream->playback_buffer))
            stop_buffer(stream->playback_buffer);
    }
    LeaveCriticalSection(&lock.critical_section_04);
}

void BgmService::fade(unsigned handle, int duration_ms, int delay_ms, int retire_after_fade)
{
    EnterCriticalSection(&lock.critical_section_04);
    BgmStreamRuntime *stream = manager.lookup(handle);
    if (stream != 0)
        stream->transition(delay_ms, 0.0f, retire_after_fade, duration_ms);
    LeaveCriticalSection(&lock.critical_section_04);
}

void BgmService::set_level(unsigned handle, int duration_ms, int delay_ms, float gain)
{
    EnterCriticalSection(&lock.critical_section_04);
    BgmStreamRuntime *stream = manager.lookup(handle);
    if (stream != 0)
        stream->transition(delay_ms, gain, 0, duration_ms);
    LeaveCriticalSection(&lock.critical_section_04);
}

} // namespace th105
