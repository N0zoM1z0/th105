#include "BattleManagerArcade.hpp"
#include "battle/fighter/PostSequenceTransition.hpp"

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
    phase_88 = phase;

    switch (phase) {
    case 4:
        reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)
            ->publish_transition_effect(17);
        if (fighter_10->terminal_finalize != 0) {
            finalize_arcade_round();
            if (fighter_10->terminal_delay != 0)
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
