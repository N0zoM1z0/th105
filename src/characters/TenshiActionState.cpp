#include <cmath>
#include "TenshiActionState.hpp"
// JP1.06a 0x0063D3E0; complete code and six-table payload.
// See docs/TENSHI_ACTION_STATE_2026_10_27.md.
namespace th105 {
void TenshiActionStateView::dispatch_action_state_vslot28()
{
    default_center_x=0; default_center_y=95; word_830=0;
    if(word_82e>0) --word_82e;
    if(field_838>0) {
        --field_838; field_4c4=0.0f;
        damage_taken_multiplier=static_cast<float>(damage_taken_multiplier*0.75);
        guard_disabled_time=1;
    }
    if((current_action>=50 && current_action<=149) ||
       field_834<=0 || opponent->health<=0) word_82e=0;
    if(health<=0 || opponent->health<=0) field_838=0;
    if(current_action>=600 && current_action<=689 &&
       (current_action!=606 || sequence_index<1)) field_838=0;
    if(health<=0 && fighter_category==2 && current_action>=70 && current_action<=149) {
        if(static_cast<signed char>(hand_count)>0 && (card()<=15 || card()>=248)) event_owner()->trigger(16);
        byte_82c=0;
    }
    if(fighter_category==2 && hand_count==1 && word_840==0 && health<=0) {
        if(card()>=16 && card()<=19) {
            word_840=1;
            float payload[3]={0.0f,0.0f,0.0f};
            spawn(997,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,payload,3);
            tenshi_bgm_volume(2000,0);
        }
    }
    if(current_action>149 && current_action<159 && !work_flag_1) {
        work_flag_1=1;
        if(current_action>149 && current_action<154)
            spawn(998,static_cast<float>(57*facing+static_cast<double>(position_x)),
                  static_cast<float>(position_y+94.0),static_cast<unsigned char>(facing),1,0,0);
        if(current_action>153 && current_action<158)
            spawn(998,static_cast<float>(57*facing+static_cast<double>(position_x)),
                  static_cast<float>(position_y+60.0),static_cast<unsigned char>(facing),1,0,0);
        if(current_action==158)
            spawn(998,static_cast<float>(57*facing+static_cast<double>(position_x)),
                  static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,0,0);
    }
    if(hit_stop || opponent->time_stop) return;
    switch(current_action) {
// Character action dispatch; entry guards retain native callback rereads.
case 0:
    landing();if(velocity_x==0.0f)landing_slide=0;
    idle_motion();break;
case 1:
    landing();idle_motion();
    if(advance() && frame_index==0)set_action_and_finalize(2);
    return;
case 2:
    landing();idle_motion();break;
case 3:
    landing();idle_motion();
    if(advance() && frame_index==0)set_action_and_finalize(0);
    return;
case 4: landing();velocity_x=4.5f;break;
case 5: landing();velocity_x=-4.5f;break;
case 6:
    if(sequence_index==0) {
        landing(); if(sequence_index==0 && !landing_slide) zero_motion();
    }
    if(sequence_index>0) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
    }
    advance();
    if(ENTRY(1)) {velocity_x=0.0f;velocity_y=16.5f;acceleration_y=0.7f;landing_slide=0;}
    return;
case 7:
    if(sequence_index==0) {
        landing(); if(sequence_index==0 && !landing_slide) zero_motion();
    }
    if(sequence_index>0) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
    }
    advance();
    if(ENTRY(1)) {velocity_x=6.0f;velocity_y=16.5f;acceleration_y=0.7f;landing_slide=0;}
    return;
case 8:
    if(sequence_index==0) {
        landing(); if(sequence_index==0 && !landing_slide) zero_motion();
    }
    if(sequence_index>0) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
    }
    advance();
    if(ENTRY(1)) {velocity_x=-6.0f;velocity_y=16.5f;acceleration_y=0.7f;landing_slide=0;}
    return;
case 9:
    if(acceleration_y==0.0f) acceleration_y=0.6f;
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
    break;
case 10:
    landing();zero_motion();
    if(advance()) {if(input_vertical==0)set_action_and_finalize(0);else set_action_and_finalize(2);}
    return;
case 99:
    landing();
    if(sequence_index==3) {
        if(color_alpha>3) color_alpha-=3;else color_alpha=0;
    }
    if(sequence_index==4 && word_840==2) {
        if(++work_short_0==300) {
            tenshi_fade_in(0xffffffffu,20);layout(10.0f);dispatch_character_wave_handle(54);
            work_short_0=0;
            float payload[3]={0.0f,0.0f,0.0f};
            for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)) {
                payload[2]=n;
                spawn(962,static_cast<float>(n*160.0+80.0),0.0f,1,-1,payload,3);
            }
            next_sequence_block();work_short_0=0;
        }
        if(work_short_0>=280) {work_short_1=3;dispatch_character_wave_handle(56);}
        else if(work_short_0>=180) {
            if(work_short_0%10==0) {dispatch_character_wave_handle(18);layout(4.0f);}
            work_short_1=2;
        } else if(work_short_0>=60) {
            if(work_short_0%10==0) {dispatch_character_wave_handle(18);layout(2.0f);}
            work_short_1=1;
        }
    }
    if(sequence_index==5) {
        if(work_short_0%10==0) layout(10.0f);
        ++work_short_0;
        int i=0;
        float *position=&samples_7a4[0];
        for(;i<8;++i,++position) {
            *position=static_cast<float>(*position+40.0);
            if(*position>=1000.0f) {
                set_action_and_finalize(750);event_owner()->music(6,0);
                opponent->position_x=480.0f;
                opponent->position_y=tenshi_surface(opponent);
                opponent->facing=1;
                opponent->zero_motion();opponent->set_action_and_finalize(0);
                position_y=static_cast<float>(tenshi_surface(this)+150.0);
                facing=-1;position_x=800.0f;zero_motion();return;
            }
        }
    }
    advance();
    if(ENTRY(2)) {
        if(fighter_category==2 && hand_count==1 && card()>=16 && card()<=19) select_sequence(4);
        else if(!byte_4eb) {
            if(static_cast<signed char>(hand_count)>0 && fighter_category==2 && card()>=248) copy_health();
            set_action_and_finalize(199);byte_4e9=0;byte_4ec=1;
        }
    }
    return;

case 197:
    if((sequence_index==0 && frame_index<=1) || sequence_index==2) landing();
    if(sequence_index<2) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {recover_air_sequence();return;}
    }
    if(advance()) {
        if(fighter_category==2) {set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}
        set_action_and_finalize(0);if(input_vertical>0) set_action_and_finalize(1);
    }
    if(sequence_index==2 && frame_index==2 && !frame_timer) ground_face();
    if(sequence_index==0 && frame_index==2 && !frame_timer) {
        velocity_y=6.0f;velocity_x=14.5f;acceleration_y=0.5f;
    }
    return;
case 198:
    if((sequence_index==0 && frame_index<=1) || sequence_index==2) landing();
    if(sequence_index<2) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {recover_air_sequence();return;}
    }
    if(advance()) {
        if(fighter_category==2) {set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}
        set_action_and_finalize(0);if(input_vertical>0) set_action_and_finalize(1);
    }
    if(sequence_index==2 && frame_index==2 && !frame_timer) ground_face();
    if(sequence_index==0 && frame_index==2 && !frame_timer) {
        velocity_y=6.0f;velocity_x=-14.5f;acceleration_y=0.5f;
    }
    return;
case 199:
    landing();
    if(advance()) {
        if(fighter_category==2) {set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}
        set_action_and_finalize(0);if(input_vertical>0) set_action_and_finalize(1);
    }
    if(sequence_index==0 && frame_index==10 && !frame_timer) ground_face();
    return;
case 200:
    landing();landing_slide=1;advance();
    if(sequence_index==1) {
        if(sequence_time%5==0) dash_dust(false);
        if(input_vertical<0) {
            if(input_horizontal*facing>0)set_action_and_finalize(212);else set_action_and_finalize(211);return;
        }
        ++work_short_0;
        if((input_horizontal*facing<=0 && work_short_0>5) || work_short_0>45) {
            set_action_and_finalize(204);return;
        }
    }
    if(sequence_index==0 && frame_index==4 && !frame_timer) {
        velocity_x=11.0f;dash_effects(false,80.0,true);
    }
    return;
case 201:
    if(sequence_index==0 || sequence_index==3) landing();
    if(sequence_index==3) {velocity_x=static_cast<float>(velocity_x+1.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!static_cast<unsigned char>(tenshi_on_surface(this)) && sequence_time%5==0) dash_dust(true);
    if(sequence_index<3) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {velocity_y=0.0f;position_y=tenshi_surface(this);select_sequence(3);return;}
    }
    if(advance()) {set_action_and_finalize(0);velocity_x=0.0f;return;}
    if(ENTRY(1)) {velocity_x=-12.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(true,80.0,false);}
    return;
case 202:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())) {zero_motion();position_y=tenshi_surface(this);set_action_and_finalize(10);return;}
    if((sequence_index==1 || sequence_index==2) && sequence_time%5==0) dash_dust(false);
    advance();
    if(sequence_index==0 && !frame_timer && frame_index==3) {
        work_short_0=0;velocity_x=11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(false,110.0,true);
    }
    if(ENTRY(2)) flip();
    return;
case 203:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())) {zero_motion();position_y=tenshi_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index<3 && sequence_time%5==0) dash_dust(true);
    advance();
    if(sequence_time==0) {
        if(!frame_timer && !frame_index && sequence_index==1) {
            velocity_x=-11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(true,120.0,false);
        }
        if(ENTRY(2)) flip();
    }
    return;
