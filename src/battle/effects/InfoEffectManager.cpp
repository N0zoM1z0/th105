#include "EffectObjectHierarchy.hpp"
#include "EffectManager.hpp"

template <>
InfoEffectObject *CEffectManager<InfoEffectObject>::spawn_effect(short effect_id, float x, float y,
                                                                 unsigned char facing,
                                                                 unsigned char layer,
                                                                 AnimationObject *emitter)
{
    InfoEffectObject *object =
        TObjectManagerBase<InfoEffectObject, EffectObjectBase>::acquire_and_link_object();
    object->emitter = emitter;
    object->texture_handles = &texture_handles;
    object->action_tree = &lookup;
    object->set_action(effect_id);
    object->position_x = x;
    object->position_y = y;
    object->facing = facing;
    object->render_layer = layer;
    object->initialize_effect_action();
    return object;
}

template <>
void CEffectManager<InfoEffectObject>::load_effect_resource_and_preallocate(const char *path,
                                                                            unsigned target_count)
{
    load_effect_resource(path);
    TObjectManagerBase<InfoEffectObject, EffectObjectBase>::preallocate_object_pool(target_count);
}
