#include "characters/suika/SuikaActionState.hpp"
// Canonical JP1.06a 0x00598990 Suika Character +0x28 action-state root.
// See docs/SUIKA_ACTION_STATE_2026_10_28.md.

namespace th105 {
void SuikaActionStateView::dispatch_action_state_vslot28() {
    default_center_x=0;default_center_y=80;
    if(word_7a4>0){--word_7a4;if(opponent->health<=0 || health<=0)word_7a4=0;opponent->counter(2,30);}
    if(word_7a6>0){--word_7a6;if(opponent->health<=0 || health<=0)word_7a6=0;damage_taken_multiplier=static_cast<float>(damage_taken_multiplier*0.5);}
    if(hit_stop || opponent->time_stop)return;
    switch(current_action){
case 0:
    landing();if(velocity_x==0.0f)landing_slide=0;idle_motion();break;
case 1:
    landing();idle_motion();if(advance() && !frame_index)set_action_and_finalize(2);return;
case 2:
    landing();idle_motion();break;
case 3:
    landing();idle_motion();if(advance() && !frame_index)set_action_and_finalize(0);return;
case 4:landing();velocity_x=5.5f;break;
case 5:landing();velocity_x=-5.5f;break;
case 6:if(!sequence_index)landing();
if(!sequence_index && !landing_slide)zero_motion();
if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}}
advance();
if(entry(1)){velocity_x=0.0f;velocity_y=16.0f;acceleration_y=0.75f;landing_slide=0;}return;
case 7:if(!sequence_index)landing();
if(!sequence_index && !landing_slide)zero_motion();
if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}}
advance();
if(entry(1)){velocity_x=8.0f;velocity_y=16.0f;acceleration_y=0.75f;landing_slide=0;}return;
case 8:if(!sequence_index)landing();
if(!sequence_index && !landing_slide)zero_motion();
if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}}
advance();
if(entry(1)){velocity_x=-8.0f;velocity_y=16.0f;acceleration_y=0.75f;landing_slide=0;}return;
case 9:
    if(acceleration_y==0.0f)acceleration_y=0.6f;
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
    break;
case 10:
    landing();zero_motion();if(advance()){if(!input_vertical)set_action_and_finalize(0);else set_action_and_finalize(2);}return;
case 197:
    landing();
    if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
    if(entry(1))velocity_x=11.0f;
    if(!sequence_time && !frame_timer && !frame_index){if(sequence_index!=2)return;zero_motion();}
    if(sequence_index==2 && frame_index==5 && !frame_timer)ground_face();return;
case 198:
    landing();
    if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
    if(entry(1))velocity_x=-11.0f;
    if(!sequence_time && !frame_timer && !frame_index){if(sequence_index!=2)return;zero_motion();}
    if(sequence_index==2 && frame_index==5 && !frame_timer)ground_face();return;
case 199:
    landing();if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
    if(!frame_timer && frame_index==11)ground_face();return;
case 200:
    landing();landing_slide=1;advance();
    if(sequence_index==1){
        if(sequence_time%5==0)dash_dust(false);
        if(input_vertical<0){if(input_horizontal*facing>0)set_action_and_finalize(212);else set_action_and_finalize(211);return;}
        ++work_short_0;if(input_horizontal*facing<=0 || work_short_0>60){set_action_and_finalize(204);return;}
    }
    if(!sequence_index && frame_index==3 && !frame_timer){velocity_x=10.0f;dash_effects(false,80.0,true);}return;
case 201:
    landing();landing_slide=1;advance();
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(true);++work_short_0;if((input_horizontal*facing>=0 && work_short_0>=10) || work_short_0>60){set_action_and_finalize(205);return;}}
    if(!sequence_index && frame_index==3 && !frame_timer){velocity_x=-10.0f;dash_effects(true,80.0,true);}return;
case 202:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);
    if(sequence_index==1 && sequence_time>=16){next_sequence_block();flip();return;}
    advance();if(!sequence_index && !frame_timer && frame_index==2){work_short_0=0;velocity_x=11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(false,110.0,true);}
    if(entry(2))flip();return;
case 203:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index<2 && sequence_time%5==0)dash_dust(true);
    if(sequence_index==1 && sequence_time>=16){next_sequence_block();flip();return;}
    advance();if(!sequence_index && !frame_timer && frame_index==2){velocity_x=-11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(true,120.0,false);}
    if(entry(3))flip();return;
case 204:
    landing();decelerate(0.5,true);if(advance()){set_action_and_finalize(0);landing_slide=0;}return;
case 205:
    landing();velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>0.0f){velocity_x=0.0f;landing_slide=0;}
    if(advance()){set_action_and_finalize(0);landing_slide=0;}return;
case 208:if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=0.0f;velocity_y=21.0f;acceleration_y=0.75f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 209:if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=10.0f;velocity_y=16.0f;acceleration_y=0.7f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 210:
if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=-10.0f;velocity_y=16.0f;acceleration_y=0.7f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 211:
if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=3.0f;velocity_y=19.0f;acceleration_y=0.75f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 212:
if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=10.0f;velocity_y=16.0f;acceleration_y=0.7f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 214: {
    if(advance()){set_action_and_finalize(9);return;}
    if(entry(1))event(31);
    if(entry(6)){set_action_and_finalize(9);return;}
    if(input_vertical>0){if(input_horizontal*facing>0)work_short_1=-45;else if(input_horizontal*facing<0)work_short_1=-135;else work_short_1=-90;}
    else if(input_vertical<0){if(input_horizontal*facing>0)work_short_1=45;else if(input_horizontal*facing<0)work_short_1=135;else work_short_1=90;}
    else {if(input_horizontal*facing>0)work_short_1=0;else if(input_horizontal*facing<0)work_short_1=180;}
    if(sequence_index==5 || sequence_index==6)velocity_y-=acceleration_y;
    if(sequence_index>0 && sequence_index<5){
        ++work_short_3;
        work_short_2=static_cast<short>(work_short_1-static_cast<short>(static_cast<int>(work_float_1)));
        if(work_short_2>180)work_short_2=static_cast<short>(work_short_2-360);
        if(work_short_2<-180)work_short_2=static_cast<short>(work_short_2+360);
        // Native flight rates are 1.5 / 0.5, with distinct arithmetic branches.
        if(work_short_2>0){
            if(!weather)work_float_1=static_cast<float>(work_float_1+1.5);
            else work_float_1=static_cast<float>(work_float_1+0.5);
        }
        if(work_short_2<0){
            if(!weather)work_float_1=static_cast<float>(work_float_1-1.5);
            else work_float_1=static_cast<float>(work_float_1-0.5);
        }
        velocity_x=static_cast<float>(suika_cosine(work_float_1)*work_float_0);
        velocity_y=static_cast<float>(suika_sine(work_float_1)*work_float_0);
        if(position_y>680.0f && velocity_y>0.0f)velocity_y=0.0f;
        work_float_0=static_cast<float>(work_float_0+static_cast<double>(0.3f));if(work_float_0>12.0f)work_float_0=12.0f;
        if(!weather)counter(5,1);else counter(10,1);
        rotation_z=-work_float_1;if(velocity_x<0.0f)rotation_z=static_cast<float>(180.0-work_float_1);
        if(velocity_x<0.0f && sequence_index==1)select_sequence(3);
        if(velocity_x>=0.0f && sequence_index==3)select_sequence(1);
        if(velocity_x<0.0f && sequence_index==2)select_sequence(4);
        if(velocity_x>=0.0f && sequence_index==4)select_sequence(2);
        if(sequence_time%5==1){
            effect(125,
                static_cast<float>(suika_cosine(work_float_1)*100.0*facing+position_x),
                static_cast<float>(suika_sine(work_float_1)*100.0+position_y+100.0),
                facing,1);
        }
        // Native duplicates this gate without an intervening write/call.
        if((!input_d && work_short_3>10) || spirit<=0){
            if((!input_d && work_short_3>10) || spirit<=0){
                reset_action_scratch();
                if(sequence_index==1 || sequence_index==2){
                    if(facing==1){
                        if(position_x>opponent->position_x){facing=-1;velocity_x=-velocity_x;select_sequence(6);}
                        else select_sequence(5);
                    }else{
                        if(position_x<opponent->position_x){facing=-facing;velocity_x=-velocity_x;select_sequence(6);}
                        else select_sequence(5);
                    }
                }
                if(sequence_index==3 || sequence_index==4){
                    if(facing==1){
                        if(position_x>opponent->position_x){facing=-1;velocity_x=-velocity_x;select_sequence(5);return;}
                        select_sequence(6);return;
                    }
                    if(position_x<opponent->position_x){facing=-facing;velocity_x=-velocity_x;select_sequence(5);return;}
                    select_sequence(6);return;
                }
                return;
            }
        }
    }
    if(static_cast<unsigned char>(crossed())){
        position_y=suika_surface(this);velocity_y=0.0f;
        if(sequence_index<5){reset_action_scratch();set_action_and_finalize(215);return;}
        set_action_and_finalize(10);zero_motion();return;
    }
    return;
}
case 215:
    landing();
    if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+0.75);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);return;
case 220:if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=0.0f;velocity_y=21.0f;acceleration_y=0.75f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 221:
if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=10.0f;velocity_y=16.0f;acceleration_y=0.7f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 222:
if(!sequence_index)landing();
if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}
if(suika_on_surface(this) || velocity_y>0.0f)graze_time=2;
if(sequence_index>0){velocity_y-=acceleration_y;}
if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
advance();
if(entry(1)){velocity_x=-10.0f;velocity_y=16.0f;acceleration_y=0.7f;landing_slide=0;effect(63,position_x,position_y,facing,1);}return;
case 223:
    landing();landing_slide=1;advance();
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(false);++work_short_0;if((input_horizontal*facing<=0 && work_short_0>9) || work_short_0>60){set_action_and_finalize(204);return;}}
    if(!sequence_index && frame_index==3 && !frame_timer){velocity_x=5.0f;dash_effects(false,80.0,true);}return;
case 224:
    landing();landing_slide=1;advance();
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(true);++work_short_0;if((input_horizontal*facing>=0 && work_short_0>=10) || work_short_0>60){set_action_and_finalize(205);return;}}
    if(!sequence_index && frame_index==3 && !frame_timer){velocity_x=-10.0f;dash_effects(true,80.0,true);}return;
case 225:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index<2 && sequence_time%5==0)dash_dust(true);
    if(advance())set_action_and_finalize(9);
    if(!sequence_index && !frame_timer && frame_index==2){velocity_x=-11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(true,120.0,false);}
    if(entry(3))flip();return;
case 226:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);
    if(advance())set_action_and_finalize(9);
    if(!sequence_index && !frame_timer && frame_index==2){work_short_0=0;velocity_x=11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(false,110.0,true);}
    if(entry(2))flip();return;
case 300:
    landing();if(directional(0))return;decelerate(0.5,true);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==3)velocity_x=4.0f;
    if(!frame_timer && frame_index==4){event(28);landing_slide=0;}return;
case 301:
    landing();if(directional(0))return;if(!input_a)work_flag_0=0;decelerate(0.5,true);
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==3 && work_flag_0){next_sequence_block();effect(62,static_cast<float>(position_x-43*facing),static_cast<float>(position_y+150.0),facing,1);return;}
        if(!frame_timer && frame_index==6){event(29);landing_slide=0;}
    }
    if(sequence_index==1){
        if(!frame_timer && frame_index==2)velocity_x=10.0f;
        if(!frame_timer && frame_index==4){event(29);landing_slide=0;}
    }return;
case 302:
    landing();if(directional(1))return;if(!input_a)work_flag_0=0;
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==3 && work_flag_0){next_sequence_block();effect(62,static_cast<float>(position_x-16*facing),static_cast<float>(position_y+135.0),facing,1);return;}
        if(!frame_timer && frame_index==6){dispatch_character_wave_handle(0);float p[3]={0.0f,0.0f,0.0f};spawn_offset(848,0,0.0,p,3);}
    }
    if(sequence_index==1 && !frame_timer && frame_index==4){dispatch_character_wave_handle(0);float p[3]={0.0f,0.0f,3.0f};spawn_offset(848,0,0.0,p,3);}return;