case 204:
    landing();velocity_x=static_cast<float>(velocity_x-0.5);
    if(velocity_x<0.0f) {velocity_x=0.0f;landing_slide=0;}
    if(advance()) {set_action_and_finalize(0);landing_slide=0;} return;
case 208: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(!ENTRY(1)) return;
        {
            velocity_x=0.0f;velocity_y=22.5f;acceleration_y=0.85f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
case 209: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(!ENTRY(1)) return;
        {
            velocity_x=10.0f;velocity_y=18.0f;acceleration_y=0.85f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
case 210: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(!ENTRY(1)) return;
        {
            velocity_x=-10.0f;velocity_y=18.0f;acceleration_y=0.85f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
case 211: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(!ENTRY(1)) return;
        {
            velocity_x=3.0f;velocity_y=22.5f;acceleration_y=0.85f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
case 212: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(!ENTRY(1)) return;
        {
            velocity_x=10.0f;velocity_y=16.0f;acceleration_y=0.7f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
    case 214: {
        if (advance()) { set_action_and_finalize(9); return; }
        if (sequence_time==0) {
            if (frame_timer==0 && frame_index==0 && sequence_index==1) event(31);
            if (sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==6) { set_action_and_finalize(9); return; }
        }
                if (input_vertical > 0) {
                    if (facing * input_horizontal > 0) work_short_1 = -45;
                    else if (facing * input_horizontal < 0) work_short_1 = -135;
                    else work_short_1 = -90;
                }
                else if (input_vertical < 0) {
                    if (facing * input_horizontal > 0) work_short_1 = 45;
                    else if (facing * input_horizontal < 0) work_short_1 = 135;
                    else work_short_1 = 90;
                }
                else {
                    if (facing * input_horizontal > 0) work_short_1 = 0;
                    else if (facing * input_horizontal < 0) work_short_1 = 180;
                }
                if (sequence_index == 5 || sequence_index == 6)                 velocity_y -= acceleration_y;
                if (sequence_index > 0 && sequence_index < 5) {
                    ++work_short_3;
                    work_short_2 = static_cast<short>(work_short_1 - static_cast<short>(static_cast<int>(work_float_1)));
                    if (work_short_2 > 180) work_short_2 -= 360;
                    if (work_short_2 < -180) work_short_2 += 360;
                    if (work_short_2 > 0) {
                        if (weather == 0) work_float_1 = static_cast<float>(work_float_1 + 1.5);
                        else work_float_1 = static_cast<float>(work_float_1 + 0.5);
                    }
                    if (work_short_2 < 0) {
                        if (weather == 0) work_float_1 = static_cast<float>(work_float_1 - 1.5);
                        else work_float_1 = static_cast<float>(work_float_1 - 0.5);
                    }
                    velocity_x = tenshi_cosine(work_float_1) * work_float_0;
                    velocity_y = tenshi_sine(work_float_1) * work_float_0;
                    if (position_y > 680.0 && velocity_y > 0.0) velocity_y = 0.0f;
                    work_float_0 = static_cast<float>(work_float_0 + static_cast<double>(0.3f));
                    if (work_float_0 > 12.0f) work_float_0 = 12.0f;
                    if (weather == 0) counter(5, 1);
                    else counter(10, 1);
                    rotation_z = -work_float_1;
                    if (velocity_x < 0.0) rotation_z = 180.0 - work_float_1;
                    if (velocity_x < 0.0 && sequence_index == 1) select_sequence(3);
                    if (velocity_x >= 0.0 && sequence_index == 3) select_sequence(1);
                    if (velocity_x < 0.0 && sequence_index == 2) select_sequence(4);
                    if (velocity_x >= 0.0 && sequence_index == 4) select_sequence(2);
                    if (sequence_time % 5 == 1) {
                        effect(125,                         tenshi_cosine(work_float_1) * 100.0 * facing + position_x,                         tenshi_sine(work_float_1) * 100.0 + position_y + 100.0,                         facing, 1);
                    }
                    if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                        if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                            reset_action_scratch();
                            if (sequence_index == 1 || sequence_index == 2) {
                                if (facing == 1) {
                                    if (position_x > opponent->position_x) {
                                        facing = -1;
                                        velocity_x = -velocity_x;
                                        select_sequence(6);
                                    }
                                    else select_sequence(5);
                                }
                                else {
                                    if (position_x < opponent->position_x) {
                                        facing = static_cast<unsigned char>(-static_cast<unsigned char>(facing));
                                        velocity_x = -velocity_x;
                                        select_sequence(6);
                                    }
                                    else select_sequence(5);
                                }
                            }
                            if (sequence_index == 3 || sequence_index == 4) {
                                if (facing == 1) {
                                    if (position_x > opponent->position_x) {
                                        facing = -1;
                                        velocity_x = -velocity_x;
                                        select_sequence(5);
                                    }
                                    else select_sequence(6);
                                    return;
                                }
                                if (position_x < opponent->position_x) {
                                    facing = static_cast<unsigned char>(-static_cast<unsigned char>(facing));
                                    velocity_x = -velocity_x;
                                    select_sequence(5);
                                }
                                else select_sequence(6);
                            }
                            return;
                        }
                    }
                }
                if (static_cast<unsigned char>(crossed())) {
                    position_y = tenshi_surface(this);
                    velocity_y = 0.0f;
                    if (sequence_index < 5) {
                        reset_action_scratch();
                        set_action_and_finalize(215);
                    }
                    else {
                        set_action_and_finalize(10);
                        zero_motion();
                    }
                }
                return;
            }
case 215:
    landing();
    if(velocity_x>0.0f) {velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(velocity_x<0.0f) {velocity_x=static_cast<float>(velocity_x+0.75);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);return;
case 220: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(ENTRY(1)) {
            velocity_x=0.0f;velocity_y=22.5f;acceleration_y=0.85f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
case 221: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(ENTRY(1)) {
            velocity_x=10.0f;velocity_y=18.0f;acceleration_y=0.85f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
case 222: {
        if(sequence_index==0) landing();
        if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
        if(static_cast<unsigned char>(tenshi_on_surface(this)) || velocity_y>0.0f) graze_time=2;
        if(sequence_index>0) {
            velocity_y-=acceleration_y;
            if(velocity_y<-20.0f) velocity_y=-20.0f;
        }
        if(sequence_index==1 && velocity_y<4.0f) select_sequence(2);
        advance();
        if(ENTRY(1)) {
            velocity_x=-10.0f;velocity_y=18.0f;acceleration_y=0.85f;
            landing_slide=0;
            effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
        }

        return;
    }
case 223:
    landing();landing_slide=1;advance();
    if(sequence_index==1) {
        if(sequence_time%5==0)dash_dust(false);
        ++work_short_0;
        if((input_horizontal*facing<=0 && work_short_0>11) || work_short_0>45) {set_action_and_finalize(204);return;}
    }
    if(sequence_index==0 && frame_index==5 && !frame_timer) {
        velocity_x=5.5f;dash_effects(false,80.0,true);
    }
    return;
case 224:
    if(sequence_index==0 || sequence_index==3)landing();
    if(sequence_index==3) {velocity_x=static_cast<float>(velocity_x+1.0);if(velocity_x>0.0f)velocity_x=0.0f;}
    if(!static_cast<unsigned char>(tenshi_on_surface(this)) && sequence_time%5==0)dash_dust(true);
    if(sequence_index<3) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {velocity_y=0.0f;position_y=tenshi_surface(this);select_sequence(3);return;}
    }
    if(advance()) {set_action_and_finalize(0);velocity_x=0.0f;return;}
    if(ENTRY(1)) {velocity_x=-10.0f;velocity_y=4.0f;acceleration_y=0.3f;dash_effects(true,80.0,false);}
    return;
case 225:
    if(sequence_index>=1)velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())) {zero_motion();position_y=tenshi_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index>=2 && sequence_time%5==0)dash_dust(true);
    if(advance())set_action_and_finalize(9);
    if(sequence_time==0) {
        if(!frame_timer && !frame_index && sequence_index==1) {
            velocity_x=-11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(true,120.0,false);
        }
        if(ENTRY(2))flip();
    }
    return;
case 226:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())) {zero_motion();position_y=tenshi_surface(this);set_action_and_finalize(10);return;}
    if(sequence_index==1 && sequence_time%5==0)dash_dust(false);
    if(advance())set_action_and_finalize(9);
    if(sequence_index==0 && !frame_timer && frame_index==3) {
        work_short_0=0;velocity_x=11.0f;velocity_y=4.0f;acceleration_y=0.5f;dash_effects(false,110.0,true);
    }
    if(ENTRY(2))flip();
    return;


case 300:
    landing();
    if(!directional(0)) {
        if(landing_slide) {velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}}
        if(advance())set_action_and_finalize(0);
        if(!frame_timer && frame_index==3) {event(28);landing_slide=0;}
    }
    return;
case 301:
    landing();if(directional(0))return;
    if(landing_slide) {velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}}
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)) {set_action_and_finalize(0);return;}
    if(sequence_index!=0)return;
    if(!frame_timer) {
        if(frame_index==4){velocity_x=15.0f;landing_slide=0;}
        if(!frame_timer && frame_index==5)event(29);
    }
    if(frame_index>3){velocity_x=static_cast<float>(velocity_x-1.0);if(velocity_x<0.0f)velocity_x=0.0f;}
    return;
