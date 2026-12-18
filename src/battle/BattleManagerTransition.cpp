#include "BattleManagerVirtuals.hpp"
#include "battle/fighter/PostSequenceTransition.hpp"

#include <new>

namespace th105 {

struct CMenuEndDispatchView {
    unsigned char observed_extent[0x44];
    explicit CMenuEndDispatchView(CBattleManager *owner);
};

void __cdecl install_menu_object(void *object);
void __fastcall reset_fighter_round_counters(Character *fighter);

void CBattleManager::transition_slot_34(int phase)
{
    phase_88 = phase;
    switch (phase) {
    case 1:
        reset_fighter_round_counters(fighter_0c);
        reset_fighter_round_counters(fighter_10);
        reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)
            ->publish_transition_effect(
            static_cast<signed char>(transition_state_5b0()) + 10);
        if (transition_state_5b0() == 0)
            reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)
                ->publish_transition_effect_at(400.0f);
        fighter_0c->attack_state.health = fighter_0c->attack_state.max_health;
        fighter_10->attack_state.health = fighter_10->attack_state.max_health;
        break;
    case 2:
        fighter_0c->unknown_4ec = 0;
        fighter_10->unknown_4ec = 0;
        break;
    case 3:
        fighter_0c->unknown_4ec = fighter_0c->terminal_pending == 0;
        fighter_10->unknown_4ec = fighter_10->terminal_pending == 0;
        reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)
            ->publish_transition_effect(16);
        break;
    case 4:
        if (fighter_0c->terminal_delay >= 2)
            fighter_0c->unknown_4ec = fighter_0c->terminal_pending == 0;
        if (fighter_10->terminal_delay >= 2)
            fighter_10->unknown_4ec = fighter_10->terminal_pending == 0;
        reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)
            ->publish_transition_effect(17);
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