case 303:
    landing();if(directional(0))return;if(!input_a)work_flag_0=0;if(landing_slide>0)decelerate(static_cast<double>(0.6f),true);
    if(advance())set_action_and_finalize(2);if(entry(1)){set_action_and_finalize(2);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==3){event(28);velocity_x=8.0f;landing_slide=0;}
        if(frame_index>=3)decelerate(static_cast<double>(0.8f),false);
    }
    if(sequence_index==1){
        if(!frame_timer && frame_index==2){
            dispatch_character_wave_handle(1);layout(5.0f);float p[3]={0.0f,0.0f,4.0f};spawn_offset(848,175,85.0,p,3);
            p[0]=-10.0f;p[2]=2.0f;spawn_offset(848,175,85.0,p,3);velocity_x=9.5f;landing_slide=0;
        }
        if(frame_index>=2)decelerate(0.5,false);
    }return;
case 304:
    landing();if(directional(1))return;if(!input_a)work_flag_0=0;if(landing_slide>0)decelerate(static_cast<double>(0.6f),true);
    if(advance())set_action_and_finalize(2);if(entry(1)){set_action_and_finalize(2);return;}
    if(!sequence_index){
        if(frame_index>=6)decelerate(0.5,false);
        if(!frame_timer && frame_index==4){
            if(work_flag_0){next_sequence_block();effect(62,static_cast<float>(34*facing+position_x),static_cast<float>(position_y+40.0),facing,1);return;}
            velocity_x=15.0f;landing_slide=0;event(29);
        }
    }
    if(sequence_index==1){if(frame_index>=3)decelerate(0.5,false);if(!frame_timer && frame_index==1){velocity_x=22.5f;landing_slide=0;event(29);}}return;
case 305:
    landing();if(directional(0))return;if(frame_index>16)decelerate(static_cast<double>(0.6f),false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==5)event(28);
    if(!frame_timer && frame_index==16){event(29);collision_result=0;}return;
case 306:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);if(!frame_timer && frame_index==5)event(28);return;
case 307:
    if(!input_a)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(frame_index>=3){velocity_x=static_cast<float>(velocity_x+static_cast<double>(0.2f));if(velocity_x>-2.0f)velocity_x=-2.0f;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index && !frame_timer && frame_index==3){
        dispatch_character_wave_handle(1);layout(5.0f);float p[3]={0.0f,0.0f,1.0f};spawn_offset(848,154,62.0,p,3);p[0]=10.0f;p[2]=2.0f;spawn_offset(848,154,62.0,p,3);
        velocity_x=-12.5f;velocity_y=6.0f;acceleration_y=0.5f;
    }return;
case 308:
    if(!input_a)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);velocity_y=0.0f;acceleration_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_time){if(frame_timer)return;if(!frame_index && sequence_index==1){set_action_and_finalize(9);return;}}
    if(!frame_timer && frame_index==6){velocity_x=-4.0f;velocity_y=7.0f;acceleration_y=0.5f;event(29);}return;
case 309:
    if(!input_a)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index){
        if(!frame_timer && frame_index==5){if(velocity_y<0.0f)velocity_y=0.0f;acceleration_y=-0.2f;}
        if(!sequence_index){if(frame_timer)return;if(frame_index==5 || frame_index==7 || frame_index==9 || frame_index==11){event(27);collision_result=0;remaining_hits=1;}}
        if(!frame_timer && frame_index==13)acceleration_y=0.5f;
    }return;
case 310:
    if(collision_result){++work_short_0;if(work_short_0>5){collision_result=0;work_short_0=0;}}
    if(sequence_index==1){
        if(!sequence_time)velocity_x=15.0f;if(sequence_time%8==0)event(27);
        if(collision_result){++work_short_0;if(work_short_0>5){collision_result=0;work_short_0=0;}}
        if(sequence_time>30){next_sequence_block();velocity_y=6.0f;velocity_x=static_cast<float>(velocity_x*0.5);}
    }
    if(sequence_index==2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;position_y=suika_surface(this);set_action_and_finalize(9);return;}}
    if(advance())set_action_and_finalize(9);return;
case 320:
    landing();if(directional(0))return;if(frame_index>1)decelerate(2.0,false);
    if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==5){event(28);landing_slide=0;}return;
case 321:
    landing();if(directional(1))return;if(frame_index>3)decelerate(0.5,false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==3){landing_slide=0;velocity_x=16.5f;}
    if(!frame_timer && frame_index==6)velocity_x=0.0f;
    if(!frame_timer && frame_index==6)event(29);return;
case 322:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(3);velocity_y=0.0f;acceleration_y=0.0f;position_y=suika_surface(this);}}
    if(sequence_index==3)decelerate(static_cast<double>(0.8f),true);
    if(advance())set_action_and_finalize(0);
    if(entry(1)){event(29);velocity_x=15.0f;velocity_y=6.0f;acceleration_y=0.9f;}return;
case 330:
    if(frame_index>=7)velocity_y-=acceleration_y;else velocity_y=static_cast<float>(velocity_y-0.5);
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);if(!frame_timer && frame_index==4)event(28);return;
case 331:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    switch(sequence_index){case 1:{
        if(collision_result && remaining_hits>0){++work_short_0;if(work_short_0>5){work_short_0=0;collision_result=0;}}
        if(sequence_time%6==0)event(28);
        if(sequence_time>=25){next_sequence_block();remaining_hits=1;collision_result=0;velocity_y=10.0f;velocity_x=7.0f;acceleration_y=0.75f;return;}
    }break; case 2:{if(!frame_timer && frame_index==2)event(29);}
    break; case 3: if(sequence_time==45){set_action_and_finalize(9);return;} break;}
    if(advance())set_action_and_finalize(9);if(entry(4))acceleration_y=0.5f;return;
case 400:
    landing();if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==4 && work_flag_0){next_sequence_block();effect(62,static_cast<float>(position_x-40*facing),static_cast<float>(position_y+70.0),facing,1);return;}
        if(!frame_timer && frame_index==6){float p[3]={15.0f,10.0f,0.0f};spawn_offset(800,85,100.0,p,3);counter(200,45);charge_card_gauge(30);collision_result=1;dispatch_character_wave_handle(2);}
    }
    if(sequence_index==1 && !frame_timer && (frame_index==3 || frame_index==8 || frame_index==13)){
        if(frame_index==3){counter(200,45);charge_card_gauge(30);}float p[3]={15.0f,10.0f,0.0f};spawn_offset(800,85,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);
    }return;
case 401:
    landing();if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){counter(200,45);charge_card_gauge(30);aim_float(-20.0f,20.0f);float p[3]={work_float_2,30.0f,3.0f};spawn_offset(800,85,100.0,p,3);collision_result=1;dispatch_character_wave_handle(3);}
    if(sequence_index==1 && !frame_timer && frame_index==3){counter(200,45);charge_card_gauge(30);aim_float(-20.0f,20.0f);float p[3]={work_float_2,30.0f,3.0f};spawn_offset(800,85,100.0,p,3);p[0]=static_cast<float>(work_float_2+10.0);spawn_offset(800,85,100.0,p,3);p[0]=static_cast<float>(work_float_2-10.0);spawn_offset(800,85,100.0,p,3);collision_result=1;dispatch_character_wave_handle(3);}return;
case 402:
    landing();if(!input_b)work_flag_0=0;if(landing_slide>0)decelerate(static_cast<double>(0.6f),true);
    if(advance())set_action_and_finalize(2);if(entry(1)){set_action_and_finalize(2);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==2 && work_flag_0){next_sequence_block();effect(62,static_cast<float>(28*facing+position_x),static_cast<float>(position_y+57.0),facing,1);return;}
        if(!frame_timer && frame_index==3){event(29);landing_slide=0;}
        if(!frame_timer && frame_index==4){counter(200,45);charge_card_gauge(30);dispatch_character_wave_handle(1);effect(58,static_cast<float>(198*facing+position_x),0.0f,facing,-1);layout(4.0f);}
    }
    if(sequence_index==1){
        if(!frame_timer && frame_index==1)velocity_x=10.0f;
        if(!frame_timer && frame_index==2){event(29);landing_slide=0;}
        if(!frame_timer && frame_index==3){
            velocity_x=0.0f;dispatch_character_wave_handle(1);counter(200,45);charge_card_gauge(30);effect(58,static_cast<float>(198*facing+position_x),0.0f,facing,-1);layout(7.0f);
            float p[3]={0.0f,0.0f,7.0f};spawn_offset(800,210,0.0,p,3);float n=0.0f;
            do{p[0]=static_cast<float>((n*60.0-20.0)+static_cast<float>(suika_random(40)));p[1]=static_cast<float>(static_cast<float>(suika_random(8))+30.0);p[2]=1.0f;
               if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;
               spawn_offset(811,40,0.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);
            }while(n<6.0f);
        }
        decelerate(static_cast<double>(0.7f),false);
    }return;
case 404:
    if(sequence_index==2)landing();if(sequence_index<2 && !input_b)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed()) && sequence_index<2){select_sequence(2);byte_47f=0;position_y=suika_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}if(entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==4 && work_flag_0){next_sequence_block();effect(62,static_cast<float>(position_x-35*facing),static_cast<float>(position_y+80.0),facing,1);return;}
        if(!frame_timer && frame_index==6){counter(200,45);charge_card_gauge(30);float p[3]={15.0f,10.0f,0.0f};spawn_offset(800,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==9)acceleration_y=0.5f;
    }
    if(sequence_index==1 && !frame_timer){
        if(frame_index==3 || frame_index==8 || frame_index==13){if(frame_index==3){counter(200,45);charge_card_gauge(30);}float p[3]={15.0f,10.0f,0.0f};spawn_offset(800,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==16)acceleration_y=0.5f;
    }return;
case 405:
    if(sequence_index==2)landing();if(sequence_index<2 && !input_b)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed()) && sequence_index<2){select_sequence(2);byte_47f=0;position_y=suika_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(0);if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer){
        if(!frame_timer && frame_index==6){counter(200,45);charge_card_gauge(30);aim_float(-20.0f,20.0f);float p[3]={work_float_2,30.0f,3.0f};spawn_offset(800,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(3);}
        if(!frame_timer && frame_index==9)acceleration_y=0.5f;
    }
    if(sequence_index==1 && !frame_timer){
        if(frame_index==3){counter(200,45);charge_card_gauge(30);aim_float(-20.0f,20.0f);float p[3]={work_float_2,30.0f,3.0f};spawn_offset(800,50,100.0,p,3);p[0]=static_cast<float>(work_float_2+10.0);spawn_offset(800,50,100.0,p,3);p[0]=static_cast<float>(work_float_2-10.0);spawn_offset(800,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(3);}
        if(!frame_timer && frame_index==6)acceleration_y=0.5f;
    }return;
case 406:
    if(sequence_index==2)landing();if(sequence_index<2 && !input_b)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed()) && sequence_index<2){select_sequence(2);byte_47f=0;position_y=suika_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(0);if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==4 && work_flag_0){next_sequence_block();effect(62,static_cast<float>(position_x-40*facing),static_cast<float>(position_y+70.0),facing,1);return;}
        if(!frame_timer && frame_index==6){counter(200,45);charge_card_gauge(30);float p[3]={15.0f,10.0f,0.0f};spawn_offset(800,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==9)acceleration_y=0.5f;
    }
    if(sequence_index==1 && !frame_timer){
        if(frame_index==3 || frame_index==8 || frame_index==13){if(frame_index==3){counter(200,45);charge_card_gauge(30);}float p[3]={15.0f,10.0f,0.0f};spawn_offset(800,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==16)acceleration_y=0.5f;
    }return;
case 408:
    landing();
    if(frame_index>=9)velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.7f));
    else{velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<10.0f)velocity_x=10.0f;}
    if(velocity_x<0.0f)velocity_x=0.0f;
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==4)velocity_x=15.0f;if(!frame_timer){if(frame_index==6)event(29);if(!frame_timer && (frame_index==7 || frame_index==8 || frame_index==9))collision_result=0;}}return;
case 409:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=suika_surface(this);return;}
    if(advance())set_action_and_finalize(9);return;
