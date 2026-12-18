#include "characters/YukariActionState.hpp"
// Canonical exact JP 1.06a 0x0057B030 Yukari Fighter +0x28 action-state root.
// See docs/YUKARI_ACTION_STATE_2026_10_28.md.
namespace th105 {
void YukariActionStateView::dispatch_action_state_vslot28() {
default_center_x=0;default_center_y=100;
if(current_action>149 && current_action<159 && !work_flag_1) {
    work_flag_1=1;float p[1];
    if(current_action>149 && current_action<154) {
        p[0]=10.0f;spawn_offset(998,80,130.0,p,1);
        p[0]=-10.0f;spawn_offset(998,80,130.0,p,1);
    }
    if(current_action>153 && current_action<158) {
        p[0]=10.0f;spawn_offset(998,60,80.0,p,1);
        p[0]=-10.0f;spawn_offset(998,60,80.0,p,1);
    }
    if(current_action==158) {
        p[0]=10.0f;spawn_offset(998,75,140.0,p,1);
        p[0]=-10.0f;spawn_offset(998,75,140.0,p,1);
    }
}
if(hit_stop || opponent->time_stop)return;

switch(current_action) {
case 0:
    landing();if(velocity_x==0.0f)landing_slide=0;idle_motion();break;
case 1:
    landing();idle_motion();if(advance() && !frame_index)set_action_and_finalize(2);return;
case 2:
    landing();idle_motion();break;
case 3:
    landing();idle_motion();if(advance() && !frame_index)set_action_and_finalize(0);return;
case 4:landing();velocity_x=4.5f;break;
case 5:landing();velocity_x=-4.5f;break;
case 6:normal_jump(0.0f);return;
case 7:normal_jump(4.0f);return;
case 8:normal_jump(-4.0f);return;
case 9:
    if(acceleration_y==0.0f)acceleration_y=0.6f;
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    break;
case 10:
    landing();zero_motion();if(advance()){if(!input_vertical){set_action_and_finalize(0);return;}set_action_and_finalize(2);}return;
case 71:
    if(entry(1))ensure_recovery_object();
    if(sequence_index==1 && velocity_y<2.0f){next_sequence_block();return;}
    velocity_y-=acceleration_y;if(velocity_y>0.0f)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){recovery_land(97);layout(2.0f);event(22);return;}
    if(work_short_0>0)--work_short_0;recovery_slide(1.0,true);advance();return;
case 72:
    if(sequence_index==1 && velocity_y<2.0f){next_sequence_block();return;}
    if(entry(1))ensure_recovery_object();velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){recovery_land(97);layout(2.0f);event(22);return;}
    recovery_slide(1.0,false);advance();return;
case 73:
    if(static_cast<unsigned char>(crossed())){recovery_land(97);layout(5.0f);event(22);return;}
    advance();if(recovery_entry_sequence())return;
    if(--work_short_0<0)work_short_0=0;recovery_slide(2.5,true);return;
case 74:
    if(entry(1))ensure_recovery_object();
    if(sequence_index==1 && velocity_y<2.0f){next_sequence_block();return;}
    if(classify_fighter_x_boundary() && velocity_x<=-25.0f){set_action_and_finalize(76);return;}
    if(classify_fighter_x_boundary() && velocity_x<=-15.0f){set_action_and_finalize(78);return;}
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){recovery_land(97);layout(2.0f);event(22);return;}
    advance();return;
case 75:
    if(static_cast<unsigned char>(crossed())){recovery_land(97);layout(5.0f);event(22);return;}
    if(classify_fighter_x_boundary() && velocity_x<=-25.0f){set_action_and_finalize(76);return;}
    if(classify_fighter_x_boundary() && velocity_x<=-15.0f){set_action_and_finalize(78);return;}
    advance();recovery_entry_sequence();return;
case 76:
    if(sequence_index>0)rotation_z=static_cast<float>(rotation_z-30.0);
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){event(22);recovery_land(97);rotation_z=0.0f;layout(4.0f);reset_action_scratch();return;}
    advance();if(entry(1)){facing=static_cast<signed char>(-facing);velocity_x=-3.0f;velocity_y=10.0f;acceleration_y=0.5f;ensure_recovery_object();}return;
case 77:
    rotation_z=static_cast<float>(rotation_z-30.0);velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){event(22);recovery_land(97);rotation_z=0.0f;layout(2.0f);reset_action_scratch();return;}
    if(entry(1))ensure_recovery_object();advance();return;
case 78:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){event(22);recovery_land(97);layout(2.0f);return;}
    advance();if(entry(1)){facing=static_cast<signed char>(-facing);velocity_x=-5.0f;velocity_y=3.0f;acceleration_y=0.5f;ensure_recovery_object();}return;
case 88:
    if(static_cast<unsigned char>(crossed())){recovery_land(89);layout(5.0f);event(22);return;}
    advance();if(recovery_entry_sequence())return;
    if(--work_short_0<0)work_short_0=0;recovery_slide(2.5,true);return;
case 89:
    if(sequence_index>0){rotation_z=static_cast<float>(rotation_z-40.0);velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){recovery_land(97);rotation_z=0.0f;layout(2.0f);reset_action_scratch();event(22);return;}}
    advance();if(entry(1)){velocity_x=static_cast<float>(work_short_0*0.0025f);velocity_y=static_cast<float>(-work_short_1*0.0025f);acceleration_y=0.25f;default_center_x=0;default_center_y=85;center_x=static_cast<float>(default_center_x);center_y=static_cast<float>(default_center_y);}return;
