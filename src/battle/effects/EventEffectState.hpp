#pragma once

#include <deque>
#include "battle/BattleState.hpp"

class CSpriteEx;

namespace th105 {

// Entry in the event state background-render deque.
struct BackgroundRenderEntry {
    unsigned char alpha;
    CSpriteEx *sprite;
};
typedef char BackgroundRenderEntry_size_must_be_8[sizeof(BackgroundRenderEntry) == 8 ? 1 : -1];

struct EventEffectStateData;

} // namespace th105
