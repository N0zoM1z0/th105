#include "RosterObjectPools.hpp"
#include "TObjectManagerBase.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/effects/SystemEffectObject.hpp"


template <typename ObjectType>
CHandleManagerEx<ObjectType>::CHandleManagerEx()
    : slots_04(), generations(), free_slots(), lock_34()
{
    generation_counter = 0;
}


template <typename ObjectType>
CHandleManagerEx<ObjectType>::~CHandleManagerEx()
{
    for (unsigned index = 0; index < slots_04.size(); ++index) {
        ObjectType *object = slots_04[index];
        if (object != 0)
            delete object;
    }
}


namespace {

struct CHandleManagerObjectHandle32 {
    unsigned short slot;
    unsigned short generation;
};

} // namespace


template <typename ObjectType>
void CHandleManagerEx<ObjectType>::release_handle(unsigned handle_token)
{
    lock_34.enter();
    const unsigned index =
        reinterpret_cast<CHandleManagerObjectHandle32 *>(&handle_token)->slot;
    if (generations[index] ==
        reinterpret_cast<CHandleManagerObjectHandle32 *>(
            &handle_token)->generation) {
        generations[index] = 0;
        slots_04.at(index)->~ObjectType();
        handle_token = index;
        free_slots.push_back(handle_token);
    }
    lock_34.leave();
}


#define TH105_INSTANTIATE_HANDLE_MANAGER(ObjectType) \
    template CHandleManagerEx<ObjectType>::CHandleManagerEx(); \
    template CHandleManagerEx<ObjectType>::~CHandleManagerEx(); \
    template void CHandleManagerEx<ObjectType>::release_handle(unsigned)

TH105_INSTANTIATE_HANDLE_MANAGER(ReimuObject);
TH105_INSTANTIATE_HANDLE_MANAGER(MarisaObject);
TH105_INSTANTIATE_HANDLE_MANAGER(SakuyaObject);
TH105_INSTANTIATE_HANDLE_MANAGER(AliceObject);
TH105_INSTANTIATE_HANDLE_MANAGER(PatchouliObject);
TH105_INSTANTIATE_HANDLE_MANAGER(YoumuObject);
TH105_INSTANTIATE_HANDLE_MANAGER(RemiliaObject);
TH105_INSTANTIATE_HANDLE_MANAGER(YuyukoObject);
TH105_INSTANTIATE_HANDLE_MANAGER(YukariObject);
TH105_INSTANTIATE_HANDLE_MANAGER(SuikaObject);
TH105_INSTANTIATE_HANDLE_MANAGER(UdongeObject);
TH105_INSTANTIATE_HANDLE_MANAGER(KomachiObject);
TH105_INSTANTIATE_HANDLE_MANAGER(AyaObject);
TH105_INSTANTIATE_HANDLE_MANAGER(IkuObject);
TH105_INSTANTIATE_HANDLE_MANAGER(TenshiObject);
TH105_INSTANTIATE_HANDLE_MANAGER(InfoEffectObject);
TH105_INSTANTIATE_HANDLE_MANAGER(CSelectObject);
TH105_INSTANTIATE_HANDLE_MANAGER(WeatherEffectObject);
TH105_INSTANTIATE_HANDLE_MANAGER(EffectObject);
TH105_INSTANTIATE_HANDLE_MANAGER(SystemEffectObject);

#undef TH105_INSTANTIATE_HANDLE_MANAGER
