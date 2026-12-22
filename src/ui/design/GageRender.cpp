// JP1.06a CGage render, vslot +0x1C at 0x0041B3F0.
#include "engine/CRenderer.hpp"
#include "ui/scene/Title.hpp"
#include <stddef.h>
#include "Gage.hpp"
#include "engine/D3DRenderStates.hpp"

namespace th105 {
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

} // namespace th105
using namespace th105;

// Target float assignment homes require the selected strict-FP profile.
#pragma float_control(except, off, push)
void CGage::render(float x, float y)
{
    if (value_source == 0)
        return;
    float fraction = value_source->value();
    if (fraction <= 0.0f)
        return;
    if (fraction >= 1.0f)
        fraction = 1.0f;
    switch (fill_mode) {
    case FILL_FROM_RIGHT: {
        float right = x - pivot_x * scale_x + texture_width * scale_x - 0.5f;
        vertices[1].x = right;
        float edge = y - pivot_y * scale_y - 0.5f;
        vertices[1].y = edge;
        float left = right - texture_width * fraction * scale_x;
        vertices[0].x = left;
        vertices[2].x = left;
        vertices[0].y = edge;
        edge = texture_height * scale_y + edge;
        vertices[2].y = edge;
        vertices[3].y = edge;
        vertices[3].x = right;
        edge = vertices[1].u - fraction * u_span;
        vertices[0].u = edge;
        vertices[2].u = edge;
        break;
    }
    case FILL_FROM_BOTTOM: {
        // Live field binding; docs/GAGE_RENDER_CONTEXT_2026_10_21.md.
        const float &height = texture_height;
        float left = x - pivot_x * scale_x - 0.5f;
        vertices[2].x = left;
        float bottom = y - pivot_y * scale_y - 0.5f + scale_y * height;
        vertices[2].y = bottom;
        float right = texture_width * scale_x + left;
        vertices[3].x = right;
        vertices[3].y = bottom;
        vertices[0].x = left;
        float top = bottom - fraction * height * scale_y;
        vertices[0].y = top;
        vertices[1].y = top;
        vertices[1].x = right;
        float v = vertices[2].v - fraction * v_span;
        vertices[0].v = v;
        vertices[1].v = v;
        break;
    }
    case FILL_FROM_LEFT: {
        float left = x - pivot_x * scale_x - 0.5f;
        vertices[0].x = left;
        float top = y - pivot_y * scale_y - 0.5f;
        vertices[0].y = top;
        float right = texture_width * fraction * scale_x + left;
        vertices[1].x = right;
        vertices[1].y = top;
        vertices[2].x = left;
        float bottom = texture_height * scale_y + top;
        vertices[2].y = bottom;
        vertices[3].y = bottom;
        vertices[3].x = right;
        float u = vertices[1].u - fraction * u_span;
        vertices[0].u = u;
        vertices[2].u = u;
        break;
    }
    }
    if (angle != 0.0f) {
        float cosine = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(angle));
        float sine = static_cast<float>(
            lookup_orientation_sine_quantized_abs(angle));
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

    g_title_resource_manager.bind_texture(texture_handle, 0);
    g_renderer.device->SetFVF(D3DVertexScreenColorTexture);
    g_renderer.device->DrawPrimitiveUP(
        D3DPrimitiveTriangleStrip, 2, vertices, sizeof(SpriteVertex));
}
#pragma float_control(pop)

typedef char GageVertexSize[sizeof(SpriteVertex) == 0x1c ? 1 : -1];
typedef char GageRenderSize[sizeof(CGage) == 0xa4 ? 1 : -1];
typedef char GageVerticesOffset[offsetof(CGage, vertices) == 0x08 ? 1 : -1];
typedef char GageUVSpanOffset[offsetof(CGage, u_span) == 0x94 ? 1 : -1];
typedef char GageModeOffset[offsetof(CGage, fill_mode) == 0x9c ? 1 : -1];
typedef char GageValueOffset[offsetof(CGage, value_source) == 0xa0 ? 1 : -1];
