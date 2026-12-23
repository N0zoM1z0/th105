#pragma once

namespace th105 {

struct PngStruct;

// png_info as laid out by libpng 1.2.5, which the game links statically.
struct PngInfo {
    unsigned long width;
    unsigned long height;
    unsigned long valid;
    unsigned long rowbytes;
    void *palette;
    unsigned short num_palette;
    unsigned short num_trans;
    unsigned char bit_depth;
    unsigned char color_type;
    unsigned char compression_type;
    unsigned char filter_type;
    unsigned char interlace_type;
    unsigned char channels;
    unsigned char pixel_depth;
    unsigned char spare;
};

typedef void(__cdecl *PngReadFn)(PngStruct *png_ptr, unsigned char *destination,
                                 unsigned long size);

extern "C" void *__cdecl png_get_io_ptr(PngStruct *png_ptr);
extern "C" int __cdecl png_sig_cmp(const unsigned char *signature, unsigned long start,
                                   unsigned long count);
extern "C" PngStruct *__cdecl png_create_read_struct(const char *version, void *error_ptr,
                                                     void *error_fn, void *warning_fn);
extern "C" PngInfo *__cdecl png_create_info_struct(PngStruct *png_ptr);
extern "C" void __cdecl png_destroy_read_struct(PngStruct **png_ptr, PngInfo **info_ptr,
                                                PngInfo **end_info_ptr);
extern "C" void __cdecl png_set_read_fn(PngStruct *png_ptr, void *io_ptr, PngReadFn read_fn);
extern "C" void __cdecl png_set_sig_bytes(PngStruct *png_ptr, int count);
extern "C" void __cdecl png_read_info(PngStruct *png_ptr, PngInfo *info_ptr);
extern "C" void __cdecl png_set_bgr(PngStruct *png_ptr);
extern "C" void __cdecl png_read_row(PngStruct *png_ptr, unsigned char *row,
                                     unsigned char *display_row);
extern "C" void __cdecl png_read_end(PngStruct *png_ptr, PngInfo *info_ptr);

typedef char PngInfoPrefixSize[sizeof(PngInfo) == 0x20 ? 1 : -1];

} // namespace th105
