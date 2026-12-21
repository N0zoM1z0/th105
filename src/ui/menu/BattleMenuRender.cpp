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
    ::CDesignObjectBase *item = entry_rows[entry_cursor.selection];
    render_cursor(item->position_x, item->position_y + 4.0f + 4.0f, 256.0f);
    design.render();
    render_profile_menu_footer();
}

void CMenuPractice::render()
{
    MenuCursorState &cursor = cursors[RowCursor];
    ::CDesignObjectBase *selected = row_items[cursor.selection];
    render_cursor(selected->position_x, selected->position_y + 4.0f, 256.0f);

    design.render();

    ::CDesignObjectBase *&y_source = option_items[WeatherRow][0];
    ::CDesignObjectBase *&x_source = option_items[WeatherRow][0];
    int weather_tile_row = settings->weather_choice;
    weather_tile.render(x_source->position_x + 18.0f, y_source->position_y, 0, weather_tile_row);

    guide.render();
}

} // namespace th105
