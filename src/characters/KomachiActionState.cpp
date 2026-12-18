#include "characters/KomachiActionState.hpp"
#include "battle/GlobalBattlePairState.hpp"
// Canonical JP1.06a 0x005E20E0 Komachi Fighter +0x28 action-state root.
// See docs/KOMACHI_ACTION_STATE_2026_10_28.md.
namespace th105 {
void KomachiActionStateView::dispatch_action_state_vslot28() {

default_center_x = 0;
default_center_y = 106;

if (fighter_category == 2 && hand_count > 0) {
    const short record_id = cards_55c[0].record_id_00;
    switch (record_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        card_expiration();
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        card_expiration();
        break;
    }
}
if (field_7a8 > 0)
    --field_7a8;
else
    field_7a8 = 0;
if (hit_stop || peer()->time_stop)
    return;

switch(current_action){

case 0:
    landing();
    if (velocity_x == 0.0f)
        landing_slide = 0;
    idle_motion();
    break;

case 1:
    landing();
    idle_motion();
    if (advance() && !frame_index)
        set_action_and_finalize(2);
    return;

case 2:
    landing();
    idle_motion();
    break;

case 3:
    landing();
    idle_motion();
    if (advance() && !frame_index)
        set_action_and_finalize(0);
    return;

case 4:
    landing();
    velocity_x = 4.5f;
    break;

case 5:
    landing();
    velocity_x = -4.5f;
    break;

case 6:
    normal_jump(0.0f);
    return;

case 7:
    normal_jump(4.5f);
    return;

case 8:
    normal_jump(-4.5f);
    return;

case 9:
    if (acceleration_y == 0.0f)
        acceleration_y = 0.6f;
    velocity_y -= acceleration_y;
    if (static_cast<unsigned char>(crossed())) {
        set_action_and_finalize(10);
        position_y = komachi_surface(this);
        zero_motion();
        return;
    }
    break;

case 10:
    landing();
    zero_motion();
    if (advance()) {
        if (!input_vertical)
            set_action_and_finalize(0);
        else
            set_action_and_finalize(2);
    }
    return;

case 197:recovery_jump(14.5f);return;
case 198:recovery_jump(-14.5f);return;
case 199:
    landing();if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
    if(!sequence_index && frame_index==12 && !frame_timer)face_peer();return;

case 200:
    landing();landing_slide=1;if(velocity_x>10.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<10.0f)velocity_x=10.0f;}advance();
    if(sequence_index==1){
        if(!(sequence_time%5))dash_dust(false);
        if(input_vertical<0){if(input_horizontal*signed_facing()>0)set_action_and_finalize(212);else set_action_and_finalize(211);return;}
        ++work_short_0;if((input_horizontal*signed_facing()<=0 && work_short_0>5) || work_short_0>45){set_action_and_finalize(204);return;}
    }
    if(entry(1)){velocity_x=10.0f;dash_effects(false,80.0,true);}return;
case 201:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!komachi_on_surface(this) && !(sequence_time%5))dash_dust(true);
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;position_y=komachi_surface(this);select_sequence(3);return;}}
    if(advance()){set_action_and_finalize(0);velocity_x=0.0f;return;}
    if(entry(1)){velocity_x=-12.0f;velocity_y=4.0f;acceleration_y=0.4f;dash_effects(true,80.0,false);}return;
case 202:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=komachi_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && !(sequence_time%5))dash_dust(false);advance();
    if(entry(1)){velocity_x=11.0f;velocity_y=-1.0f;acceleration_y=0.5f;dash_effects(false,110.0,true);}if(entry(2))flip();return;
case 203:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=komachi_surface(this);frame_timer=0;set_action_and_finalize(10);return;}
    if(sequence_index<3 && !(sequence_time%5))dash_dust(true);advance();
    if(entry(1)){velocity_x=-11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(true,120.0,false);}
    if(sequence_index==2 && !frame_timer && frame_index==3)flip();return;
case 204:
    landing();velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}if(advance()){set_action_and_finalize(0);zero_motion();landing_slide=0;}return;
case 208:{
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);zero_motion();return;}
    if(komachi_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=0.0f;velocity_y=20.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,ufacing(),1);return;}
case 209:{
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);zero_motion();return;}
    if(komachi_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0)velocity_y-=acceleration_y;
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=8.0f;velocity_y=16.0f;acceleration_y=0.6f;landing_slide=0;effect(63,position_x,position_y,ufacing(),1);return;}
case 210:{
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);zero_motion();return;}
    if(komachi_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0)velocity_y-=acceleration_y;
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=-8.0f;velocity_y=16.0f;acceleration_y=0.6f;landing_slide=0;effect(63,position_x,position_y,ufacing(),1);return;}
case 211:{
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);zero_motion();return;}
    if(komachi_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0)velocity_y-=acceleration_y;
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=2.0f;velocity_y=20.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,ufacing(),1);return;}
case 212:{
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);zero_motion();return;}
    if(komachi_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0)velocity_y-=acceleration_y;
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=8.0f;velocity_y=16.0f;acceleration_y=0.6f;landing_slide=0;effect(63,position_x,position_y,ufacing(),1);return;}

