#include "characters/yuyuko/YuyukoActionState.hpp"
// Canonical JP1.06a 0x0055D850 Yuyuko Character +0x28 action-state root.
// See docs/YUYUKO_ACTION_STATE_2026_10_28.md.
namespace th105 {
void YuyukoActionStateView::dispatch_action_state_vslot28()
{
    int n;
    default_center_x=0;default_center_y=90;
    if(current_action>149 && current_action<159 && !work_flag_1) {
        work_flag_1=1;
        if(current_action>149 && current_action<154)spawn(998,static_cast<float>(57*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+94.0),static_cast<unsigned char>(facing),1,0,0);
        if(current_action>153 && current_action<158)spawn(998,static_cast<float>(57*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+60.0),static_cast<unsigned char>(facing),1,0,0);
        if(current_action==158)spawn(998,static_cast<float>(57*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,0,0);
    }
    if(hit_stop || peer()->time_stop)return;
    switch(current_action) {
case 0:
    landing();if(velocity_x==0.0f)landing_slide=0;idle_motion();break;
case 1:
    landing();idle_motion();if(advance() && !frame_index)set_action_and_finalize(2);return;
case 2:
    landing();idle_motion();break;
case 3:
    landing();idle_motion();if(advance() && !frame_index)set_action_and_finalize(0);return;
case 4:landing();velocity_x=4.0f;break;
case 5:landing();velocity_x=-4.0f;break;
case 6:{
        if(!sequence_index) {
            landing();
            if(!sequence_index && !landing_slide)zero_motion();
        }
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
            }
        }
        advance();
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=0.0f;velocity_y=12.0f;acceleration_y=0.4f;landing_slide=0;}

    return;
}
case 7:{
        if(!sequence_index) {
            landing();
            if(!sequence_index && !landing_slide)zero_motion();
        }
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
            }
        }
        advance();
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=4.0f;velocity_y=12.0f;acceleration_y=0.4f;landing_slide=0;}

    return;
}
case 8:{
        if(!sequence_index) {
            landing();
            if(!sequence_index && !landing_slide)zero_motion();
        }
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
            }
        }
        advance();
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=-4.0f;velocity_y=12.0f;acceleration_y=0.4f;landing_slide=0;}

    return;
}
case 9:
    if(acceleration_y==0.0f)acceleration_y=0.6f;
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;}
    break;
case 10:
    landing();zero_motion();if(advance()){if(!input_vertical){set_action_and_finalize(0);return;}set_action_and_finalize(2);}return;
case 197: {
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){position_y=yuyuko_surface(this);zero_motion();select_sequence(3);return;}}
    if(advance()) {
        if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}
        set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);
    }
    if(sequence_index==3 && frame_index==2 && !frame_timer)ground_face();
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_y=8.0f;velocity_x=11.5f;acceleration_y=0.5f;}
    return;
}
case 198: {
    if(!sequence_index || sequence_index==3)landing();
    if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){position_y=yuyuko_surface(this);zero_motion();select_sequence(3);return;}}
    if(advance()) {
        if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}
        set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);
    }
    if(sequence_index==3 && frame_index==2 && !frame_timer)ground_face();
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_y=8.0f;velocity_x=-11.5f;acceleration_y=0.5f;}
    return;
}
case 199:
    landing();
    if(advance()) {
        if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}
        set_action_and_finalize(2);if(input_vertical>0)set_action_and_finalize(1);
    }
    if(!sequence_index && frame_index==3 && !frame_timer)ground_face();return;
case 200:
    landing();landing_slide=1;
    if(velocity_x>6.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<6.0f)velocity_x=6.0f;}
    advance();
    if(sequence_index==1) {
        if(sequence_time%5==0)dash_dust(false);
        if(input_vertical<0){if(input_horizontal*signed_facing()>0){set_action_and_finalize(212);return;}set_action_and_finalize(211);return;}
        ++work_short_0;
        if((input_horizontal*signed_facing()<=0 && work_short_0>5) || work_short_0>60){set_action_and_finalize(204);return;}
    }
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=15.0f;dash_effects(false,80.0,true);}return;
case 201:
    if(!sequence_index || sequence_index==4)landing();
    if(!static_cast<unsigned char>(yuyuko_on_surface(this)) && sequence_time%5==0)dash_dust(true);
    if(sequence_index<4) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);select_sequence(4);return;}
    }
    if(advance()){set_action_and_finalize(0);velocity_x=0.0f;return;}
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=-10.0f;velocity_y=2.0f;acceleration_y=0.2f;dash_effects(true,80.0,false);}return;
case 202: {
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);
    advance();
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){work_short_0=0;velocity_x=7.5f;velocity_y=3.5f;acceleration_y=0.45f;dash_effects(false,110.0,true);}
    if(sequence_index==2 && !frame_timer && frame_index==5)flip();return;
}
case 203:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index<2 && sequence_time%5==0)dash_dust(true);
    advance();
    if(!sequence_index && !frame_timer && frame_index==1){velocity_x=-7.5f;velocity_y=3.5f;acceleration_y=0.45f;dash_effects(true,120.0,false);}
    if(sequence_index==1 && !frame_timer && frame_index==2)flip();return;
case 204:
    landing();velocity_x=static_cast<float>(velocity_x-0.5);
    if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}
    if(advance()){set_action_and_finalize(0);landing_slide=0;}return;
