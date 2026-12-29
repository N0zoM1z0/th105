#pragma once

#include <stddef.h>

namespace th105 {

const unsigned short BmpSignature = 0x4D42;

#pragma pack(push, 2)
struct BmpFileHeader {
    unsigned short signature;
    unsigned int file_size;
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int bits_offset;
};
#pragma pack(pop)

struct BmpInfoHeader {
    unsigned int header_size;
    int width;
    int height;
    unsigned short planes;
    unsigned short bit_count;
    unsigned int compression;
    unsigned int image_size;
    int x_pixels_per_meter;
    int y_pixels_per_meter;
    unsigned int colors_used;
    unsigned int colors_important;
};

struct BmpPaletteEntry {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char alpha_or_reserved;
};

typedef char
    BmpFileLayout[sizeof(BmpFileHeader) == 14 && offsetof(BmpFileHeader, bits_offset) == 10 &&
                          sizeof(BmpInfoHeader) == 40 && offsetof(BmpInfoHeader, bit_count) == 14 &&
                          sizeof(BmpPaletteEntry) == 4
                      ? 1
                      : -1];

} // namespace th105
