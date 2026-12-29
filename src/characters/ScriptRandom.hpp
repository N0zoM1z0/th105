#pragma once
#include "battle/collision/OutcomeRandom.hpp"

// A battle random number in [0, bound), as the unsigned or float value the
// action scripts use.
#define RANDOM_BELOW(bound) static_cast<unsigned>(selector_random_roll(bound))
#define RANDOM_FLOAT(bound) static_cast<float>(RANDOM_BELOW(bound))
