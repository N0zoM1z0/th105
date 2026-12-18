#include "ui/menu/MenuConfig.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"

namespace th105 {

CMenuConfig::~CMenuConfig()
{
    g_title_resource_manager.release_title_resource_handle(texture);
    design.virtual_cleanup();
}

void CMenuConfig::render()
{
    UiDesignObject *selected = items[primary_264.selection];
    render_cursor(selected->x, selected->y + 4.0f, 200.0f);
    design.render();

    UiDesignObject *first_anchor = window_objects[0];
    sprites[0].render(first_anchor->x + 4.0f, first_anchor->y);
    UiDesignObject *second_anchor = window_objects[1];
    sprites[1].render(second_anchor->x + 4.0f, second_anchor->y);
    guide.render();
}

} // namespace th105
