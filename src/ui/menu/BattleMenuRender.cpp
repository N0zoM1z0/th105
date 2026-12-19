#include "BattleMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "MenuPractice.hpp"

namespace th105 {

CMenuBattle::~CMenuBattle()
{
    design.virtual_cleanup();
}

void CMenuBattle::render()
{
    ::CDesignObjectBase *item = items[cursor_50.selection];
    render_cursor(item->position_x, item->position_y + 4.0f + 4.0f, 256.0f);
    design.render();
    render_profile_menu_footer();
}

void CMenuPractice::render()
{
    MenuCursorState &cursor = cursors[0];
    ::CDesignObjectBase *selected = category_items[cursor.selection];
    render_cursor(selected->position_x, selected->position_y + 4.0f, 256.0f);

    design.render();

    ::CDesignObjectBase *&y_source = groups[1][0];
    ::CDesignObjectBase *&x_source = groups[1][0];
    int row = settings->category_value[1];
    weather_tile.render(x_source->position_x + 18.0f, y_source->position_y, 0, row);

    guide.render();
}

} // namespace th105
