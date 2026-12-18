#include "SpellData.hpp"

namespace th105 {

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *destination,
    const char *format,
    ...);
const char *__cdecl character_key_to_name(int character_key);

unsigned char SpellDataOwner::load_spell_csv_via_325b0(
    int character_key,
    signed char story_mode,
    std::deque<short> *selected_spell_ids)
{
    char path[260];
    clear_spell_entries();
    if (story_mode) {
        wsprintfA(
            path,
            "data/csv/%s/storySpell.csv",
            character_key_to_name(character_key));
    } else {
        wsprintfA(
            path,
            "data/csv/%s/spellcard.csv",
            character_key_to_name(character_key));
    }
    parse_spell_csv_via_325b0(
        character_key_to_name(character_key),
        path,
        reinterpret_cast<DwordDeque4 *>(&handles),
        reinterpret_cast<SpellTree *>(&tree),
        selected_spell_ids);
    return 1;
}

} // namespace th105

#ifndef TH105_SPELL_CARD_CSV_LOAD_ELSEWHERE
#include "battle/spell/SpellCardCsvLoad.cpp"
#endif
