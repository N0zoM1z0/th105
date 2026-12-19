#include "battle/effects/SystemEffectManager.hpp"
#include <list>
template<>
void TObjectManagerBase<SystemEffectObject,SystemEffectObjectBase>::update_and_prune(
    void (SystemEffectObjectBase::*method)())
{
    typedef std::list<SystemEffectObjectBase *> ObjectList;
    ObjectList &objects = linked_objects;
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
    for (ObjectList::iterator it = linked_objects.begin();
         it != linked_objects.end(); ++it)
        ((*it)->*method)();
}

} // namespace th105
