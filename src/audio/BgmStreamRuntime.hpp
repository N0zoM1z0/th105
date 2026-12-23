#pragma once

#include "assets/FileReader.hpp"
#include "audio/BgmBufferRuntime.hpp"
#include "audio/VorbisRuntime.hpp"
#include "audio/WaveFormat.hpp"
#include <string>

namespace th105 {

struct OggStreamSource : FileReaderOwner {
    unsigned long stream_size;
    long position_adjustment;
    unsigned long unused_after_adjustment;
    OggVorbisFile vorbis_file;
    VorbisInfo *vorbis_info;
    unsigned char unused_decode_scratch[0x1004];
    double loop_start;
    double loop_end;
    WaveFormatExStorage20 pcm_format;

    OggStreamSource();
    ~OggStreamSource();
    bool open(const char *path);
    void load_sfl_metadata(const char *path);
};

enum BgmStartMode {
    BgmStartWhenReady = 0,
    BgmWaitForStart = 3
};

struct BgmStreamRuntime {
    std::string source_path;
    BgmStartMode start_mode;
    bool initialized;
    BgmBufferRuntime playback_buffer;
    OggStreamSource decoder;
    unsigned write_offset_bytes;
    unsigned previous_write_offset_bytes;
    unsigned eof_offset_bytes;
    unsigned start_deadline_ms;
    unsigned fade_start_ms;
    int fade_duration_ms;
    float stream_gain;
    float fade_initial_gain;
    float fade_target_gain;
    float master_gain_scale;
    unsigned char retire_requested;
    BgmStreamRuntime *handoff_source;
    BgmStreamRuntime *handoff_destination;
    unsigned unused_tail;
    BgmStreamRuntime();
    ~BgmStreamRuntime();
    bool start();
    bool update();
    void handoff(BgmStreamRuntime *source);
    void transition(int delay_ms, float target_gain, int retire_after_fade, int duration_ms);
    void prepare(std::string path, float master, float gain);
};

int __cdecl close_ogg_data_source(void *);
unsigned long __cdecl read_ogg_data_source( void *buffer, unsigned long item_size, unsigned long item_count, void *data_source);
int __cdecl seek_ogg_data_source( void *data_source, OggOffset offset, int origin);
long __cdecl tell_ogg_data_source(void *);
} // namespace th105