case 208:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=0.0f;velocity_y=18.5f;acceleration_y=0.55f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 209:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=10.0f;velocity_y=13.5f;acceleration_y=0.5f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 210:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=-10.0f;velocity_y=13.5f;acceleration_y=0.5f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 211:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=2.0f;velocity_y=18.5f;acceleration_y=0.55f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 212:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=10.0f;velocity_y=13.5f;acceleration_y=0.5f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 214: {
    if(advance()){set_action_and_finalize(9);return;}
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)) {
        event(31);
        if(work_float_1>=135.0f || work_float_1<=-135.0f){select_sequence(6);return;}
        if(work_float_1>45.0f || work_float_1<-45.0f){select_sequence(4);return;}
    }
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==9))select_sequence(5);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==10)){set_action_and_finalize(9);return;}
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==11)){set_action_and_finalize(9);return;}
    if(input_vertical>0) {
        if(input_horizontal*facing>0)work_short_1=-45;
        else if(input_horizontal*facing<0)work_short_1=-135;
        else work_short_1=-90;
    } else if(input_vertical<0) {
        if(input_horizontal*facing>0)work_short_1=45;
        else if(input_horizontal*facing<0)work_short_1=135;
        else work_short_1=90;
    } else {
        if(input_horizontal*facing>0)work_short_1=0;
        else if(input_horizontal*facing<0)work_short_1=180;
    }
    if(sequence_index==9 || sequence_index==10 || sequence_index==11)velocity_y-=acceleration_y;
    if(sequence_index>0 && sequence_index<9) {
        ++work_short_3;
        work_short_2=static_cast<short>(work_short_1-static_cast<int>(work_float_1));
        if(work_short_2>180)work_short_2-=360;
        if(work_short_2<-180)work_short_2+=360;
        if(work_float_1>180.0f)work_float_1=static_cast<float>(work_float_1-360.0);
        if(work_float_1<-180.0f)work_float_1=static_cast<float>(work_float_1+360.0);
        if(work_short_2>0) {
            if(!weather)work_float_1=static_cast<float>(work_float_1+6.0);
            else work_float_1=static_cast<float>(work_float_1+5.0);
        }
        if(work_short_2<0) {
            if(!weather)work_float_1=static_cast<float>(work_float_1-6.0);
            else work_float_1=static_cast<float>(work_float_1-5.0);
        }
        velocity_x=static_cast<float>(yuyuko_cosine(work_float_1)*work_float_0);
        velocity_y=static_cast<float>(yuyuko_sine(work_float_1)*work_float_0);
        if(position_y>680.0f && velocity_y>0.0f)velocity_y=0.0f;
        if(!weather)counter(4,1);else counter(8,1);
        if((sequence_index==1 || sequence_index==2) && (work_float_1>60.0f || work_float_1<-60.0f)){select_sequence(3);return;}
        if(sequence_index==4 || sequence_index==5) {
            if(work_float_1<=45.0f && work_float_1>=-45.0f){select_sequence(1);return;}
            if(work_float_1>=135.0f || work_float_1<=-135.0f){select_sequence(6);return;}
        }
        if((sequence_index==6 || sequence_index==7) && work_float_1<120.0f && work_float_1>-120.0f){select_sequence(8);return;}
        if((input_d==0 && work_short_3>10) || spirit<=0) {
            if((input_d==0 && work_short_3>10) || spirit<=0) {
                if(sequence_index==1 || sequence_index==2)release_flight(9);
                if(sequence_index==3) {
                    work_short_0=frame_index;
                    if(static_cast<unsigned char>(facing)==1) {
                        if(position_x>peer()->position_x) {
                            facing=-1;velocity_x=-velocity_x;
                            select_sequence(9);
                            set_sequence_frame(static_cast<unsigned short>(work_short_0));
                        } else {
                            select_sequence(9);
                            set_sequence_frame(static_cast<unsigned short>(work_short_0));
                        }
                    } else {
                        if(position_x<peer()->position_x) {
                            facing=-facing;velocity_x=-velocity_x;
                            select_sequence(9);
                            set_sequence_frame(static_cast<unsigned short>(work_short_0));
                        } else {
                            select_sequence(9);
                            set_sequence_frame(static_cast<unsigned short>(work_short_0));
                        }
                    }
                }
                if(sequence_index==4 || sequence_index==5)release_flight(10);
                if(sequence_index==6 || sequence_index==7)release_flight(11);
                if(sequence_index==8) {
                    work_short_0=frame_index;
                    if(static_cast<unsigned char>(facing)==1) {
                        if(position_x>peer()->position_x) {
                            facing=-1;velocity_x=-velocity_x;
                            select_sequence(11);
                            set_sequence_frame(static_cast<unsigned short>(work_short_0));return;
                        }
                        select_sequence(11);
                        set_sequence_frame(static_cast<unsigned short>(work_short_0));return;
                    }
                    if(position_x<peer()->position_x) {
                        facing=-facing;velocity_x=-velocity_x;
                        select_sequence(11);
                        set_sequence_frame(static_cast<unsigned short>(work_short_0));return;
                    }
                    select_sequence(11);
                    set_sequence_frame(static_cast<unsigned short>(work_short_0));return;
                }
                return;
            }
        }
    }
    if(static_cast<unsigned char>(crossed())) {
        position_y=yuyuko_surface(this);velocity_y=0.0f;acceleration_y=0.0f;
        if(sequence_index<9){reset_action_scratch();set_action_and_finalize(215);}
        else {set_action_and_finalize(10);zero_motion();}
    }
    return;

}

case 215:
    landing();
    if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+0.75);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);return;
case 220:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=0.0f;velocity_y=18.5f;acceleration_y=0.55f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 221:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=10.0f;velocity_y=13.5f;acceleration_y=0.5f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 222:{
        if(!sequence_index)landing();
        if(static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;
        }
        if(static_cast<unsigned char>(yuyuko_on_surface(this)) || velocity_y>0.0f)graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f)velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
        advance();
        if(!(!sequence_time && !frame_timer && !frame_index && sequence_index==1))return;
            velocity_x=-10.0f;velocity_y=13.5f;acceleration_y=0.5f;landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);

    return;
}
case 223:
    landing();landing_slide=1;
    if(velocity_x>6.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<6.0f)velocity_x=6.0f;}
    advance();
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(false);++work_short_0;if((input_horizontal*signed_facing()<=0 && work_short_0>15)||work_short_0>60){set_action_and_finalize(204);return;}}
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=7.5f;dash_effects(false,80.0,true);}return;
case 224:
    if(!sequence_index || sequence_index==4)landing();
    if(!static_cast<unsigned char>(yuyuko_on_surface(this)) && sequence_time%5==0)dash_dust(true);
    if(sequence_index<4) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);select_sequence(4);return;}
    }
    if(advance()){set_action_and_finalize(0);velocity_x=0.0f;return;}
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=-10.0f;velocity_y=2.0f;acceleration_y=0.2f;dash_effects(true,80.0,false);}return;
case 225:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index<3 && sequence_time%5==0)dash_dust(true);
    if(advance())set_action_and_finalize(9);
    if(!sequence_index) {
        if(!frame_timer && frame_index==1){velocity_x=-7.5f;velocity_y=3.5f;acceleration_y=0.45f;dash_effects(true,120.0,false);}
        if(!sequence_index && !frame_timer && frame_index==9)flip();
    }return;

case 226: {
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);
    if(advance())set_action_and_finalize(9);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){work_short_0=0;velocity_x=7.5f;velocity_y=3.5f;acceleration_y=0.45f;dash_effects(false,110.0,true);}
    if(sequence_index==2 && !frame_timer && frame_index==5)flip();return;
}
case 300:
    landing();if(directional(0))return;
    if(landing_slide)decelerate(0.5,true);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==2)mode848(1.0f);if(!frame_timer && frame_index==3){event(28);landing_slide=0;}}return;
case 301:
    landing();if(directional(0))return;
    if(landing_slide)decelerate(0.5,true);
    if(frame_index>=5)decelerate(static_cast<double>(0.15f),false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==2){velocity_x=4.0f;landing_slide=0;mode848(3.0f);}if(!frame_timer && frame_index==3){dispatch_character_wave_handle(0);landing_slide=0;}}return;
case 302:
    landing();if(directional(1))return;
    if(landing_slide)decelerate(0.5,true);
    if(!input_a)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index) {
        if(!frame_timer) {
            if(frame_index==4){if(work_flag_0){charge_flash(-43,162.0);return;}mode848(4.0f);velocity_x=10.0f;landing_slide=0;}
            if(!frame_timer && frame_index==5)dispatch_character_wave_handle(0);
        }
        if(frame_index>=6)decelerate(static_cast<double>(1.2f),false);
    }
    if(sequence_index==1) {
        if(!frame_timer) {
            if(frame_index==1){velocity_x=10.0f;landing_slide=0;mode848(4.0f);}
            if(!frame_timer && frame_index==2)dispatch_character_wave_handle(0);
        }
        if(frame_index>=3)decelerate(static_cast<double>(1.2f),false);
    }return;
case 303:
    landing();if(directional(0))return;
    if(landing_slide>0)decelerate(static_cast<double>(0.6f),true);
    if(advance())set_action_and_finalize(2);
    if(!frame_timer && frame_index==1){event(28);mode848(2.0f);}return;
case 304:
    landing();if(directional(1))return;
    if(landing_slide>0)decelerate(static_cast<double>(0.6f),true);
    if(!input_a)work_flag_0=0;
    if(advance())set_action_and_finalize(2);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(2);return;}
    if(!sequence_index) {
        if(!frame_timer) {
            if(frame_index==3)mode848(5.0f);
            if(!frame_timer && frame_index==3){if(work_flag_0){charge_flash(-20,50.0);return;}velocity_x=2.0f;event(29);}
        }
        if(frame_index>=5)decelerate(static_cast<double>(0.15f),true);
    }
    if(sequence_index==1) {
        if(!frame_timer) {
            if(frame_index==1){velocity_x=2.0f;event(29);}
            if(!frame_timer && frame_index==1)mode848(5.0f);
        }
        if(frame_index>=3)decelerate(static_cast<double>(0.15f),true);
    }return;
