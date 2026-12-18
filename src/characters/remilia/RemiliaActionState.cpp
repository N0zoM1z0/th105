#include "characters/remilia/RemiliaActionState.hpp"
// Canonical exact JP 1.06a 0x00545090 Remilia Character +0x28 action-state root.
// See docs/REMILIA_ACTION_STATE_2026_10_28.md.
namespace th105 {
void RemiliaActionStateView::dispatch_action_state_vslot28() {
default_center_x=0;default_center_y=76;
if(current_action>149 && current_action<159 && !work_flag_1) {
    work_flag_1=1;
    if(current_action>149 && current_action<154)spawn_offset(998,35,95.0,0,0);
    if(current_action>153 && current_action<158)spawn_offset(998,55,55.0,0,0);
    if(current_action==158)spawn_offset(998,85,90.0,0,0);
}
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
case 4:landing();velocity_x=6.5f;break;
case 5:landing();velocity_x=-6.5f;break;
case 6:normal_jump(0.0f,19.0f);return;
case 7:normal_jump(7.0f,18.0f);return;
case 8:normal_jump(-7.0f,18.0f);return;
case 9:
    if(acceleration_y==0.0f)acceleration_y=0.6f;
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    break;
case 10:
    landing();zero_motion();if(advance()){if(!input_vertical){set_action_and_finalize(0);return;}set_action_and_finalize(2);}return;
case 197:recovery_jump(15.5f,8.0f);return;
case 198:recovery_jump(-15.5f,8.0f);return;
case 199:recovery_jump(0.0f,6.0f);return;
case 200:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index==1 || sequence_index==2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(3);position_y=remilia_surface(this);return;}}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x-2.0);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(advance()){velocity_x=0.0f;set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
    if(entry(1)){landing_slide=0;velocity_x=15.0f;velocity_y=25.0f;acceleration_y=2.5f;dash_effects(false,80.0,true);}return;
case 201:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index==1 || sequence_index==2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(3);position_y=remilia_surface(this);return;}}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x+4.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(advance()){velocity_x=0.0f;set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
    if(entry(1)){velocity_x=-22.0f;velocity_y=40.0f;acceleration_y=6.0f;dash_effects(false,80.0,true);}return;
case 202:
    if(sequence_index==2)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);set_action_and_finalize(10);return;}
    if(advance())set_action_and_finalize(9);
    if(entry(1)){velocity_x=30.0f;velocity_y=-4.0f;dash_effects(false,110.0,true);}if(entry(2))flip();
    if(sequence_index==1 && !frame_timer && frame_index==2){velocity_x=10.0f;velocity_y=-4.0f;acceleration_y=0.5f;}return;
case 203:
    if(sequence_index==2)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);set_action_and_finalize(10);return;}
    if(advance())set_action_and_finalize(9);
    if(entry(1)){velocity_x=-30.0f;velocity_y=2.0f;dash_effects(false,110.0,true);}if(entry(2)){velocity_x=-10.0f;velocity_y=2.0f;acceleration_y=0.5f;flip();}return;
case 204:
    landing();velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}if(advance()){set_action_and_finalize(0);landing_slide=0;}return;
case 208:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=0.0f;velocity_y=23.0f;acceleration_y=1.0f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 209:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=14.0f;velocity_y=17.5f;acceleration_y=0.9f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 210:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=-14.0f;velocity_y=17.5f;acceleration_y=0.9f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 211:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=3.0f;velocity_y=23.0f;acceleration_y=1.0f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 212:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=14.0f;velocity_y=17.5f;acceleration_y=0.9f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 214:
    if(sequence_index==1 || sequence_index==2){if(position_y>680.0f && velocity_y>0.0f)velocity_y=0.0f;if(frame_index>=8)velocity_y-=acceleration_y;}
    if(sequence_index==3 || sequence_index==4)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){position_y=remilia_surface(this);velocity_y=0.0f;if(sequence_index==1 || sequence_index==2){reset_action_scratch();set_action_and_finalize(215);}else{set_action_and_finalize(10);zero_motion();}return;}
    if(advance()){set_action_and_finalize(9);return;}if(entry(4)){set_action_and_finalize(9);return;}
    if(entry(1)){if(!weather)counter(100,45);else counter(200,45);event(31);work_short_2=static_cast<short>(work_short_1-static_cast<int>(work_float_1));velocity_x=static_cast<float>(remilia_cosine(work_float_1)*work_float_0);velocity_y=static_cast<float>(remilia_sine(work_float_1)*work_float_0);rotation_z=-work_float_1;if(velocity_x<0.0f)rotation_z=static_cast<float>(180.0-work_float_1);if(velocity_x<0.0f && sequence_index==1)select_sequence(2);return;}
    if((sequence_index==1 || sequence_index==2) && !frame_timer && frame_index==7){reset_action_scratch();velocity_x=static_cast<float>(remilia_cosine(work_float_1)*4.0);velocity_y=static_cast<float>(remilia_sine(work_float_1)*4.0);flip();}
    if(entry(2)){reset_action_scratch();select_sequence(3);}else if(entry(3))reset_action_scratch();return;

case 215:
    landing();if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-1.25);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+1.25);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);return;
case 220:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=0.0f;velocity_y=22.5f;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 221:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=14.0f;velocity_y=17.5f;acceleration_y=0.9f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 222:
    if(!sequence_index)landing();
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(remilia_on_surface(this) || velocity_y>0.0f)graze_time=2;
    if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0f)velocity_y=-20.0f;}
    if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
    advance();
    if(!entry(1))return;
    velocity_x=-14.0f;velocity_y=17.5f;acceleration_y=0.9f;landing_slide=0;effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);return;
case 223:
    landing();landing_slide=1;if(advance())set_action_and_finalize(0);
    if(entry(1) && !work_short_0){velocity_x=8.0f;dash_effects(false,80.0,true);}
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(false);++work_short_0;if((input_horizontal*facing<=0 && work_short_0>15) || work_short_0>45){next_sequence_block();return;}}
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f)velocity_x=0.0f;}return;
case 224:
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!remilia_on_surface(this) && sequence_time%5==0)dash_dust(true);
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;acceleration_y=0.0f;position_y=remilia_surface(this);select_sequence(3);return;}}
    if(advance()){set_action_and_finalize(0);velocity_x=0.0f;acceleration_y=0.0f;return;}
    if(entry(1) && !work_short_0){work_short_0=1;velocity_x=-15.0f;velocity_y=4.5f;acceleration_y=0.5f;dash_effects(true,80.0,false);}return;