case 214:
    if(advance()){set_action_and_finalize(9);return;}if(entry(1))event(31);if(entry(6)){set_action_and_finalize(9);return;}
    if(input_vertical>0){
        if(input_horizontal*facing>0)work_short_1=-45;
        else if(input_horizontal*facing<0)work_short_1=-135;
        else work_short_1=-90;
    }else if(input_vertical<0){
        if(input_horizontal*facing>0)work_short_1=45;
        else if(input_horizontal*facing<0)work_short_1=135;
        else work_short_1=90;
    }else{
        if(input_horizontal*facing>0)work_short_1=0;
        else if(input_horizontal*facing<0)work_short_1=180;
    }
    if(sequence_index==5 || sequence_index==6)velocity_y-=acceleration_y;
    if(sequence_index>0 && sequence_index<5){
        ++work_short_3;work_short_2=static_cast<short>(work_short_1-static_cast<int>(work_float_1));
        if(work_short_2>180)work_short_2-=360;if(work_short_2<-180)work_short_2+=360;
        if(work_short_2>0){if(!weather)work_float_1=static_cast<float>(work_float_1+1.5);else work_float_1=static_cast<float>(work_float_1+0.5);}
        if(work_short_2<0){if(!weather)work_float_1=static_cast<float>(work_float_1-1.5);else work_float_1=static_cast<float>(work_float_1-0.5);}
        velocity_x=static_cast<float>(komachi_cosine(work_float_1)*work_float_0);
        velocity_y=static_cast<float>(komachi_sine(work_float_1)*work_float_0);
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
                   static_cast<float>(komachi_cosine(work_float_1)*100.0*facing+position_x),
                   static_cast<float>(komachi_sine(work_float_1)*100.0+position_y+100.0),
                   static_cast<unsigned char>(facing),1);
        }
        if((!input_d && work_short_3>10) || spirit<=0){
            if((!input_d && work_short_3>10) || spirit<=0){
                reset_action_scratch();
                if(sequence_index==1 || sequence_index==2){
                    unsigned char direction=ufacing();double x=position_x;
                    if(direction==1){if(peer()->position_x<x){facing=-1;velocity_x=-velocity_x;select_sequence(6);}else select_sequence(5);}
                    else if(peer()->position_x>x){facing=static_cast<signed char>(-direction);velocity_x=-velocity_x;select_sequence(6);}
                    else select_sequence(5);
                }
                if(sequence_index==3 || sequence_index==4){
                    unsigned char direction=ufacing();double x=position_x;
                    if(direction==1){if(peer()->position_x<x){facing=-1;velocity_x=-velocity_x;select_sequence(5);}else select_sequence(6);}
                    else if(peer()->position_x>x){facing=static_cast<signed char>(-direction);velocity_x=-velocity_x;select_sequence(5);}
                    else select_sequence(6);
                }
                return;
            }
        }
    }
    if(static_cast<unsigned char>(crossed())){position_y=komachi_surface(this);acceleration_y=0.0f;velocity_y=0.0f;
        if(sequence_index<5){reset_action_scratch();set_action_and_finalize(215);}
        else{set_action_and_finalize(10);zero_motion();}}
    return;


case 215:
    landing();if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+0.75);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);return;
case 220:high_jump(0.0f,20.0f,0.65f,true,true);return;
case 221:high_jump(8.0f,16.0f,0.6f,true,true);return;
case 222:high_jump(-8.0f,16.0f,0.6f,true,true);return;
case 223:
    landing();landing_slide=1;advance();
    if(sequence_index==1){if(!(sequence_time%5))dash_dust(false);++work_short_0;if((input_horizontal*signed_facing()<=0 && work_short_0>15) || work_short_0>45){set_action_and_finalize(204);return;}}
    if(entry(1)){velocity_x=5.0f;dash_effects(false,80.0,true);}return;
case 224:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!komachi_on_surface(this) && !(sequence_time%5))dash_dust(true);
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;position_y=komachi_surface(this);select_sequence(3);return;}}
    if(advance()){set_action_and_finalize(0);velocity_x=0.0f;return;}
    if(entry(1) && !work_short_0){work_short_0=1;velocity_x=-10.0f;velocity_y=4.0f;acceleration_y=0.4f;dash_effects(true,80.0,false);}return;
case 225:
    if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=komachi_surface(this);set_action_and_finalize(10);return;}}
    if(sequence_index>=2 && !(sequence_time%5))dash_dust(true);if(advance())set_action_and_finalize(9);
    if(entry(1)){velocity_x=-11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(true,120.0,false);}if(entry(3))flip();return;
case 226:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=komachi_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index==1 && !(sequence_time%5))dash_dust(false);if(advance())set_action_and_finalize(9);
    if(entry(1)){velocity_x=11.0f;velocity_y=-1.0f;acceleration_y=0.5f;dash_effects(false,110.0,true);}if(entry(3))flip();return;

case 300:
    landing();if(directional(0))return;if(landing_slide)decelerate(0.5,true);if(velocity_x>0.0f)decelerate(0.5,false);
    if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==2){event(27);landing_slide=0;}return;
case 301:landing();if(!directional(0))normal301();return;
case 302:
    landing();if(directional(1))return;if(!input_a)work_flag_0=0;
    if(advance()){set_action_and_finalize(0);return;}if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==4 && work_flag_0){charge(246,90.0);return;}if(!frame_timer && frame_index==1){event(29);velocity_x=20.0f;}if(frame_index>=2)decelerate(5.0,false);}
    if(sequence_index==1){if(!frame_timer && frame_index==1)ring817();decelerate(5.0,false);}return;
case 303:
    landing();if(directional(0))return;if(landing_slide>0)decelerate(static_cast<double>(0.6f),true);if(advance())set_action_and_finalize(2);
    if(!frame_timer && frame_index==2)event(27);return;
case 304:
    landing();if(directional(1))return;if(!input_a)work_flag_0=0;if(landing_slide)decelerate(0.5,true);
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==3){if(work_flag_0){charge(-45,40.0);return;}event(29);}
    if(sequence_index==1 && !frame_timer && frame_index==1)ring817();return;
case 305:
    landing();if(directional(1))return;if(frame_index>=2)decelerate(0.75,false);if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==2)event(28);return;
case 306:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);if(!sequence_index && !frame_timer && frame_index==4)event(28);return;
case 307:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);if(!sequence_index && !frame_timer && frame_index==4)event(29);return;
case 308:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);if(!sequence_index && !frame_timer && frame_index==5)event(29);return;
case 309:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index && !frame_timer){if(frame_index==5){if(velocity_y<8.0f)velocity_y=8.0f;acceleration_y=0.5f;}if(!frame_timer && frame_index==6)event(29);}return;
case 310:
    if(!sequence_index){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;position_y=komachi_surface(this);next_sequence_block();return;}}
    if(sequence_index==1){landing();decelerate(0.5,false);}if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer && frame_index==4)event(29);return;
case 320:
    landing();if(directional(0))return;if(frame_index>=7)velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f)velocity_x=0.0f;
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==3)velocity_x=10.0f;if(!frame_timer){if(frame_index==5){event(28);landing_slide=0;}if(!frame_timer && frame_index==7)velocity_x=static_cast<float>(velocity_x*0.25);}}return;
case 321:
    landing();if(directional(1))return;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==4)event(29);return;
case 322:
    landing();if(directional(1))return;if(landing_slide)decelerate(0.5,true);if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer){if(frame_index==8){event(29);velocity_x=15.0f;}if(!frame_timer && frame_index==10)velocity_x=0.0f;}return;


