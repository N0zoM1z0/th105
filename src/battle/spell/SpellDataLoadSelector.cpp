#include "SpellData.hpp"

namespace th105 {

bool SpellDeck::load_spell_data(int character_key, signed char story_mode,
                                unsigned char alternate_loader)
{
    if (alternate_loader != 0) {
        if (!load_character_card_resources(character_key, story_mode, 1)) {
            return false;
        }
    } else if (!load_spell_csv(character_key, story_mode, &starting_card_ids)) {
        return false;
    }
    finalize_loaded_spell_data();
    return true;
}

} // namespace th105
