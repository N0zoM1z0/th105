#include "input/InputButtonIndex.hpp"
#include "PlayerSlotRecord.hpp"
#include <string.h>
#include "characters/CharacterIds.hpp"

extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

extern "C" const char profile_name_empty[];

namespace th105 {

void PlayerSlotRecord::initialize_defaults()
{
    profile_filename.assign(profile_name_empty, 0u);
    display_name.assign(profile_name_empty, 0u);

    memset(&primary, 0, sizeof(primary));
    primary.source_id = InputSourceKeyboard;

    primary.up = 200;
    primary.down = 208;
    primary.left = 203;
    primary.right = 205;
    primary.buttons[InputButtonA] = 44;
    primary.buttons[InputButtonB] = 45;
    primary.buttons[InputButtonC] = 46;
    primary.buttons[InputButtonD] = 30;
    primary.buttons[InputButtonAB] = 31;
    primary.buttons[InputButtonBC] = 32;
    primary.buttons[InputButtonStart] = 16;

    memset(&secondary, 0, sizeof(secondary));
    std::deque<short> *decks = saved_decks;
    secondary.source_id = 0;
    secondary.buttons[InputButtonA] = 0;
    secondary.buttons[InputButtonB] = 1;
    secondary.buttons[InputButtonC] = 2;
    secondary.buttons[InputButtonD] = 3;
    secondary.buttons[InputButtonAB] = 4;
    secondary.buttons[InputButtonBC] = 5;
    secondary.buttons[InputButtonStart] = 6;

    input_link.direct_combo_buttons = 0;
    requested_input_source = static_cast<unsigned char>(InputSourceKeyboard);

    for (int i = 0; i < SAVED_DECK_SLOTS; ++i)
        decks[i].clear();
    // Only the fifteen roster slots have stock decks.
    for (int character = 0; character < CharacterCount; ++character)
        load_default_deck(&decks[character], character);
}


}