case 302:
    if((sequence_index==0 && (frame_index<=3 || frame_index>=8)) || sequence_index==1)landing();
    if(directional(1))return;
    if(landing_slide){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}}
    if(!input_a)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)){set_action_and_finalize(0);return;}
    if(sequence_index==0) {
        if(!frame_timer && frame_index==2 && work_flag_0) {
            next_sequence_block();
            int direction=static_cast<unsigned char>(facing);
            float y=static_cast<float>(position_y+140.0);
            float x=static_cast<float>(position_x-static_cast<float>(65*static_cast<signed char>(direction)));
            effect(62,x,y,direction,1);
            return;
        }
        if(frame_index>=7){velocity_x=static_cast<float>(velocity_x-1.0);if(velocity_x<0.0f)velocity_x=0.0f;}
        if(!frame_timer) {
            if(frame_index==4){velocity_x=10.0f;landing_slide=0;}
            if(!frame_timer && frame_index==7)event(29);
        }
    }
    if(sequence_index==1) {
        if(frame_index>=3){velocity_x=static_cast<float>(velocity_x-1.0);if(velocity_x<0.0f)velocity_x=0.0f;}
        if(!frame_timer && frame_index==2){velocity_x=20.0f;landing_slide=0;event(29);}
    }
    return;
case 303:
    landing();
    if(!directional(0)) {
        if(static_cast<signed char>(landing_slide)>0){velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.6f));if(velocity_x<0.0f){velocity_x=0.0f;landing_slide=0;}}
        if(advance())set_action_and_finalize(2);
        if(!frame_timer && frame_index==2)event(28);
    }
    return;
case 304:
    landing();if(directional(1))return;
    if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-2.0);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(!input_a)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)){set_action_and_finalize(0);return;}
    if(sequence_index!=0)return;
    if(!frame_timer && frame_index==3)event(29);
    if(!frame_timer && frame_index==4)velocity_x=5.0f;
    if(frame_index>=4){velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.2f));if(velocity_x<0.0f)velocity_x=0.0f;}
    return;
case 305:
    landing();
    if(!directional(1)) {
        if(frame_index>4){velocity_x=static_cast<float>(velocity_x-1.0);if(velocity_x<0.0f)velocity_x=0.0f;}
        if(advance())set_action_and_finalize(0);
        if(!frame_timer && frame_index==3)event(28);
    }
    return;
case 306:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(!frame_timer && frame_index==2)event(27);
    return;
case 307:
    if(!input_a)work_flag_0=0;
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
    if(sequence_index==0 && frame_index>=3) {
        velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<2.0f)velocity_x=2.0f;
        if(frame_index<=6 && work_short_0>0) {if(work_short_0%10==1)event(29);++work_short_0;}
        if(frame_index<=8 && velocity_y<=-3.0f)velocity_y=-3.0f;
    }
    if(advance())set_action_and_finalize(9);
    if(ENTRY(1)){set_action_and_finalize(9);return;}
    if(sequence_index==0 && !frame_timer && frame_index==3) {
        float payload[4]={0.0f,150.0f,0.0f,0.0f};
        spawn(848,position_x,position_y,static_cast<unsigned char>(facing),1,payload,4);
        payload[0]=120.0f;spawn(848,position_x,position_y,static_cast<unsigned char>(facing),1,payload,4);
        payload[0]=240.0f;spawn(848,position_x,position_y,static_cast<unsigned char>(facing),1,payload,4);
        velocity_x=15.0f;velocity_y=8.0f;acceleration_y=0.5f;work_short_0=1;
    }
    return;
case 308:
    if(sequence_index==2)landing();
    if(!input_a)work_flag_0=0;
    if(sequence_index==1 && static_cast<unsigned char>(crossed())) {
        next_sequence_block();position_y=tenshi_surface(this);zero_motion();layout(5.0f);
        float payload[3]={0.0f,20.0f,1.0f};
        for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)) {
            payload[0]=static_cast<float>(static_cast<float>(tenshi_random(30))+n*45.0);
            if(payload[0]>=0.0f && payload[0]<=180.0f)spawn(848,position_x,position_y,static_cast<unsigned char>(facing),1,payload,3);
            else spawn(848,position_x,position_y,static_cast<unsigned char>(facing),-1,payload,3);
        }
        dispatch_character_wave_handle(2);
    }
    if(advance())set_action_and_finalize(9);
    if(ENTRY(1)){velocity_x=0.0f;velocity_y=-25.0f;}
    return;
case 309:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=tenshi_surface(this);zero_motion();return;}
    if(advance())set_action_and_finalize(9);
    if(sequence_index==0 && !frame_timer && frame_index==2) {event(29);velocity_y=8.5f;acceleration_y=0.5f;}
    return;
case 310:
    if(sequence_index<2) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {velocity_y=0.0f;position_y=tenshi_surface(this);select_sequence(2);return;}
    }
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(9);
    if(sequence_index==1 && !frame_timer && !frame_index && static_cast<signed char>(remaining_hits)>0){collision_result=0;event(28);}
    return;

case 320:
    landing();
    if(!directional(0)) {
        if(frame_index>=2){velocity_x=static_cast<float>(velocity_x-3.0);if(velocity_x<0.0f)velocity_x=0.0f;}
        if(advance())set_action_and_finalize(0);
        if(!frame_timer) {
            if(frame_index==1)event(28);
            if(!frame_timer && frame_index==2){velocity_x=15.0f;landing_slide=0;}
        }
    }
    return;
case 321:
    landing();
    if(!directional(1)) {
        if(frame_index>=3){velocity_x=static_cast<float>(velocity_x-1.0);if(velocity_x<0.0f)velocity_x=0.0f;}
        if(advance())set_action_and_finalize(0);
        if(!frame_timer) {
            if(frame_index==3){velocity_x=15.0f;event(29);landing_slide=0;}
            if(!frame_timer && frame_index==5)velocity_x=0.0f;
        }
    }
    return;
case 400:
    landing();if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6) {
        aim(-20.0f,20.0f);work_short_0=1;
        float p[3]={work_float_2,17.5f,4.0f};
        int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+110.0);
        float x=static_cast<float>(50*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(800,x,y,direction,1,p,3);charge_card_gauge(30);collision_result=1;dispatch_character_wave_handle(0);counter(200,45);
    }
    return;
case 401:
    landing();if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==6) {
        aim(-20.0f,20.0f);work_short_0=1;
        float p[3]={work_float_2,17.5f,4.0f};
        int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+110.0);
        float x=static_cast<float>(50*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(800,x,y,direction,1,p,3);collision_result=1;dispatch_character_wave_handle(0);counter(200,45);charge_card_gauge(30);
    }
    return;
case 402:
    landing();if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(2);
    if(!frame_timer && frame_index==3) {
        collision_result=1;aim(-70.0f,-45.0f);work_short_0=1;
        float p[3]={work_float_2,17.5f,4.0f};
        int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+50.0);
        float x=static_cast<float>(70*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(800,x,y,direction,1,p,3);collision_result=1;dispatch_character_wave_handle(0);counter(200,45);charge_card_gauge(30);
    }
    return;
case 404: {
        if(sequence_index==2)landing();
        if(sequence_index<2 && !input_b)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            select_sequence(2);byte_47f=0;
            position_y=tenshi_surface(this);zero_motion();return;
        }
        if(advance())set_action_and_finalize(0);
        if(ENTRY(1)){set_action_and_finalize(9);return;}
        if(ENTRY(2)){set_action_and_finalize(9);return;}
        if(sequence_index==0 && !frame_timer) {
            if(frame_index==6) {
                collision_result=1;aim(-10.0f,10.0f);
                float p[3]={work_float_2,17.5f,4.0f};
                int direction=static_cast<unsigned char>(facing);
                float y=static_cast<float>(position_y+115.0);
                float x=static_cast<float>(70*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(800,x,y,direction,1,p,3);
                dispatch_character_wave_handle(0);counter(200,45);charge_card_gauge(30);
            }
            if(!frame_timer && frame_index==15)acceleration_y=0.5f;
        }

        return;
    }
case 405: {
        if(sequence_index==2)landing();
        if(sequence_index<2 && !input_b)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            select_sequence(2);byte_47f=0;
            position_y=tenshi_surface(this);zero_motion();return;
        }
        if(advance())set_action_and_finalize(0);
        if(ENTRY(1)){set_action_and_finalize(9);return;}
        if(ENTRY(2)){set_action_and_finalize(9);return;}
        if(sequence_index==0 && !frame_timer) {
            if(frame_index==6) {
                collision_result=1;aim(-20.0f,20.0f);
                float p[3]={work_float_2,17.5f,4.0f};
                int direction=static_cast<unsigned char>(facing);
                float y=static_cast<float>(position_y+115.0);
                float x=static_cast<float>(70*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(800,x,y,direction,1,p,3);
                dispatch_character_wave_handle(0);counter(200,45);charge_card_gauge(30);
            }
            if(!frame_timer && frame_index==15)acceleration_y=0.5f;
        }

        return;
    }
case 406: {
        if(sequence_index==2)landing();
        if(sequence_index<2 && !input_b)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed()) && sequence_index<2) {
            select_sequence(2);byte_47f=0;
            position_y=tenshi_surface(this);zero_motion();return;
        }
        if(advance())set_action_and_finalize(0);
        if(ENTRY(1)){set_action_and_finalize(9);return;}
        if(ENTRY(2)){set_action_and_finalize(9);return;}
        if(sequence_index==0 && !frame_timer) {
            if(frame_index==6) {
                collision_result=1;aim(25.0f,45.0f);
                float p[3]={work_float_2,17.5f,4.0f};
                int direction=static_cast<unsigned char>(facing);
                float y=static_cast<float>(position_y+115.0);
                float x=static_cast<float>(70*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(800,x,y,direction,1,p,3);
                dispatch_character_wave_handle(0);counter(200,45);charge_card_gauge(30);
            }
            if(!frame_timer && frame_index==15)acceleration_y=0.5f;
        }

        return;
    }
