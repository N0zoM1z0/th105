#include "engine/RenderModeManager.hpp"
#include "ui/Title.hpp"

namespace th105 {
struct RectangleColorVertex {
    float x, y, z, rhw;
    unsigned color;
};

namespace {
// A borrowed four-vertex strip; Direct3D reads the backing array during submission.
struct RectangleStripView {
    const RectangleColorVertex (&vertices)[4];

    explicit RectangleStripView(const RectangleColorVertex (&strip)[4]) : vertices(strip) {}
    RectangleStripView(const RectangleStripView &strip) : vertices(strip.vertices) {}
};

__forceinline const void *vertex_stream_data(RectangleStripView strip)
{
    return strip.vertices;
}
}

// Keep each coordinate subtraction and its final float store distinct.
#pragma fenv_access(on)
int RenderModeManager::draw_rect(
    float left, float top, float right, float bottom,
    unsigned color, unsigned char filled)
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
    device_04->SetFVF(0x44);
    return device_04->DrawPrimitiveUP(5, 2,
        vertex_stream_data(RectangleStripView(vertices)), sizeof(vertices[0]));
}
#pragma fenv_access(off)
} // namespace th105