case 225:
    if(sequence_index==2)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);set_action_and_finalize(10);return;}
    if(advance())set_action_and_finalize(9);
    if(entry(1)){velocity_x=-30.0f;velocity_y=2.0f;dash_effects(false,110.0,true);}if(entry(2)){velocity_x=-10.0f;velocity_y=2.0f;acceleration_y=0.5f;flip();}return;
case 226:
    if(sequence_index==2)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);set_action_and_finalize(10);return;}
    if(advance())set_action_and_finalize(9);
    if(entry(1)){velocity_x=30.0f;velocity_y=-4.0f;dash_effects(false,110.0,true);}if(entry(2)){velocity_x=10.0f;velocity_y=-4.0f;acceleration_y=0.5f;flip();}return;

case 300:
    landing();if(directional(0))return;if(landing_slide)decelerate(0.5,true);if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==3){event(27);landing_slide=0;}return;
case 301:
    landing();if(directional(0))return;if(landing_slide)decelerate(0.5,true);if(frame_index>4)decelerate(4.0,false);if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==3)velocity_x=20.0f;if(!frame_timer && frame_index==4){velocity_x=5.0f;event(27);landing_slide=0;}}return;
case 302:
    landing();if(directional(1))return;if(landing_slide)decelerate(0.5,true);if(!input_a)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==5){if(work_flag_0==1){next_sequence_block();effect(62,static_cast<float>(position_x-28*facing),static_cast<float>(position_y+160.0),static_cast<unsigned char>(facing),1);return;}velocity_x=15.0f;packet848(0.0f);}
        if(!frame_timer && frame_index==6){velocity_x=10.0f;event(27);landing_slide=0;}if(frame_index>=6)decelerate(2.0,false);}
    if(sequence_index==1){if(!frame_timer){if(frame_index==1){velocity_x=15.0f;packet848(0.0f);}if(!frame_timer && frame_index==3){velocity_x=10.0f;event(27);landing_slide=0;}}if(frame_index>=3)decelerate(2.0,false);}return;
case 303:
    landing();if(directional(0))return;if(static_cast<signed char>(landing_slide)>0)decelerate(static_cast<double>(0.6f),true);if(advance())set_action_and_finalize(2);if(!frame_timer && frame_index==2){event(28);packet848(3.0f);}return;
case 304:
    landing();if(directional(1))return;if(velocity_x>0.0f)velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.9f));if(velocity_x<0.0f)velocity_x=0.0f;if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==4){velocity_x=25.0f;event(29);}return;
case 306:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);if(!frame_timer && frame_index==3)event(28);return;
case 307:
    if(!input_a)work_flag_0=0;
    if(sequence_index>=2 || (!sequence_index && frame_index>=6)){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}}
    if(!sequence_index){if(collision_result==7 || collision_result==2){select_sequence(2);velocity_x=-10.0f;velocity_y=10.0f;acceleration_y=0.5f;return;}if(frame_index<=5 && static_cast<unsigned char>(crossed())){next_sequence_block();position_y=remilia_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}}
    if(sequence_index==1){landing();decelerate(2.5,false);}if(advance())set_action_and_finalize(9);
    if(entry(1)){set_action_and_finalize(9);return;}if(entry(2)){set_action_and_finalize(0);zero_motion();return;}
    if(!sequence_index && !frame_timer){if(frame_index==3){velocity_x=30.0f;velocity_y=-10.0f;acceleration_y=0.6f;event(29);}if(!frame_timer && frame_index==5){velocity_x=4.0f;velocity_y=-2.5f;}}return;
case 308:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);if(!frame_timer){if(frame_index==2)packet848(4.0f);if(!frame_timer && frame_index==3)event(29);}return;
case 309:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);if(!frame_timer && frame_index==3){event(29);velocity_x=5.0f;velocity_y=20.0f;acceleration_y=1.5f;}return;
case 310:
    interval_clear();if(sequence_index==1){if(!sequence_time)velocity_x=15.0f;if(sequence_time%8==0)event(27);interval_clear();if(sequence_time>30){next_sequence_block();velocity_y=6.0f;velocity_x=static_cast<float>(velocity_x*0.5);}}
    if(sequence_index==2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;position_y=remilia_surface(this);set_action_and_finalize(9);return;}}
    if(advance())set_action_and_finalize(9);return;
case 320:
    landing();if(directional(0))return;if(frame_index>1)decelerate(2.0,false);if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==2){event(28);landing_slide=0;}return;
case 321:
    landing();if(directional(0))return;if(frame_index>3)decelerate(1.5,false);if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==2)packet848(1.0f);if(!frame_timer && frame_index==3){event(28);landing_slide=0;}if(!frame_timer && frame_index==7){event(28);collision_result=0;velocity_x=10.0f;packet848(2.0f);}}return;
case 322:
    landing();if(directional(1))return;if(landing_slide)decelerate(0.5,true);if(!input_a)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==5){velocity_x=15.0f;packet848(0.0f);}if(!frame_timer && frame_index==6){velocity_x=10.0f;event(27);landing_slide=0;}if(frame_index>=6)decelerate(2.0,false);}return;
case 325:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=remilia_surface(this);acceleration_y=0.0f;velocity_y=0.0f;return;}
    if(advance())set_action_and_finalize(9);if(!frame_timer && frame_index==1)event(29);return;

case 400:
    landing();if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==2 && work_flag_0==1){charge(-22,96.0);return;}
        if(!frame_timer && frame_index==5){collision_result=1;aim800(-5.0f,5.0f);counter(200,45);charge_card_gauge(30);dispatch_character_wave_handle(0);float p[3];for(float n=0.0f;n<6.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(20)))+(work_float_2-10.0));p[1]=static_cast<float>(n+15.0);p[2]=0.0f;spawn_offset(800,70,108.0,p,3);}}}
    if(sequence_index==1 && !frame_timer && frame_index==4)shot800(-5.0f,5.0f,10,30,15.0,10.0,70,108.0,false);return;
case 401:
    landing();if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==2 && work_flag_0==1){charge(-22,96.0);return;}if(!frame_timer && frame_index==5)shot800(-55.0f,-45.0f,6,20,10.0,15.0,60,162.0,false);}
    if(sequence_index==1 && !frame_timer && frame_index==4)shot800(-55.0f,-45.0f,10,30,15.0,10.0,60,162.0,false);return;
