#include "EffectSpawnObjectView.hpp"
#include "EffectManager.hpp"

template <>
InfoEffectObject *CEffectManager<InfoEffectObject>::spawn_effect(
    short effect_id, float x, float y, unsigned char facing,
    unsigned char spawn_flag, int spawn_context)
{
    InfoEffectObject *object =
        TObjectManagerBase<InfoEffectObject, EffectObjectBase>::acquire_and_link_object();
    th105::EffectSpawnObjectView *view =
        reinterpret_cast<th105::EffectSpawnObjectView *>(object);
    view->spawn_context_164 = spawn_context;
    view->manager_anchor_130 = reinterpret_cast<unsigned char *>(this) + 0x64;
    view->manager_anchor_160 = reinterpret_cast<unsigned char *>(this) + 0x88;
    view->set_effect_id_08(effect_id);
    view->position_x = x;
    view->position_y = y;
    view->facing = facing;
    view->spawn_flag_16c = spawn_flag;
    view->finalize_3c();
    return object;
}

template <>
void CEffectManager<InfoEffectObject>::load_effect_resource_and_preallocate(
    const char *path, unsigned target_count)
{
    load_effect_resource(path);
    TObjectManagerBase<InfoEffectObject, EffectObjectBase>::preallocate_object_pool(target_count);
}
