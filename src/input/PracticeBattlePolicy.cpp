#include "battle/collision/Collision.hpp"
#include "battle/GameMode.hpp"
#include "battle/PairEmbeddedMode.hpp"
#include "input/InputSelection.hpp"

namespace th105 {
bool __fastcall is_state_13c_below_32(void *);
struct PracticeSceneView {
    unsigned char unknown_00[0x0c];
    Character *fighters_0c[2];
};
struct PracticeBattlePolicyView {
    int unknown_00,restore,mode_lock,guard;
    int mode_10,spirit_14,input,unknown_1c,guard_policy;
    void update_428260();
};
struct PracticePlayerSlotView {
    void select_deck(unsigned char source);
};
extern PracticeSceneView *g_scene_renderer;
extern PracticeBattlePolicyView *g_battle_input_gate;
extern short g_weather_timer;
extern int g_weather;

void PracticeBattlePolicyView::update_428260()
{
    Character *fighters[2] = {
        g_scene_renderer->fighters_0c[0],
        g_scene_renderer->fighters_0c[1]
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
            fighters[0]->accumulated_counter_488=0;
        }
        if(is_state_13c_below_32(fighters[1])) {
            fighters[1]->attack_state.health=fighters[1]->attack_state.max_health;
            int spirit=g_battle_input_gate->spirit_14*1000/5;
            if(fighters[1]->spirit<spirit)spirit=fighters[1]->spirit;
            fighters[1]->spirit=static_cast<short>(spirit);
            fighters[1]->max_spirit=1000;
            fighters[1]->accumulated_counter_488=0;
        }
        int mode;
        if(mode_10!=0) {
            mode=mode_10-1;
            g_weather_timer=999;
        } else {
            mode=16;
            g_weather_timer=0;
        }
        if(mode!=g_weather)
            reinterpret_cast<PairEmbeddedModeView *>(this)->set_weather(mode,1);
        if(input==3) {
            if(fighters[1]->input_binding==0) {
                rebind_selected_input(1,1);
                if(get_selected_input(1)) {
                    reinterpret_cast<PracticePlayerSlotView *>(get_player_slot_record(1))
                        ->select_deck(static_cast<unsigned char>(get_selected_input_source(1)));
                    fighters[1]->input_binding=reinterpret_cast<unsigned char *>(get_player_slot_record(1))+0x138;
                }
            }
        } else fighters[1]->input_binding=0;
        return;
    }
    if(mode_lock!=0)g_weather_timer=999;
    if(restore==1) {
        for(int i=0;i<2;++i) {
            Character *fighter=fighters[i];
            if(!is_state_13c_in_32_95(fighter))
                fighter->attack_state.health=fighter->attack_state.max_health;
            if(is_state_13c_below_32(fighter)) {
                fighter->max_spirit=1000;
                fighter->spirit=1000;
                fighter->spirit_regen_delay=0;
                fighter->accumulated_counter_488=0;
            }
        }
    }
}
}