case 145:
    if(entry(1))ensure_recovery_object();
    if(sequence_index==1 && velocity_y<2.0f){next_sequence_block();return;}
    velocity_y-=acceleration_y;if(velocity_y>0.0f)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){recovery_land(97);layout(2.0f);event(22);return;}
    if(work_short_0>0)--work_short_0;recovery_slide(1.0,true);advance();return;
case 197:
    if(!frame_timer && !frame_index)packet981_pair();
    if(!frame_index || frame_index>=22)landing();
    if(recover_action())return;
    if(!frame_timer && frame_index==9)velocity_x=30.0f;
    if(!frame_timer && frame_index==10){velocity_x=0.0f;packet981(3.0f);}
    if(!frame_timer && frame_index==23)ground_face();return;
case 198:
    if(!frame_timer && !frame_index)packet981_pair();
    if(!frame_index || frame_index>=22)landing();
    if(recover_action())return;
    if(!frame_timer && frame_index==9)velocity_x=-30.0f;
    if(!frame_timer && frame_index==10){velocity_x=0.0f;packet981(3.0f);}
    if(!frame_timer && frame_index==23)ground_face();return;
case 199:
    if(!frame_index || frame_index>=22)landing();
    if(!frame_timer && !frame_index)packet981_pair();
    if(recover_action())return;
    if(!frame_timer && frame_index==10 && hand_count>0) {
        if(fighter_category==2 && cards_55c[0].record_id_00>=16 && cards_55c[0].record_id_00<=19){color_alpha=0;position_x=640.0f;position_y=200.0f;set_action_and_finalize(750);facing=1;return;}
        packet981(3.0f);
    }
    if(!frame_timer && frame_index==23)ground_face();return;
case 200:
    landing();landing_slide=1;if(velocity_x>8.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<8.0f)velocity_x=8.0f;}
    advance();
    if(!sequence_index && !frame_timer && frame_index==3){velocity_x=11.0f;dash_effects(false,80.0,true);}
    if(sequence_index==1) {
        if(sequence_time%5==0)dash_dust(false);
        if(input_vertical<0){if(input_horizontal*facing>0)set_action_and_finalize(212);else set_action_and_finalize(211);return;}
        ++work_short_0;if((input_horizontal*facing<=0 && work_short_0>5) || work_short_0>60)set_action_and_finalize(204);
    }return;
case 201:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!yukari_on_surface(this) && sequence_time%5==0)dash_dust(true);
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;acceleration_y=0.0f;position_y=yukari_surface(this);select_sequence(3);return;}}
    if(sequence_index==5 && sequence_time>=10) {
        if(facing==1){position_x=1240.0f;position_y=yukari_surface(this);}else{position_x=40.0f;position_y=yukari_surface(this);}
        if(sequence_time==70){float p[3]={0.0f,0.0f,1.0f};spawn(849,static_cast<float>(200*facing+static_cast<double>(position_x)),static_cast<float>(position_y+70.0),static_cast<signed char>(-facing),-1,p,3);}
    }
    if(advance()){set_action_and_finalize(0);velocity_x=0.0f;return;}
    if(entry(1)){velocity_x=-10.0f;velocity_y=5.0f;acceleration_y=0.6f;dash_effects(true,80.0,false);}
    if(entry(4)){set_action_and_finalize(0);velocity_x=0.0f;return;}
    if(entry(5)){if(facing==1)dispatch_character_wave_handle(4);else dispatch_character_wave_handle(5);float p[3]={0.0f,0.0f,0.0f};spawn(849,position_x,position_y,facing,-1,p,3);}return;
case 202:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yukari_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);
    advance();if(!sequence_index && !frame_timer && frame_index==3){velocity_x=9.0f;velocity_y=5.0f;acceleration_y=0.45f;dash_effects(false,110.0,true);}
    if(sequence_index==2 && !frame_timer && frame_index==3)flip();return;
case 203:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yukari_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index<3 && sequence_time%5==0)dash_dust(true);advance();
    if(!sequence_index){if(!frame_timer && frame_index==1){velocity_x=-9.0f;velocity_y=5.0f;acceleration_y=0.45f;dash_effects(true,120.0,false);}if(!sequence_index && !frame_timer && frame_index==9)flip();}return;
case 204:
    landing();velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}if(advance()){set_action_and_finalize(0);landing_slide=0;}return;
