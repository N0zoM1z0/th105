#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/GameMode.hpp"
#include "battle/PairEmbeddedMode.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "input/InputSelection.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"

namespace th105 {
bool __fastcall is_state_13c_below_32(void *);

extern short g_weather_timer;
extern int g_weather;

void PracticeSettings::apply_to_fighters()
{
    Character *fighters[2] = {
        g_scene_renderer->fighters[0],
        g_scene_renderer->fighters[1]
    };
    if (get_game_mode()==GAME_MODE_PRACTICE) {
        switch(guard_policy) {
        case 0: guard=1; break;
        case 1: guard=0; break;
        case 2: guard=1; break;
        case 3: guard=1; break;
        case 4:
            if(static_cast<unsigned char>(is_state_13c_in_96_c7(fighters[1])))
                guard=0;
            else if(is_state_13c_in_32_95(fighters[1]))
                guard=1;
            else if(is_state_13c_below_32(fighters[0]) && is_state_13c_below_32(fighters[1]))
                guard=0;
            break;
        }
        if(is_state_13c_below_32(fighters[0])) {
            fighters[0]->attack_state.health=fighters[0]->attack_state.max_health;
            fighters[0]->max_spirit=1000;
            fighters[0]->spirit=1000;
            fighters[0]->spirit_regen_delay=0;
            fighters[0]->orb_repair=0;
        }
        if(is_state_13c_below_32(fighters[1])) {
            fighters[1]->attack_state.health=fighters[1]->attack_state.max_health;
            int spirit=g_practice_settings->dummy_spirit*1000/5;
            if(fighters[1]->spirit<spirit)spirit=fighters[1]->spirit;
            fighters[1]->spirit=static_cast<short>(spirit);
            fighters[1]->max_spirit=1000;
            fighters[1]->orb_repair=0;
        }
        int mode;
        if(weather!=0) {
            mode=weather-1;
            g_weather_timer=999;
        } else {
            mode=WEATHER_NONE;
            g_weather_timer=0;
        }
        if(mode!=g_weather)
            set_weather(mode,1);
        if(dummy_stance==3) {
            if(fighters[1]->input_binding==0) {
                rebind_selected_input(1,1);
                if(get_selected_input(1)) {
                    get_player_slot_record(1)->select_deck(
                        static_cast<signed char>(get_selected_input_source(1)));
                    fighters[1]->input_binding=&get_player_slot_record(1)->input_link;
                }
            }
        } else fighters[1]->input_binding=0;
        return;
    }
    if(weather_locked!=0)g_weather_timer=999;
    if(restore==1) {
        for(int i=0;i<2;++i) {
            Character *fighter=fighters[i];
            if(!is_state_13c_in_32_95(fighter))
                fighter->attack_state.health=fighter->attack_state.max_health;
            if(is_state_13c_below_32(fighter)) {
                fighter->max_spirit=1000;
                fighter->spirit=1000;
                fighter->spirit_regen_delay=0;
                fighter->orb_repair=0;
            }
        }
    }
}
}
