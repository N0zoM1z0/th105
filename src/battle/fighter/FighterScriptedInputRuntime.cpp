#include "FighterInputRuntime.hpp"
#include "FighterInputSnapshot.hpp"
#include "battle/collision/Collision.hpp"
#include <deque>
#include <stddef.h>
namespace th105 {
struct ScriptedInputView {
#define SLOT(n) virtual void slot_##n();
 SLOT(00) SLOT(04) SLOT(08) SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
 SLOT(20) SLOT(24) SLOT(28) SLOT(2c) SLOT(30) SLOT(34) SLOT(38) SLOT(3c)
 SLOT(40) SLOT(44) SLOT(48) SLOT(4c) SLOT(50)
#undef SLOT
 virtual void bound_policy();
 virtual void cpu_policy();
 virtual void alternate_policy();
 unsigned char pad_004[0x100];
 signed char facing;
 unsigned char pad_105[0x37];
 short current_action;
 unsigned char pad_13e[0x572];
 void *input_binding;
 int input_horizontal,input_vertical;
 int input_a[6];
 FighterInputSnapshotValues previous_input;
 int released_a[6];
 signed char timer_70c;
 std::deque<short> history_710;
 unsigned state_724;
 unsigned state_728;
 signed char fighter_category;
 void sample();
 void select_scripted();
 void update();
};
extern int g_battle_difficulty;
int __cdecl selector_random_roll(int);
typedef char FacingOffset[offsetof(ScriptedInputView,facing)==0x104?1:-1];
typedef char ActionOffset[offsetof(ScriptedInputView,current_action)==0x13c?1:-1];
typedef char BindingOffset[offsetof(ScriptedInputView,input_binding)==0x6b0?1:-1];
typedef char TimerOffset[offsetof(ScriptedInputView,timer_70c)==0x70c?1:-1];
typedef char HistoryOffset[offsetof(ScriptedInputView,history_710)==0x710?1:-1];
typedef char ModeOffset[offsetof(ScriptedInputView,fighter_category)==0x72c?1:-1];
void ScriptedInputView::update()
{
    if(input_binding) {
        reinterpret_cast<FighterInputRuntimeView *>(this)->update_input();
        short packed=input_a[5]==1;
        packed=(packed<<1)|(input_a[4]==1);
        packed=(packed<<1)|(input_a[3]==1);
        packed=(packed<<1)|(input_a[2]==1);
        packed=(packed<<1)|(input_a[1]==1);
        packed=(packed<<1)|(input_a[0]==1);
        packed=(packed<<1)|(input_vertical>0);
        packed=(packed<<1)|(input_vertical<0);
        packed=(packed<<1)|(input_horizontal*facing>0);
        packed=(packed<<1)|(input_horizontal*facing<0);
        if(current_action>=300 &&
            (input_a[0]==1 || input_a[1]==1 || input_a[2]==1 ||
             input_a[3]==1 || input_a[4]==1 || input_a[5]==1)) {
            previous_input.horizontal=input_horizontal;
            timer_70c=10;
            previous_input.vertical=input_vertical;
            previous_input.buttons[0]=input_a[0]==1;
            previous_input.buttons[1]=input_a[1]==1;
            previous_input.buttons[2]=input_a[2]==1;
            previous_input.buttons[3]=input_a[3]==1;
            previous_input.buttons[4]=input_a[4]==1;
            previous_input.buttons[5]=input_a[5]==1;
        } else if(current_action<300 || timer_70c<=0) {
            previous_input.horizontal=0;
            previous_input.vertical=0;
            previous_input.buttons[0]=0;
            previous_input.buttons[1]=0;
            previous_input.buttons[2]=0;
            previous_input.buttons[3]=0;
            previous_input.buttons[4]=0;
            previous_input.buttons[5]=0;
            timer_70c=0;
        }
        if(timer_70c!=0)--timer_70c;
        history_710.push_back(packed);
        history_710.pop_front();
        bound_policy();
        return;
    }
    switch(fighter_category) {
    case 2: alternate_policy();break;
    case 3: reinterpret_cast<Character *>(this)->update_cpu_input();break;
    default: cpu_policy();break;
    }
    switch(g_battle_difficulty) {
    case 0: if (static_cast<unsigned>(selector_random_roll(100)) >= 90) return; break;
    case 1: if (static_cast<unsigned>(selector_random_roll(100)) >= 50) return; break;
    case 2: if (static_cast<unsigned>(selector_random_roll(100)) >= 25) return; break;
    default: return;
    }
    released_a[0]=0;input_a[0]=0;
    released_a[1]=0;input_a[1]=0;
    released_a[2]=0;input_a[2]=0;
    released_a[3]=0;input_a[3]=0;
    released_a[4]=0;input_a[4]=0;
    released_a[5]=0;input_a[5]=0;
    state_728=0;
}
}