case 208:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=0.0f;velocity_y=20.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 209:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=9.0f;velocity_y=15.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 210:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=-9.0f;velocity_y=15.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 211:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=1.0f;velocity_y=18.5f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 212:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=10.0f;velocity_y=15.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 214: {
    if(advance()){set_action_and_finalize(9);return;}
    if(entry(1))event(31);if(entry(6)){set_action_and_finalize(9);return;}
    if(input_vertical>0){if(input_horizontal*facing>0)work_short_1=-45;else if(input_horizontal*facing<0)work_short_1=-135;else work_short_1=-90;}
    else if(input_vertical<0){if(input_horizontal*facing>0)work_short_1=45;else if(input_horizontal*facing<0)work_short_1=135;else work_short_1=90;}
    else{if(input_horizontal*facing>0)work_short_1=0;else if(input_horizontal*facing<0)work_short_1=180;}
    if(sequence_index==5 || sequence_index==6)velocity_y-=acceleration_y;
    if(sequence_index>0 && sequence_index<5) {
        ++work_short_3;work_short_2=static_cast<short>(work_short_1-static_cast<int>(work_float_1));
        if(work_short_2>180)work_short_2-=360;if(work_short_2<-180)work_short_2+=360;
        if(work_short_2>0){if(!weather)work_float_1=static_cast<float>(work_float_1+3.0);else work_float_1=static_cast<float>(work_float_1+1.0);}
        if(work_short_2<0){if(!weather)work_float_1=static_cast<float>(work_float_1-3.0);else work_float_1=static_cast<float>(work_float_1-1.0);}
        velocity_x=static_cast<float>(yukari_cosine(work_float_1)*work_float_0);
        velocity_y=static_cast<float>(yukari_sine(work_float_1)*work_float_0);
        if(position_y>680.0f && velocity_y>0.0f)velocity_y=0.0f;
        work_float_0=static_cast<float>(work_float_0+static_cast<double>(0.3f));if(work_float_0>10.0f)work_float_0=10.0f;
        if(!weather)counter(5,1);else counter(10,1);
        rotation_z=-work_float_1;if(velocity_x<0.0f)rotation_z=static_cast<float>(180.0-work_float_1);
        if(velocity_x<0.0f && sequence_index==1)select_sequence(3);
        if(velocity_x>=0.0f && sequence_index==3)select_sequence(1);
        if(velocity_x<0.0f && sequence_index==2)select_sequence(4);
        if(velocity_x>=0.0f && sequence_index==4)select_sequence(2);
        if(sequence_time%5==1) {
            effect(125,
                static_cast<float>(yukari_cosine(work_float_1)*100.0*facing+position_x),
                static_cast<float>(yukari_sine(work_float_1)*100.0+position_y+100.0),
                static_cast<unsigned char>(facing),1);
        }
        // Native duplicates this gate without an intervening write/call.
        if((!input_d && work_short_3>10) || spirit<=0) {
            if((!input_d && work_short_3>10) || spirit<=0) {
                reset_action_scratch();
                if(sequence_index==1 || sequence_index==2) {
                    if(facing==1){
                        if(position_x>opponent->position_x){facing=-1;velocity_x=-velocity_x;select_sequence(6);}
                        else select_sequence(5);
                    }else{
                        if(position_x<opponent->position_x){facing=static_cast<signed char>(-facing);velocity_x=-velocity_x;select_sequence(6);}
                        else select_sequence(5);
                    }
                }
                if(sequence_index==3 || sequence_index==4) {
                    if(facing==1){
                        if(position_x>opponent->position_x){facing=-1;velocity_x=-velocity_x;select_sequence(5);return;}
                        select_sequence(6);return;
                    }
                    if(position_x<opponent->position_x){facing=static_cast<signed char>(-facing);velocity_x=-velocity_x;select_sequence(5);return;}
                    select_sequence(6);return;
                }
                return;
            }
        }
    }
    if(static_cast<unsigned char>(crossed())){
        position_y=yukari_surface(this);velocity_y=0.0f;
        if(sequence_index<5){reset_action_scratch();set_action_and_finalize(215);}
        else{set_action_and_finalize(10);zero_motion();}
    }return;
}

case 215:
    landing();if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+0.75);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);return;
case 220:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=0.0f;velocity_y=20.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 221:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=9.0f;velocity_y=15.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 222:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(yukari_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();if(!entry(1))return;
    velocity_x=-9.0f;velocity_y=15.0f;acceleration_y=0.65f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 223:
    landing();landing_slide=1;advance();
    if(!sequence_index && !frame_timer && frame_index==3){velocity_x=5.5f;dash_effects(false,80.0,true);}
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(false);++work_short_0;if((input_horizontal*facing<=0 && work_short_0>13) || work_short_0>60)set_action_and_finalize(204);}return;
case 224:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!yukari_on_surface(this) && sequence_time%5==0)dash_dust(true);
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;acceleration_y=0.0f;position_y=yukari_surface(this);select_sequence(3);return;}}
    if(advance()){set_action_and_finalize(0);velocity_x=0.0f;return;}
    if(entry(1)){velocity_x=-10.0f;velocity_y=5.0f;acceleration_y=0.6f;dash_effects(true,80.0,false);}return;
case 225:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(frame_index<=7 && sequence_time%5==0)dash_dust(true);if(advance())set_action_and_finalize(9);
    if(!sequence_index && !frame_timer && frame_index==2){velocity_x=-9.0f;velocity_y=5.0f;acceleration_y=0.45f;dash_effects(true,120.0,false);}return;
case 226:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yukari_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);if(advance())set_action_and_finalize(9);
    if(!sequence_index && !frame_timer && frame_index==3){velocity_x=9.0f;velocity_y=5.0f;acceleration_y=0.45f;dash_effects(false,110.0,true);}
    if(sequence_index==2 && !frame_timer && frame_index==3)flip();return;

case 300:
    landing();if(directional(0))return;if(landing_slide)decelerate(0.5,true);if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==2){event(27);landing_slide=0;}return;
case 301:
    landing();if(directional(0))return;if(landing_slide)decelerate(0.5,true);if(frame_index>=5)decelerate(static_cast<double>(0.2f),false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==3){velocity_x=2.0f;landing_slide=0;packet848(0.0f,1);}if(!frame_timer && frame_index==4){dispatch_character_wave_handle(0);landing_slide=0;}return;
case 302:
    landing();if(directional(1))return;if(landing_slide)decelerate(0.5,true);if(!input_a)work_flag_0=0;
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index) {
        if(!frame_timer && frame_index==2){if(work_flag_0){next_sequence_block();effect(62,static_cast<float>(position_x-92*facing),static_cast<float>(position_y+224.0),static_cast<unsigned char>(facing),1);return;}velocity_x=10.0f;landing_slide=0;}
        if(!frame_timer && frame_index==4){event(29);velocity_x=0.0f;}
    }
    if(sequence_index==1){if(!frame_timer && frame_index==1){velocity_x=20.0f;landing_slide=0;}if(!frame_timer && frame_index==3){event(29);velocity_x=0.0f;}}return;
