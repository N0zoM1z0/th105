#pragma once

#include "audio/WaveFormat.hpp"
#include <new>

namespace th105 {

struct WaveData {
    WaveFormatExStorage20 format_header;
    unsigned char *pcm_bytes;
    unsigned int pcm_byte_count;

    WaveData() : pcm_bytes(0), pcm_byte_count(0) {}
    ~WaveData()
    {
        if (pcm_bytes != 0)
            delete[] pcm_bytes;
    }
};

} // namespace th105
