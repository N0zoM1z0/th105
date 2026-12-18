#pragma once

#include <new>
namespace th105 {

struct WaveFormatExStorage20 {
    unsigned short format_tag;
    unsigned short channels;
    unsigned int samples_per_second;
    unsigned int average_bytes_per_second;
    unsigned short block_align;
    unsigned short bits_per_sample;
    unsigned short extra_size;
    unsigned short padding_12;
};

struct WaveData {
    WaveFormatExStorage20 format_00;
    unsigned char *data_14;
    unsigned int data_size_18;
    WaveData() : data_14(0), data_size_18(0) {}
    ~WaveData() { if (data_14 != 0) delete[] data_14; }
};

} // namespace th105
