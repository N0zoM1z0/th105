#include "battle/InfoManager.hpp"
namespace th105 {
struct Fighter;
struct SceneRendererFighterPairView { unsigned char reserved_000[0x0c]; Fighter *fighters_0c[2]; };
extern SceneRendererFighterPairView *g_scene_renderer;
void CInfoManagerStory::refresh_roster_state_471ec0()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    Fighter *fighter = g_scene_renderer->fighters_0c[1];
    short_records_16c[1].bind_46a620(&combo_100, fighter);
    *reinterpret_cast<void **>(self + 0x480) = reinterpret_cast<unsigned char *>(fighter) + 0x33c;
    record_590.attach_story_fighter_471be0(fighter);
    long_records_1d4[1].bind_432550(reinterpret_cast<unsigned char *>(fighter) + 0x4f0, 1);
}
void CInfoManagerStory::bind_fighters()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    *reinterpret_cast<int *>(self + 0x484) = 0;
    reinterpret_cast<TObjectManagerBase<InfoEffectObject, EffectObjectBase> *>(
        self + 0x08)->release_all_tracked_objects();
    Fighter *fighters[2];
    for (int i = 0; i < 2; ++i) {
        fighters[i] = g_scene_renderer->fighters_0c[i];
        short_records_16c[i].bind_46a620(&combo_100, fighters[i]);
        *reinterpret_cast<void **>(self + 0x47c + i * 4) = reinterpret_cast<unsigned char *>(fighters[i]) + 0x33c;
    }
    record_498.bind_fighter_46fa90(fighters[0]);
    long_records_1d4[0].bind_432550(reinterpret_cast<unsigned char *>(fighters[0]) + 0x4f0, 0);
    record_590.attach_story_fighter_471be0(fighters[1]);
    long_records_1d4[1].bind_432550(reinterpret_cast<unsigned char *>(fighters[1]) + 0x4f0, 1);
    *reinterpret_cast<int *>(self + 0x494) = 30;
}
void CInfoManagerStory::emit_record_effect(int effect_id, int side, int index)
{
    if (side == 0)
        record_498.emit_group_effect_46f9f0(effect_id, index);
}
}
