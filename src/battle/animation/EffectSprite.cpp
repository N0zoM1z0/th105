#include "AttackObject.hpp"
#include "battle/collision/Collision.hpp"

AnimationObjectBase::AnimationObjectBase()
{
    reinterpret_cast<th105::FighterActionScratch *>(this)
        ->reset_fighter_action_scratch();
}
