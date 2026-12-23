#include "SpellData.hpp"

namespace th105 {

unsigned char SpellDeck::load_spell_data(int character_key, signed char story_mode,
                                         unsigned char alternate_loader)
{
    if (alternate_loader != 0) {
        if (load_character_card_resources(character_key, story_mode, 1) == 0) {
            return 0;
        }
    } else if (load_spell_csv(character_key, story_mode, &starting_card_ids) == 0) {
        return 0;
    }
    finalize_loaded_spell_data();
    return 1;
}

} // namespace th105
