#include "FileReader.hpp"
#include "CBitmapData.hpp"
#include "PngRuntime.hpp"

#include <new>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

namespace th105 {

void __cdecl CBitmapData_png_read(
    PngStruct *png_ptr,
    unsigned char *destination,
    unsigned long size)
{
    FileReaderOwner *file =
        static_cast<FileReaderOwner *>(png_get_io_ptr(png_ptr));
    file->reader->read(destination, size);
}

} // namespace th105

CBitmapData::CBitmapData()
{
    typedef char BitmapDataOffsets[
        offsetof(CBitmapData, pixel_format) == 0x04 &&
        offsetof(CBitmapData, width_pixels) == 0x08 &&
        offsetof(CBitmapData, height_pixels) == 0x0c &&
        offsetof(CBitmapData, row_stride_pixels) == 0x10 &&
        offsetof(CBitmapData, rle_byte_count) == 0x14 &&
        offsetof(CBitmapData, indexed_palette_1555) == 0x18 &&
        offsetof(CBitmapData, pixel_bytes) == 0x1c ? 1 : -1];
    pixel_format = th105::BitmapFormatAuto;
    pixel_bytes = 0;
    indexed_palette_1555 = 0;
    rle_byte_count = 0;
}

CBitmapData::~CBitmapData()
{
    // The owner erases the element type of trivial byte/word/dword arrays.
    // Native writers retain the allocation base; release that array storage
    // without pretending every producer allocated unsigned char elements.
    if (pixel_bytes != 0)
        ::operator delete[](pixel_bytes);
}

namespace th105 {

#pragma pack(push, 2)
struct BitmapFileHeader {
    unsigned short type_00;
    unsigned int file_size_02;
    unsigned short reserved_06;
    unsigned short reserved_08;
    unsigned int bits_offset;
};
#pragma pack(pop)

struct BitmapInfoHeader {
    unsigned int size_00;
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

typedef char BitmapHeaderLayout[
    sizeof(BitmapFileHeader) == 14 && offsetof(BitmapFileHeader, bits_offset) == 10 &&
    sizeof(BitmapInfoHeader) == 40 ? 1 : -1];

struct BitmapPaletteColor {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
};

struct BitmapSourcePaletteColor {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char alpha;
};

} // namespace th105

bool CBitmapData::load_bitmap(const char *path)
{
    using namespace th105;
    FileReaderOwner file;
    if (!file.open(path))
        return false;

    CFileReader *reader = file.reader;

    unsigned short *palette16;
    unsigned int *palette32;
    unsigned short type;
    palette16 = 0;
    palette32 = 0;
    reader->read(&type, 2);
    const unsigned short bitmap_signature = 0x4D42;
    if (type != bitmap_signature)
        return load_png(path);

    reader->seek(0, 0);
    unsigned int file_size = reader->size();
    unsigned char *file_data = new unsigned char[file_size];
    reader->read(file_data, file_size);

    BitmapFileHeader *file_header =
        reinterpret_cast<BitmapFileHeader *>(file_data);
    BitmapInfoHeader *info = reinterpret_cast<BitmapInfoHeader *>(
        file_data + sizeof(BitmapFileHeader));
    unsigned char *source = file_data + file_header->bits_offset;
    unsigned char source_bpp = static_cast<unsigned char>(info->bit_count);

    if (pixel_format == BitmapFormatAuto) {
        pixel_format = source_bpp;
        if (pixel_format < BitmapIndexed8)
            pixel_format = BitmapIndexed8;
    }
    if (pixel_format == BitmapArgb32 && source_bpp <= 24)
        pixel_format = BitmapRgb24;
    if (pixel_format == BitmapIndexed8 && indexed_palette_1555 == 0)
        pixel_format = BitmapArgb1555;

    width_pixels = info->width;
    height_pixels = info->height;
    row_stride_pixels = (width_pixels + 3) & ~3;
    int source_stride = (width_pixels * source_bpp / 8 + 3) & ~3;

    BitmapPaletteColor palette[256];
    if (source_bpp <= 8 && pixel_format >= BitmapArgb1555) {
        BitmapSourcePaletteColor *source_palette =
            reinterpret_cast<BitmapSourcePaletteColor *>(
                file_data + sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader));
        for (int index = 0; index < (1 << source_bpp); ++index) {
            const BitmapSourcePaletteColor &input = source_palette[index];
            BitmapPaletteColor &out = palette[index];
            out.red = input.red;
            out.green = input.green;
            out.blue = input.blue;
            out.alpha = input.alpha;
        }

        if (pixel_format == BitmapArgb1555) {
            palette16 = new unsigned short[256];
            for (int index = 0; index < 256; ++index) {
                palette16[index] = static_cast<unsigned short>(
                    ((palette[index].red >> 3) << 10) |
                    ((palette[index].green >> 3) << 5) |
                    (palette[index].blue >> 3) | 0x8000);
            }
            palette16[0] &= 0x7FFF;
        } else if (pixel_format == BitmapRgb24) {
            palette32 = new unsigned int[256];
            // Convert the palette in four-entry groups.
            for (int index = 0; index < 256; index += 4) {
                {
                    const unsigned char &blue = palette[index].blue;
                    const unsigned char &green = palette[index].green;
                    const unsigned char &red = palette[index].red;
                    palette32[index] = 0xFF000000u | (red << 16) | (green << 8) | blue;
                }
                {
                    const unsigned char &blue = palette[index + 1].blue;
                    const unsigned char &green = palette[index + 1].green;
                    const unsigned char &red = palette[index + 1].red;
                    palette32[index + 1] = 0xFF000000u | (red << 16) | (green << 8) | blue;
                }
                {
                    const unsigned char &blue = palette[index + 2].blue;
                    const unsigned char &green = palette[index + 2].green;
                    const unsigned char &red = palette[index + 2].red;
                    palette32[index + 2] = 0xFF000000u | (red << 16) | (green << 8) | blue;
                }
                {
                    const unsigned char &blue = palette[index + 3].blue;
                    const unsigned char &green = palette[index + 3].green;
                    const unsigned char &red = palette[index + 3].red;
                    palette32[index + 3] = 0xFF000000u | (red << 16) | (green << 8) | blue;
                }
            }
            reinterpret_cast<unsigned char *>(palette32)[3] = 0;
        }
    }

