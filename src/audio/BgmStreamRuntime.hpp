#pragma once

#include "assets/FileReader.hpp"
#include "audio/BgmBufferRuntime.hpp"
#include "audio/OggDataSource.hpp"
#include <string>

namespace th105 {

struct OggStreamSource : FileReaderOwner {
    unsigned long stream_size;
    long position_adjustment;
    unsigned long unknown_0c;
    OggVorbisFile vorbis_file;
    VorbisInfo *vorbis_info;
    unsigned char unknown_2e4[0x1004];
    double loop_start;
    double loop_end;
    WaveFormat wave_format;

    OggStreamSource();
    ~OggStreamSource();
    bool open(const char *path);
    void load_sfl_metadata(const char *path);
};

struct BgmStreamRuntime {
    std::string name_00;
    int state_1c;
    bool active_20;
    BgmBufferRuntime buffer_24;
    OggStreamSource source_30;
    unsigned cursor_1340, previous_cursor_1344, eof_cursor_1348;
    unsigned scheduled_134c, transition_1350;
    int duration_1354;
    float gain_1358,start_135c,target_1360,master_1364;
    unsigned char flag_1368;
    BgmStreamRuntime *next_136c,*previous_1370;
    unsigned unknown_1374;
    BgmStreamRuntime();
    ~BgmStreamRuntime();
    bool start();
    bool update();
    void handoff(BgmStreamRuntime *other);
    void transition(int delay, float level, int retire, int duration);
    void prepare(std::string path, float master, float gain);
};

} // namespace th105
