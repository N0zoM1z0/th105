#include "battle/effects/EffectManager.hpp"
#include "EffectObjectHierarchy.hpp"
#include "characters/TrackedObjectList.hpp"

#define TH105_INSTANTIATE_TRACKED_LIST(ObjectType)                                           \
    template ObjectType *                                                                    \
    TObjectManagerBase<ObjectType, EffectObjectBase>::acquire_and_link_object();             \
    template void TObjectManagerBase<ObjectType, EffectObjectBase>::preallocate_object_pool( \
        unsigned)

TH105_INSTANTIATE_TRACKED_LIST(CSelectObject);
TH105_INSTANTIATE_TRACKED_LIST(WeatherEffectObject);
TH105_INSTANTIATE_TRACKED_LIST(EffectObject);
TH105_INSTANTIATE_TRACKED_LIST(InfoEffectObject);

#undef TH105_INSTANTIATE_TRACKED_LIST
