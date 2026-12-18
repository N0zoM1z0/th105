// Included after the real reader/bitmap providers in ScriptFileLoading.cpp.
#include "ui/scene/TitleResourceLoad.cpp"
#include "DesignTextureRectangle.hpp"
#include "engine/TextureHandleValue.hpp"
#include <vector>

// The allocator remains in native COFF. The fill is visible to LTCG,
// and the linked unit preserves its public cdecl entry.
extern template th105::DesignTextureRectangle *std::_Allocate(
    unsigned int, th105::DesignTextureRectangle *);

// Keep the handle insert's SDK allocation call instead of outlining allocator::allocate.
extern template th105::DesignTextureHandle *std::_Allocate(
    unsigned int, th105::DesignTextureHandle *);

#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#include "library/DesignLoaderTreeInsert.hpp"
#include "DesignBaseLoad.cpp"
#pragma fenv_access(off)
#pragma float_control(pop)
#include "DesignObjectColors.cpp"
#include "GageDesignRender.cpp"
// CNumber and its tile initializer are supplied by the real COFF runtime.
#define TH105_CNUMBER_RUNTIME_COFF
#include "DesignNumberRender.cpp"
#undef TH105_CNUMBER_RUNTIME_COFF
#include "UiTileTexture.cpp"
#include "battle/animation/EffectSpriteColors.cpp"
#include "battle/animation/SpriteTextureSetup.cpp"
#include "SpriteTextureOptions.cpp"
#include "assets/TextureSizeQuery.cpp"
#include "assets/ResourceHandleLookupRuntime.cpp"
#include "assets/TextureStageBinding.cpp"
#include "CNumberLifetime.cpp"

void CSprite::set_texture(th105::DesignTextureHandle handle,
    int x, int y, int width, int height)
{
    set_texture_options(handle, x, y, width, height, 0, 0);
}
#include "DesignBaseCleanup.cpp"
