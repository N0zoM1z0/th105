#include "CBitmapData.hpp"
#include "FileReader.hpp"
#include <new>
#include <stdlib.h>

bool CBitmapData::load_from_file(const char *path)
{
    th105::FileReaderOwner file;
    if (!file.open(path))
        return false;

    CFileReader *reader = file.reader;
    reader->read(&pixel_format, 1);
    reader->read(&width_pixels, 4);
    reader->read(&height_pixels, 4);
    reader->read(&row_stride_pixels, 4);
    reader->read(&rle_byte_count, 4);

    // As in the destructor, old storage may hold any trivial pixel-array type.
    unsigned char *old_buffer = pixel_bytes;
    int byte_count;
    if (rle_byte_count > 0) {
        if (old_buffer != 0) {
            ::operator delete[](old_buffer);
            pixel_bytes = 0;
        }
        pixel_bytes = new unsigned char[rle_byte_count];
        byte_count = rle_byte_count;
        reader->read(pixel_bytes, byte_count);
    } else if (pixel_format >= th105::BitmapRgb24) {
        if (old_buffer != 0) {
            ::operator delete[](old_buffer);
            pixel_bytes = 0;
        }
        pixel_bytes = new unsigned char[row_stride_pixels * height_pixels * 4];
        byte_count = row_stride_pixels * height_pixels * 4;
        reader->read(pixel_bytes, byte_count);
    } else {
        if (old_buffer != 0) {
            ::operator delete[](old_buffer);
            pixel_bytes = 0;
        }
        pixel_bytes = new unsigned char[pixel_format * row_stride_pixels * height_pixels / 8];
        byte_count = pixel_format * row_stride_pixels * height_pixels / 8;
        reader->read(pixel_bytes, byte_count);
    }

    return true;
}
