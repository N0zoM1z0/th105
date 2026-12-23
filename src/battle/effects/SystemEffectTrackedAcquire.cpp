// 0x00457110: takes a tracked system effect and returns its handle.
#include "battle/effects/SystemEffectManager.hpp"
#include <list>
namespace {
static SystemEffectObject *acquire_system_effect(CHandleManagerEx<SystemEffectObject> *pool)
{
    unsigned handle = 0;
    SystemEffectObject *object = pool->acquire(&handle);
    object->pool_handle = handle;
    return object;
}
}
template <>
SystemEffectObject *
TObjectManagerBase<SystemEffectObject, SystemEffectObjectBase>::acquire_and_link_object()
{
    SystemEffectObject *object = acquire_system_effect(&handle_pool);
    linked_objects.push_back(object);
    return object;
}
