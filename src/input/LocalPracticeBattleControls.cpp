#include "battle/BattleController.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/GameMode.hpp"
#include "battle/PairEmbeddedMode.hpp"

namespace th105 {
struct CNetworkBase;
CNetworkBase *get_network_session();
struct LocalPracticeSettingsView {
    int unknown_00,restore,mode_lock;
};

extern short g_weather_timer;
extern int g_weather;

void BattleInputGate::update_local_practice_battle_controls_427190()
{
    if(get_network_session())return;
    LocalPracticeSettingsView *settings=reinterpret_cast<LocalPracticeSettingsView *>(this);
    if(get_game_mode()==GAME_MODE_VS_PLAYER || get_game_mode()==GAME_MODE_NETWORK_SERVER) {
        if(is_menu_initial_press(65,0,0,0)) {
            settings->mode_lock=0;
            g_weather_timer=0;
            reinterpret_cast<Environment *>(this)->set_weather(16,1);
        }
        if(is_menu_initial_press(64,0,0,0)) {
            settings->mode_lock=1;
            reinterpret_cast<Environment *>(this)->set_weather((g_weather+13)%14,1);
        }
        if(is_menu_initial_press(63,0,0,0)) {
            settings->mode_lock=1;
            reinterpret_cast<Environment *>(this)->set_weather((g_weather+1)%14,1);
        }
        if(is_menu_initial_press(59,0,0,0))
            settings->restore=(settings->restore+1)%2;
    }
    if(get_game_mode()==GAME_MODE_VS_PLAYER ||
       get_game_mode()==GAME_MODE_NETWORK_SERVER ||
       get_game_mode()==GAME_MODE_PRACTICE) {
        if(is_state_13c_in_32_95(g_scene_renderer->fighters[0]) ||
           is_state_13c_in_32_95(g_scene_renderer->fighters[1]))
            return;
        if(is_menu_initial_press(61,0,0,0)) {
            int count=5;
            do {
                g_scene_renderer->fighters[0]->advance_fighter_sequence_55c();
                g_scene_renderer->fighters[1]->advance_fighter_sequence_55c();
            }while(--count!=0);
            g_scene_renderer->fighters[0]->spell_deck.set_sequence_mode(1);
            g_scene_renderer->fighters[1]->spell_deck.set_sequence_mode(1);
        }
        if(is_menu_initial_press(60,0,0,0)) {
            int count=5;
            do {
                g_scene_renderer->fighters[0]->prepare_next_spell_sequence_entry();
                g_scene_renderer->fighters[1]->prepare_next_spell_sequence_entry();
            }while(--count!=0);
        }
    }
}
}
