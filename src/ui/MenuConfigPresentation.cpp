#include "ui/MenuConfig.hpp"
#include "ui/Title.hpp"
#include "ui/UiPrimitives.hpp"

namespace th105 {

CMenuConfig::~CMenuConfig()
{
    g_title_resource_manager.release_title_resource_handle(texture_b4);
    design_1e8.virtual_cleanup();
}

void CMenuConfig::render()
{
    UiDesignObject *selected = items_224[primary_264.selection];
    render_cursor(selected->x, selected->y + 4.0f, 200.0f);
    design_1e8.render();

    UiDesignObject *first_anchor = window_objects_24c[0];
    sprites_b8[0].render(first_anchor->x + 4.0f, first_anchor->y);
    UiDesignObject *second_anchor = window_objects_24c[1];
    sprites_b8[1].render(second_anchor->x + 4.0f, second_anchor->y);
    guide_008.render();
}

} // namespace th105