case 305:
    landing();if(directional(1))return;decelerate(static_cast<double>(0.2f),false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==1)mode848(10.0f,-40,120.0);if(!frame_timer && frame_index==2)event(28);}return;
case 306:

        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
        set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index){if(!frame_timer && frame_index==2)event(28);if(!frame_timer && frame_index==2)mode848(6.0f);}return;
case 307:
    if(!input_a)work_flag_0=0;
    velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<2.0f)velocity_x=2.0f;

        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
        set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index) {
        if(!frame_timer && frame_index==1){velocity_x=12.5f;velocity_y=10.0f;acceleration_y=0.5f;}
        if(!frame_timer && frame_index==2)mode848(7.0f);
        if(!frame_timer && frame_index==3)dispatch_character_wave_handle(0);
        if(!frame_timer && frame_index==8)acceleration_y=0.6f;
    }return;
case 308:
    if(!input_a)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
        set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index) {
        if(!frame_timer && frame_index==4)mode848(8.0f);
        if(!frame_timer && frame_index==5)event(29);
        if(!frame_timer && frame_index==6)collision_result=0;
        if(!frame_timer && frame_index==7)collision_result=0;
        if(!frame_timer && frame_index==8)collision_result=0;
    }return;
case 309:

        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
        set_action_and_finalize(10);position_y=yuyuko_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(!sequence_index) {
        if(!frame_timer && frame_index==2){velocity_x=static_cast<float>(velocity_x*0.5);velocity_y=5.0f;acceleration_y=0.5f;event(29);}
        if(!frame_timer && frame_index==7)acceleration_y=0.5f;
    }return;
case 310:
    if(collision_result && ++work_short_0>5){collision_result=0;work_short_0=0;}
    if(sequence_index==1) {
        if(!sequence_time)velocity_x=15.0f;
        if(sequence_time%8==0)event(27);
        if(collision_result && ++work_short_0>5){collision_result=0;work_short_0=0;}
        if(sequence_time>30){next_sequence_block();velocity_y=6.0f;velocity_x=static_cast<float>(velocity_x*0.5);}
    }
    if(sequence_index==2){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0f;position_y=yuyuko_surface(this);set_action_and_finalize(9);return;}}
    if(advance())set_action_and_finalize(9);return;
case 320:
    landing();if(directional(0))return;
    if(landing_slide)decelerate(0.5,true);
    if(frame_index>=5)decelerate(static_cast<double>(0.15f),false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==2){velocity_x=4.0f;landing_slide=0;mode848(3.0f);}if(!frame_timer && frame_index==3){dispatch_character_wave_handle(0);landing_slide=0;}}return;
case 321:
    landing();if(directional(1))return;
    if(frame_index>3)decelerate(static_cast<double>(0.3f),false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==2)velocity_x=4.5f;if(!frame_timer && frame_index==3){dispatch_character_wave_handle(0);landing_slide=0;mode848(12.0f);}}return;
case 322:
    landing();if(directional(1))return;
    if(frame_index>=4)decelerate(static_cast<double>(0.2f),false);
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==3)velocity_x=4.0f;if(!frame_timer && frame_index==4)dispatch_character_wave_handle(0);}return;

case 400:{
        landing();if(sequence_index<2 && !input_b)work_flag_0=0;
        {
        if(work_short_0>0) {
            ++work_short_0;
            if(!sequence_index) {if(work_short_0%10==1 && work_short_1<3){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+3)*n*5-static_cast<float>(10*(work_short_1+3)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }
        p[2]=static_cast<float>(work_short_1+16.0);spawn_offset(800,60,160.0,p,3);
        dispatch_character_wave_handle(1);++work_short_1;
    }}
            else if(work_short_0%10==1 && work_short_1<4){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+2)*n*5-static_cast<float>(10*(work_short_1+2)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }
        p[2]=static_cast<float>(work_short_1+16.0);spawn_offset(800,60,160.0,p,3);
        dispatch_character_wave_handle(1);++work_short_1;
    }
        }
    }if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
        if(!sequence_index) {
            if(!frame_timer && frame_index==5 && work_flag_0)fan_charge();
            if(!frame_timer && frame_index==6)aim_fan();
        }
        if(sequence_index==1 && !frame_timer && frame_index==2)aim_fan();

    return;
}
case 401:{
        landing();if(sequence_index<2 && !input_b)work_flag_0=0;
        {
        if(work_short_0>0) {
            ++work_short_0;
            if(!sequence_index) {if(work_short_0%10==1 && work_short_1<3){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+3)*n*5-static_cast<float>(10*(work_short_1+3)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }

        dispatch_character_wave_handle(1);++work_short_1;
    }}
            else if(work_short_0%10==1 && work_short_1<3){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+2)*n*5-static_cast<float>(10*(work_short_1+2)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }

        dispatch_character_wave_handle(1);++work_short_1;
    }
        }
    }if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
        if(!sequence_index) {
            if(!frame_timer && frame_index==5 && work_flag_0)fan_charge();
            if(!frame_timer && frame_index==6)aim_fan();
        }
        if(sequence_index==1 && !frame_timer && frame_index==2)aim_fan();

    return;
}
case 402:
    if(frame_index<=1 || frame_index>=7)landing();
    if(!input_b)work_flag_0=0;
    if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+0.75);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(work_short_0==1) {
        if(work_short_1%3==0 && work_short_2<4) {
            float p[3];
            for(n=0;n<30;n+=10){p[0]=static_cast<float>(-20*work_short_2);p[1]=static_cast<float>(n+10.0);p[2]=static_cast<float>(work_short_2+12.0);spawn(800,position_x,static_cast<float>(yuyuko_sine(static_cast<float>(20*work_short_2))*150.0+position_y+50.0),static_cast<unsigned char>(facing),1,p,3);}
            for(n=4;n;--n){p[0]=static_cast<float>(yuyuko_random(360));p[1]=static_cast<float>(static_cast<float>(yuyuko_random(50))*static_cast<double>(0.1f)+5.0);p[2]=static_cast<float>(work_short_2+4.0);spawn(800,position_x,static_cast<float>(yuyuko_sine(static_cast<float>(20*work_short_2))*150.0+position_y+50.0),static_cast<unsigned char>(facing),1,p,3);}
            ++work_short_2;
        }
        ++work_short_1;
    }
    if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==2)velocity_x=-15.0f;if(!frame_timer && frame_index==3){collision_result=1;counter(200,45);charge_card_gauge(50);work_short_0=1;dispatch_character_wave_handle(1);}}return;
