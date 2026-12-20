#include "battle/BattleController.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/GameMode.hpp"
#include "battle/PairEmbeddedMode.hpp"
#include "battle/SharedBattleRuntime.hpp"

namespace th105 {
struct CNetworkBase;
CNetworkBase *get_network_session();

extern short g_weather_timer;
extern int g_weather;

void PracticeSettings::handle_function_keys()
{
    if(get_network_session())return;
    if(get_game_mode()==GAME_MODE_VS_PLAYER || get_game_mode()==GAME_MODE_NETWORK_SERVER) {
        if(is_menu_initial_press(65,0,0,0)) {
            weather_locked=0;
            g_weather_timer=0;
            set_weather(WEATHER_NONE,1);
        }
        if(is_menu_initial_press(64,0,0,0)) {
            weather_locked=1;
            set_weather((g_weather + (FIXED_WEATHER_COUNT - 1)) % FIXED_WEATHER_COUNT,1);
        }
        if(is_menu_initial_press(63,0,0,0)) {
            weather_locked=1;
            set_weather((g_weather + 1) % FIXED_WEATHER_COUNT,1);
        }
        if(is_menu_initial_press(59,0,0,0))
            restore=(restore+1)%2;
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