case 402:
    landing();if(advance())set_action_and_finalize(2);if(!frame_timer && frame_index==4)shot800(-55.0f,-45.0f,8,30,15.0,10.0,30,135.0,false);return;
case 404:air800(-5.0f,5.0f,43,112.0);return;
case 406:air800(35.0f,45.0f,37,86.0);return;
// Native passes count three from one written scalar; extra values are unrecovered.
case 408:
    landing();decelerate(0.5,false);if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==5){float p=0.0f;spawn_offset(825,106,103.0,&p,3);}return;
case 409:
    velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=remilia_surface(this);return;}
    if(advance())set_action_and_finalize(9);return;
case 410:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==3 && work_flag_0==1){charge(5,107.0);return;}if(!frame_timer && frame_index==5)start801(36,102.0,0.0f);}
    if(sequence_index==1){if(!frame_timer && frame_index==3)start801(36,102.0,0.0f);if(!frame_timer && frame_index==5)packet801(20.0f,12.0f,36,102.0);if(!frame_timer && frame_index==7)packet801(-20.0f,12.0f,36,102.0);}return;
case 411:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==7 && work_flag_0)charge(-140,160.0);return;
case 412:
    landing();if(advance())set_action_and_finalize(0);if(!sequence_index && !frame_timer && frame_index==4)start801(83,180.0,-70.0f);return;
case 414:
    if(sequence_index==2)landing();
    if(sequence_index<2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=remilia_surface(this);zero_motion();return;}}
    if(sequence_index<2 && !input_c)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==3 && work_flag_0==1){charge(5,107.0);return;}
        if(!frame_timer && frame_index==5)start801(36,102.0,0.0f);
        if(!frame_timer && frame_index==12)acceleration_y=0.5f;
    }
    if(sequence_index==1){
        if(!frame_timer && frame_index==3)start801(36,102.0,0.0f);
        if(!frame_timer && frame_index==5)packet801(20.0f,12.0f,36,102.0);
        if(!frame_timer && frame_index==7)packet801(-20.0f,12.0f,36,102.0);
        if(!frame_timer && frame_index==10)acceleration_y=0.5f;
    }return;
case 415:
    if(sequence_index==2)landing();
    if(sequence_index<2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=remilia_surface(this);zero_motion();return;}}
    if(sequence_index<2 && !input_c)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){
        if(!frame_timer && frame_index==3 && work_flag_0==1){charge(5,107.0);return;}
        if(!frame_timer && frame_index==5)start801(36,102.0,0.0f);
        if(!frame_timer && frame_index==12)acceleration_y=0.5f;
    }
    if(sequence_index==1){
        if(!frame_timer && frame_index==3)start801(36,102.0,0.0f);
        if(!frame_timer && frame_index==5)packet801(20.0f,12.0f,36,102.0);
        if(!frame_timer && frame_index==7)packet801(-20.0f,12.0f,36,102.0);
        if(!frame_timer && frame_index==10)acceleration_y=0.5f;
    }return;
case 416:
    if(sequence_index==2)landing();if(sequence_index<2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=remilia_surface(this);zero_motion();return;}}
    if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1) || entry(2)){set_action_and_finalize(9);return;}
    if(!sequence_index){if(!frame_timer && frame_index==2 && work_flag_0){next_sequence_block();effect(62,static_cast<float>(position_x-50*facing),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);return;}
        if(!frame_timer && frame_index==5){dispatch_character_wave_handle(1);velocity_x=-4.0f;velocity_y=8.0f;acceleration_y=0.5f;float p[3]={60.0f,17.5f,0.0f};collision_result=1;counter(200,60);charge_card_gauge(50);spawn_offset(801,30,60.0,p,3);}}
    if(sequence_index==1 && !frame_timer && frame_index==3){dispatch_character_wave_handle(1);velocity_x=-4.0f;velocity_y=8.0f;acceleration_y=0.5f;float p[3]={60.0f,17.5f,0.0f};collision_result=1;counter(200,60);charge_card_gauge(50);spawn_offset(801,30,60.0,p,3);p[0]=70.0f;p[1]=12.5f;p[2]=0.0f;spawn_offset(801,30,60.0,p,3);}return;
case 418:
    landing();decelerate(0.5,false);if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==4){float p[3]={0.0f,0.0f,0.0f};spawn(819,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);}if(!frame_timer && frame_index==5){event(29);landing_slide=0;}}return;

case 500:
    if((!sequence_index && frame_index<=3) || sequence_index==2)landing();skill_index=0;velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){position_y=remilia_surface(this);velocity_x=20.0f;velocity_y=0.0f;acceleration_y=0.0f;select_sequence(2);}
    if(advance())set_action_and_finalize(0);
    if(entry(1)){ring810();velocity_x=30.0f;velocity_y=12.0f;acceleration_y=2.0f;counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(10);}
    if(!sequence_time && !frame_timer && !frame_index){if(sequence_index==2)set_action_and_finalize(9);}else if(sequence_index==2)decelerate(2.0,false);return;
case 501:
    if((!sequence_index && frame_index<=3) || sequence_index==2 || sequence_index==5)landing();skill_index=0;velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){position_y=remilia_surface(this);velocity_y=0.0f;acceleration_y=0.0f;if(sequence_index<=1)select_sequence(2);else if(sequence_index<=4){velocity_x=20.0f;select_sequence(5);}}
    if(advance())set_action_and_finalize(0);
    if(entry(1)){ring810();velocity_x=17.5f;velocity_y=12.0f;acceleration_y=2.0f;counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(10);}
    if(entry(2)){set_action_and_finalize(9);return;}if(entry(4)){collision_result=0;remaining_hits=1;ring810();velocity_x=27.5f;velocity_y=15.0f;acceleration_y=2.0f;dispatch_character_wave_handle(10);}
    if(entry(5)){set_action_and_finalize(9);return;}if(sequence_index==2 || sequence_index==5)decelerate(2.0,false);return;