case 400:ground800(false,-20.0f,10.0f);return;
case 401:ground800(true,-40.0f,-20.0f);return;
case 402:
    landing();if(!input_b)work_flag_0=0;
    if(work_short_0==1 && !sequence_index)stream800(8,20.0,-5,160.0,false,false);
    if(advance())set_action_and_finalize(2);if(entry(1)){set_action_and_finalize(2);return;}
    if(!sequence_index && !frame_timer && frame_index==4)start800(-80.0f,-45.0f,false);return;
case 404:
    if(sequence_index==2)landing();if(!input_b)work_flag_0=0;velocity_y-=acceleration_y;
    if(sequence_index<2 && static_cast<unsigned char>(crossed())){select_sequence(2);byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}
    if(work_short_0==1){if(!sequence_index)stream800(6,15.0,105,162.0,false,false);if(sequence_index==1)stream800(10,25.0,105,162.0,false,false);}
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}if(entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==3 && work_flag_0==1){charge(-20,145.0);return;}
        if(!frame_timer && frame_index==8)start800(-30.0f,10.0f,false);
        if(!frame_timer && frame_index==12)acceleration_y=0.5f;
    }
    if(sequence_index==1 && !frame_timer){if(frame_index==6)start800(-30.0f,10.0f,false);if(!frame_timer && frame_index==10)acceleration_y=0.5f;}return;
case 405:
    if(sequence_index==2)landing();if(!input_b)work_flag_0=0;velocity_y-=acceleration_y;
    if(sequence_index<2){if(static_cast<unsigned char>(crossed())){select_sequence(2);byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}}
    if(work_short_0==1 && !sequence_index)stream800(10,0.0,100,160.0,false,true);
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}if(entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){if(!frame_timer && frame_index==6){charge_card_gauge(30);work_float_2=0.0f;work_short_0=1;counter(200,45);}if(!frame_timer && frame_index==12)acceleration_y=0.5f;}return;
case 406:
    if(sequence_index==2)landing();if(!input_b)work_flag_0=0;velocity_y-=acceleration_y;
    if(sequence_index<2 && static_cast<unsigned char>(crossed())){select_sequence(2);acceleration_y=0.0f;byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}
    if(work_short_0==1){if(!sequence_index)stream800(6,15.0,75,110.0,false,false);if(sequence_index==1)stream800(10,25.0,75,110.0,false,false);}
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}if(entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){if(!frame_timer && frame_index==3 && work_flag_0==1){charge(-20,190.0);return;}if(!frame_timer && frame_index==6)start800(20.0f,50.0f,true);if(!frame_timer && frame_index==9)acceleration_y=0.5f;}
    if(sequence_index==1 && !frame_timer){if(frame_index==3)start800(20.0f,40.0f,true);if(!frame_timer && frame_index==7)acceleration_y=0.5f;}return;
case 408:landing();decelerate(0.5,false);if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==5)event(29);return;
case 409:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=komachi_surface(this);return;}
    if(advance())set_action_and_finalize(9);return;
case 410:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==5){charge_card_gauge(50);counter(200,60);dispatch_character_wave_handle(1);aim(-40.0f,40.0f);float p[3]={work_float_2,3.0f,0.0f};spawn_offset(801,87,184.0,p,3);}return;

case 411:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index){if(!frame_timer && frame_index==7 && work_flag_0){charge(-100,164.0);return;}if(!frame_timer && frame_index==10)fan801(10.0,7.0,24.0f,35.0,120.0,false,-10.0f,10.0f);}
    if(sequence_index==1 && !frame_timer && frame_index==4)fan801(10.0,7.0,24.0f,35.0,120.0,true,-10.0f,10.0f);return;
case 412:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==13){
        charge_card_gauge(50);field_7a8=10;counter(200,60);dispatch_character_wave_handle(15);
        float p[3]={0.0f,85.0f,4.0f};spawn(801,static_cast<float>(84*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
        p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(80)))-40.0);p[1]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(80)))-40.0);spawn(801,static_cast<float>(84*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
        p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(80)))-40.0);p[1]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(80)))-40.0);spawn(801,static_cast<float>(84*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
    }return;
case 414:
    if(sequence_index==2)landing();velocity_y-=acceleration_y;
    if(sequence_index<2 && static_cast<unsigned char>(crossed())){select_sequence(2);byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}
    if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}if(entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer){
        if(frame_index==5){charge_card_gauge(50);counter(200,60);dispatch_character_wave_handle(1);aim(-40.0f,40.0f);float p[3]={work_float_2,3.0f,0.0f};spawn_offset(801,65,175.0,p,3);}
        if(!frame_timer && frame_index==10)acceleration_y=0.5f;
    }return;
case 415:
    if(sequence_index==2)landing();velocity_y-=acceleration_y;
    if(sequence_index<2 && static_cast<unsigned char>(crossed())){select_sequence(2);byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}
    if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(9);if(entry(2))set_action_and_finalize(9);
    if(!sequence_index){if(!frame_timer && frame_index==2 && work_flag_0){charge(-70,170.0);return;}if(!frame_timer && frame_index==4)fan801(15.0,10.0,24.0f,0.0,140.0,false,-10.0f,10.0f);if(!frame_timer && frame_index==9)acceleration_y=0.5f;}
    if(sequence_index==1 && !frame_timer){if(frame_index==3)fan801(15.0,10.0,24.0f,0.0,140.0,true,-10.0f,10.0f);if(!frame_timer && frame_index==8)acceleration_y=0.5f;}return;
case 416:
    if(sequence_index==2)landing();velocity_y-=acceleration_y;
    if(sequence_index<2 && static_cast<unsigned char>(crossed())){select_sequence(2);byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}
    if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(9);if(entry(2))set_action_and_finalize(9);
    if(!sequence_index){if(!frame_timer && frame_index==4 && work_flag_0){charge(-104,224.0);return;}if(!frame_timer && frame_index==7){velocity_x=-5.0f;velocity_y=7.5f;acceleration_y=0.5f;fan801(10.0,5.0,16.0f,0.0,100.0,false,40.0f,70.0f);}}
    if(sequence_index==1 && !frame_timer && frame_index==4){velocity_x=-5.0f;velocity_y=7.5f;acceleration_y=0.5f;fan801(10.0,5.0,16.0f,0.0,100.0,true,40.0f,70.0f);}return;
case 418:
    landing();decelerate(0.5,false);if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==8){event(29);landing_slide=0;}return;


