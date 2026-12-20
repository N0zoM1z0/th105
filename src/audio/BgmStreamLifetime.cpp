#include "audio/BgmStreamRuntime.hpp"
#include <stddef.h>

namespace th105 {

extern "C" int __cdecl ov_clear(OggVorbisFile *file);

OggStreamSource::OggStreamSource() : stream_size(0)
{
}

BgmStreamRuntime::BgmStreamRuntime()
{
    gain_1358 = 1.0f;
    scheduled = 0;
    duration_1354 = 0;
    transition_1350 = 0;
    active = false;
    flag_1368 = false;
    state_1c = 3;
    next = 0;
    previous = 0;
}

OggStreamSource::~OggStreamSource() {}

BgmStreamRuntime::~BgmStreamRuntime()
{
    if (next)
        next->previous = 0;
    if (buffer_24.resource_04) {
        buffer_24.resource_04->release();
        buffer_24.resource_04 = 0;
    }
    if (source_30.stream_size) {
        if (source_30.reader)
            delete source_30.reader;
        source_30.reader = 0;
        ov_clear(&source_30.vorbis_file);
        source_30.stream_size = 0;
    }
}

typedef char OggStreamLayout[
    sizeof(OggStreamSource) == 0x1310 &&
    offsetof(OggStreamSource, vorbis_file) == 0x10 &&
    offsetof(OggStreamSource, loop_start) == 0x12e8 ? 1 : -1];
typedef char BgmStreamLayout[
    sizeof(BgmStreamRuntime) == 0x1378 &&
    offsetof(BgmStreamRuntime, source_30) == 0x30 &&
    offsetof(BgmStreamRuntime, cursor) == 0x1340 &&
    offsetof(BgmStreamRuntime, scheduled) == 0x134c &&
    offsetof(BgmStreamRuntime, gain_1358) == 0x1358 ? 1 : -1];

} // namespace th105
