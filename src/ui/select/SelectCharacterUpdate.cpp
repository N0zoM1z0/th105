// Complete native character-selection policy; canonical exact 619/619.
#include "ui/select/SelectConstructor.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>

namespace th105 {
int __cdecl selector_random_roll(int count);
void __cdecl prepare_scenario_match(int player);
void __cdecl fade_bgm(int duration, int target);
extern "C" const int select_character_ids_61c8[];

struct SelectCursor2D {
    MenuCursorState horizontal;
    MenuCursorState vertical;

    unsigned char update()
    {
        return static_cast<unsigned char>(
            horizontal.update() | (vertical.update() << 1));
    }

    void advance()
    {
        horizontal.update();
        vertical.update();
    }
};

typedef char SelectCursor2DSize[
    sizeof(SelectCursor2D) == sizeof(MenuCursorState[2]) ? 1 : -1];

int CSelect::update_characters()
{
    bool cancelled[2] = {false, false};
    for (int i = 0; i < 2; ++i) {
        if (inputs[i]) {
            if (fields_7f8[i] == 1) {
                if (inputs[i]->hold.buttons[1] == 1) {
                    dispatch_indexed_event(41);
                    fields_7f8[i] = 0;
                }
            } else {
                unsigned char moved =
                    reinterpret_cast<SelectCursor2D &>(character_cursors[i]).update();
                if (moved) {
                    if (locked) {
                        while ((reinterpret_cast<SelectCursor2D &>(character_cursors[i]).horizontal.selection == 1 ||
                                reinterpret_cast<SelectCursor2D &>(character_cursors[i]).horizontal.selection == 2) &&
                               reinterpret_cast<SelectCursor2D &>(character_cursors[i]).vertical.selection == 3) {
                            reinterpret_cast<SelectCursor2D &>(character_cursors[i]).advance();
                        }
                    }
                    dispatch_indexed_event(39);
                    signed char selected = static_cast<signed char>(
                        reinterpret_cast<SelectCursor2D &>(character_cursors[i]).horizontal.selection +
                        4 * reinterpret_cast<SelectCursor2D &>(character_cursors[i]).vertical.selection);
                    if (selected >= 15)
                        setup->sides[i].character_key_00 = 15;
                    else
                        setup->sides[i].character_key_00 = select_character_ids_61c8[selected];
                    bind_character(i, setup->sides[i].character_key_00);
                } else if (inputs[i]->hold.buttons[0] == 1) {
                    dispatch_indexed_event(40);
                    setup->sides[i].palette =
                        static_cast<unsigned>(inputs[i]->hold.buttons[3]) > 0u;
                    fields_7f8[i] = 1;
                } else if (inputs[i]->hold.buttons[1] == 1) {
                    dispatch_indexed_event(41);
                    cancelled[i] = true;
                }
            }
        }
    }
    if (static_cast<int>(get_game_mode()) == GAME_MODE_STORY) {
        if (fields_7f8[0] == 1) {
            prepare_scenario_match(0);
            fade_bgm(1000, 0);
            return 6;
        }
        if (cancelled[0])
            return 2;
    } else if (get_game_mode() == GAME_MODE_ARCADE) {
        if (fields_7f8[0] == 1) {
            if (setup->sides[0].character_key_00 == 15) {
                if (locked)
                    setup->sides[0].character_key_00 = selector_random_roll(13);
                else
                    setup->sides[0].character_key_00 = selector_random_roll(15);
                setup->random[0] = 1;
            } else {
                setup->random[0] = 0;
            }
            prepare_match_runtime_by_mode(0);
            fade_bgm(1000, 0);
            return 6;
        }
        if (cancelled[0])
            return 2;
    } else {
        if (fields_7f8[0] == 1 && fields_7f8[1] == 1) {
            selection_page = SELECT_STAGE;
            return 3;
        }
        if (cancelled[0] || (cancelled[1] && inputs[0] != inputs[1]))
            return 2;
    }
    return 3;
}
} // namespace th105
