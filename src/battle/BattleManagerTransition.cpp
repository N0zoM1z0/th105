#include "BattleManagerVirtuals.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "ui/menu/MenuContinueEnd.hpp"

#include <new>

namespace th105 {

void __cdecl install_menu_object(void *object);
void __fastcall reset_fighter_round_counters(Character *fighter);

void CBattleManager::enter_battle_phase(int phase)
{
    battle_phase = phase;
    switch (phase) {
    case 1:
        reset_fighter_round_counters(fighters[0]);
        reset_fighter_round_counters(fighters[1]);
        g_info_manager->publish_transition_effect(
            static_cast<signed char>(round_intro_index) + InfoEffectObject::FirstRoundIntro);
        if (round_intro_index == 0)
            g_info_manager->publish_transition_effect_at(400.0f);
        fighters[0]->attack_state.health = fighters[0]->attack_state.max_health;
        fighters[1]->attack_state.health = fighters[1]->attack_state.max_health;
        break;
    case 2:
        fighters[0]->phase_ready = 0;
        fighters[1]->phase_ready = 0;
        break;
    case 3:
        fighters[0]->phase_ready = fighters[0]->defeat_state == FighterDefeatNone;
        fighters[1]->phase_ready = fighters[1]->defeat_state == FighterDefeatNone;
        g_info_manager->publish_transition_effect(16);
        break;
    case 4:
        if (fighters[0]->round_marks >= 2)
            fighters[0]->phase_ready = fighters[0]->defeat_state == FighterDefeatNone;
        if (fighters[1]->round_marks >= 2)
            fighters[1]->phase_ready = fighters[1]->defeat_state == FighterDefeatNone;
        g_info_manager->publish_transition_effect(17);
        break;
    case 5:
        begin_win_quote();
        break;
    case 6:
        install_menu_object(new CMenuEnd(this));
        break;
    }

    frame_counter = 0;
}

} // namespace th105
