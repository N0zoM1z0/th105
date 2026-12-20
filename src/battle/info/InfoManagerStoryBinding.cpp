#include "characters/Character.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/info/InfoManager.hpp"
namespace th105 {

void CInfoManagerStory::bind_story_opponent()
{
    Character *fighter = g_scene_renderer->fighters[1];
    combo_counters[1].bind(&combo_display, fighter);
    fighter_portraits[1] = &fighter->face_sprite;
    opponent_panel.attach_story_fighter(fighter);
    spell_banners[1].bind(&fighter->spell_deck, 1);
}

void CInfoManagerStory::bind_fighters()
{
    update_ticks = 0;
    hud_effects.release_all_tracked_objects();
    Character *fighters[2];
    for (int i = 0; i < 2; ++i) {
        fighters[i] = g_scene_renderer->fighters[i];
        combo_counters[i].bind(&combo_display, fighters[i]);
        fighter_portraits[i] = &fighters[i]->face_sprite;
    }
    player_panel.bind_fighter(fighters[0]);
    spell_banners[0].bind(&fighters[0]->spell_deck, 0);
    opponent_panel.attach_story_fighter(fighters[1]);
    spell_banners[1].bind(&fighters[1]->spell_deck, 1);
    slide_progress = 30;
}
void CInfoManagerStory::emit_record_effect(int effect_id, int side, int index)
{
    if (side == 0)
        player_panel.emit_spirit_effect(effect_id, index);
}
}
