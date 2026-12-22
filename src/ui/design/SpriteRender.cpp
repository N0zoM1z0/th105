#include "engine/CRenderer.hpp"
#include "ui/scene/Title.hpp"
#include "battle/animation/EffectSprite.hpp"

#include <stddef.h>
#include "engine/D3DRenderStates.hpp"

namespace th105 {

float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

} // namespace th105

using th105::g_title_resource_manager;
using th105::g_d3d_backend;
using th105::g_renderer;
using th105::lookup_orientation_cosine_quantized_abs;
using th105::lookup_orientation_sine_quantized_abs;

// The two target vslots differ only in the submitted FVF. Their geometry
// shares rounded float edges; preserve the observed sum association.
#pragma float_control(except, off, push)
static __forceinline void submit_sprite(CSprite &sprite, float x, float y, unsigned fvf)
{
    float left = x - sprite.pivot_x * sprite.scale_x - 0.5f;
    sprite.vertices[0].x = left;
    float top = y - sprite.pivot_y * sprite.scale_y - 0.5f;
    sprite.vertices[0].y = top;
    float right = sprite.texture_width * sprite.scale_x + left;
    sprite.vertices[1].x = right;
    sprite.vertices[1].y = top;
    sprite.vertices[2].x = left;
    float bottom = sprite.texture_height * sprite.scale_y + top;
    sprite.vertices[2].y = bottom;
    sprite.vertices[3].y = bottom;
    sprite.vertices[3].x = right;

    if (sprite.angle != 0.0f) {
        float cosine = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(sprite.angle));
        float sine = static_cast<float>(
            lookup_orientation_sine_quantized_abs(sprite.angle));
        float old_x = sprite.vertices[0].x;
        float old_y = sprite.vertices[0].y;
        sprite.vertices[0].x = x + (old_x - x) * cosine - (old_y - y) * sine;
        sprite.vertices[0].y = y + (old_x - x) * sine + (old_y - y) * cosine;

        old_x = sprite.vertices[1].x;
        old_y = sprite.vertices[1].y;
        sprite.vertices[1].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        sprite.vertices[1].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = sprite.vertices[2].x;
        old_y = sprite.vertices[2].y;
        sprite.vertices[2].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        sprite.vertices[2].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = sprite.vertices[3].x;
        old_y = sprite.vertices[3].y;
        sprite.vertices[3].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        sprite.vertices[3].y = y + (old_x - x) * sine + cosine * (old_y - y);
    }

    unsigned handle = sprite.texture_handle;
    if (handle == 0) {
        g_d3d_backend.device->SetTexture(0, 0);
        g_title_resource_manager.cached_handles[0] = handle;
    } else if (handle != g_title_resource_manager.cached_handles[0]) {
        void **texture = g_title_resource_manager.lookup_token(handle);
        g_d3d_backend.device->SetTexture(0, *texture);
        g_title_resource_manager.cached_handles[0] = handle;
    }
    g_renderer.device->SetFVF(fvf);
    g_renderer.device->DrawPrimitiveUP(
        th105::D3DPrimitiveTriangleStrip, 2, sprite.vertices, sizeof(SpriteVertex));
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

typedef char SpriteVertexSize[sizeof(SpriteVertex) == 0x1c ? 1 : -1];
typedef char CSpriteSize[sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char SpriteRenderVerticesOffset[
    offsetof(CSprite, vertices) == 0x08 ? 1 : -1];
typedef char SpriteRenderPivotOffset[
    offsetof(CSprite, pivot_x) == 0x80 ? 1 : -1];