case 410:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){counter(200,60);charge_card_gauge(50);float p[3]={10.0f,8.0f,0.0f};spawn_offset(801,85,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
    if(sequence_index==1 && !frame_timer && frame_index==3){counter(200,60);charge_card_gauge(50);float p[3]={10.0f,8.0f,0.0f};spawn_offset(801,85,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
    return;
case 411:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){counter(200,60);charge_card_gauge(50);float p[3]={30.0f,8.0f,0.0f};spawn_offset(801,85,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
    if(sequence_index==1 && !frame_timer && frame_index==3){counter(200,60);charge_card_gauge(50);float p[3]={30.0f,8.0f,0.0f};spawn_offset(801,85,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
    return;
case 412:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(2);if(entry(1)){set_action_and_finalize(2);return;}
    if(!sequence_index && !frame_timer && frame_index==3){counter(200,60);charge_card_gauge(50);float p[3]={10.0f,17.5f,0.0f};spawn_offset(801,18,88.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
    return;
case 414:
    if(sequence_index==2)landing();if(sequence_index<2 && !input_b)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed()) && sequence_index<2){select_sequence(2);byte_47f=0;position_y=suika_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(0);if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer){
        if(frame_index==6){counter(200,60);charge_card_gauge(50);float p[3]={10.0f,8.0f,0.0f};spawn_offset(801,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==9)acceleration_y=0.5f;
    }
    if(sequence_index==1 && !frame_timer){
        if(frame_index==3){counter(200,60);charge_card_gauge(50);float p[3]={10.0f,8.0f,0.0f};spawn_offset(801,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==7)acceleration_y=0.5f;
    }return;
case 415:
    if(sequence_index==2)landing();if(sequence_index<2 && !input_b)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed()) && sequence_index<2){select_sequence(2);byte_47f=0;position_y=suika_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(0);if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer){
        if(frame_index==6){counter(200,60);charge_card_gauge(50);float p[3]={30.0f,8.0f,0.0f};spawn_offset(801,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==9)acceleration_y=0.5f;
    }
    if(sequence_index==1 && !frame_timer){
        if(frame_index==3){counter(200,60);charge_card_gauge(50);float p[3]={30.0f,8.0f,0.0f};spawn_offset(801,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==7)acceleration_y=0.5f;
    }return;
case 416:
    if(sequence_index==2)landing();if(sequence_index<2 && !input_b)work_flag_0=0;
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed()) && sequence_index<2){select_sequence(2);byte_47f=0;position_y=suika_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(0);if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer){
        if(frame_index==6){counter(200,60);charge_card_gauge(50);float p[3]={10.0f,0.0f,0.0f};spawn_offset(801,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==9)acceleration_y=0.5f;
    }
    if(sequence_index==1 && !frame_timer){
        if(frame_index==3){counter(200,60);charge_card_gauge(50);float p[3]={10.0f,0.0f,0.0f};spawn_offset(801,50,100.0,p,3);collision_result=1;dispatch_character_wave_handle(2);}
        if(!frame_timer && frame_index==7)acceleration_y=0.5f;
    }return;
case 418:
    if(!sequence_index || sequence_index==5)landing();
    if(sequence_index==2 && sequence_time%15==0)event(28);
    if(sequence_index<5){
        velocity_y-=acceleration_y;
        if((sequence_index==1 || sequence_index==2) && collision_result!=0 && collision_result!=3){select_sequence(3);velocity_x=-3.0f;velocity_y=13.0f;acceleration_y=0.75f;collision_result=1;return;}
        if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;acceleration_y=0.0f;position_y=suika_surface(this);select_sequence(5);return;}
    }
    if(sequence_index==5){
        if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-1.0);if(velocity_x<0.0f)velocity_x=0.0f;}
        if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+1.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    }
    if(advance())set_action_and_finalize(0);if(entry(1)){velocity_x=12.0f;velocity_y=9.0f;acceleration_y=0.5f;}return;
case 500:
    landing();skill_index=0;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);
    if(entry(3) || entry(4)){set_action_and_finalize(0);return;}
    if(sequence_index==1){
        if(work_short_0>=14 && (!work_flag_0 || work_short_0>=120)){
            if(skill_level_0<=1){next_sequence_block();return;}
            if(skill_level_0==2 || skill_level_0==3){select_sequence(3);return;}
            if(skill_level_0>=4){select_sequence(4);return;}
        }
        if(work_short_0==30){effect(62,static_cast<float>(position_x-5*facing),static_cast<float>(position_y+90.0),facing,1);work_short_1=1;}
        ++work_short_0;
    }
    if((sequence_index==2 || sequence_index==3 || sequence_index==4) && !frame_timer && frame_index==2){
        if(work_short_1==1){float p[4]={0.0f,25.0f,0.0f,120.0f};spawn_offset(810,140,70.0,p,4);
            effect(128,static_cast<float>(200*facing+position_x),position_y,facing,-1);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(10);layout(12.0f);}
        else{float p[4]={0.0f,8.0f,0.0f,static_cast<float>(skill_level_0*5.0+15.0)};spawn_offset(810,140,70.0,p,4);
            effect(128,static_cast<float>(200*facing+position_x),position_y,facing,-1);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(10);layout(8.0f);}
    }return;
case 501:
    landing();skill_index=0;if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);
    if(entry(3)){set_action_and_finalize(0);return;}
    if(entry(4)){set_action_and_finalize(0);return;}
    if(sequence_index==1){
        if(work_short_0>=14 && (!work_flag_0 || work_short_0>=120)){
            if(skill_level_0<=1){next_sequence_block();return;}
            if(skill_level_0==2 || skill_level_0==3){select_sequence(3);return;}
            if(skill_level_0>=4){select_sequence(4);return;}
        }
        if(work_short_0==30){effect(62,static_cast<float>(13*facing+position_x),static_cast<float>(position_y+142.0),facing,1);work_short_1=1;}
        ++work_short_0;
    }
    if((sequence_index==2 || sequence_index==3 || sequence_index==4) && !frame_timer && frame_index==4){
        if(work_short_1==1){float p[4]={-60.0f,25.0f,4.0f,120.0f};spawn_offset(810,80,166.0,p,4);
            effect(128,static_cast<float>(200*facing+position_x),position_y,facing,-1);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(10);layout(12.0f);}
        else{float p[4]={-60.0f,8.0f,4.0f,static_cast<float>(skill_level_0*5.0+15.0)};spawn_offset(810,80,166.0,p,4);
            effect(128,static_cast<float>(200*facing+position_x),position_y,facing,-1);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(10);layout(8.0f);}
    }return;
case 505:
    landing();skill_index=4;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,7.0f};spawn_offset(815,-10,250.0,p,3);counter(200,120);charge_card_gauge(50);}
    if(sequence_index==1){if(work_short_0>=0 && (!work_flag_0 || work_short_0>=180)){next_sequence_block();return;}++work_short_0;}
    if(sequence_index==2 && !frame_timer && frame_index==2)release_fragments811();return;
case 506:
    landing();skill_index=4;if(!input_c)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,7.0f};spawn_offset(815,-10,250.0,p,3);counter(200,120);charge_card_gauge(50);}
    if(sequence_index==1){if(work_short_0>=0 && (!work_flag_0 || work_short_0>=180)){next_sequence_block();return;}++work_short_0;}
    if(sequence_index==2 && !frame_timer && frame_index==2)release_fragments811();return;
case 507:
    if(sequence_index==3)landing();skill_index=4;if(!input_b)work_flag_0=0;
    if(sequence_index<=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);select_sequence(3);}}
    if(advance()){set_action_and_finalize(0);return;}if(entry(3)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,7.0f};spawn_offset(815,-10,250.0,p,3);counter(200,120);charge_card_gauge(50);}
    if(sequence_index==1){if(work_short_0>=0 && (!work_flag_0 || work_short_0>=180)){next_sequence_block();return;}++work_short_0;}
    if(sequence_index==2){
        if(!frame_timer && frame_index==2){release_fragments811();acceleration_y=0.5f;velocity_x=-6.0f;velocity_y=7.5f;}
        if(!frame_timer && frame_index==8)acceleration_y=0.5f;
    }return;
case 508:
    if(sequence_index==3)landing();skill_index=4;if(!input_c)work_flag_0=0;
    if(sequence_index<=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);select_sequence(3);}}
    if(advance()){set_action_and_finalize(0);return;}if(entry(3)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,7.0f};spawn_offset(815,-10,250.0,p,3);counter(200,120);charge_card_gauge(50);}
    if(sequence_index==1){if(work_short_0>=0 && (!work_flag_0 || work_short_0>=180)){next_sequence_block();return;}++work_short_0;}
    if(sequence_index==2){
        if(!frame_timer && frame_index==2){release_fragments811();acceleration_y=0.5f;velocity_x=-6.0f;velocity_y=7.5f;}
        if(!frame_timer && frame_index==8)acceleration_y=0.5f;
    }return;
case 520:
    if(!sequence_index || sequence_index==6)landing();skill_index=1;
    velocity_y-=acceleration_y;
    if(sequence_index==4 || sequence_index==5){velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>-5.0f)velocity_x=-5.0f;}
    if(static_cast<unsigned char>(crossed())){
        if(sequence_index==3){dispatch_character_wave_handle(12);layout(6.0f);select_sequence(4);position_y=suika_surface(this);velocity_x=-12.5f;velocity_y=5.5f;acceleration_y=0.35f;impact_fragments811();return;}
        if(sequence_index==4 || sequence_index==5){select_sequence(6);position_y=suika_surface(this);zero_motion();return;}
    }
    if(advance())set_action_and_finalize(0);
    if(entry(1)){velocity_x=3.0f;velocity_y=12.5f;acceleration_y=0.25f;}
    if(entry(3)){velocity_x=18.0f;velocity_y=-18.0f;dispatch_character_wave_handle(11);counter(200,120);charge_card_gauge(50);}return;
case 521:
    if(!sequence_index || sequence_index==6)landing();skill_index=1;
    velocity_y-=acceleration_y;
    if(sequence_index==4 || sequence_index==5){velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>-5.0f)velocity_x=-5.0f;}
    if(static_cast<unsigned char>(crossed())){
        if(sequence_index==3){dispatch_character_wave_handle(12);layout(6.0f);select_sequence(4);position_y=suika_surface(this);velocity_x=-12.5f;velocity_y=5.5f;acceleration_y=0.35f;impact_fragments811();return;}
        if(sequence_index==4 || sequence_index==5){select_sequence(6);position_y=suika_surface(this);zero_motion();return;}
    }
    if(advance())set_action_and_finalize(0);
    if(entry(1)){velocity_x=8.0f;velocity_y=12.5f;acceleration_y=0.25f;}
    if(entry(3)){velocity_x=18.0f;velocity_y=-18.0f;dispatch_character_wave_handle(11);counter(200,120);charge_card_gauge(50);}return;
case 522:
    if(sequence_index==5)landing();skill_index=1;
    velocity_y-=acceleration_y;
    if(sequence_index==3 || sequence_index==4){velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>-5.0f)velocity_x=-5.0f;}
    if(static_cast<unsigned char>(crossed())){
        if(sequence_index==2){dispatch_character_wave_handle(12);layout(6.0f);select_sequence(3);position_y=suika_surface(this);velocity_x=-12.5f;velocity_y=5.5f;acceleration_y=0.35f;impact_fragments811();return;}
        if(sequence_index==3 || sequence_index==4){select_sequence(5);position_y=suika_surface(this);zero_motion();return;}
    }
    if(advance())set_action_and_finalize(0);
    if(entry(2)){velocity_x=18.0f;velocity_y=-18.0f;dispatch_character_wave_handle(11);counter(200,120);charge_card_gauge(50);}return;
