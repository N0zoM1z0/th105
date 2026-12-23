#include "assets/DdsTextureLoading.cpp"
#include "assets/CBitmapData.hpp"
#include "assets/PaletteData.hpp"
#include <string.h>
#include "assets/TextureLoader.hpp"
#include <windows.h>
namespace th105 {
struct TextureFileLoading {
    static void __stdcall upload(const CBitmapData *bitmap, void *bits, unsigned pitch,
                                 unsigned char pixel_format);
    static long __stdcall load(DdsTexture9 **output, const char *path, unsigned *width_out,
                               unsigned *height_out);
};
// Both raw pixels and encoded runs can be backed by byte arrays.
template <class Field>
static __forceinline Field bitmap_buffer_field(const unsigned char *source, int index)
{
    Field field;
    memcpy(&field, source + index * sizeof(Field), sizeof(Field));
    return field;
}

// load passes the pitch and format to this in registers.
void __stdcall TextureFileLoading::upload(const CBitmapData *bitmap, void *bits, unsigned pitch,
                                          unsigned char pixel_format)
{
    struct RlePosition {
        int count;
        int index;
    };
    void *destination = bits;
    unsigned word_stride;
    unsigned dword_stride;
    if (bitmap->rle_byte_count) {
        switch (pixel_format) {
        case BitmapIndexed8: {
            word_stride = pitch / 2;
            const unsigned char *source = bitmap->pixel_bytes;
            unsigned run = source[0];
            unsigned count = 0;
            int index = 0;
            unsigned short color = bitmap->indexed_palette_argb1555[source[1]];
            int y = 0;
            if (y >= bitmap->height_pixels)
                break;
            // Reload the locked base before reusing bits as the pixel cursor.
            unsigned short *const pixels =
                static_cast<unsigned short *>(static_cast<void *const volatile &>(bits));
            do {
                int x = 0;
                if (x < bitmap->width_pixels) {
                    bits = pixels + y * word_stride;
                    do {
                        ++count;
                        *static_cast<unsigned short *>(bits) = color;
                        if (count >= run) {
                            index += 2;
                            count = run < count;
                            if (x == bitmap->width_pixels - 1 && y == bitmap->height_pixels - 1)
                                break;
                            run = source[index];
                            color = bitmap->indexed_palette_argb1555[source[index + 1]];
                        }
                        ++x;
                        bits = static_cast<unsigned short *>(bits) + 1;
                    } while (x < bitmap->width_pixels);
                }
                ++y;
            } while (y < bitmap->height_pixels);
            break;
        }
        case BitmapArgb1555: {
            const unsigned short *source =
                reinterpret_cast<const unsigned short *>(bitmap->pixel_bytes);
            word_stride = pitch / 2;
            RlePosition position = {0, 0};
            int run = source[0];
            unsigned short color = source[1];
            int y = 0;
            if (y >= bitmap->height_pixels)
                break;
            do {
                int x = 0;
                if (x < bitmap->width_pixels) {
                    unsigned short *pixel =
                        static_cast<unsigned short *>(destination) + y * word_stride;
                    do {
                        ++position.count;
                        *pixel = color;
                        if (position.count >= run) {
                            position.index += 2;
                            position.count = 0;
                            if (x == bitmap->width_pixels - 1 && y == bitmap->height_pixels - 1)
                                break;
                            run = source[position.index];
                            color = source[position.index + 1];
                        }
                        ++pixel;
                    } while (++x < bitmap->width_pixels);
                }
                ++y;
            } while (y < bitmap->height_pixels);
            break;
        }
        case BitmapRgb24:
        case BitmapArgb32: {
            const unsigned *source = reinterpret_cast<const unsigned *>(bitmap->pixel_bytes);
            dword_stride = pitch / 4;
            int index = 0;
            int run = source[0];
            unsigned color = source[1];
            int y = 0;
            if (y >= bitmap->height_pixels)
                break;
            int count = 0;
            do {
                int x = 0;
                if (x < bitmap->width_pixels) {
                    unsigned *pixel = static_cast<unsigned *>(destination) + y * dword_stride;
                    do {
                        ++count;
                        *pixel = color;
                        if (count >= run) {
                            index += 2;
                            count = 0;
                            if (x == bitmap->width_pixels - 1 && y == bitmap->height_pixels - 1)
                                break;
                            run = source[index];
                            color = source[index + 1];
                        }
                        ++pixel;
                    } while (++x < bitmap->width_pixels);
                }
                ++y;
            } while (y < bitmap->height_pixels);
            break;
        }
        }
    } else {
        switch (pixel_format) {
        case BitmapIndexed8: {
            unsigned short *row = static_cast<unsigned short *>(destination);
            word_stride = pitch / 2;
            int y = 0;
            const unsigned char *source = bitmap->pixel_bytes;
            if (y >= bitmap->height_pixels)
                break;
            do {
                for (int x = 0; x < bitmap->width_pixels; ++x)
                    row[x] = bitmap->indexed_palette_argb1555[source[x]];
                row += word_stride;
                source += bitmap->row_stride_pixels;
            } while (++y < bitmap->height_pixels);
            break;
        }
        case BitmapArgb1555: {
            const unsigned char *source = bitmap->pixel_bytes;
            dword_stride = pitch / 4;
            int width = bitmap->width_pixels >> 1;
            int source_stride = bitmap->row_stride_pixels >> 1;
            unsigned *row = static_cast<unsigned *>(destination);
            for (int y = 0; y < bitmap->height_pixels; ++y) {
                for (int x = 0; x < width; ++x)
                    row[x] = bitmap_buffer_field<unsigned>(source, x);
                row += dword_stride;
                source += source_stride * sizeof(unsigned);
            }
            break;
        }
        case BitmapRgb24:
        case BitmapArgb32: {
            const unsigned char *source = bitmap->pixel_bytes;
            dword_stride = pitch / 4;
            unsigned *row = static_cast<unsigned *>(destination);
            for (int y = 0; y < bitmap->height_pixels; ++y) {
                for (int x = 0; x < bitmap->width_pixels; ++x)
                    row[x] = bitmap_buffer_field<unsigned>(source, x);
                row += dword_stride;
                source += bitmap->row_stride_pixels * sizeof(unsigned);
            }
            break;
        }
        }
    }
}

long __stdcall TextureFileLoading::load(DdsTexture9 **output, const char *path, unsigned *width_out,
                                        unsigned *height_out)
{
    long status = load_dds_texture(output, path, width_out, height_out);
    const long invalid_call = 0x8876086c;
    if (status == invalid_call) {
        CBitmapData bitmaps[3];
        char source[261];
        char encoded[261];
        char base[261];
        strcpy_s(base, 260, path);
        base[strlen(path) - 4] = 0;
        int levels = 1;
        if (g_texture_palette.argb1555()) {
            int index = 0;
            do {
                bitmaps[index].indexed_palette_argb1555 = g_texture_palette.argb1555();
            } while (++index < 3);
        }
        CBitmapData *bitmap = bitmaps;
        int level = g_bitmap_texture_base_level;
        bitmap->pixel_format = BitmapFormatAuto;
        for (; level >= 0; --level) {
            if (level == 0)
                strcpy_s(source, 261, path);
            else
                wsprintfA(source, "%s_%d.bmp", base, level);
            bool loaded;
            if (g_bootstrap_mode.encoded) {
                unsigned length = strlen(source);
                strcpy_s(encoded, 260, source);
                memcpy(encoded + length - 4, ".cv2", 4);
                loaded = bitmap->load_from_file(encoded);
            } else
                loaded = bitmap->load_bitmap(source);
            if (loaded)
                break;
            if (level == 0)
                return invalid_call;
        }
        const bool load_mipmaps = level == g_bitmap_texture_base_level;
        if (width_out)
            *width_out = bitmap->width_pixels;
        if (height_out)
            *height_out = bitmap->height_pixels;
        if (load_mipmaps && g_bitmap_texture_levels > 1) {
            int i = 1;
            CBitmapData *mip = bitmaps + 1;
            do {
                if (i >= 3)
                    break;
                wsprintfA(source, "%s_%d.bmp", base, i + g_bitmap_texture_base_level);
                mip->pixel_format = BitmapFormatAuto;
                bool loaded;
                if (g_bootstrap_mode.encoded) {
                    unsigned length = strlen(source);
                    strcpy_s(encoded, 260, source);
                    memcpy(encoded + length - 4, ".cv2", 4);
                    loaded = mip->load_from_file(encoded);
                } else
                    loaded = mip->load_bitmap(source);
                if (!loaded)
                    break;
                ++levels;
                ++mip;
            } while (++i < g_bitmap_texture_levels);
        }
        unsigned width = bitmap->width_pixels, height = bitmap->height_pixels;
        // Both creation paths reuse the same TextureCaps dword.
        const unsigned caps = g_d3d_backend.caps.texture_caps;
        if (caps & D3DTextureCapsSquareOnly) {
            if (width < height)
                width = height;
            else
                height = width;
        }
        if (bitmap->pixel_format == BitmapArgb32 || bitmap->pixel_format == BitmapRgb24)
            status = create_file_texture_with_caps(width, height, levels, 21, output, caps);
        else if (bitmap->pixel_format == BitmapIndexed8 || bitmap->pixel_format == BitmapArgb1555) {
            unsigned create_width = width, create_height = height;
            if (caps & D3DTextureCapsSquareOnly) {
                if (create_width < create_height) {
                    create_width = height;
                } else {
                    create_height = width;
                }
            }
            EnterCriticalSection(&g_d3d_backend.native.native);
            const long creation_status = D3DXCreateTexture(g_d3d_backend.device, create_width,
                                                           create_height, levels, 0, 25, 1, output);
            LeaveCriticalSection(&g_d3d_backend.native.native);
            status = creation_status;
        }
        // An unsupported format keeps the failed DDS status.
        if (status >= 0) {
            int level = 0;
            if (level < levels) {
                CBitmapData *mip = bitmaps;
                do {
                    DdsLockedRect locked;
                    const long lock_status = (*output)->LockRect(level, &locked, 0, 0);
                    if (lock_status == 0) {
                        if (mip->pixel_format == BitmapIndexed8 && g_texture_palette.argb1555())
                            mip->indexed_palette_argb1555 = g_texture_palette.argb1555();
                        upload(mip, locked.bits, locked.pitch, mip->pixel_format);
                        (*output)->UnlockRect(0);
                    }
                    ++level;
                    ++mip;
                } while (level < levels);
            }
        }
        return status;
    }
    return status;
}
}
