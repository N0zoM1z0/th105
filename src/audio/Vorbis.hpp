#pragma once

namespace th105 {

typedef long long OggOffset;

// The decoder owns this library state; the game passes its address to vorbisfile.
struct OggVorbisFile {
    unsigned char opaque[0x2d0];
};

// The prefix consumed by the game. The library owns the object returned by ov_info.
struct VorbisInfo {
    long version;
    int channels;
    long sample_rate;
};

typedef unsigned long(__cdecl *OggReadCallback)(void *buffer, unsigned long item_size,
                                                unsigned long item_count, void *data_source);
typedef int(__cdecl *OggSeekCallback)(void *data_source, OggOffset offset, int origin);

struct OggCallbacks {
    OggReadCallback read;
    OggSeekCallback seek;
    int(__cdecl *close)(void *data_source);
    long(__cdecl *tell)(void *data_source);
};

extern "C" int __cdecl ov_open_callbacks(void *data_source, OggVorbisFile *file,
                                         const char *initial_data, long initial_data_size,
                                         OggCallbacks callbacks);
extern "C" int __cdecl ov_clear(OggVorbisFile *file);
extern "C" VorbisInfo *__cdecl ov_info(OggVorbisFile *file, int link);
extern "C" long __cdecl ov_read(OggVorbisFile *file, char *buffer, int length, int big_endian,
                                int word_size, int signed_samples, int *bitstream);
extern "C" double __cdecl ov_time_tell(OggVorbisFile *file);
extern "C" int __cdecl ov_time_seek(OggVorbisFile *file, double position);

} // namespace th105
