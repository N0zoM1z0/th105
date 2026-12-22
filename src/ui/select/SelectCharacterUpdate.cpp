// Complete native character-selection policy; canonical exact 619/619.
#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "ui/select/SelectConstructor.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "audio/BgmTransition.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>

namespace th105 {
int __cdecl selector_random_roll(int count);
void __cdecl prepare_scenario_match(int player);
extern "C" const int select_character_grid_ids[];

int CSelect::update_characters()
{
    bool cancelled[2] = {false, false};
    for (int i = 0; i < 2; ++i) {
        if (inputs[i]) {
            if (character_confirmed[i] == 1) {
                if (inputs[i]->hold.buttons[InputButtonB] == 1) {
                    dispatch_indexed_event(SystemSoundCancel);
                    character_confirmed[i] = 0;
                }
            } else {
                unsigned char moved =
                    character_cursors[i].update();
                if (moved) {
                    if (bonus_characters_locked) {
                        while ((character_cursors[i].horizontal.selection == 1 ||
                                character_cursors[i].horizontal.selection == 2) &&
                               character_cursors[i].vertical.selection == 3) {
                            character_cursors[i].advance();
                        }
                    }
                    dispatch_indexed_event(SystemSoundCursor);
                    signed char selected = static_cast<signed char>(
                        character_cursors[i].horizontal.selection +
                        4 * character_cursors[i].vertical.selection);
                    if (selected >= FULL_ROSTER_SIZE)
                        setup->sides[i].character_key = RANDOM_CHARACTER_ID;
                    else
                        setup->sides[i].character_key = select_character_grid_ids[selected];
                    bind_character(i, setup->sides[i].character_key);
                } else if (inputs[i]->hold.buttons[InputButtonA] == 1) {
                    dispatch_indexed_event(SystemSoundConfirm);
                    setup->sides[i].palette =
                        static_cast<unsigned>(inputs[i]->hold.buttons[InputButtonD]) > 0u;
                    character_confirmed[i] = 1;
                } else if (inputs[i]->hold.buttons[InputButtonB] == 1) {
                    dispatch_indexed_event(SystemSoundCancel);
                    cancelled[i] = true;
                }
            }
        }
    }
    if (static_cast<int>(get_game_mode()) == GAME_MODE_STORY) {
        if (character_confirmed[0] == 1) {
            prepare_scenario_match(0);
            fade_bgm(1000, 0);
            return SceneLoading;
        }
        if (cancelled[0])
            return SceneTitle;
    } else if (get_game_mode() == GAME_MODE_ARCADE) {
        if (character_confirmed[0] == 1) {
            if (setup->sides[0].character_key == RANDOM_CHARACTER_ID) {
                if (bonus_characters_locked)
                    setup->sides[0].character_key = selector_random_roll(BASE_ROSTER_SIZE);
                else
                    setup->sides[0].character_key = selector_random_roll(FULL_ROSTER_SIZE);
                setup->character_was_random[0] = 1;
            } else {
                setup->character_was_random[0] = 0;
            }
            prepare_match_runtime_by_mode(0);
            fade_bgm(1000, 0);
            return SceneLoading;
        }
        if (cancelled[0])
            return SceneTitle;
    } else {
        if (character_confirmed[0] == 1 && character_confirmed[1] == 1) {
            selection_page = SELECT_STAGE;
            return SceneSelect;
        }
        if (cancelled[0] || (cancelled[1] && inputs[0] != inputs[1]))
            return SceneTitle;
    }
    return SceneSelect;
}
} // namespace th105
