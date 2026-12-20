#pragma once

namespace th105 {

enum BitmapPixelFormat {
    BitmapFormatAuto = 0,
    BitmapIndexed8 = 8,
    BitmapArgb1555 = 16,
    BitmapRgb24 = 24,
    BitmapArgb32 = 32
};

struct BitmapSource {
    int width_pixels;
    int height_pixels;
    int row_stride_pixels;
    unsigned char pixel_format;
    unsigned char reserved_0d[3];
    unsigned int rle_byte_count;
    const unsigned char *pixel_bytes;
};

struct TextureFileLoading;

} // namespace th105

// The native primary vtable names this class at global scope.
class CBitmapData {
public:
    CBitmapData();
    virtual ~CBitmapData();

    virtual bool load_bitmap(const char *path);
    virtual bool load_png(const char *path);
    virtual bool load_from_file(const char *path);
    virtual void copy_from(const th105::BitmapSource *source);

private:
    friend struct th105::TextureFileLoading;
    unsigned char pixel_format;
    unsigned char reserved_05[3];
    int width_pixels;
    int height_pixels;
    int row_stride_pixels;
    unsigned int rle_byte_count;
    const unsigned short *indexed_palette_1555;
    unsigned char *pixel_bytes;
};

namespace th105 {
using ::CBitmapData;
} // namespace th105
