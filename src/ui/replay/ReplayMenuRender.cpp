#include "ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"

namespace th105 {

void CMenuReplay::render()
{
    if (view == CHOOSE_ACTION) {
        ::CDesignObjectBase *item = action_rows[action_cursor.selection];
        render_cursor(
            item->position_x,
            static_cast<float>(item->position_y + 4.0),
            128.0f);
    } else {
        render_cursor(
            336.0f,
            static_cast<float>(
                static_cast<double>(
                    file_cursor.selection - file_cursor.window_start) *
                    16.0 +
                128.0),
            256.0f);
    }

    if (replay_list.item_count()) {
        for (unsigned int i = 0; i < 16; ++i) {
            float row = static_cast<float>(i);
            float y = static_cast<float>(
                static_cast<double>(row) * 16.0 + 128.0);
            replay_list.render_item(
                336.0f, y,
                i + static_cast<unsigned int>(file_cursor.window_start));
        }
    }

    design.render();
    guides[ACTION_GUIDE].render();
    guides[BROWSE_GUIDE].render();
    render_profile_menu_footer();
}

} // namespace th105
