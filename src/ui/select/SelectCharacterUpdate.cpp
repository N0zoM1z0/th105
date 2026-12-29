// Character selection.
#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "ui/select/SelectConstructor.hpp"
#include "audio/SystemSounds.hpp"
#include "audio/BgmTransition.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "ui/menu/MenuSceneData.hpp"
#include "ui/menu/ScenarioMatchPreparation.hpp"
#include "characters/CharacterIds.hpp"

namespace th105 {

int CSelect::update_characters()
{
    bool cancelled[2] = {false, false};
    for (int i = 0; i < 2; ++i) {
        if (inputs[i]) {
            if (character_confirmed[i] == 1) {
                if (inputs[i]->hold.buttons[InputButtonB] == 1) {
                    play_system_sound(SystemSoundCancel);
                    character_confirmed[i] = 0;
                }
            } else {
                unsigned char moved = character_cursors[i].update();
                if (moved) {
                    if (bonus_characters_locked) {
                        while ((character_cursors[i].horizontal.selection == 1 ||
                                character_cursors[i].horizontal.selection == 2) &&
                               character_cursors[i].vertical.selection == 3) {
                            character_cursors[i].advance();
                        }
                    }
                    play_system_sound(SystemSoundCursor);
                    signed char selected = character_cursors[i].horizontal.selection +
                                           4 * character_cursors[i].vertical.selection;
                    if (selected >= FULL_ROSTER_SIZE)
                        setup->sides[i].character_key = CharacterRandom;
                    else
                        setup->sides[i].character_key = select_character_grid_ids[selected];
                    bind_character(i, setup->sides[i].character_key);
                } else if (inputs[i]->hold.buttons[InputButtonA] == 1) {
                    play_system_sound(SystemSoundConfirm);
                    setup->sides[i].palette = inputs[i]->hold.buttons[InputButtonD] > 0u;
                    character_confirmed[i] = 1;
                } else if (inputs[i]->hold.buttons[InputButtonB] == 1) {
                    play_system_sound(SystemSoundCancel);
                    cancelled[i] = true;
                }
            }
        }
    }
    if (get_game_mode() == GAME_MODE_STORY) {
        if (character_confirmed[0] == 1) {
            prepare_scenario_match(0);
            fade_bgm(1000, 0);
            return SceneLoading;
        }
        if (cancelled[0])
            return SceneTitle;
    } else if (get_game_mode() == GAME_MODE_ARCADE) {
        if (character_confirmed[0] == 1) {
            if (setup->sides[0].character_key == CharacterRandom) {
                if (bonus_characters_locked)
                    setup->sides[0].character_key = selector_random_roll(BASE_ROSTER_SIZE);
                else
                    setup->sides[0].character_key = selector_random_roll(FULL_ROSTER_SIZE);
                setup->character_was_random[0] = 1;
            } else {
                setup->character_was_random[0] = 0;
            }
            prepare_match_by_mode(0);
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
