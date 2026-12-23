#include "EffectManager.hpp"
#include "EffectObjectHierarchy.hpp"
#include "characters/TrackedObjectList.hpp"
#include "ui/scene/Title.hpp"

#include <list>

void EffectObjectBase::render_if_layer(signed char layer)
{
    if (layer == render_layer)
        AnimationObject::render_main();
}

void EffectObjectBase::forget_emitter(AnimationObject *released)
{
    if (emitter == released)
        emitter = 0;
}

template <typename ObjectType>
void CEffectManager<ObjectType>::load_effect_resource_and_preallocate(const char *path,
                                                                      unsigned target_count)
{
    load_effect_resource(path);
    TObjectManagerBase<ObjectType, EffectObjectBase>::preallocate_object_pool(target_count);
}

template <typename ObjectType> void CEffectManager<ObjectType>::clear_effects_and_resources()
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::release_all_tracked_objects();
    for (unsigned i = 0; i < texture_handles.size(); ++i)
        th105::g_title_resource_manager.release_title_resource_handle(texture_handles.at(i));
    texture_handles.clear();
}

template <typename ObjectType> void CEffectManager<ObjectType>::release_all_effects()
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::release_all_tracked_objects();
}

template <typename ObjectType> void CEffectManager<ObjectType>::update_effects()
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::update_and_prune(
        &EffectObjectBase::update_action);
}

template <typename ObjectType>
void CEffectManager<ObjectType>::render_effects_for_layer(signed char layer)
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::invoke_each(
        &EffectObjectBase::render_if_layer, layer);
}

template <typename ObjectType> void CEffectManager<ObjectType>::on_effect_manager_idle()
{
}

template <typename ObjectType>
void CEffectManager<ObjectType>::forget_effect_emitter(AnimationObject *released)
{
    TObjectManagerBase<ObjectType, EffectObjectBase>::invoke_each(&EffectObjectBase::forget_emitter,
                                                                  released);
}

#define TH105_INSTANTIATE_EFFECT_LOAD(ObjectType)                                                \
    template void CEffectManager<ObjectType>::load_effect_resource_and_preallocate(const char *, \
                                                                                   unsigned)

TH105_INSTANTIATE_EFFECT_LOAD(CSelectObject);
TH105_INSTANTIATE_EFFECT_LOAD(WeatherEffectObject);
TH105_INSTANTIATE_EFFECT_LOAD(EffectObject);

#undef TH105_INSTANTIATE_EFFECT_LOAD

#define TH105_INSTANTIATE_EFFECT_VIRTUALS(ObjectType)                                \
    template void CEffectManager<ObjectType>::clear_effects_and_resources();         \
    template void CEffectManager<ObjectType>::release_all_effects();                 \
    template void CEffectManager<ObjectType>::update_effects();                      \
    template void CEffectManager<ObjectType>::render_effects_for_layer(signed char); \
    template void CEffectManager<ObjectType>::on_effect_manager_idle();              \
    template void CEffectManager<ObjectType>::forget_effect_emitter(AnimationObject *)

TH105_INSTANTIATE_EFFECT_VIRTUALS(CSelectObject);
TH105_INSTANTIATE_EFFECT_VIRTUALS(WeatherEffectObject);
TH105_INSTANTIATE_EFFECT_VIRTUALS(EffectObject);
TH105_INSTANTIATE_EFFECT_VIRTUALS(InfoEffectObject);

#undef TH105_INSTANTIATE_EFFECT_VIRTUALS

template void
TObjectManagerBase<CSelectObject, EffectObjectBase>::update_and_prune(void (EffectObjectBase::*)());
template void TObjectManagerBase<CSelectObject, EffectObjectBase>::invoke_each(
    void (EffectObjectBase::*)(signed char), signed char);
template void TObjectManagerBase<CSelectObject, EffectObjectBase>::invoke_each(
    void (EffectObjectBase::*)(AnimationObject *), AnimationObject *);