case 303:
    landing();if(directional(0))return;if(static_cast<signed char>(landing_slide)>0)decelerate(static_cast<double>(0.6f),true);if(advance())set_action_and_finalize(2);
    if(!frame_timer && frame_index==3)event(27);return;
case 304:
    landing();if(directional(1))return;if(landing_slide)decelerate(0.5,true);if(!input_a)work_flag_0=0;
    if(advance())set_action_and_finalize(2);if(entry(1)){set_action_and_finalize(2);return;}
    if(!sequence_index){if(!frame_timer && frame_index==1)packet848(6.0f,-1);if(!frame_timer && frame_index==4){event(29);velocity_x=0.0f;}}
    if(sequence_index==1){if(!frame_timer && frame_index==1){velocity_x=20.0f;landing_slide=0;}if(!frame_timer && frame_index==3){dispatch_character_wave_handle(0);velocity_x=0.0f;}}return;
case 305:
    landing();if(directional(1))return;if(frame_index>4 && velocity_x>0.0f)velocity_x=static_cast<float>(velocity_x-1.0);if(velocity_x<0.0f)velocity_x=0.0f;
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==2)packet848(2.0f,1);if(!frame_timer && frame_index==3)dispatch_character_wave_handle(0);return;
case 306:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(!frame_timer && frame_index==2)packet848(1.0f,1);if(!frame_timer && frame_index==5)dispatch_character_wave_handle(0);return;
case 307:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(work_short_0==1){velocity_x=static_cast<float>(velocity_x*static_cast<double>(0.9f));if(velocity_x<2.0f)velocity_x=2.0f;}
    if(advance())set_action_and_finalize(9);if(entry(1)){set_action_and_finalize(9);return;}
    if(!sequence_index){if(!frame_timer && frame_index==2)packet848(3.0f,1);if(!frame_timer && frame_index==4){velocity_x=15.0f;velocity_y=0.0f;acceleration_y=0.0f;dispatch_character_wave_handle(0);work_short_0=1;}if(!frame_timer && frame_index==10)acceleration_y=0.5f;}return;
case 308:
    if(sequence_index==1){center_x=0.0f;center_y=135.0f;rotation_z=static_cast<float>(rotation_z+35.0);if(static_cast<unsigned char>(crossed())){rotation_z=0.0f;zero_motion();position_y=yukari_surface(this);next_sequence_block();return;}if(sequence_time%20==0)event(29);}
    if(sequence_index==2)landing();if(advance())set_action_and_finalize(0);if(entry(1)){velocity_x=7.5f;velocity_y=-7.5f;}return;
case 309:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yukari_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(!frame_timer && frame_index==2)packet848(2.0f,1);if(!frame_timer && frame_index==3)dispatch_character_wave_handle(0);return;
case 310:
    if(collision_result){if(++work_short_0>5){collision_result=0;work_short_0=0;}}
    if(sequence_index==1){velocity_y=static_cast<float>(velocity_y-acceleration_y*0.5);rotation_z=static_cast<float>(rotation_z+40.0);velocity_y-=acceleration_y;if(sequence_time%15==0)event(27);double next_y=position_y+static_cast<double>(velocity_y);if(yukari_surface(this)>=next_y && velocity_y<0.0f){velocity_y=0.0f;position_y=yukari_surface(this);next_sequence_block();rotation_z=0.0f;reset_action_scratch();return;}}
    if(sequence_index==2)decelerate(1.0,false);if(advance())set_action_and_finalize(0);return;
case 320:
    landing();if(directional(0))return;if(landing_slide)decelerate(0.5,true);if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==2){event(27);landing_slide=0;}return;
case 321:
    landing();if(directional(0))return;if(frame_index>1)decelerate(2.0,false);if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==3){velocity_x=5.0f;landing_slide=0;packet848(5.0f,1);}if(!frame_timer && frame_index==4){dispatch_character_wave_handle(0);landing_slide=0;}return;
case 322:
    landing();if(directional(1))return;if(velocity_x>0.0f)velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==2){velocity_x=10.0f;landing_slide=0;}if(!frame_timer && frame_index==3)event(29);if(!frame_timer && frame_index==4)velocity_x=0.0f;return;

case 400:ground800();return;
case 401:ground800();return;
case 402:
    landing();if(!input_b)work_flag_0=0;
    if(entry(0)){float p[3]={0.0f,0.0f,3.0f};spawn(800,position_x,position_y,facing,-1,p,3);}
    if(work_short_0==1){if(!sequence_index && work_short_1%3==0 && work_float_1<5.0f){collision_result=1;float p[3];for(float n=0.0f;n<3.0f;n=static_cast<float>(n+1.0)){double a=work_float_1*5.0;p[0]=static_cast<float>(a+(work_float_2-20.0)+n*10.0-10.0);p[1]=10.0f;p[2]=1.0f;spawn(800,static_cast<float>((20.0+work_float_1*15.0)*facing+position_x),static_cast<float>(position_y-20.0),facing,1,p,3);}charge_card_gauge(10);dispatch_character_wave_handle(2);work_float_1=static_cast<float>(work_float_1+1.0);}++work_short_1;}
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==5){work_short_0=1;counter(200,45);work_float_2=-60.0f;}
    if(sequence_index==1 && !frame_timer && frame_index==2){work_short_0=1;counter(200,45);aim800(10.0f);}return;
