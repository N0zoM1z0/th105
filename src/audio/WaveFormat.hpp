#pragma once

#include <stddef.h>

namespace th105 {

const unsigned short WaveFormatPcm = 1;

// The WAVEFORMATEX fields occupy 18 bytes in CV3 and at the API boundary.
#pragma pack(push, 2)
struct WaveFormatEx {
    unsigned short format_tag;
    unsigned short channels;
    unsigned int samples_per_second;
    unsigned int average_bytes_per_second;
    unsigned short block_align;
    unsigned short bits_per_sample;
    unsigned short extra_size;
};
#pragma pack(pop)

// The in-object format slots are dword-aligned, unlike the packed record.
struct __declspec(align(4)) WaveFormatExStorage20 {
    WaveFormatEx format;
};

typedef char WaveFormatLayout[sizeof(WaveFormatEx) == 18 &&
                                      offsetof(WaveFormatEx, extra_size) == 16 &&
                                      sizeof(WaveFormatExStorage20) == 20 &&
                                      offsetof(WaveFormatExStorage20, format) == 0
                                  ? 1
                                  : -1];

} // namespace th105
