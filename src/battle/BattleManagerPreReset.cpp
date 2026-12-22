#include "audio/IndexedSoundEvents.hpp"
#include "battle/BattleManagerVirtuals.hpp"
#include "ui/menu/BattleMenu.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/BattleController.hpp"
#include "battle/GameMode.hpp"
#include "ui/menu/MenuPractice.hpp"
#include "input/InputManager.hpp"
#include <new>
#include "input/ReplayStorage.hpp"

namespace th105 {
struct CNetworkBase;
CNetworkBase *get_network_session();

void CBattleManager::update_battle_input()
{
    if(get_session_setup_option()==SESSION_REPLAY_PLAYBACK)
        get_player2_input()->publish_control_words();
    fighters[0]->update_scripted_input_state();
    fighters[1]->update_scripted_input_state();
    if(!get_network_session() && get_session_setup_option()!=SESSION_REPLAY_PLAYBACK) {
        Character **fighter=&fighters[0];
        int count=2;
        do {
            PlayerInputLink *link=(*fighter)->input_binding;
            // Pressing start (button 6) opens the pause menu.
            if(link && link->manager->hold.buttons[InputButtonStart]==1) {
                dispatch_indexed_event(SystemSoundCancel);
                void *menu;
                if(get_game_mode()==GAME_MODE_PRACTICE)
                    menu=new CMenuPractice(this);
                else
                    menu=new CMenuBattle(this);
                install_menu_object(menu);
            }
            ++fighter;
        }while(--count!=0);
    }
    g_practice_settings->handle_function_keys();
    if(get_session_setup_option()==SESSION_REPLAY_RECORD)
        get_player2_input()->collect_control_words();
}
}
