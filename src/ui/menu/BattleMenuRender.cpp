#include "BattleMenu.hpp"
#include "MenuPractice.hpp"

namespace th105 {

CMenuBattle::~CMenuBattle()
{
    design.virtual_cleanup();
}

void CMenuBattle::render()
{
    UiDesignObject *item = items[cursor_50.selection];
    render_cursor(item->x, item->y + 4.0f + 4.0f, 256.0f);
    design.render();
    render_profile_menu_footer();
}

void CMenuPractice::render()
{
    MenuCursorState &cursor = cursors[0];
    UiDesignObject *selected = category_items[cursor.selection];
    render_cursor(selected->x, selected->y + 4.0f, 256.0f);

    design.render();

    UiDesignObject *&y_source = groups[1][0];
    UiDesignObject *&x_source = groups[1][0];
    int row = settings->category_value[1];
    weather_tile.render(x_source->x + 18.0f, y_source->y, 0, row);

    guide.render();
}

} // namespace th105