case 500:
    landing();skill_index=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==10){float p[3]={0.0f,10.0f,0.0f};spawn(810,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);skill_cost(10);}return;
case 501:
    landing();skill_index=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==10){float p[3]={0.0f,20.0f,0.0f};spawn(810,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);skill_cost(10);}return;
case 505:ground811(0.0f,3.0f);return;
case 506:ground811(2.0f,5.0f);return;
case 507:
    if(sequence_index==2)landing();
    if(sequence_index<=1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=komachi_surface(this);zero_motion();return;}}
    skill_index=4;if(advance())set_action_and_finalize(0);if(entry(1)||entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer){if(frame_index==7)shot811(0.0f,3.0f);if(!frame_timer && frame_index==12)acceleration_y=0.25f;}return;
case 508:
    if(sequence_index==2)landing();
    if(sequence_index<=1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=komachi_surface(this);zero_motion();return;}}
    skill_index=4;if(advance())set_action_and_finalize(0);if(entry(1)||entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer){if(frame_index==6)shot811(1.0f,4.0f);if(!frame_timer && frame_index==11)acceleration_y=0.25f;}return;
case 510:
    landing();skill_index=8;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==10){
        float p[3]={0.0f,10.0f,0.0f};if(skill_level_8>=4)p[2]=2.0f;
        if(facing==1)spawn(812,static_cast<float>(g_global_battle_setup_state.viewport_right_64+100.0),position_y,-1,1,p,3);
        else spawn(812,static_cast<float>(g_global_battle_setup_state.viewport_left_5c-100.0),position_y,static_cast<signed char>(-facing),1,p,3);
        skill_cost(10);
    }return;
case 511:
    landing();skill_index=8;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==10){
        float p[3]={0.0f,10.0f,0.0f};if(skill_level_8>=4)p[2]=2.0f;
        if(facing==-1)spawn(812,static_cast<float>(g_global_battle_setup_state.viewport_right_64+100.0),position_y,-1,1,p,3);
        else spawn(812,static_cast<float>(g_global_battle_setup_state.viewport_left_5c-100.0),position_y,facing,1,p,3);
        skill_cost(10);
    }return;
case 520:stream815(20.0);return;
case 521:stream815(25.0);return;
case 525:
    landing();skill_index=5;
    if(sequence_index==1 && sweep817(1.0f,10.0,40))return;
    if(sequence_index==3 && sweep817(1.5f,20.0,40))return;
    if(advance())set_action_and_finalize(0);if(entry(3)){set_action_and_finalize(0);return;}
    if(entry(1)){sweep_entry();if(skill_level_5>=4)select_sequence(3);}return;
case 526:
    landing();skill_index=5;decelerate(0.25,false);
    if(sequence_index==1 && sweep817(1.0f,10.0,65))return;
    if(sequence_index==3 && sweep817(1.5f,20.0,65))return;
    if(advance())set_action_and_finalize(0);if(entry(3)){set_action_and_finalize(0);return;}
    if(entry(1)){sweep_entry();if(skill_level_5>=4){select_sequence(3);return;}}
    if(!sequence_index && !frame_timer && frame_index==5)velocity_x=10.0f;return;
case 540:{
    skill_index=2;if(sequence_index==3)landing();if(advance())set_action_and_finalize(9);
    if(entry(2)){
        if(peer()->current_action<=599){
            float p[3]={0.0f,0.0f,1.0f};spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            p[1]=0.0f;p[2]=2.0f;spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            if(skill_level_2!=4){peer()->melee_invulnerable_time=15;peer()->bullet_invulnerable_time=15;}
            if(komachi_on_surface(this)){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(p[0]>=0.0f && p[0]<=180.0f)spawn(817,position_x,position_y,facing,1,p,3);
                    else spawn(817,position_x,position_y,facing,-1,p,3);}
            }
            if(komachi_on_surface(peer())){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(!(p[0]>=0.0f && p[0]<=180.0f))spawn(817,peer()->position_x,peer()->position_y,facing,-1,p,3);
                    else spawn(817,peer()->position_x,peer()->position_y,facing,1,p,3);}
            }
            work_float_0=position_x;work_float_1=position_y;position_x=peer()->position_x;position_y=peer()->position_y;peer()->position_x=work_float_0;peer()->position_y=work_float_1;
        }
        dispatch_character_wave_handle(13);counter(200,120);charge_card_gauge(50);work_short_4=1;
    }
    if(entry(3) && !komachi_on_surface(this)){select_sequence(4);return;}
    if(entry(4)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,0.0f};spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);p[1]=1.0f;spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);}
    if(sequence_index==4 && !frame_timer && frame_index==1)acceleration_y=0.5f;return;}
case 541:{
    skill_index=2;if(sequence_index==3)landing();if(advance())set_action_and_finalize(9);
    if(entry(2)){
        if(peer()->current_action<=599){
            float p[3]={0.0f,0.0f,1.0f};spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            p[1]=0.0f;p[2]=2.0f;spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            if(komachi_on_surface(this)){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(p[0]>=0.0f && p[0]<=180.0f)spawn(817,position_x,position_y,facing,1,p,3);
                    else spawn(817,position_x,position_y,facing,-1,p,3);}
            }
            if(komachi_on_surface(peer())){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(!(p[0]>=0.0f && p[0]<=180.0f))spawn(817,peer()->position_x,peer()->position_y,facing,-1,p,3);
                    else spawn(817,peer()->position_x,peer()->position_y,facing,1,p,3);}
            }
            if(skill_level_2==4){
                float ring[3]={0.0f,0.0f,4.0f};
                for(float n=0.0f;n<6.0f;n=static_cast<float>(n+1.0)){
                    float angle=static_cast<float>(-n*60.0);
                    spawn(820,
                          static_cast<float>(komachi_cosine(angle)*200.0*facing+position_x),
                          static_cast<float>(komachi_sine(angle)*200.0+(static_cast<double>(position_y)+100.0)),
                          static_cast<unsigned char>(facing),1,ring,3);
                }
            }else{peer()->melee_invulnerable_time=15;peer()->bullet_invulnerable_time=15;}
            work_float_0=position_x;work_float_1=position_y;position_x=peer()->position_x;position_y=peer()->position_y;peer()->position_x=work_float_0;peer()->position_y=work_float_1;
        }
        dispatch_character_wave_handle(13);counter(200,120);charge_card_gauge(50);work_short_4=1;
    }
    if(entry(3) && !komachi_on_surface(this)){select_sequence(4);return;}
    if(entry(4)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,0.0f};spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);p[1]=1.0f;spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);}
    if(sequence_index==4 && !frame_timer && frame_index==1)acceleration_y=0.5f;return;}
