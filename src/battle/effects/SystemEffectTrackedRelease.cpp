#include "battle/effects/SystemEffectManager.hpp"
#include "characters/TrackedObjectRelease.hpp"

template void
TObjectManagerBase<SystemEffectObject, SystemEffectObjectBase>::release_all_tracked_objects();
