#include "ui/menu/MenuConfig.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"

namespace th105 {

CMenuConfig::~CMenuConfig()
{
    g_title_resource_manager.release_title_resource_handle(meter_texture);
    design.virtual_cleanup();
}

void CMenuConfig::render()
{
    ::CDesignObjectBase *selected = setting_rows[setting_cursor.selection];
    render_cursor(selected->position_x, selected->position_y + 4.0f, 200.0f);
    design.render();

    ::CDesignObjectBase *first_anchor = meter_and_display_objects[BGM_METER_ANCHOR];
    volume_meters[0].render(first_anchor->position_x + 4.0f, first_anchor->position_y);
    ::CDesignObjectBase *second_anchor = meter_and_display_objects[SE_METER_ANCHOR];
    volume_meters[1].render(second_anchor->position_x + 4.0f, second_anchor->position_y);
    guide.render();
}

} // namespace th105
