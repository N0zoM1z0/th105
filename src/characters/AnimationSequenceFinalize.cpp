#include "battle/animation/AttackObject.hpp"

void AttackObject::set_action(short action)
{
    AnimationObject::set_action(action);
    finalize_action();
}

void AttackObject::set_action_sequence(short action, int sequence)
{
    AnimationObject::set_action_sequence(action, sequence);
    finalize_action();
}
