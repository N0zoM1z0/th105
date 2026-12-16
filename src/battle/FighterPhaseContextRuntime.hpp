#pragma once

#include "GameMode.hpp"

namespace th105 {

struct FighterPhaseInitRequest {
    unsigned slot;
    MatchSetup::Side *side;
};

} // namespace th105
