#include "battle/info/InfoManager.hpp"
namespace th105 {
class Character;
struct SceneRendererFighterPairView { unsigned char reserved_000[0x0c]; Character *fighters_0c[2]; };
extern SceneRendererFighterPairView *g_scene_renderer;
void CInfoManagerStory::refresh_roster_state_471ec0()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    Character *fighter = g_scene_renderer->fighters_0c[1];
    short_records[1].bind_46a620(&combo, fighter);
    *reinterpret_cast<void **>(self + 0x480) = reinterpret_cast<unsigned char *>(fighter) + 0x33c;
    record_590.attach_story_fighter(fighter);
    long_records[1].bind_432550(reinterpret_cast<unsigned char *>(fighter) + 0x4f0, 1);
}
void CInfoManagerStory::bind_fighters()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    *reinterpret_cast<int *>(self + 0x484) = 0;
    reinterpret_cast<TObjectManagerBase<InfoEffectObject, EffectObjectBase> *>(
        self + 0x08)->release_all_tracked_objects();
    Character *fighters[2];
    for (int i = 0; i < 2; ++i) {
        fighters[i] = g_scene_renderer->fighters_0c[i];
        short_records[i].bind_46a620(&combo, fighters[i]);
        *reinterpret_cast<void **>(self + 0x47c + i * 4) = reinterpret_cast<unsigned char *>(fighters[i]) + 0x33c;
    }
    record_498.bind_fighter(fighters[0]);
    long_records[0].bind_432550(reinterpret_cast<unsigned char *>(fighters[0]) + 0x4f0, 0);
    record_590.attach_story_fighter(fighters[1]);
    long_records[1].bind_432550(reinterpret_cast<unsigned char *>(fighters[1]) + 0x4f0, 1);
    *reinterpret_cast<int *>(self + 0x494) = 30;
}
void CInfoManagerStory::emit_record_effect(int effect_id, int side, int index)
{
    if (side == 0)
        record_498.emit_group_effect(effect_id, index);
}
}
