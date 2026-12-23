#pragma once

#include "battle/GameMode.hpp"

namespace th105 {

struct FighterLoadRequest {
    unsigned slot;
    MatchSetup::Side *side;
};

} // namespace th105
