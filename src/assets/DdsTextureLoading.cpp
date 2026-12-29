#define TH105_FILE_READER_OWNER_DTOR_VISIBLE
#include "assets/FileReader.hpp"
#include "engine/D3DTextureQuery.hpp"
#include <stdio.h>
namespace th105 {
struct DdsLockedRect {
    int pitch;
    void *bits;
};
struct DdsTexture9 : D3DTexture9 {
    virtual long __stdcall LockRect(unsigned, DdsLockedRect *, const void *, unsigned) = 0;
    virtual long __stdcall UnlockRect(unsigned) = 0;
};
struct DdsPixelFormat {
    unsigned size, flags, fourcc, rgb_bits, red_mask, green_mask, blue_mask, alpha_mask;
};
struct DdsHeader {
    unsigned size, flags, height, width, pitch_or_linear_size, depth, mipmap_count;
    unsigned reserved[11];
    DdsPixelFormat pixel_format;
    unsigned caps, caps2, caps3, caps4, reserved2;
};
typedef char DdsHeaderSize[sizeof(DdsHeader) == 124 ? 1 : -1];
extern "C" long __stdcall D3DXCreateTexture(D3DDevice9 *, unsigned, unsigned, unsigned, unsigned,
                                            unsigned, unsigned, DdsTexture9 **);
static inline long create_file_texture_with_caps(const unsigned &input_width,
                                                 const unsigned &input_height, unsigned levels,
                                                 unsigned format, DdsTexture9 **texture,
                                                 unsigned caps)
{
    unsigned width = input_width, height = input_height;
    if (caps & D3DTextureCapsSquareOnly) {
        if (width < height)
            width = height;
        else
            height = width;
    }
    EnterCriticalSection(&g_d3d_backend.native.native);
    long status =
        D3DXCreateTexture(g_d3d_backend.device, width, height, levels, 0, format, 1, texture);
    LeaveCriticalSection(&g_d3d_backend.native.native);
    return status;
}

static long __stdcall create_file_texture(unsigned width, unsigned height, unsigned levels,
                                          unsigned format, DdsTexture9 **texture)
{
    return create_file_texture_with_caps(width, height, levels, format, texture,
                                         g_d3d_backend.caps.texture_caps);
}

static const long D3DERR_INVALIDCALL = 0x8876086c;
enum {
    DdsFlagPitch = 0x8,
    DdsFlagLinearSize = 0x80000,
    DdsCaps2Cubemap = 0x200,
    DdsSignature = 0x20534444, // "DDS "
    DdsFourccDxt1 = 0x31545844,
    DdsFourccDxt2 = 0x32545844,
    DdsFourccDxt3 = 0x33545844,
    DdsFourccDxt4 = 0x34545844,
    DdsFourccDxt5 = 0x35545844,
};

long __stdcall load_dds_texture(DdsTexture9 **output, const char *path, unsigned *width_out,
                                unsigned *height_out)
{
    FileReaderOwner file;
    if (!file.open(path))
        return D3DERR_INVALIDCALL;
    CFileReader *reader = file.reader;
    unsigned signature;
    reader->read(&signature, 4);
    if (signature != DdsSignature)
        return D3DERR_INVALIDCALL;
    DdsHeader header;
    reader->read(&header, sizeof(header));
    if (header.caps2 & DdsCaps2Cubemap)
        return D3DERR_INVALIDCALL;
    unsigned format;
    switch (header.pixel_format.fourcc) {
    case DdsFourccDxt1:
        format = DdsFourccDxt1;
        break;
    case DdsFourccDxt2:
        format = DdsFourccDxt2;
        break;
    case DdsFourccDxt3:
        format = DdsFourccDxt3;
        break;
    case DdsFourccDxt4:
        format = DdsFourccDxt4;
        break;
    case DdsFourccDxt5:
        format = DdsFourccDxt5;
        break;
    default:
        return D3DERR_INVALIDCALL;
    }
    unsigned width = header.width, height = header.height;
    unsigned levels = 1;
    if (header.mipmap_count)
        levels = header.mipmap_count;
    DdsTexture9 *texture;
    long status = create_file_texture(width, height, levels, format, &texture);
    if (status < 0) {
        printf("failed\n");
        return status;
    }
    unsigned bytes;
    if (header.flags & DdsFlagPitch) {
        if (format == DdsFourccDxt1)
            bytes = 8 * (width / 4 < 1 ? 1 : width / 4) * (height / 4 < 1 ? 1 : height / 4);
        else
            bytes = 16 * (width / 4 < 1 ? 1 : width / 4) * (height / 4 < 1 ? 1 : height / 4);
    } else
        bytes = (header.flags & DdsFlagLinearSize) ? header.pitch_or_linear_size : 0;
    for (unsigned level = 0; level < levels; ++level) {
        DdsLockedRect locked;
        if (texture->LockRect(level, &locked, 0, 0) != 0)
            return D3DERR_INVALIDCALL;
        reader->read(locked.bits, bytes);
        texture->UnlockRect(level);
        bytes = bytes / 4 < 1 ? 1 : bytes / 4;
    }
    if (width_out)
        *width_out = width;
    if (height_out)
        *height_out = height;
    *output = texture;
    return status;
}
}
