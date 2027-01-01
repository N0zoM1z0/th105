#include "characters/RosterObjectPools.hpp"
#include "characters/ObjectPoolAcquire.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"

// The fifteen fighters' object pools.
template ReimuObject *CHandleManagerEx<ReimuObject>::acquire(unsigned *);
template MarisaObject *CHandleManagerEx<MarisaObject>::acquire(unsigned *);
template SakuyaObject *CHandleManagerEx<SakuyaObject>::acquire(unsigned *);
template AliceObject *CHandleManagerEx<AliceObject>::acquire(unsigned *);
template PatchouliObject *CHandleManagerEx<PatchouliObject>::acquire(unsigned *);
template YoumuObject *CHandleManagerEx<YoumuObject>::acquire(unsigned *);
template RemiliaObject *CHandleManagerEx<RemiliaObject>::acquire(unsigned *);
template YuyukoObject *CHandleManagerEx<YuyukoObject>::acquire(unsigned *);
template YukariObject *CHandleManagerEx<YukariObject>::acquire(unsigned *);
template SuikaObject *CHandleManagerEx<SuikaObject>::acquire(unsigned *);
template UdongeObject *CHandleManagerEx<UdongeObject>::acquire(unsigned *);
template KomachiObject *CHandleManagerEx<KomachiObject>::acquire(unsigned *);
template AyaObject *CHandleManagerEx<AyaObject>::acquire(unsigned *);
template IkuObject *CHandleManagerEx<IkuObject>::acquire(unsigned *);
template TenshiObject *CHandleManagerEx<TenshiObject>::acquire(unsigned *);
template TomoriObject *CHandleManagerEx<TomoriObject>::acquire(unsigned *);
