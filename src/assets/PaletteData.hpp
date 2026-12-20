#pragma once

namespace th105 {

class PaletteData {
public:
    ~PaletteData();
    bool load_bmp_palette(const char *path, unsigned char output_format);
    bool load_raw_palette(const char *path);
    // Indexed texture callers request the 1555 palette format.
    const unsigned short *entries_1555() const
    {
        return static_cast<const unsigned short *>(owned_entries);
    }

private:
    unsigned char pixel_format;
    unsigned char reserved_01[3];
    void *owned_entries;
};

struct PaletteDecodeMode {
    bool encoded;
    bool load_palette(const char *path, PaletteData *palette, unsigned char output_format);
};

typedef char PaletteDecodeModeSize[sizeof(PaletteDecodeMode) == 1 ? 1 : -1];
extern PaletteDecodeMode g_bootstrap_mode;
extern PaletteData g_texture_palette;

} // namespace th105