case 404:{
        if(sequence_index==2)landing();if(!input_b)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            work_short_0=0;select_sequence(2);byte_47f=0;
            position_y=yuyuko_surface(this);zero_motion();return;
        }
        {
        if(work_short_0>0) {
            ++work_short_0;
            if(!sequence_index) {if(work_short_0%10==1 && work_short_1<3){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+3)*n*5-static_cast<float>(10*(work_short_1+3)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }
        p[2]=static_cast<float>(work_short_1+16.0);spawn_offset(800,60,160.0,p,3);
        dispatch_character_wave_handle(1);++work_short_1;
    }}
            else if(work_short_0%10==1 && work_short_1<4){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+2)*n*5-static_cast<float>(10*(work_short_1+2)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }
        p[2]=static_cast<float>(work_short_1+16.0);spawn_offset(800,60,160.0,p,3);
        dispatch_character_wave_handle(1);++work_short_1;
    }
        }
    }if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}
        if(!sequence_index) {
            if(!frame_timer && frame_index==5 && work_flag_0)fan_charge();
            if(!frame_timer && frame_index==6)aim_fan();
            if(!frame_timer && frame_index==14)acceleration_y=0.6f;
        }
        if(sequence_index==1) {
            if(!frame_timer && frame_index==2)aim_fan();
            if(!frame_timer && frame_index==12)acceleration_y=0.6f;
        }

    return;
}
case 406:{
        if(sequence_index==2)landing();if(!input_b)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            work_short_0=0;select_sequence(2);byte_47f=0;
            position_y=yuyuko_surface(this);zero_motion();return;
        }
        {
        if(work_short_0>0) {
            ++work_short_0;
            if(!sequence_index) {if(work_short_0%10==1 && work_short_1<3){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+3)*n*5-static_cast<float>(10*(work_short_1+3)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }
        p[2]=static_cast<float>(work_short_1+16.0);spawn_offset(800,60,160.0,p,3);
        dispatch_character_wave_handle(1);++work_short_1;
    }}
            else if(work_short_0%10==1 && work_short_1<4){
        collision_result=1;charge_card_gauge(10);float p[3];
        for(n=0;n<5;++n) {
            p[0]=static_cast<float>(work_short_2+(work_short_1+2)*n*5-static_cast<float>(10*(work_short_1+2)));
            p[1]=1.0f;p[2]=static_cast<float>(work_short_1);spawn_offset(800,60,160.0,p,3);
        }
        p[2]=static_cast<float>(work_short_1+16.0);spawn_offset(800,60,160.0,p,3);
        dispatch_character_wave_handle(1);++work_short_1;
    }
        }
    }if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}
        if(!sequence_index) {
            if(!frame_timer && frame_index==5 && work_flag_0)fan_charge();
            if(!frame_timer && frame_index==6)aim_fan();
            if(!frame_timer && frame_index==14)acceleration_y=0.6f;
        }
        if(sequence_index==1) {
            if(!frame_timer && frame_index==2)aim_fan();
            if(!frame_timer && frame_index==12)acceleration_y=0.6f;
        }

    return;
}
case 408:
    landing();decelerate(0.5,false);if(!input_a)work_flag_0=0;
    if(advance()){set_action_and_finalize(0);landing_slide=0;}
    if(!sequence_index){if(!frame_timer && frame_index==4){mode848(4.0f);landing_slide=0;}if(!frame_timer && frame_index==4)dispatch_character_wave_handle(0);if(frame_index>=6)decelerate(1.0,false);}return;
case 409: {
    velocity_y-=acceleration_y;double next_y=velocity_y+static_cast<double>(position_y);
    if(yuyuko_surface(this)>=next_y && velocity_y<0.0f){set_action_and_finalize(10);zero_motion();position_y=yuyuko_surface(this);return;}
    if(advance())set_action_and_finalize(9);return;
}
case 410:
    landing();if(!input_c)work_flag_0=0;
    if(!sequence_index && work_short_0==1) {
        if(work_short_1%5==0 && work_short_2<=5){dispatch_character_wave_handle(2);collision_result=1;charge_card_gauge(10);float p[3]={static_cast<float>(-135-10*work_short_2),8.0f,1.0f};spawn_offset(801,57,200.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,57,200.0,p,3);++work_short_2;}
        ++work_short_1;
    }
    if(sequence_index==1 && work_short_0==1) {
        if(work_short_1%3==0 && work_short_2<=8){dispatch_character_wave_handle(2);collision_result=1;charge_card_gauge(10);float p[3]={static_cast<float>(-120-7*work_short_2),8.0f,1.0f};spawn_offset(801,57,200.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,57,200.0,p,3);++work_short_2;}
        ++work_short_1;
    }
    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index){if(!frame_timer && frame_index==5 && work_flag_0){effect(62,position_x,static_cast<float>(position_y+155.0),static_cast<unsigned char>(facing),1);next_sequence_block();}if(!frame_timer && frame_index==7){work_short_0=1;counter(200,60);}}
    if(sequence_index==1 && !frame_timer && frame_index==3){work_short_0=1;counter(200,60);}return;
case 411:
    landing();if(!input_c)work_flag_0=0;if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){charge_card_gauge(50);dispatch_character_wave_handle(3);collision_result=1;counter(200,60);float p[3]={0.0f,15.0f,3.0f};spawn_offset(801,120,150.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,120,150.0,p,3);}
    if(sequence_index==1 && !frame_timer && frame_index==4){charge_card_gauge(50);dispatch_character_wave_handle(3);collision_result=1;counter(200,60);float p[3]={0.0f,15.0f,3.0f};spawn_offset(801,120,150.0,p,3);}return;
case 412:
    if(!sequence_index || sequence_index==5)landing();
    if(sequence_index>=1 && sequence_index<=4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);select_sequence(5);return;}}
    if(advance())set_action_and_finalize(0);
    if(!sequence_time) {
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_y=10.0f;acceleration_y=0.3f;}
        if(!sequence_time) {
            if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)) {
                float p[3];
                for(float n=0.0f;n<6.0f;n=static_cast<float>(n+1.0)) {p[0]=static_cast<float>(n*60.0);p[1]=6.0f;p[2]=1.0f;circle801(p);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;circle801(p);}
                velocity_y=static_cast<float>(velocity_y*0.25);counter(200,60);charge_card_gauge(30);dispatch_character_wave_handle(3);acceleration_y=0.0f;collision_result=1;
            }
            if((!sequence_time && !frame_timer && !frame_index && sequence_index==3))acceleration_y=0.3f;
        }
    }return;
case 414:{
        if(sequence_index==2)landing();
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            select_sequence(2);acceleration_y=0.0f;byte_47f=0;
            position_y=yuyuko_surface(this);zero_motion();return;
        }

        if(!input_c)work_flag_0=0;
        if(!sequence_index && work_short_0==1) {
            if(work_short_1%5==0 && work_short_2<=5) {
                dispatch_character_wave_handle(2);collision_result=1;charge_card_gauge(10);
                float p[3]={static_cast<float>(-135-10*work_short_2),8.0f,1.0f};
                spawn_offset(801,57,200.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,57,200.0,p,3);++work_short_2;
            }
            ++work_short_1;
        }
        if(sequence_index==1 && work_short_0==1) {
            if(work_short_1%3==0 && work_short_2<=10) {
                dispatch_character_wave_handle(2);collision_result=1;charge_card_gauge(10);
                float p[3]={static_cast<float>(-120-7*work_short_2),8.0f,1.0f};
                spawn_offset(801,57,200.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,57,200.0,p,3);++work_short_2;
            }
            ++work_short_1;
        }
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}
        if(!sequence_index) {
            if(!frame_timer && frame_index==5 && work_flag_0){effect(62,position_x,static_cast<float>(position_y+155.0),static_cast<unsigned char>(facing),1);next_sequence_block();}
            if(!frame_timer && frame_index==7){work_short_0=1;counter(200,60);}
            if(!frame_timer && frame_index==15)acceleration_y=0.5f;
        }
        if(sequence_index==1) {
            if(!frame_timer && frame_index==3){work_short_0=1;counter(200,60);}
            if(!frame_timer && frame_index==13)acceleration_y=0.5f;
        }

    return;
}
case 415:
    if(sequence_index==2)landing();if(!input_c)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            select_sequence(2);acceleration_y=0.0f;byte_47f=0;
            position_y=yuyuko_surface(this);zero_motion();return;
        }

    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
    if(!sequence_index) {
        if(!frame_timer && frame_index==6){charge_card_gauge(50);dispatch_character_wave_handle(3);collision_result=1;counter(200,60);float p[3]={0.0f,15.0f,3.0f};spawn_offset(801,120,150.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,120,150.0,p,3);}
        if(!frame_timer && frame_index==15)acceleration_y=0.5f;
    }
    if(sequence_index==1) {
        if(!frame_timer && frame_index==4){charge_card_gauge(50);dispatch_character_wave_handle(3);collision_result=1;counter(200,60);float p[3]={0.0f,15.0f,3.0f};spawn_offset(801,120,150.0,p,3);}
        if(!frame_timer && frame_index==13)acceleration_y=0.5f;
    }return;
