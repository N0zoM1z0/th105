#include "audio/BgmStream.hpp"
#include <stddef.h>

namespace th105 {

OggStreamSource::OggStreamSource() : stream_size(0)
{
}

BgmStream::BgmStream()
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

OggStreamSource::~OggStreamSource()
{
}

BgmStream::~BgmStream()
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

typedef char OggStreamLayout[sizeof(OggStreamSource) == 0x1310 &&
                                     offsetof(OggStreamSource, vorbis_file) == 0x10 &&
                                     offsetof(OggStreamSource, vorbis_info) == 0x2e0 &&
                                     offsetof(OggStreamSource, loop_start) == 0x12e8 &&
                                     offsetof(OggStreamSource, pcm_format) == 0x12f8
                                 ? 1
                                 : -1];
typedef char BgmStreamLayout[sizeof(BgmStream) == 0x1378 &&
                                     offsetof(BgmStream, start_mode) == 0x1c &&
                                     offsetof(BgmStream, initialized) == 0x20 &&
                                     offsetof(BgmStream, playback_buffer) == 0x24 &&
                                     offsetof(BgmStream, decoder) == 0x30 &&
                                     offsetof(BgmStream, write_offset_bytes) == 0x1340 &&
                                     offsetof(BgmStream, previous_write_offset_bytes) == 0x1344 &&
                                     offsetof(BgmStream, eof_offset_bytes) == 0x1348 &&
                                     offsetof(BgmStream, start_deadline_ms) == 0x134c &&
                                     offsetof(BgmStream, fade_start_ms) == 0x1350 &&
                                     offsetof(BgmStream, fade_duration_ms) == 0x1354 &&
                                     offsetof(BgmStream, stream_gain) == 0x1358 &&
                                     offsetof(BgmStream, fade_initial_gain) == 0x135c &&
                                     offsetof(BgmStream, fade_target_gain) == 0x1360 &&
                                     offsetof(BgmStream, master_gain_scale) == 0x1364 &&
                                     offsetof(BgmStream, retire_requested) == 0x1368 &&
                                     offsetof(BgmStream, handoff_source) == 0x136c &&
                                     offsetof(BgmStream, handoff_destination) == 0x1370
                                 ? 1
                                 : -1];

} // namespace th105
