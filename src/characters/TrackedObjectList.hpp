#pragma once

#include "TObjectManagerBase.hpp"
#include "TrackedObjectRelease.hpp"

namespace th105 {

template <typename ObjectType>
static ObjectType *acquire_for_tracked_object(CHandleManagerEx<ObjectType> *pool)
{
    unsigned handle_token = 0;
    ObjectType *object = pool->acquire(&handle_token);
    object->pool_handle = handle_token;
    return object;
}

template <typename ObjectType, typename BaseObjectType>
static BaseObjectType *acquire_for_tracked_list(CHandleManagerEx<ObjectType> *pool)
{
    return acquire_for_tracked_object(pool);
}

} // namespace th105

template <typename ObjectType, typename BaseObjectType>
ObjectType *TObjectManagerBase<ObjectType, BaseObjectType>::acquire_and_link_object()
{
    ObjectType *object = th105::acquire_for_tracked_object(&handle_pool);
    linked_objects.push_back(object);
    return object;
}

// Fill the pool up to target_count objects, then release them all for reuse.
template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::preallocate_object_pool(
    unsigned target_count)
{
    if (linked_objects.size() < target_count) {
        do {
            linked_objects.push_back(
                th105::acquire_for_tracked_list<ObjectType, BaseObjectType>(
                    &handle_pool));
        } while (linked_objects.size() < target_count);
    }
    release_all_tracked_objects();
}