case 523:
    if(sequence_index==5)landing();skill_index=1;
    velocity_y-=acceleration_y;
    if(sequence_index==3 || sequence_index==4){velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>-5.0f)velocity_x=-5.0f;}
    if(static_cast<unsigned char>(crossed())){
        if(sequence_index==2){dispatch_character_wave_handle(12);layout(6.0f);select_sequence(3);position_y=suika_surface(this);velocity_x=-12.5f;velocity_y=5.5f;acceleration_y=0.35f;impact_fragments811();return;}
        if(sequence_index==3 || sequence_index==4){select_sequence(5);position_y=suika_surface(this);zero_motion();return;}
    }
    if(advance())set_action_and_finalize(0);
    if(entry(2)){velocity_x=18.0f;velocity_y=-18.0f;dispatch_character_wave_handle(11);counter(200,120);charge_card_gauge(50);}return;
case 525:
    landing();skill_index=5;if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==6){
        layout(8.0f);float p[3];p[2]=2.0f;float n=0.0f;
        do{p[0]=static_cast<float>((n*60.0-20.0)+static_cast<float>(suika_random(40)));p[1]=static_cast<float>(static_cast<float>(suika_random(8))+30.0);
           if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;
           spawn_offset(816,103,0.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);
        }while(n<6.0f);
        p[2]=3.0f;spawn_offset(816,103,0.0,p,3,-1);p[2]=0.0f;
        float limit=static_cast<float>(skill_level_5+5.0);float m=0.0f;double count=limit;
        if(0.0<limit){do{p[0]=static_cast<float>(-static_cast<float>(suika_random(80))-20.0);p[1]=static_cast<float>(static_cast<float>(suika_random(18))+7.0);
            if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;
            spawn_offset(816,103,0.0,p,3);m=static_cast<float>(m+1.0);
        }while(m<count);}
        effect(127,position_x,position_y,facing,-1);dispatch_character_wave_handle(18);counter(200,120);charge_card_gauge(50);
    }return;
case 526:
    landing();skill_index=5;if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==6){
        layout(8.0f);float p[3];p[2]=2.0f;float n=0.0f;
        do{p[0]=static_cast<float>((n*60.0-20.0)+static_cast<float>(suika_random(40)));p[1]=static_cast<float>(static_cast<float>(suika_random(8))+30.0);
           if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;
           spawn_offset(816,103,0.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);
        }while(n<6.0f);
        p[2]=3.0f;spawn_offset(816,103,0.0,p,3,-1);p[2]=0.0f;
        float limit=static_cast<float>(skill_level_5+7.0);float m=0.0f;double count=limit;
        if(0.0<limit){do{p[0]=static_cast<float>(-static_cast<float>(suika_random(80))-20.0);p[1]=static_cast<float>(static_cast<float>(suika_random(20))+10.0);
            if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;
            spawn_offset(816,103,0.0,p,3);m=static_cast<float>(m+1.0);
        }while(m<count);}
        effect(127,position_x,position_y,facing,-1);dispatch_character_wave_handle(18);counter(200,120);charge_card_gauge(50);
    }return;
case 530:
    landing();skill_index=9;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==7){collision_result=1;layout(8.0f);float p[3]={-80.0f,25.0f,0.0f};spawn_offset(821,100,0.0,p,3);effect(127,position_x,position_y,facing,-1);dispatch_character_wave_handle(23);counter(200,120);charge_card_gauge(50);}return;
case 531:
    landing();skill_index=9;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==7){collision_result=1;layout(8.0f);float p[3]={-70.0f,35.0f,0.0f};spawn_offset(821,100,0.0,p,3);effect(127,position_x,position_y,facing,-1);dispatch_character_wave_handle(23);counter(200,120);charge_card_gauge(50);}return;
case 540:
    landing();skill_index=2;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){
        charge_card_gauge(50);counter(200,120);collision_result=1;float p[3];p[2]=0.0f;
        for(int n=0;n<skill_level_2+6;++n){
            p[0]=static_cast<float>(static_cast<float>(static_cast<float>(suika_random(50))*static_cast<double>(0.1f))+5.0);
            p[1]=static_cast<float>(static_cast<float>(suika_random(14))-7.0);
            spawn_offset(812,43,116.0,p,3);
        }dispatch_character_wave_handle(13);
    }return;
case 541:
    landing();skill_index=2;if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){
        charge_card_gauge(50);counter(200,120);collision_result=1;float p[3];p[2]=2.0f;
        for(int n=0;n<skill_level_2+6;++n){
            p[0]=static_cast<float>(-static_cast<float>(suika_random(45))-10.0);p[1]=static_cast<float>(suika_random(6)+6u);
            spawn_offset(812,43,116.0,p,3);
        }dispatch_character_wave_handle(13);
    }return;
case 545:
    skill_index=6;if(!input_b)work_flag_0=0;
    if(sequence_index>=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=suika_surface(this);return;}}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index){
        if(!frame_timer && frame_index==3){charge_card_gauge(50);counter(200,120);work_float_2=static_cast<float>(suika_random(45));work_float_0=10.0f;work_float_1=15.0f;collision_result=1;dispatch_character_wave_handle(19);}
        if(frame_index>=2){if(sequence_time%2==0)mist817();if(frame_index==3){if(color_alpha>=15)color_alpha-=15;else color_alpha=0;}}
    }
    if(sequence_index==1){
        if(sequence_time%2==0)mist817();
        if(!work_short_0){work_float_0+=work_float_1;work_float_1=static_cast<float>(work_float_1-0.75);if(work_float_1<=0.0f){work_float_1=0.0f;work_short_0=1;}}
        if(work_short_0==1){
            work_float_1=static_cast<float>(work_float_1+static_cast<double>(0.15f));work_float_0-=work_float_1;
            if(work_float_0<=0.0f){
                color_alpha=255;dispatch_character_wave_handle(20);work_float_0=0.0f;next_sequence_block();velocity_x=static_cast<float>(velocity_x*static_cast<double>(0.3f));velocity_y=12.0f;acceleration_y=0.5f;
                if(skill_level_6>=4){
                    float p[3];float n=0.0f;do{p[0]=static_cast<float>(n*60.0);p[1]=15.0f;p[2]=3.0f;spawn_offset(817,0,100.0,p,3);n=static_cast<float>(n+1.0);}while(n<6.0f);
                    n=0.0f;do{p[0]=static_cast<float>(n*60.0+30.0);p[1]=17.5f;p[2]=3.0f;spawn_offset(817,0,100.0,p,3);n=static_cast<float>(n+1.0);}while(n<6.0f);return;
                }
                if(skill_level_6<2)return;
                float p[3];float n=0.0f;do{p[0]=static_cast<float>(n*60.0);p[1]=15.0f;p[2]=3.0f;spawn_offset(817,0,100.0,p,3);n=static_cast<float>(n+1.0);}while(n<6.0f);return;
            }
        }steer_cloud(static_cast<double>(0.05f));
    }return;
case 546:
    skill_index=6;if(!input_b)work_flag_0=0;
    if(sequence_index>=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=suika_surface(this);return;}}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index && !frame_timer && frame_index==3){
        charge_card_gauge(50);counter(200,120);work_float_2=static_cast<float>(suika_random(45));work_float_0=10.0f;work_float_1=15.0f;collision_result=1;dispatch_character_wave_handle(19);
        float n=0.0f;do{float p[3]={static_cast<float>(n*45.0+work_float_2),0.0f,0.0f};spawn_offset(817,0,100.0,p,3);n=static_cast<float>(n+1.0);}while(n<8.0f);
    }
    if(sequence_index==1){
        if(!work_short_0){work_float_0+=work_float_1;work_float_1=static_cast<float>(work_float_1-0.75);if(work_float_1<=0.0f){work_float_1=0.0f;work_short_0=1;}}
        if(work_short_0==1){work_float_1=static_cast<float>(work_float_1+static_cast<double>(0.1f));work_float_0-=work_float_1;
            if(work_float_0<=0.0f){dispatch_character_wave_handle(20);work_float_0=0.0f;next_sequence_block();zero_motion();
                float n=0.0f;do{float p[3]={static_cast<float>(n*45.0),15.0f,3.0f};spawn_offset(817,0,100.0,p,3);n=static_cast<float>(n+1.0);}while(n<8.0f);return;
            }
        }steer_cloud(static_cast<double>(0.1f));
    }
    if(sequence_index==2 && !frame_timer && frame_index==6)acceleration_y=0.5f;return;
case 547:
    if(sequence_index==2)landing();skill_index=2;
    if(sequence_index<2){velocity_y-=acceleration_y;double predicted=static_cast<double>(velocity_y)+position_y;if(suika_surface(this)>=predicted && velocity_y<0.0f){zero_motion();select_sequence(2);position_y=suika_surface(this);return;}}
    if(sequence_index<=1 && !input_b)work_flag_0=0;if(advance())set_action_and_finalize(9);if(entry(1)){set_action_and_finalize(9);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==8 && work_flag_0==1){next_sequence_block();return;}
        if(!frame_timer && frame_index==6){collision_result=1;dispatch_character_wave_handle(7);velocity_x=-4.0f;velocity_y=8.0f;acceleration_y=0.5f;spawn_offset(816,30,62.0,0,0);counter(200,120);charge_card_gauge(50);}
    }return;
case 560:
    landing();skill_index=3;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){float p[3]={7.0f,6.0f,0.0f};spawn_offset(813,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}
    if(sequence_index==1 && !frame_timer && frame_index==3){float p[3]={7.0f,6.0f,3.0f};spawn_offset(813,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}return;
case 561:
    landing();skill_index=3;if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){float p[3]={15.0f,6.0f,0.0f};spawn_offset(813,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}
    if(sequence_index==1 && !frame_timer && frame_index==3){float p[3]={15.0f,6.0f,3.0f};spawn_offset(813,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}return;
case 562:
    if(sequence_index==5)landing();skill_index=3;
    velocity_y-=acceleration_y;
    {double predicted=static_cast<double>(velocity_y)+position_y;if(suika_surface(this)>=predicted && velocity_y<0.0f && sequence_index<5){select_sequence(5);acceleration_y=0.0f;byte_47f=0;position_y=suika_surface(this);zero_motion();return;}}
    if(sequence_index<2 && !input_c)work_flag_0=0;shot808_burst(true,true);
    if(advance())set_action_and_finalize(0);if(entry(5)){set_action_and_finalize(9);return;}
    if(sequence_index==1 && sequence_time>4 && (!work_flag_0 || sequence_time>25))next_sequence_block();
    if(entry(1)){if(work_flag_0==1)effect(62,static_cast<float>(position_x-23*facing),static_cast<float>(position_y+107.0),facing,1);float p[3]={0.0f,0.0f,4.0f};spawn_offset(808,-23,107.0,p,3);}
    if(sequence_index==2 && frame_index==2 && !frame_timer){work_short_0=1;counter(200,120);}
    if(sequence_index==3 && ((sequence_time>10 && !work_flag_0) || sequence_time>25))next_sequence_block();
    if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;return;
case 565:
    landing();skill_index=7;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){float p[3]={7.0f,10.0f,0.0f};spawn_offset(818,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}
    if(sequence_index==1 && !frame_timer && frame_index==3){float p[3]={7.0f,10.0f,3.0f};spawn_offset(818,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}return;
case 566:
    landing();skill_index=7;if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){float p[3]={15.0f,10.0f,0.0f};spawn_offset(818,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}
    if(sequence_index==1 && !frame_timer && frame_index==3){float p[3]={15.0f,10.0f,3.0f};spawn_offset(818,100,85.0,p,3);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);}return;
case 599:
    if(work_short_0>0 && frame_index<7 && work_short_0<12){
        work_short_2=static_cast<short>(suika_random_u32()%35u);
        float p[3];p[0]=static_cast<float>(-20-work_short_2);p[1]=static_cast<float>(static_cast<short>(static_cast<short>(suika_random_u32()%5u)+10));p[2]=0.0f;
        spawn(807,static_cast<float>((work_short_0+1)*facing*20+static_cast<double>(position_x)),position_y,facing,1,p,3);
        p[0]=static_cast<float>(suika_random_u32()%360u);p[1]=0.0f;p[2]=1.0f;
        spawn(801,static_cast<float>((work_short_0+1)*facing*20+static_cast<double>(position_x)),position_y,facing,1,p,3);
        if(work_short_0==1){dispatch_character_wave_handle(0);counter(200,120);}++work_short_0;
    }
    if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==5)work_short_0=1;return;
case 600:
    if(!sequence_index || sequence_index==5)landing();texture(5,2);
    if(sequence_index==2){velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.4f));if(velocity_y<1.0f)velocity_y=1.0f;++work_short_0;if(work_short_0>=70){next_sequence_block();return;}}
    if(sequence_index==3 || sequence_index==4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(5);position_y=suika_surface(this);zero_motion();return;}}
    if(advance())set_action_and_finalize(0);
    if(entry(1)){spell_flash(0,100.0,2);float p[3]={0.0f,0.0f,0.0f};spawn_offset(850,0,100.0,p,3);dispatch_character_wave_handle(50);velocity_y=10.0f;}
    if(sequence_index==3 && !frame_timer && frame_index==2){velocity_y=6.0f;velocity_x=-8.0f;acceleration_y=0.5f;}return;
