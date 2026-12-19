#include "characters/Character.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/info/InfoManager.hpp"
namespace th105 {
class Character;
void CInfoManagerStory::refresh_roster_state_471ec0()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    Character *fighter = g_scene_renderer->fighters[1];
    combo_counters[1].bind(&combo_display, fighter);
    *reinterpret_cast<void **>(self + 0x480) = reinterpret_cast<unsigned char *>(fighter) + 0x33c;
    record_590.attach_story_fighter(fighter);
    spell_banners[1].bind(&fighter->spell_deck, 1);
}
void CInfoManagerStory::bind_fighters()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    *reinterpret_cast<int *>(self + 0x484) = 0;
    reinterpret_cast<TObjectManagerBase<InfoEffectObject, EffectObjectBase> *>(
        self + 0x08)->release_all_tracked_objects();
    Character *fighters[2];
    for (int i = 0; i < 2; ++i) {
        fighters[i] = g_scene_renderer->fighters[i];
        combo_counters[i].bind(&combo_display, fighters[i]);
        *reinterpret_cast<void **>(self + 0x47c + i * 4) = reinterpret_cast<unsigned char *>(fighters[i]) + 0x33c;
    }
    record_498.bind_fighter(fighters[0]);
    spell_banners[0].bind(&fighters[0]->spell_deck, 0);
    record_590.attach_story_fighter(fighters[1]);
    spell_banners[1].bind(&fighters[1]->spell_deck, 1);
    *reinterpret_cast<int *>(self + 0x494) = 30;
}
void CInfoManagerStory::emit_record_effect(int effect_id, int side, int index)
{
    if (side == 0)
        record_498.emit_spirit_effect(effect_id, index);
}
}
