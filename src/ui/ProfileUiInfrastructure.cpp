#include "ProfileUiMenuPresentation.cpp"

namespace th105 {

extern unsigned char g_round_counter;

void Menu::render_profile_tiles()
{
    int i = 0;
    signed char count = static_cast<signed char>(g_round_counter);
    if (count <= 0)
        return;
    do {
        if (i >= 32)
            break;
        float y = static_cast<float>(
            static_cast<double>(i % 16) * 16.0 + 125.0);
        float x = static_cast<float>(
            static_cast<double>(i / 16) * 260.0 + 60.0);
        g_profile_tile.render(x, y, 0, i);
        ++i;
        count = static_cast<signed char>(g_round_counter);
    } while (i < count);
}

} // namespace th105

void CSprite::set_texture(th105::DesignTextureHandle handle, int x, int y, int width, int height)
{
    set_texture_options(handle, x, y, width, height, 0, 0);
}
