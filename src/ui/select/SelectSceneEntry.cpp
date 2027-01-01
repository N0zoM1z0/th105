#include "engine/SceneIds.hpp"
#include "ui/select/SelectConstructor.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "battle/GameMode.hpp"
#include "config/GameConfig.hpp"
#include "audio/BgmPlayback.hpp"
#include "input/InputSelection.hpp"
#include "ui/menu/MenuSceneData.hpp"
#include "ui/scene/Title.hpp"
#include "ui/scene/SceneMenus.hpp"
#include "characters/CharacterIds.hpp"
#include "characters/tomori/TomoriActions.hpp"

namespace th105 {

void CSelect::on_scene_exit(int)
{
    clear_menu_objects();
}

static void bind_cursor(MenuCursorState *cursor, CInputManager *input, int count, bool vertical)
{
    if (input)
        cursor->input_counter = &(vertical ? input->hold.vertical : input->hold.horizontal);
    else
        cursor->input_counter = 0;
    cursor->selection = 0;
    cursor->window_start = 0;
    cursor->item_count = count;
    cursor->page_size = 0;
}

void CSelect::on_scene_enter(int previous_scene)
{
    setup = get_match_setup();
    if (previous_scene != SceneTitle)
        play_bgm(title_bgm_path);
    show_character_panel[0] = 1;
    show_character_panel[1] =
        (get_game_mode() != GAME_MODE_STORY && get_game_mode() != GAME_MODE_ARCADE) ? 1 : 0;
    SelectCursor2D *cursors = character_cursors;
    for (int side = 0; side < 2; ++side) {
        inputs[side] = get_selected_input(side);
        if (inputs[side]) {
            CInputManager *input = inputs[side];
            stage_input.sources.push_back(input);
        }
        CInputManager *bound = inputs[side];
        bind_cursor(&cursors[side].horizontal, bound, 4, false);
        bind_cursor(&cursors[side].vertical, bound, 4, true);
    }
    ::CDesignObjectBase *primary = player_info_anchors[0];
    retry_second_input_binding = true;
    primary->enabled = show_character_panel[0];
    player_info_anchors[1]->enabled =
        show_character_panel[1] &
        (get_game_mode() != GAME_MODE_VS_COM && get_game_mode() != GAME_MODE_PRACTICE);
    bind_cursor(&stage_cursor, &stage_input, stage_choice_count, true);
    bind_cursor(&bgm_cursor, &stage_input, 2, false);
    character_confirmed[0] = 0;
    character_confirmed[1] = 0;
    selection_page = SELECT_CHARACTERS;
    for (int side = 0; side < 2; ++side) {
        if (setup->character_was_random[side]) {
            cursors[side].horizontal.selection = 3;
            cursors[side].vertical.selection = 3;
            setup->sides[side].character_key = CharacterRandom;
        } else {
            for (int cell = 0; cell <= CharacterTomori; ++cell) {
                if (setup->sides[side].character_key == select_character_grid_ids[cell]) {
                    cursors[side].horizontal.selection = cell % 4;
                    cursors[side].vertical.selection = cell / 4;
                    break;
                }
            }
        }
    }
    if (!setup->stage_was_random) {
        for (int i = 0; i < stage_choice_count; ++i) {
            if (stage_ids[i] == setup->stage) {
                stage_cursor.selection = i;
                break;
            }
        }
        if (default_bgm_ids[stage_cursor.selection] != setup->bgm_id &&
            select_alternate_bgm_ids[stage_cursor.selection] >= 0)
            bgm_cursor.selection = 1;
    }
    stage_controls[ALTERNATE_BGM_CONTROL]->enabled = alternate_bgm_ids[stage_cursor.selection] >= 0;
    setup->difficulty = get_game_config()->difficulty;
    bind_character(0, setup->sides[0].character_key);
    bind_character(1, setup->sides[1].character_key);
}
}
