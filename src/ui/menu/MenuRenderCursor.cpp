#include "Menu.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"

namespace th105 {

void Menu::render_cursor(float x, float y, float scale)
{
    g_menu_cursor_sprite.scale_x = scale * (1.0 / 512.0);
    g_menu_cursor_sprite.scale_y = 1.0f;
    g_menu_cursor_sprite.render(x, y);
}

} // namespace th105
