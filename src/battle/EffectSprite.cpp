#include "AttackObject.hpp"
#include "Collision.hpp"

AnimationObjectBase::AnimationObjectBase()
{
    reinterpret_cast<th105::FighterActionScratch *>(&sprite_state)
        ->reset_fighter_action_scratch();
}
