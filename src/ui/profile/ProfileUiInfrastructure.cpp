#include "ProfileUiMenuPresentation.cpp"

void CSprite::set_texture(th105::DesignTextureHandle handle, int x, int y, int width, int height)
{
    set_texture_options(handle, x, y, width, height, 0, 0);
}