case 601:
    if(sequence_index<=2)landing();texture(5,2);
    if(sequence_index==2){
        if(collision_result==1){
            if(position_x>750.0f && facing==1)position_x=750.0f;
            if(position_x<550.0f && facing==-1)position_x=550.0f;
            next_sequence_block();opponent->set_action_and_finalize(102);
            opponent->position_x=static_cast<float>(510*facing+position_x);opponent->position_y=position_y;opponent->zero_motion();return;
        }
        if(landing()){opponent->hit_velocity_x=0.0f;opponent->hit_velocity_y=0.0f;opponent->set_action_and_finalize(53);}
    }
    if(advance())set_action_and_finalize(0);if(entry(3))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==4)spell_flash(50,160.0,2);
    if(sequence_index==3 && !frame_timer){
        if(frame_index==2){layout(5.0f);opponent->position_x=static_cast<float>(470*facing+position_x);float p[3]={0.0f,0.0f,0.0f};spawn_offset(851,0,0.0,p,3);dispatch_character_wave_handle(55);}
        if(!frame_timer && frame_index==3)opponent->position_x=static_cast<float>(450*facing+position_x);
        if(!frame_timer && frame_index==4)opponent->position_x=static_cast<float>(400*facing+position_x);
        if(!frame_timer && frame_index==5)opponent->position_x=static_cast<float>(330*facing+position_x);
        if(!frame_timer && frame_index==6){opponent->consume_steps(1);
            if(opponent->health>0){opponent->set_action_and_finalize(53);opponent->facing=facing;}
            else{opponent->hit_velocity_x=-5.0f;opponent->hit_velocity_y=12.0f;opponent->set_action_and_finalize(77);opponent->facing=-facing;}
        }
    }return;
case 602:
    if(frame_index==19)landing();texture(5,2);if(entry(0))spell_flash(20,50.0,2);
    if(frame_index>=6 && frame_index<=17){center_x=0.0f;center_y=0.0f;scale_x=static_cast<float>(2.0-work_float_0);scale_y=scale_x;work_float_0=static_cast<float>(work_float_0*0.75);}
    if(frame_index==18){scale_x=static_cast<float>(scale_x-static_cast<double>(0.1f));if(scale_x<1.0f)scale_x=1.0f;scale_y=scale_x;}
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==6){
        float p[3]={0.0f,0.0f,0.0f};spawn_offset(852,0,0.0,p,3,-1);float n=0.0f;
        do{p[0]=static_cast<float>((n*45.0-20.0)+static_cast<float>(suika_random(40)));p[1]=30.0f;p[2]=1.0f;if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;spawn_offset(811,40,0.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);}while(n<8.0f);
        dispatch_character_wave_handle(53);
    }
    if(!frame_timer && frame_index==18)dispatch_character_wave_handle(54);
    if(!frame_timer && frame_index==19){scale_x=1.0f;scale_y=1.0f;}return;
case 603:
    if(!sequence_index || sequence_index==7)landing();texture(5,2);
    if(sequence_index==1 || sequence_index==2){
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(7);position_y=suika_surface(this);velocity_y=0.0f;acceleration_y=0.0f;return;}
        if(sequence_index==2 && (collision_result==1 || collision_result==7)){zero_motion();next_sequence_block();opponent->zero_motion();opponent->set_action_and_finalize(107);sync_grab_peer();return;}
    }
    if(sequence_index==3){velocity_y-=acceleration_y;if(velocity_y<1.0f)velocity_y=1.0f;shared_first(1,position_x);shared_second(1,position_y);sync_grab_peer();}
    if(sequence_index==4){shared_first(1,position_x);shared_second(1,position_y);if(work_short_0>=120){next_sequence_block();return;}++work_short_0;opponent->facing=facing;}
    if(sequence_index==5 && frame_index>=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(7);position_y=suika_surface(this);zero_motion();return;}}
    if(sequence_index==6){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=suika_surface(this);zero_motion();return;}}
    if(sequence_index==7)decelerate(0.75,false);
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==3)spell_flash(0,100.0,5);
    if(sequence_index==3 && !frame_timer && frame_index==2){velocity_y=12.5f;acceleration_y=0.5f;}
    if(sequence_index==4){switch(frame_index){
        case 0:pose_grab_peer(-135.0f,44,128.0);break;
        case 1:pose_grab_peer(-60.0f,50,85.0);break;
        case 2:pose_grab_peer(-10.0f,20,60.0);break;
        case 3:pose_grab_peer(45.0f,-28,50.0);break;
        case 4:pose_grab_peer(90.0f,-55,100.0);break;
        case 5:pose_grab_peer(135.0f,-50,140.0);break;
        case 6:pose_grab_peer(180.0f,-5,150.0);break;
    }}
    if(sequence_index==5){
        if(!frame_timer){
            if(frame_index==2){shared_first(0,position_x);shared_second(0,position_y);opponent->facing=-facing;opponent->hit_velocity_x=36.0f;opponent->hit_velocity_y=-18.0f;opponent->set_action_and_finalize(88);velocity_y=6.0f;velocity_x=-6.0f;acceleration_y=0.75f;dispatch_character_wave_handle(51);}
            if(!frame_timer && frame_index==4)acceleration_y=0.5f;
        }
        switch(frame_index){
        case 0:pose_grab_peer(180.0f,21,140.0);break;
        case 1:pose_grab_peer(120.0f,85,85.0);opponent->facing=-facing;break;
        }
    }
    if(entry(1)){velocity_x=10.0f;velocity_y=10.0f;acceleration_y=0.6f;}
    if(entry(4)){dispatch_character_wave_handle(50);float p[3]={0.0f,0.0f,0.0f};spawn_offset(853,20,50.0,p,3);}return;
case 604:
    if(sequence_index<=2)landing();texture(5,2);
    if(sequence_index==2){
        if(collision_result==1){
            if(position_x>750.0f && facing==1)position_x=750.0f;if(position_x<550.0f && facing==-1)position_x=550.0f;
            next_sequence_block();opponent->position_x=static_cast<float>(510*facing+position_x);opponent->position_y=position_y;opponent->zero_motion();opponent->set_action_and_finalize(102);return;
        }
        if(landing()){opponent->hit_velocity_x=0.0f;opponent->hit_velocity_y=0.0f;opponent->set_action_and_finalize(53);}
    }
    if(advance())set_action_and_finalize(0);if(entry(3))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==4)spell_flash(50,160.0,4);
    if(sequence_index==3){
        if(!frame_timer && frame_index==2){layout(5.0f);opponent->position_x=static_cast<float>(470*facing+position_x);float p[3]={0.0f,0.0f,0.0f};spawn_offset(854,0,0.0,p,3);dispatch_character_wave_handle(55);}
        if(frame_index==2 && sequence_time%4==0){float p[3]={0.0f,0.0f,1.0f};spawn(854,opponent->position_x,static_cast<float>(opponent->position_y+100.0),facing,1,p,3);}
        if(!frame_timer && frame_index==3)opponent->position_x=static_cast<float>(450*facing+position_x);
        if(!frame_timer && frame_index==4)opponent->position_x=static_cast<float>(400*facing+position_x);
        if(!frame_timer && frame_index==5)opponent->position_x=static_cast<float>(330*facing+position_x);
        if(!frame_timer && frame_index==6){word_7a4=600;
            if(opponent->health>0){opponent->set_action_and_finalize(53);opponent->facing=facing;}
            else{opponent->hit_velocity_x=-5.0f;opponent->hit_velocity_y=12.0f;opponent->set_action_and_finalize(77);opponent->facing=-facing;}
        }
    }return;
