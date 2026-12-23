#pragma once

#include <map>
#include "battle/effects/EventEffectRecordLookup.hpp"

namespace th105 {
typedef std::map<int, int> EventEffectRecordMap;
extern EventEffectRecordMap g_bootstrap_effect_frames;

} // namespace th105