case 505:
case 506:
    landing();skill_index=4;
    if((!sequence_index || sequence_index==1 || sequence_index==2) && velocity_x>0.0f)decelerate(static_cast<double>(0.4f),false);
    if(sequence_index==3 && velocity_x>0.0f && frame_index>=9)decelerate(static_cast<double>(0.7f),false);
    if(advance())set_action_and_finalize(0);
    if(entry(1)){set_action_and_finalize(0);return;}
    if(entry(2)){set_action_and_finalize(0);return;}
    if(entry(3)){set_action_and_finalize(0);return;}
    if(entry(4)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(frame_index>=7 && (secondary_command_flags&6)){initialize_fighter_phase_631e0(this);work_short_0=1;set_action_and_finalize(505);return;}
        if(!frame_timer){if(frame_index==4){velocity_x=30.0f;effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);}if(!frame_timer && frame_index==5){dispatch_character_wave_handle(21);velocity_x=5.0f;counter(200,120);charge_card_gauge(30);packet811(0.0f);}}}
    if(sequence_index==1){if(frame_index>=8){if(secondary_command_flags&2){initialize_fighter_phase_631e0(this);work_short_0=2;set_action_and_finalize(505);return;}if(secondary_command_flags&4){initialize_fighter_phase_631e0(this);work_short_0=3;set_action_and_finalize(505);return;}}
        if(!frame_timer){if(frame_index==5){velocity_x=30.0f;effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);packet811(1.0f);}if(!frame_timer && frame_index==6){dispatch_character_wave_handle(21);velocity_x=5.0f;charge_card_gauge(30);}}}
    if(sequence_index==2 && !frame_timer){if(frame_index==6){velocity_x=20.0f;effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);packet811(2.0f);}if(!frame_timer && frame_index==8){dispatch_character_wave_handle(22);velocity_x=5.0f;charge_card_gauge(30);}}
    if(sequence_index==3 && !frame_timer){if(frame_index==7)velocity_x=20.0f;if(!frame_timer && frame_index==9){dispatch_character_wave_handle(22);charge_card_gauge(30);}}return;
case 520:ground815(input_b,7.0f);return;
case 521:ground815(input_c,9.0f);return;
case 525:ground816(input_b);return;
case 526:ground816(input_c);return;
case 530:ground817(input_b,0.0);return;
case 531:ground817(input_c,20.0);return;
case 540:
    if(!sequence_index || sequence_index==6)landing();skill_index=2;if(!input_b)work_flag_0=0;
    if(sequence_index<6){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(6);position_y=remilia_surface(this);return;}}
    if((sequence_index==2 || sequence_index==3) && remaining_hits>0 && collision_result){if(++work_short_0>=4){work_short_0=0;collision_result=0;}}
    if(advance())set_action_and_finalize(0);
    if(entry(1)){charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(12);velocity_x=10.0f;velocity_y=12.5f;acceleration_y=0.4f;float p[3]={0.0f,0.0f,0.0f};spawn(820,position_x,position_y,facing,1,p,3);}
    if(entry(4))velocity_x=static_cast<float>(velocity_x*0.5);return;
case 541:
    if(!sequence_index || sequence_index==6)landing();skill_index=2;if(!input_c)work_flag_0=0;
    if(sequence_index<6){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(6);position_y=remilia_surface(this);return;}}
    if((sequence_index==2 || sequence_index==3) && remaining_hits>0 && collision_result){if(++work_short_0>=4){work_short_0=0;collision_result=0;}}
    if(advance())set_action_and_finalize(0);
    if(entry(1)){charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(12);velocity_x=15.0f;velocity_y=11.0f;acceleration_y=0.35f;float p[3]={0.0f,0.0f,1.0f};spawn(820,position_x,position_y,facing,1,p,3);}
    if(entry(4))velocity_x=static_cast<float>(velocity_x*0.5);return;
case 545:ground821(-70.0f);return;
case 546:ground821(-50.0f);return;
case 547:
    if(sequence_index==2)landing();skill_index=2;if(sequence_index<2){velocity_y-=acceleration_y;double y=velocity_y+static_cast<double>(position_y);if(remilia_surface(this)>=y && velocity_y<0.0f){zero_motion();select_sequence(2);position_y=remilia_surface(this);return;}}
    if(sequence_index<=1 && !input_b)work_flag_0=0;if(advance())set_action_and_finalize(9);if(entry(1)){set_action_and_finalize(9);return;}
    if(!sequence_index){if(!frame_timer && frame_index==8 && work_flag_0==1){next_sequence_block();return;}if(!frame_timer && frame_index==6){collision_result=1;dispatch_character_wave_handle(7);velocity_x=-4.0f;velocity_y=8.0f;acceleration_y=0.5f;spawn(816,static_cast<float>(30*facing+static_cast<double>(position_x)),static_cast<float>(position_y+62.0),facing,1,0,0);counter(200,120);charge_card_gauge(50);}}return;

case 560:
case 561:
    if(sequence_index==5)landing();skill_index=3;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);
    if(entry(1)){work_short_0=1;counter(200,120);velocity_x=-25.0f;velocity_y=15.0f;acceleration_y=0.3f;dispatch_character_wave_handle(13);}
    if(entry(4)){
        aim800(10.0f,70.0f);set_velocity_polar(work_float_2,50.0f);charge_card_gauge(50);center_x=0.0f;center_y=80.0f;rotation_z=work_float_2;dispatch_character_wave_handle(14);
        float p[3]={rotation_z,0.0f,0.0f};spawn(825,position_x,position_y,static_cast<unsigned char>(facing),-1,p,3);
    }else{
        if(sequence_index==1 || sequence_index==2)velocity_y-=acceleration_y;
        if(sequence_index==2){
            if(classify_fighter_x_boundary()){velocity_x=0.0f;velocity_y=0.0f;acceleration_y=0.0f;next_sequence_block();return;}
            if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(5);position_y=remilia_surface(this);return;}
        }
        if(sequence_index==4){
            if(static_cast<unsigned char>(crossed())){reset_action_scratch();position_y=remilia_surface(this);velocity_y=0.0f;next_sequence_block();}
            if(classify_fighter_x_boundary() || collision_result==2 || collision_result==7){reset_action_scratch();set_action_and_finalize(564);velocity_x=-12.5f;velocity_y=10.0f;acceleration_y=0.5f;return;}
            if(static_cast<int>(sequence_time)>=45){reset_action_scratch();set_action_and_finalize(564);select_sequence(2);return;}
        }
        if(sequence_index==5)decelerate(5.0,false);
    }return;
