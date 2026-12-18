#include "EffectSprite.hpp"

void CSpriteEx::set_texture(
    unsigned int handle,
    int x,
    int y,
    int width,
    int height)
{
    set_texture_options(
        handle, x, y, width, height, 0, 0);
}

void CSpriteEx::set_texture_options(
    th105::DesignTextureHandle handle, int x, int y,
    int width, int height, int pivot_x, int pivot_y)
{
    set_texture_options(handle.value, x, y, width, height, pivot_x, pivot_y);
}
