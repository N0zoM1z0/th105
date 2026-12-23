#include "PaletteData.cpp"
#include <cstring>

namespace th105 {
bool PaletteDecodeMode::load_palette(const char *path, PaletteData *palette,
                                     unsigned char output_format)
{
    if (encoded) {
        char palette_path[260];
        unsigned length = std::strlen(path);
        strcpy_s(palette_path, 260, path);
        std::memcpy(palette_path + length - 4, ".pal", 4);
        return palette->load_raw_palette(palette_path);
    }
    return palette->load_bmp_palette(path, output_format);
}
}
