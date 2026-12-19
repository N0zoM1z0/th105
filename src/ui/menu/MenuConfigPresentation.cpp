#include "ui/menu/MenuConfig.hpp"
#include "ui/design/DesignObjects.hpp"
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
    ::CDesignObjectBase *selected = items[primary_264.selection];
    render_cursor(selected->position_x, selected->position_y + 4.0f, 200.0f);
    design.render();

    ::CDesignObjectBase *first_anchor = window_objects[0];
    sprites[0].render(first_anchor->position_x + 4.0f, first_anchor->position_y);
    ::CDesignObjectBase *second_anchor = window_objects[1];
    sprites[1].render(second_anchor->position_x + 4.0f, second_anchor->position_y);
    guide.render();
}

} // namespace th105
