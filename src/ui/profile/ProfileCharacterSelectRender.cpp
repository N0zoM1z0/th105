#include "ui/profile/ProfileSubmenus.hpp"
#include "ui/design/DesignObjects.hpp"

namespace th105 {
void CProfileCharacterSelect::render()
{
    if (texture != 0)
        stand.render(-64.0f, 0.0f);
    if (row_1c8.selection == item_count) {
        render_cursor(items[2 * item_count - 1]->position_x,
            static_cast<float>(items[2 * item_count - 1]->position_y + 8.0), 256.0f);
    } else {
        render_cursor(items[2 * row_1c8.selection + column.selection]->position_x,
            static_cast<float>(items[2 * row_1c8.selection + column.selection]->position_y + 8.0), 256.0f);
    }
    design.render();
    render_profile_player_slot(edited_profile, 0.0f, 0.0f);
    guide.render();
}
}
