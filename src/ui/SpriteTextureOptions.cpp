#include "engine/Sprite.hpp"
#include "ui/Title.hpp"

#pragma float_control(except, off, push)
void CSprite::set_texture_options(th105::DesignTextureHandle handle, int x, int y,
    int width, int height, int pivot_x, int pivot_y)
{
    value_04 = handle;
    texture_width_78 = static_cast<float>(width);
    texture_height_7c = static_cast<float>(height);
    pivot_x_80 = static_cast<float>(pivot_x);
    pivot_y_84 = static_cast<float>(pivot_y);

    unsigned texture_width;
    unsigned texture_height;
    th105::g_title_resource_manager.get_texture_size(
        handle, &texture_width, &texture_height);

    float left = static_cast<float>(x) / texture_width;
    vertices[0].u = left;
    float top = static_cast<float>(y) / texture_height;
    vertices[0].v = top;
    float right = static_cast<float>(x + width) / texture_width;
    vertices[1].u = right;
    vertices[1].v = top;
    vertices[2].u = left;
    float bottom = static_cast<float>(y + height) / texture_height;

    vertices[0].color = vertices[1].color =
        vertices[2].color = vertices[3].color = ~0u;
    vertices[2].v = bottom;
    vertices[3].v = bottom;
    vertices[3].u = right;
    vertices[0].z = vertices[1].z =
        vertices[2].z = vertices[3].z = 0.5f;
    scale_x_88 = scale_y_8c = vertices[0].rhw = vertices[1].rhw =
        vertices[2].rhw = vertices[3].rhw = 1.0f;
    angle = 0.0f;
}
#pragma float_control(pop)
