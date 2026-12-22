#include "ProfileSubmenus.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "input/InputManager.hpp"
#include "config/ScoreData.hpp"

#include <stddef.h>

extern "C" th105::CInputManager *g_active_menu_input;
extern "C" const char profile_character_select_design_path[];

namespace th105 {

CProfileCharacterSelect::CProfileCharacterSelect(
    PlayerSlotRecord *player)
    : stand_texture(0),
      unread_constructor_value(0)
{
    typedef char CSprite_size[
        sizeof(CSprite) == 0x94 ? 1 : -1];
    typedef char CProfileCharacterSelect_size[
        sizeof(CProfileCharacterSelect) == 0x288 ? 1 : -1];
    typedef char CProfileCharacterSelect_stand[
        offsetof(CProfileCharacterSelect, character_stand) == 0x08 ? 1 : -1];
    typedef char CProfileCharacterSelect_portrait[
        offsetof(CProfileCharacterSelect, unused_sprite) == 0xa8 ? 1 : -1];
    typedef char CProfileCharacterSelect_design[
        offsetof(CProfileCharacterSelect, design) == 0x13c ? 1 : -1];
    typedef char CProfileCharacterSelect_guide[
        offsetof(CProfileCharacterSelect, guide) == 0x1dc ? 1 : -1];
    typedef char CProfileCharacterSelect_cursors[
        offsetof(CProfileCharacterSelect, roster_cursors) == 0x1b4 &&
        offsetof(CProfileCharacterSelect, roster_cursors) + sizeof(MenuCursorState) == 0x1c8 ? 1 : -1];

    edited_profile = player;
    design.load(profile_character_select_design_path);

    if (get_score_data()->story_progress_flags != 0) {
        for (int i = 0; i < FULL_ROSTER_ANCHORS; ++i) {
            design.bind_object_alt(&cell_anchors[i], FIRST_ROSTER_ANCHOR + i);
            cell_anchors[i]->enabled = true;
        }

        CInputManager *input = g_active_menu_input;
        if (input != 0)
            roster_cursors[COLUMN_CURSOR].input_counter = &input->hold.horizontal;
        else
            roster_cursors[COLUMN_CURSOR].input_counter = 0;
        roster_cursors[COLUMN_CURSOR].selection = 0;
        roster_cursors[COLUMN_CURSOR].window_start = 0;
        roster_cursors[COLUMN_CURSOR].item_count = ROSTER_COLUMNS;
        roster_cursors[COLUMN_CURSOR].page_size = 0;

        if (input != 0)
            roster_cursors[ROW_CURSOR].input_counter = &input->hold.vertical;
        else
            roster_cursors[ROW_CURSOR].input_counter = 0;
        roster_cursors[ROW_CURSOR].selection = 0;
        roster_cursors[ROW_CURSOR].window_start = 0;
        roster_cursors[ROW_CURSOR].item_count = FULL_ROSTER_BACK_ROW + 1;
        roster_cursors[ROW_CURSOR].page_size = 0;
        back_row = FULL_ROSTER_BACK_ROW;
    } else {
        for (int i = 0; i < LIMITED_ROSTER_CHARACTERS; ++i) {
            design.bind_object_alt(&cell_anchors[i], FIRST_ROSTER_ANCHOR + i);
            cell_anchors[i]->enabled = true;
        }
        design.bind_object_alt(&cell_anchors[LIMITED_ROSTER_CHARACTERS], BACK_ANCHOR);
        cell_anchors[LIMITED_ROSTER_CHARACTERS]->enabled = true;

        CInputManager *input = g_active_menu_input;
        if (input != 0)
            roster_cursors[COLUMN_CURSOR].input_counter = &input->hold.horizontal;
        else
            roster_cursors[COLUMN_CURSOR].input_counter = 0;
        roster_cursors[COLUMN_CURSOR].selection = 0;
        roster_cursors[COLUMN_CURSOR].window_start = 0;
        roster_cursors[COLUMN_CURSOR].item_count = ROSTER_COLUMNS;
        roster_cursors[COLUMN_CURSOR].page_size = 0;

        if (input != 0)
            roster_cursors[ROW_CURSOR].input_counter = &input->hold.vertical;
        else
            roster_cursors[ROW_CURSOR].input_counter = 0;
        roster_cursors[ROW_CURSOR].selection = 0;
        roster_cursors[ROW_CURSOR].window_start = 0;
        roster_cursors[ROW_CURSOR].item_count = LIMITED_ROSTER_BACK_ROW + 1;
        roster_cursors[ROW_CURSOR].page_size = 0;
        back_row = LIMITED_ROSTER_BACK_ROW;
    }

    cell_anchors[0]->enabled = true;
    guide.load(12);
    guide.visible = true;
    character_id = 0;
    refresh_character_preview();
}

} // namespace th105