case 416:{
        if(sequence_index==2)landing();
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            select_sequence(2);acceleration_y=0.0f;byte_47f=0;
            position_y=yuyuko_surface(this);zero_motion();return;
        }

        if(!input_c)work_flag_0=0;
        if(!sequence_index && work_short_0==1) {
            if(work_short_1%5==0 && work_short_2<=5) {
                dispatch_character_wave_handle(2);collision_result=1;charge_card_gauge(10);
                float p[3]={static_cast<float>(10*(work_short_2+12)),8.0f,1.0f};
                spawn_offset(801,57,200.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,57,200.0,p,3);++work_short_2;
            }
            ++work_short_1;
        }
        if(sequence_index==1 && work_short_0==1) {
            if(work_short_1%3==0 && work_short_2<=10) {
                dispatch_character_wave_handle(2);collision_result=1;charge_card_gauge(10);
                float p[3]={static_cast<float>(7*(-30-work_short_2)),8.0f,1.0f};
                spawn_offset(801,57,200.0,p,3);p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn_offset(801,57,200.0,p,3);++work_short_2;
            }
            ++work_short_1;
        }
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}
        if(!sequence_index) {
            if(!frame_timer && frame_index==5 && work_flag_0){effect(62,position_x,static_cast<float>(position_y+155.0),static_cast<unsigned char>(facing),1);next_sequence_block();}
            if(!frame_timer && frame_index==7){work_short_0=1;counter(200,60);charge_card_gauge(30);}
            if(!frame_timer && frame_index==15)acceleration_y=0.5f;
        }
        if(sequence_index==1) {
            if(!frame_timer && frame_index==3){work_short_0=1;counter(200,60);charge_card_gauge(30);}
            if(!frame_timer && frame_index==13)acceleration_y=0.5f;
        }

    return;
}
case 418:
    if(sequence_index==1 || (!sequence_index && frame_index>=3)) {
        velocity_y-=acceleration_y;decelerate(0.5,false);
        if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=yuyuko_surface(this);zero_motion();return;}
    }
    if((!sequence_index && frame_index<=2) || sequence_index==2)landing();
    if(advance())set_action_and_finalize(9);
    if(!sequence_index) {
        if(!frame_timer && frame_index==3){velocity_x=15.0f;velocity_y=10.0f;acceleration_y=0.5f;}
        if(!frame_timer && frame_index==3)dispatch_character_wave_handle(0);
        if(!frame_timer && frame_index==4)mode848(7.0f);
    }return;

case 500:
    landing();skill_index=0;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==4)spread810(-20.0);return;
case 501:
    landing();skill_index=0;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==4)spread810(-110.0);return;
case 502:

        if(sequence_index==2)landing();skill_index=0;
        if(sequence_index<2)velocity_y-=acceleration_y;
        if(!sequence_index) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(sequence_index==1) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}

    if(!sequence_index){if(!frame_timer && frame_index==4)spread810(-20.0);if(!frame_timer && frame_index==11)acceleration_y=0.4f;}return;
case 503:

        if(sequence_index==2)landing();skill_index=0;
        if(sequence_index<2)velocity_y-=acceleration_y;
        if(!sequence_index) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(sequence_index==1) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}

    if(!sequence_index){if(!frame_timer && frame_index==4)spread810(-110.0);if(!frame_timer && frame_index==11)acceleration_y=0.4f;}return;
case 505:
    landing();skill_index=4;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==4)shot811(-60.0f);return;
case 506:
    landing();skill_index=4;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==4)shot811(-45.0f);return;
case 507:

        if(sequence_index==2)landing();skill_index=4;
        if(sequence_index<2)velocity_y-=acceleration_y;
        if(!sequence_index) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(sequence_index==1) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}

    if(!sequence_index){if(!frame_timer && frame_index==4)shot811(-60.0f);if(!frame_timer && frame_index==11)acceleration_y=0.4f;}return;
case 508:

        if(sequence_index==2)landing();skill_index=4;
        if(sequence_index<2)velocity_y-=acceleration_y;
        if(!sequence_index) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(sequence_index==1) {
            if(frame_index>=11) {
                if(static_cast<unsigned char>(crossed())) {
                    select_sequence(2);zero_motion();position_y=yuyuko_surface(this);return;
                }
            }
        }
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}

    if(!sequence_index){if(!frame_timer && frame_index==4)shot811(-45.0f);if(!frame_timer && frame_index==11)acceleration_y=0.4f;}return;
case 510:{
        landing();skill_index=8;if(work_short_0==1)arc812_emit(16.0f,12.0,16.0);
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
        if(!sequence_index && !frame_timer && frame_index==3){charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(10);work_short_0=1;}

    return;
}
case 511:{
        landing();skill_index=8;if(work_short_0==1)arc812_emit(30.0f,10.0,20.0);
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
        if(!sequence_index && !frame_timer && frame_index==3){charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(10);work_short_0=1;}

    return;
}
case 512:{
        if(sequence_index==1)landing();
        if(!sequence_index) {
            if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);next_sequence_block();work_short_0=0;}
        }
        skill_index=8;if(work_short_0==1)arc812_emit(16.0f,12.0,16.0);
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if(!sequence_index){if(!frame_timer && frame_index==3){charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(10);work_short_0=1;}if(!frame_timer && frame_index==11)acceleration_y=0.5f;}

    return;
}
case 513:{
        if(sequence_index==1)landing();
        if(!sequence_index) {
            if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);next_sequence_block();work_short_0=0;}
        }
        skill_index=8;if(work_short_0==1)arc812_emit(30.0f,10.0,20.0);
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if(!sequence_index){if(!frame_timer && frame_index==3){charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(10);work_short_0=1;}if(!frame_timer && frame_index==11)acceleration_y=0.5f;}

    return;
}
case 520:
    landing();skill_index=1;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6)spread815(5,10.0,true);return;
case 521:
    landing();skill_index=1;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6)spread815(8,16.0,false);return;
case 522:{
        if(sequence_index==2)landing();skill_index=1;
        if(sequence_index<=1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=yuyuko_surface(this);zero_motion();return;}}
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}
        if(!sequence_index){if(!frame_timer && frame_index==6)spread815(5,10.0,false);if(!frame_timer && frame_index==17)acceleration_y=0.4f;}

    return;
}
case 523:{
        if(sequence_index==2)landing();skill_index=1;
        if(sequence_index<=1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=yuyuko_surface(this);zero_motion();return;}}
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==2)){set_action_and_finalize(9);return;}
        if(!sequence_index){if(!frame_timer && frame_index==6)spread815(8,16.0,false);if(!frame_timer && frame_index==17)acceleration_y=0.4f;}

    return;
}
case 525:
    landing();skill_index=5;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){collision_result=1;float p[3]={0.0f,20.0f,12.0f};spawn_offset(816,95,145.0,p,3);p[2]=1.0f;dispatch_character_wave_handle(16);charge_card_gauge(50);counter(200,120);}return;
case 526:
    landing();skill_index=5;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6){collision_result=1;float p[3]={0.0f,20.0f,12.0f};spawn_offset(816,95,145.0,p,3);p[2]=1.0f;dispatch_character_wave_handle(16);charge_card_gauge(50);counter(200,120);}return;
case 540:
    landing();skill_index=2;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1))ring820(4.0f);return;
case 541:
    landing();skill_index=2;if(!input_b)work_flag_0=0;if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1))ring820(0.0f);return;