case 564:{
    if(sequence_index==3)landing();if(!remilia_on_surface(this)){velocity_y-=acceleration_y;velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>-2.0f)velocity_x=-2.0f;}
    double y=position_y+static_cast<double>(velocity_y);if(remilia_surface(this)>=y && velocity_y<0.0f){select_sequence(3);byte_47f=0;position_y=remilia_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(0);return;}
case 565:diving826(20.0f);return;
case 566:diving826(40.0f);return;


case 599:
    if(work_short_0>0 && frame_index<7 && work_short_0<12){
        work_short_2=static_cast<short>(remilia_random_u32()%35u);
        float p[3]={static_cast<float>(-20-work_short_2),static_cast<float>(static_cast<short>(remilia_random_u32()%5u+10)),0.0f};
        spawn(807,static_cast<float>(20*facing*(work_short_0+1)+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),1,p,3);
        p[0]=static_cast<float>(remilia_random_u32()%360u);p[1]=0.0f;p[2]=1.0f;
        spawn(801,static_cast<float>(20*facing*(work_short_0+1)+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),1,p,3);
        if(work_short_0==1){dispatch_character_wave_handle(0);counter(200,120);}++work_short_0;
    }
    if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==5)work_short_0=1;return;
case 600:
    if(entry(0))spell_flash(0,200.0,3);
    if(sequence_index==6)landing();texture(6,2);
    if(sequence_index==3 && sequence_time>60){next_sequence_block();acceleration_y=0.4f;return;}
    if(sequence_index==1 || sequence_index==2 || sequence_index==3)hover(240.0);
    if(sequence_index>=4 && sequence_index<=5){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(6);position_y=remilia_surface(this);return;}}
    if(advance())set_action_and_finalize(0);if(entry(1))velocity_y=0.0f;
    if(entry(2)){float p[3]={0.0f,0.0f,0.0f};spawn(850,position_x,remilia_surface(this),facing,1,p,3);dispatch_character_wave_handle(50);}return;
case 601:
    if(entry(0)){spell_flash(-14,190.0,2);dispatch_character_wave_handle(52);float p[3]={0.0f,0.0f,0.0f};spawn(851,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);}
    landing();texture(6,2);if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==12){float p[3]={0.0f,60.0f,2.0f};spawn_offset(851,100,160.0,p,3);p[2]=4.0f;spawn_offset(851,100,160.0,p,3);dispatch_character_wave_handle(53);}return;
case 602:
    if(!sequence_index || sequence_index==6)landing();
    if(sequence_index<=3){texture(6,2);if(sequence_index==3 && ++work_short_0>=30){acceleration_y=0.5f;next_sequence_block();velocity_y=static_cast<float>(velocity_y*0.5);velocity_x=static_cast<float>(0.5*velocity_x);return;}}
    if(sequence_index==2 || sequence_index==3){float p[3]={0.0f,0.0f,static_cast<float>(remilia_random(2))};spawn_offset(852,75,145.0,p,3);}
    if(sequence_index==4 || sequence_index==5){velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.2f));if(velocity_x<2.0f)velocity_x=2.0f;velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);select_sequence(6);return;}}
    contact_interval();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==3)spell_flash(-53,76.0,2);
    if(entry(1)){velocity_x=15.0f;velocity_y=15.0f;dispatch_character_wave_handle(54);}return;
case 603:
    if(sequence_index==6)landing();texture(6,2);
    if(sequence_index==2){
        if(!(sequence_time%7)){float p[3]={0.0f,0.0f,6.0f};
            spawn(853,static_cast<float>((position_x+400.0)-static_cast<double>(static_cast<float>(remilia_random(800)))),static_cast<float>((remilia_surface(this)+50.0)-static_cast<double>(static_cast<float>(remilia_random(100)))),facing,1,p,3);}
        if(sequence_time>=120){next_sequence_block();return;}
    }
    if(sequence_index==3 && sequence_time>=24){next_sequence_block();acceleration_y=0.4f;return;}
    if(sequence_index==1 || sequence_index==2 || sequence_index==3)hover(320.0);
    if(sequence_index>=4 && sequence_index<=5){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(6);position_y=remilia_surface(this);return;}}
    if(advance())set_action_and_finalize(0);if(entry(1))velocity_y=0.0f;
    if(!sequence_index && !frame_timer && frame_index==3)spell_flash(0,200.0,5);
    if(entry(1)){float p[3]={0.0f,0.0f,0.0f};spawn(853,position_x,remilia_surface(this),facing,1,p,3);
        p[2]=4.0f;spawn(853,position_x,remilia_surface(this),facing,1,p,3);
        p[2]=5.0f;spawn_offset(853,0,200.0,p,3);dispatch_character_wave_handle(51);}return;
case 604:
    if(entry(0)){spell_flash(-14,190.0,4);dispatch_character_wave_handle(52);float p[3]={0.0f,0.0f,0.0f};spawn(854,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);}
    landing();texture(6,2);if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==12){float p[3]={0.0f,100.0f,2.0f};spawn_offset(854,100,160.0,p,3);p[2]=4.0f;spawn_offset(854,100,160.0,p,3);p[2]=5.0f;spawn_offset(854,100,160.0,p,3);dispatch_character_wave_handle(53);}return;
case 605:
    if(!sequence_index || sequence_index==4)landing();
    if(sequence_index<=1){texture(6,2);if(sequence_index==1 && ++work_short_0>=45){acceleration_y=0.5f;next_sequence_block();velocity_y=static_cast<float>(velocity_y*0.5);velocity_x=static_cast<float>(0.5*velocity_x);return;}}
    if(sequence_index==1){float p[3]={0.0f,0.0f,static_cast<float>(remilia_random(2))};spawn_offset(855,90,125.0,p,3);}
    if(sequence_index==2 || sequence_index==3){velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.2f));if(velocity_x<2.0f)velocity_x=2.0f;velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);select_sequence(4);return;}}
    contact_interval();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==3)spell_flash(-53,76.0,5);
    if(entry(1)){velocity_x=27.5f;velocity_y=15.0f;dispatch_character_wave_handle(55);float p[3]={0.0f,0.0f,2.0f};spawn_offset(855,90,125.0,p,3);}return;