case 542:{
    skill_index=2;if(sequence_index==3)landing();if(advance())set_action_and_finalize(9);
    if(entry(2)){
        if(peer()->current_action<=599){
            float p[3]={0.0f,0.0f,1.0f};spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            p[1]=0.0f;p[2]=2.0f;spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            if(komachi_on_surface(this)){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(p[0]>=0.0f && p[0]<=180.0f)spawn(817,position_x,position_y,facing,1,p,3);
                    else spawn(817,position_x,position_y,facing,-1,p,3);}
            }
            if(komachi_on_surface(peer())){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(!(p[0]>=0.0f && p[0]<=180.0f))spawn(817,peer()->position_x,peer()->position_y,facing,-1,p,3);
                    else spawn(817,peer()->position_x,peer()->position_y,facing,1,p,3);}
            }
            if(skill_level_6!=4){peer()->melee_invulnerable_time=15;peer()->bullet_invulnerable_time=15;}
            work_float_0=position_x;work_float_1=position_y;position_x=peer()->position_x;position_y=peer()->position_y;peer()->position_x=work_float_0;peer()->position_y=work_float_1;
        }
        dispatch_character_wave_handle(13);counter(200,120);charge_card_gauge(50);work_short_4=1;
    }
    if(entry(3) && !komachi_on_surface(this)){select_sequence(4);return;}
    if(entry(4)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,0.0f};spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);p[1]=1.0f;spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);}
    if(sequence_index==4 && !frame_timer && frame_index==1)acceleration_y=0.5f;return;}
case 543:{
    skill_index=2;if(sequence_index==3)landing();if(advance())set_action_and_finalize(9);
    if(entry(2)){
        if(peer()->current_action<=599){
            float p[3]={0.0f,0.0f,1.0f};spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            p[1]=0.0f;p[2]=2.0f;spawn_offset(820,0,100.0,p,3);
            p[1]=1.0f;spawn(820,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            if(komachi_on_surface(this)){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(p[0]>=0.0f && p[0]<=180.0f)spawn(817,position_x,position_y,facing,1,p,3);
                    else spawn(817,position_x,position_y,facing,-1,p,3);}
            }
            if(komachi_on_surface(peer())){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(!(p[0]>=0.0f && p[0]<=180.0f))spawn(817,peer()->position_x,peer()->position_y,facing,-1,p,3);
                    else spawn(817,peer()->position_x,peer()->position_y,facing,1,p,3);}
            }
            if(skill_level_2==4){
                float ring[3]={0.0f,0.0f,4.0f};
                for(float n=0.0f;n<6.0f;n=static_cast<float>(n+1.0)){
                    float angle=static_cast<float>(-n*60.0);
                    spawn(820,
                          static_cast<float>(komachi_cosine(angle)*200.0*facing+position_x),
                          static_cast<float>(komachi_sine(angle)*200.0+(static_cast<double>(position_y)+100.0)),
                          static_cast<unsigned char>(facing),1,ring,3);
                }
            }else{peer()->melee_invulnerable_time=15;peer()->bullet_invulnerable_time=15;}
            work_float_0=position_x;work_float_1=position_y;position_x=peer()->position_x;position_y=peer()->position_y;peer()->position_x=work_float_0;peer()->position_y=work_float_1;
        }
        dispatch_character_wave_handle(13);counter(200,120);charge_card_gauge(50);work_short_4=1;
    }
    if(entry(3) && !komachi_on_surface(this)){select_sequence(4);return;}
    if(entry(4)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,0.0f};spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);p[1]=1.0f;spawn(820,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);}
    if(sequence_index==4 && !frame_timer && frame_index==1)acceleration_y=0.5f;return;}
case 545:ground821(input_b);return;
case 546:ground821(input_c);return;
case 550:movement822(input_b,input_c,false);return;
case 551:movement822(input_c,input_b,true);return;

case 560:ground825(input_b);return;
case 561:ground825(input_c);return;
case 562:{
    if(sequence_index==5)landing();skill_index=3;velocity_y-=acceleration_y;double y=velocity_y+static_cast<double>(position_y);
    if(komachi_surface(this)>=y && velocity_y<0.0f && sequence_index<5){select_sequence(5);acceleration_y=0.0f;byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}
    if(sequence_index<2 && !input_c)work_flag_0=0;
    if(work_short_0>0 && (sequence_index==2 || sequence_index==3)){
        if(work_short_0%4==1){charge_card_gauge(10);collision_result=1;aim_short();dispatch_character_wave_handle(9);if(work_short_4==1)burst808();else burst808();}++work_short_0;
    }
    if(advance())set_action_and_finalize(0);if(entry(5)){set_action_and_finalize(9);return;}
    if(sequence_index==1 && sequence_time>4 && (!work_flag_0||sequence_time>25))next_sequence_block();
    if(entry(1)){if(work_flag_0==1){int direction=ufacing();effect(62,static_cast<float>(position_x-23*static_cast<signed char>(direction)),static_cast<float>(position_y+107.0),static_cast<unsigned char>(direction),1);}
        float p[3]={0.0f,0.0f,4.0f};spawn_offset(808,-23,107.0,p,3);}
    if(sequence_index==2 && frame_index==2 && !frame_timer){work_short_0=1;counter(200,120);}
    if(sequence_index==3 && ((sequence_time>10 && !work_flag_0)||sequence_time>25))next_sequence_block();
    if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;return;}
