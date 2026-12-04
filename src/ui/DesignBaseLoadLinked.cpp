// Included after the real reader/bitmap providers in ScriptFileLoading.cpp.
#include "TitleResourceLoad.cpp"
#include "DesignTextureRectangle.hpp"
#include "engine/TextureHandleValue.hpp"
#include <vector>

// Keep the rectangle constructor's allocation and fill at their native ABI.
// DesignRectangleVector.cpp emits the two VC8 templates.
extern template th105::DesignTextureRectangle *std::_Allocate(
    unsigned int, th105::DesignTextureRectangle *);
extern template void std::_Uninit_fill_n(th105::DesignTextureRectangle *, unsigned int,
    const th105::DesignTextureRectangle &, std::allocator<th105::DesignTextureRectangle> &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

// Keep the handle insert's SDK allocation call instead of outlining allocator::allocate.
extern template th105::DesignTextureHandle *std::_Allocate(
    unsigned int, th105::DesignTextureHandle *);

#pragma float_control(precise, on, push)
#pragma fenv_access(on)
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
#include "battle/EffectSpriteColors.cpp"
#include "battle/SpriteTextureSetup.cpp"
#include "battle/SpriteRectangleRender.cpp"
#include "SpriteRender.cpp"
#include "SpriteTextureOptions.cpp"
#include "GageRender.cpp"
#include "assets/TextureSizeQuery.cpp"
#include "assets/ResourceHandleLookupRuntime.cpp"
#include "assets/TextureStageBinding.cpp"
#include "CNumberLifetime.cpp"

void CSprite::set_texture(th105::DesignTextureHandle handle,
    int x, int y, int width, int height)
{
    set_texture_options(handle, x, y, width, height, 0, 0);
}

void CGage::render_fvf4142(float x, float y)
{
    float left = x - pivot_x_80 * scale_x_88 - 0.5f;
    vertices_08[0].x = left;
    float top = y - pivot_y_84 * scale_y_8c - 0.5f;
    vertices_08[0].y = top;
    float right = texture_width_78 * scale_x_88 + left;
    vertices_08[1].x = right;
    vertices_08[1].y = top;
    vertices_08[2].x = left;
    float bottom = texture_height_7c * scale_y_8c + top;
    vertices_08[2].y = bottom;
    vertices_08[3].y = bottom;
    vertices_08[3].x = right;

    if (angle_90 != 0.0f) {
        float cosine = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(angle_90));
        float sine = static_cast<float>(
            lookup_orientation_sine_quantized_abs(angle_90));
        float old_x = vertices_08[0].x;
        float old_y = vertices_08[0].y;
        vertices_08[0].x = x + (old_x - x) * cosine - (old_y - y) * sine;
        vertices_08[0].y = y + (old_x - x) * sine + (old_y - y) * cosine;

        old_x = vertices_08[1].x;
        old_y = vertices_08[1].y;
        vertices_08[1].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        vertices_08[1].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = vertices_08[2].x;
        old_y = vertices_08[2].y;
        vertices_08[2].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        vertices_08[2].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = vertices_08[3].x;
        old_y = vertices_08[3].y;
        vertices_08[3].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        vertices_08[3].y = y + (old_x - x) * sine + cosine * (old_y - y);
    }

    unsigned handle = value_04;
    if (handle == 0) {
        g_sprite_texture_device->SetTexture(0, 0);
        g_sprite_texture_manager.cached_handles_64[0] = handle;
    } else if (handle != g_sprite_texture_manager.cached_handles_64[0]) {
        void *texture = *g_sprite_texture_manager.lookup_token(handle);
        g_sprite_texture_device->SetTexture(0, texture);
        g_sprite_texture_manager.cached_handles_64[0] = handle;
    }
    g_render_mode_manager.device_04->SetFVF(0x144);
    g_render_mode_manager.device_04->DrawPrimitiveUP(
        5, 2, vertices_08, sizeof(SpriteVertex28));
}

#include "DesignBaseCleanup.cpp"
