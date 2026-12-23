#pragma once

#include "assets/TextureTokenManager.hpp"
#include "engine/TextureHandleValue.hpp"
#include "engine/SceneBase.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/Tile.hpp"
#include "ui/design/DesignBaseLifetime.hpp"

extern "C" const unsigned int title_color_vtable_anchor[];
extern "C" void __cdecl _invalid_parameter_noinfo();

class CDesignObjectBase;

namespace th105 {

struct TextFontOwner;

// Rows of the title menu, in cursor order.
enum TitleMenuItem {
    TitleStory,
    TitleArcade,
    TitleVsCom,
    TitleVsPlayer,
    TitleNetwork,
    TitlePractice,
    TitleReplay,
    TitleMusicRoom,
    TitleResult,
    TitleProfile,
    TitleConfig,
    TitleExit
};

// Texture loaders return the same four-byte handle class the binder takes.
typedef DesignTextureHandle TextureHandleResult;

// In the pinned 1.06a target, 0x00702798 is the concrete
// CHandleManager<IDirect3DTexture9 *> instance.
// In particular, its eight cache cells begin at +0x64.
struct TitleResourceManager : TextureHandleManager {
    // 0x00404C90: load a texture file; a zero handle when it fails.
    TextureHandleResult load_texture(
        const char *path, unsigned int *width, unsigned int *height);
    // The same function with its hidden result spelled out: 21 callers
    // keep the result in a named local, which the by-value call does not
    // reproduce.
    unsigned int *load_texture(
        unsigned int *result,
        const char *path,
        unsigned int *width,
        unsigned int *height);
    TextureHandleResult create_text_texture(
        const char *text,
        TextFontOwner *font,
        unsigned int width,
        unsigned int height,
        unsigned int *width_out,
        unsigned int *height_out);
    // The packed-token and handle-object overloads have identical bodies;
    // the linker folds them into one function at 0x404D70.
    unsigned char release_title_resource_handle(unsigned int handle);
    unsigned char release_title_resource_handle(DesignTextureHandle handle);
    // Releases a stored handle and clears it through the reference.
    void release_texture(DesignTextureHandle &handle)
    {
        release_title_resource_handle(handle);
        handle = 0;
    }
    void bind_texture(DesignTextureHandle handle, int stage);
    void get_texture_size(
        unsigned int handle, unsigned int *width, unsigned int *height);
};

extern TitleResourceManager g_title_resource_manager;

class CTitle;

} // namespace th105

extern "C" const char title_bgm_path[];
