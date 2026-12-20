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
    input_018.update_player_input_counters_from_raw();
    if (extras[stage_cursor.selection] >= 0) {
        slots_2cb8[2]->enabled = true;
        if (variant_cursor.update())
            dispatch_indexed_event(39);
    } else {
        slots_2cb8[2]->enabled = false;
    }
    if (stage_cursor.update()) {
        dispatch_indexed_event(39);
        variant_cursor.selection = 0;
        field_2d7c = 10;
        if (input_018.hold.vertical > 0) {
            field_2d80 = static_cast<float>(field_2d80 + 1.0);
            field_2d84 = field_2d80;
        } else {
            field_2d80 = static_cast<float>(field_2d80 - 1.0);
            field_2d84 = field_2d80;
        }
        return 3;
    }
    if (input_018.hold.buttons[0] == 1) {
        if (stage_cursor.selection)
            setup->random[2] = 0;
        else
            setup->random[2] = 1;
        for (int i = 0; i < 2; ++i) {
            if (setup->sides[i].character_key_00 == 15) {
                if (locked)
                    setup->sides[i].character_key_00 = selector_random_roll(13);
                else
                    setup->sides[i].character_key_00 = selector_random_roll(15);
                setup->random[i] = 1;
            } else {
                setup->random[i] = 0;
            }
        }
        if (stage_cursor.selection) {
            setup->stage = static_cast<signed char>(choices[stage_cursor.selection]);
            if (variant_cursor.selection)
                setup->bgm_id = static_cast<signed char>(extras[stage_cursor.selection]);
            else
                setup->bgm_id = static_cast<signed char>(variants[stage_cursor.selection]);
        } else {
            unsigned index = selector_random_roll(choice_count - 1) + 1;
            setup->stage = static_cast<signed char>(choices[index]);
            setup->bgm_id = static_cast<signed char>(variants[index]);
            if (extras[index] >= 0 && selector_random_roll(2))
                setup->bgm_id = static_cast<signed char>(extras[index]);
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
    if (input_018.hold.buttons[1] == 1) {
        dispatch_indexed_event(41);
        state_008 = 0;
        fields_7f8[1] = 0;
        fields_7f8[0] = 0;
    }
    return 3;
}
} // namespace th105
