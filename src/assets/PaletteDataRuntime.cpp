// Reconstructed in the real reader/package CIL graph.
#include "BmpFileFormat.hpp"
#include "CBitmapData.hpp"
#include "FileReader.hpp"
#include "PaletteData.hpp"

#include <new>
#include <stdlib.h>

namespace th105 {

namespace {
const int PaletteEntryCount = 256;
}

PaletteData::~PaletteData()
{
    typedef char PaletteDataLayout[
        sizeof(PaletteData) == 8 && offsetof(PaletteData, pixel_format) == 0 &&
        offsetof(PaletteData, owned_entries) == 4 ? 1 : -1];
    if (owned_entries)
        ::operator delete(owned_entries);
}

bool PaletteData::load_bmp_palette(
    const char *path,
    unsigned char output_format)
{
    if (output_format != BitmapArgb1555 && output_format != BitmapRgb24 &&
        output_format != BitmapArgb32)
        return false;

    FileReaderOwner file;
    if (!file.open(path))
        return false;

    CFileReader *reader = file.reader;
    BmpFileHeader file_header;
    reader->read(&file_header, sizeof(file_header));
    if (file_header.signature != BmpSignature)
        return false;

    BmpInfoHeader info;
    reader->read(&info, sizeof(info));
    if (info.bit_count != BitmapIndexed8)
        return false;

    BmpPaletteEntry source[PaletteEntryCount];
    reader->read(source, sizeof(source));

    if (owned_entries != 0) {
        ::operator delete(owned_entries);
        owned_entries = 0;
    }
    pixel_format = output_format;

    if (output_format == BitmapArgb1555) {
        owned_entries = new unsigned short[PaletteEntryCount];
        for (int index = 0; index < PaletteEntryCount; ++index) {
            static_cast<unsigned short *>(owned_entries)[index] = static_cast<unsigned short>((source[index].red & ~7) << 7);
            static_cast<unsigned short *>(owned_entries)[index] |= static_cast<unsigned short>((source[index].green & ~7) << 2);
            static_cast<unsigned short *>(owned_entries)[index] |= static_cast<unsigned short>(source[index].blue >> 3);
            static_cast<unsigned short *>(owned_entries)[index] |= 0x8000;
        }
        static_cast<unsigned short *>(owned_entries)[0] &= 0x7FFF;
    } else if (output_format == BitmapRgb24 || output_format == BitmapArgb32) {
        // Both format tags use four bytes per palette entry, in RGBA order.
        owned_entries = new unsigned int[PaletteEntryCount];
        for (int index = 0; index < PaletteEntryCount; ++index) {
            static_cast<unsigned int *>(owned_entries)[index] = source[index].red;
            static_cast<unsigned int *>(owned_entries)[index] |= static_cast<unsigned int>(source[index].green) << 8;
            static_cast<unsigned int *>(owned_entries)[index] |= static_cast<unsigned int>(source[index].blue) << 16;
            static_cast<unsigned int *>(owned_entries)[index] |= 0xFF000000u;
        }
        static_cast<unsigned char *>(owned_entries)[3] = 0;
    }
    return true;
}

bool PaletteData::load_raw_palette(const char *path)
{
    FileReaderOwner file;
    if (!file.open(path))
        return false;

    if (owned_entries != 0)
        ::operator delete(owned_entries);

    CFileReader *reader = file.reader;
    reader->read(&pixel_format, sizeof(pixel_format));

    if (pixel_format == BitmapArgb1555) {
        owned_entries = new unsigned short[PaletteEntryCount];
        reader->read(owned_entries, PaletteEntryCount * sizeof(unsigned short));
    } else if (pixel_format == BitmapRgb24 || pixel_format == BitmapArgb32) {
        owned_entries = new unsigned int[PaletteEntryCount];
        reader->read(owned_entries, PaletteEntryCount * sizeof(unsigned int));
    }
    return true;
}

} // namespace th105
