#include "engine/Sprite.hpp"
#include "ui/scene/Title.hpp"

#pragma float_control(except, off, push)
void CSprite::set_texture_options(th105::DesignTextureHandle handle, int x, int y,
    int width, int height, int pivot_x, int pivot_y)
{
    texture_handle = handle;
    texture_width = static_cast<float>(width);
    texture_height = static_cast<float>(height);
    this->pivot_x = static_cast<float>(pivot_x);
    this->pivot_y = static_cast<float>(pivot_y);

    unsigned atlas_width;
    unsigned atlas_height;
    th105::g_title_resource_manager.get_texture_size(
        handle, &atlas_width, &atlas_height);

    float left = static_cast<float>(x) / atlas_width;
    vertices[0].u = left;
    float top = static_cast<float>(y) / atlas_height;
    vertices[0].v = top;
    float right = static_cast<float>(x + width) / atlas_width;
    vertices[1].u = right;
    vertices[1].v = top;
    vertices[2].u = left;
    float bottom = static_cast<float>(y + height) / atlas_height;

    vertices[0].color = vertices[1].color =
        vertices[2].color = vertices[3].color = ~0u;
    vertices[2].v = bottom;
    vertices[3].v = bottom;
    vertices[3].u = right;
    vertices[0].z = vertices[1].z =
        vertices[2].z = vertices[3].z = 0.5f;
    scale_x = scale_y = vertices[0].rhw = vertices[1].rhw =
        vertices[2].rhw = vertices[3].rhw = 1.0f;
    angle = 0.0f;
}
#pragma float_control(pop)