case 605:
    texture(5,2);
    switch(sequence_index){
    case 0:
        if(entry(0)){set_counter_48a(40);event(23);effect(115,static_cast<float>(20*facing+static_cast<double>(position_x)),static_cast<float>(position_y+50.0),facing,1);secondary_cycle();sequence_window(0,4,60);}
        if(frame_index>=6 && frame_index<=15){center_x=0.0f;center_y=0.0f;scale_x=static_cast<float>(3.0-work_float_0);scale_y=scale_x;work_float_0=static_cast<float>(work_float_0*0.75);}
        if(frame_index==3 && !frame_timer){remaining_hits=1;collision_result=0;}break;
    case 1:
        velocity_x=0.0f;if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}position_y=suika_surface(this);
        if(!word_7a6){select_sequence(14);dispatch_character_wave_handle(54);return;}
        if(input_vertical>0){
            if(((released_a>0 && released_a<3) || input_a==2 || uint_6dc>0) || ((released_b>0 && released_b<3) || input_b==2 || uint_6e0>0) || ((released_c>0 && released_c<3) || input_c==2 || uint_6e4>0)){select_sequence(15);return;}
        }else{
            if((released_a>0 && released_a<3) || input_a==2 || uint_6dc>0){select_sequence(7);return;}
            else if((released_b>0 && released_b<3) || input_b==2 || uint_6e0>0){select_sequence(8);return;}
            else if((released_c>0 && released_c<3) || input_c==2 || uint_6e4>0){select_sequence(9);return;}
        }
        if(input_horizontal>0){facing=1;velocity_x=4.0f;select_sequence(2);return;}
        if(input_horizontal<0){facing=-1;velocity_x=4.0f;select_sequence(2);return;}
        if(input_vertical<0){velocity_x=0.0f;velocity_y=0.0f;work_float_0=0.0f;if(input_horizontal*facing>0)work_float_0=1.0f;if(input_horizontal*facing<0)work_float_0=-1.0f;select_sequence(3);return;}break;
    case 2:
        velocity_x=0.0f;if(static_cast<double>(position_y)>=suika_surface(this)+10.0){velocity_y=0.0f;select_sequence(5);return;}position_y=suika_surface(this);
        if(!word_7a6){select_sequence(14);dispatch_character_wave_handle(54);return;}
        if(!frame_timer && frame_index==6){collision_result=0;remaining_hits=1;}
        if((released_a>0 && released_a<3) || input_a==2 || uint_6dc>0){select_sequence(7);remaining_hits=1;collision_result=0;return;}
        else if((released_b>0 && released_b<3) || input_b==2 || uint_6e0>0){select_sequence(8);remaining_hits=1;collision_result=0;return;}
        else if((released_c>0 && released_c<3) || input_c==2 || uint_6e4>0){select_sequence(9);remaining_hits=1;collision_result=0;return;}
        else{
            if(!input_horizontal){velocity_x=0.0f;select_sequence(1);return;}
            if(input_horizontal>0){facing=1;velocity_x=4.0f;}if(input_horizontal<0){facing=-1;velocity_x=4.0f;}
            if(input_vertical<0){work_float_0=0.0f;velocity_x=0.0f;velocity_y=0.0f;if(input_horizontal)work_float_0=1.0f;if(input_horizontal>0)facing=1;if(input_horizontal<0)facing=-1;select_sequence(3);return;}
        }break;
    case 4:case 5:
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);select_sequence(6);dispatch_character_wave_handle(56);layout(4.0f);float p[3];giant_ring855(p,8.0f,45.0,30.0f,0);return;}
        if((released_a>0 && released_a<3) || input_a==2 || uint_6dc>0){select_sequence(10);remaining_hits=1;collision_result=0;return;}
        else if((released_b>0 && released_b<3) || input_b==2 || uint_6e0>0){select_sequence(12);remaining_hits=1;collision_result=0;velocity_y=5.0f;acceleration_y=0.45f;return;}
        else if((released_c>0 && released_c<3) || input_c==2 || uint_6e4>0){select_sequence(16);remaining_hits=1;collision_result=0;return;}break;
    case 6:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 7:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 8:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 9:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 10:case 16:case 17:
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);select_sequence(11);return;}break;
    case 11:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 12:
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);remaining_hits=1;collision_result=0;dispatch_character_wave_handle(58);layout(10.0f);select_sequence(13);float p[3];giant_ring855(p,8.0f,45.0,30.0f,0);}break;
    case 13:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 14:
        if(!frame_index){scale_x=static_cast<float>(scale_x-static_cast<double>(0.03f));if(scale_x<0.333f){scale_x=0.333f;scale_y=0.333f;next_sequence_frame();return;}scale_y=scale_x;}break;
    }
    if(advance()){select_sequence(1);return;}
    if(entry(1)){scale_x=1.0f;scale_y=1.0f;}
    if(entry(4)){velocity_y=10.0f;acceleration_y=0.3f;velocity_x=static_cast<float>(work_float_0*5.0);float p[3];giant_ring855(p,8.0f,45.0,30.0f,0);}
    if(entry(7)){select_sequence(1);return;}
    if(entry(8)){select_sequence(1);return;}
    if(entry(9)){select_sequence(1);return;}
    if(entry(10)){select_sequence(1);return;}
    if(entry(12)){select_sequence(1);return;}
    if(entry(14)){select_sequence(1);return;}
    if(entry(15)){set_action_and_finalize(0);scale_x=1.0f;scale_y=1.0f;}
    if(entry(16)){select_sequence(1);return;}
    switch(sequence_index){
    case 0:
        if(frame_index>=6)word_7a6=600;
        if(!frame_timer && frame_index==6){float p[3]={0.0f,0.0f,0.0f};spawn_offset(855,0,0.0,p,3,-1);giant_ring855(p,8.0f,45.0,30.0f,40);dispatch_character_wave_handle(53);}
        if(!frame_timer && frame_index==16){scale_x=1.0f;scale_y=1.0f;return;}break;
    case 1:if(!frame_timer && frame_index==3){remaining_hits=1;collision_result=0;}break;
    case 2:
        if(!frame_timer && frame_index==3){dispatch_character_wave_handle(56);layout(2.0f);float p[3];giant_ring855(p,6.0f,60.0,20.0f,70);}
        if(!frame_timer && frame_index==7){dispatch_character_wave_handle(56);layout(2.0f);float p[3];giant_ring855(p,6.0f,60.0,20.0f,70);return;}break;
    case 3:if(!frame_timer && frame_index==4){collision_result=0;remaining_hits=1;}break;
    case 7:
        if(!frame_timer && frame_index==10){remaining_hits=1;collision_result=0;dispatch_character_wave_handle(57);layout(10.0f);float p[3];giant_ring855(p,8.0f,45.0,30.0f,420);}break;
    case 8:
        if(!frame_timer && frame_index==6){remaining_hits=1;collision_result=0;dispatch_character_wave_handle(58);layout(10.0f);float p[3];giant_ring855(p,8.0f,45.0,30.0f,310);}break;
    case 9:
        if(!frame_timer && frame_index==7){remaining_hits=1;collision_result=0;dispatch_character_wave_handle(57);layout(10.0f);float p[4];giant_ring855(p,8.0f,45.0,30.0f,240);p[0]=-65.0f;p[1]=20.0f;p[2]=5.0f;p[3]=180.0f;spawn_offset(855,250,460.0,p,4);}break;
    case 10:if(!frame_timer && frame_index==4){remaining_hits=1;collision_result=0;dispatch_character_wave_handle(57);}break;
    case 15:
        if(!frame_timer && frame_index==7){dispatch_character_wave_handle(58);layout(10.0f);float p[3]={0.0f,7.0f,3.0f};spawn_offset(855,210,0.0,p,3);}break;
    case 16:
        if(!frame_timer && frame_index==3){remaining_hits=1;collision_result=0;velocity_y=12.0f;acceleration_y=0.3f;velocity_x=static_cast<float>(velocity_x+4.0);if(velocity_x>5.0f)velocity_x=5.0f;dispatch_character_wave_handle(57);}break;
    }return;
case 606:
    texture(5,2);if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){
        if(frame_index==2)spell_flash(-20,135.0,1);
        if(!frame_timer && frame_index==7){
            float p[3]={0.0f,0.0f,0.0f};spawn_offset(856,140,70.0,p,3);dispatch_character_wave_handle(19);
            p[0]=0.0f;p[1]=2.0f;p[2]=1.0f;spawn_offset(856,140,70.0,p,3);p[2]=3.0f;float n=0.0f;
            do{p[0]=static_cast<float>(n*45.0-20.0);p[1]=30.0f;if(p[0]<90.0f || p[0]>270.0f)work_short_0=-1;else work_short_0=1;spawn_offset(856,140,70.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);}while(n<8.0f);
        }
    }return;
case 607:
    landing();texture(5,2);if(advance())set_action_and_finalize(0);
    if(!sequence_index){
        if(!frame_timer && frame_index==3)spell_flash(-50,130.0,4);
        if(!frame_timer && frame_index==7){
            layout(8.0f);float p[3]={-82.0f,30.0f,0.0f};spawn_offset(857,100,0.0,p,3);effect(127,position_x,position_y,facing,-1);dispatch_character_wave_handle(59);
            p[2]=1.0f;float n=0.0f;
            do{p[0]=static_cast<float>(n*36.0+static_cast<float>(suika_random(20)));p[1]=static_cast<float>(static_cast<float>(suika_random(8))+30.0);if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;spawn_offset(811,100,0.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);}while(n<10.0f);
        }
    }return;
case 608:
    if(!sequence_index || sequence_index==1)landing();texture(5,2);
    if(sequence_index>=3 && sequence_index<=11){shared_first(1,position_x);shared_second(1,position_y);}
    switch(sequence_index){
    case 0:
        if(collision_result==1){zero_motion();select_sequence(2);opponent->zero_motion();moving_grab_pose(0.0f,70.0,0.0);opponent->set_action_and_finalize(100);return;}break;
    case 3:case 4:
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){opponent->facing=-facing;zero_motion();select_sequence(5);layout(10.0f);position_y=suika_surface(this);moving_grab_pose(0.0f,10.0,120.0);opponent->set_action_and_finalize(109);return;}break;
    case 6:case 7:
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){opponent->facing=-facing;zero_motion();select_sequence(8);layout(10.0f);position_y=suika_surface(this);moving_grab_pose(0.0f,10.0,120.0);opponent->set_action_and_finalize(109);return;}break;
    case 9:case 10:
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(11);position_y=suika_surface(this);opponent->set_action_and_finalize(107);moving_grab_pose(180.0f,21.0,140.0);return;}break;
    case 12:case 13:
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){position_y=suika_surface(this);set_action_and_finalize(10);zero_motion();return;}break;
    }
    if(advance())set_action_and_finalize(0);
    if(entry(2)){set_action_and_finalize(0);return;}
    if(entry(12)){velocity_x=-10.0f;velocity_y=12.5f;acceleration_y=0.5f;}
    if(!sequence_index){
        if(!frame_timer && frame_index==3)spell_flash(0,100.0,5);
        if(!frame_timer && frame_index==7){double y=opponent->position_y;if(suika_surface(opponent)==y)remaining_hits=1;else remaining_hits=0;}
    }
    if(sequence_index==2){
        switch(frame_index){
        case 0:moving_grab_pose(0.0f,70.0,0.0);opponent->set_action_and_finalize(100);break;
        case 1:moving_grab_pose(0.0f,48.0,120.0);opponent->set_action_and_finalize(107);break;
        }
    }
    if(sequence_index==3){
        switch(frame_index){
        case 0:opponent->rotation_z=0.0f;opponent->position_x=static_cast<float>(facing*(velocity_x-25.0)+position_x);opponent->position_y=static_cast<float>(position_y+143.0+velocity_y);opponent->set_action_and_finalize(107);break;
        case 1:opponent->rotation_z=0.0f;opponent->position_x=static_cast<float>(facing*(velocity_x-35.0)+position_x);opponent->position_y=static_cast<float>(position_y+140.0+velocity_y);opponent->set_action_and_finalize(107);break;
        }
    }
    if(sequence_index==4 && !frame_index)moving_grab_vertical();
    if(sequence_index==5){
        switch(frame_index){
        case 0:moving_grab_pose(0.0f,10.0,120.0);opponent->set_action_and_finalize(109);break;
        case 1:moving_grab_pose(-45.0f,55.0,117.0);opponent->set_action_and_finalize(109);break;
        case 2:
            moving_grab_pose(0.0f,83.0,0.0);opponent->hit_stop=20;opponent->set_action_and_finalize(97);opponent->select_sequence(3);opponent->zero_motion();
            if(!frame_timer){if(!weather_seal_time&&weather==1)forward_hit_quantity(625,980,1,1);else forward_hit_quantity(500,980,1,1);grab_impact_effect(3,95);dispatch_character_wave_handle(5);}break;
        case 4:moving_grab_pose(0.0f,60.0,55.0);opponent->set_action_and_finalize(103);break;
        case 5:moving_grab_pose(0.0f,48.0,120.0);opponent->set_action_and_finalize(103);break;
        }
    }
    if(sequence_index==6){
        switch(frame_index){
        case 0:opponent->rotation_z=0.0f;opponent->position_x=static_cast<float>(facing*(velocity_x-25.0)+position_x);opponent->position_y=static_cast<float>(position_y+143.0+velocity_y);opponent->set_action_and_finalize(107);break;
        case 1:opponent->rotation_z=0.0f;opponent->position_x=static_cast<float>(facing*(velocity_x-35.0)+position_x);opponent->position_y=static_cast<float>(position_y+140.0+velocity_y);opponent->set_action_and_finalize(107);break;
        }
    }
    if(sequence_index==7 && !frame_index)moving_grab_vertical();
    if(sequence_index==8){
        switch(frame_index){
        case 0:moving_grab_pose(0.0f,10.0,120.0);opponent->set_action_and_finalize(109);break;
        case 1:moving_grab_pose(-45.0f,55.0,117.0);opponent->set_action_and_finalize(109);break;
        case 2:
            moving_grab_pose(0.0f,83.0,0.0);opponent->hit_stop=20;opponent->set_action_and_finalize(97);opponent->select_sequence(3);opponent->zero_motion();
            if(!frame_timer){
                if(!weather_seal_time&&weather==1)forward_hit_quantity(1250,980,1,1);else forward_hit_quantity(1000,980,1,1);grab_impact_effect(3,95);dispatch_character_wave_handle(5);
                float p[3];p[2]=1.0f;float n=0.0f;
                do{p[0]=static_cast<float>(n*36.0+static_cast<float>(suika_random(20)));p[1]=static_cast<float>(static_cast<float>(suika_random(8))+30.0);if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;spawn_offset(811,95,0.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);}while(n<10.0f);
            }break;
        case 4:moving_grab_pose(0.0f,60.0,55.0);opponent->set_action_and_finalize(103);break;
        case 5:moving_grab_pose(0.0f,48.0,120.0);opponent->set_action_and_finalize(103);break;
        }
    }
    if(sequence_index==9){
        opponent->facing=facing;shared_first(1,position_x);shared_second(1,position_y);
        opponent->position_x=static_cast<float>(facing*(velocity_x+45.0)+position_x);opponent->position_y=static_cast<float>(position_y+120.0+velocity_y);opponent->set_action_and_finalize(107);
    }
    if(sequence_index==10){
        switch(frame_index){
        case 0:moving_grab_pose(-135.0f,44.0,128.0);break;
        case 1:moving_grab_pose(-60.0f,50.0,85.0);break;
        case 2:moving_grab_pose(-10.0f,20.0,60.0);break;
        case 3:moving_grab_pose(45.0f,-28.0,50.0);break;
        case 4:moving_grab_pose(90.0f,-55.0,100.0);break;
        case 5:moving_grab_pose(135.0f,-50.0,140.0);break;
        case 6:moving_grab_pose(180.0f,-5.0,150.0);break;
        }
    }
    if(sequence_index==11){
        if(!frame_timer && frame_index==2){
            opponent->facing=-facing;opponent->velocity_x=0.0f;opponent->velocity_y=0.0f;opponent->set_action_and_finalize(89);
            dispatch_character_wave_handle(51);layout(20.0f);dispatch_character_wave_handle(12);opponent->position_x=static_cast<float>(60*facing+position_x);opponent->position_y=suika_surface(opponent);
            if(!weather_seal_time&&weather==1)forward_hit_quantity(6875,980,1,1);else forward_hit_quantity(5500,980,1,1);grab_impact_effect(4,37);opponent->rotation_z=0.0f;opponent->hit_stop=44;
            float p[3];p[2]=0.0f;float n=0.0f;
            do{p[0]=static_cast<float>(n*36.0+static_cast<float>(suika_random(20)));p[1]=static_cast<float>(static_cast<float>(suika_random(8))+45.0);if(p[0]<0.0f || p[0]>180.0f)work_short_0=-1;else work_short_0=1;spawn_offset(858,37,0.0,p,3,static_cast<unsigned char>(work_short_0));n=static_cast<float>(n+1.0);}while(n<10.0f);
            p[2]=3.0f;n=0.0f;
            do{p[0]=static_cast<float>(n*(-36.0)-static_cast<float>(suika_random(20)));p[1]=static_cast<float>(static_cast<float>(suika_random(25))+60.0);spawn_offset(858,37,0.0,p,3);n=static_cast<float>(n+1.0);}while(n<5.0f);
            p[2]=1.0f;spawn_offset(858,37,0.0,p,3);p[2]=2.0f;spawn_offset(858,37,0.0,p,3,-1);
        }
        switch(frame_index){
        case 0:opponent->set_action_and_finalize(107);moving_grab_pose(180.0f,21.0,140.0);break;
        case 1:opponent->set_action_and_finalize(107);moving_grab_pose(120.0f,85.0,85.0);opponent->facing=-facing;break;
        }
    }
    if(entry(3)){velocity_x=2.0f;velocity_y=11.0f;acceleration_y=0.75f;}
    if(entry(6)){velocity_x=2.0f;velocity_y=25.0f;acceleration_y=1.25f;}
    if(entry(9)){velocity_x=2.0f;velocity_y=60.0f;acceleration_y=1.75f;}
    if(entry(12)){shared_first(0,position_x);shared_second(0,position_y);opponent->hit_stop=0;return;}
    return;
