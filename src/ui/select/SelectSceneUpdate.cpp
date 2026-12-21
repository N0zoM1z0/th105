#include "ui/select/SelectConstructor.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/select/MenuSelect.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "input/MenuInputRuntime.hpp"
#include "battle/GameMode.hpp"

namespace th105 {


CInputManager *get_selected_input(unsigned slot);
signed char get_selected_input_source(unsigned slot);
void __cdecl rebind_selected_input(int slot,signed char distinct);
extern "C" int g_scene_mode;
int CSelect::update()
{
    if(has_ui_selection_state_changed())return g_scene_mode==2?2:3;
    for(int i=0;i<2;++i) {
        if(inputs[i] && inputs[i]->hold.buttons[2]==1) {
            dispatch_indexed_event(40);
            install_menu_object(new CMenuSelect);
            return 3;
        }
    }
    if(is_menu_initial_press(1,false,false,false))return 2;
    if(get_game_mode()!=GAME_MODE_VS_PLAYER) {
        if(fields_7f8[1]==0)inputs[0]=get_selected_input(0);
        else inputs[0]=0;
        if(static_cast<signed char>(fields_7f8[0])>0)inputs[1]=get_selected_input(0);
        else inputs[1]=0;
        if(static_cast<signed char>(fields_7f8[0])==0 && fields_7f8[1]==1) {
            inputs[0]=get_selected_input(0);
            inputs[1]=0;
            fields_7f8[1]=0;
        }
    } else if(fields_090[2]) {
        rebind_selected_input(1,1);
        CInputManager *second=get_selected_input(1);
        if(second) {
            inputs[0]=get_selected_input(0);
            inputs[1]=second;
            fields_090[2]=0;
        } else if(get_selected_input_source(0)==-1) {
            if(fields_7f8[1]==0)inputs[0]=get_selected_input(0);
            else inputs[0]=0;
            if(static_cast<signed char>(fields_7f8[0])>0)inputs[1]=get_selected_input(0);
            else inputs[1]=0;
        } else {
            inputs[0]=get_selected_input(0);
            inputs[1]=0;
        }
    } else {
        inputs[0]=get_selected_input(0);
        inputs[1]=get_selected_input(1);
        if(!inputs[1])fields_090[2]=1;
    }
    if(inputs[0])character_cursors[0][0].input_counter=&inputs[0]->hold.horizontal;
    else character_cursors[0][0].input_counter=0;
    if(inputs[0])character_cursors[0][1].input_counter=&inputs[0]->hold.vertical;
    else character_cursors[0][1].input_counter=0;
    if(inputs[1])character_cursors[1][0].input_counter=&inputs[1]->hold.horizontal;
    else character_cursors[1][0].input_counter=0;
    if(inputs[1])character_cursors[1][1].input_counter=&inputs[1]->hold.vertical;
    else character_cursors[1][1].input_counter=0;
    stage_input.sources.clear();
    if(inputs[0]) {
        CInputManager *input=inputs[0];
        stage_input.sources.push_back(input);
    }
    if(inputs[1]) {
        CInputManager *input=inputs[1];
        stage_input.sources.push_back(input);
    }
    return update_selection();
}
}
