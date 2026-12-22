#include "SpriteTextureSetup.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {
// This helper and every call to it belong to this TU. VC8 privately passes
// self in EAX and pops only the six float arguments; do not expose that
// generated ABI as an external stdcall/fastcall/member declaration.
static void __stdcall initialize_texture_rectangle(CSpriteEx *self, float x, float y,
    float width, float height, float pivot_x, float pivot_y);
}

#pragma float_control(except, off, push)
void CSpriteEx::set_texture_options(unsigned handle, int x, int y,
    int width, int height, int pivot_x, int pivot_y)
{
    texture_handle = handle;
    if (handle) {
        unsigned atlas_width;
        unsigned atlas_height;
        th105::g_title_resource_manager.get_texture_size(
            handle, &atlas_width, &atlas_height);
        texture_width = static_cast<float>(atlas_width);
        texture_height = static_cast<float>(atlas_height);
    } else {
        texture_width = texture_height = 0.0f;
    }
    source_quad[0].z = source_quad[1].z =
        source_quad[2].z = source_quad[3].z = 0.0f;
    vertices[0].color = vertices[1].color =
        vertices[2].color = vertices[3].color = ~0u;
    th105::initialize_texture_rectangle(this, static_cast<float>(x), static_cast<float>(y),
        static_cast<float>(width), static_cast<float>(height),
        static_cast<float>(pivot_x), static_cast<float>(pivot_y));
}

namespace th105 {
static void __stdcall initialize_texture_rectangle(CSpriteEx *self, float x, float y,
    float width, float height, float pivot_x, float pivot_y)
{
    if (self->texture_handle) {
        float u = width / self->texture_width;
        self->texcoord_width = u;
        float v = height / self->texture_height;
        self->texcoord_height = v;
        float left = x / self->texture_width;
        self->vertices[0].u = left;
        float top = y / self->texture_height;
        self->vertices[0].v = top;
        float right = u + left;
        self->vertices[1].u = right;
        self->vertices[1].v = top;
        self->vertices[2].u = left;
        float bottom = v + top;
        self->vertices[2].v = bottom;
        self->vertices[3].v = bottom;
        self->vertices[3].u = right;
    } else {
        self->texcoord_width = self->texcoord_height = 0.0f;
    }
    float left = -pivot_x;
    self->source_quad[0].x = left;
    float top = -pivot_y;
    self->source_quad[0].y = top;
    float right = width - pivot_x;
    self->source_quad[1].x = right;
    self->source_quad[1].y = top;
    self->source_quad[2].x = left;
    float bottom = height - pivot_y;
    self->source_quad[2].y = bottom;
    self->source_quad[3].y = bottom;
    self->source_quad[3].x = right;
}
}
#pragma float_control(pop)
