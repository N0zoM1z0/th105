#include "ui/profile/ProfileSubmenus.hpp"
#include "ui/design/DesignObjects.hpp"

namespace th105 {
void CProfileCharacterSelect::render()
{
    if (stand_texture != 0)
        character_stand.render(-64.0f, 0.0f);
    if (roster_cursors[ROW_CURSOR].selection == back_row) {
        render_cursor(cell_anchors[ROSTER_COLUMNS * back_row - 1]->position_x,
            static_cast<float>(cell_anchors[ROSTER_COLUMNS * back_row - 1]->position_y + 8.0), 256.0f);
    } else {
        render_cursor(
            cell_anchors[ROSTER_COLUMNS * roster_cursors[ROW_CURSOR].selection +
                         roster_cursors[COLUMN_CURSOR].selection]
                ->position_x,
            static_cast<float>(cell_anchors[ROSTER_COLUMNS * roster_cursors[ROW_CURSOR].selection +
                                            roster_cursors[COLUMN_CURSOR].selection]
                                   ->position_y +
                               8.0),
            256.0f);
    }
    design.render();
    render_profile_player_slot(edited_profile, 0.0f, 0.0f);
    guide.render();
}
}
