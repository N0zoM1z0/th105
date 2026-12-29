#include "characters/RosterFighters.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/CharacterObjectSpawn.hpp"

template CharacterObject *
CharacterObjectManager<Sakuya, SakuyaObject>::spawn_object(CharacterObject *, th105::Character *,
                                                           int, float, float, signed char,
                                                           unsigned char, const float *, int);