case 565:ground827(input_b);return;
case 566:ground827(input_c);return;
case 567:{
    if(sequence_index==5)landing();skill_index=7;velocity_y-=acceleration_y;double y=velocity_y+static_cast<double>(position_y);
    if(komachi_surface(this)>=y && velocity_y<0.0f && sequence_index<5){select_sequence(5);acceleration_y=0.0f;byte_47f=0;position_y=komachi_surface(this);zero_motion();return;}
    if(sequence_index<2 && !input_c)work_flag_0=0;
    if(sequence_index==2 && frame_index==2 && !frame_timer){aim_short();dispatch_character_wave_handle(29);collision_result=1;counter(200,60);charge_card_gauge(50);float p[3]={0.0f,0.0f,0.0f};if(work_short_4==1)spawn_offset(824,48,104.0,p,3);else spawn_offset(824,48,104.0,p,3);}
    if(advance())set_action_and_finalize(0);if(entry(1)){float p[3]={0.0f,0.0f,4.0f};spawn_offset(824,-48,104.0,p,3);}
    if(entry(5)){set_action_and_finalize(9);return;}
    if(sequence_index==1 && sequence_time>10 && (!work_flag_0||sequence_time>25))next_sequence_block();
    if(sequence_index==3 && sequence_time>40)next_sequence_block();
    if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;return;}

case 599:
    if(work_short_0>0 && frame_index<7 && work_short_0<12){
        work_short_2=static_cast<short>(komachi_random_u32()%35u);
        float p[3]={static_cast<float>(-20-work_short_2),static_cast<float>(static_cast<short>(komachi_random_u32()%5u+10)),0.0f};
        spawn(807,static_cast<float>(20*signed_facing()*(work_short_0+1)+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
        p[0]=static_cast<float>(komachi_random_u32()%360u);p[1]=0.0f;p[2]=1.0f;
        spawn(801,static_cast<float>(20*signed_facing()*(work_short_0+1)+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
        if(work_short_0==1){dispatch_character_wave_handle(0);counter(200,120);}++work_short_0;
    }
    if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==5)work_short_0=1;return;

case 600:
    if((!sequence_index && frame_index>=10) || sequence_index==1 || sequence_index==4)landing();texture(4,2);
    if(sequence_index==1){
        velocity_x=field_fc+velocity_x;if(velocity_x>25.0f)velocity_x=17.5f;
        if(collision_result && ++work_short_0>=10){work_short_0=0;remaining_hits=1;collision_result=0;}
        if(!(sequence_time%2))spell_ground_particles(850,90,-45.0,5.0,1.0f);
        if(sequence_time>=50){remaining_hits=1;collision_result=0;next_sequence_block();return;}
    }
    if(sequence_index==2 && frame_index<=1){decelerate(1.0,false);spell_ground_particles(850,60,-10.0,10.0,1.0f);}
    if(sequence_index==3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=komachi_surface(this);next_sequence_block();return;}}
    if(advance()){set_action_and_finalize(0);zero_motion();return;}
    if(!sequence_index && !frame_timer){if(frame_index==2)spell_flash(0,100.0,1);if(!frame_timer && frame_index==11){velocity_x=5.0f;field_fc=1.0f;dispatch_character_wave_handle(50);}}
    if(entry(3)){velocity_x=-10.0f;velocity_y=8.0f;acceleration_y=0.75f;}return;
case 601:
    texture(4,2);landing();if(!sequence_index && collision_result==1){grab_peer();return;}
    if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){if(frame_index==2)spell_flash(-117,114.0,5);if(!frame_timer && frame_index==7){float p[3];ring817_at(p,120);}}
    if(sequence_index==1 && !frame_timer){
        if(frame_index==3)dispatch_character_wave_handle(51);
        if(!frame_timer && frame_index==14){work_float_0=static_cast<float>(peer()->health*0.5);if(work_float_0<=1.0f)work_float_0=0.0f;
            forward_hit_quantity(static_cast<int>(work_float_0),850,1,0);peer()->hit_velocity_x=24.0f;peer()->hit_velocity_y=15.0f;peer()->set_action_and_finalize(74);
            dispatch_character_wave_handle(52);layout(10.0f);float p[3];ring817_at(p,120);}
    }return;
case 602:
    texture(4,2);landing();
    if(work_short_0==1 && !sequence_index){if(!(work_short_1%5)){collision_result=1;aim(-10.0f,10.0f);dispatch_character_wave_handle(14);
        if(work_short_2<5){float p[3]={static_cast<float>(work_float_2-static_cast<double>(work_short_2)*18.0+25.0),7.0f,0.0f};spawn_offset(852,90,180.0,p,3);++work_short_2;}}++work_short_1;}
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){if(frame_index==2)spell_flash(0,140.0,1);if(!frame_timer && frame_index==4)work_short_0=1;}return;
case 603:
    if((!sequence_index && frame_index>=10) || sequence_index==1 || sequence_index==4)landing();texture(4,2);
    if(sequence_index==1){
        velocity_x=static_cast<float>(velocity_x+static_cast<double>(0.1f));if(velocity_x>4.0f)velocity_x=3.0f;
        if(!(sequence_time%2))spell_ground_particles(853,90,-45.0,5.0,3.0f);
        if(!(sequence_time%4) && sequence_time<=120){float p[3]={static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(12)))+6.0),static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(8)))+2.0),0.0f};
            if(facing==1)spawn(853,static_cast<float>(g_global_battle_setup_state.viewport_left_5c-50.0),static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(300)))+(static_cast<double>(position_y)+20.0)),1,1,p,3);
            else spawn(853,static_cast<float>(g_global_battle_setup_state.viewport_right_64+50.0),static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(300)))+(static_cast<double>(position_y)+20.0)),facing,1,p,3);}
        if(sequence_time>=150){next_sequence_block();return;}
    }
    if(sequence_index==2 && frame_index<=1){decelerate(static_cast<double>(0.1f),false);spell_ground_particles(853,60,-10.0,10.0,3.0f);}
    if(sequence_index==3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=komachi_surface(this);next_sequence_block();return;}}
    if(advance()){set_action_and_finalize(0);zero_motion();}
    if(!sequence_index && !frame_timer && frame_index==2)spell_flash(0,100.0,3);
    if(entry(3)){velocity_x=-3.0f;velocity_y=8.0f;acceleration_y=0.75f;}return;