case 650:
    texture(5,2);if(advance())set_action_and_finalize(0);
    if(entry(1)){set_action_and_finalize(600);select_sequence(1);spell_flash(0,100.0,2);float p[3]={0.0f,0.0f,0.0f};spawn_offset(850,0,100.0,p,3);dispatch_character_wave_handle(50);velocity_y=10.0f;}return;
case 695:
    landing();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==4){event(55);
        effect(140,position_x,static_cast<float>(position_y+100.0),facing,1);
        effect(140,position_x,static_cast<float>(position_y+100.0),facing,1);
        effect(140,position_x,static_cast<float>(position_y+100.0),facing,1);
        effect(141,position_x,static_cast<float>(position_y+100.0),facing,-1);effect(142,position_x,position_y,facing,-1);
    }return;
case 696:
    landing();decelerate(0.5,true);if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==6){event(29);landing_slide=0;}return;
case 707:
    if(velocity_x>12.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<12.0f)velocity_x=12.0f;}
    if(advance()){set_action_and_finalize(700);return;}
    if(!sequence_index && !frame_timer && frame_index==3){velocity_x=15.0f;dash_effects(false,80.0,true);}
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(false);if(sequence_time>30){next_sequence_block();return;}}
    if(sequence_index==2)decelerate(0.5,false);return;
case 708:
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!suika_on_surface(this)){
        if(sequence_time%5==0)dash_dust(true);
        velocity_y=static_cast<float>(velocity_y-0.5);double predicted=static_cast<double>(velocity_y)+position_y;
        if(suika_surface(this)>=predicted && velocity_y<0.0f){velocity_y=0.0f;position_y=suika_surface(this);select_sequence(2);return;}
    }
    if(advance()){set_action_and_finalize(700);return;}
    if(entry(1)){velocity_x=-14.0f;velocity_y=4.0f;dash_effects(true,80.0,false);}return;
case 710:
    if(advance()){set_action_and_finalize(700);return;}
    if(sequence_index==1){if(sequence_time%10==0)layout(4.0f);switch(g_battle_difficulty){
        case 3:case 2:if(sequence_time>=240){next_sequence_block();return;}break;
        case 1:if(sequence_time>=180){next_sequence_block();return;}break;
        case 0:if(sequence_time>=120){next_sequence_block();return;}break;
    }}
    if(entry(1)){dispatch_character_wave_handle(15);float p[3]={0.0f,0.0f,0.0f};spawn_offset(900,0,100.0,p,3,-1);}return;
case 711:
    if(advance()){set_action_and_finalize(700);return;}
    if(sequence_index==1){if(sequence_time%10==0)layout(4.0f);switch(g_battle_difficulty){
        case 3:case 2:if(sequence_time>=240){next_sequence_block();return;}break;
        case 1:if(sequence_time>=180){next_sequence_block();return;}break;
        case 0:if(sequence_time>=120){next_sequence_block();return;}break;
    }}
    if(entry(1)){dispatch_character_wave_handle(25);float p[3]={0.0f,0.0f,0.0f};spawn_offset(901,0,100.0,p,3,-1);}return;
case 720:
    landing();if(advance())set_action_and_finalize(700);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==7){
        layout(10.0f);float p[3];switch(g_battle_difficulty){
        case 3:p[0]=200.0f;p[1]=8.0f;p[2]=9.0f;spawn_offset(910,100,0.0,p,3);spawn(910,static_cast<float>(100*facing+position_x),position_y,static_cast<signed char>(-facing),1,p,3);effect(127,position_x,position_y,facing,-1);break;
        case 2:p[0]=121.0f;p[1]=8.0f;p[2]=9.0f;spawn_offset(910,100,0.0,p,3);spawn(910,static_cast<float>(100*facing+position_x),position_y,static_cast<signed char>(-facing),1,p,3);effect(127,position_x,position_y,facing,-1);break;
        case 1:p[0]=81.0f;p[1]=8.0f;p[2]=9.0f;spawn_offset(910,100,0.0,p,3);effect(127,position_x,position_y,facing,-1);break;
        case 0:p[0]=41.0f;p[1]=8.0f;p[2]=9.0f;spawn_offset(910,100,0.0,p,3);effect(127,position_x,position_y,facing,-1);break;
        }dispatch_character_wave_handle(59);
    }return;
case 730:
    switch(sequence_index){
    case 0:
        if(frame_index>=6 && frame_index<=15){center_x=0.0f;center_y=0.0f;scale_x=static_cast<float>(3.0-work_float_0);scale_y=scale_x;work_float_0=static_cast<float>(work_float_0*0.75);}break;
    case 1:
        velocity_x=0.0f;if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}position_y=suika_surface(this);
        if((released_a>0 && released_a<3) || input_a==2 || uint_6dc>0){select_sequence(7);return;}
        else if((released_b>0 && released_b<3) || input_b==2 || uint_6e0>0){select_sequence(8);return;}
        else if((released_c>0 && released_c<3) || input_c==2 || uint_6e4>0){select_sequence(9);return;}
        else{
            if(control_step==3){flip();velocity_x=4.0f;select_sequence(2);return;}
            if(input_vertical<0){velocity_x=0.0f;velocity_y=0.0f;work_float_0=0.0f;if(input_horizontal*facing>0)work_float_0=1.0f;if(input_horizontal*facing<0)work_float_0=-1.0f;select_sequence(3);return;}
        }break;
    case 2:
        switch(g_battle_difficulty){case 3:velocity_x=5.0f;break;case 2:velocity_x=4.5f;break;case 1:velocity_x=4.0f;break;case 0:velocity_x=3.0f;break;}
        if(classify_fighter_x_boundary()==1 && facing==-1)facing=1;
        if(classify_fighter_x_boundary()==-1 && facing==1)facing=-1;break;
    case 4:case 5:
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);select_sequence(6);dispatch_character_wave_handle(58);layout(10.0f);collision_result=0;remaining_hits=1;float p[3];giant_ring920(920,p,8.0f,45.0,30.0f,0);return;}break;
    case 6:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 7:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 8:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 9:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 10:
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);select_sequence(11);return;}break;
    case 11:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 12:
        velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);remaining_hits=1;collision_result=0;dispatch_character_wave_handle(58);layout(10.0f);select_sequence(13);float p[3];giant_ring920(920,p,8.0f,45.0,30.0f,0);}break;
    case 13:
        if(static_cast<double>(position_y)>=suika_surface(this)+10.0){zero_motion();select_sequence(5);return;}break;
    case 14:
        if(!frame_index){scale_x=static_cast<float>(scale_x-static_cast<double>(0.03f));if(scale_x<0.333f){scale_x=0.333f;scale_y=0.333f;next_sequence_frame();return;}scale_y=scale_x;}break;
    }
    if(advance()){set_action_and_finalize(700);scale_x=1.0f;scale_y=1.0f;}
    if(entry(1)){scale_x=1.0f;scale_y=1.0f;}
    if(entry(4)){
        velocity_y=15.0f;acceleration_y=0.5f;velocity_x=static_cast<float>(facing*(opponent->position_x-position_x)/60.0);
        if(velocity_x<0.0f)velocity_x=0.0f;
        switch(g_battle_difficulty){case 3:if(velocity_x>=12.0f)velocity_x=12.0f;break;case 2:if(velocity_x>=10.0f)velocity_x=10.0f;break;case 1:if(velocity_x>=8.0f)velocity_x=8.0f;break;case 0:if(velocity_x>=6.0f)velocity_x=6.0f;break;}
        float p[3];giant_ring920(920,p,8.0f,45.0,30.0f,0);
    }
    if(entry(7)){select_sequence(1);return;}
    if(entry(8)){select_sequence(1);return;}
    if(entry(9)){select_sequence(1);return;}
    if(entry(10)){select_sequence(1);return;}
    if(entry(12)){select_sequence(1);return;}
    if(entry(14)){select_sequence(1);return;}
    switch(sequence_index){
    case 0:
        if(!frame_timer){
            if(frame_index==6){float p[3]={0.0f,0.0f,0.0f};spawn_offset(920,0,0.0,p,3,-1);giant_ring920(920,p,8.0f,45.0,30.0f,40);dispatch_character_wave_handle(53);}
            if(!frame_timer && frame_index==16){scale_x=1.0f;scale_y=1.0f;return;}
        }break;
    case 2:
        if(!frame_timer && frame_index==2){collision_result=0;remaining_hits=1;}
        if(!frame_timer && frame_index==3){dispatch_character_wave_handle(56);layout(2.0f);float p[3];giant_ring920(920,p,6.0f,60.0,20.0f,70);}
        if(!frame_timer && frame_index==6){collision_result=0;remaining_hits=1;}
        if(!frame_timer && frame_index==7){dispatch_character_wave_handle(56);layout(2.0f);float p[3];giant_ring920(920,p,6.0f,60.0,20.0f,70);return;}
        break;
    case 7:
        if(!frame_timer && frame_index==10){
            remaining_hits=1;collision_result=0;dispatch_character_wave_handle(57);layout(10.0f);float p[4];giant_ring920(920,p,8.0f,45.0,30.0f,420);
            switch(g_battle_difficulty){
            case 1:{p[0]=0.0f;p[1]=20.0f;p[2]=0.0f;p[3]=180.0f;spawn_offset(921,420,200.0,p,4);return;}
            case 2:{
                p[0]=0.0f;p[1]=20.0f;p[2]=0.0f;p[3]=180.0f;spawn_offset(921,420,200.0,p,4);int n=10;
                do{p[0]=static_cast<float>(15.0-static_cast<float>(suika_random(30)));p[1]=static_cast<float>(static_cast<float>(suika_random(60))*static_cast<double>(0.1f)+6.0);p[2]=4.0f;p[3]=0.0f;spawn_offset(921,420,200.0,p,4);--n;}while(n);return;
            }
            case 3:{
                p[0]=0.0f;p[1]=20.0f;p[2]=0.0f;p[3]=180.0f;spawn_offset(921,420,200.0,p,4);int n=20;
                do{p[0]=static_cast<float>(35.0-static_cast<float>(suika_random(70)));p[1]=static_cast<float>(static_cast<float>(suika_random(60))*static_cast<double>(0.1f)+6.0);p[2]=4.0f;p[3]=0.0f;spawn_offset(921,420,200.0,p,4);--n;}while(n);return;
            }
            }
        }break;
    case 8:
        if(!frame_timer && frame_index==6){remaining_hits=1;collision_result=0;dispatch_character_wave_handle(58);layout(10.0f);float p[3];giant_ring920(855,p,8.0f,45.0,30.0f,310);return;}break;
    case 9:
        if(!frame_timer && frame_index==7){
            remaining_hits=1;collision_result=0;dispatch_character_wave_handle(57);layout(10.0f);float p[4];giant_ring920(855,p,8.0f,45.0,30.0f,240);
            switch(g_battle_difficulty){
            case 1:{p[0]=-65.0f;p[1]=20.0f;p[2]=0.0f;p[3]=180.0f;spawn_offset(921,420,200.0,p,4);return;}
            case 2:{
                p[0]=-65.0f;p[1]=20.0f;p[2]=0.0f;p[3]=180.0f;spawn_offset(921,420,200.0,p,4);int n=10;
                do{p[0]=static_cast<float>(static_cast<float>(suika_random(30))-80.0);p[1]=static_cast<float>(static_cast<float>(suika_random(60))*static_cast<double>(0.1f)+6.0);p[2]=4.0f;p[3]=0.0f;spawn_offset(921,420,200.0,p,4);--n;}while(n);return;
            }
            case 3:{
                p[0]=-65.0f;p[1]=20.0f;p[2]=0.0f;p[3]=180.0f;spawn_offset(921,420,200.0,p,4);int n=20;
                do{p[0]=static_cast<float>(static_cast<float>(suika_random(70))-100.0);p[1]=static_cast<float>(static_cast<float>(suika_random(60))*static_cast<double>(0.1f)+6.0);p[2]=4.0f;p[3]=0.0f;spawn_offset(921,420,200.0,p,4);--n;}while(n);return;
            }
            }
        }break;
    case 10:if(!frame_timer && frame_index==4){remaining_hits=1;collision_result=0;dispatch_character_wave_handle(57);return;}break;
    }return;
