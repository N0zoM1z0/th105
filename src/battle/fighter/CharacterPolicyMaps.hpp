#pragma once

#include <map>
#include <string>

namespace th105 {
typedef std::map<int, std::string> CharacterNameMap;
extern "C" CharacterNameMap g_scenario_event_name_map;
const char *__cdecl character_key_to_name(int character_key);

typedef std::map<int, unsigned char> CharacterPolicyMap;
extern CharacterPolicyMap g_bootstrap_stages;
extern CharacterPolicyMap g_bootstrap_bgms;

unsigned char __cdecl get_stage_for_character(int character_key);
unsigned char __cdecl get_bgm_for_character(int character_key);
} // namespace th105