case 408:
    landing();
    if(sequence_index==3)velocity_x=static_cast<float>(velocity_x-0.5);
    if(velocity_x<0.0f)velocity_x=0.0f;
    if(sequence_index==1 || sequence_index==2) {if(sequence_time%14==0)event(28);++work_short_0;}
    if(advance())set_action_and_finalize(0);
    if((sequence_index==1 || sequence_index==2) &&
       (frame_index==0 || frame_index==4) && !frame_timer) collision_result=0;
    return;
case 409:
    velocity_y-=acceleration_y;
    if(static_cast<unsigned char>(crossed())) {set_action_and_finalize(10);zero_motion();position_y=tenshi_surface(this);return;}
    if(advance())set_action_and_finalize(9);return;
case 410:
    landing();
    if((sequence_index==1 && sequence_time>=16) || (sequence_index==2 && sequence_time>=20)){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==8) {
        collision_result=1;float p[3]={-10.0f,20.0f,4.0f};
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+115.0);
        float x=static_cast<float>(70*facing+static_cast<double>(position_x));
        spawn(801,x,y,direction,1,p,3);counter(200,60);charge_card_gauge(50);
    } return;
case 411:
    landing();
    if((sequence_index==1 && sequence_time>=16) || (sequence_index==2 && sequence_time>=20)){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==8) {
        collision_result=1;float p[3]={-10.0f,20.0f,4.0f};
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+115.0);
        float x=static_cast<float>(70*facing+static_cast<double>(position_x));
        spawn(801,x,y,direction,1,p,3);counter(200,60);charge_card_gauge(50);
    } return;
case 412:
    landing();if(advance())set_action_and_finalize(2);
    if(!sequence_index && !frame_timer && frame_index==6) {
        collision_result=1;ring_801(100.0);owner_fighter->dispatch_character_wave_handle(1);counter(200,60);charge_card_gauge(50);
    }return;
case 414: {
        if(sequence_index==4)landing();
        if((sequence_index==1 && sequence_time>=16) ||
           (sequence_index==2 && sequence_time>=20)) {next_sequence_block();return;}
        if(sequence_index==2 || sequence_index==3) {
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())) {
                select_sequence(4);position_y=tenshi_surface(this);zero_motion();return;
            }
        }
        if(advance())set_action_and_finalize(0);
        if(ENTRY(4)){set_action_and_finalize(9);return;}
        if(!sequence_index && !frame_timer && frame_index==8) {
            collision_result=1;float p[3]={-10.0f,20.0f,4.0f};
            int direction=static_cast<unsigned char>(facing);
            float y=static_cast<float>(position_y+115.0);
            float x=static_cast<float>(70*facing+static_cast<double>(position_x));
            spawn(801,x,y,direction,1,p,3);counter(200,60);charge_card_gauge(50);
        }
        if(sequence_index==3 && !frame_timer && frame_index==2)acceleration_y=0.5f;

        return;
    }
case 415: {
        if(sequence_index==4)landing();
        if((sequence_index==1 && sequence_time>=16) ||
           (sequence_index==2 && sequence_time>=20)) {next_sequence_block();return;}
        if(sequence_index==2 || sequence_index==3) {
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())) {
                select_sequence(4);position_y=tenshi_surface(this);zero_motion();return;
            }
        }
        if(advance())set_action_and_finalize(0);
        if(ENTRY(4)){set_action_and_finalize(9);return;}
        if(!sequence_index && !frame_timer && frame_index==8) {
            collision_result=1;float p[3]={-10.0f,20.0f,4.0f};
            int direction=static_cast<unsigned char>(facing);
            float y=static_cast<float>(position_y+115.0);
            float x=static_cast<float>(70*facing+static_cast<double>(position_x));
            spawn(801,x,y,direction,1,p,3);counter(200,60);charge_card_gauge(50);
        }
        if(sequence_index==3 && !frame_timer && frame_index==2)acceleration_y=0.5f;

        return;
    }
case 416:
    if(sequence_index==1)landing();
    velocity_y-=acceleration_y;
    if(sequence_index<1 && static_cast<unsigned char>(crossed())) {
        select_sequence(1);byte_47f=0;position_y=tenshi_surface(this);zero_motion();return;
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer) {
        if(frame_index==6){collision_result=1;ring_801(120.0);owner_fighter->dispatch_character_wave_handle(1);counter(200,60);charge_card_gauge(50);}
        if(!frame_timer && frame_index==8)acceleration_y=0.5f;
    }return;
case 418:
    landing();if(frame_index>=5)velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.4f));
    if(velocity_x<0.0f)velocity_x=0.0f;
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==4){event(29);landing_slide=0;}return;
case 500: {
    landing();skill_index=0;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(sequence_index || frame_timer || frame_index!=10)return;
    float p[3]={0.0f,15.0f,0.0f};
    spawn(810,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);
    spawn(810,position_x,position_y,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1,p,3);
    effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
    effect(127,position_x,position_y,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),-1);
    counter(200,120);charge_card_gauge(50);layout(10.0f);return;
}
case 501: {
    landing();skill_index=0;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(sequence_index || frame_timer || frame_index!=10)return;
    float p[3]={0.0f,30.0f,0.0f};
    spawn(810,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);
    spawn(810,position_x,position_y,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1,p,3);
    effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
    effect(127,position_x,position_y,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),-1);
    counter(200,120);charge_card_gauge(50);layout(10.0f);return;
}

case 505:
    landing();skill_index=4;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(sequence_index || frame_timer || frame_index!=10)return;
    {
        float p[3];
        double peer_y=opponent->position_y;
        if(tenshi_surface(opponent)>=peer_y) {
            p[0]=0.0f;p[1]=0.0f;p[2]=6.0f;
            spawn(811,opponent->position_x,opponent->position_y,static_cast<unsigned char>(facing),1,p,3);
        }
        for(float n=0.0f;n<22.0f;n=static_cast<float>(n+1.0)) {
            p[0]=static_cast<float>(tenshi_random(360));p[1]=20.0f;p[2]=5.0f;
            spawn(811,static_cast<float>(tenshi_random(40))+n*60.0,
                  20.0-static_cast<float>(tenshi_random(40)),static_cast<unsigned char>(facing),1,p,3);
        }
        for(float n=0.0f;n<14.0f;n=static_cast<float>(n+1.0)) {
            p[0]=static_cast<float>(-static_cast<float>(tenshi_random(90))-45.0);
            p[1]=static_cast<float>(static_cast<float>(tenshi_random(10))+5.0);p[2]=2.0f;
            spawn(811,static_cast<float>(tenshi_random(60))+n*90.0,
                  20.0-static_cast<float>(tenshi_random(40)),static_cast<unsigned char>(facing),1,p,3);
        }
        for(float n=0.0f;n<10.0f;n=static_cast<float>(n+1.0)) {
            p[0]=static_cast<float>(-static_cast<float>(tenshi_random(90))-45.0);
            p[1]=static_cast<float>(static_cast<float>(tenshi_random(8))+4.0);p[2]=3.0f;
            spawn(811,static_cast<float>(tenshi_random(100))+n*120.0,
                  20.0-static_cast<float>(tenshi_random(40)),static_cast<unsigned char>(facing),1,p,3);
        }
        for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)) {
            p[0]=static_cast<float>(-static_cast<float>(tenshi_random(90))-45.0);
            p[1]=static_cast<float>(static_cast<float>(tenshi_random(6))+3.0);p[2]=4.0f;
            spawn(811,static_cast<float>(tenshi_random(120))+n*160.0,
                  20.0-static_cast<float>(tenshi_random(40)),static_cast<unsigned char>(facing),1,p,3);
        }
        effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
        effect(127,position_x,position_y,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),-1);
        counter(200,120);dispatch_character_wave_handle(18);charge_card_gauge(50);layout(10.0f);
    }return;
case 520:
    landing();skill_index=1;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==6) {
        float p[3]={90.0f,30.0f,0.0f};
        spawn(815,static_cast<float>(position_x-static_cast<float>(150*facing)),1000.0f,static_cast<unsigned char>(facing),1,p,3);
        if(skill_level_1>=4) {
            int direction=static_cast<unsigned char>(facing);
            float x=static_cast<float>(150*static_cast<signed char>(direction)+static_cast<double>(position_x));
            spawn(815,x,1000.0f,direction,1,p,3);
        }
        counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(11);
    }return;
case 521:
    landing();skill_index=1;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==6) {
        float p[3]={90.0f,30.0f,0.0f};
        spawn(815,static_cast<float>(static_cast<double>(150*facing)+position_x),1000.0f,static_cast<unsigned char>(facing),1,p,3);
        if(skill_level_1>=4) {
            int direction=static_cast<unsigned char>(facing);
            float x=static_cast<float>(position_x-static_cast<float>(150*static_cast<signed char>(direction)));
            spawn(815,x,1000.0f,direction,1,p,3);
        }
        counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(11);
    }return;
case 525:
    landing();skill_index=5;if(advance())set_action_and_finalize(0);
    if(sequence_index!=0)return;
    if(!frame_timer && frame_index==6) {
        float p[3];
        for(float n=0.0f;n<4.0f;n=static_cast<float>(n+1.0)) {
            p[0]=-n*90.0;p[1]=100.0f;p[2]=0.0f;
            spawn(816,tenshi_cosine(-p[0])*p[1]*facing+position_x,
                  tenshi_sine(-p[0])*(p[1]*0.25)+position_y,static_cast<unsigned char>(facing),1,p,3);
            ++field_834;
        }
        word_82e=static_cast<short>(60*(skill_level_5+2));counter(200,45);charge_card_gauge(50);dispatch_character_wave_handle(16);
    }
    if(frame_index>=6)word_82e=static_cast<short>(60*(skill_level_5+2));
    return;
