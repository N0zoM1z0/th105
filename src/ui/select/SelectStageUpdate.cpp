#include "input/InputButtonIndex.hpp"
#include "characters/CharacterIds.hpp"
#include "engine/SceneIds.hpp"
#include "ui/select/SelectConstructor.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "audio/BgmTransition.hpp"
#include "ui/menu/MenuCursor.hpp"
#include <vector>
#include <stddef.h>

namespace th105 {
int __cdecl selector_random_roll(int count);

int CSelect::update_stage()
{
    stage_input.update_player_input_counters_from_raw();
    if (alternate_bgm_ids[stage_cursor.selection] >= 0) {
        stage_controls[ALTERNATE_BGM_CONTROL]->enabled = true;
        if (bgm_cursor.update())
            dispatch_indexed_event(SystemSoundCursor);
    } else {
        stage_controls[ALTERNATE_BGM_CONTROL]->enabled = false;
    }
    if (stage_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
        bgm_cursor.selection = 0;
        stage_scroll_ticks = 10;
        if (stage_input.hold.vertical > 0) {
            stage_row_offset = static_cast<float>(stage_row_offset + 1.0);
            stage_scroll_start_offset = stage_row_offset;
        } else {
            stage_row_offset = static_cast<float>(stage_row_offset - 1.0);
            stage_scroll_start_offset = stage_row_offset;
        }
        return SceneSelect;
    }
    if (stage_input.hold.buttons[InputButtonA] == 1) {
        if (stage_cursor.selection != RANDOM_STAGE_ROW)
            setup->stage_was_random = 0;
        else
            setup->stage_was_random = 1;
        for (int side = 0; side < 2; ++side) {
            if (setup->sides[side].character_key == RANDOM_CHARACTER_ID) {
                if (bonus_characters_locked)
                    setup->sides[side].character_key = selector_random_roll(BASE_ROSTER_SIZE);
                else
                    setup->sides[side].character_key = selector_random_roll(FULL_ROSTER_SIZE);
                setup->character_was_random[side] = 1;
            } else {
                setup->character_was_random[side] = 0;
            }
        }
        if (stage_cursor.selection != RANDOM_STAGE_ROW) {
            setup->stage = static_cast<signed char>(stage_ids[stage_cursor.selection]);
            if (bgm_cursor.selection)
                setup->bgm_id = static_cast<signed char>(alternate_bgm_ids[stage_cursor.selection]);
            else
                setup->bgm_id = static_cast<signed char>(default_bgm_ids[stage_cursor.selection]);
        } else {
            unsigned index = selector_random_roll(stage_choice_count - 1) + 1;
            setup->stage = static_cast<signed char>(stage_ids[index]);
            setup->bgm_id = static_cast<signed char>(default_bgm_ids[index]);
            if (alternate_bgm_ids[index] >= 0 && selector_random_roll(2))
                setup->bgm_id = static_cast<signed char>(alternate_bgm_ids[index]);
        }
        if (setup->sides[0].character_key == CharacterRemilia ||
            setup->sides[1].character_key == CharacterRemilia) {
            if (setup->stage != 14 && setup->stage != 16) {
                if (selector_random_roll(2))
                    setup->stage = 14;
                else
                    setup->stage = 16;
            }
        }
        dispatch_indexed_event(SystemSoundConfirm);
        prepare_match_runtime_by_mode(0);
        fade_bgm(1000, 0);
        return SceneLoading;
    }
    if (stage_input.hold.buttons[InputButtonB] == 1) {
        dispatch_indexed_event(SystemSoundCancel);
        selection_page = SELECT_CHARACTERS;
        character_confirmed[1] = 0;
        character_confirmed[0] = 0;
    }
    return SceneSelect;
}
} // namespace th105