case 404:
    if(sequence_index==2)landing();velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed()) && sequence_index<2){work_short_0=0;select_sequence(2);byte_47f=0;position_y=yukari_surface(this);zero_motion();return;}
    if(!input_b)work_flag_0=0;fan800(104.0,true);
    if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}if(entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){if(!frame_timer && frame_index==2 && work_flag_0){charge800();return;}if(!frame_timer && frame_index==3){work_short_0=1;aim800(30.0f);}if(!frame_timer && frame_index==8)acceleration_y=0.6f;}
    if(sequence_index==1 && !frame_timer){if(frame_index==2){work_short_0=1;aim800(30.0f);}if(!frame_timer && frame_index==7)acceleration_y=0.6f;}return;
case 406:
    if(sequence_index==2)landing();velocity_y-=acceleration_y;
    if(!sequence_index && frame_index>=11 && static_cast<unsigned char>(crossed()) && sequence_index<2){work_short_0=0;select_sequence(2);byte_47f=0;position_y=yukari_surface(this);zero_motion();return;}
    if(entry(0)){float p[3]={0.0f,0.0f,3.0f};spawn(800,position_x,static_cast<float>(position_y+30.0),facing,-1,p,3);}
    if(!input_b)work_flag_0=0;
    if(work_short_0==1){if(!sequence_index && work_short_1%3==0 && work_float_1<5.0f){if(work_float_1==0.0f)counter(200,45);collision_result=1;float p[3];for(float n=0.0f;n<3.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(work_float_2-work_float_1*10.0+n*10.0-10.0);p[1]=10.0f;p[2]=2.0f;spawn(800,static_cast<float>((work_float_1*15.0+20.0)*facing+position_x),static_cast<float>(position_y+40.0),facing,1,p,3);}charge_card_gauge(10);dispatch_character_wave_handle(2);work_float_1=static_cast<float>(work_float_1+1.0);}++work_short_1;}
    if(advance())set_action_and_finalize(0);if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){if(!frame_timer && frame_index==5){work_short_0=1;work_float_2=80.0f;}if(!frame_timer && frame_index==12)acceleration_y=0.6f;}return;
case 408:
    if(frame_index>=10){velocity_x=static_cast<float>(velocity_x-1.0);landing();}else velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.1f));
    if(velocity_x<0.0f)velocity_x=0.0f;if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==2)packet848(1.0f,1);if(!frame_timer && frame_index==5)event(29);return;
case 410:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==4){collision_result=1;counter(200,60);charge_card_gauge(50);dispatch_character_wave_handle(3);fan801(177,90.0,90.0f);}return;
case 411:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==4){collision_result=1;counter(200,60);charge_card_gauge(50);dispatch_character_wave_handle(3);split801(177,90.0);}return;
case 412:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(3)){set_action_and_finalize(0);return;}
    if(!sequence_index && frame_index==3 && !frame_timer){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(3);float p[4];for(float n=0.0f;n<5.0f;n=static_cast<float>(n+1.0)){p[0]=0.0f;p[1]=10.0f;p[2]=p[0];p[3]=static_cast<float>(n*5.0+10.0);spawn_offset(801,75,50.0,p,4);}}
    if(sequence_index==1 && sequence_time>20)next_sequence_block();return;
case 414:
    if(sequence_index==1)landing();if(sequence_index<1 && frame_index>=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yukari_surface(this);select_sequence(1);return;}}
    if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer && frame_index==4){collision_result=1;counter(200,60);charge_card_gauge(50);dispatch_character_wave_handle(3);velocity_x=-5.0f;velocity_y=7.5f;acceleration_y=0.5f;fan801(75,85.0,90.0f);}return;
case 415:
    if(sequence_index==1)landing();if(sequence_index<1 && frame_index>=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yukari_surface(this);select_sequence(1);return;}}
    if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer && frame_index==4){collision_result=1;counter(200,60);charge_card_gauge(50);dispatch_character_wave_handle(3);velocity_x=-5.0f;velocity_y=7.5f;acceleration_y=0.5f;split801(75,85.0);}return;
case 416:
    if(sequence_index==1)landing();if(sequence_index<1 && frame_index>=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yukari_surface(this);select_sequence(1);return;}}
    if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer && frame_index==4){collision_result=1;counter(200,60);charge_card_gauge(50);dispatch_character_wave_handle(3);velocity_x=-5.0f;velocity_y=7.5f;acceleration_y=0.5f;fan801(75,85.0,120.0f);}return;
case 418:
    landing();landing_slide=0;decelerate(0.5,false);if(!input_a)work_flag_0=0;if(advance())set_action_and_finalize(2);if(entry(1)){set_action_and_finalize(2);return;}
    if(!sequence_index){if(!frame_timer && frame_index==1)packet848(6.0f,-1);if(!frame_timer && frame_index==3)event(29);}
    if(sequence_index==1){if(!frame_timer && frame_index==1){velocity_x=20.0f;landing_slide=0;}if(!frame_timer && frame_index==3){dispatch_character_wave_handle(0);velocity_x=0.0f;}}return;

