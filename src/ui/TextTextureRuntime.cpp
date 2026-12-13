// Text texture creation in the font and D3D9 CIL context.
#ifndef TH105_TEXT_TEXTURE_EXTERNAL_FONT
#include "assets/TextFontLinked.cpp"
#endif
#include "ui/Title.hpp"
#include "assets/TextFontRuntime.hpp"
#include "engine/D3DBackend.hpp"
#include <deque>
#include <list>
#include <vector>
#include <string.h>

extern template std::vector<void **>::reference
    std::vector<void **>::at(std::size_t);
extern template std::list<unsigned>::iterator
    std::list<unsigned>::erase(std::list<unsigned>::iterator);

#include "assets/TextureTokenManager.hpp"
#ifndef TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL
#include "assets/TextureTokenAcquire.cpp"
#include "assets/TextureTokenRelease.cpp"
#endif

namespace th105 {

struct TextTextureLockedRect {
    int pitch;
    void *bits;
};

struct TextTexture9 : D3DUnknown {
#define TEXT_TEXTURE_SLOT(N) virtual void __stdcall slot_##N() = 0;
    TEXT_TEXTURE_SLOT(3) TEXT_TEXTURE_SLOT(4) TEXT_TEXTURE_SLOT(5)
    TEXT_TEXTURE_SLOT(6) TEXT_TEXTURE_SLOT(7) TEXT_TEXTURE_SLOT(8)
    TEXT_TEXTURE_SLOT(9) TEXT_TEXTURE_SLOT(10) TEXT_TEXTURE_SLOT(11)
    TEXT_TEXTURE_SLOT(12) TEXT_TEXTURE_SLOT(13) TEXT_TEXTURE_SLOT(14)
    TEXT_TEXTURE_SLOT(15) TEXT_TEXTURE_SLOT(16) TEXT_TEXTURE_SLOT(17)
    TEXT_TEXTURE_SLOT(18)
#undef TEXT_TEXTURE_SLOT
    virtual long __stdcall LockRect(unsigned, TextTextureLockedRect *, const void *, unsigned) = 0;
    virtual long __stdcall UnlockRect(unsigned) = 0;
};

extern "C" long __stdcall D3DXCreateTexture(
    D3DDevice9 *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned,
    TextTexture9 **);

long __stdcall populate_text_texture(TextTexture9 **texture,
    const char *text, TextTextureFontView *font, unsigned width, unsigned requested_height,
    unsigned *width_out, unsigned *height_out)
{
    __declspec(align(8)) unsigned height = requested_height;
    // Target tests the backend caps byte at +0x64 before either lock.
    if (g_d3d_backend.caps_028.bytes_000[0x3c] & 0x20) {
        if (width < height)
            width = height;
        else
            height = width;
    }
    EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
    long status = D3DXCreateTexture(g_d3d_backend.device_020, width, height,
        1, 0, 21, 1, texture);
    LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
    if (status >= 0) {
        EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
        TextTextureLockedRect locked;
        status = (*texture)->LockRect(0, &locked, 0, 0);
        if (status == 0) {
            memset(locked.bits, 0, 4 * height * width);
            font->surface_base_140 = font->surface_cursor_144 = locked.bits;
            font->surface_pitch_dwords_150 = locked.pitch / 4;
            font->surface_width_14c = width;
            font->surface_height_148 = height;
            font->render_text(text, width_out, height_out);
            (*texture)->UnlockRect(0);
        }
        LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
    }
    return status;
}

TextureHandleResult TitleResourceManager::create_text_texture(const char *text,
    const void *config, unsigned width, unsigned height,
    unsigned *width_out, unsigned *height_out)
{
    ResourceHandleToken token;
    memset(&token, 0, sizeof token);
    TextureTokenManager &manager = *reinterpret_cast<TextureTokenManager *>(this);
    void **cell = manager.acquire(token);
    *cell = 0;
    if (populate_text_texture(reinterpret_cast<TextTexture9 **>(cell), text,
            static_cast<TextTextureFontView *>(const_cast<void *>(config)), width, height,
            width_out, height_out) < 0) {
        unsigned packed;
        memcpy(&packed, &token, sizeof packed);
        manager.release(packed);
        return TextureHandleResult();
    }
    TextureHandleResult result;
    memcpy(&result.value, &token, sizeof result.value);
    return result;
}

} // namespace th105
