#include "EffectManager.hpp"
#include "EffectObjectHierarchy.hpp"
#include "EffectManagerTrackedState.hpp"
#include "ui/Title.hpp"

#include <list>

// The shipped manager calls checked vector::erase out of line.
class EffectResourceVectorEraseView : public std::vector<unsigned> {
public:
    __declspec(noinline) iterator erase_range(iterator first, iterator last);
};

EffectResourceVectorEraseView::iterator
EffectResourceVectorEraseView::erase_range(iterator first, iterator last)
{
    return erase(first, last);
}


void EffectObjectBase::render_if_layer(signed char layer)
{
    if (layer == render_layer_16c)
        AnimationObject::render_main();
}


void EffectObjectBase::clear_context_if(int context)
{
    if (context_164 == context)
        context_164 = 0;
}


template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::update_and_prune(
    void (BaseObjectType::*method)())
{
    typedef EffectManagerTrackedState<ObjectType, BaseObjectType> ManagerView;
    typedef std::list<BaseObjectType *> ObjectList;

    ManagerView *const manager = reinterpret_cast<ManagerView *>(this);
    for (ObjectList::iterator it = manager->linked_objects_54.begin();
         it != manager->linked_objects_54.end();) {
        ((*it)->*method)();
        if ((*it)->state_000 != 0) {
            ++it;
        } else {
            const unsigned &token = (*it)->handle_token_004;
            handle_pool_04.release_handle(token);
            it = manager->linked_objects_54.erase(it);
        }
    }
}


template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::invoke_each(
    void (BaseObjectType::*method)(signed char), signed char value)
{
    typedef EffectManagerTrackedState<ObjectType, BaseObjectType> ManagerView;
    typedef std::list<BaseObjectType *> ObjectList;

    ManagerView *const manager = reinterpret_cast<ManagerView *>(this);
    for (ObjectList::iterator it = manager->linked_objects_54.begin();
         it != manager->linked_objects_54.end(); ++it)
        ((*it)->*method)(value);
}


template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::invoke_each(
    void (BaseObjectType::*method)(int), int value)
{
    typedef EffectManagerTrackedState<ObjectType, BaseObjectType> ManagerView;
    typedef std::list<BaseObjectType *> ObjectList;

    ManagerView *const manager = reinterpret_cast<ManagerView *>(this);
    for (ObjectList::iterator it = manager->linked_objects_54.begin();
         it != manager->linked_objects_54.end(); ++it)
        ((*it)->*method)(value);
}


template <typename ObjectType>
void CEffectManager<ObjectType>::load_effect_resource_and_preallocate(
    const char *path, unsigned target_count)
{
    load_effect_resource(path);
    TObjectManagerBase<ObjectType, EffectObjectBase>::preallocate_object_pool(
        target_count);
}


template <typename ObjectType>
void CEffectManager<ObjectType>::clear_effects_and_resources()
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::release_all_tracked_objects();
    for (unsigned i = 0; i < resources_64.size(); ++i)
        th105::g_title_resource_manager.release_title_resource_handle(resources_64.at(i));
    EffectResourceVectorEraseView &resources =
        reinterpret_cast<EffectResourceVectorEraseView &>(resources_64);
    resources.erase_range(resources.begin(), resources.end());
}


template <typename ObjectType>
void CEffectManager<ObjectType>::release_all_effects()
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::release_all_tracked_objects();
}


template <typename ObjectType>
void CEffectManager<ObjectType>::update_effects()
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::update_and_prune(
        &EffectObjectBase::update_slot_28);
}


template <typename ObjectType>
void CEffectManager<ObjectType>::render_effects_for_layer(signed char layer)
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::invoke_each(
        &EffectObjectBase::render_if_layer, layer);
}


template <typename ObjectType>
void CEffectManager<ObjectType>::on_effect_manager_idle()
{
}


template <typename ObjectType>
void CEffectManager<ObjectType>::clear_effect_context(int context)
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::invoke_each(
        &EffectObjectBase::clear_context_if, context);
}


#define TH105_INSTANTIATE_EFFECT_LOAD(ObjectType) \
    template void CEffectManager<ObjectType>::load_effect_resource_and_preallocate( \
        const char *, unsigned)

TH105_INSTANTIATE_EFFECT_LOAD(CSelectObject);
TH105_INSTANTIATE_EFFECT_LOAD(WeatherEffectObject);
TH105_INSTANTIATE_EFFECT_LOAD(EffectObject);

#undef TH105_INSTANTIATE_EFFECT_LOAD


#define TH105_INSTANTIATE_EFFECT_VIRTUALS(ObjectType) \
    template void CEffectManager<ObjectType>::clear_effects_and_resources(); \
    template void CEffectManager<ObjectType>::release_all_effects(); \
    template void CEffectManager<ObjectType>::update_effects(); \
    template void CEffectManager<ObjectType>::render_effects_for_layer(signed char); \
    template void CEffectManager<ObjectType>::on_effect_manager_idle(); \
    template void CEffectManager<ObjectType>::clear_effect_context(int)

TH105_INSTANTIATE_EFFECT_VIRTUALS(CSelectObject);
TH105_INSTANTIATE_EFFECT_VIRTUALS(WeatherEffectObject);
TH105_INSTANTIATE_EFFECT_VIRTUALS(EffectObject);
TH105_INSTANTIATE_EFFECT_VIRTUALS(InfoEffectObject);

#undef TH105_INSTANTIATE_EFFECT_VIRTUALS

template void TObjectManagerBase<CSelectObject, EffectObjectBase>::update_and_prune(
    void (EffectObjectBase::*)());
template void TObjectManagerBase<CSelectObject, EffectObjectBase>::invoke_each(
    void (EffectObjectBase::*)(signed char), signed char);
template void TObjectManagerBase<CSelectObject, EffectObjectBase>::invoke_each(
    void (EffectObjectBase::*)(int), int);
