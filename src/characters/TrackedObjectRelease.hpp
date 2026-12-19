#pragma once

#include "TObjectManagerBase.hpp"

template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::release_all_tracked_objects()
{
    typedef std::list<BaseObjectType *> ObjectList;
    for (typename ObjectList::iterator current = linked_objects.begin();
         current != linked_objects.end(); ++current) {
        const unsigned &handle_token = (*current)->pool_handle;
        handle_pool.release_handle(handle_token);
    }
    linked_objects.clear();
}
