#include "characters/Character.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/info/InfoManager.hpp"
namespace th105 {

void CInfoManagerNormal::bind_fighters()
{
    slide_progress = 0;
    update_ticks = 0;
    hud_effects.release_all_tracked_objects();
    Character *fighters[2];
    for (int i = 0; i < 2; ++i) {
        fighters[i] = g_scene_renderer->fighters[i];
        combo_counters[i].bind(&combo_display, fighters[i]);
        records[i].bind_fighter(fighters[i]);
        spell_banners[i].bind(&fighters[i]->spell_deck, i);
        fighter_portraits[i] = &fighters[i]->face_sprite;
    }
}
void CInfoManagerNormal::emit_record_effect(int effect_id, int record_index, int group_index)
{
    records[record_index].emit_spirit_effect(effect_id, group_index);
}
}