case 606:
    if(sequence_index>3 || (sequence_index==3 && frame_index>=3))texture(6,2);
    if(sequence_index==5)landing();if(advance())set_action_and_finalize(0);
    if(entry(1)){work_short_0=1;velocity_x=-25.0f;velocity_y=25.0f;acceleration_y=0.3f;dispatch_character_wave_handle(13);}
    if(entry(4)){velocity_x=50.0f;velocity_y=static_cast<float>(velocity_y-25.0);dispatch_character_wave_handle(55);float p[3]={0.0f,0.0f,2.0f};spawn_offset(856,90,25.0,p,3);return;}
    if(sequence_index==1 || sequence_index==2)velocity_y-=acceleration_y;
    if(sequence_index==2){if(classify_fighter_x_boundary()){velocity_x=0.0f;velocity_y=0.0f;acceleration_y=0.0f;next_sequence_block();return;}if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(5);position_y=remilia_surface(this);return;}}
    if(sequence_index==3 && !frame_timer && frame_index==3)spell_flash(-53,76.0,3);
    if(sequence_index==4){float p[3]={0.0f,0.0f,static_cast<float>(remilia_random(2))};spawn_offset(856,90,125.0,p,3);
        if(static_cast<unsigned char>(crossed())){reset_action_scratch();position_y=remilia_surface(this);velocity_y=0.0f;next_sequence_block();}}
    if(sequence_index==5)decelerate(5.0,false);return;
case 607:
    if(sequence_index==1){if(sequence_time>=120){next_sequence_block();return;}
        if(!(sequence_time%15) && work_float_0<4.0f){float p[4]={static_cast<float>(work_float_0*90.0+work_float_2),0.0f,1.0f,0.0f};spawn_offset(857,20,100.0,p,4);
            if(work_float_0==0.0f){p[2]=0.0f;spawn_offset(857,20,100.0,p,4);}owner_fighter->dispatch_character_wave_handle(16);work_float_0=static_cast<float>(work_float_0+1.0);}}
    if(advance())set_action_and_finalize(0);if(entry(1))aim_unbounded();
    if(!sequence_index && !frame_timer && frame_index==3)spell_flash(-53,76.0,3);return;

case 695:
    landing();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==7){event(55);
        effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
        effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
        effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
        effect(141,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1);effect(142,position_x,position_y,static_cast<unsigned char>(facing),-1);}return;
case 696:
    landing();decelerate(0.5,false);if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer){if(frame_index==6)velocity_x=15.0f;if(!frame_timer){if(frame_index==7)event(29);if(!frame_timer && frame_index==8)velocity_x=0.0f;}}return;
case 707:
    if(velocity_x>12.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<12.0f)velocity_x=12.0f;}
    if(advance()){set_action_and_finalize(700);return;}
    if(!sequence_index && !frame_timer && frame_index==3){velocity_x=15.0f;dash_effects(false,80.0,true);}
    if(sequence_index==1){if(!(sequence_time%5))dash_dust(false);if(sequence_time>30){next_sequence_block();return;}}
    if(sequence_index==2)decelerate(0.5,false);return;
case 708:
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!remilia_on_surface(this)){if(!(sequence_time%5))dash_dust(true);velocity_y=static_cast<float>(velocity_y-0.5);
        double y=velocity_y+static_cast<double>(position_y);if(remilia_surface(this)>=y && velocity_y<0.0f){velocity_y=0.0f;position_y=remilia_surface(this);select_sequence(2);return;}}
    if(advance()){set_action_and_finalize(700);return;}
    if(entry(1)){velocity_x=-14.0f;velocity_y=4.0f;dash_effects(true,80.0,false);}return;
case 709:
    if(!sequence_index){velocity_y-=acceleration_y;double y=velocity_y+static_cast<double>(position_y);if(remilia_surface(this)>=y && velocity_y<0.0f){next_sequence_block();position_y=remilia_surface(this);velocity_y=0.0f;return;}}
    if(sequence_index==1){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<=0.0f){velocity_x=0.0f;if(++work_short_0>=2){next_sequence_block();velocity_x=-5.0f;velocity_y=5.0f;}}}
    if(sequence_index==2 || sequence_index==3){velocity_y=static_cast<float>(velocity_y-0.25);double y=velocity_y+static_cast<double>(position_y);if(remilia_surface(this)>=y && velocity_y<0.0f){zero_motion();position_y=remilia_surface(this);next_sequence_block();return;}}
    if(advance())set_action_and_finalize(700);return;
case 710:{
    float p[4];
    if(sequence_index==1){if(sequence_time>=120){next_sequence_block();return;}if(!(sequence_time%15)){
        switch(g_battle_difficulty){
        case 3:
            if(work_float_0<4.0f){p[0]=static_cast<float>(work_float_0*90.0+work_float_2);p[1]=0.0f;p[2]=1.0f;p[3]=0.0f;spawn_offset(900,20,100.0,p,4);
                if(work_float_0==0.0f){p[2]=0.0f;spawn_offset(900,20,100.0,p,4);}owner_fighter->dispatch_character_wave_handle(16);work_float_0=static_cast<float>(work_float_0+1.0);}break;
        case 2:
            if(work_float_0<3.0f){p[0]=static_cast<float>(work_float_0*120.0+work_float_2);p[1]=0.0f;p[2]=1.0f;p[3]=0.0f;spawn_offset(900,20,100.0,p,4);
                p[0]=0.0f;if(work_float_0==0.0f){p[2]=0.0f;spawn_offset(900,20,100.0,p,4);}owner_fighter->dispatch_character_wave_handle(16);work_float_0=static_cast<float>(work_float_0+1.0);}break;
        case 1:
            if(work_float_2>=90.0f)work_float_2=90.0f;if(work_float_2<=-90.0f)work_float_2=-90.0f;
            if(work_float_0<2.0f){double step=work_float_0*90.0;p[0]=static_cast<float>(step+(work_float_2-45.0));p[1]=0.0f;p[2]=1.0f;p[3]=0.0f;spawn_offset(900,20,100.0,p,4);
                p[0]=static_cast<float>(work_float_0*90.0+work_float_2);if(work_float_0==0.0f){p[2]=0.0f;spawn_offset(900,20,100.0,p,4);}owner_fighter->dispatch_character_wave_handle(16);work_float_0=static_cast<float>(work_float_0+1.0);}break;
        case 0:
            if(work_float_2>=90.0f)work_float_2=90.0f;if(work_float_2<=-90.0f)work_float_2=-90.0f;
            if(work_float_0==0.0f){p[0]=work_float_2;p[1]=0.0f;p[2]=1.0f;p[3]=0.0f;spawn_offset(900,20,100.0,p,4);p[2]=0.0f;spawn_offset(900,20,100.0,p,4);owner_fighter->dispatch_character_wave_handle(16);work_float_0=static_cast<float>(work_float_0+1.0);}break;
        }
    }}
    if(sequence_index==2 && sequence_time>=60){next_sequence_block();return;}if(advance())set_action_and_finalize(700);if(entry(1))aim_unbounded();return;}
