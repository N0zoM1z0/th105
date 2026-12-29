#include "characters/RosterObjectPools.hpp"
#include "characters/TrackedObjectList.hpp"

template SakuyaObject *TObjectManagerBase<SakuyaObject, CharacterObject>::acquire_and_link_object();
template void TObjectManagerBase<SakuyaObject, CharacterObject>::preallocate_object_pool(unsigned);
