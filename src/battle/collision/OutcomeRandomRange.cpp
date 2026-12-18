#include "battle/animation/AttackObject.hpp"

namespace th105 {
int __cdecl selector_random_roll(int limit);
}

int AnimationObjectBase::selector_random_range(int lower, int upper)
{
    return lower + th105::selector_random_roll(upper - lower);
}
