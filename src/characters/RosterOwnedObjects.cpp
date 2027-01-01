#include "characters/RosterObjectPools.hpp"
#include "characters/TrackedObjectList.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"

#define TH105_INSTANTIATE_TRACKED_LIST(FighterName)                                      \
    template FighterName##Object *                                                       \
    TObjectManagerBase<FighterName##Object, CharacterObject>::acquire_and_link_object(); \
    template void                                                                        \
    TObjectManagerBase<FighterName##Object, CharacterObject>::preallocate_object_pool(unsigned)

TH105_INSTANTIATE_TRACKED_LIST(Reimu);
TH105_INSTANTIATE_TRACKED_LIST(Marisa);
TH105_INSTANTIATE_TRACKED_LIST(Alice);
TH105_INSTANTIATE_TRACKED_LIST(Patchouli);
TH105_INSTANTIATE_TRACKED_LIST(Youmu);
TH105_INSTANTIATE_TRACKED_LIST(Remilia);
TH105_INSTANTIATE_TRACKED_LIST(Yuyuko);
TH105_INSTANTIATE_TRACKED_LIST(Yukari);
TH105_INSTANTIATE_TRACKED_LIST(Suika);
TH105_INSTANTIATE_TRACKED_LIST(Udonge);
TH105_INSTANTIATE_TRACKED_LIST(Komachi);
TH105_INSTANTIATE_TRACKED_LIST(Aya);
TH105_INSTANTIATE_TRACKED_LIST(Iku);
TH105_INSTANTIATE_TRACKED_LIST(Tenshi);
TH105_INSTANTIATE_TRACKED_LIST(Tomori);

#undef TH105_INSTANTIATE_TRACKED_LIST
