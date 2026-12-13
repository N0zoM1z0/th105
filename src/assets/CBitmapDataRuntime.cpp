#include "FileReader.hpp"
#include "CBitmapData.hpp"
#include "Png125Runtime.hpp"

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
    typedef char PaletteOffset[offsetof(CBitmapData, palette_18) == 0x18 ? 1 : -1];
    format_04 = 0;
    buffer_1c = 0;
    palette_18 = 0;
    explicit_size_14 = 0;
}

CBitmapData::~CBitmapData()
{
    // The owner erases the element type of trivial byte/word/dword arrays.
    // Native writers retain the allocation base; release that array storage
    // without pretending every producer allocated unsigned char elements.
    if (buffer_1c != 0)
        ::operator delete[](buffer_1c);
}

namespace th105 {

#pragma pack(push, 2)
struct BitmapImageFileHeader14 {
    unsigned short type_00;
    unsigned int file_size_02;
    unsigned short reserved_06;
    unsigned short reserved_08;
    unsigned int bits_offset_0a;
};
#pragma pack(pop)

struct BitmapImageInfoHeader40 {
    unsigned int size_00;
    int width_04;
    int height_08;
    unsigned short planes_0c;
    unsigned short bit_count_0e;
    unsigned int compression_10;
    unsigned int image_size_14;
    int x_pixels_per_meter_18;
    int y_pixels_per_meter_1c;
    unsigned int colors_used_20;
    unsigned int colors_important_24;
};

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
    if (type != 0x4D42)
        return load_png(path);

    reader->seek(0, 0);
    unsigned int file_size = reader->size();
    unsigned char *file_data = new unsigned char[file_size];
    reader->read(file_data, file_size);

    BitmapImageFileHeader14 *file_header =
        reinterpret_cast<BitmapImageFileHeader14 *>(file_data);
    BitmapImageInfoHeader40 *info = reinterpret_cast<BitmapImageInfoHeader40 *>(
        file_data + sizeof(BitmapImageFileHeader14));
    unsigned char *source = file_data + file_header->bits_offset_0a;
    unsigned char source_bpp = static_cast<unsigned char>(info->bit_count_0e);

    if (format_04 == 0) {
        format_04 = source_bpp;
        if (format_04 < 8)
            format_04 = 8;
    }
    if (format_04 == 32 && source_bpp <= 24)
        format_04 = 24;
    if (format_04 == 8 && palette_18 == 0)
        format_04 = 16;

    field_08 = info->width_04;
    field_0c = info->height_08;
    field_10 = (field_08 + 3) & ~3;
    int source_stride = (field_08 * source_bpp / 8 + 3) & ~3;