case 500:ground810(input_b,3,300);return;
case 501:ground810(input_c,4,600);return;
case 502:air810(input_b,300);return;
case 503:air810(input_c,600);return;
case 505:ground811(input_b);return;
case 506:ground811(input_c);return;
case 510:ground812(input_b,200,120.0);return;
case 511:ground812(input_c,400,360.0);return;
case 520:
    if(!sequence_index || sequence_index==4)landing();skill_index=1;
    if(!sequence_index && skill_level_1>=4)melee_invulnerable_time=2;
    if(sequence_index>=1 && sequence_index<=3){velocity_y-=acceleration_y;if(sequence_index==1){if(sequence_time%12==0)event(29);rotation_z=static_cast<float>(rotation_z-40.0);if(velocity_y<10.0f)velocity_y=10.0f;if(collision_result){if(++work_short_0>=6){collision_result=0;work_short_0=0;}}}if(static_cast<unsigned char>(crossed())){reset_action_scratch();position_y=yukari_surface(this);zero_motion();select_sequence(4);}}
    if(advance())set_action_and_finalize(0);
    if(entry(1)){counter(200,120);charge_card_gauge(50);center_x=0.0f;center_y=135.0f;if(skill_level_1>=4)melee_invulnerable_time=5;float p[3]={0.0f,0.0f,1.0f};spawn_offset(815,0,135.0,p,3);velocity_y=20.0f;acceleration_y=0.75f;dispatch_character_wave_handle(12);}
    if(entry(2))reset_action_scratch();return;
case 521:
    landing();skill_index=1;
    if(sequence_index==1 || sequence_index==2){if(sequence_time%12==0)event(29);rotation_z=static_cast<float>(rotation_z-40.0);if(collision_result && sequence_index==1 && ++work_short_0>=6){collision_result=0;work_short_0=0;}}
    decelerate(0.75,false);if(advance())set_action_and_finalize(0);
    if(entry(1)){counter(200,120);charge_card_gauge(50);float p[3]={0.0f,0.0f,0.0f};spawn_offset(815,0,135.0,p,3);center_x=0.0f;center_y=135.0f;velocity_x=20.0f;dispatch_character_wave_handle(12);}
    if(entry(3))reset_action_scratch();return;
case 522:air802(12.0f,135.0f,37825.0f,225.0f,65025.0f);return;
case 523:air802(25.0f,330.0f,128500.0f,420.0f,190800.0f);return;
case 525:hold816(input_b,0.0f);return;
case 526:hold816(input_c,-45.0f);return;
case 540:projectile820(false,0.0f,13);return;
case 541:projectile820(false,3.0f,14);return;
case 542:projectile820(true,0.0f,13);return;
case 543:projectile820(true,3.0f,14);return;
case 545:projectile821(false);return;
case 546:projectile821(false);return;
case 547:projectile821(true);return;
case 548:projectile821(true);return;
case 560:ground825();return;
case 561:diving825();return;
case 562:ground825();return;
case 563:diving825();return;
case 565:
    skill_index=7;if(sequence_index==3)landing();if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))velocity_x=30.0f;
    if(!sequence_index){if(!frame_timer && frame_index==1)opening826();if(!frame_timer && frame_index==5){packet826(5.0f);dispatch_character_wave_handle(5);}}
    if(sequence_index==1){if(!frame_index){if(input_horizontal*facing>0)velocity_x=6.0f;if(input_horizontal*facing<0)velocity_x=-6.0f;if(!input_horizontal)velocity_x=0.0f;if(sequence_time>=15 && !work_flag_0)next_sequence_frame();}if(!frame_timer && !frame_index)packet826(6.0f);if(!frame_timer && frame_index==1)launch826(9.0f);}
    if(sequence_index==2)falling826();return;
case 566:
    skill_index=7;if(sequence_index==3)landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);
    if(!sequence_index){if(!frame_timer && frame_index==1)opening826();if(!frame_timer && frame_index==5){packet826(5.0f);dispatch_character_wave_handle(5);}}
    if(sequence_index==1){if(!frame_timer && !frame_index)packet826(6.0f);
        if(!frame_index){if(frame_timer<75){if(input_horizontal*facing>0)velocity_x=6.0f;if(input_horizontal*facing<0)velocity_x=-6.0f;if(!input_horizontal)velocity_x=0.0f;if(frame_timer>=15 && !work_flag_0)frame_timer=75;}if(frame_timer==75)launch826(10.0f);}
        if(frame_index==1){velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>15.0f)velocity_x=15.0f;interval_clear();}}
    if(sequence_index==2)falling826();return;

case 600:simple_spell(850,2,-55,122.0,3,5,150,145.0,50);return;
case 601:simple_spell(851,3,0,100.0,3,4,75,135.0,51);return;
case 602:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==2)spell_flash(34,152.0,1);
        if(!frame_timer && frame_index==4 && input_horizontal*facing<0){next_sequence_block();return;}
        if(!frame_timer && frame_index==6){float p[3]={0.0f,14.0f,0.0f};spawn(852,position_x,0.0f,facing,1,p,3);dispatch_character_wave_handle(56);}}
    if(sequence_index==1 && !frame_timer && frame_index==2){float p[3]={0.0f,14.0f,0.0f};spawn(852,position_x,0.0f,static_cast<signed char>(-facing),1,p,3);dispatch_character_wave_handle(56);}return;
