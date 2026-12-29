#include "EffectManager.hpp"
#include "EffectObjectHierarchy.hpp"

template <typename ObjectType>
ObjectType *CEffectManager<ObjectType>::spawn_effect(short effect_id, float x, float y,
                                                     unsigned char facing, unsigned char layer,
                                                     AnimationObject *emitter)
{
    ObjectType *object =
        TObjectManagerBase<ObjectType, EffectObjectBase>::acquire_and_link_object();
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

#define TH105_INSTANTIATE_EFFECT_SPAWN(ObjectType)                 \
    template ObjectType *CEffectManager<ObjectType>::spawn_effect( \
        short, float, float, unsigned char, unsigned char, AnimationObject *)

TH105_INSTANTIATE_EFFECT_SPAWN(CSelectObject);
TH105_INSTANTIATE_EFFECT_SPAWN(WeatherEffectObject);
TH105_INSTANTIATE_EFFECT_SPAWN(EffectObject);

#undef TH105_INSTANTIATE_EFFECT_SPAWN
