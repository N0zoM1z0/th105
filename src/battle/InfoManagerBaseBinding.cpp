#include "battle/InfoManager.hpp"
namespace th105 {
struct Fighter;
struct SceneRendererFighterPairView { unsigned char reserved_000[0x0c]; Fighter *fighters_0c[2]; };
extern SceneRendererFighterPairView *g_scene_renderer;
void CInfoManagerNormal::bind_fighters()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    *reinterpret_cast<int *>(self + 0x494) = 0;
    *reinterpret_cast<int *>(self + 0x484) = 0;
    reinterpret_cast<TObjectManagerBase<InfoEffectObject, EffectObjectBase> *>(
        self + 0x08)->release_all_tracked_objects();
    Fighter *fighters[2];
    for (int i = 0; i < 2; ++i) {
        fighters[i] = g_scene_renderer->fighters_0c[i];
        short_records_16c[i].bind_46a620(&combo_100, fighters[i]);
        records_498[i].bind_fighter_46fa90(fighters[i]);
        long_records_1d4[i].bind_432550(reinterpret_cast<unsigned char *>(fighters[i]) + 0x4f0, i);
        *reinterpret_cast<void **>(self + 0x47c + i * 4) = reinterpret_cast<unsigned char *>(fighters[i]) + 0x33c;
    }
}
void CInfoManagerNormal::emit_record_effect(int effect_id, int record_index, int group_index)
{
    records_498[record_index].emit_group_effect_46f9f0(effect_id, group_index);
}
}
