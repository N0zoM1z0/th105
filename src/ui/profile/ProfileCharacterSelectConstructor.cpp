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
    : texture(0),
      field_a4(0)
{
    typedef char CSprite_size[
        sizeof(CSprite) == 0x94 ? 1 : -1];
    typedef char CProfileCharacterSelect_size[
        sizeof(CProfileCharacterSelect) == 0x288 ? 1 : -1];
    typedef char CProfileCharacterSelect_stand[
        offsetof(CProfileCharacterSelect, stand) == 0x08 ? 1 : -1];
    typedef char CProfileCharacterSelect_portrait[
        offsetof(CProfileCharacterSelect, portrait) == 0xa8 ? 1 : -1];
    typedef char CProfileCharacterSelect_design[
        offsetof(CProfileCharacterSelect, design) == 0x13c ? 1 : -1];
    typedef char CProfileCharacterSelect_guide[
        offsetof(CProfileCharacterSelect, guide) == 0x1dc ? 1 : -1];
    typedef char CProfileCharacterSelect_column[
        offsetof(CProfileCharacterSelect, column) == 0x1b4 ? 1 : -1];
    typedef char CProfileCharacterSelect_row[
        offsetof(CProfileCharacterSelect, row_1c8) == 0x1c8 ? 1 : -1];

    edited_profile = player;
    design.load(profile_character_select_design_path);

    if (get_score_data()->story_progress_flags != 0) {
        for (int i = 0; i < 16; ++i) {
            design.bind_object_alt(&items[i], 100 + i);
            items[i]->enabled = true;
        }

        CInputManager *input = g_active_menu_input;
        if (input != 0)
            column.input_counter = &input->hold.horizontal;
        else
            column.input_counter = 0;
        column.selection = 0;
        column.window_start = 0;
        column.item_count = 2;
        column.page_size = 0;

        if (input != 0)
            row_1c8.input_counter = &input->hold.vertical;
        else
            row_1c8.input_counter = 0;
        row_1c8.selection = 0;
        row_1c8.window_start = 0;
        row_1c8.item_count = 9;
        row_1c8.page_size = 0;
        item_count = 8;
    } else {
        for (int i = 0; i < 13; ++i) {
            design.bind_object_alt(&items[i], 100 + i);
            items[i]->enabled = true;
        }
        design.bind_object_alt(&items[13], 115);
        items[13]->enabled = true;

        CInputManager *input = g_active_menu_input;
        if (input != 0)
            column.input_counter = &input->hold.horizontal;
        else
            column.input_counter = 0;
        column.selection = 0;
        column.window_start = 0;
        column.item_count = 2;
        column.page_size = 0;

        if (input != 0)
            row_1c8.input_counter = &input->hold.vertical;
        else
            row_1c8.input_counter = 0;
        row_1c8.selection = 0;
        row_1c8.window_start = 0;
        row_1c8.item_count = 8;
        row_1c8.page_size = 0;
        item_count = 7;
    }

    items[0]->enabled = true;
    guide.load(12);
    guide.visible = true;
    character = 0;
    refresh_character_preview();
}

} // namespace th105
