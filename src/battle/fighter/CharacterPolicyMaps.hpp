#pragma once

#include <map>
#include <string>
#include "battle/fighter/CharacterStageBgmLookup.hpp"
#include "battle/scenario/ScenarioEventNameResolver.hpp"

namespace th105 {
typedef std::map<int, std::string> CharacterNameMap;
extern "C" CharacterNameMap g_scenario_event_name_map;

typedef std::map<int, unsigned char> CharacterPolicyMap;
extern CharacterPolicyMap g_bootstrap_stages;
extern CharacterPolicyMap g_bootstrap_bgms;

} // namespace th105
