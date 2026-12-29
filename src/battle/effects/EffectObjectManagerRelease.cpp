#include "characters/TrackedObjectRelease.hpp"
#include "EffectObjectHierarchy.hpp"

template void TObjectManagerBase<CSelectObject, EffectObjectBase>::release_all_tracked_objects();
template void
TObjectManagerBase<WeatherEffectObject, EffectObjectBase>::release_all_tracked_objects();
template void TObjectManagerBase<EffectObject, EffectObjectBase>::release_all_tracked_objects();
template void TObjectManagerBase<InfoEffectObject, EffectObjectBase>::release_all_tracked_objects();
