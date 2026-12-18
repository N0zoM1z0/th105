#include "AttackObject.hpp"

AttackObject::~AttackObject() throw()
{
    if (attack_state.bounds != 0)
        delete attack_state.bounds;
}
