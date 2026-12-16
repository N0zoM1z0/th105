#include "BattleMenu.hpp"
#include "MenuPractice.hpp"

namespace th105 {

CMenuBattle::~CMenuBattle()
{
    design_08.virtual_cleanup();
}

void CMenuBattle::render()
{
    UiDesignObject *item = items_3c[cursor_50.selection];
    render_cursor(item->x, item->y + 4.0f + 4.0f, 256.0f);
    design_08.render();
    render_profile_menu_footer();
}

void CMenuPractice::render()
{
    MenuCursorState &cursor = cursors_25c[0];
    UiDesignObject *selected = category_items_194[cursor.selection];
    render_cursor(selected->x, selected->y + 4.0f, 256.0f);

    design_160.render();

    UiDesignObject *&y_source = groups_1bc[1][0];
    UiDesignObject *&x_source = groups_1bc[1][0];
    int row = settings_004->category_value_00c[1];
    weather_tile_0b8.render(x_source->x + 18.0f, y_source->y, 0, row);

    guide_008.render();
}

} // namespace th105
