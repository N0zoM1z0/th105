#pragma once

#include <deque>
#include "battle/BattleState.hpp"

class CSpriteEx;

namespace th105 {

// Entry in the event state background-render deque.
struct SkyLayer {
    unsigned char alpha;
    CSpriteEx *sprite;
};
typedef char SkyLayer_size_must_be_8[sizeof(SkyLayer) == 8 ? 1 : -1];

struct WeatherScenery;

} // namespace th105
