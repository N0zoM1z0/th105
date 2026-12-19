#include "battle/BattleManagerVirtuals.hpp"
#include "battle/BattleController.hpp"
#include "battle/GameMode.hpp"
#include "ui/menu/MenuPractice.hpp"
#include "input/InputManager.hpp"
#include <new>

namespace th105 {
struct CNetworkBase;
CNetworkBase *get_network_session();
extern BattleInputGate *g_battle_input_gate;

void CBattleManager::update_battle_input()
{
    if(get_session_setup_option()==2)
        get_player2_input()->publish_synchronized_control_bits_427ac0();
    fighters[0]->update_scripted_input_state();
    fighters[1]->update_scripted_input_state();
    if(!get_network_session() && get_session_setup_option()!=2) {
        Character **fighter=&fighters[0];
        int count=2;
        do {
            PlayerInputLink *link=(*fighter)->input_binding;
            // Pressing start (button 6) opens the pause menu.
            if(link && link->manager->hold.buttons[6]==1) {
                dispatch_indexed_event(0x29);
                void *menu;
                if(get_game_mode()==GAME_MODE_PRACTICE)
                    menu=new CMenuPractice(reinterpret_cast<PracticeOwnerView *>(this));
                else
                    menu=new SceneExitTransition(this);
                install_menu_object(menu);
            }
            ++fighter;
        }while(--count!=0);
    }
    g_battle_input_gate->update_local_practice_battle_controls_427190();
    if(get_session_setup_option()==1)
        get_player2_input()->collect_battle_control_bits_42a560();
}
}
