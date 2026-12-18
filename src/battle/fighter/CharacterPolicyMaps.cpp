#include "CharacterPolicyMaps.hpp"
#include "battle/effects/EventEffectRecords.hpp"

namespace th105 {

extern "C" {
CharacterNameMap g_scenario_event_name_map;
}
CharacterPolicyMap g_bootstrap_stages;
CharacterPolicyMap g_bootstrap_bgms;
EventEffectRecordMap g_bootstrap_effect_frames;

} // namespace th105
