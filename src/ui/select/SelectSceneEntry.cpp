#include "ui/select/SelectConstructor.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "battle/GameMode.hpp"
#include "config/GameConfig.hpp"

extern "C" void __cdecl clear_menu_objects();

namespace th105 {

void CSelect::on_scene_exit(int)
{
    clear_menu_objects();
}


struct SelectEntryUiEnabledView { unsigned char unknown_00[0x14]; unsigned char enabled; };
CInputManager *get_selected_input(unsigned slot);
extern "C" void __cdecl play_bgm(const char *);
extern "C" const char title_bgm_path[];
extern "C" const int select_character_ids_61c8[];
static void bind_cursor(MenuCursorState *cursor,CInputManager *input,int count,bool vertical)
{
    if(input)cursor->input_counter=&input->counters[vertical?1:0];
    else cursor->input_counter=0;
    cursor->selection=0;
    cursor->window_start=0;
    cursor->item_count=count;
    cursor->page_size=0;
}

void CSelect::on_scene_enter(int previous_scene)
{
    setup=get_match_setup();
    if(previous_scene!=2)play_bgm(title_bgm_path);
    fields_090[0]=1;
    fields_090[1]=(get_game_mode()!=0 && get_game_mode()!=GAME_MODE_VS_COM) ? 1 : 0;
    MenuCursorState (*cursors)[2]=character_cursors;
    for(int side=0;side<2;++side) {
        inputs[side]=get_selected_input(side);
        if(inputs[side]) {
            CInputManager *input=inputs[side];
            input_018.sources.push_back(input);
        }
        CInputManager *bound=inputs[side];
        bind_cursor(&cursors[side][0],bound,4,false);
        bind_cursor(&cursors[side][1],bound,4,true);
    }
    SelectEntryUiEnabledView *primary=reinterpret_cast<SelectEntryUiEnabledView *>(slots_604[0]);
    fields_090[2]=1;
    primary->enabled=fields_090[0];
    reinterpret_cast<SelectEntryUiEnabledView *>(slots_604[1])->enabled=fields_090[1] &
        (get_game_mode()!=GAME_MODE_VS_PLAYER && get_game_mode()!=GAME_MODE_PRACTICE);
    bind_cursor(&stage_cursor,&input_018,choice_count,true);
    bind_cursor(&variant_cursor,&input_018,2,false);
    fields_7f8[0]=0;
    fields_7f8[1]=0;
    state_008=0;
    for(int side=0;side<2;++side) {
        if(setup->random[side]) {
            cursors[side][0].selection=3;
            cursors[side][1].selection=3;
            setup->sides[side].character_key_00=15;
        } else {
            for(int index=0;index<15;++index) {
                if(setup->sides[side].character_key_00==select_character_ids_61c8[index]) {
                    cursors[side][0].selection=index%4;
                    cursors[side][1].selection=index/4;
                    break;
                }
            }
        }
    }
    if(!setup->random[2]) {
        for(int i=0;i<choice_count;++i) {
            if(choices[i]==setup->stage) {
                stage_cursor.selection=i;
                break;
            }
        }
        if(variants[stage_cursor.selection]!=setup->bgm_id &&
           select_ids_6288[stage_cursor.selection]>=0)
            variant_cursor.selection=1;
    }
    reinterpret_cast<SelectEntryUiEnabledView *>(slots_2cb8[2])->enabled=extras[stage_cursor.selection]>=0;
    setup->difficulty=get_game_config()->difficulty;
    bind_character(0,setup->sides[0].character_key_00);
    bind_character(1,setup->sides[1].character_key_00);
}
}
