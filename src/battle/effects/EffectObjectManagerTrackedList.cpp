#include "battle/effects/EffectManager.hpp"
#include "EffectObjectHierarchy.hpp"

namespace {

template <typename ObjectType>
static ObjectType *acquire_effect_for_tracked_object(
    CHandleManagerEx<ObjectType> *pool)
{
    unsigned handle_token = 0;
    ObjectType *object = pool->acquire(&handle_token);
    object->pool_handle = handle_token;
    return object;
}

template <typename ObjectType, typename BaseObjectType>
static BaseObjectType *acquire_effect_for_tracked_list(
    CHandleManagerEx<ObjectType> *pool)
{
    return acquire_effect_for_tracked_object(pool);
}

} // namespace

template <typename ObjectType, typename BaseObjectType>
ObjectType *TObjectManagerBase<ObjectType, BaseObjectType>::acquire_and_link_object()
{
    ObjectType *object = acquire_effect_for_tracked_object(&handle_pool);
    linked_objects.push_back(object);
    return object;
}

template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::preallocate_object_pool(
    unsigned target_count)
{
    if (linked_objects.size() < target_count) {
        do {
            linked_objects.push_back(
                acquire_effect_for_tracked_list<ObjectType, BaseObjectType>(
                    &handle_pool));
        } while (linked_objects.size() < target_count);
    }
    release_all_tracked_objects();
}

#define TH105_INSTANTIATE_TRACKED_LIST(ObjectType) \
    template ObjectType *TObjectManagerBase<ObjectType, EffectObjectBase>::acquire_and_link_object(); \
    template void TObjectManagerBase<ObjectType, EffectObjectBase>::preallocate_object_pool(unsigned)

TH105_INSTANTIATE_TRACKED_LIST(CSelectObject);
TH105_INSTANTIATE_TRACKED_LIST(WeatherEffectObject);
TH105_INSTANTIATE_TRACKED_LIST(EffectObject);
TH105_INSTANTIATE_TRACKED_LIST(InfoEffectObject);

#undef TH105_INSTANTIATE_TRACKED_LIST
