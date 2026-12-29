#pragma once

#include <map>
#include <string>
#include "battle/fighter/CharacterStageBgmLookup.hpp"
#include "battle/scenario/ScenarioEventNameResolver.hpp"

namespace th105 {
typedef std::map<int, std::string> CharacterNameMap;
extern "C" CharacterNameMap g_scenario_event_name_map;

typedef std::map<int, unsigned char> CharacterByteMap;
extern CharacterByteMap g_character_stages;
extern CharacterByteMap g_character_bgms;

} // namespace th105
