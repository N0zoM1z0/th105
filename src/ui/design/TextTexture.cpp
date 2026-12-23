// Creates text textures.
#ifndef TH105_TEXT_TEXTURE_EXTERNAL_FONT
#include "assets/TextFontLinked.cpp"
#endif
#include "ui/scene/Title.hpp"
#include "assets/TextFontOwner.hpp"
#include "engine/D3DBackend.hpp"
#include <deque>
#include <list>
#include <vector>
#include <string.h>

extern template std::vector<IDirect3DTexture9 **>::reference
std::vector<IDirect3DTexture9 **>::at(std::size_t);
extern template std::list<unsigned>::iterator
    std::list<unsigned>::erase(std::list<unsigned>::iterator);

#include "assets/TextureTokenManager.hpp"
#ifndef TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL
#include "assets/TextureManagerTokens.cpp"
#endif

namespace th105 {

struct TextTextureLockedRect {
    int pitch_bytes;
    void *bits;
};

struct TextTexture9 : D3DUnknown {
#define TEXT_TEXTURE_SLOT(N) virtual void __stdcall slot_##N() = 0;
    TEXT_TEXTURE_SLOT(3)
    TEXT_TEXTURE_SLOT(4) TEXT_TEXTURE_SLOT(5) TEXT_TEXTURE_SLOT(6) TEXT_TEXTURE_SLOT(7)
        TEXT_TEXTURE_SLOT(8) TEXT_TEXTURE_SLOT(9) TEXT_TEXTURE_SLOT(10) TEXT_TEXTURE_SLOT(11)
            TEXT_TEXTURE_SLOT(12) TEXT_TEXTURE_SLOT(13) TEXT_TEXTURE_SLOT(14) TEXT_TEXTURE_SLOT(15)
                TEXT_TEXTURE_SLOT(16) TEXT_TEXTURE_SLOT(17) TEXT_TEXTURE_SLOT(18)
#undef TEXT_TEXTURE_SLOT
                    virtual long __stdcall LockRect(unsigned, TextTextureLockedRect *, const void *,
                                                    unsigned) = 0;
    virtual long __stdcall UnlockRect(unsigned) = 0;
};

extern "C" long __stdcall D3DXCreateTexture(D3DDevice9 *, unsigned, unsigned, unsigned, unsigned,
                                            unsigned, unsigned, TextTexture9 **);

long __stdcall populate_text_texture(TextTexture9 **texture, const char *text, TextFontOwner *font,
                                     unsigned width, unsigned requested_height, unsigned *width_out,
                                     unsigned *height_out)
{
    __declspec(align(8)) unsigned height = requested_height;
    if (g_d3d_backend.caps.texture_caps & D3DTextureCapsSquareOnly) {
        if (width < height)
            width = height;
        else
            height = width;
    }
    EnterCriticalSection(&g_d3d_backend.native.native);
    long status = D3DXCreateTexture(g_d3d_backend.device, width, height, 1, 0, 21, 1, texture);
    LeaveCriticalSection(&g_d3d_backend.native.native);
    if (status >= 0) {
        EnterCriticalSection(&g_d3d_backend.native.native);
        TextTextureLockedRect locked;
        status = (*texture)->LockRect(0, &locked, 0, 0);
        if (status == 0) {
            memset(locked.bits, 0, 4 * height * width);
            font->draw_pixels = font->output_pixels = static_cast<unsigned *>(locked.bits);
            font->surface_pitch_dwords = locked.pitch_bytes / 4;
            font->surface_width = width;
            font->surface_height = height;
            font->render_text(text, width_out, height_out);
            (*texture)->UnlockRect(0);
        }
        LeaveCriticalSection(&g_d3d_backend.native.native);
    }
    return status;
}

TextureHandleResult TitleResourceManager::create_text_texture(const char *text, TextFontOwner *font,
                                                              unsigned width, unsigned height,
                                                              unsigned *width_out,
                                                              unsigned *height_out)
{
    ResourceHandleToken token;
    memset(&token, 0, sizeof token);
    IDirect3DTexture9 **cell = tokens.acquire(token);
    *cell = 0;
    if (populate_text_texture(reinterpret_cast<TextTexture9 **>(cell), text, font, width, height,
                              width_out, height_out) < 0) {
        unsigned packed;
        memcpy(&packed, &token, sizeof packed);
        tokens.release(packed);
        return TextureHandleResult();
    }
    TextureHandleResult result;
    memcpy(&result.value, &token, sizeof result.value);
    return result;
}

} // namespace th105
