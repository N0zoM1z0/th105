#include "audio/BgmStreamRuntime.hpp"
#include <stddef.h>

namespace th105 {

OggStreamSource::OggStreamSource() : stream_size(0)
{
}

BgmStreamRuntime::BgmStreamRuntime()
{
    stream_gain = 1.0f;
    start_deadline_ms = 0;
    fade_duration_ms = 0;
    fade_start_ms = 0;
    initialized = false;
    retire_requested = false;
    start_mode = BgmWaitForStart;
    handoff_source = 0;
    handoff_destination = 0;
}

OggStreamSource::~OggStreamSource() {}

BgmStreamRuntime::~BgmStreamRuntime()
{
    if (handoff_source)
        handoff_source->handoff_destination = 0;
    if (playback_buffer.sound_buffer) {
        playback_buffer.sound_buffer->release();
        playback_buffer.sound_buffer = 0;
    }
    if (decoder.stream_size) {
        if (decoder.reader)
            delete decoder.reader;
        decoder.reader = 0;
        ov_clear(&decoder.vorbis_file);
        decoder.stream_size = 0;
    }
}

typedef char OggStreamLayout[
    sizeof(OggStreamSource) == 0x1310 &&
    offsetof(OggStreamSource, vorbis_file) == 0x10 &&
    offsetof(OggStreamSource, vorbis_info) == 0x2e0 &&
    offsetof(OggStreamSource, loop_start) == 0x12e8 &&
    offsetof(OggStreamSource, pcm_format) == 0x12f8 ? 1 : -1];
typedef char BgmStreamLayout[
    sizeof(BgmStreamRuntime) == 0x1378 &&
    offsetof(BgmStreamRuntime, start_mode) == 0x1c &&
    offsetof(BgmStreamRuntime, initialized) == 0x20 &&
    offsetof(BgmStreamRuntime, playback_buffer) == 0x24 &&
    offsetof(BgmStreamRuntime, decoder) == 0x30 &&
    offsetof(BgmStreamRuntime, write_offset_bytes) == 0x1340 &&
    offsetof(BgmStreamRuntime, previous_write_offset_bytes) == 0x1344 &&
    offsetof(BgmStreamRuntime, eof_offset_bytes) == 0x1348 &&
    offsetof(BgmStreamRuntime, start_deadline_ms) == 0x134c &&
    offsetof(BgmStreamRuntime, fade_start_ms) == 0x1350 &&
    offsetof(BgmStreamRuntime, fade_duration_ms) == 0x1354 &&
    offsetof(BgmStreamRuntime, stream_gain) == 0x1358 &&
    offsetof(BgmStreamRuntime, fade_initial_gain) == 0x135c &&
    offsetof(BgmStreamRuntime, fade_target_gain) == 0x1360 &&
    offsetof(BgmStreamRuntime, master_gain_scale) == 0x1364 &&
    offsetof(BgmStreamRuntime, retire_requested) == 0x1368 &&
    offsetof(BgmStreamRuntime, handoff_source) == 0x136c &&
    offsetof(BgmStreamRuntime, handoff_destination) == 0x1370 ? 1 : -1];

} // namespace th105