case 545:{
        landing();skill_index=6;if(!input_b)work_flag_0=0;
        if(advance())set_action_and_finalize(0);
        if(!sequence_time && !frame_timer && !frame_index && sequence_index==1) {
            charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(18);collision_result=1;
            float p[3]={0.0f,10.0f,0.0f};spawn_offset(821,55,180.0,p,3);
        }
        if(sequence_index==1){int time=sequence_time;if((time>=24 && !work_flag_0) || time>=20*(skill_level_6+3))next_sequence_block();}

    return;
}
case 546:{
        landing();skill_index=6;if(!input_c)work_flag_0=0;
        if(advance())set_action_and_finalize(0);
        if(!sequence_time && !frame_timer && !frame_index && sequence_index==1) {
            charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(18);collision_result=1;
            float p[3]={-90.0f,10.0f,0.0f};spawn_offset(821,55,180.0,p,3);
        }
        if(sequence_index==1){int time=sequence_time;if((time>=24 && !work_flag_0) || time>=20*(skill_level_6+3))next_sequence_block();}

    return;
}
case 560:{
        landing();skill_index=3;if(!input_b)work_flag_0=0;
        if(sequence_index==1) {
            velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<9.0f)velocity_x=9.0f;
            if(sequence_time>=25 || (peer()->position_x-position_x)*static_cast<double>(signed_facing())<=120.0){next_sequence_block();return;}
            if(sequence_time%2==0) {
                float p[3]={static_cast<float>(yuyuko_random(360)),static_cast<float>(static_cast<float>(yuyuko_random(50))*static_cast<double>(0.1f)+5.0),1.0f};
                double base=position_x+50.0;
                spawn(825,static_cast<float>(base-static_cast<float>(yuyuko_random(100))),
                      static_cast<float>(static_cast<float>(yuyuko_random(200))+position_y),
                      static_cast<unsigned char>(facing),1,p,3);
            }
        }
        if(sequence_index==2){decelerate(0.5,false);if(frame_index<=4 && sequence_time%4==0){float p[3]={0.0f,0.0f,0.0f};spawn_offset(825,56,127.0,p,3);}}
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)) {
            velocity_x=15.0f;counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(14);
            effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
        }
        if(sequence_index==2 && !frame_timer && frame_index==2)dispatch_character_wave_handle(11);

    return;
}
case 561:{
        landing();skill_index=3;if(!input_b)work_flag_0=0;
        if(sequence_index==1) {
            velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<11.0f)velocity_x=11.0f;
            if(sequence_time>=40 || (peer()->position_x-position_x)*static_cast<double>(signed_facing())<=120.0){next_sequence_block();return;}
            if(sequence_time%2==0) {
                float p[3]={static_cast<float>(yuyuko_random(360)),static_cast<float>(static_cast<float>(yuyuko_random(50))*static_cast<double>(0.1f)+5.0),1.0f};
                double base=position_x+50.0;
                spawn(825,static_cast<float>(base-static_cast<float>(yuyuko_random(100))),
                      static_cast<float>(static_cast<float>(yuyuko_random(200))+position_y),
                      static_cast<unsigned char>(facing),1,p,3);
            }
        }
        if(sequence_index==2){decelerate(0.5,false);if(frame_index<=4 && sequence_time%4==0){float p[3]={0.0f,0.0f,0.0f};spawn_offset(825,56,127.0,p,3);}}
        if(advance())set_action_and_finalize(0);
        if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)) {
            velocity_x=15.0f;dispatch_character_wave_handle(14);counter(200,120);charge_card_gauge(50);
            effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
        }
        if(sequence_index==2 && !frame_timer && frame_index==2)dispatch_character_wave_handle(11);

    return;
}
case 562: {
    if(sequence_index==5)landing();skill_index=3;
    velocity_y-=acceleration_y;double next_y=velocity_y+static_cast<double>(position_y);
    if(yuyuko_surface(this)>=next_y && velocity_y<0.0f && sequence_index<5){select_sequence(5);acceleration_y=0.0f;byte_47f=0;position_y=yuyuko_surface(this);zero_motion();return;}
    if(sequence_index<2 && !input_c)work_flag_0=0;
    if(work_short_0>0 && (sequence_index==2 || sequence_index==3)) {
        if(work_short_0%4==1) {
            charge_card_gauge(10);collision_result=1;
            float dx=static_cast<float>((peer()->position_x-position_x)*static_cast<double>(signed_facing()));
            work_short_2=static_cast<short>(-static_cast<short>(static_cast<int>(yuyuko_atan(peer()->position_y-position_y,dx))));
            if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;
            dispatch_character_wave_handle(9);
            if(work_short_4==1){double base=work_short_2+30.0;float first[3];first[0]=static_cast<float>(base-static_cast<float>(yuyuko_random_u32()%60u));first[1]=15.0f;first[2]=static_cast<float>(yuyuko_random(4));spawn_offset(808,44,85.0,first,3);}
            else{double base=work_short_2+30.0;float second[3];second[0]=static_cast<float>(base-static_cast<float>(yuyuko_random_u32()%60u));second[1]=15.0f;second[2]=static_cast<float>(yuyuko_random(4));spawn_offset(808,44,85.0,second,3);}
        }
        ++work_short_0;
    }
    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==5)){set_action_and_finalize(9);return;}
    if(sequence_index==1 && sequence_time>4 && (!work_flag_0 || sequence_time>25))next_sequence_block();
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)) {
        if(work_flag_0==1)effect(62,static_cast<float>(position_x-static_cast<float>(23*signed_facing())),static_cast<float>(position_y+107.0),static_cast<unsigned char>(facing),1);
        float p[3]={0.0f,0.0f,4.0f};spawn_offset(808,-23,107.0,p,3);
    }
    if(sequence_index==2 && frame_index==2 && !frame_timer){work_short_0=1;counter(200,120);}
    if(sequence_index==3 && ((sequence_time>10 && !work_flag_0) || sequence_time>25))next_sequence_block();
    if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;return;
}
case 565:{
        if(frame_index>=7)landing();skill_index=7;
        velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>0.0f)velocity_x=0.0f;
        if(advance())set_action_and_finalize(0);
        if(!frame_timer) {
            if(frame_index==1)velocity_x=-20.0f;
            if(!frame_timer && frame_index==2){dispatch_character_wave_handle(17);counter(200,120);charge_card_gauge(50);petal826(45,26.0);}
            if(!frame_timer && frame_index==3)petal826(58,217.0);
            if(!frame_timer && frame_index==4)petal826(5,266.0);
            if(!frame_timer && frame_index==5)petal826(-64,234.0);
            if(!frame_timer && frame_index==6)petal826(-90,132.0);
        }

    return;
}
case 566:{
        if(frame_index>=7)landing();skill_index=7;
        velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>0.0f)velocity_x=0.0f;
        if(advance())set_action_and_finalize(0);
        if(!frame_timer) {
            if(frame_index==1)velocity_x=-20.0f;
            if(!frame_timer && frame_index==2){dispatch_character_wave_handle(17);counter(200,120);charge_card_gauge(50);petal826(45,26.0);}
            if(!frame_timer && frame_index==3)petal826(58,217.0);
            if(!frame_timer && frame_index==4)petal826(5,266.0);
            if(!frame_timer && frame_index==5)petal826(-64,234.0);
            if(!frame_timer && frame_index==6)petal826(-90,132.0);
        }

    return;
}
case 567:
    if(sequence_index==2)landing();else{velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);select_sequence(2);return;}}
    skill_index=7;velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>0.0f)velocity_x=0.0f;
    if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){set_action_and_finalize(9);return;}
    if(!sequence_index) {
        if(!frame_timer && frame_index==2){velocity_x=-20.0f;velocity_y=10.0f;acceleration_y=0.35f;dispatch_character_wave_handle(17);counter(200,120);charge_card_gauge(50);petal826(80,40.0);}
        if(!frame_timer && frame_index==3)petal826(95,230.0);
        if(!frame_timer && frame_index==4)petal826(20,290.0);
        if(!frame_timer && frame_index==5)petal826(-80,250.0);
        if(!frame_timer && frame_index==6)petal826(-110,160.0);
    }
    if(sequence_index==1 && sequence_time>=50)set_action_and_finalize(9);return;