case 526:
    landing();skill_index=5;if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==6) {
        collision_result=1;word_830=1;counter(200,45);charge_card_gauge(25);dispatch_character_wave_handle(11);
    }return;
case 527:
    landing();skill_index=5;if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==6) {
        collision_result=1;word_830=2;counter(200,60);charge_card_gauge(50);dispatch_character_wave_handle(11);
    }return;
case 540:
    landing();skill_index=2;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==8) {
        float p[3]={-10.0f,20.0f,3.0f};
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+115.0);
        float x=static_cast<float>(70*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(820,x,y,direction,1,p,3);counter(200,120);charge_card_gauge(50);
    }
    if(sequence_index==1 && sequence_time>=30)next_sequence_block();
    else if(sequence_index==2 && sequence_time>=30)next_sequence_block();
    return;


case 541:
    landing();skill_index=2;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==8) {
        float p[3]={-10.0f,20.0f,3.0f};
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+115.0);
        float x=static_cast<float>(70*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(820,x,y,direction,1,p,3);counter(200,120);charge_card_gauge(50);
    }
    if(sequence_index==1 && sequence_time>=30)next_sequence_block();
    else if(sequence_index==2 && sequence_time>=30)next_sequence_block();
    return;
case 542:
    if(sequence_index==2)landing();
    skill_index=2;
    if(sequence_index<2) {
        velocity_y-=acceleration_y;
        double next_y=static_cast<double>(velocity_y)+position_y;
        if(tenshi_surface(this)>=next_y && velocity_y<0.0f) {
            zero_motion();select_sequence(2);position_y=tenshi_surface(this);return;
        }
    }
    if(sequence_index<=1 && !input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(9);
    if(ENTRY(1)){set_action_and_finalize(9);return;}
    if(!sequence_index && !frame_timer && frame_index==6) {
        dispatch_character_wave_handle(7);velocity_x=-4.0f;velocity_y=8.0f;acceleration_y=0.5f;collision_result=1;
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+62.0);
        float x=static_cast<float>(30*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(816,x,y,direction,1,0,0);counter(200,120);charge_card_gauge(50);
    }return;
case 545:
    landing();skill_index=6;if(!input_b)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==8)pair_821();
    if(sequence_index==1 && sequence_time>=12 && (sequence_time>=40 || !work_flag_0)) {
        collision_result=1;next_sequence_block();
    }return;
case 546:
    landing();skill_index=6;if(!input_c)work_flag_0=0;
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==8)pair_821();
    if(sequence_index==1 && sequence_time>=20 && (sequence_time>=120 || !work_flag_0)) {
        collision_result=1;next_sequence_block();
    }return;
case 547: {
        if(sequence_index==4)landing();
        skill_index=6;
        if(!input_b)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(sequence_index==3 && frame_index>=2 && static_cast<unsigned char>(crossed())) {
            zero_motion();position_y=tenshi_surface(this);next_sequence_block();return;
        }
        if(advance())set_action_and_finalize(0);
        if(ENTRY(4))set_action_and_finalize(9);
        if(!sequence_index && !frame_timer && frame_index==8)pair_821();
        if(sequence_index==1 && sequence_time>=12 &&
           (sequence_time>=40 || !work_flag_0)) {
            collision_result=1;next_sequence_block();return;
        }
        if(sequence_index==3 && !frame_timer && frame_index==2)acceleration_y=0.5f;

        return;
    }
case 548: {
        if(sequence_index==4)landing();
        skill_index=6;
        if(!input_c)work_flag_0=0;
        velocity_y-=acceleration_y;
        if(sequence_index==3 && frame_index>=2 && static_cast<unsigned char>(crossed())) {
            zero_motion();position_y=tenshi_surface(this);next_sequence_block();return;
        }
        if(advance())set_action_and_finalize(0);
        if(ENTRY(4))set_action_and_finalize(9);
        if(!sequence_index && !frame_timer && frame_index==8)pair_821();
        if(sequence_index==1 && sequence_time>=20 &&
           (sequence_time>=120 || !work_flag_0)) {
            collision_result=1;next_sequence_block();return;
        }
        if(sequence_index==3 && !frame_timer && frame_index==2)acceleration_y=0.5f;

        return;
    }
case 560:
    landing();skill_index=3;if(!input_c)work_flag_0=0;
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);
    if(ENTRY(3)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==1) {
        counter(200,120);charge_card_gauge(50);velocity_x=10.0f;
        if(skill_level_3>=2)velocity_x=11.5f;if(skill_level_3>=4)velocity_x=13.0f;
        dispatch_character_wave_handle(19);effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
    }
    if(sequence_index==1) {
        if(skill_level_3>=4)dash825();
        float delta=position_x-opponent->position_x;
        float distance=static_cast<float>(fabs(static_cast<double>(delta)));
        if(distance<=200.0f) {
            next_sequence_block();velocity_x=25.0f;effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);return;
        }
        if(sequence_time>=20){select_sequence(3);return;}
    }
    if(sequence_index==2 && !frame_timer) {
        if(frame_index==1)dispatch_character_wave_handle(14);
        if(!frame_timer && frame_index==2 && skill_level_3>=4) {
        float p[3];p[1]=20.0f;p[2]=3.0f;
        for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)) {
            p[0]=static_cast<float>(static_cast<float>(tenshi_random(30))+n*45.0);
            if(p[0]>=0.0f && p[0]<=180.0f) {
                int direction=static_cast<unsigned char>(facing);
                float y=position_y;
                float x=static_cast<float>(150*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(848,x,y,direction,1,p,3);
            } else {
                int direction=static_cast<unsigned char>(facing);
                float y=position_y;
                float x=static_cast<float>(150*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(848,x,y,direction,-1,p,3);
            }
        }
            }
    }
    return;
case 561:
    landing();skill_index=3;if(!input_c)work_flag_0=0;
    if(sequence_index==2){velocity_x=static_cast<float>(velocity_x-0.75);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(sequence_index==3){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);
    if(ENTRY(3)){set_action_and_finalize(0);return;}
    if(!sequence_index && !frame_timer && frame_index==1) {
        counter(200,120);charge_card_gauge(50);velocity_x=15.0f;
        if(skill_level_3>=2)velocity_x=17.0f;if(skill_level_3>=4)velocity_x=19.0f;
        dispatch_character_wave_handle(19);effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
    }
    if(sequence_index==1) {
        if(skill_level_3>=4)dash825();
        float delta=position_x-opponent->position_x;
        float distance=static_cast<float>(fabs(static_cast<double>(delta)));
        if(distance<=200.0f) {
            next_sequence_block();velocity_x=25.0f;effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);return;
        }
        if(sequence_time>=40){select_sequence(3);return;}
    }
    if(sequence_index==2 && !frame_timer) {
        if(frame_index==1)dispatch_character_wave_handle(14);
        if(!frame_timer && frame_index==2 && skill_level_3>=4) {
        float p[3];p[1]=20.0f;p[2]=3.0f;
        for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)) {
            p[0]=static_cast<float>(static_cast<float>(tenshi_random(30))+n*45.0);
            if(p[0]>=0.0f && p[0]<=180.0f) {
                int direction=static_cast<unsigned char>(facing);
                float y=position_y;
                float x=static_cast<float>(150*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(848,x,y,direction,1,p,3);
            } else {
                int direction=static_cast<unsigned char>(facing);
                float y=position_y;
                float x=static_cast<float>(150*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(848,x,y,direction,-1,p,3);
            }
        }
            }
    }
    return;
case 565:
    landing();skill_index=7;if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer) {
        if(frame_index==2){counter(200,120);charge_card_gauge(50);event(29);remaining_hits=1;collision_result=0;}
        if(!frame_timer && frame_index==7){remaining_hits=1;collision_result=0;burst848(100,3.0f);dispatch_character_wave_handle(17);}
    }return;
case 566:
    landing();skill_index=7;
    if(!sequence_index && frame_index>=8 && frame_index<=11) {
        velocity_x=static_cast<float>(velocity_x-4.0);if(velocity_x<0.0f)velocity_x=0.0f;
    }
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer) {
        if(frame_index==2){event(29);counter(200,120);charge_card_gauge(50);remaining_hits=1;collision_result=0;}
        if(!frame_timer) {
            if(frame_index==7){event(29);remaining_hits=1;collision_result=0;velocity_x=20.0f;}
            if(!frame_timer && frame_index==12){remaining_hits=1;collision_result=0;burst848(100,3.0f);dispatch_character_wave_handle(17);}
        }
    }return;
case 567:
    if(sequence_index==5)landing();
    skill_index=7;velocity_y-=acceleration_y;
    {
        double next_y=static_cast<double>(velocity_y)+position_y;
        if(tenshi_surface(this)>=next_y && velocity_y<0.0f && sequence_index<5) {
            select_sequence(5);byte_47f=0;position_y=tenshi_surface(this);zero_motion();return;
        }
    }
    if(sequence_index<2 && !input_c)work_flag_0=0;
    if(sequence_index==2 && frame_index==2 && !frame_timer) {
        float dx=static_cast<float>((opponent->position_x-position_x)*static_cast<double>(facing));
        work_short_2=static_cast<short>(-static_cast<short>(static_cast<int>(tenshi_atan(opponent->position_y-position_y,dx))));
        if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;
        dispatch_character_wave_handle(29);collision_result=1;counter(200,60);charge_card_gauge(50);
        float p[3]={0.0f,0.0f,0.0f};
        if(work_short_4==1)
            spawn(824,48*facing+position_x,position_y+104.0,static_cast<unsigned char>(facing),1,p,3);
        else
            spawn(824,position_x+48*facing,position_y+104.0,static_cast<unsigned char>(facing),1,p,3);
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)) {
        float p[3]={0.0f,0.0f,4.0f};
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+104.0);
        float x=static_cast<float>(position_x-static_cast<float>(48*static_cast<signed char>(direction)));
        spawn(824,x,y,direction,1,p,3);
    }
    if(ENTRY(5)){set_action_and_finalize(9);return;}
    if(sequence_index==1 && sequence_time>10 && (!work_flag_0 || sequence_time>25))next_sequence_block();
    if(sequence_index==3 && sequence_time>40)next_sequence_block();
    if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
    return;

