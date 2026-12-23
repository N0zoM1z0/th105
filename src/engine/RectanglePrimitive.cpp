#include "engine/CRenderer.hpp"
#include "ui/scene/Title.hpp"
#include "engine/D3DRenderStates.hpp"

namespace th105 {
struct RectangleColorVertex {
    float x, y, z, rhw;
    unsigned color;
};

namespace {
// A borrowed four-vertex strip; Direct3D reads the backing array during submission.
struct RectangleStrip {
    const RectangleColorVertex (&vertices)[4];

    explicit RectangleStrip(const RectangleColorVertex (&strip)[4]) : vertices(strip) {}
    RectangleStrip(const RectangleStrip &strip) : vertices(strip.vertices) {}
};

__forceinline const void *vertex_stream_data(RectangleStrip strip)
{
    return strip.vertices;
}
}

// Keep each coordinate subtraction and its final float store distinct.
#pragma fenv_access(on)
int CRenderer::draw_rect(float left, float top, float right, float bottom, unsigned color,
                         unsigned char filled)
{
    if (!filled) {
        draw_line(left, top, left, bottom, color);
        draw_line(right, top, right, bottom, color);
        draw_line(left, top, right, top, color);
        return draw_line(left, bottom, right, bottom, color);
    }
    RectangleColorVertex vertices[4];
    vertices[0].x = left - 0.5f;
    vertices[0].y = top - 0.5f;
    vertices[1].x = right - 0.5f;
    vertices[1].y = top - 0.5f;
    vertices[2].x = left - 0.5f;
    vertices[2].y = bottom - 0.5f;
    vertices[3].x = right - 0.5f;
    vertices[3].y = bottom - 0.5f;
    vertices[0].z = 0.5f;
    vertices[1].z = 0.5f;
    vertices[2].z = 0.5f;
    vertices[3].z = 0.5f;
    vertices[0].rhw = vertices[1].rhw = vertices[2].rhw = vertices[3].rhw = 1.0f;
    vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = color;
    g_title_resource_manager.bind_texture(DesignTextureHandle(), 0);
    device->SetFVF(D3DVertexScreenColor);
    return device->DrawPrimitiveUP(D3DPrimitiveTriangleStrip, 2,
                                   vertex_stream_data(RectangleStrip(vertices)),
                                   sizeof(vertices[0]));
}
#pragma fenv_access(off)
} // namespace th105