    switch (pixel_format) {
    case BitmapIndexed8: {
        unsigned char *destination =
            new unsigned char[row_stride_pixels * height_pixels];
        pixel_bytes = destination;
        for (int y = 0; y < height_pixels; ++y) {
            for (int x = 0; x < width_pixels; ++x)
                destination[x + row_stride_pixels * (height_pixels - y - 1)] =
                    source[x + y * source_stride];
        }
        break;
    }
    case BitmapArgb1555: {
        unsigned short *destination =
            new unsigned short[row_stride_pixels * height_pixels];
        pixel_bytes = reinterpret_cast<unsigned char *>(destination);
        if (source_bpp <= 8) {
            for (int y = 0; y < height_pixels; ++y) {
                for (int x = 0; x < width_pixels; ++x) {
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] =
                        palette16[source[x + y * source_stride]];
                }
            }
        } else {
            for (int y = 0; y < height_pixels; ++y) {
                for (int x = 0; x < width_pixels; ++x) {
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] =
                        static_cast<unsigned short>(
                            source[x * 3 + y * source_stride] >> 3);
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] |=
                        static_cast<unsigned short>(
                            (source[x * 3 + y * source_stride + 1] & ~7) << 2);
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] |=
                        static_cast<unsigned short>(
                            (source[x * 3 + y * source_stride + 2] & ~7) << 7);
                    if ((source[x * 3 + y * source_stride] |
                         source[x * 3 + y * source_stride + 1] |
                         source[x * 3 + y * source_stride + 2]) == 0)
                        destination[x + row_stride_pixels * (height_pixels - y - 1)] &= 0x7FFF;
                    else
                        destination[x + row_stride_pixels * (height_pixels - y - 1)] |= 0x8000;
                }
            }
        }
        break;
    }
    case BitmapRgb24: {
        unsigned int *destination =
            new unsigned int[row_stride_pixels * height_pixels];
        pixel_bytes = reinterpret_cast<unsigned char *>(destination);
        if (source_bpp <= 8) {
            for (int y = 0; y < height_pixels; ++y) {
                for (int x = 0; x < width_pixels; ++x) {
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] =
                        palette32[source[x + y * source_stride]];
                }
            }
        } else {
            for (int y = 0; y < height_pixels; ++y) {
                for (int x = 0; x < width_pixels; ++x) {
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] =
                        static_cast<unsigned int>(source[x * 3 + y * source_stride]);
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] |=
                        static_cast<unsigned int>(source[x * 3 + y * source_stride + 1]) << 8;
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] |=
                        static_cast<unsigned int>(source[x * 3 + y * source_stride + 2]) << 16;
                    if (source[x * 3 + y * source_stride] == 0 &&
                        source[x * 3 + y * source_stride + 1] == 0xFF &&
                        source[x * 3 + y * source_stride + 2] == 0)
                        destination[x + row_stride_pixels * (height_pixels - y - 1)] = 0;
                    else
                        destination[x + row_stride_pixels * (height_pixels - y - 1)] |=
                            0xFF000000u;
                }
            }
        }
        break;
    }
    case BitmapArgb32: {
        unsigned int *destination =
            new unsigned int[row_stride_pixels * height_pixels];
        pixel_bytes = reinterpret_cast<unsigned char *>(destination);
        if (source_bpp <= 8) {
            for (int y = 0; y < height_pixels; ++y) {
                for (int x = 0; x < width_pixels; ++x) {
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] =
                        palette32[source[x + y * source_stride]];
                }
            }
        } else {
            for (int y = 0; y < height_pixels; ++y) {
                for (int x = 0; x < width_pixels; ++x) {
                    destination[x + row_stride_pixels * (height_pixels - y - 1)] =
                        reinterpret_cast<unsigned int *>(
                            source + y * source_stride)[x];
                }
            }
        }
        break;
    }
    default:
        break;
    }

    if (palette16 != 0)
        delete[] palette16;
    else if (palette32 != 0)
        delete[] palette32;
    delete[] file_data;
    return true;
}