case 603:simple_spell(853,2,-55,122.0,4,5,150,145.0,50);return;
case 604:simple_spell(854,3,0,100.0,1,4,75,135.0,51);return;
case 605:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==2)spell_flash(34,152.0,3);
        if(!frame_timer && frame_index==6){float p[3]={0.0f,20.0f,0.0f};spawn(855,static_cast<float>(100*facing+static_cast<double>(position_x)),static_cast<float>(position_y+115.0),1,1,p,3);
            p[0]=90.0f;spawn(855,static_cast<float>(100*facing+static_cast<double>(position_x)),static_cast<float>(position_y+115.0),1,1,p,3);
            p[0]=-90.0f;spawn(855,static_cast<float>(100*facing+static_cast<double>(position_x)),static_cast<float>(position_y+115.0),1,1,p,3);
            p[0]=180.0f;spawn(855,static_cast<float>(100*facing+static_cast<double>(position_x)),static_cast<float>(position_y+115.0),1,1,p,3);dispatch_character_wave_handle(56);}}return;
case 606:
    texture(2,2);if(sequence_index==1 && sequence_time>=40){next_sequence_block();return;}
    shower856();if(sequence_index==2 && sequence_time>=80){next_sequence_block();return;}
    if(advance()){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==3){spell_flash(-114,172.0,3);work_short_0=1;}return;
case 656:
    if(sequence_index<=3)texture(2,2);if(sequence_index==5)landing();
    if(sequence_index==3 || sequence_index==4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(5);position_y=yukari_surface(this);zero_motion();return;}}
    if(sequence_index==1 && sequence_time>=40){next_sequence_block();return;}shower856();if(sequence_index==2 && sequence_time>=80){next_sequence_block();return;}
    if(advance()){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==3){spell_flash(-114,172.0,3);work_short_0=1;}
    if(sequence_index==3 && !frame_timer && frame_index==4)acceleration_y=0.25f;return;
case 607:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(work_short_0==1){if(work_short_1%5==0){if(work_short_2<4){dispatch_character_wave_handle(21);float p[3]={0.0f,0.0f,0.0f};
        if(!work_short_2)spawn(857,opponent->position_x,static_cast<float>(opponent->position_y+100.0),facing,1,p,3);
        else{float x=static_cast<float>(static_cast<float>(yukari_random(640))+opponent->position_x);if(x>1200.0f)x=1200.0f;else if(x<80.0f)x=80.0f;float y=static_cast<float>(static_cast<float>(yukari_random(480))-140.0);if(y<-50.0f)y=-50.0f;else if(y>680.0f)y=680.0f;spawn(857,x,y,facing,1,p,3);}}++work_short_2;}++work_short_1;}
    if(!sequence_index){if(!frame_timer && frame_index==4)spell_flash(-8,141.0,2);if(!frame_timer && frame_index==5)work_short_0=1;}return;
case 615:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);
    if(!sequence_index){if(!frame_timer && frame_index==3)spell_flash(-43,150.0,5);if(!frame_timer && frame_index==6){float p[3]={0.0f,0.0f,0.0f};spawn(865,static_cast<float>(position_x-150*facing),200.0f,facing,-2,p,3);dispatch_character_wave_handle(53);}}return;

case 695:
    landing();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==4){event(55);effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);effect(141,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1);effect(142,position_x,position_y,static_cast<unsigned char>(facing),-1);}return;
case 696:
    landing();if(frame_index>1)decelerate(2.0,false);if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==3){velocity_x=5.0f;landing_slide=0;}if(!frame_timer && frame_index==4){dispatch_character_wave_handle(0);landing_slide=0;}return;
case 710:
    if(sequence_index>=1 && sequence_index<=3){velocity_x=static_cast<float>(velocity_x*static_cast<double>(0.98f));velocity_y-=acceleration_y;if(velocity_y<0.0f && !work_short_0){velocity_y=0.0f;work_short_0=1;}}
    if(sequence_index==3){if(velocity_y<0.0f)velocity_y=0.0f;if(work_short_0==1){if(work_short_1>=390){next_sequence_block();acceleration_y=0.15f;return;}switch(g_battle_difficulty){case 3:difficulty900(60,2);break;case 2:difficulty900(72,2);break;case 1:difficulty900(72,3);break;case 0:difficulty900(90,0);break;}++work_short_1;}}
    if(sequence_index==4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){next_sequence_block();return;}}
    if(advance())set_action_and_finalize(700);if(entry(1)){velocity_x=static_cast<float>(static_cast<float>(yukari_random(10))-5.0);velocity_y=10.0f;acceleration_y=0.25f;}return;
case 720:
    if(sequence_index==3)landing();if(advance())set_action_and_finalize(700);if(entry(1))velocity_x=30.0f;
    if(!sequence_index){if(!frame_timer && frame_index==1)opening910();if(!frame_timer && frame_index==5){packet910(5.0f);dispatch_character_wave_handle(5);}}
    if(sequence_index==1){if(!frame_index){if(!frame_timer){velocity_x=static_cast<float>((opponent->position_x-position_x)*static_cast<double>(facing)/60.0);velocity_y=0.0f;}if(frame_timer==60)velocity_x=0.0f;switch(g_battle_difficulty){case 3:if(sequence_time>=60){next_sequence_frame();velocity_x=0.0f;}break;case 2:if(sequence_time>=70){next_sequence_frame();velocity_x=0.0f;}break;case 1:if(sequence_time>=70){next_sequence_frame();velocity_x=0.0f;}break;case 0:if(sequence_time>=90){next_sequence_frame();velocity_x=0.0f;}break;}}
        if(!frame_timer && !frame_index)packet910(6.0f);if(!frame_timer && frame_index==1)launch910(9.0f);}
    if(sequence_index==2){if(!work_short_4){float p[3];switch(g_battle_difficulty){case 1:burst910(p,13,-60.0,60,70,5.0);break;case 2:burst910(p,18,-50.0,80,80,8.0);break;case 3:burst910(p,23,-40.0,100,100,10.0);break;}}falling826();}return;