case 711:
    if(sequence_index==5)landing();
    if(sequence_index==2 && sequence_time>60){next_sequence_block();acceleration_y=0.4f;return;}
    if(sequence_index>=3 && sequence_index<=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(5);position_y=remilia_surface(this);return;}}
    if(advance())set_action_and_finalize(700);if(entry(1))velocity_y=0.0f;
    if(entry(2)){float p[3]={0.0f,0.0f,0.0f};spawn(850,position_x,remilia_surface(this),facing,1,p,3);dispatch_character_wave_handle(50);}return;
case 720:
    if(!sequence_index || sequence_index==6)landing();
    if(sequence_index==1 && position_y>=1280.0f){position_y=1280.0f;zero_motion();next_sequence_block();return;}
    if(sequence_index==2){
        switch(g_battle_difficulty){
        case 3:if(sequence_time==45){position_x=opponent->position_x;work_float_0=position_x;float p[3]={0.0f,0.0f,6.0f};spawn(901,position_x,0.0f,static_cast<unsigned char>(facing),-1,p,3);}if(sequence_time>=120)position_x=work_float_0;break;
        case 2:if(sequence_time==30){position_x=opponent->position_x;work_float_0=position_x;float p[3]={0.0f,0.0f,6.0f};spawn(901,position_x,0.0f,static_cast<unsigned char>(facing),-1,p,3);}if(sequence_time>=100)position_x=work_float_0;break;
        case 1:if(sequence_time==15){position_x=opponent->position_x;work_float_0=position_x;float p[3]={0.0f,0.0f,6.0f};spawn(901,position_x,0.0f,static_cast<unsigned char>(facing),-1,p,3);}if(sequence_time>=80)position_x=work_float_0;break;
        case 0:if(!sequence_time){position_x=opponent->position_x;work_float_0=position_x;float p[3]={0.0f,0.0f,6.0f};spawn(901,position_x,0.0f,static_cast<unsigned char>(facing),-1,p,3);}if(sequence_time>=60)position_x=work_float_0;break;
        }
        if(sequence_time>=60){next_sequence_block();float p[3]={0.0f,0.0f,2.0f};spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);velocity_y=-70.0f;}
    }
    if(sequence_index==3){
        position_x=work_float_0;float trail[3]={0.0f,0.0f,3.0f};spawn(901,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1,trail,3);
        if(static_cast<unsigned char>(crossed())){
            next_sequence_block();layout(8.0f);dispatch_character_wave_handle(57);position_y=remilia_surface(this);velocity_x=-15.0f;velocity_y=15.0f;acceleration_y=0.4f;
            float p[3]={0.0f,0.0f,0.0f};spawn(901,position_x,position_y,static_cast<unsigned char>(facing),-1,p,3);p[1]=25.0f;p[2]=1.0f;
            for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(30)))+(n*45.0+30.0));
                if(p[0]>=0.0f && p[0]<=180.0f)spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);else spawn(901,position_x,position_y,static_cast<unsigned char>(facing),-1,p,3);}
            p[0]=0.0f;p[1]=35.0f;p[2]=4.0f;
            spawn(901,static_cast<float>(50*facing+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),1,p,3);
            spawn(901,static_cast<float>(50*facing+static_cast<double>(position_x)),position_y,static_cast<signed char>(-facing),1,p,3);
            switch(g_battle_difficulty){
            case 1:for(float n=0.0f;n<3.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(-45.0-n*45.0);p[1]=10.0f;p[2]=7.0f;spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);}break;
            case 2:for(float n=0.0f;n<5.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(-30.0-n*30.0);p[1]=10.0f;p[2]=7.0f;spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);}break;
            case 3:for(float n=0.0f;n<7.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(-30.0-n*20.0);p[1]=10.0f;p[2]=7.0f;spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);}break;
            }
        }
    }
    if(sequence_index==4 || sequence_index==5){
        if(g_battle_difficulty==3 && ((classify_fighter_x_boundary()==1 && static_cast<unsigned char>(facing)==1)||(classify_fighter_x_boundary()==-1 && facing==-1))){
            velocity_x=0.0f;velocity_y=0.0f;acceleration_y=0.0f;set_action_and_finalize(721);select_sequence(3);remaining_hits=1;return;
        }
        velocity_x=static_cast<float>(velocity_x+static_cast<double>(0.1f));if(velocity_x>0.0f)velocity_x=0.0f;velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);select_sequence(6);return;}
    }
    if(advance())set_action_and_finalize(700);if(entry(1)){dispatch_character_wave_handle(13);velocity_x=0.0f;velocity_y=40.0f;}return;
