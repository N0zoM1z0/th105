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
    primary.buttons[0] = 44;
    primary.buttons[1] = 45;
    primary.buttons[2] = 46;
    primary.buttons[3] = 30;
    primary.buttons[4] = 31;
    primary.buttons[5] = 32;
    primary.buttons[6] = 16;

    memset(&secondary, 0, sizeof(secondary));
    std::deque<short> *decks = saved_decks;
    secondary.source_id = 0;
    secondary.buttons[0] = 0;
    secondary.buttons[1] = 1;
    secondary.buttons[2] = 2;
    secondary.buttons[3] = 3;
    secondary.buttons[4] = 4;
    secondary.buttons[5] = 5;
    secondary.buttons[6] = 6;

    input_link.direct_combo_buttons = 0;
    requested_input_source = static_cast<unsigned char>(InputSourceKeyboard);

    for (int i = 0; i < SAVED_DECK_SLOTS; ++i)
        decks[i].clear();
    // Only the fifteen roster slots have stock decks.
    for (int character = 0; character < CharacterCount; ++character)
        load_default_deck(&decks[character], character);
}


}
