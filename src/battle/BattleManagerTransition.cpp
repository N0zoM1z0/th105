#include "BattleManagerVirtuals.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/info/InfoManager.hpp"

#include <new>

namespace th105 {

struct CMenuEndDispatchView {
    unsigned char observed_extent[0x44];
    explicit CMenuEndDispatchView(CBattleManager *owner);
};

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
            static_cast<signed char>(transition_state_5b0()) + 10);
        if (transition_state_5b0() == 0)
            g_info_manager->publish_transition_effect_at(400.0f);
        fighters[0]->attack_state.health = fighters[0]->attack_state.max_health;
        fighters[1]->attack_state.health = fighters[1]->attack_state.max_health;
        break;
    case 2:
        fighters[0]->phase_ready = 0;
        fighters[1]->phase_ready = 0;
        break;
    case 3:
        fighters[0]->phase_ready = fighters[0]->defeated == 0;
        fighters[1]->phase_ready = fighters[1]->defeated == 0;
        g_info_manager->publish_transition_effect(16);
        break;
    case 4:
        if (fighters[0]->round_marks >= 2)
            fighters[0]->phase_ready = fighters[0]->defeated == 0;
        if (fighters[1]->round_marks >= 2)
            fighters[1]->phase_ready = fighters[1]->defeated == 0;
        g_info_manager->publish_transition_effect(17);
        break;
    case 5:
        begin_win_quote();
        break;
    case 6:
        install_menu_object(new CMenuEndDispatchView(this));
        break;
    }

    frame_counter = 0;
}

} // namespace th105