    BitmapPaletteColor palette[256];
    if (source_bpp <= 8 && format_04 >= 16) {
        BitmapSourcePaletteColor *source_palette =
            reinterpret_cast<BitmapSourcePaletteColor *>(file_data + 54);
        for (int index = 0; index < (1 << source_bpp); ++index) {
            const BitmapSourcePaletteColor &input = source_palette[index];
            BitmapPaletteColor &out = palette[index];
            out.red = input.red;
            out.green = input.green;
            out.blue = input.blue;
            out.alpha = input.alpha;
        }

        if (format_04 == 16) {
            palette16 = new unsigned short[256];
            for (int index = 0; index < 256; ++index) {
                palette16[index] = static_cast<unsigned short>(
                    ((palette[index].red >> 3) << 10) |
                    ((palette[index].green >> 3) << 5) |
                    (palette[index].blue >> 3) | 0x8000);
            }
            palette16[0] &= 0x7FFF;
        } else if (format_04 == 24) {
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

    switch (format_04) {
    case 8: {
        unsigned char *destination =
            new unsigned char[field_10 * field_0c];
        buffer_1c = destination;
        for (int y = 0; y < field_0c; ++y) {
            for (int x = 0; x < field_08; ++x)
                destination[x + field_10 * (field_0c - y - 1)] =
                    source[x + y * source_stride];
        }
        break;
    }
    case 16: {
        unsigned short *destination =
            new unsigned short[field_10 * field_0c];
        buffer_1c = reinterpret_cast<unsigned char *>(destination);
        if (source_bpp <= 8) {
            for (int y = 0; y < field_0c; ++y) {
                for (int x = 0; x < field_08; ++x) {
                    destination[x + field_10 * (field_0c - y - 1)] =
                        palette16[source[x + y * source_stride]];
                }
            }
        } else {
            for (int y = 0; y < field_0c; ++y) {
                for (int x = 0; x < field_08; ++x) {
                    destination[x + field_10 * (field_0c - y - 1)] =
                        static_cast<unsigned short>(
                            source[x * 3 + y * source_stride] >> 3);
                    destination[x + field_10 * (field_0c - y - 1)] |=
                        static_cast<unsigned short>(
                            (source[x * 3 + y * source_stride + 1] & ~7) << 2);
                    destination[x + field_10 * (field_0c - y - 1)] |=
                        static_cast<unsigned short>(
                            (source[x * 3 + y * source_stride + 2] & ~7) << 7);
                    if ((source[x * 3 + y * source_stride] |
                         source[x * 3 + y * source_stride + 1] |
                         source[x * 3 + y * source_stride + 2]) == 0)
                        destination[x + field_10 * (field_0c - y - 1)] &= 0x7FFF;
                    else
                        destination[x + field_10 * (field_0c - y - 1)] |= 0x8000;
                }
            }
        }
        break;
    }
    case 24: {
        unsigned int *destination =
            new unsigned int[field_10 * field_0c];
        buffer_1c = reinterpret_cast<unsigned char *>(destination);
        if (source_bpp <= 8) {
            for (int y = 0; y < field_0c; ++y) {
                for (int x = 0; x < field_08; ++x) {
                    destination[x + field_10 * (field_0c - y - 1)] =
                        palette32[source[x + y * source_stride]];
                }
            }
        } else {
            for (int y = 0; y < field_0c; ++y) {
                for (int x = 0; x < field_08; ++x) {
                    destination[x + field_10 * (field_0c - y - 1)] =
                        static_cast<unsigned int>(source[x * 3 + y * source_stride]);
                    destination[x + field_10 * (field_0c - y - 1)] |=
                        static_cast<unsigned int>(source[x * 3 + y * source_stride + 1]) << 8;
                    destination[x + field_10 * (field_0c - y - 1)] |=
                        static_cast<unsigned int>(source[x * 3 + y * source_stride + 2]) << 16;
                    if (source[x * 3 + y * source_stride] == 0 &&
                        source[x * 3 + y * source_stride + 1] == 0xFF &&
                        source[x * 3 + y * source_stride + 2] == 0)
                        destination[x + field_10 * (field_0c - y - 1)] = 0;
                    else
                        destination[x + field_10 * (field_0c - y - 1)] |=
                            0xFF000000u;
                }
            }
        }
        break;
    }
    case 32: {
        unsigned int *destination =
            new unsigned int[field_10 * field_0c];
        buffer_1c = reinterpret_cast<unsigned char *>(destination);
        if (source_bpp <= 8) {
            for (int y = 0; y < field_0c; ++y) {
                for (int x = 0; x < field_08; ++x) {
                    destination[x + field_10 * (field_0c - y - 1)] =
                        palette32[source[x + y * source_stride]];
                }
            }
        } else {
            for (int y = 0; y < field_0c; ++y) {
                for (int x = 0; x < field_08; ++x) {
                    destination[x + field_10 * (field_0c - y - 1)] =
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

    PngInfo125 *info = png_create_info_struct(png);
    if (info == 0) {
        png_destroy_read_struct(&png, 0, 0);
        return false;
    }

    png_set_read_fn(png, &file, CBitmapData_png_read);
    png_set_sig_bytes(png, 4);
    png_read_info(png, info);
    png_set_bgr(png);

    field_08 = field_10 = info->width_00;
    field_0c = info->height_04;
    format_04 = info->pixel_depth_1e;
    int row_scale = static_cast<unsigned char>(4 * (info->bit_depth_18 >> 3));

    if (info->interlace_type_1c != 0) {
        png_destroy_read_struct(&png, &info, 0);
        return false;
    }

    unsigned int row_index = 0;
    switch (format_04) {
    case 24: {
        unsigned char *row =
            new unsigned char[row_scale * field_08 * info->channels_1d];
        unsigned char *destination =
            new unsigned char[4 * field_0c * field_10];
        buffer_1c = destination;
        if (info->height_04 > 0) {
            do {
                png_read_row(png, row, 0);
                int x = 0;
                if (field_08 > 0) {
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
                    } while (x < field_08);
                }
                destination += 4 * field_10;
                ++row_index;
            } while (row_index < info->height_04);
        }
    } break;
    case 32: {
        unsigned int offset = 0;
        unsigned char *pixels = new unsigned char[
            row_scale * field_0c * field_08 * info->channels_1d];
        if (info->height_04 > 0) {
            do {
                png_read_row(png, pixels + offset, 0);
                offset += row_scale * field_08;
                ++row_index;
            } while (row_index < info->height_04);
        }
        buffer_1c = pixels;
    }

    break;
    }

    png_read_end(png, 0);
    png_destroy_read_struct(&png, &info, 0);
    return true;
}



void CBitmapData::copy_from(const th105::CBitmapSourceView *source)
{
    field_08 = source->field_00;
    field_0c = source->field_04;
    field_10 = source->field_08;
    format_04 = source->format_0c;
    explicit_size_14 = source->explicit_size_10;

    if (explicit_size_14 > 0) {
        buffer_1c = new unsigned char[explicit_size_14];
        memcpy(buffer_1c, source->data_14, explicit_size_14);
        return;
    }

    if (format_04 >= 24) {
        buffer_1c = new unsigned char[field_10 * field_0c * 4];
        memcpy(buffer_1c, source->data_14, field_10 * field_0c * 4);
        return;
    }

    buffer_1c = new unsigned char[format_04 * field_10 * field_0c / 8];
    memcpy(buffer_1c, source->data_14, format_04 * field_10 * field_0c / 8);
}

typedef char CBitmapDataSize[sizeof(CBitmapData) == 0x20 ? 1 : -1];
typedef char CBitmapSourceViewSize[
    sizeof(th105::CBitmapSourceView) == 0x18 ? 1 : -1];

#include "CBitmapFileLoad.cpp"