case 721:
    if(sequence_index==7)landing();if(advance())set_action_and_finalize(700);
    if(entry(1)){work_short_0=1;velocity_x=-30.0f;velocity_y=static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(12)))+10.0);acceleration_y=0.3f;dispatch_character_wave_handle(13);}
    if(entry(4)){aim800(10.0f,70.0f);work_float_2=0.0f;set_velocity_polar(0.0f,50.0f);center_x=0.0f;center_y=80.0f;rotation_z=work_float_2;dispatch_character_wave_handle(14);
        float p[3]={rotation_z,0.0f,9.0f};spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);return;}
    if(sequence_index==1 || sequence_index==2)velocity_y-=acceleration_y;
    if(sequence_index==2){
        if((classify_fighter_x_boundary()==1 && static_cast<unsigned char>(facing)==1)||(classify_fighter_x_boundary()==-1 && facing==-1)){velocity_x=0.0f;velocity_y=0.0f;acceleration_y=0.0f;next_sequence_block();return;}
        if(static_cast<unsigned char>(crossed())){zero_motion();select_sequence(7);position_y=remilia_surface(this);return;}
    }
    if(sequence_index==4){
        float p[3]={0.0f,0.0f,10.0f};spawn(901,static_cast<float>(50*facing+static_cast<double>(position_x)),static_cast<float>(position_y+80.0),static_cast<unsigned char>(facing),-1,p,3);
        if(static_cast<unsigned char>(crossed())){reset_action_scratch();position_y=remilia_surface(this);velocity_y=0.0f;select_sequence(7);}
        if((classify_fighter_x_boundary()==1 && facing==-1)||(classify_fighter_x_boundary()==-1 && static_cast<unsigned char>(facing)==1)){
            reset_action_scratch();select_sequence(5);velocity_x=-15.0f;velocity_y=12.0f;acceleration_y=0.5f;layout(8.0f);dispatch_character_wave_handle(57);
            float impact[3];
            switch(g_battle_difficulty){
            case 1:for(float n=0.0f;n<3.0f;n=static_cast<float>(n+1.0)){impact[0]=static_cast<float>(-135.0-n*45.0);impact[1]=10.0f;impact[2]=7.0f;spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,impact,3);}break;
            case 2:for(float n=0.0f;n<5.0f;n=static_cast<float>(n+1.0)){impact[0]=static_cast<float>(-120.0-n*30.0);impact[1]=10.0f;impact[2]=7.0f;spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,impact,3);}break;
            case 3:for(float n=0.0f;n<7.0f;n=static_cast<float>(n+1.0)){impact[0]=static_cast<float>(-120.0-n*20.0);impact[1]=10.0f;impact[2]=7.0f;spawn(901,position_x,position_y,static_cast<unsigned char>(facing),1,impact,3);}break;
            }return;
        }
    }
    if(sequence_index==5 || sequence_index==6){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=remilia_surface(this);select_sequence(7);}else{velocity_x=static_cast<float>(velocity_x+static_cast<double>(0.1f));if(velocity_x>0.0f)velocity_x=0.0f;}}return;
case 730:teleport902(12.0f,18.0f);return;
case 731:teleport902(20.0f,12.0f);return;

case 740:
    if(sequence_index>=1 && sequence_index<=3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(4);position_y=remilia_surface(this);zero_motion();return;}}
    if(sequence_index==1 && velocity_y<4.0f)next_sequence_block();
    if(advance()){set_action_and_finalize(741);facing=-1;}
    if(entry(1)){velocity_x=static_cast<float>((640.0-position_x)/30.0*facing);velocity_y=15.0f;acceleration_y=1.0f;finalize(-1);byte_655=1;spell_finish();}return;
case 741:
    if(sequence_index>=1 && sequence_index<=3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(4);position_y=remilia_surface(this);zero_motion();return;}}
    if(sequence_index==1 || sequence_index==2){velocity_y-=acceleration_y;if(velocity_y<0.0f)velocity_y=0.0f;velocity_x=static_cast<float>((640.0-position_x)/20.0*facing);}
    if(sequence_index==2){
        if(!work_short_0){switch(g_battle_difficulty){
            case 3:if(work_short_1>=60){work_short_1=0;work_short_0=1;}else ++work_short_1;break;
            case 2:if(work_short_1>=60){work_short_1=0;work_short_0=1;}else ++work_short_1;break;
            case 1:if(work_short_1>=60){work_short_1=0;work_short_0=1;}else ++work_short_1;break;
            case 0:if(work_short_1>=60){work_short_1=0;work_short_0=1;}else ++work_short_1;break;
        }}
        if(work_short_0==1){
            float p[3];
            if(!work_short_1){dispatch_character_wave_handle(61);p[0]=0.0f;p[1]=0.0f;p[2]=7.0f;spawn_offset(903,0,230.0,p,3);}
            if(!(sequence_time%6)){
                p[0]=static_cast<float>(remilia_random(360));p[1]=static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(600)))+100.0);p[2]=5.0f;
                spawn(903,static_cast<float>(remilia_cosine(-p[0])*p[1]*facing+position_x),static_cast<float>(remilia_sine(-p[0])*p[1]+(static_cast<double>(position_y)+230.0)),facing,1,p,3);
            }
            switch(g_battle_difficulty){
            case 3:if(!work_short_1)ring903(p,12,30.0);if(work_short_1>=90){work_short_1=0;work_short_0=2;}else ++work_short_1;break;
            case 2:if(!work_short_1)ring903(p,10,36.0);if(work_short_1>=90){work_short_1=0;work_short_0=2;}else ++work_short_1;break;
            case 1:if(!work_short_1)ring903(p,8,45.0);if(work_short_1>=90){work_short_1=0;work_short_0=2;}else ++work_short_1;break;
            case 0:if(!work_short_1)ring903(p,6,60.0);if(work_short_1>=90){work_short_1=0;work_short_0=2;}else ++work_short_1;break;
            }
        }
        if(work_short_0==2){
            if(!work_short_1){layout(10.0f);dispatch_character_wave_handle(62);float flash[3]={0.0f,0.0f,6.0f};spawn_offset(903,0,230.0,flash,3);spawn_offset(903,0,230.0,flash,3);spawn_offset(903,0,230.0,flash,3);
                float p[3];switch(g_battle_difficulty){case 3:burst903(p,30,2.0);break;case 2:burst903(p,20,3.0);break;case 1:burst903(p,12,3.0);break;case 0:burst903(p,8,3.0);break;}
            }
            if(work_short_1>=30){work_short_1=0;work_short_0=0;}else ++work_short_1;
        }
    }
    if(advance()){set_action_and_finalize(741);flip();}if(entry(1)){velocity_x=0.0f;velocity_y=15.0f;acceleration_y=0.3f;}return;
case 770:
    if(advance())set_action_and_finalize(700);
    if(!sequence_index && !frame_timer && frame_index==7){byte_655=1;finalize(-1);spell_finish();}return;
case 795:
    if(!sequence_index){velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.3f));if(static_cast<unsigned char>(crossed())){event(30);select_sequence(1);position_y=remilia_surface(this);zero_motion();return;}}
    if(advance())set_action_and_finalize(700);return;
case 797:
    if(sequence_index<=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){event(30);select_sequence(3);position_y=remilia_surface(this);velocity_y=0.0f;return;}}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f){velocity_x=0.0f;position_x=480.0f;}if(position_x>480.0f)position_x=480.0f;}
    if(advance())set_action_and_finalize(0);return;
case 798:
    if(sequence_index<=2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){event(30);select_sequence(3);position_y=remilia_surface(this);velocity_y=0.0f;return;}}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f){velocity_x=0.0f;position_x=800.0f;}if(position_x<800.0f)position_x=800.0f;}
    if(advance())set_action_and_finalize(700);return;

default:common_update();return;
}
advance();
}
}
