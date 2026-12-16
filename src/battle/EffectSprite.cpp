#include "AttackObject.hpp"
#include "Collision.hpp"

AnimationObjectBase::AnimationObjectBase()
{
    reinterpret_cast<th105::FighterActionScratch *>(&effect_000)
        ->reset_fighter_action_scratch();
}
