#include "BattleController.hpp"
#include "BattleManagerStory.hpp"

#include "battle/collision/Collision.hpp"

#include <new>

namespace th105 {

struct CNetworkBase;
CNetworkBase *__cdecl get_network_session();

struct FighterRoundTransitionState {
    unsigned char unknown_00[0x58];
    int state_58;
};

struct FighterRoundTransitionLink {
    FighterRoundTransitionState *state_00;
};

extern BattleInputGate *g_battle_input_gate;

void CBattleManagerStory::update_battle_input()
{
    if (get_session_setup_option() == 2) {
        get_player2_input()->publish_synchronized_control_bits_427ac0();
    }

    fighters[0]->update_scripted_input_state();
    fighters[1]->update_scripted_input_state();

    if (!get_network_session() && get_session_setup_option() != 2) {
        Character **fighter = &fighters[0];
        int count = 2;
        do {
            FighterRoundTransitionLink *link =
                reinterpret_cast<FighterRoundTransitionLink *>(
                    (*fighter)->input_binding);
            if (link && link->state_00->state_58 == 1) {
                dispatch_indexed_event(0x29);
                SceneExitTransition *transition =
                    new SceneExitTransition(this);
                install_menu_object(transition);
            }
            ++fighter;
        } while (--count != 0);
    }

    g_battle_input_gate->update_local_practice_battle_controls_427190();

    if (get_session_setup_option() == 1) {
        get_player2_input()->collect_battle_control_bits_42a560();
    }

    if (battle_phase == 2 || battle_phase == 3) {
        return;
    }
    if (battle_phase != 1) {
        reset_fighter_fields_6bc_728(
            reinterpret_cast<CollisionContext *>(this));
        return;
    }
    reset_fighter_fields_6b4_728(reinterpret_cast<CollisionContext *>(this));
}

} // namespace th105
