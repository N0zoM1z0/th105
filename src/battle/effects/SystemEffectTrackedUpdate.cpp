#include "battle/effects/SystemEffectManager.hpp"
#include "EffectManagerTrackedState.hpp"
#include <list>
template<>
void TObjectManagerBase<SystemEffectObject,SystemEffectObjectBase>::update_and_prune(
    void (SystemEffectObjectBase::*method)())
{
    typedef std::list<SystemEffectObjectBase *> ObjectList;
    typedef EffectManagerTrackedState<SystemEffectObject, SystemEffectObjectBase> ManagerView;
    ObjectList &objects = reinterpret_cast<ManagerView *>(this)->linked_objects;
    ObjectList::iterator it = objects.begin();
    while (it != objects.end()) {
        ((*it)->*method)();
        if ((*it)->active != 0) {
            ++it;
        } else {
            const unsigned &token = (*it)->pool_handle;
            handle_pool.release_handle(token);
            it = objects.erase(it);
        }
    }
}

namespace th105 {

template <>
void SystemEffectManager< ::SystemEffectObject>::render_each(void (::SystemEffectObjectBase::*method)())
{
    typedef std::list<SystemEffectObjectBase *> ObjectList;
    typedef EffectManagerTrackedState<SystemEffectObject, SystemEffectObjectBase> ManagerView;
    ManagerView *manager = reinterpret_cast<ManagerView *>(this);
    for (ObjectList::iterator it = manager->linked_objects.begin();
         it != manager->linked_objects.end(); ++it)
        ((*it)->*method)();
}

} // namespace th105