case 599:
    if(work_short_0>0 && frame_index<7 && work_short_0<12) {
        work_short_2=static_cast<short>(tenshi_random_u32()%35u);
        float p[3];
        p[0]=static_cast<float>(-20-work_short_2);
        p[1]=static_cast<float>(static_cast<short>(tenshi_random_u32()%5u+10u));p[2]=0.0f;
        int direction=static_cast<unsigned char>(facing);
        float x=static_cast<float>(20*static_cast<signed char>(direction)*(work_short_0+1)+static_cast<double>(position_x));
        spawn(807,x,position_y,direction,1,p,3);
        p[0]=static_cast<float>(tenshi_random_u32()%360u);p[1]=0.0f;p[2]=1.0f;
        direction=static_cast<unsigned char>(facing);
        x=static_cast<float>(20*static_cast<signed char>(direction)*(work_short_0+1)+static_cast<double>(position_x));
        spawn(801,x,position_y,direction,1,p,3);
        if(work_short_0==1){dispatch_character_wave_handle(0);counter(200,120);}
        ++work_short_0;
    }
    if(advance())set_action_and_finalize(0);
    if(!frame_timer && frame_index==5)work_short_0=1;
    return;
case 600:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer) {
        if(frame_index==8)spell_flash(0,190.0,2);
        if(!frame_timer && frame_index==10) {
            float p[3]={0.0f,10.0f,0.0f};
            spawn(850,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);
            spawn(850,position_x,position_y,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1,p,3);
            effect127_pair();layout(10.0f);
        }
    }return;
case 601:
    landing();texture(2,2);
    if(!sequence_index && collision_result==1) {
        opponent->set_action_and_finalize(102);opponent->zero_motion();next_sequence_block();
        float p[3]={0.0f,4.0f,0.0f};
        float y=static_cast<float>(opponent->position_y+100.0);
        spawn(851,opponent->position_x,y,1,1,p,3);dispatch_character_wave_handle(51);return;
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1))set_action_and_finalize(0);
    if(!sequence_index && !frame_timer) {
        if(frame_index==3)spell_flash(50,110.0,2);
        if(!frame_timer && frame_index==6) {
            float p[3]={0.0f,20.0f,3.0f};burst_payload(p,12.0f,30.0,110,0.0,false,848);
        }
    }
    if(sequence_index==1 && !frame_timer && frame_index==3) {
        forward_hit_quantity(1750,800,1,1);opponent->hit_velocity_x=24.0f;opponent->hit_velocity_y=15.0f;
        opponent->set_action_and_finalize(74);dispatch_character_wave_handle(52);layout(10.0f);opponent->weather_seal_time=900;
    }return;
case 602:
    texture(2,2);
    if((!sequence_index && frame_index<=3) || sequence_index==4)landing();
    if(sequence_index==1) {
        float p[3];
        p[0]=static_cast<float>(static_cast<float>(tenshi_random(60))+80.0);
        p[1]=static_cast<float>(static_cast<float>(tenshi_random(10))+5.0);p[2]=2.0f;
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+166.0);
        float x=static_cast<float>(45*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(852,x,y,direction,1,p,3);
        if(sequence_time%2==0) {
            p[1]=0.5f;p[2]=3.0f;direction=static_cast<unsigned char>(facing);y=static_cast<float>(position_y+166.0);
            x=static_cast<float>(45*static_cast<signed char>(direction)+static_cast<double>(position_x));
            spawn(852,x,y,direction,1,p,3);
        }
        if(sequence_time>=20){next_sequence_block();velocity_y=static_cast<float>(velocity_y*0.25);}
    }
    if(sequence_index==2 || sequence_index==3) {
        velocity_y-=acceleration_y;velocity_x=static_cast<float>(velocity_x-0.25);if(velocity_x<0.0f)velocity_x=0.0f;
        if(static_cast<unsigned char>(crossed())){select_sequence(4);zero_motion();position_y=tenshi_surface(this);return;}
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1))sequence_time=0;
    if(!sequence_index && !frame_timer) {
        if(frame_index==2)spell_flash(-25,160.0,3);
        if(!frame_timer && frame_index==9) {
            float p[3]={0.0f,25.0f,3.0f};
            burst_payload(p,18.0f,20.0,100,0.0,false,848);
            velocity_x=15.0f;velocity_y=35.0f;acceleration_y=0.5f;dispatch_character_wave_handle(50);
            p[2]=4.0f;spawn(852,position_x,position_y,static_cast<unsigned char>(facing),-1,p,3);
        }
    }return;
case 603:
    landing();texture(2,2);if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer) {
        if(frame_index==8)spell_flash(0,190.0,5);
        if(!frame_timer && frame_index==11) {
            float p[3]={0.0f,10.0f,0.0f};
            spawn(853,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);
            effect127_pair();layout(3.0f);dispatch_character_wave_handle(10);
            p[1]=20.0f;p[2]=1.0f;burst_payload(p,8.0f,45.0,0,0.0,false,848);
        }
    }return;
case 604:
    landing();texture(2,2);
    if(work_short_0==1) {
        work_float_0=static_cast<float>(tenshi_random(360));
        float p[3]={static_cast<float>(work_float_0+180.0),300.0f,3.0f};
        spawn(854,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,p,3);
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1))set_action_and_finalize(0);
    if(!sequence_index) {
        if(!frame_timer && frame_index==3){spell_flash(50,110.0,4);work_short_0=1;}
        if(!frame_timer) {
            if(frame_index==4)work_short_0=0;
            if(!frame_timer && frame_index==6) {
                if(g_weather==16) {
                    float p[3]={0.0f,40.0f,0.0f};
                    int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+90.0);
                    float x=static_cast<float>(120*static_cast<signed char>(direction)+static_cast<double>(position_x));
                    spawn(854,x,y,direction,1,p,3);
                } else {
                    float p[3];p[0]=0.0f;g_weather_timer=0;p[1]=60.0f;p[2]=6.0f;
                    int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+90.0);
                    float x=static_cast<float>(120*static_cast<signed char>(direction)+static_cast<double>(position_x));
                    spawn(854,x,y,direction,1,p,3);
                    for(int n=0;n<4;++n) {
                        p[0]=static_cast<float>(tenshi_random(360));p[1]=static_cast<float>(static_cast<float>(tenshi_random(5))+5.0);p[2]=7.0f;
                        direction=static_cast<unsigned char>(facing);y=static_cast<float>(position_y+90.0);
                        x=static_cast<float>(120*static_cast<signed char>(direction)+static_cast<double>(position_x));
                        spawn(854,x,y,direction,1,p,3);
                    }
                }
                // Native mode1 request writes only slot2 at6460EE; slots0/1 are not initialized here.
                float p[3];p[2]=1.0f;
                int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+90.0);
                float x=static_cast<float>(120*static_cast<signed char>(direction)+static_cast<double>(position_x));
                spawn(854,x,y,direction,1,p,3);
                p[1]=20.0f;p[2]=5.0f;burst_payload(p,12.0f,30.0,120,90.0,false,854);
                dispatch_character_wave_handle(55);
            }
        }
    }return;
case 605:
    if((!sequence_index && frame_index<=3) || sequence_index==6)landing();
    texture(2,2);
    if((sequence_index==0 || sequence_index==1) && collision_result) {
        if(++work_short_0>=6){work_short_0=0;collision_result=0;}
    }
    if(sequence_index==1 && sequence_time>=20){next_sequence_block();velocity_y=0.0f;acceleration_y=1.0f;return;}
    if(sequence_index==2 && sequence_time>=30) {
        next_sequence_block();velocity_y=-50.0f;remaining_hits=1;dispatch_character_wave_handle(53);
        float p[3]={0.0f,0.0f,0.0f};spawn(855,position_x,position_y,static_cast<unsigned char>(facing),-1,p,3);return;
    }
    if(sequence_index==3) {
        velocity_y-=acceleration_y;double y=position_y;
        if(tenshi_surface(this)+150.0>=y) {
            zero_motion();layout(20.0f);select_sequence(4);position_y=static_cast<float>(tenshi_surface(this)+150.0);
            float p[3]={0.0f,25.0f,1.0f};
            for(float n=0.0f;n<18.0f;n=static_cast<float>(n+1.0)) {
                p[0]=static_cast<float>(static_cast<float>(tenshi_random(30))+n*20.0);
                if(p[0]>=0.0f && p[0]<=180.0f)
                    spawn(848,static_cast<float>(100*facing+static_cast<double>(position_x)),tenshi_surface(this),static_cast<unsigned char>(facing),1,p,3);
                else
                    spawn(848,static_cast<float>(100*facing+static_cast<double>(position_x)),tenshi_surface(this),static_cast<unsigned char>(facing),-1,p,3);
            }
            dispatch_character_wave_handle(54);return;
        }
    }
    if(sequence_index==4 || sequence_index==5) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){select_sequence(6);zero_motion();position_y=tenshi_surface(this);return;}
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1))sequence_time=0;
    if(!sequence_index && !frame_timer) {
        if(frame_index==2)spell_flash(-25,160.0,3);
        if(!frame_timer && frame_index==9) {
            float p[3]={0.0f,25.0f,3.0f};burst_payload(p,18.0f,20.0,100,0.0,false,848);
            velocity_x=7.0f;velocity_y=35.0f;acceleration_y=0.5f;dispatch_character_wave_handle(50);
        }
    }
    if(sequence_index==4 && !frame_timer && frame_index==5){velocity_x=-5.0f;velocity_y=10.0f;acceleration_y=0.5f;}
    return;
