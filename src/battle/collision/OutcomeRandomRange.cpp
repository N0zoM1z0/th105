#include "battle/animation/AttackObject.hpp"
#include "battle/collision/OutcomeRandom.hpp"

int AnimationObjectBase::selector_random_range(int lower, int upper)
{
    return lower + th105::selector_random_roll(upper - lower);
}