case 740:
    if(sequence_index>=2 && sequence_index<=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(5);zero_motion();position_y=suika_surface(this);return;}}
    if(sequence_index==1){
        damage_taken_multiplier=0.2f;if(sequence_time%6==0)orbit_particle930();
        if(work_float_0>0.0f){velocity_y=work_float_0;work_float_0=static_cast<float>(work_float_0*static_cast<double>(0.95f));if(work_float_0<=static_cast<double>(0.1f)){work_float_0=0.0f;velocity_y=0.0f;}}
        if(work_float_0==0.0f){++work_short_0;if(work_short_0>=10){work_float_0=-1.0f;remaining_hits=1;float dx=static_cast<float>((opponent->position_x-position_x)*facing);work_float_2=-suika_atan(opponent->position_y-position_y,dx);work_short_0=0;}}
        if(work_float_0==-1.0f){
            ++work_short_0;
            if(work_short_0<=600){
                if(collision_result==6){remaining_hits=1;collision_result=0;}
                if(collision_result){++work_short_2;if(work_short_2>=5){work_short_2=0;remaining_hits=1;collision_result=0;}}
                float dx=static_cast<float>((opponent->position_x-position_x)*facing);float desired=-suika_atan(opponent->position_y-position_y,dx);float delta=desired-work_float_2;
                if(suika_cosine(delta)<=0.0){work_float_1=static_cast<float>(work_float_1-static_cast<double>(0.05f));if(work_float_1<0.0f)work_float_1=0.0f;}
                else work_float_1=static_cast<float>(work_float_1+0.25);
                // No native initialized fallback is established outside difficulty0..3.
                float turn;int period;
                switch(g_battle_difficulty){
                case 3:turn=1.5f;period=4;if(work_float_1>=10.0f)work_float_1=10.0f;break;
                case 2:turn=1.25f;period=5;if(work_float_1>=8.0f)work_float_1=8.0f;break;
                case 1:turn=1.0f;period=7;if(work_float_1>=7.0)work_float_1=7.0f;break;
                case 0:turn=0.8f;period=10;if(work_float_1>=6.0f)work_float_1=6.0f;break;
                }
                float wrapped=static_cast<float>(static_cast<int>(delta)%360);if(wrapped>180.0f)wrapped=static_cast<float>(wrapped-360.0);if(wrapped<-180.0f)wrapped=static_cast<float>(wrapped+360.0);
                if(suika_absolute(wrapped)<=turn)work_float_2=desired;
                else{if(wrapped<0.0f)work_float_2-=turn;else if(wrapped>0.0f)work_float_2+=turn;}
                if(sequence_time%period==0){dispatch_character_wave_handle(60);shot_particle930();}
            }else{remaining_hits=0;work_float_1=static_cast<float>(work_float_1-static_cast<double>(0.2f));work_float_3=static_cast<float>(work_float_3+static_cast<double>(0.05f));if(work_float_1<0.0f)work_float_1=0.0f;
                if(work_short_0>=690){burst999();color_alpha=255;velocity_y=15.0f;acceleration_y=0.2f;next_sequence_block();return;}
            }
            update_oriented_velocity();velocity_y+=work_float_3;
        }
    }
    // Both native gravity/crossing passes are retained, with different call order.
    if(sequence_index>=2 && sequence_index<=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(5);position_y=suika_surface(this);return;}}
    if(advance())set_action_and_finalize(700);if(entry(1))work_float_0=25.0f;
    if(!sequence_index){
        if(!frame_timer && frame_index==3){burst999();dispatch_character_wave_handle(19);}
        if(frame_index>=2){if(sequence_time%2==0)mist817();if(frame_index==3){if(color_alpha>=15)color_alpha-=15;else color_alpha=0;}}
    }return;
case 750:
    if(sequence_index==1){velocity_y-=acceleration_y;if(velocity_y<=0.0f){velocity_y=0.0f;acceleration_y=0.0f;set_action_and_finalize(751);return;}}
    if(advance())set_action_and_finalize(700);if(entry(1)){velocity_x=0.0f;velocity_y=15.0f;acceleration_y=0.5f;}return;
case 751:
    if(advance())set_action_and_finalize(700);
    if(!sequence_index && !frame_timer && frame_index==2){float p[3];switch(g_battle_difficulty){
        case 3:p[0]=0.0f;p[1]=0.0f;p[2]=9.0f;spawn_offset(940,-10,250.0,p,3);p[2]=3.0f;spawn_offset(940,-10,250.0,p,3);p[2]=18.0f;spawn_offset(940,-10,250.0,p,3,-1);break;
        case 2:p[0]=0.0f;p[1]=0.0f;p[2]=8.0f;spawn_offset(940,-10,250.0,p,3);p[2]=3.0f;spawn_offset(940,-10,250.0,p,3);p[2]=18.0f;spawn_offset(940,-10,250.0,p,3,-1);break;
        case 1:p[0]=0.0f;p[1]=0.0f;p[2]=7.0f;spawn_offset(940,-10,250.0,p,3);p[2]=3.0f;spawn_offset(940,-10,250.0,p,3);p[2]=18.0f;spawn_offset(940,-10,250.0,p,3,-1);break;
        case 0:p[0]=0.0f;p[1]=0.0f;p[2]=7.0f;spawn_offset(940,-10,250.0,p,3);p[2]=3.0f;spawn_offset(940,-10,250.0,p,3);p[2]=18.0f;spawn_offset(940,-10,250.0,p,3,-1);break;
    }}
    if(sequence_index==1){
        layout(2.0f);work_float_0=static_cast<float>(work_float_0+static_cast<double>(0.1f));switch(g_battle_difficulty){
        case 3:if(work_float_0>=6.0f)work_float_0=6.0f;break;
        case 2:if(work_float_0>=5.0f)work_float_0=5.0f;break;
        case 1:if(work_float_0>=4.0f)work_float_0=4.0f;break;
        case 0:if(work_float_0>=3.0f)work_float_0=3.0f;break;
        }
        corner_pushback=work_float_0;
        if((opponent->position_x>position_x && opponent->facing==1) || (opponent->position_x<position_x && opponent->facing==-1))corner_pushback=-work_float_0;
        if(sequence_time>=300){next_sequence_block();return;}
    }
    if(sequence_index==2 && !frame_timer){if(frame_index==2){flip();release_fragments811();}if(!frame_timer && frame_index==9)acceleration_y=0.2f;}
    if(sequence_index==2 || sequence_index==3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=suika_surface(this);select_sequence(4);return;}}return;
case 770:
    if(advance())set_action_and_finalize(700);
    if(!sequence_index && !frame_timer && frame_index==4){byte_655=1;finalize(-1);texture(2,-1);copy_health();control_step=0;control_phase=1;control_word_1=0;control_delay=0;control_word_0=0;event(23);}return;
case 795:
    if(!sequence_index){
        if(sequence_time%4==0)ending_smoke999();
        velocity_y=static_cast<float>(-position_y*static_cast<double>(0.1f));if(velocity_y<-12.0f)velocity_y=-12.0f;if(velocity_y>-2.0f)velocity_y=-2.0f;velocity_y=-4.0f;
        position_x=suika_sine_int(sequence_time*3)*work_float_0+work_float_1;work_float_0=static_cast<float>(work_float_0*static_cast<double>(0.9f));
        double y=position_y;if(suika_surface(this)>=y){
            position_y=suika_surface(this);next_sequence_block();velocity_y=0.0f;position_x=work_float_1;float n=0.0f;float p[3];
            do{p[0]=static_cast<float>((n*45.0-20.0)+static_cast<float>(suika_random(40)));p[1]=static_cast<float>(static_cast<float>(suika_random(13))+12.0);p[2]=0.0f;spawn_offset(999,0,100.0,p,3);n=static_cast<float>(n+1.0);}while(n<8.0f);
        }
    }
    if((sequence_index==1 && sequence_time>=120) || (sequence_index==2 && work_short_2==1)){next_sequence_block();return;}
    if(advance())set_action_and_finalize(700);return;
case 797:
    if(!sequence_index && sequence_time>=0){next_sequence_block();return;}
    if(sequence_index==1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=suika_surface(this);zero_motion();ending_fragments811();return;}}
    if((!sequence_index || sequence_index==1) && sequence_time%5==0)ending_smoke999();
    if(sequence_index==3 && work_short_2==1){next_sequence_block();return;}if(advance())set_action_and_finalize(0);return;
case 798:
    if(!sequence_index && sequence_time>=0){next_sequence_block();return;}
    if(sequence_index==1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){event(30);select_sequence(2);position_y=suika_surface(this);zero_motion();ending_fragments811();return;}}
    if((!sequence_index || sequence_index==1) && sequence_time%4==0)ending_smoke999();
    if(sequence_index==3 && work_short_2==1){next_sequence_block();return;}if(advance())set_action_and_finalize(700);return;
    default:common_update();return;
    }
    advance();
}

}
