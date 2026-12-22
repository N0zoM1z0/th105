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

template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::update_and_prune(
    void (BaseObjectType::*method)())
{
    typedef std::list<BaseObjectType *> ObjectList;

    for (ObjectList::iterator it = linked_objects.begin();
         it != linked_objects.end();) {
        ((*it)->*method)();
        if ((*it)->active != 0) {
            ++it;
        } else {
            const unsigned &token = (*it)->pool_handle;
            handle_pool.release_handle(token);
            it = linked_objects.erase(it);
        }
    }
}


template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::invoke_each(
    void (BaseObjectType::*method)(signed char), signed char value)
{
    typedef std::list<BaseObjectType *> ObjectList;

    for (ObjectList::iterator it = linked_objects.begin();
         it != linked_objects.end(); ++it)
        ((*it)->*method)(value);
}


template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::invoke_each(
    void (BaseObjectType::*method)(::AnimationObject *), ::AnimationObject *value)
{
    typedef std::list<BaseObjectType *> ObjectList;

    for (ObjectList::iterator it = linked_objects.begin();
         it != linked_objects.end(); ++it)
        ((*it)->*method)(value);
}


template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::invoke_each(
    void (BaseObjectType::*method)())
{
    typedef std::list<BaseObjectType *> ObjectList;

    for (ObjectList::iterator it = linked_objects.begin();
         it != linked_objects.end(); ++it)
        ((*it)->*method)();
}


template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::invoke_each(
    void (BaseObjectType::*method)(th105::Character *, th105::Character *),
    th105::Character *first, th105::Character *second)
{
    typedef std::list<BaseObjectType *> ObjectList;

    for (ObjectList::iterator it = linked_objects.begin();
         it != linked_objects.end(); ++it)
        ((*it)->*method)(first, second);
}