case 606:
    landing();texture(2,2);
    if(sequence_index==1 && sequence_time>=36){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)) {
        layout(10.0f);dispatch_character_wave_handle(57);
        float p[3];
        for(float n=0.0f;n<12.0f;n=static_cast<float>(n+1.0)) {
            p[0]=static_cast<float>(n*30.0);p[1]=30.0f;p[2]=1.0f;
            if(std::sin(p[0])>0.0)
                spawn(856,position_x,position_y,static_cast<unsigned char>(facing),-1,p,3);
            else
                spawn(856,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);
        }
        p[0]=0.0f;p[1]=0.0f;p[2]=0.0f;spawn(856,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);
        p[2]=2.0f;spawn(856,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1,p,3);
        p[2]=3.0f;spawn(856,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,p,3);
    }
    if(!sequence_index && !frame_timer && frame_index==3)spell_flash(-72,178.0,4);
    if(sequence_index>=1)field_838=900;
    return;
case 607:
    texture(2,2);
    if(sequence_index==1){if(g_weather_timer>=5)g_weather_timer-=5;if(sequence_time>=120){next_sequence_block();return;}}
    if(sequence_index==2 && sequence_time>=60){next_sequence_block();return;}
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)) {
        layout(10.0f);dispatch_character_wave_handle(56);
        float p[3]={15.0f,0.0f,3.0f};int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+130.0);
        float x=static_cast<float>(90*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(857,x,y,direction,1,p,3);
    }
    if(!sequence_index && !frame_timer && frame_index==8)spell_flash(-55,220.0,5);
    return;
case 657:
    texture(2,2);
    if(sequence_index==1){if(g_weather_timer>=5)g_weather_timer-=5;if(sequence_time>=120){next_sequence_block();return;}}
    if(sequence_index==2 && sequence_time>=60){next_sequence_block();return;}
    if(sequence_index==3 || sequence_index==4) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())){zero_motion();position_y=tenshi_surface(this);select_sequence(5);return;}
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(1)) {
        layout(10.0f);dispatch_character_wave_handle(56);
        float p[3]={15.0f,0.0f,3.0f};int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+130.0);
        float x=static_cast<float>(90*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(857,x,y,direction,1,p,3);
    }
    if(!sequence_index && !frame_timer && frame_index==8)spell_flash(-55,220.0,5);
    if(sequence_index==3 && !frame_timer && frame_index==1)acceleration_y=0.2f;
    return;
case 695:
    landing();
    if(advance())set_action_and_finalize(0);
    if(!sequence_index && !frame_timer && frame_index==6) {
        event(55);
        effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
        effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
        effect(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
        effect(141,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1);
        effect(142,position_x,position_y,static_cast<unsigned char>(facing),-1);
    }
    return;
case 696:
    landing();
    if(frame_index>5){velocity_x=static_cast<float>(velocity_x-3.0);if(velocity_x<0.0f)velocity_x=0.0f;}
    if(advance())set_action_and_finalize(0);
    if(!frame_timer) {
        if(frame_index==5){velocity_x=15.0f;event(29);landing_slide=0;}
        if(!frame_timer && frame_index==7)velocity_x=0.0f;
    }
    return;
case 710:
    if(sequence_index==1 && sequence_time>=60){next_sequence_block();return;}
    if(advance())set_action_and_finalize(700);
    if(ENTRY(1)) {
        float p[3]={0.0f,0.0f,0.0f};
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+115.0);
        float x=static_cast<float>(80*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(900,x,y,direction,1,p,3);
    }
    return;
case 720:
    switch(sequence_index) {
    case 1:
        velocity_y-=acceleration_y;
        if(sequence_time>=30) {
            float distance=position_x-opponent->position_x;
            if(tenshi_square(distance)<=400.0f){zero_motion();next_sequence_block();}
        }
        break;
    case 3:
        velocity_y=-40.0f;
        if(static_cast<unsigned char>(crossed())) {
            work_short_1=1;work_short_2=static_cast<short>(static_cast<int>(position_x/160.0));
            if(!byte_82c) {
                byte_82c=1;float p[3]={0.0f,0.0f,0.0f};
                for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)) {
                    p[2]=n;spawn(961,static_cast<float>(n*160.0+80.0),0.0f,1,-1,p,3);
                }
            }
            zero_motion();position_y=tenshi_surface(this);layout(5.0f);
            float p[3]={0.0f,20.0f,1.0f};
            burst_payload(p,8.0f,45.0,0,0.0,false,848);next_sequence_block();
        }
        break;
    case 4:position_y=tenshi_surface(this);break;
    }
    if(work_short_1>=1) {
        // Native difficulty dispatch has no fallback definition. Domain audit pending.
        int budget,spread;
        switch(g_battle_difficulty) {
        case 3:budget=500;spread=7;break;
        case 2:budget=375;spread=7;break;
        case 1:budget=250;spread=6;break;
        case 0:budget=150;spread=2;break;
        }
        if(work_short_1%10==1 && work_short_3<=spread) {
            dispatch_character_wave_handle(10);layout(4.0f);
            if(work_short_3==0) samples_7a4[work_short_2]=0.0f;
            else {
                if(work_short_2+work_short_3<=7)samples_7a4[work_short_2+work_short_3]=static_cast<float>(tenshi_random(budget));
                if(work_short_2-work_short_3>=0)samples_7a4[work_short_2-work_short_3]=static_cast<float>(tenshi_random(budget));
            }
            ++work_short_3;
        }
        ++work_short_1;
    }
    if(advance()) {
        flip();
        if(tenshi_random(100)>50u || opponent->health<=0) {
            set_action_and_finalize(701);
            policy_x=static_cast<float>(-5.0-static_cast<float>(tenshi_random(15)));
            policy_y=10.0f;policy_scale=0.6f;
        } else {set_action_and_finalize(720);return;}
    }
    if(!sequence_time) {
        if(ENTRY(1)){flip();velocity_x=policy_x;velocity_y=policy_y;acceleration_y=policy_scale;sequence_time=0;}
        if(ENTRY(2))zero_motion();
    }
    return;
case 730:
    if(sequence_index==1) {
        if(work_short_0%5==0 && work_float_0<=5.0f) {
            float p[3]={work_float_0,0.0f,0.0f};
            spawn(920,(static_cast<double>(static_cast<float>(tenshi_random(100)))+200.0+200.0*work_float_0)*facing+position_x,
                  -100.0f,static_cast<unsigned char>(facing),1,p,3);
            p[0]=static_cast<float>(work_float_0+6.0);p[1]=0.0f;p[2]=0.0f;
            spawn(920,position_x-(static_cast<double>(static_cast<float>(tenshi_random(100)))+200.0+200.0*work_float_0)*facing,
                  -100.0f,static_cast<unsigned char>(facing),1,p,3);work_float_0=static_cast<float>(work_float_0+1.0);
        }
        if(work_short_0>=120){next_sequence_block();return;}
        ++work_short_0;
    }
    if(advance())set_action_and_finalize(731);
    return;
case 731:
    landing();
    if(advance()) {
        flip();set_action_and_finalize(701);
        if(static_cast<unsigned char>(facing)==1) {
            if(position_x>=480.0f)policy_x=static_cast<float>(-5.0-static_cast<float>(tenshi_random(15)));
            else policy_x=static_cast<float>(static_cast<float>(tenshi_random(10))+10.0);
        } else {
            if(position_x<=800.0f)policy_x=static_cast<float>(-5.0-static_cast<float>(tenshi_random(15)));
            else policy_x=static_cast<float>(static_cast<float>(tenshi_random(10))+10.0);
        }
        policy_y=15.0f;policy_scale=0.6f;
    }
    if(!sequence_index && !frame_timer && frame_index==8) {
        float p[3]={-10.0f,20.0f,8.0f};int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+115.0);
        float x=static_cast<float>(70*static_cast<signed char>(direction)+static_cast<double>(position_x));
        spawn(920,x,y,direction,1,p,3);
    }
    if((sequence_index==1 && sequence_time>=180) || (sequence_index==2 && sequence_time>=120))next_sequence_block();
    return;
case 740:
    position_y=tenshi_surface(this);
    if(advance()) {
        if(g_battle_difficulty!=0)set_action_and_finalize(741);else set_action_and_finalize(700);
    }
    if(!sequence_index && !frame_timer && frame_index==10) {
        dispatch_character_wave_handle(10);
        if(!byte_82c) {
            byte_82c=1;float p[3]={0.0f,0.0f,0.0f};
            for(float n=0.0f;n<8.0f;n=static_cast<float>(n+1.0)) {
                p[2]=n;spawn(960,static_cast<float>(n*160.0+80.0),0.0f,1,-1,p,3);
            }
        }
        int start_index=static_cast<int>(position_x/160.0);
        int budget;
        switch(g_battle_difficulty){case 3:budget=350;break;case 2:budget=350;break;case 1:budget=350;break;case 0:budget=250;break;}
        int index=start_index;
        float *height=&samples_7a4[0];
        for(int count=8;count;--count) {
            *height=static_cast<float>(tenshi_random(150));
            work_float_0=static_cast<float>(budget-125*abs(index));
            *height=work_float_0+*height;
            if(*height<0.0f)*height=0.0f;
            ++height;--index;
        }
        if(g_battle_stage!=5 || hand_count!=2)return;
        work_float_1=15.0f;
    }
    if(g_battle_stage==5 && hand_count==2) {
        field_828+=work_float_1;work_float_1=static_cast<float>(work_float_1-1.0);
        if(work_float_1<0.0f)work_float_1=0.0f;
        if(field_828>=800.0f)field_828=800.0f;
        event_owner()->pair(0.0f,field_828);
    }
    return;
