#include <windows.h>
#include "battle/spell/SpellData.hpp"
#include "battle/scenario/ScenarioEventNameResolver.hpp"

namespace th105 {

unsigned char SpellCardResources::load_character_card_resources(int character_key,
                                                                signed char story_mode,
                                                                unsigned char load_textures)
{
    char path[260];
    clear_spell_entries();
    if (story_mode) {
        wsprintfA(path, "data/csv/%s/storySpell.csv", character_key_to_name(character_key));
    } else {
        wsprintfA(path, "data/csv/%s/spellcard.csv", character_key_to_name(character_key));
    }
    if (load_textures) {
        parse_spell_csv_and_build_card_resources(character_key_to_name(character_key), path,
                                                 &owned_textures, &local_records);
    } else {
        parse_spell_csv_and_build_card_resources(character_key_to_name(character_key), path, 0,
                                                 &local_records);
    }
    return 1;
}

} // namespace th105
