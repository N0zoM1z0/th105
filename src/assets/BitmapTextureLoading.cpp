#include "assets/DdsTextureLoading.cpp"
#include "assets/CBitmapData.hpp"
#include <string.h>
namespace th105 {
extern int g_bitmap_texture_levels;
extern int g_bitmap_texture_base_level;
extern unsigned g_bitmap_texture_palette;
extern bool g_bitmap_texture_encoded;
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
struct TextureFileLoading {
    static void __stdcall upload(const CBitmapData *bitmap, void *bits, unsigned pitch, unsigned char format);
    static long __stdcall load(DdsTexture9 **output,const char *path,unsigned *width_out,unsigned *height_out);
};
// Both raw pixels and encoded runs can be backed by byte arrays.
template<class Field>
static __forceinline Field bitmap_buffer_field(const unsigned char *source, int index)
{
    Field field;
    memcpy(&field, source + index * static_cast<int>(sizeof(Field)), sizeof(Field));
    return field;
}

// The private call from load lets VC8 pass pitch and format in registers.
void __stdcall TextureFileLoading::upload(const CBitmapData *bitmap, void *bits, unsigned pitch, unsigned char format)
{
    struct RlePosition {
        int count;
        int index;
    };
    void *destination = bits;
    void *rle_row;
    unsigned word_stride;
    if(bitmap->explicit_size_14) {
        switch(format) {
        case 8: {
            const unsigned char *source=bitmap->buffer_1c;
            unsigned run = bitmap_buffer_field<unsigned char>(source, 0);
            unsigned count = 0;
            int index=0;
            unsigned short color=bitmap->palette_18[source[1]];
            word_stride=pitch/2;
            int y = 0;
            if (y >= bitmap->field_0c) break;
            do {
                int x = 0;
                if (x < bitmap->field_08) {
                    unsigned short *pixel = static_cast<unsigned short *>(destination) + y * word_stride;
                    do {
                        ++count;
                        *pixel = color;
                        if (count >= run) {
                            index += 2;
                            count = run < count;
                            if (x == bitmap->field_08 - 1 && y == bitmap->field_0c - 1) break;
                            run = bitmap_buffer_field<unsigned char>(source, index);
                            color = bitmap->palette_18[source[index+1]];
                        }
                        ++x;
                        ++pixel;
                    } while (x < bitmap->field_08);
                }
                ++y;
            } while (y < bitmap->field_0c);
            break;
        }
        case 16: {
            const unsigned short *source=reinterpret_cast<const unsigned short *>(bitmap->buffer_1c);
            word_stride = pitch / 2;
            RlePosition position = {0, 0};
            int run = source[0];
            unsigned short color = source[1];
            int y = 0;
            if (y >= bitmap->field_0c) break;
            rle_row = destination;
            do {
                int x = 0;
                if (x < bitmap->field_08) {
                    unsigned short *pixel = static_cast<unsigned short *>(rle_row);
                    do {
                        ++position.count;
                        *pixel = color;
                        if (position.count >= run) {
                            position.index += 2;
                            position.count = 0;
                            if (x == bitmap->field_08 - 1 && y == bitmap->field_0c - 1) break;
                            run = source[position.index];
                            color = source[position.index + 1];
                        }
                        ++pixel;
                    } while (++x < bitmap->field_08);
                }
                ++y;
                rle_row = static_cast<unsigned short *>(rle_row) + word_stride;
            } while (y < bitmap->field_0c);
            break;
        }
        case 24: case 32: {
            const unsigned char *source = bitmap->buffer_1c;
            unsigned stride = pitch / 4;
            RlePosition position = {0, 0};
            int run = bitmap_buffer_field<int>(source, 0);
            unsigned color = bitmap_buffer_field<unsigned>(source, 1);
            int y = 0;
            if (y >= bitmap->field_0c) break;
            rle_row = destination;
            do {
                int x = 0;
                if (x < bitmap->field_08) {
                    unsigned *pixel = static_cast<unsigned *>(rle_row);
                    do {
                        ++position.count;
                        *pixel = color;
                        if (position.count >= run) {
                            position.index += 2;
                            position.count = 0;
                            if (x == bitmap->field_08 - 1 && y == bitmap->field_0c - 1) break;
                            run = bitmap_buffer_field<int>(source, position.index);
                            color = bitmap_buffer_field<unsigned>(source, position.index + 1);
                        }
                        ++pixel;
                    } while (++x < bitmap->field_08);
                }
                ++y;
                rle_row = static_cast<unsigned *>(rle_row) + stride;
            } while (y < bitmap->field_0c);
            break;
        }
        }
    } else {
        unsigned dword_stride;
        switch(format) {
        case 8: {
            unsigned short *row = static_cast<unsigned short *>(destination);
            word_stride=pitch/2;
            int y = 0;
            const unsigned char *source=bitmap->buffer_1c;
            if (y >= bitmap->field_0c) break;
            do {
                for(int x=0;x<bitmap->field_08;++x)
                    row[x]=bitmap->palette_18[source[x]];
                row += word_stride;
                source += bitmap->field_10;
            } while (++y < bitmap->field_0c);
            break;
        }
        case 16: {
            const unsigned char *source = bitmap->buffer_1c;
            dword_stride = pitch / 4;
            int width = bitmap->field_08 >> 1;
            int source_stride = bitmap->field_10 >> 1;
            unsigned *row = static_cast<unsigned *>(destination);
            for (int y = 0; y < bitmap->field_0c; ++y) {
                for (int x = 0; x < width; ++x)
                    row[x] = bitmap_buffer_field<unsigned>(source, x);
                row += dword_stride;
                source += source_stride * static_cast<int>(sizeof(unsigned));
            }
            break;
        }
        case 24: case 32: {
            const unsigned char *source = bitmap->buffer_1c;
            dword_stride = pitch / 4;
            unsigned *row = static_cast<unsigned *>(destination);
            for (int y = 0; y < bitmap->field_0c; ++y) {
                for (int x = 0; x < bitmap->field_08; ++x)
                    row[x] = bitmap_buffer_field<unsigned>(source, x);
                row += dword_stride;
                source += bitmap->field_10 * static_cast<int>(sizeof(unsigned));
            }
            break;
        }
        }
    }
}

long __stdcall TextureFileLoading::load(DdsTexture9 **output,const char *path,unsigned *width_out,unsigned *height_out)
{
    long status=load_dds_texture(output,path,width_out,height_out);
    const long invalid_call = static_cast<long>(0x8876086c);
    if (status == invalid_call) {
        CBitmapData bitmaps[3];
        char source[261];
        char encoded[261];
        char base[261];
        strcpy_s(base,260,path);
        base[strlen(path)-4]=0;
        int levels=1;
        if (g_bitmap_texture_palette) {
            int index = 0;
            do {
                bitmaps[index].palette_18 = reinterpret_cast<const unsigned short *>(g_bitmap_texture_palette);
            } while (++index < 3);
        }
        CBitmapData *bitmap=bitmaps;
        int level=g_bitmap_texture_base_level;
        bitmap->format_04=0;
        for(;level>=0;--level) {
            if(level==0) strcpy_s(source,261,path);
            else wsprintfA(source,"%s_%d.bmp",base,level);
            bool loaded;
            if(g_bitmap_texture_encoded) {
                unsigned length=strlen(source);
                strcpy_s(encoded,260,source);
                memcpy(encoded+length-4,".cv2",4);
                loaded=bitmap->load_from_file(encoded);
            } else loaded=bitmap->load_bitmap(source);
            if(loaded) break;
            if(level==0) return invalid_call;
        }
        const bool load_mipmaps=level==g_bitmap_texture_base_level;
        if(width_out) *width_out=bitmap->field_08;
        if(height_out) *height_out=bitmap->field_0c;
        if (load_mipmaps && g_bitmap_texture_levels > 1) {
            int i = 1;
            CBitmapData *mip = bitmaps + 1;
            do {
                if(i>=3) break;
                wsprintfA(source,"%s_%d.bmp",base,i+g_bitmap_texture_base_level);
                mip->format_04=0;
                bool loaded;
                if(g_bitmap_texture_encoded) {
                    unsigned length=strlen(source);
                    strcpy_s(encoded,260,source);
                    memcpy(encoded+length-4,".cv2",4);
                    loaded=mip->load_from_file(encoded);
                } else loaded=mip->load_bitmap(source);
                if(!loaded) break;
                ++levels;
                ++mip;
            } while (++i < g_bitmap_texture_levels);
        }
        unsigned width=bitmap->field_08,height=bitmap->field_0c;
        // Both creation paths reuse the same texture-capabilities DWORD.
        unsigned caps;
        memcpy(&caps, g_d3d_backend.caps_028.bytes_000 + 0x3c, sizeof(caps));
        if (caps & 0x20) {
            if(width<height) width=height;
            else height=width;
        }
        if(bitmap->format_04==32 || bitmap->format_04==24)
            status=create_file_texture_with_caps(width,height,levels,21,output,caps);
        else if (bitmap->format_04 == 8 || bitmap->format_04 == 16) {
            unsigned create_width = width, create_height = height;
            if (caps & 0x20) {
                if (create_width < create_height) {
                    create_width = height;
                } else {
                    create_height = width;
                }
            }
            EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
            const long creation_status = D3DXCreateTexture(g_d3d_backend.device_020,
                create_width, create_height, levels, 0, 25, 1, output);
            LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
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
                        if (mip->format_04 == 8 && g_bitmap_texture_palette)
                            mip->palette_18 = reinterpret_cast<const unsigned short *>(g_bitmap_texture_palette);
                        upload(mip, locked.bits, locked.pitch, mip->format_04);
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
