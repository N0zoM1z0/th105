#include "Tile.hpp"
#include "engine/CRenderer.hpp"
#include "ui/scene/Title.hpp"

#include <stddef.h>
#include "engine/D3DRenderStates.hpp"

namespace th105 {

float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

} // namespace th105
using namespace th105;

// The target materializes shared geometry/UV values as float before reuse.
// The exact comparison uses the gpt-web-design-number-render link.
#pragma float_control(except, off, push)
void CTile::render(float x, float y, int column, int row)
{
    struct TileSamples { float first, second; } samples;
    const float left = x - pivot_x * scale_x - 0.5f;
    vertices[0].x = left;
    const float top = y - pivot_y * scale_y - 0.5f;
    vertices[0].y = top;
    float right = texture_width * scale_x + left;
    vertices[1].x = right;
    vertices[1].y = top;
    vertices[2].x = left;
    const float bottom = texture_height * scale_y + top;
    vertices[2].y = bottom;
    vertices[3].y = bottom;
    vertices[3].x = right;

    const float u_left = column * u_step + u_origin;
    vertices[0].u = u_left;
    float v_top = row * v_step + v_origin;
    vertices[0].v = v_top;
    float u_right = (column + 1) * u_step + u_origin;
    vertices[1].u = u_right;
    vertices[1].v = v_top;
    vertices[2].u = u_left;
    float v_bottom = (row + 1) * v_step + v_origin;
    vertices[2].v = v_bottom;
    vertices[3].v = v_bottom;
    vertices[3].u = u_right;

    if (angle != 0.0f) {
        samples.first = lookup_orientation_cosine_quantized_abs(angle);
        samples.second = lookup_orientation_sine_quantized_abs(angle);
        const float cosine = samples.first;
        const float sine = samples.second;
        float old_x = vertices[0].x;
        float old_y = vertices[0].y;
        vertices[0].x = x + (old_x - x) * cosine - (old_y - y) * sine;
        vertices[0].y = y + (old_x - x) * sine + (old_y - y) * cosine;

        old_x = vertices[1].x;
        old_y = vertices[1].y;
        vertices[1].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        vertices[1].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = vertices[2].x;
        old_y = vertices[2].y;
        vertices[2].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        vertices[2].y = (old_x - x) * sine + y + (old_y - y) * cosine;

        old_x = vertices[3].x;
        old_y = vertices[3].y;
        vertices[3].x = (old_x - x) * cosine + x - (old_y - y) * sine;
        vertices[3].y = y + (old_x - x) * sine + cosine * (old_y - y);
    }

    unsigned handle = texture_handle;
    if (handle == 0) {
        g_d3d_backend.device->SetTexture(0, 0);
        g_title_resource_manager.cached_handles[0] = handle;
    } else if (handle != g_title_resource_manager.cached_handles[0]) {
        void **texture = g_title_resource_manager.lookup_token(handle);
        g_d3d_backend.device->SetTexture(0, *texture);
        g_title_resource_manager.cached_handles[0] = handle;
    }
    g_renderer.device->SetFVF(D3DVertexScreenColorTexture);
    g_renderer.device->DrawPrimitiveUP(
        D3DPrimitiveTriangleStrip, 2, vertices, sizeof(SpriteVertex));
}
#pragma float_control(pop)

typedef char SpriteVertexSize[sizeof(SpriteVertex) == 0x1c ? 1 : -1];
typedef char CTileSize[sizeof(CTile) == 0xa4 ? 1 : -1];
typedef char UiTileRenderVerticesOffset[
    offsetof(CTile, vertices) == 0x08 ? 1 : -1];
typedef char UiTileRenderPivotOffset[
    offsetof(CTile, pivot_x) == 0x80 ? 1 : -1];
typedef char UiTileRenderUvStepOffset[
    offsetof(CTile, u_step) == 0x9c ? 1 : -1];