case 604:
    texture(4,2);landing();if(!sequence_index && collision_result==1){grab_peer();return;}
    if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){if(frame_index==2)spell_flash(-117,114.0,5);if(!frame_timer && frame_index==6){float p[3];ring817_at(p,120);}}
    if(sequence_index==1 && !frame_timer && frame_index==3)dispatch_character_wave_handle(51);
    if(sequence_index==2){
        if(!sequence_time && !frame_timer && !frame_index){
            float p[3];
            for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(n*45.0);p[1]=0.0f;p[2]=0.0f;spawn_offset(854,0,100.0,p,3);}
            for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(n*45.0);p[1]=0.0f;p[2]=1.0f;spawn(854,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);}dispatch_character_wave_handle(55);
        }
        if(work_short_0==1){
            KomachiActionStateView *other=peer();work_float_0=static_cast<float>(other->health);work_float_1=static_cast<float>(health);other->health=static_cast<short>(static_cast<int>(work_float_1));health=static_cast<short>(static_cast<int>(work_float_0));
            layout(3.0f);float p[3];ring817_at(p,120);
            p[0]=0.0f;p[1]=0.0f;p[2]=5.0f;spawn(854,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            for(int n=6;n;--n){p[0]=static_cast<float>(komachi_random(360));p[1]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(75)))*static_cast<double>(0.1f)+10.0);p[2]=4.0f;spawn(854,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);}
            p[0]=0.0f;p[1]=0.0f;p[2]=5.0f;spawn_offset(854,0,100.0,p,3);
            for(int n=6;n;--n){p[0]=static_cast<float>(komachi_random(360));p[1]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(75)))*static_cast<double>(0.1f)+10.0);p[2]=4.0f;spawn(854,position_x,position_y,ufacing(),1,p,3);}
            dispatch_character_wave_handle(56);work_short_0=2;work_short_1=0;
        }
        if(work_short_0==2 && ++work_short_1>=30){peer()->hit_velocity_x=5.0f;peer()->hit_velocity_y=10.0f;peer()->set_action_and_finalize(71);next_sequence_block();}
    }return;
case 605:
    texture(4,2);landing();
    if(work_short_0==1 && !sequence_index){if(!(work_short_1%5)){dispatch_character_wave_handle(14);if(work_short_2<6){float p[3]={static_cast<float>(15.0-static_cast<double>(work_short_2)*60.0),7.0f,0.0f};spawn_offset(855,90,180.0,p,3);++work_short_2;}}++work_short_1;}
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){if(frame_index==2)spell_flash(0,140.0,3);if(!frame_timer && frame_index==4)work_short_0=1;}return;
case 606:
    texture(4,2);landing();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){if(frame_index==7)spell_flash(-102,164.0,4);if(!frame_timer && frame_index==10){float p[3]={0.0f,-80.0f,0.0f};spawn(856,peer()->position_x,1000.0f,ufacing(),1,p,3);dispatch_character_wave_handle(53);}}return;
case 611:
    texture(4,2);landing();if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){if(frame_index==5)spell_flash(-97,122.0,3);if(!frame_timer && frame_index==10){float p[3]={0.0f,10.0f,0.0f};spawn(861,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
        p[2]=4.0f;spawn(861,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),-1,p,3);dispatch_character_wave_handle(10);}}return;


case 695:
    landing();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==5){event(55);
        effect(140,position_x,static_cast<float>(position_y+100.0),ufacing(),1);
        effect(140,position_x,static_cast<float>(position_y+100.0),ufacing(),1);
        effect(140,position_x,static_cast<float>(position_y+100.0),ufacing(),1);
        effect(141,position_x,static_cast<float>(position_y+100.0),ufacing(),-1);effect(142,position_x,position_y,ufacing(),-1);}return;
case 696:landing();normal301();return;
case 710:
    if(sequence_index==1){
        if(sequence_time>=120)next_sequence_block();
        if(!(sequence_time%work_short_3)){
            dispatch_character_wave_handle(1);float p[3]={0.0f,static_cast<float>(static_cast<double>(work_short_0)+work_short_0),0.0f};
            work_float_2=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(150)))+50.0);
            double x_offset=komachi_cosine(static_cast<float>(komachi_random(360)))*work_float_2;
            work_float_0=static_cast<float>(x_offset+peer()->position_x);
            if(work_float_0<-50.0f)work_float_0=-50.0f;
            if(work_float_1<-150.0f)work_float_1=-150.0f;
            double y_offset=komachi_sine(static_cast<float>(komachi_random(360)))*work_float_2;
            work_float_1=static_cast<float>(y_offset+peer()->position_y);
            spawn(900,work_float_0,work_float_1,ufacing(),1,p,3);++work_short_0;
        }
    }
    if(advance())set_action_and_finalize(700);
    if(entry(1)){switch(g_battle_difficulty){case 3:case 2:work_short_3=10;break;case 1:work_short_3=15;break;case 0:work_short_3=20;break;}}return;
case 711:
    if(work_short_0>0)++work_short_1;if(advance())set_action_and_finalize(700);
    if(!frame_timer && frame_index==10){dispatch_character_wave_handle(18);work_short_0=1;float p[3];ring817_at(p,112);
        p[2]=6.0f;spawn(900,static_cast<float>(112*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);}return;
case 720:
    if(sequence_index==1 && sequence_time>=120)next_sequence_block();if(advance())set_action_and_finalize(700);
    if(entry(1)){
        dispatch_character_wave_handle(19);float p[3];
        for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
            if(!(p[0]>=0.0f && p[0]<=180.0f))spawn(817,position_x,position_y,ufacing(),-1,p,3);else spawn(817,position_x,position_y,ufacing(),1,p,3);}
        p[0]=0.0f;p[1]=10.0f;p[2]=0.0f;spawn(901,peer()->position_x,position_y,ufacing(),1,p,3);
        p[2]=4.0f;spawn(901,peer()->position_x,position_y,ufacing(),-1,p,3);
    }
    if(sequence_index==2 && !frame_timer && frame_index==3){
        float p[3];
        switch(g_battle_difficulty){
        case 3:p[0]=0.0f;p[1]=-80.0f;p[2]=13.0f;spawn(901,peer()->position_x,1000.0f,facing,1,p,3);break;
        case 2:p[0]=0.0f;p[1]=-70.0f;p[2]=12.0f;spawn(901,peer()->position_x,1000.0f,facing,1,p,3);break;
        case 1:p[0]=0.0f;p[1]=-60.0f;p[2]=11.0f;spawn(901,peer()->position_x,1000.0f,facing,1,p,3);break;
        case 0:p[0]=0.0f;p[1]=-50.0f;p[2]=10.0f;spawn(901,peer()->position_x,1000.0f,facing,1,p,3);break;
        }
        dispatch_character_wave_handle(53);
    }return;
