// JP1.06a 0x00457110. Typed handle publication and checked-list ownership.
#include "battle/effects/SystemEffectManager.hpp"
#include "EffectManagerTrackedState.hpp"
#include <list>
namespace {
typedef EffectManagerTrackedState<SystemEffectObject, SystemEffectObjectBase> SystemEffectTrackedManagerView;
static SystemEffectObject *acquire_system_effect(CHandleManagerEx<SystemEffectObject> *pool)
{
    unsigned handle=0;
    SystemEffectObject *object=pool->acquire(&handle);
    object->pool_handle=handle;
    return object;
}
}
template<>
SystemEffectObject *TObjectManagerBase<SystemEffectObject,SystemEffectObjectBase>::acquire_and_link_object()
{
    SystemEffectObject *object=acquire_system_effect(&handle_pool);
    reinterpret_cast<SystemEffectTrackedManagerView *>(this)->linked_objects.push_back(object);
    return object;
}
