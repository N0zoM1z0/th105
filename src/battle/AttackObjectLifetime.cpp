#include "AttackObject.hpp"

AttackObject::~AttackObject() throw()
{
    if (attack_state.frame_03c != 0)
        delete static_cast<unsigned char *>(attack_state.frame_03c);
}
