#include "BattleManagerArcade.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/info/InfoManager.hpp"

#include <new>

namespace th105 {

struct CMenuEndArcadeDispatchView {
    unsigned char observed_extent[0x44];
    explicit CMenuEndArcadeDispatchView(CBattleManager *owner);
};

void __cdecl install_menu_object(void *object);
extern unsigned char g_round_counter;

void CBattleManagerArcade::transition_slot_34(int phase)
{
    battle_phase = phase;

    switch (phase) {
    case 4:
        g_info_manager->publish_transition_effect(17);
        if (fighters[1]->terminal_finalize != 0) {
            finalize_arcade_round();
            if (fighters[1]->terminal_delay != 0)
                g_round_counter += 1;
            else
                g_round_counter += 2;
        }
        break;
    case 6:
        install_menu_object(new CMenuEndArcadeDispatchView(this));
        break;
    default:
        CBattleManager::transition_slot_34(phase);
        break;
    }

    frame_counter = 0;
}

} // namespace th105
