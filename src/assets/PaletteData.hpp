#pragma once

namespace th105 {

class PaletteDataView {
public:
    ~PaletteDataView();
    bool load_bmp_palette(const char *path, unsigned char output_format);
    bool load_raw_palette(const char *path);
    const void *data() const { return data_04; }

private:
    unsigned char format_00;
    unsigned char reserved_01[3];
    void *data_04;
};

extern PaletteDataView g_texture_palette;

} // namespace th105