case 721:
    if(sequence_index==3)landing();if(advance())set_action_and_finalize(700);
    if(!sequence_index){if(!frame_timer && frame_index==1)opening910();if(!frame_timer && frame_index==5){packet910(5.0f);dispatch_character_wave_handle(5);}}
    if(sequence_index==1){if(!frame_timer && !frame_index){velocity_y=0.0f;float choice=static_cast<float>(yukari_random(3));if(choice==0.0f)position_y=0.0f;if(choice==1.0f)position_y=200.0f;if(choice==2.0f)position_y=400.0f;packet910(6.0f);}
        if(!frame_index){if(frame_timer<10)velocity_x=7.0f;if(frame_timer==10)launch910(10.0f,7.0f);}if(frame_index==1)interval_clear();}
    if(sequence_index==2)falling826();return;
case 730:
    velocity_x=static_cast<float>(velocity_x*static_cast<double>(0.98f));velocity_y=static_cast<float>(static_cast<double>(0.98f)*velocity_y);
    if(sequence_index==1 && sequence_time>=120){next_sequence_block();return;}
    if(advance()){set_action_and_finalize(704);word_7c0=static_cast<short>(yukari_random(60)+120);return;}
    if(entry(1)){switch(g_battle_difficulty){case 3:word_7be=270;break;case 2:word_7be=240;break;case 1:word_7be=210;break;case 0:word_7be=180;break;}}
    if(entry(3)){double y=position_y;if(yukari_surface(this)>=y){zero_motion();set_action_and_finalize(700);word_7c0=static_cast<short>(yukari_random(60)+120);}}return;
case 740:
    landing();if(advance())set_action_and_finalize(700);if(entry(1)){set_action_and_finalize(0);return;}
    if(work_short_0==1){if(work_short_1%5==0){int limit;switch(g_battle_difficulty){case 3:limit=5;break;case 2:limit=4;break;case 1:case 0:limit=3;break;}
        // Native invalid-difficulty path reads an uninitialized local (588718).
        if(work_short_2<static_cast<short>(limit)){dispatch_character_wave_handle(21);float p[3]={0.0f,0.0f,0.0f};
            if(!work_short_2)spawn(930,opponent->position_x,static_cast<float>(opponent->position_y+100.0),facing,1,p,3);
            else{float x=static_cast<float>(static_cast<float>(yukari_random(640))+opponent->position_x);if(x>1200.0f)x=1200.0f;else if(x<80.0f)x=80.0f;float y=static_cast<float>(static_cast<float>(yukari_random(480))-140.0);if(y<-50.0f)y=-50.0f;else if(y>680.0f)y=680.0f;spawn(930,x,y,facing,1,p,3);}}++work_short_2;}++work_short_1;}
    if(!sequence_index && !frame_timer && frame_index==5)work_short_0=1;return;
case 741:
    landing();if(advance())set_action_and_finalize(700);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){switch(g_battle_difficulty){case 3:word_7c4=150;break;case 2:word_7c4=115;break;case 1:word_7c4=80;break;case 0:word_7c4=45;break;}word_7c6=0;}return;
case 750:
    position_x=640.0f;position_y=200.0f;
    if(!work_short_0){if(!sequence_index)select_sequence(1);if(++work_short_1==60)finish_story_state();if(work_short_1>=60){unsigned char alpha=color_alpha;if(alpha<=250)color_alpha=static_cast<unsigned char>(alpha+5);else{color_alpha=255;work_short_0=1;work_short_1=0;}}}
    if(work_short_0==1)++work_short_1;if(advance())set_action_and_finalize(0);
    if(sequence_index==1 && !frame_index && !frame_timer && work_short_0==1 && work_short_1>=60)next_sequence_block();return;
case 770:
    if(advance())set_action_and_finalize(700);if(!sequence_index && !frame_timer && frame_index==4)finish_story_state();return;
case 771:
    if(color_alpha>=5){color_alpha=static_cast<unsigned char>(color_alpha-5);if(advance())set_action_and_finalize(700);}else{color_alpha=0;position_x=640.0f;position_y=200.0f;facing=1;set_action_and_finalize(750);}return;
case 794:
    if(advance())set_action_and_finalize(700);
    if(!sequence_index){if(!frame_timer && frame_index==4){float p[3]={0.0f,0.0f,1.0f};spawn(899,position_x,position_y,facing,-1,p,3);p[1]=0.5f;p[2]=4.0f;spawn(899,position_x,position_y,facing,-1,p,3);p[2]=4.0f;p[1]=0.25f;spawn(899,position_x,position_y,facing,-1,p,3);dispatch_character_wave_handle(1);}if(!frame_timer && frame_index==6){float p[3]={0.0f,0.0f,5.0f};spawn(899,position_x,position_y,facing,1,p,3);dispatch_character_wave_handle(5);}}return;
case 795:
    if(!sequence_index){velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.3f));if(static_cast<unsigned char>(crossed())){select_sequence(1);position_y=yukari_surface(this);zero_motion();event(30);return;}}
    if(advance())set_action_and_finalize(700);return;
case 797:
    velocity_x=2.5f;if(sequence_index==1 && position_x>=480.0f){position_x=480.0f;zero_motion();set_action_and_finalize(0);}else if(advance())set_action_and_finalize(0);return;
case 798:
    velocity_x=2.5f;if(sequence_index==1 && position_x<=800.0f){position_x=800.0f;zero_motion();set_action_and_finalize(700);}else if(advance())set_action_and_finalize(700);return;

default:common_update();return;
}
advance();
}
}