case 741:
    position_y=tenshi_surface(this);
    if(sequence_index==1) {
        int interval,duration;float speed;
        switch(g_battle_difficulty) {
        case 3:interval=4;speed=4.5f;duration=120;break;
        case 2:interval=5;speed=4.0f;duration=90;break;
        case 1:interval=7;speed=3.0f;duration=60;break;
        case 0:interval=15;speed=2.0f;duration=60;break;
        }
        if(sequence_time%interval==0) {
            dispatch_character_wave_handle(1);work_float_0=static_cast<float>(work_float_0+20.0);
            float p[3];p[0]=work_float_0;p[1]=static_cast<float>(static_cast<float>(tenshi_random(4))+speed);p[2]=0.0f;
            int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+290.0);
            float x=static_cast<float>(40*static_cast<signed char>(direction)+static_cast<double>(position_x));
            spawn(930,x,y,direction,1,p,3);
            p[0]=static_cast<float>(work_float_0+180.0);p[1]=static_cast<float>(static_cast<float>(tenshi_random(4))+speed);
            direction=static_cast<unsigned char>(facing);y=static_cast<float>(position_y+290.0);
            x=static_cast<float>(40*static_cast<signed char>(direction)+static_cast<double>(position_x));
            spawn(930,x,y,direction,1,p,3);
        }
        if(sequence_time>=duration){next_sequence_block();return;}
    }
    if(sequence_index==2 && sequence_time>=30){next_sequence_block();return;}
    if(advance()){set_action_and_finalize(700);flip();}
    if(ENTRY(1) && !work_short_0){work_short_0=1;sequence_time=0;}
    return;
case 750:
    if(work_short_4==5 && sequence_time%5==0)layout(5.0f);
    if(!sequence_index) {
        if(!sequence_time && !frame_timer && !frame_index) {
            float *height=&samples_7a4[0];
            for(int count=8;count;--count) {
                *height=200.0f;opponent->position_y=200.0f;
                opponent->velocity_y=0.0f;opponent->set_action_and_finalize(0);
                ++height;field_828=200.0f;
            }
        }
        position_y=static_cast<float>(tenshi_surface(this)+200.0);position_x=800.0f;
        if(++work_short_0>=120) {
            samples_7a4[0]=static_cast<float>(samples_7a4[0]-1.0);samples_7a4[1]=static_cast<float>(samples_7a4[1]-1.0);
            samples_7a4[2]=static_cast<float>(samples_7a4[2]-1.0);samples_7a4[3]=static_cast<float>(samples_7a4[3]-1.0);
            samples_7a4[4]=static_cast<float>(samples_7a4[4]-1.0);samples_7a4[5]=static_cast<float>(samples_7a4[5]-1.0);
            samples_7a4[6]=static_cast<float>(samples_7a4[6]-1.0);samples_7a4[7]=static_cast<float>(samples_7a4[7]-1.0);
            field_828=samples_7a4[0];if(field_828<0.0f)field_828=0.0f;
            event_owner()->pair(0.0f,-field_828);
            if(samples_7a4[0]<=0.0f) {
                samples_7a4[0]=0.0f;samples_7a4[1]=0.0f;samples_7a4[2]=0.0f;samples_7a4[3]=0.0f;
                samples_7a4[4]=0.0f;samples_7a4[5]=0.0f;samples_7a4[6]=0.0f;samples_7a4[7]=0.0f;
                next_sequence_block();field_828=0.0f;event_owner()->pair(0.0f,-0.0f);work_short_0=0;return;
            }
        }
        if(work_short_0==120){tenshi_fade_out(0xffffffffu,90);tenshi_play_bgm("data/bgm/st06.ogg");reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)->publish_transition_effect_at_46e130(480.0f);}
    }
    if(sequence_index==1) {
        if(work_float_4>0.0f)work_float_4=static_cast<float>(work_float_4-1.0);
        if(!sequence_time) {
            finalize(-1);byte_655=1;event_owner()->pair_mode(15,1);copy_health();
            control_phase=1;control_step=0;control_count=0;byte_4e9=0;byte_4ec=1;
            control_word_1=0;control_delay=120;control_word_0=0;event(23);work_short_3=1;
        }
        position_y=static_cast<float>(tenshi_surface(this)+200.0);position_x=800.0f;
    }
    if(sequence_index==2) {
        control_delay=240;control_phase=0;work_short_4=0;
        position_y=static_cast<float>(tenshi_surface(this)+200.0);position_x=800.0f;
        if(color_alpha<=252)color_alpha+=3;
        else {color_alpha=255;select_sequence(1);return;}
    }
    if(advance())set_action_and_finalize(700);
    return;
case 770:
    if(advance())set_action_and_finalize(700);
    if(sequence_index || frame_timer || frame_index!=7)return;
    byte_655=1;finalize(-1);
    if(g_battle_stage==5)event_owner()->trigger(14);else texture(2,-1);
    copy_health();control_step=0;control_phase=1;
    control_word_1=0;control_delay=0;control_word_0=0;event(23);
    return;
case 771:
    if(sequence_index==1) {
        if(color_alpha>=3)color_alpha-=3;
        else {color_alpha=0;set_action_and_finalize(750);select_sequence(2);return;}
    }
    if(advance())set_action_and_finalize(700);
    if(ENTRY(1)) {
        byte_655=1;finalize(-1);
        if(g_battle_stage==5)event_owner()->trigger(14);
        copy_health();control_step=0;control_phase=1;control_word_1=0;control_delay=0;control_word_0=0;event(23);
    }
    return;
case 780:
    if(!sequence_index) {
        velocity_y=-5.0f;
        if(static_cast<unsigned char>(crossed())) {
            layout(5.0f);float p[3]={0.0f,20.0f,1.0f};dispatch_character_wave_handle(2);
            burst_payload(p,8.0f,45.0,0,0.0,false,848);
            next_sequence_block();zero_motion();position_y=tenshi_surface(this);return;
        }
        if(!frame_timer && frame_index==5)dispatch_character_wave_handle(50);
    }
    if(sequence_index==2 && sequence_time>=20){next_sequence_block();return;}
    if(advance())set_action_and_finalize(700);
    return;
case 781:
    if(advance())set_action_and_finalize(700);
    if(!sequence_index && !frame_timer && frame_index==11){effect127_pair();layout(10.0f);dispatch_character_wave_handle(10);}
    return;
case 782:
    if(sequence_index==1 && sequence_time>=60){next_sequence_block();return;}
    if(advance())set_action_and_finalize(700);
    if(!sequence_index && !frame_timer && frame_index==9){effect127_pair();layout(10.0f);dispatch_character_wave_handle(12);}
    return;
case 788:
    shared_first(1,640.0f);shared_second(1,static_cast<float>(work_short_0));work_short_0+=4;
    if(work_short_0>=480){work_short_0=480;expiry_flag=1;}
    return;
case 795:
    {
    if(!sequence_index) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
            next_sequence_block();position_y=tenshi_surface(this);zero_motion();layout(5.0f);
            float p[3]={0.0f,20.0f,1.0f};burst_payload(p,8.0f,45.0,0,0.0,false,848);
            dispatch_character_wave_handle(2);
        }
    }
    if(sequence_index==2 || sequence_index==3) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
            zero_motion();position_y=tenshi_surface(this);select_sequence(4);event(30);
            return;
        }
    }
    if(advance())set_action_and_finalize(700);
    if(ENTRY(2)){velocity_y=6.0f;acceleration_y=0.5f;}
    return;
    }
case 797:
    {
    if(!sequence_index) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
            next_sequence_block();position_y=tenshi_surface(this);zero_motion();layout(5.0f);
            float p[3]={0.0f,20.0f,1.0f};burst_payload(p,8.0f,45.0,0,0.0,false,848);
            dispatch_character_wave_handle(2);
        }
    }
    if(sequence_index==2 || sequence_index==3) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
            zero_motion();position_y=tenshi_surface(this);select_sequence(4);event(30);
            position_x=480.0f;
            return;
        }
    }
    if(advance())set_action_and_finalize(0);
    if(ENTRY(2)){velocity_y=6.0f;acceleration_y=0.5f;}
    return;
    }
case 798:
    {
    if(!sequence_index) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
            next_sequence_block();position_y=tenshi_surface(this);zero_motion();layout(5.0f);
            float p[3]={0.0f,20.0f,1.0f};burst_payload(p,8.0f,45.0,0,0.0,false,848);
            dispatch_character_wave_handle(2);
        }
    }
    if(sequence_index==2 || sequence_index==3) {
        velocity_y-=acceleration_y;
        if(static_cast<unsigned char>(crossed())) {
            zero_motion();position_y=tenshi_surface(this);select_sequence(4);event(30);
            position_x=800.0f;
            return;
        }
    }
    if(advance())set_action_and_finalize(700);
    if(ENTRY(2)){velocity_y=6.0f;acceleration_y=0.5f;}
    return;
    }

    default: common_update(); return;
    }
    advance();
}
#undef B
#undef C
#undef S
#undef U
#undef I
#undef F
}
