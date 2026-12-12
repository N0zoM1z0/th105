#include "engine/RenderModeManager.hpp"
#include "assets/ResourceHandleManager.hpp"
#include "battle/EffectSprite.hpp"

#include <stddef.h>

namespace th105 {

extern CHandleManager4 g_sprite_texture_manager;
extern D3DDevice9 *g_sprite_texture_device;
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

} // namespace th105

using th105::g_sprite_texture_manager;
using th105::g_sprite_texture_device;
using th105::g_render_mode_manager;
using th105::lookup_orientation_cosine_quantized_abs;
using th105::lookup_orientation_sine_quantized_abs;

// The two target vslots differ only in the submitted FVF. Their geometry
// shares rounded float edges; preserve the observed sum association.
#pragma float_control(except, off, push)
static __forceinline void submit_sprite(CSprite &sprite, float x, float y, unsigned fvf)
{
    float left = x - sprite.pivot_x_80 * sprite.scale_x_88 - 0.5f;
    sprite.vertices_08[0].x = left;
    float top = y - sprite.pivot_y_84 * sprite.scale_y_8c - 0.5f;
    sprite.vertices_08[0].y = top;
    float right = sprite.texture_width_78 * sprite.scale_x_88 + left;
    sprite.vertices_08[1].x = right;
    sprite.vertices_08[1].y = top;
    sprite.vertices_08[2].x = left;
    float bottom = sprite.texture_height_7c * sprite.scale_y_8c + top;
    sprite.vertices_08[2].y = bottom;
    sprite.vertices_08[3].y = bottom;
    sprite.vertices_08[3].x = right;

    if (sprite.angle_90 != 0.0f) {
        float cosine = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(sprite.angle_90));
        float sine = static_cast<float>(
            lookup_orientation_sine_quantized_abs(sprite.angle_90));
        float old_x = sprite.vertices_08[0].x;
        float old_y = sprite.vertices_08[0].y;
        sprite.vertices_08[0].x = x + (old_x - x) * cosine - (old_y - y) * sine;
        sprite.vertices_08[0].y = y + (old_x - x) * sine + (old_y - y) * cosine;

        old_x = sprite.vertices_08[1].x;
        old_y = sprite.vertices_08[1].y;
        sprite.vertices_08[1].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        sprite.vertices_08[1].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = sprite.vertices_08[2].x;
        old_y = sprite.vertices_08[2].y;
        sprite.vertices_08[2].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        sprite.vertices_08[2].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = sprite.vertices_08[3].x;
        old_y = sprite.vertices_08[3].y;
        sprite.vertices_08[3].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        sprite.vertices_08[3].y = y + (old_x - x) * sine + cosine * (old_y - y);
    }

    unsigned handle = sprite.value_04;
    if (handle == 0) {
        g_sprite_texture_device->SetTexture(0, 0);
        g_sprite_texture_manager.cached_handles_64[0] = handle;
    } else if (handle != g_sprite_texture_manager.cached_handles_64[0]) {
        void **texture = g_sprite_texture_manager.lookup_token(handle);
        g_sprite_texture_device->SetTexture(0, *texture);
        g_sprite_texture_manager.cached_handles_64[0] = handle;
    }
    g_render_mode_manager.device_04->SetFVF(fvf);
    g_render_mode_manager.device_04->DrawPrimitiveUP(
        5, 2, sprite.vertices_08, sizeof(SpriteVertex28));
}

void CSprite::render(float x, float y)
{
    submit_sprite(*this, x, y, 0x144);
}

void CSprite::render_fvf4142(float x, float y)
{
    submit_sprite(*this, x, y, 0x4142);
}

#pragma float_control(pop)

typedef char SpriteVertex28Size[sizeof(SpriteVertex28) == 0x1c ? 1 : -1];
typedef char CSpriteSize[sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char SpriteRenderVerticesOffset[
    offsetof(CSprite, vertices_08) == 0x08 ? 1 : -1];
typedef char SpriteRenderPivotOffset[
    offsetof(CSprite, pivot_x_80) == 0x80 ? 1 : -1];