case 599:
    if(work_short_0>0 && frame_index<7 && work_short_0<12) {
        work_short_2=static_cast<short>(yuyuko_random_u32()%35u);
        float p[3]={static_cast<float>(-20-work_short_2),static_cast<float>(static_cast<short>(yuyuko_random_u32()%5u+10)),0.0f};
        spawn(807,static_cast<float>(20*signed_facing()*(work_short_0+1)+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),1,p,3);
        p[0]=static_cast<float>(yuyuko_random_u32()%360u);p[1]=0.0f;p[2]=1.0f;
        spawn(801,static_cast<float>(20*signed_facing()*(work_short_0+1)+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),1,p,3);
        if(work_short_0==1){dispatch_character_wave_handle(0);counter(200,120);}++work_short_0;
    }
    if(advance())set_action_and_finalize(0);if(!frame_timer && frame_index==5)work_short_0=1;return;

case 600:
    landing();texture(2,2);if(sequence_index==2 && sequence_time>=48){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==2))sequence_time=0;
    if(!sequence_index){if(!frame_timer && frame_index==2)spell_flash(0,125.0,2);if(!frame_timer && frame_index==4)ring_spell(850,false);}return;
case 601:
    landing();texture(2,2);if(sequence_index==1 && sequence_time>=48){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){float p[3]={0.0f,0.0f,4.0f};spawn_offset(851,105,146.0,p,3);dispatch_character_wave_handle(51);}
    if(!sequence_index && !frame_timer && frame_index==2)spell_flash(-40,150.0,1);return;
case 651:
    if(sequence_index==4)landing();if(sequence_index<=2)texture(2,2);
    if(sequence_index==2 || sequence_index==3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){zero_motion();position_y=yuyuko_surface(this);select_sequence(4);return;}}
    if(sequence_index==1 && sequence_time>=48){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){float p[3]={0.0f,0.0f,4.0f};spawn_offset(851,105,146.0,p,3);dispatch_character_wave_handle(51);}
    if(!sequence_index){if(!frame_timer && frame_index==2){work_float_0=velocity_x;work_float_1=velocity_y;zero_motion();spell_flash(-40,150.0,1);}if(!frame_timer && frame_index==3){velocity_x=work_float_0;velocity_y=work_float_1;}}
    if(sequence_index==2 && !frame_timer && frame_index==1)acceleration_y=0.2f;return;
case 602:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==7){float p[3]={0.0f,25.0f,0.0f};spawn_offset(852,85,140.0,p,3);dispatch_character_wave_handle(52);}if(!frame_timer && frame_index==2)spell_flash(-80,145.0,2);}return;
case 603:
    landing();texture(2,2);if(sequence_index==2 && work_short_1>=60){next_sequence_block();return;}
    if(work_short_0==1){if(work_short_1%30==0 && work_float_1<6.0f){ring_spell(853,true);work_float_1=static_cast<float>(work_float_1+5.0);}++work_short_1;}
    if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==2))sequence_time=0;
    if(!sequence_index){if(!frame_timer && frame_index==2)spell_flash(0,125.0,4);if(!frame_timer && frame_index==4)work_short_0=1;}return;
case 604:
    landing();texture(2,2);if(sequence_index==1 && sequence_time>=24){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){float p[3]={0.0f,0.0f,4.0f};spawn(854,peer()->position_x,0.0f,static_cast<unsigned char>(facing),1,p,3);dispatch_character_wave_handle(54);}
    if(!sequence_index && !frame_timer && frame_index==1)spell_flash(10,130.0,5);return;
case 605:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);
    if(!frame_timer){if(frame_index==7){float p[3]={0.0f,25.0f,0.0f};spawn_offset(855,85,140.0,p,3);dispatch_character_wave_handle(52);}if(!frame_timer && frame_index==2)spell_flash(-80,145.0,4);}return;
case 606:
    landing();texture(2,2);if(sequence_index==2 && sequence_time>=48){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==2))sequence_time=0;
    if(!sequence_index){if(!frame_timer && frame_index==2)spell_flash(0,125.0,2);if(!frame_timer && frame_index==4){float p[3];for(float n=0.0f;n<12.0f;n=static_cast<float>(n+1.0)){p[0]=static_cast<float>(n*30.0);p[1]=4.0f;p[2]=12.0f;orbit_spell(856,p,false);}dispatch_character_wave_handle(10);}}return;
case 607:
    landing();texture(2,2);
    if(sequence_index==1){if(sequence_time%15==0 && work_short_0<=3)pair857(false);if(sequence_time>=60){next_sequence_block();return;}}
    if(sequence_index==2 && sequence_time>=0){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==2))sequence_time=0;
    if(!sequence_index && !frame_timer && frame_index==3){spell_flash(-40,153.0,4);float p[3]={0.0f,0.0f,14.0f};spawn(857,static_cast<float>(position_x-20*signed_facing()),position_y,static_cast<unsigned char>(facing),-1,p,3);}return;
case 657:
    if(sequence_index==5)landing();if(sequence_index<=2)texture(2,2);
    if(sequence_index==3 || sequence_index==4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(5);zero_motion();position_y=yuyuko_surface(this);return;}}
    if(sequence_index==1){if(sequence_time%15==0 && work_short_0<=3)pair857(true);if(sequence_time>=60){next_sequence_block();return;}}
    if(sequence_index==2 && sequence_time>=0){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);if((!sequence_time && !frame_timer && !frame_index && sequence_index==2))sequence_time=0;
    if(!sequence_index && !frame_timer && frame_index==3){spell_flash(-40,153.0,4);float p[3]={0.0f,0.0f,14.0f};spawn(857,static_cast<float>(position_x-20*signed_facing()),position_y,static_cast<unsigned char>(facing),-1,p,3);}
    if(sequence_index==3 && !frame_timer && frame_index==2)acceleration_y=0.25f;return;

case 608:
    landing();texture(2,2);if(sequence_index==2 && sequence_time>=32){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){dispatch_character_wave_handle(13);collision_result=1;float p[3];for(int angle=0;angle<360;angle+=40){p[0]=static_cast<float>(angle);p[1]=600.0f;p[2]=1.0f;spawn(858,peer()->position_x,static_cast<float>(peer()->position_y+100.0),static_cast<unsigned char>(facing),1,p,3);}}
    if(!sequence_index && !frame_timer && frame_index==4)spell_flash(0,150.0,3);return;
case 695:
    landing();if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==6){event(55);effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);effect(141,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1);effect(142,position_x,position_y,static_cast<unsigned char>(facing),-1);}return;
case 696:
    landing();decelerate(0.5,true);if(advance())set_action_and_finalize(0);
    if(!sequence_index){if(!frame_timer){if(frame_index==4){mode848(4.0f);velocity_x=10.0f;landing_slide=0;}if(!frame_timer && frame_index==5)dispatch_character_wave_handle(0);}if(frame_index>=6)decelerate(static_cast<double>(1.2f),false);}return;
case 707:
    if(velocity_x>12.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<12.0f)velocity_x=12.0f;}
    if(advance()){set_action_and_finalize(700);return;}
    if(!sequence_index && !frame_timer && frame_index==3){velocity_x=15.0f;dash_effects(false,80.0,true);}
    if(sequence_index==1){if(sequence_time%5==0)dash_dust(false);if(sequence_time>30){next_sequence_block();return;}}
    if(sequence_index==2)decelerate(0.5,false);return;
