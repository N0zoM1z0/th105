#include "CharacterStageBgmMaps.hpp"
#include "battle/fighter/CharacterStageBgmLookup.hpp"

namespace th105 {
unsigned char __cdecl get_stage_for_character(int character_key)
{
    return g_character_stages.find(character_key)->second;
}

unsigned char __cdecl get_bgm_for_character(int character_key)
{
    return g_character_bgms.find(character_key)->second;
}
} // namespace th105
