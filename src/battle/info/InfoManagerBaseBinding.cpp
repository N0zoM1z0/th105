#include "characters/Character.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/info/InfoManager.hpp"
namespace th105 {
class Character;
void CInfoManagerNormal::bind_fighters()
{
    unsigned char *self = reinterpret_cast<unsigned char *>(this);
    *reinterpret_cast<int *>(self + 0x494) = 0;
    *reinterpret_cast<int *>(self + 0x484) = 0;
    reinterpret_cast<TObjectManagerBase<InfoEffectObject, EffectObjectBase> *>(
        self + 0x08)->release_all_tracked_objects();
    Character *fighters[2];
    for (int i = 0; i < 2; ++i) {
        fighters[i] = g_scene_renderer->fighters[i];
        combo_counters[i].bind(&combo_display, fighters[i]);
        records[i].bind_fighter(fighters[i]);
        spell_banners[i].bind(&fighters[i]->spell_deck, i);
        *reinterpret_cast<void **>(self + 0x47c + i * 4) = reinterpret_cast<unsigned char *>(fighters[i]) + 0x33c;
    }
}
void CInfoManagerNormal::emit_record_effect(int effect_id, int record_index, int group_index)
{
    records[record_index].emit_spirit_effect(effect_id, group_index);
}
}
