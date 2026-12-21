#include "ui/select/SelectConstructor.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/UiPrimitives.hpp"
#include <vector>
#include <stddef.h>

namespace th105 {
int __cdecl selector_random_roll(int count);
void __cdecl fade_bgm(int duration, int target);

int CSelect::update_stage()
{
    stage_input.update_player_input_counters_from_raw();
    if (alternate_bgm_ids[stage_cursor.selection] >= 0) {
        stage_controls[ALTERNATE_BGM_CONTROL]->enabled = true;
        if (bgm_cursor.update())
            dispatch_indexed_event(39);
    } else {
        stage_controls[ALTERNATE_BGM_CONTROL]->enabled = false;
    }
    if (stage_cursor.update()) {
        dispatch_indexed_event(39);
        bgm_cursor.selection = 0;
        stage_scroll_ticks = 10;
        if (stage_input.hold.vertical > 0) {
            stage_row_offset = static_cast<float>(stage_row_offset + 1.0);
            stage_scroll_start_offset = stage_row_offset;
        } else {
            stage_row_offset = static_cast<float>(stage_row_offset - 1.0);
            stage_scroll_start_offset = stage_row_offset;
        }
        return 3;
    }
    if (stage_input.hold.buttons[0] == 1) {
        if (stage_cursor.selection)
            setup->random[2] = 0;
        else
            setup->random[2] = 1;
        for (int i = 0; i < 2; ++i) {
            if (setup->sides[i].character_key_00 == 15) {
                if (bonus_characters_locked)
                    setup->sides[i].character_key_00 = selector_random_roll(13);
                else
                    setup->sides[i].character_key_00 = selector_random_roll(15);
                setup->random[i] = 1;
            } else {
                setup->random[i] = 0;
            }
        }
        if (stage_cursor.selection) {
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
        if (setup->sides[0].character_key_00 == 6 || setup->sides[1].character_key_00 == 6) {
            if (setup->stage != 14 && setup->stage != 16) {
                if (selector_random_roll(2))
                    setup->stage = 14;
                else
                    setup->stage = 16;
            }
        }
        dispatch_indexed_event(40);
        prepare_match_runtime_by_mode(0);
        fade_bgm(1000, 0);
        return 6;
    }
    if (stage_input.hold.buttons[1] == 1) {
        dispatch_indexed_event(41);
        selection_page = SELECT_CHARACTERS;
        character_confirmed[1] = 0;
        character_confirmed[0] = 0;
    }
    return 3;
}
} // namespace th105
