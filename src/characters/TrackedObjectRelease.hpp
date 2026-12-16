#pragma once

#include "TObjectManagerBase.hpp"

// The 0x0c list storage is shared with CollisionList in the manager layout.
// Use the native checked iterator for the object-pointer elements here.
namespace th105 {

template <typename ObjectType, typename BaseObjectType>
struct TrackedObjectReleaseView {
    void *manager_vptr_00;
    CHandleManagerEx<ObjectType> pool_04;
    std::list<BaseObjectType *> linked_objects_54;
};

} // namespace th105

template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::release_all_tracked_objects()
{
    typedef std::list<BaseObjectType *> ObjectList;
    typedef th105::TrackedObjectReleaseView<ObjectType, BaseObjectType> ManagerView;
    ManagerView *manager = reinterpret_cast<ManagerView *>(this);
    for (typename ObjectList::iterator current = manager->linked_objects_54.begin();
         current != manager->linked_objects_54.end(); ++current) {
        const unsigned &handle_token = (*current)->handle_token_004;
        handle_pool_04.release_handle(handle_token);
    }
    manager->linked_objects_54.clear();
}