case 730:
    if (sequence_index == 1 && sequence_time >= 120)
        next_sequence_block();
    if (advance())
        set_action_and_finalize(700);
    if (entry(1)) {
        dispatch_character_wave_handle(12);
        float base_angle = static_cast<float>(komachi_random(360));
        float jitter = static_cast<float>(
            static_cast<double>(static_cast<float>(komachi_random(20))) - 10.0);
        float coord;
        float packet[3];
        switch (g_battle_difficulty) {
        case 3:
            for (float n = 0.0f; n < 8.0f; n = static_cast<float>(n + 1.0)) {
                coord = static_cast<float>(n * 45.0 + base_angle);
                packet[0] = static_cast<float>(n * 45.0 + base_angle + jitter + 180.0);
                packet[1] = 6.0f;
                packet[2] = 0.0f;
                spawn(902,
                      komachi_cosine(-coord) * 500.0 * facing + opponent->position_x,
                      komachi_sine(-coord) * 500.0 + opponent->position_y + 100.0,
                      static_cast<unsigned char>(facing), 1, packet, 3);
            }
            for (float n = 0.0f; n < 8.0f; n = static_cast<float>(n + 1.0)) {
                double angle = n * 45.0 + base_angle + 22.5;
                coord = static_cast<float>(angle + 180.0);
                packet[0] = static_cast<float>(angle + jitter);
                packet[1] = 4.0f;
                packet[2] = 0.0f;
                spawn(902,
                      komachi_cosine(-coord) * 500.0 * facing + opponent->position_x,
                      komachi_sine(-coord) * 500.0 + opponent->position_y + 100.0,
                      static_cast<unsigned char>(facing), 1, packet, 3);
            }
            break;
        case 2:
            for (float n = 0.0f; n < 12.0f; n = static_cast<float>(n + 1.0)) {
                double angle = n * 30.0 + base_angle;
                coord = static_cast<float>(angle + 180.0);
                packet[0] = static_cast<float>(angle + jitter);
                packet[1] = 5.0f;
                packet[2] = 0.0f;
                spawn(902,
                      komachi_cosine(-coord) * 500.0 * facing + opponent->position_x,
                      komachi_sine(-coord) * 500.0 + opponent->position_y + 100.0,
                      static_cast<unsigned char>(facing), 1, packet, 3);
            }
            break;
        case 1:
            for (float n = 0.0f; n < 8.0f; n = static_cast<float>(n + 1.0)) {
                double angle = n * 45.0 + base_angle;
                coord = static_cast<float>(angle + 180.0);
                packet[0] = static_cast<float>(angle + jitter);
                packet[1] = 5.0f;
                packet[2] = 0.0f;
                spawn(902,
                      komachi_cosine(-coord) * 500.0 * facing + opponent->position_x,
                      komachi_sine(-coord) * 500.0 + opponent->position_y + 100.0,
                      static_cast<unsigned char>(facing), 1, packet, 3);
            }
            break;
        case 0:
            for (float n = 0.0f; n < 6.0f; n = static_cast<float>(n + 1.0)) {
                double angle = n * 60.0 + base_angle;
                coord = static_cast<float>(angle + 180.0);
                packet[0] = static_cast<float>(angle + jitter);
                packet[1] = 5.0f;
                packet[2] = 0.0f;
                spawn(902,
                      komachi_cosine(-coord) * 500.0 * facing + opponent->position_x,
                      komachi_sine(-coord) * 500.0 + opponent->position_y + 100.0,
                      static_cast<unsigned char>(facing), 1, packet, 3);
            }
            break;
        }
    }
    return;
case 732:
    if(sequence_index==3)landing();if(advance())set_action_and_finalize(704);
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,0.0f};spawn(930,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);
        p[1]=1.0f;spawn(930,position_x,static_cast<float>(position_y+100.0),ufacing(),-1,p,3);}
    if(entry(2)){
        if(peer()->current_action<=599){
            float p[3]={0.0f,0.0f,1.0f};spawn_offset(930,0,100.0,p,3);
            p[1]=1.0f;spawn(930,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            p[1]=0.0f;p[2]=2.0f;spawn_offset(930,0,100.0,p,3);
            p[1]=1.0f;spawn(930,peer()->position_x,static_cast<float>(peer()->position_y+100.0),ufacing(),1,p,3);
            if(komachi_on_surface(this)){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(p[0]>=0.0f && p[0]<=180.0f)spawn(817,position_x,position_y,facing,1,p,3);
                    else spawn(817,position_x,position_y,facing,-1,p,3);}
            }
            if(komachi_on_surface(peer())){
                for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
                    if(!(p[0]>=0.0f && p[0]<=180.0f))spawn(817,peer()->position_x,peer()->position_y,ufacing(),-1,p,3);
                    else spawn(817,peer()->position_x,peer()->position_y,ufacing(),1,p,3);}
            }
            work_float_0=position_x;work_float_1=position_y;position_x=peer()->position_x;position_y=peer()->position_y;peer()->position_x=work_float_0;peer()->position_y=work_float_1;
        }
        dispatch_character_wave_handle(13);work_short_4=1;
    }
    if(entry(3)){if(komachi_on_surface(this))set_action_and_finalize(700);else set_action_and_finalize(704);}
    if(entry(4)){set_action_and_finalize(700);return;}
    if(sequence_index==4 && !frame_timer && frame_index==1)acceleration_y=0.5f;return;
case 770:
    if(advance())set_action_and_finalize(700);
    if(!sequence_index && !frame_timer && frame_index==8){byte_655=1;finalize(-1);texture(2,-1);copy_health();control_step=0;control_phase=1;control_word_1=0;control_delay=0;control_word_0=0;event(23);}return;
case 795:
    if(!sequence_index){velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.3f));if(static_cast<unsigned char>(crossed())){select_sequence(1);event(30);position_y=komachi_surface(this);zero_motion();return;}}
    if(advance())set_action_and_finalize(700);return;
case 797:
    if(sequence_index<=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(3);event(30);position_y=komachi_surface(this);velocity_y=0.0f;return;}}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f){velocity_x=0.0f;position_x=480.0f;}if(position_x>480.0f)position_x=480.0f;}
    if(advance())set_action_and_finalize(0);return;
case 798:
    if(sequence_index<=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(3);event(30);position_y=komachi_surface(this);velocity_y=0.0f;return;}}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f){velocity_x=0.0f;position_x=800.0f;}if(position_x<800.0f)position_x=800.0f;}
    if(advance())set_action_and_finalize(700);return;

default:common_update();return;
}
advance();
}
}