bool CBitmapData::load_png(const char *path)
{
    using namespace th105;
    FileReaderOwner file;
    if (!file.open(path))
        return false;

    unsigned char signature[4];
    file.reader->read(signature, 4);
    if (png_sig_cmp(signature, 0, 4) != 0)
        return false;

    PngStruct *png = png_create_read_struct("1.5.2", 0, 0, 0);
    if (png == 0)
        return false;

    PngInfo *info = png_create_info_struct(png);
    if (info == 0) {
        png_destroy_read_struct(&png, 0, 0);
        return false;
    }

    png_set_read_fn(png, &file, CBitmapData_png_read);
    png_set_sig_bytes(png, 4);
    png_read_info(png, info);
    png_set_bgr(png);

    width_pixels = row_stride_pixels = info->width;
    height_pixels = info->height;
    pixel_format = info->pixel_depth;
    int row_scale = static_cast<unsigned char>(4 * (info->bit_depth >> 3));

    if (info->interlace_type != 0) {
        png_destroy_read_struct(&png, &info, 0);
        return false;
    }

    unsigned int row_index = 0;
    switch (pixel_format) {
    case BitmapRgb24: {
        unsigned char *row =
            new unsigned char[row_scale * width_pixels * info->channels];
        unsigned char *destination =
            new unsigned char[4 * height_pixels * row_stride_pixels];
        pixel_bytes = destination;
        if (info->height > 0) {
            do {
                png_read_row(png, row, 0);
                int x = 0;
                if (width_pixels > 0) {
                    unsigned char *dst = destination + 2;
                    unsigned char *src = row + 2;
                    do {
                        dst[-2] = src[-2];
                        dst[-1] = src[-1];
                        dst[0] = src[0];
                        dst[1] = 0xFF;
                        ++x;
                        src += 3;
                        dst += 4;
                    } while (x < width_pixels);
                }
                destination += 4 * row_stride_pixels;
                ++row_index;
            } while (row_index < info->height);
        }
    } break;
    case BitmapArgb32: {
        unsigned int offset = 0;
        unsigned char *pixels = new unsigned char[
            row_scale * height_pixels * width_pixels * info->channels];
        if (info->height > 0) {
            do {
                png_read_row(png, pixels + offset, 0);
                offset += row_scale * width_pixels;
                ++row_index;
            } while (row_index < info->height);
        }
        pixel_bytes = pixels;
    }

    break;
    }

    png_read_end(png, 0);
    png_destroy_read_struct(&png, &info, 0);
    return true;
}



void CBitmapData::copy_from(const th105::BitmapSource *source)
{
    width_pixels = source->width_pixels;
    height_pixels = source->height_pixels;
    row_stride_pixels = source->row_stride_pixels;
    pixel_format = source->pixel_format;
    rle_byte_count = source->rle_byte_count;

    if (rle_byte_count > 0) {
        pixel_bytes = new unsigned char[rle_byte_count];
        memcpy(pixel_bytes, source->pixel_bytes, rle_byte_count);
        return;
    }

    if (pixel_format >= th105::BitmapRgb24) {
        pixel_bytes = new unsigned char[row_stride_pixels * height_pixels * 4];
        memcpy(pixel_bytes, source->pixel_bytes, row_stride_pixels * height_pixels * 4);
        return;
    }

    pixel_bytes = new unsigned char[pixel_format * row_stride_pixels * height_pixels / 8];
    memcpy(pixel_bytes, source->pixel_bytes, pixel_format * row_stride_pixels * height_pixels / 8);
}

typedef char CBitmapDataSize[sizeof(CBitmapData) == 0x20 ? 1 : -1];
typedef char BitmapSourceLayout[
    sizeof(th105::BitmapSource) == 0x18 &&
    offsetof(th105::BitmapSource, row_stride_pixels) == 0x08 &&
    offsetof(th105::BitmapSource, pixel_format) == 0x0c &&
    offsetof(th105::BitmapSource, rle_byte_count) == 0x10 &&
    offsetof(th105::BitmapSource, pixel_bytes) == 0x14 ? 1 : -1];

#include "CBitmapFileLoad.cpp"