case 708:
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x+2.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!static_cast<unsigned char>(yuyuko_on_surface(this))) {
        if(sequence_time%5==0)dash_dust(true);
        velocity_y=static_cast<float>(velocity_y-0.5);double next_y=velocity_y+static_cast<double>(position_y);
        if(yuyuko_surface(this)>=next_y && velocity_y<0.0f){velocity_y=0.0f;position_y=yuyuko_surface(this);select_sequence(2);return;}
    }
    if(advance()){set_action_and_finalize(700);return;}
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){velocity_x=-14.0f;velocity_y=4.0f;dash_effects(true,80.0,false);}return;
case 709:
    if(!sequence_index){velocity_y-=acceleration_y;double next_y=velocity_y+static_cast<double>(position_y);if(yuyuko_surface(this)>=next_y && velocity_y<0.0f){next_sequence_block();position_y=yuyuko_surface(this);velocity_y=0.0f;return;}}
    if(sequence_index==1){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<=0.0f){velocity_x=0.0f;if(++work_short_0>=2){next_sequence_block();velocity_x=-5.0f;velocity_y=5.0f;}}}
    if(sequence_index==2 || sequence_index==3){velocity_y=static_cast<float>(velocity_y-0.25);double next_y=velocity_y+static_cast<double>(position_y);if(yuyuko_surface(this)>=next_y && velocity_y<0.0f){zero_motion();position_y=yuyuko_surface(this);next_sequence_block();return;}}
    if(advance())set_action_and_finalize(700);return;
case 710: {
    if(sequence_index==1) {
        float p[3];
        switch(g_battle_difficulty) {
        case 3:if(!sequence_time || sequence_time==60 || sequence_time==120)difficulty900(p,false);if(sequence_time>=180){next_sequence_block();return;}break;
        case 2:if(!sequence_time || sequence_time==60)difficulty900(p,false);if(sequence_time>=150){next_sequence_block();return;}break;
        case 1:if(!sequence_time)difficulty900(p,true);if(sequence_time>=120){next_sequence_block();return;}break;
        case 0:if(!sequence_time)difficulty900(p,true);if(sequence_time>=90){next_sequence_block();return;}break;
        }
    }
    if(advance())set_action_and_finalize(700);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){float p[3]={0.0f,0.0f,4.0f};spawn_offset(900,50,170.0,p,3);p[2]=5.0f;spawn_offset(900,50,170.0,p,3);}return;
}
case 720: {
    if(!sequence_index && frame_index==2 && velocity_y>0.0f){velocity_y-=acceleration_y;if(velocity_y<1.0f)velocity_y=1.0f;}
    if(sequence_index==1) {
        float p[3];
        switch(g_battle_difficulty) {
        case 3:difficulty901(p,5,10.0);break;
        case 2:difficulty901(p,10,12.0);break;
        case 1:difficulty901(p,15,15.0);break;
        case 0:difficulty901(p,20,20.0);break;
        default:goto difficulty901_done;
        }
        if(sequence_time>=210){next_sequence_block();return;}
    }
difficulty901_done:
    if(sequence_index==2 || sequence_index==3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(4);zero_motion();position_y=yuyuko_surface(this);return;}}
    if(advance())set_action_and_finalize(700);
    if(!sequence_time){if((!sequence_time && !frame_timer && !frame_index && sequence_index==1))zero_motion();if((!sequence_time && !frame_timer && !frame_index && sequence_index==3)){double y=position_y;if(yuyuko_surface(this)>=y)set_action_and_finalize(700);else acceleration_y=0.2f;}}
    if(!sequence_index && !frame_timer && frame_index==2){velocity_y=static_cast<float>(static_cast<float>(yuyuko_random(13))+2.0);acceleration_y=0.25f;}return;
}
case 725:
    fade_alpha();if(advance())set_action_and_finalize(700);
    if(!sequence_time){if((!sequence_time && !frame_timer && !frame_index && sequence_index==1))dispatch_character_wave_handle(55);if(!sequence_time){if((!sequence_time && !frame_timer && !frame_index && sequence_index==3)){position_x=static_cast<float>(static_cast<float>(yuyuko_random(300))+250.0+position_x);dispatch_character_wave_handle(55);}if((!sequence_time && !frame_timer && !frame_index && sequence_index==4))return;}}
    // Native 56B556..56B574 falls through to 726 except entry 4.
case 726:
    fade_alpha();if(advance())set_action_and_finalize(700);
    if(!sequence_time){if((!sequence_time && !frame_timer && !frame_index && sequence_index==1))dispatch_character_wave_handle(55);if((!sequence_time && !frame_timer && !frame_index && sequence_index==3)){double x=position_x;position_x=static_cast<float>(x-(static_cast<float>(yuyuko_random(300))+250.0));dispatch_character_wave_handle(55);}}return;
case 730:
    if(sequence_index>=1){velocity_y-=acceleration_y;if(++work_short_0>=60){zero_motion();set_action_and_finalize(731);return;}}
    if(advance())set_action_and_finalize(700);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){facing=-1;velocity_x=static_cast<float>((640.0-position_x)/60.0*-1.0);velocity_y=18.5f;acceleration_y=0.5f;}return;
case 731:
    position_x=640.0f;
    if(!sequence_index && frame_index<=2 && sequence_time%5==0){
        float p[3]={static_cast<float>(yuyuko_random(360)),static_cast<float>(static_cast<float>(yuyuko_random(250))+50.0),3.0f};
        spawn(922,static_cast<float>(yuyuko_cosine(-p[0])*p[1]*facing+position_x),
              static_cast<float>(yuyuko_cosine(-p[0])*p[1]+(static_cast<double>(position_y)+100.0)),
              static_cast<unsigned char>(facing),-1,p,3);
    }
    if(sequence_index==1 && sequence_time>=120){next_sequence_block();return;}
    if(sequence_index==2){position_y=static_cast<float>(yuyuko_sine(static_cast<float>(sequence_time*3.0))*work_float_2+work_float_1);work_float_2=static_cast<float>(work_float_2+static_cast<double>(0.1f));if(work_float_2>=60.0f)work_float_2=60.0f;}
    if(advance())set_action_and_finalize(700);
    if((!sequence_time && !frame_timer && !frame_index && sequence_index==1)){finish_story_state();float p[3]={0.0f,0.0f,4.0f};spawn_offset(922,0,100.0,p,3);p[2]=0.0f;spawn(922,position_x,position_y,static_cast<unsigned char>(facing),-1,p,3);dispatch_character_wave_handle(17);}
    if(!sequence_index && !frame_timer && frame_index==2){float p[3]={0.0f,0.0f,2.0f};spawn(922,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1,p,3);dispatch_character_wave_handle(18);}return;
case 770:
    if(advance())set_action_and_finalize(700);if(!sequence_index && !frame_timer && frame_index==7)finish_story_state();return;
case 795:
    if(!sequence_index){velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.3f));if(static_cast<unsigned char>(crossed())){select_sequence(1);event(30);position_y=yuyuko_surface(this);zero_motion();return;}}
    if(advance())set_action_and_finalize(700);return;
case 797:
    if(sequence_index<=1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);event(30);position_y=yuyuko_surface(this);velocity_y=0.0f;return;}}
    if(advance())set_action_and_finalize(0);return;
case 798:
    if(sequence_index<=1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);event(30);position_y=yuyuko_surface(this);velocity_y=0.0f;return;}}
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f){velocity_x=0.0f;position_x=800.0f;}if(position_x<800.0f)position_x=800.0f;}
    if(advance())set_action_and_finalize(700);return;
default:common_update();return;
    }
    advance();
}
}
