// Complete manual JP1.06a MarisaObject update hypothesis, 004BBE00.
#include "characters/MarisaObjectUpdate.hpp"
namespace th105 {
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))
#define WAVE(n) owner_348->dispatch_character_wave_handle(n)
#define SPAWN_OWNED(a,x,y,d,l,p,n) owner_348->spawn_owned(a,x,y,d,l,p,n)
#define RETIRE() do { retire(); return; } while(0)
#define MOVE() do { x_ec = facing_104 * velocity_x_f4 + x_ec; y_f0 = velocity_y_f8 + y_f0; } while(0)
#define FINISH() do { if (advance_frame()) retire(); return; } while(0)
void MarisaObjectUpdateView::update_action_state() {
    int count;
switch(action_id_13c) {
// Native primary800:4BBE37, nested phases0..8 at4C7DF4.
case 800: {

    if (state_180 == 5) RETIRE();
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) {
        byte_184 = 1;
        word_364 = 0;
    }
    ++word_364;
    motion_004.set_components(params_340[0], static_cast<float>(params_340[1] + word_364 * 0.2f));
    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -100.0)
        RETIRE();
    switch (sequence_index_13e) {
    case 0: case 1: {
        if (emit_repeated(0,0,4)) RETIRE();
        bool burst = frame_timer_142 > 180 || state_180;
        if (!burst) {
            double y_before_height = y_f0;
            burst = stage_surface_height() >= y_before_height;
        }
        if (burst) {
            WAVE(1);
            retire();
            float packet[3] = {0.0f,0.0f,0.0f};
            for (int count = 0; count < 6; ++count) {
                packet[0] = RF(360);
                packet[2] = 7.0f;
                spawn_unparented(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
            packet[2] = 8.0f;
            spawn_unparented(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        break;
    }
    case 2: case 3: case 4: case 5:
        if (emit_repeated(0,0,3)) RETIRE();
        rotation_12c += 30.0;
        if (time_counter_144 == 10) {
            float packet[3] = {0.0f,0.0f,8.0f};
            SPAWN_OWNED(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            for (int count = 0; count < 4; ++count) {
                packet[0] = RF(360);
                packet[2] = 7.0f;
                spawn_unparented(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
            RETIRE();
        }
        break;
    case 6: {
        if (time_counter_144 > 20) {
            scale_x_11c *= 0.85f;
            scale_y_120 *= 0.85f;
            if (color_a_113 < 10) RETIRE();
            if (time_counter_144 > 10) color_a_113 -= 10;
        } else {
            const double scale_x = (time_counter_144%2)*0.1f+2.0;
            scale_x_11c = static_cast<float>(scale_x);
            scale_y_120 = static_cast<float>(0.1f*(time_counter_144%2)+2.0);
        }
        break;
    }
    case 7:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1] -= 0.4f;
        if (params_340[1] < 0.5) params_340[1] = 0.5f;
        x_ec = facing_104*velocity_x_f4+x_ec;
        y_f0 = velocity_y_f8+y_f0;
        scale_x_11c *= 0.97f;
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 5) RETIRE();
        color_a_113 -= 5;
        color_r_112 -= 5;
        color_g_111 -= 5;
        break;
    case 8:
        scale_x_11c += 0.3f;
        scale_y_120 += 0.3f;
        if (color_a_113 < 20) RETIRE();
        color_a_113 -= 20;
        color_r_112 -= 20;
        color_g_111 -= 20;
        break;
    }
    MOVE();
    FINISH();

// Native801:4BC36A; nested phases0..7 at4C7E18.

}
case 801: {

    switch (sequence_index_13e) {
    case 0: {
        if (state_180==5 || emit_repeated(0,3,5)) RETIRE();
        params_340[1] += 0.5;
        motion_004.set_components(params_340[0],params_340[1]);
        rotation_12c += 10.0;
        const double pulse = lookup_orientation_sine_quantized_abs(static_cast<float>(10*time_counter_144))*0.5;
        const double next_scale = pulse+1.0;
        float scale = static_cast<float>(next_scale);
        scale_x_11c=scale; scale_y_120=scale;
        if (time_counter_144%7==0) {
            float trail[3]={params_340[0],0.0f,2.0f};
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,trail,3);
        }
        if (x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        advance_six(0);
        bool burst = time_counter_144>180 || state_180;
        if (!burst) {
            double y_before_height=y_f0;
            burst=stage_surface_height()>=y_before_height;
        }
        if (burst) {
            WAVE(3);
            retire();
            float packet[3]={0.0f,0.0f,3.0f};
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            for (int count = 0; count < 12; ++count) {
                packet[0]=RF(360);
                packet[1]=static_cast<float>(RF(10)+5.0);
                packet[2]=5.0f;
                spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
            packet[2]=6.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        MOVE();
        break;
    }
    case 1: {
        if (state_180==5 || emit_repeated(0,3,5)) RETIRE();
        params_340[1] += 0.5;
        motion_004.set_components(params_340[0],params_340[1]);
        rotation_12c += 10.0;
        float scale = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(10*time_counter_144))*0.5+1.0);
        scale_x_11c=scale; scale_y_120=scale;
        if (time_counter_144%4==0) {
            float trail[3]={params_340[0],0.0f,2.0f};
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,trail,3);
        }
        if (x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        advance_six(0);
        bool burst = time_counter_144>180 || state_180;
        if (!burst) {
            double y_before_height=y_f0;
            burst=stage_surface_height()>=y_before_height;
        }
        if (burst) {
            WAVE(3);
            retire();
            float packet[3]={0.0f,0.0f,4.0f};
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            for (int count = 0; count < 12; ++count) {
                packet[0]=RF(360);
                packet[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+5));
                packet[2]=5.0f;
                spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
            packet[2]=7.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        MOVE();
        break;
    }
    case 2:
        scale_x_11c+=0.1f; scale_y_120+=0.1f;
        if (color_a_113<=20) RETIRE();
        color_a_113-=20; color_r_112-=20; color_b_110-=20;
        break;
    case 3:
        if (frame_index_140>0) {
            scale_x_11c*=0.85f; scale_y_120*=0.85f;
            if (color_a_113<10) RETIRE();
            if (frame_timer_142>10) {
                color_a_113-=10;
                if (color_g_111>=20) { color_g_111-=20; color_r_112-=20; }
            }
        } else {
            if (state_180==6) { state_180=0; ++byte_184; }
            if (state_180) {
                if (++word_368>5) { word_368=0; state_180=0; }
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
            if (!byte_184) { frame_timer_142=0; frame_index_140=1; }
        }
        break;
    case 4:
        if (frame_index_140>0) {
            scale_x_11c*=0.85f; scale_y_120*=0.85f;
            if (color_a_113<10) RETIRE();
            if (frame_timer_142>10) {
                color_a_113-=10;
                if (color_g_111>=20) { color_g_111-=20; color_r_112-=20; }
            }
        } else {
            if (state_180==6) { state_180=0; ++byte_184; }
            if (state_180) {
                if (++word_368>10) { word_368=0; state_180=0; }
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
            if (!byte_184) { frame_timer_142=0; frame_index_140=1; }
        }
        break;
    case 5:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.4f;
        if (params_340[1]<0.5) params_340[1]=0.5f;
        MOVE();
        scale_x_11c*=0.97f; scale_y_120=scale_x_11c;
        if (color_a_113<5) RETIRE();
        color_a_113-=5; color_r_112-=5; color_g_111-=5;
        break;
    case 6: case 7:
        scale_x_11c+=0.3f; scale_y_120+=0.3f;
        if (color_a_113<20) RETIRE();
        color_a_113-=20;
        break;
    }
    if (advance_frame()) retire();
    if (sequence_index_13e>2 && frame_timer_142==0) retire();
    return;

// Primary802:4BCD47, five nested phases; owner348 is receiver of465190/45C030.

}
case 802: {

    if (state_180==5) RETIRE();
    switch (sequence_index_13e) {
    case 0: {
        if (emit_repeated(0,4,5)) RETIRE();
        rotation_12c+=12.0;
        velocity_y_f8-=0.85f;
        if (x_ec>1380.0f || x_ec<-100.0) RETIRE();
        int burst=state_180;
        if (!burst) {
            double y_before_height=y_f0;
            burst=stage_surface_height()>=y_before_height;
        }
        if (burst) {
            retire();
            float packet[3]={0.0f,0.0f,1.0f};
            WAVE(3);
            SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            for (count = 0; count < 8; ++count) {
                packet[0]=static_cast<float>(mt19937_next_u32()%360u);
                packet[2]=2.0f;
                SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
            for (count = 0; count < 8; ++count) {
                packet[0]=static_cast<float>(mt19937_next_u32()%360u);
                packet[2]=3.0f;
                SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
            packet[2]=4.0f;
            SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            return;
        }
        break;
    }
    case 1:
        if(frame_index_140>0) {
            scale_x_11c*=0.85f;scale_y_120*=0.85f;
            if(color_a_113<10) RETIRE();
            if(time_counter_144>10) color_a_113-=10;
        } else {
            if(state_180==6) {state_180=0;++byte_184;}
            if(state_180) {
                if(++word_368>5) {word_368=0;state_180=0;}
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
            if(!byte_184) {frame_timer_142=0;frame_index_140=1;}
        }
        break;
    case 2:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.75;
        if(params_340[1]<0.25) params_340[1]=0.25f;
        field_370*=0.995f;
        rotation_12c=field_370+rotation_12c;
        scale_x_11c*=1.005f;scale_y_120=scale_x_11c;
        if(color_a_113<5) RETIRE();
        color_a_113-=5;
        if(color_r_112>=10) {color_r_112-=10;color_g_111-=10;}
        break;
    case 3:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.25;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        field_370*=0.995f;
        rotation_12c=field_370+rotation_12c;
        scale_x_11c*=0.97f;scale_y_120=scale_x_11c;
        if(color_a_113<5) RETIRE();
        color_a_113-=5;
        if(color_r_112>=10) {color_r_112-=10;color_g_111-=10;}
        break;
    case 4:
        scale_x_11c+=0.5;scale_y_120+=0.5;
        if(color_a_113<25) RETIRE();
        color_a_113-=25;
        break;
    }
    MOVE();FINISH();

}
case 803: {

    if(sequence_index_13e==0 || sequence_index_13e==1) {
        if(word_364%3==0) state_180=0;

        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 40; ++count)
                emit_effect(201,static_cast<float>(RF(15)+(static_cast<double>(30*count*facing_104)+x_ec)),y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        if(owner_348->action_id_13c==411 && owner_348->sequence_index_13e<5) {
            x_ec=static_cast<float>(44*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+85.0);
        } else if(owner_348->action_id_13c==415 && owner_348->sequence_index_13e<5) {
            x_ec=static_cast<float>(48*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+104.0);
        } else select_sequence(2);
        ++word_364;
    }
    if(sequence_index_13e==2) {
        byte_184=0;
        scale_y_120*=0.8f;
        scale_x_11c+=0.1f;
        if(time_counter_144==40) RETIRE();
    }
    FINISH();

}
case 804: {

    if(sequence_index_13e==0) {
        motion_004.set_components(params_340[0],params_340[1]);
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0+=velocity_y_f8;
        float scale=static_cast<float>(RF(60)*static_cast<double>(0.01f)+0.7f);
        scale_x_11c=scale;scale_y_120=scale;
        if(state_180==6) {state_180=0;++byte_184;}
        int land=state_180;
        if(!land) {
            double y_before_height=static_cast<double>(velocity_y_f8)+y_f0;
            land=stage_surface_height()>=y_before_height;
        }
        if(land) {
            next_sequence_block();
            scale_x_11c=2.0f;scale_y_120=2.0f;
            return;
        }
    }
    if(sequence_index_13e==1) {
        ++word_364;
        scale_x_11c*=0.85f;scale_y_120=scale_x_11c;
        if(color_a_113<10) RETIRE();
        color_a_113-=10;
    }
    if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
    FINISH();


}
case 810: {

    motion_004.set_components(params_340[0],params_340[1]);
    params_340[1]-=0.5;
    if(params_340[1]<0.0) params_340[1]=0.0f;
    rotation_12c+=8.0;
    if(color_a_113<=10) RETIRE();
    color_a_113-=10;
    if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
    MOVE();FINISH();

}
case 811: {

    switch(sequence_index_13e) {
    case 0:
        if(state_180==5 || emit_repeated(1,3,7)) RETIRE();
        advance_six(0);
        if(time_counter_144>0 && time_counter_144%5==0 && time_counter_144<=10) {
            for (count = 0; count < 6; ++count) {
                float packet[3];
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(811,static_cast<float>(20*time_counter_144*facing_104+x_ec),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
        }
        if(time_counter_144<=120 && byte_184>0) {MOVE();}
        else {next_sequence_block();return;}
        break;
    case 1:
        params_340[1]*=0.9f;
        motion_004.set_components(params_340[0],params_340[1]);
        MOVE();
        break;
    case 2:
        scale_x_11c+=field_370;scale_y_120=scale_x_11c;
        field_370-=0.2f;
        if(field_370<=static_cast<double>(0.1f)) field_370=0.1f;
        if(time_counter_144>10) {
            if(color_a_113<=8) RETIRE();
            color_a_113-=8;color_r_112-=8;color_g_111-=8;
        }
        break;
    case 3:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;
        if(params_340[1]<0.0) params_340[1]=0.0f;
        scale_x_11c*=0.95f;scale_y_120=scale_x_11c;
        if(static_cast<double>(time_counter_144)>params_340[3]) {
            if(color_a_113<=15) RETIRE();
            color_a_113-=15;color_r_112-=15;color_g_111-=15;
        }
        MOVE();
        break;
    case 4:
        scale_x_11c+=field_370;scale_y_120=scale_x_11c;
        field_370-=0.2f;
        if(field_370<=static_cast<double>(0.1f)) field_370=0.1f;
        if(color_a_113<=20) RETIRE();
        color_a_113-=20;color_r_112-=20;color_g_111-=20;
        break;
    case 5:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(velocity_y_f8*0.25+y_f0);
        scale_x_11c+=0.01f;scale_y_120+=0.01f;
        if(color_a_113<10) RETIRE();
        color_a_113-=10;
        if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
        break;
    }
    if(advance_frame()) retire();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
    return;

}
case 812: {

    switch(sequence_index_13e) {
    case 1: {
        short owner_action=owner_348->action_id_13c;
        if(owner_action!=510 && owner_action!=511 && owner_action!=512 && owner_action!=513) RETIRE();
        double cosine=lookup_orientation_cosine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0));
        x_ec=static_cast<float>(cosine*static_cast<float>(58*facing_104)+owner_348->x_ec);
        double y_offset=lookup_orientation_sine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0))*58.0;
        y_f0=static_cast<float>(y_offset+(owner_348->y_f0+100.0));
        rotation_12c=owner_348->rotation_12c;
        if(owner_348->sequence_index_13e!=1) RETIRE();
        break;
    }
    case 0: {
        short owner_action=owner_348->action_id_13c;
        if(owner_action!=510 && owner_action!=511 && owner_action!=512 && owner_action!=513) RETIRE();
        double cosine=lookup_orientation_cosine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0));
        x_ec=static_cast<float>(cosine*static_cast<float>(58*facing_104)+owner_348->x_ec);
        double y_offset=lookup_orientation_sine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0))*58.0;
        y_f0=static_cast<float>(y_offset+(owner_348->y_f0+100.0));
        rotation_12c=owner_348->rotation_12c;
        float packet[3];
        packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%60u)+static_cast<double>(rotation_12c)-30.0);
        float speed=static_cast<float>(RF(150)*static_cast<double>(0.1f));
        packet[1]=static_cast<float>(speed+10.0);
        packet[2]=static_cast<float>(mt19937_next_u32()&3u);
        spawn_unparented(810,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        if(state_180==6) {++byte_184;state_180=0;}
        if(state_180) {
            owner_348->state_180=state_180;
            if(++word_364>=10) {state_180=0;word_364=0;}
        }
        if(owner_348->sequence_index_13e!=1) RETIRE();
        break;
    }
    }
    if(owner_348->word_186==0) {FINISH();}
    return;


}
case 817: {

    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 7; ++count)
                emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            for (count = 0; count < 3; ++count)
                emit_effect(200,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        if(state_180==6) {state_180=0;++byte_184;}
        if(time_counter_144%3==0) {
            float trail[3];
            trail[0]=static_cast<float>(RF(30)-15.0+params_340[0]+180.0);
            trail[1]=static_cast<float>(RF(15)+15.0);
            trail[2]=5.0f;
            spawn_unparented(817,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,trail,3);
        }
        if(time_counter_144<15 && byte_184>0) {
            params_340[1]*=0.9f;
            motion_004.set_components(params_340[0],params_340[1]);
            MOVE();
            break;
        }
        WAVE(31);
        float packet[3];packet[0]=0.0f;packet[1]=0.0f;
        packet[2]=owner_348->byte_60d>=4?6.0f:1.0f;
        spawn_unparented(817,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        packet[2]=2.0f;
        spawn_unparented(817,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        for (count = 0; count < 6; ++count) {
            packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
            packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
            packet[2]=5.0f;
            if(packet[0]<0.0) word_364=1;else word_364=-1;
            SPAWN_OWNED(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
        }
        RETIRE();
    }
    case 1: case 6:
        if(byte_184>0 && time_counter_144<=20*((owner_348->byte_60d>=4)+3)) {
            if(state_180==6) {state_180=0;++byte_184;}
            if(state_180) {
                if(++word_364>=10) {word_364=0;state_180=0;}
            }
        } else {
            byte_184=0;
            scale_x_11c+=0.02f;scale_y_120=scale_x_11c;
            if(color_a_113<=10) RETIRE();
            color_a_113-=10;
            if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
        }
        break;
    case 2:
        scale_x_11c+=0.25;scale_y_120=scale_x_11c;
        if(color_a_113<=20) RETIRE();
        color_a_113-=20;color_r_112-=20;color_g_111-=20;
        break;
    case 5: {
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        double cosine=lookup_orientation_cosine_quantized_abs(-params_340[0]);
        x_ec=static_cast<float>(cosine*(static_cast<double>(facing_104)*velocity_x_f4)+x_ec);
        double sine=lookup_orientation_sine_quantized_abs(-params_340[0]);
        y_f0=static_cast<float>(sine*(velocity_y_f8*0.25)+y_f0);
        scale_x_11c+=0.01f;scale_y_120+=0.01f;
        if(color_a_113<10) RETIRE();
        color_a_113-=10;
        if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
        break;
    }
    }
    if(advance_frame()) retire();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
    return;


}
case 820: {

    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0: case 1: {
        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150 && sequence_index_13e==0) {
            for (count = 0; count < 10; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            for (count = 0; count < 5; ++count) emit_effect(200,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        rotation_12c+=8.0;
        if(sequence_index_13e==0) velocity_y_f8-=0.5;
        if(x_ec>1380.0f || x_ec<-100.0) RETIRE();
        if(time_counter_144%3==0) {
            float trail[3];
            trail[0]=static_cast<float>(mt19937_next_u32()%360u);
            trail[1]=5.0f;
            trail[2]=static_cast<float>(mt19937_next_u32()&3u);
            spawn_unparented(810,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,trail,3);
        }
        double y_before_height=y_f0;
        if(stage_surface_height()>=y_before_height) {
            velocity_x_f4=0.0f;velocity_y_f8=0.0f;
            float packet[3]={0.0f,0.0f,4.0f};
            emit_effect(127,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1);
            emit_effect(127,x_ec,y_f0,static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)),-1);
            packet[2]=8.0f;
            if(owner_348->byte_606>=2) packet[2]=9.0f;
            if(owner_348->byte_606>=4) packet[2]=10.0f;
            SPAWN_OWNED(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=6.0f;
            SPAWN_OWNED(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            WAVE(8);
            for (count = 0; count < 6; ++count) {
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+25.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
            RETIRE();
        }
        MOVE();
        break;
    }
    case 2:
        if(time_counter_144==5 && owner_348->byte_606>=1) {
            float packet[3];
            packet[0]=0.0f;packet[1]=0.0f;packet[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            WAVE(8);
            for (count = 0; count < 6; ++count) {
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,static_cast<float>(x_ec-100.0),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
            packet[0]=0.0f;packet[1]=0.0f;packet[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            WAVE(8);
            for (count = 0; count < 6; ++count) {
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,static_cast<float>(x_ec+100.0),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
        }
        if(time_counter_144==10 && owner_348->byte_606>=4) {
            float packet[3];
            packet[0]=0.0f;packet[1]=0.0f;packet[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            WAVE(8);
            for (count = 0; count < 6; ++count) {
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,static_cast<float>(x_ec-200.0),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
            packet[0]=0.0f;packet[1]=0.0f;packet[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            WAVE(8);
            for (count = 0; count < 6; ++count) {
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,static_cast<float>(x_ec+200.0),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
        }
        if(time_counter_144==10) RETIRE();
        break;
    case 3:
        if(time_counter_144>0 && time_counter_144%5==0 && time_counter_144<=60) {
            float packet[3];
            packet[0]=0.0f;packet[1]=0.0f;packet[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            WAVE(8);
            for (count = 0; count < 6; ++count) {
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
            packet[0]=0.0f;packet[1]=0.0f;packet[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-20*time_counter_144*facing_104),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-20*time_counter_144*facing_104),y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            WAVE(1);
            for (count = 0; count < 6; ++count) {
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet[2]=5.0f;
                if(packet[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,static_cast<float>(x_ec-20*time_counter_144*facing_104),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet,3);
            }
        }
        break;
    case 4:
        if(frame_index_140>=2) {
            scale_x_11c*=0.9f;scale_y_120*=0.9f;
            if(color_a_113<10) RETIRE();
            if(frame_timer_142>10) {
                color_a_113-=10;
                if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
            }
        } else {
            if(state_180==6) {state_180=0;++byte_184;}
            if(state_180) {
                if(++word_368>10) {word_368=0;state_180=0;}
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(1.0+0.1f*(time_counter_144%2));
        }
        break;
    case 5:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(velocity_y_f8*0.25+y_f0);
        scale_x_11c+=0.01f;scale_y_120+=0.01f;
        if(color_a_113<10) RETIRE();
        color_a_113-=10;
        if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
        break;
    case 6:
        scale_x_11c+=0.4f;scale_y_120+=0.4f;
        if(color_a_113<30) RETIRE();
        color_a_113-=30;color_r_112-=30;color_g_111-=30;
        break;
    case 7: {
        if(!related_34c) RETIRE();

        x_ec=related_34c->x_ec;
        y_f0=related_34c->y_f0;
        if(related_34c->sequence_index_13e>=2) RETIRE();
        break;
    }
    case 8: case 9: case 10:
        if(frame_index_140>=2) {
            scale_x_11c*=0.8f;scale_y_120*=0.8f;
            if(color_a_113<10) RETIRE();
            if(frame_timer_142>4) {
                color_a_113-=10;
                if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
            }
        } else {
            advance_six(0);advance_phase(10);
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(1.0+0.1f*(time_counter_144%2));
        }
        break;
    }
    if(advance_frame()) retire();
    if(sequence_index_13e>0 && sequence_index_13e<7 && frame_timer_142==0) retire();
    return;


}
case 821: {

    if(sequence_index_13e==0) {
        if(emit_repeated(0,3,7)) RETIRE();
        velocity_y_f8-=1.0;
        double next_y=static_cast<double>(velocity_y_f8)+y_f0;
        if(stage_surface_height()>=next_y) {
            select_sequence(3);
            velocity_y_f8=0.0f;velocity_x_f4=0.0f;y_f0=0.0f;
            return;
        }
        rotation_12c+=8.0;
        y_f0+=velocity_y_f8;
        x_ec=facing_104*velocity_x_f4+x_ec;
    }
    if(sequence_index_13e==3) {
        signed char level=owner_348->byte_60a;
        int limit=2;
        if(level>=2) limit=3;
        if(level>=4) ++limit;
        if(time_counter_144%6==0 && word_364<=limit) {
            WAVE(27);
            float packet[2]={5.0f,9.0f};
            if(owner_348->byte_60a>=2) packet[1]=11.0f;
            if(owner_348->byte_60a>=3) packet[1]=13.0f;
            if(owner_348->byte_60a>=4) packet[1]=18.0f;
            spawn_unparented(821,static_cast<float>(20*time_counter_144*facing_104+x_ec),y_f0,static_cast<unsigned char>(facing_104),1,packet,2);
            ++word_364;
        }
        if(word_364>limit) RETIRE();
    }
    if(sequence_index_13e==5) {
        velocity_y_f8-=0.15f;
        if(frame_index_140==1) velocity_y_f8*=0.95f;
        if(velocity_y_f8<=0.5) velocity_y_f8=0.5f;
        float scale=static_cast<float>(static_cast<double>(0.9f)-0.1f*(time_counter_144%3));
        scale_x_11c=scale;scale_y_120=scale;
        advance_six(0);
        if(time_counter_144>=15) {
            velocity_y_f8-=0.2f;
            if(velocity_y_f8<=0.5) velocity_y_f8=0.5f;
            byte_184=0;
            if(color_a_113<=10) RETIRE();
            color_a_113-=10;color_r_112-=10;color_g_111-=10;
        }
        if(time_counter_144%3==0 && time_counter_144<20) {
            float packet[1]={6.0f};
            spawn_unparented(821,static_cast<float>(RF(60)+static_cast<double>(x_ec)-30.0),static_cast<float>(RF(60)+static_cast<double>(y_f0)-30.0),static_cast<unsigned char>(facing_104),1,packet,1);
        }
        y_f0+=velocity_y_f8;
    }
    if(sequence_index_13e==6) {
        scale_x_11c*=0.98f;scale_y_120=scale_x_11c;
        if(color_a_113<=10) RETIRE();
        color_a_113-=10;color_r_112-=10;color_g_111-=10;
        velocity_y_f8+=0.05f;y_f0=velocity_y_f8+y_f0;
    }
    if(sequence_index_13e==7) {
        scale_x_11c+=0.1f;scale_y_120=0.1f+scale_y_120;
        if(color_a_113<=10) RETIRE();
        color_a_113-=10;color_r_112-=10;color_g_111-=10;
    }
    if(sequence_index_13e==8) {
        scale_x_11c=0.05f+scale_x_11c;scale_y_120=scale_x_11c;
        if(color_a_113<=8) RETIRE();
        color_a_113-=8;color_r_112-=8;color_g_111-=8;
    }
    FINISH();


}
case 822: {

    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0:case 1:case 2:case 3:case 4:case 5: {
        if(word_364<=4) {
            if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) word_364=5;
            if(owner_348->action_id_13c==550 || owner_348->action_id_13c==551) {
                if(owner_348->frame_index_140==0) word_364=5;
            } else if(owner_348->action_id_13c>=500 && owner_348->action_id_13c<=799) word_364=5;
        }
        short state=word_364;
        if(state==0) {
            if(word_366==0) WAVE(32);
            velocity_x_f4=15.0f;velocity_y_f8=0.0f;
            if(word_366%4==0) {
                float packet[3]={0.0f,0.0f,13.0f};
                spawn_unparented(822,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1,packet,3);
            }
            if(++word_366>=10) {
                word_364=1;word_366=0;velocity_x_f4=0.0f;velocity_y_f8=0.0f;
            }
        }
        else if(state==1) {
            if(++word_366>=15) {word_366=0;word_364=2;}
        }
        else if(state==2) {
            if(word_366==0) WAVE(32);
            motion_004.set_components(params_340[0],params_340[1]);
            if(word_366%4==0) {
                float packet[3]={0.0f,0.0f,13.0f};
                spawn_unparented(822,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1,packet,3);
            }
            if(++word_366>=10) {
                word_364=3;word_366=0;velocity_x_f4=0.0f;velocity_y_f8=0.0f;
            }
        }
        else if(state==3) {
            if(++word_366>=60) {word_366=0;word_364=4;}
        }
        else if(state==4) {
            int level=owner_348->byte_60e;
            if(word_366%(2*(10-level))==0 && word_368<level+2) {
                ++word_368;
                WAVE(33);
                float packet[3];
                packet[0]=-atan2_degrees(static_cast<float>(target_170->y_f0-y_f0+100.0),static_cast<float>((target_170->x_ec-x_ec)*facing_104));
                packet[1]=10.0f;packet[2]=6.0f;
                spawn_unparented(822,static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*50.0*facing_104+x_ec),static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*50.0+y_f0),static_cast<unsigned char>(facing_104),-1,packet,3);
            }
            if(word_366==120) {word_364=5;word_366=0;return;}
            ++word_366;
        }
        else if(state==5) {
            if(color_a_113<12) RETIRE();
            color_a_113-=12;
        }
        break;
    }
    case 6: {
        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 10; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            for (count = 0; count < 5; ++count) emit_effect(200,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        if(state_180==6 && ++word_384<=5) {++byte_184;state_180=0;}
        if(state_180) {
            float packet[3]={0.0f,0.0f,9.0f};
            spawn_unparented(822,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=11.0f;
            spawn_unparented(822,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            for (count = 0; count < 6; ++count) {
                packet[0]=RF(360);packet[1]=static_cast<float>(RF(15)+10.0);packet[2]=10.0f;
                spawn_unparented(822,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
            RETIRE();
        }
        motion_004.set_components(params_340[0],params_340[1]);
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1280.0 || y_f0<-200.0) RETIRE();
        break;
    }
    case 7:
        scale_x_11c+=0.1f;scale_y_120*=0.95f;
        if(color_a_113>=10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        break;
    case 8:case 11:
        scale_x_11c+=0.1f;scale_y_120=scale_x_11c;
        if(color_a_113>=10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        break;
    case 9:
        scale_x_11c*=0.95f;scale_y_120=scale_x_11c;
        if(color_a_113<30) RETIRE();
        color_a_113-=30;color_r_112-=30;color_g_111-=30;
        break;
    case 10: {

        scale_x_11c*=0.95f;scale_y_120+=0.15f;
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]*=0.9f;
        if(color_a_113>=20) {color_a_113-=20;color_r_112-=20;color_g_111-=20;} else RETIRE();
        break;
    }
    case 12: {
        if(!related_34c) RETIRE();

        x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;
        float scale=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3.0))*static_cast<double>(0.2f)+1.0);
        scale_x_11c=scale;scale_y_120=scale;
        unsigned char color=static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6.0))*127.0+127.0);
        color_r_112=static_cast<unsigned char>(color);color_g_111=static_cast<unsigned char>(color);
        if(related_34c->word_364==5) {
            if(color_a_113<20) RETIRE();
            color_a_113-=20;
        }
        break;
    }
    case 13:
        scale_x_11c+=0.1f;scale_y_120=scale_x_11c;
        if(color_a_113>=20) {color_a_113-=20;color_r_112-=20;color_g_111-=20;} else RETIRE();
        break;
    }
    MOVE();FINISH();


}
case 825: {

    switch(sequence_index_13e) {
    case 0:case 1:case 2:case 3: {
        if(state_180==5) RETIRE();
        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 4; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }

        rotation_12c+=8.0;
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[0]*=0.98f;params_340[1]+=0.75;
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        if(frame_timer_142<=45 && state_180==0) {MOVE();FINISH();}
        float packet[3]={0.0f,0.0f,7.0f};
        spawn_unparented(825,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        select_sequence(6);
        return;
    }
    case 4: {
        if(time_counter_144%8!=0) {
            float packet[3]={0.0f,0.0f,5.0f};
            spawn_parented(810,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }

        if(owner_348->action_id_13c<=559 || owner_348->action_id_13c>=564) RETIRE();
        if(owner_348->action_id_13c==560 || owner_348->action_id_13c==561) {
            if(owner_348->sequence_index_13e>=4) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-24*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+95.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-12*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(18*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(36*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(38*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(38*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+85.0);
            }
        }
        if(owner_348->action_id_13c==562 || owner_348->action_id_13c==563) {
            if(owner_348->sequence_index_13e>=4) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-23*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+107.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-21*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+96.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(15*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+95.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(45*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+105.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(47*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+103.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(47*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+103.0);
            }
        }
        scale_x_11c=static_cast<float>((time_counter_144%2)*static_cast<double>(0.2f)+0.9f);
        scale_y_120=scale_x_11c;
        break;
    }
    case 5:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        scale_x_11c+=0.4f;scale_y_120=scale_x_11c;
        if(color_a_113>=30) color_a_113-=30; else RETIRE();
        break;
    case 6:
        scale_x_11c*=0.8f;scale_y_120=scale_x_11c;
        if(time_counter_144>=30) RETIRE();
        break;
    case 7:
        scale_x_11c+=0.4f;scale_y_120=scale_x_11c;
        if(color_a_113>=30) color_a_113-=30; else RETIRE();
        break;
    }
    FINISH();


}
case 826: {

    if(sequence_index_13e==0 || sequence_index_13e==1 || sequence_index_13e==6 || sequence_index_13e==7) {
        if(word_364%3==0) state_180=0;
        if(word_364%6==0) {
            float packet[3]={0.0f,0.0f,3.0f};
            spawn_parented(826,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }

        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 40; ++count)
                emit_effect(201,static_cast<float>(RF(15)+(static_cast<double>(30*count*facing_104)+x_ec)),y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        if((owner_348->action_id_13c==565 || owner_348->action_id_13c==566) && owner_348->sequence_index_13e<4) {
            x_ec=static_cast<float>(44*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+85.0);
        } else if((owner_348->action_id_13c==567 || owner_348->action_id_13c==568) && owner_348->sequence_index_13e<4) {
            x_ec=static_cast<float>(48*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+104.0);
        } else {
            if(sequence_index_13e<2) select_sequence(2);else select_sequence(8);
            return;
        }
        ++word_364;
    }
    if(sequence_index_13e==2 || sequence_index_13e==8) {
        byte_184=0;scale_y_120*=0.8f;scale_x_11c+=0.1f;
        if(time_counter_144==40) RETIRE();
    }
    if(sequence_index_13e==3) {
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        scale_x_11c+=0.3f;scale_y_120=scale_x_11c;
        if(color_a_113<20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==4) {
        if(time_counter_144%8!=0) {
            float packet[3]={0.0f,0.0f,5.0f};
            spawn_parented(826,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }

        if(owner_348->action_id_13c<=564 || owner_348->action_id_13c>=569) RETIRE();
        if(owner_348->action_id_13c==565 || owner_348->action_id_13c==566) {
            if(owner_348->sequence_index_13e>=4) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-24*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+95.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-12*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(18*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(36*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(38*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(38*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+85.0);
            }
        }
        if(owner_348->action_id_13c==567 || owner_348->action_id_13c==568) {
            if(owner_348->sequence_index_13e>=4) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-23*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+107.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-21*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+96.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(15*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+95.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(45*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+105.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(47*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+103.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(47*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+103.0);
            }
        }
        scale_x_11c=static_cast<float>((time_counter_144%2)*static_cast<double>(0.2f)+0.9f);
        scale_y_120=scale_x_11c;
    }
    if(sequence_index_13e==5) {
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        scale_x_11c+=0.4f;scale_y_120=scale_x_11c;
        if(color_a_113>=30) color_a_113-=30; else RETIRE();
    }
    FINISH();


}
case 827: {

    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        if(time_counter_144==0) replace_secondary(989,5.0f,30,1,2);
        params_340[0]-=1.5;velocity_x_f4=params_340[0];
        double cosine=lookup_orientation_cosine_quantized_abs(field_370);
        velocity_y_f8=static_cast<float>(cosine*params_340[1]);
        field_370+=10.0;
        if(field_370>180.0) {
            velocity_x_f4=0.0f;velocity_y_f8=0.0f;color_a_113=0;
            if(!(field_374>=20.0)) RETIRE();
            set_secondary_alpha(static_cast<unsigned char>(field_374));
            field_374-=20.0;
        } else {
            if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
                for (count = 0; count < 4; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
                RETIRE();
            }
        }
        x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
        break;
    }
    case 1:
        if(scale_x_11c<1.0) {
            scale_x_11c+=0.2f;
            if(scale_x_11c>=1.0) {scale_x_11c=1.0f;byte_184=4;}
            scale_y_120=scale_x_11c;
            break;
        }
        advance_six(0);
        if(state_180) {
            if(word_364<3) ++word_364;
            else {word_364=0;state_180=0;}
        }
        if(time_counter_144<45 && byte_184>0) {
            float packet[3];
            packet[0]=RF(360);
            float speed=static_cast<float>(RF(250)*static_cast<double>(0.01f));
            packet[1]=static_cast<float>(speed+10.0);
            packet[2]=5.0f;
            spawn_unparented(827,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            break;
        }
        byte_184=0;
        if(color_a_113>=10) color_a_113-=10; else RETIRE();
        break;
    case 2:case 3:
        scale_x_11c+=0.3f;scale_y_120+=0.3f;
        if(color_a_113>=20) color_a_113-=20; else RETIRE();
        break;
    case 4: {
        field_370+=10.0;
        if(field_370>=180.0) {
            WAVE(35);
            float packet[3]={0.0f,0.0f,1.0f};
            spawn_unparented(827,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=2.0f;
            spawn_unparented(827,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=3.0f;
            spawn_unparented(827,x_ec,stage_surface_height(),static_cast<unsigned char>(facing_104),-1,packet,3);
            RETIRE();
        }
        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) RETIRE();
        params_340[0]-=1.5;velocity_x_f4=params_340[0];
        MOVE();break;
    }
    case 5:
        scale_x_11c*=0.99f;scale_y_120=scale_x_11c;
        if(color_a_113<10) RETIRE();color_a_113-=10;
        params_340[1]*=0.9f;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        motion_004.set_components(params_340[0],params_340[1]);
        MOVE();break;
    case 6: {
        if(time_counter_144==0) replace_secondary(989,5.0f,30,1,2);
        params_340[0]-=1.5;velocity_x_f4=params_340[0];
        double cosine=lookup_orientation_cosine_quantized_abs(field_370);
        velocity_y_f8=static_cast<float>(cosine*params_340[1]);
        field_370+=10.0;
        if(field_370>180.0) {
            velocity_x_f4=0.0f;velocity_y_f8=0.0f;color_a_113=0;
            if(!(field_374>=20.0)) RETIRE();
            set_secondary_alpha(static_cast<unsigned char>(field_374));
            field_374-=20.0;
        } else {
            if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
                for (count = 0; count < 4; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
                RETIRE();
            }
        }
        x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
        break;
    }
    }
    FINISH();


}
case 848: {

    switch(sequence_index_13e){case 0: {

        x_ec=owner_348->x_ec;y_f0=owner_348->y_f0;
        short action=owner_348->action_id_13c;
        if(action!=322 && action!=418 && action!=696) RETIRE();
    } break; case 1: {

        if(params_340[1]==0.0) {

            if(owner_348->action_id_13c==307 && owner_348->frame_index_140>4) {
                x_ec=static_cast<float>(67*facing_104+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+110.0);
            }
        }
        if(params_340[1]==1.0) {

            if(owner_348->action_id_13c==308 && owner_348->frame_index_140>4) {
                x_ec=static_cast<float>(30*facing_104+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+30.0);
            }
        }
        if(params_340[1]==2.0) {

            if(owner_348->action_id_13c==408 && owner_348->sequence_index_13e>0) {
                x_ec=static_cast<float>(106*facing_104+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+103.0);
            }
        }
    } break; case 2: {
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;if(params_340[1]<0.5) params_340[1]=0.5f;
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(velocity_y_f8*0.25+y_f0);
        rotation_12c=field_374+rotation_12c;
        scale_x_11c+=0.02f;scale_y_120=scale_x_11c;
        if(time_counter_144>=0) {
            if(color_a_113<=5) RETIRE();color_a_113-=5;
        }
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(0.25*velocity_y_f8+y_f0);
    }
    break;}
    if(owner_348->word_186==0) {
        if(advance_frame()) retire();
        if(time_counter_144==0) {
            if(frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
            if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
        }
        if(sequence_index_13e==1 && frame_timer_142==0 && frame_index_140==3) {
            float packet[3];
            packet[0]=RF(360);float speed=static_cast<float>(RF(10)*static_cast<double>(0.1f));packet[1]=static_cast<float>(speed+1.0);packet[2]=2.0f;
            spawn_unparented(848,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
    }
    return;

}
case 849: {

    if(sequence_index_13e==0) {

        x_ec=static_cast<float>(109*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+84.0);
        if(owner_348->action_id_13c!=500 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==1) {

        x_ec=static_cast<float>(61*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+232.0);
        short action=owner_348->action_id_13c;
        if((action!=520 && action!=521) || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==2) {

        x_ec=static_cast<float>(61*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+232.0);
        if(owner_348->action_id_13c!=606 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==3 || sequence_index_13e==4 || sequence_index_13e==5) {
        byte_17c=5;
        if(state_180==6) {++byte_184;state_180=0;}
        if(state_180) {
            if(++word_364>5) {state_180=0;word_364=0;}
        }
        position_relative_to_owner(38,54);

        if((owner_348->action_id_13c==525 && owner_348->sequence_index_13e==1) || (owner_348->action_id_13c==526 && owner_348->sequence_index_13e==1)) {}
        else RETIRE();
    }
    if(owner_348->word_186==0) {FINISH();}
    return;


}
case 850: {

    switch(sequence_index_13e) {
    case 0: {
        advance_six(0);
        if(time_counter_144%3==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        if(owner_348->action_id_13c!=600 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>60) next_sequence_block();
        scale_y_120-=0.01f;
        break;
    }
    case 1:
        scale_y_120*=0.8f;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        x_ec=static_cast<float>(30*facing_104+x_ec);
        break;
    case 2: {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        if(owner_348->action_id_13c!=600 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>40) next_sequence_block();
        break;
    }
    case 3:
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113>10) color_a_113-=10; else RETIRE();
        break;
    case 4: {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        scale_y_120+=0.1f;scale_x_11c+=0.05f;
        if(color_a_113>15) color_a_113-=15; else RETIRE();
        break;
    }
    }
    FINISH();

}
case 851: {

    switch(sequence_index_13e) {
    case 0: {
        advance_six(0);
        scale_y_120=static_cast<float>(lookup_orientation_sine_quantized_abs(field_370));

        rotation_12c+=params_340[1];
        params_340[1]*=0.9f;
        if(params_340[1]>-0.3f && params_340[1]<0.0) params_340[1]=-0.3f;
        if(params_340[1]<0.3f && params_340[1]>0.0) params_340[1]=0.3f;
        if(field_370<90.0f) field_370+=9.0;
        else {
            if(time_counter_144%3==0) {byte_184=1;state_180=0;}

            x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+87.0);
            if(owner_348->action_id_13c!=601 || owner_348->sequence_index_13e!=1) next_sequence_block();
            if(time_counter_144>=90) next_sequence_block();
            scale_y_120-=0.01f;
        }
        break;
    }
    case 1: {

        rotation_12c+=params_340[1];
        params_340[1]*=0.9f;
        if(params_340[1]>-0.3f && params_340[1]<0.0) params_340[1]=-0.3f;
        if(params_340[1]<0.3f && params_340[1]>0.0) params_340[1]=0.3f;
        scale_y_120*=0.8f;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        motion_004.set_components(rotation_12c,30.0f);
        break;
    }
    case 2: {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        if(owner_348->action_id_13c!=601 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>=90) next_sequence_block();
        break;
    }
    case 3:
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113>10) color_a_113-=10; else RETIRE();
        break;
    }
    FINISH();


}
case 852: {

    if(sequence_index_13e==0) {
        advance_six(0);
        if(scale_y_120<1.5f) scale_y_120+=0.25;
        else if(time_counter_144%3==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+150.0);
        if(owner_348->action_id_13c!=602 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>90) next_sequence_block();
        scale_y_120+=0.001f;
    }
    if(sequence_index_13e==1) {
        scale_y_120*=0.75;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        motion_004.set_components(-30.0f,10.0f);
        MOVE();
    }
    if(sequence_index_13e==2) {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+150.0);
        if(owner_348->action_id_13c!=602 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>70) next_sequence_block();
    }
    if(sequence_index_13e==3) {
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113<=10) RETIRE();color_a_113-=10;
    }
    if(sequence_index_13e==4) {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+150.0);
        scale_y_120+=0.15f;scale_x_11c+=0.15f;
        if(color_a_113<=20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==5) {
        motion_004.set_components(-30.0f,60.0f);MOVE();
        rotation_12c+=30.0;scale_y_120+=0.4f;scale_x_11c+=0.4f;
        if(color_a_113>20) color_a_113-=20; else RETIRE();
    }
    FINISH();

}
case 853: {

    if(sequence_index_13e==0) {
        advance_six(0);
        if(scale_y_120<1.5f) scale_y_120+=0.25;
        else if(time_counter_144%3==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>((owner_348->velocity_x_f4+30.0)*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>((owner_348->y_f0+54.0)+owner_348->velocity_y_f8);
        if(owner_348->action_id_13c!=603 || (owner_348->sequence_index_13e!=3 && owner_348->sequence_index_13e!=2)) next_sequence_block();
        if(time_counter_144>90) next_sequence_block();
        rotation_12c=owner_348->field_73c;
    }
    if(sequence_index_13e==1) {
        scale_y_120*=0.75;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        motion_004.set_components(rotation_12c,10.0f);
        MOVE();
    }
    if(sequence_index_13e==2) {

        x_ec=static_cast<float>((owner_348->velocity_x_f4+30.0)*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>((owner_348->y_f0+54.0)+owner_348->velocity_y_f8);
        if(owner_348->action_id_13c!=603 || (owner_348->sequence_index_13e!=3 && owner_348->sequence_index_13e!=2)) next_sequence_block();
        if(time_counter_144>70) next_sequence_block();
        rotation_12c=owner_348->field_73c;
    }
    if(sequence_index_13e==3) {
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113<=10) RETIRE();color_a_113-=10;
    }
    if(sequence_index_13e==4) {

        x_ec=static_cast<float>((owner_348->velocity_x_f4+30.0)*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>((owner_348->y_f0+54.0)+owner_348->velocity_y_f8);
        scale_y_120+=0.15f;scale_x_11c+=0.15f;
        if(color_a_113<=20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==5) {
        rotation_12c+=30.0;scale_y_120+=0.4f;scale_x_11c+=0.4f;
        if(color_a_113<=20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==10) {

        rotation_12c+=2.0;
        if(owner_348->action_id_13c!=603) RETIRE();
        if(owner_348->sequence_index_13e==0) {
            scale_x_11c=static_cast<float>(1.0-field_370);scale_y_120=scale_x_11c;
            field_370*=0.8f;
            float packet[3]={rotation_12c,scale_x_11c,11.0f};
            spawn_unparented(853,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1,packet,3);
        } else {
            if(color_a_113<=5) RETIRE();color_a_113-=5;color_g_111-=5;color_r_112-=5;
        }
    }
    if(sequence_index_13e==11) {
        scale_x_11c+=0.05f;scale_y_120=scale_x_11c;
        if(color_a_113<=50) RETIRE();color_a_113-=50;color_g_111-=50;color_r_112-=50;
    }
    FINISH();


}
case 854: {

    if(sequence_index_13e==0) {
        if(time_counter_144%2==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>(owner_348->x_ec-25*facing_104);
        y_f0=static_cast<float>(owner_348->y_f0+170.0);
        if(owner_348->action_id_13c!=603 || owner_348->sequence_index_13e!=1) next_sequence_block();
    }
    if(sequence_index_13e==1) {
        byte_184=0;scale_y_120*=0.9f;scale_x_11c+=0.2f;
        if(time_counter_144==20) RETIRE();
    }
    rotation_12c-=1.0;
    FINISH();

}
case 855: {

    if(sequence_index_13e==0) {
        if(time_counter_144%5==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        if(owner_348->action_id_13c!=600 || owner_348->sequence_index_13e!=1) next_sequence_block();
    }
    if(sequence_index_13e==1) {
        scale_y_120*=0.9f;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        x_ec=static_cast<float>(30*facing_104+x_ec);
    }
    FINISH();

}
case 856: {

    if(sequence_index_13e<=5) {
        if(frame_index_140==0) {

            field_370+=params_340[1];
            params_340[1]-=0.5;
            if(params_340[1]<0.3f) params_340[1]=0.3f;
            if(static_cast<double>(time_counter_144)>=params_340[3]) {
                next_sequence_frame();
                float packet[4]={0.0f,0.0f,6.0f,0.0f};
                WAVE(25);
                spawn_parented(856,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,4);
            }
        }
        if(frame_index_140==1) {
            scale_y_120=scale_x_11c=static_cast<float>((frame_timer_142%3)*0.1f+1.0);
            if(frame_timer_142%5==0) {
                float packet[4]={0.0f,0.0f,8.0f,0.0f};
                spawn_parented(856,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,4);
            }
            if(frame_timer_142==60) next_sequence_frame();
        }
        if(frame_index_140==2) {
            scale_x_11c*=0.85f;scale_y_120=scale_x_11c;
            if(scale_y_120<=static_cast<double>(0.05f)) RETIRE();
        }
        x_ec=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(3*time_counter_144+params_340[0]))*field_370*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(3*time_counter_144+params_340[0]))*field_370+(owner_348->y_f0+100.0));
    }
    if(sequence_index_13e==6 || sequence_index_13e==7) {
        if(related_34c) {

            if(related_34c->frame_index_140<=1) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        }
        if(sequence_index_13e==7 && time_counter_144>5) {
            byte_184=0;state_180=0;scale_y_120*=0.85f;
            if(scale_y_120<=static_cast<double>(0.05f)) RETIRE();
        }
    }
    if(sequence_index_13e==8) {
        if(related_34c) {

            if(related_34c->frame_index_140<=1) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        }
        scale_x_11c+=0.3f;scale_y_120=scale_x_11c;
        if(color_a_113>=20) color_a_113-=20; else RETIRE();
    }
    FINISH();


}
case 857: {

    if(sequence_index_13e==0) {
         x_ec=owner_348->x_ec;y_f0=owner_348->y_f0;
        if(owner_348->action_id_13c!=605 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==1) {
        x_ec=static_cast<float>(61*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+232.0);
        if(owner_348->action_id_13c!=605 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(owner_348->word_186==0) {FINISH();}
    return;

}
case 858: {

    if(sequence_index_13e==1 || sequence_index_13e==2) {velocity_x_f4=-30.0f;velocity_y_f8=9.99f;}
    if(sequence_index_13e==3) {
        velocity_x_f4=80.0f;velocity_y_f8=0.0f;
        if(y_f0<=150.0f) owner_348->emit_effect(127,x_ec,0.0f,static_cast<unsigned char>(facing_104),1);
        if(time_counter_144%2==0) {
            float packet[3];
            packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%80u)-40.0);
            packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%15u)+10.0);
            packet[2]=5.0f;
            SPAWN_OWNED(858,static_cast<float>(x_ec-83*facing_104),static_cast<float>(y_f0+77.0),static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)),1,packet,3);
        }
        if(facing_104>0) {

            if(owner_348->x_ec<x_ec && owner_348->sequence_index_13e==2 && owner_348->action_id_13c==607) owner_348->velocity_x_f4=80.0f;
        }
        if(facing_104<0) {

            if(owner_348->x_ec>x_ec && owner_348->sequence_index_13e==2 && owner_348->action_id_13c==607) owner_348->velocity_x_f4=80.0f;
        }
        if(x_ec>2000.0 || x_ec<-720.0f) {retire();owner_348->word_730=1;return;}
    }
    if(sequence_index_13e==4) {
        velocity_x_f4=80.0f;velocity_y_f8=0.0f;
        if(owner_348->sequence_index_13e!=2) RETIRE();
    }
    if(sequence_index_13e==5) {
        params_340[1]-=0.5;
        if(params_340[1]<1.0f) params_340[1]=1.0f;
        motion_004.set_components(params_340[0],params_340[1]);rotation_12c+=12.0;
        scale_x_11c+=0.01f;scale_y_120=scale_x_11c;
        if(color_a_113<=10) RETIRE();color_a_113-=10;
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();
    }
    MOVE();FINISH();

}
case 859: {

    if(state_180==5) RETIRE();
    if(frame_index_140==0 && sequence_index_13e<4) {
        rotation_12c=field_370+rotation_12c;params_340[1]+=1.0;
        motion_004.set_components(params_340[0],params_340[1]);turn_heading(0.0f,0.2f,100.0f);
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        if(frame_timer_142%2==0) {
            float packet[4]={rotation_12c,0.0f,static_cast<float>(sequence_index_13e),1.0f};
            SPAWN_OWNED(859,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
        }
        if(state_180==6) {state_180=0;++byte_184;}
        if(frame_timer_142>240 || state_180!=0) {
            retire();float packet[4]={rotation_12c,0.0f,static_cast<float>(sequence_index_13e),1.0f};
            SPAWN_OWNED(859,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
        }
        MOVE();
    }
    if(frame_index_140==1 && sequence_index_13e<4) {
        if(color_a_113<=30) RETIRE();
        scale_x_11c-=0.05f;scale_y_120-=0.05f;color_a_113-=30;
    }
    if(sequence_index_13e==4) {
        if(color_a_113<=40) RETIRE();
        scale_x_11c+=0.1f;scale_y_120+=0.1f;color_a_113-=40;
    }
    FINISH();


}
case 860: {

    if(state_180==5) RETIRE();
    if(sequence_index_13e==0) {
        rotation_12c+=field_370;field_370+=0.1f;
        params_340[1]+=1.0;motion_004.set_components(params_340[0],params_340[1]);
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();
        if(time_counter_144%10==0) {
            float packet[4]={0.0f,0.0f,1.0f,0.0f};
            spawn_parented(860,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
        }
        if(state_180==6) {state_180=0;++byte_184;}
        if(state_180!=0 && byte_184<=0) {
            retire();WAVE(21);
            for (count = 0; count < 12; ++count) {
                float packet[4]={0.0f,0.0f,2.0f,0.0f};
                spawn_unparented(860,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
            }
            return;
        }
        if(state_180!=0) state_180=0;
        MOVE();
    }
    if(sequence_index_13e==1) {
        if(related_34c) {
            x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;word_186=related_34c->word_186;
            if(color_a_113<20) RETIRE();scale_x_11c+=0.1f;scale_y_120+=0.1f;color_a_113-=20;
        } else {
            if(color_a_113<=30) RETIRE();scale_x_11c+=0.25;scale_y_120+=0.25;color_a_113-=30;
        }
    }
    if(sequence_index_13e==2) {
        params_340[1]-=0.5;
        if(params_340[1]<0.0f) params_340[1]=0.0f;
        motion_004.set_components(params_340[0],params_340[1]);rotation_12c=field_370+rotation_12c;
        if(color_a_113<=10) RETIRE();scale_x_11c+=0.005f;scale_y_120+=0.005f;color_a_113-=10;MOVE();
    }
    if(sequence_index_13e==3) {
        if(color_a_113<=8) RETIRE();
        scale_x_11c=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(3*time_counter_144))*0.25+scale_x_11c);
        scale_y_120=scale_x_11c;color_a_113-=8;
    }
    if(sequence_index_13e==4) {
        if(!related_34c) RETIRE();word_186=related_34c->word_186;
        rotation_12c-=field_370;field_370+=0.1f;
        if(color_a_113>128) color_a_113-=20;else color_a_113=128;
        x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;
        scale_x_11c=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(20*time_counter_144))*0.1f+1.2f);
        scale_y_120=scale_x_11c;
    }
    FINISH();

}
case 861: {

    if(state_180==5) RETIRE();
    if(frame_index_140==0 && sequence_index_13e<4) {
        if(word_364==0) {
            rotation_12c+=12.0;params_340[1]-=0.1f;
            if(params_340[1]<=0.0f) {word_364=1;params_340[1]=0.0f;}
            params_340[0]+=1.0;motion_004.set_components(params_340[0],params_340[1]);
        }
        if(word_364==1) {
            rotation_12c+=12.0;params_340[1]+=0.5;params_340[0]+=1.0;
            motion_004.set_components(params_340[0],params_340[1]);
        }
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        if(frame_timer_142>240 || state_180!=0) retire();MOVE();
    }
    if(frame_index_140==1 && sequence_index_13e<4) {
        if(color_a_113<=20) RETIRE();scale_x_11c*=0.98f;scale_y_120=scale_x_11c;color_a_113-=20;
    }
    if(sequence_index_13e==4) {

        if(owner_348->action_id_13c==610 && owner_348->sequence_index_13e<=1) {
            x_ec=static_cast<float>(28*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+185.0);
            float variation=static_cast<float>(RF(20)*static_cast<double>(0.01f));
            scale_x_11c=variation+0.9f;scale_y_120=scale_x_11c;
        } else {
            if(color_a_113<=20) RETIRE();scale_x_11c*=0.85f;scale_y_120=scale_x_11c;color_a_113-=20;
        }
    }
    if(sequence_index_13e==5) {

        if(owner_348->action_id_13c==610 && owner_348->sequence_index_13e<=1 && time_counter_144<40) {
            x_ec=static_cast<float>(28*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+185.0);
            field_370-=0.05f;if(field_370<0.01f) field_370=0.01f;
            scale_x_11c+=field_370;scale_y_120=scale_x_11c;
            if(color_a_113>192) {color_a_113-=10;color_r_112-=10;color_g_111-=10;}
        } else {
            field_370-=0.05f;if(field_370<0.01f) field_370=0.01f;
            scale_x_11c+=field_370;scale_y_120=scale_x_11c;
            if(color_a_113>10) color_a_113-=10; else RETIRE();
        }
    }
    FINISH();


}
case 863: {

    if(state_180==5) RETIRE();
    if(sequence_index_13e<=1) {
        rotation_12c+=8.0;
        if(x_ec>1380.0 || x_ec<-100.0) RETIRE();
        if(time_counter_144%5==0) {
            float packet[4]={0.0f,0.0f,6.0f,0.0f};
            spawn_parented(863,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1,packet,4);
        }
        if(sequence_index_13e==0) velocity_y_f8-=0.5;
        double previousY=y_f0;
        if(stage_surface_height()>=previousY) {
            select_sequence(2);velocity_x_f4=0.0f;velocity_y_f8=0.0f;y_f0=0.0f;
            emit_effect(127,x_ec,0.0f,static_cast<unsigned char>(facing_104),-1);
            emit_effect(127,x_ec,y_f0,static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)),-1);
            float packet[4]={0.0f,0.0f,4.0f,0.0f};
            spawn_unparented(863,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);WAVE(8);return;
        }
        MOVE();
    }
    if(sequence_index_13e==2) {
        if(time_counter_144>=0 && time_counter_144%3==0 && time_counter_144<=15) {
            double x=20*time_counter_144*facing_104+static_cast<double>(x_ec);
            if(x>=-100.0 && x<=1380.0) {
                float packet[4]={0.0f,0.0f,3.0f,0.0f};
                spawn_unparented(863,static_cast<float>(20*time_counter_144*facing_104+x_ec),y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
            }
            x=x_ec-20*time_counter_144*facing_104;
            if(x>=-100.0 && x<=1380.0) {
                float packet[4]={0.0f,0.0f,3.0f,0.0f};
                spawn_unparented(863,static_cast<float>(x_ec-20*time_counter_144*facing_104),y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
            }
        }
        if(time_counter_144>=60) RETIRE();
    }
    if(sequence_index_13e==3) {
        if(frame_index_140==0) {
            if(state_180==6) {state_180=0;++byte_184;}
            if(state_180!=0) {if(++word_368>10) {word_368=0;state_180=0;}}
            scale_x_11c=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
            scale_y_120=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
        }
        if(frame_index_140==1) {
            scale_x_11c*=1.05f;scale_y_120=1.05f*scale_y_120;
            if(color_a_113<30) RETIRE();if(time_counter_144>10) color_a_113-=30;
        }
    }
    if(sequence_index_13e==4) {
        scale_x_11c+=field_370;scale_y_120=scale_x_11c;field_370-=0.15f;
        if(field_370<=static_cast<double>(0.05f)) field_370=0.05f;
        if(color_a_113<5) RETIRE();color_a_113-=5;color_r_112-=5;color_g_111-=5;
    }
    if(sequence_index_13e==5) {
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=1.25;if(params_340[1]<0.5f) params_340[1]=0.5f;
        x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
        scale_x_11c+=0.01f;scale_y_120+=0.01f;
        if(color_a_113<10) RETIRE();
        if(static_cast<double>(time_counter_144)>=params_340[3]) {color_a_113-=10;color_r_112-=10;color_g_111-=10;}
        x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
    }
    if(sequence_index_13e==6) {
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        scale_x_11c+=0.3f;scale_y_120+=0.3f;
        if(color_a_113<30) RETIRE();color_a_113-=30;color_r_112-=30;color_g_111-=30;
    }
    if(advance_frame()) retire();
    if(time_counter_144==0) {
        if(frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
        if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
    }
    return;


}
case 865: {

    switch(sequence_index_13e) {
    case 0:case 1:case 2:case 3:case 4:case 5: {
        if(owner_348->word_7a4==0) {word_364=0;word_366=0;word_368=0;}

        if(owner_348->word_174<=0 || target_170->word_174<=0 || owner_348->word_7a6<=0) {
            float packet[3]={0.0f,0.0f,6.0f};
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,3);
            packet[2]=7.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,3);RETIRE();
        }
        if(owner_348->word_7a4==sequence_index_13e+2) {
            owner_348->word_7a4=1;WAVE(0);

            float packet[3];
            packet[0]=-atan2_degrees(target_170->y_f0-owner_348->y_f0,static_cast<float>((target_170->x_ec-owner_348->x_ec)*static_cast<double>(owner_348->facing_104)));
            if(packet[0]>30.0) packet[0]=30.0f;if(packet[0]<-30.0) packet[0]=-30.0f;
            packet[1]=15.0f;packet[2]=8.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,3);
            packet[2]=9.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,3);
            packet[2]=10.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,3);
        }
        if(owner_348->word_7a4==8 && word_364==0) {
            word_364=1;if(sequence_index_13e==0) WAVE(4);
            float packet[3]={0.0f,0.0f,19.0f};
            spawn_parented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,3);
            packet[2]=21.0f;
            spawn_parented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet,3);
        }
        params_340[1]+=5.0;if(params_340[1]>120.0) params_340[1]=120.0f;
        double cosine=lookup_orientation_cosine_quantized_abs(-params_340[0]-owner_348->field_7ac);
        x_ec=static_cast<float>(cosine*params_340[1]*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]-owner_348->field_7ac)*params_340[1]+(owner_348->y_f0+100.0));
        break;
    }
    case 7:case 10:
        scale_x_11c+=0.2f;scale_y_120=scale_x_11c;
        if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();break;
    case 8: {
        advance_six(5);if(emit_repeated(0,0,3)) RETIRE();
        if(byte_184<=0) {
            float packet[3]={0.0f,0.0f,9.0f};
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);packet[2]=10.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);RETIRE();
        }
        params_340[1]+=0.1f;motion_004.set_components(params_340[0],params_340[1]);MOVE();
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();break;
    }
    case 6:case 9:
        scale_x_11c*=0.9f;scale_y_120=scale_x_11c;
        if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();break;
    case 19:case 20:
        if(related_34c) {
            x_ec=static_cast<float>(50*facing_104+related_34c->x_ec);y_f0=related_34c->y_f0;
            rotation_12c=static_cast<float>(lookup_orientation_sine_quantized_abs(-related_34c->params_340[0]-owner_348->field_7ac)*(-4.0));
        } else {word_364=1;byte_184=0;}
        if(word_364==0) {
            if(owner_348->word_7a8<=0) {word_364=1;byte_184=0;return;}
            scale_y_120+=0.1f;if(scale_y_120>1.0f) scale_y_120=1.0f;advance_six(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        } else {
            byte_184=0;scale_y_120*=0.9f;
            if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        }
        break;
    case 21:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;} else word_364=1;
        if(word_364==0) {
            scale_x_11c=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(static_cast<double>(time_counter_144)*3.0))*0.2f+1.0);
            scale_y_120=scale_x_11c;
            if(color_a_113<=245) color_a_113+=10;else color_a_113=255;
            if(owner_348->word_7a8<=0) {word_364=1;byte_184=0;return;}
        } else {
            scale_y_120*=0.98f;if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        }
        break;
    }
    FINISH();


}
case 869: {

    switch(sequence_index_13e) {
    case 1:case 3:case 5:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}else word_364=2;
        if(word_364==0) {

            if(owner_348->action_id_13c!=619) {word_364=2;return;}
            if(owner_348->sequence_index_13e>=5) {word_364=2;return;}
            advance_six(0);advance_phase(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        }
        if(word_364==2) {
            byte_184=0;scale_y_120*=0.99f;scale_x_11c+=0.2f;
            if(color_a_113>5) color_a_113-=5; else RETIRE();
        }
        break;
    case 2:case 4:case 6:
        scale_y_120+=0.2f;scale_x_11c+=0.05f;if(color_a_113>5) color_a_113-=5; else RETIRE();break;
    case 7: {
        if(word_364!=0) {if(color_a_113>10) color_a_113-=10; else RETIRE();break;}
        if(time_counter_144%2==0) {
            float packet[3];packet[0]=RF(360);packet[1]=static_cast<float>(RF(70)*static_cast<double>(0.1f)+10.0);packet[2]=12.0f;
            spawn_unparented(920,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }

        if(owner_348->action_id_13c==619) {
            x_ec=static_cast<float>(100*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+105.0);
            if(owner_348->action_id_13c==619 && owner_348->sequence_index_13e>=5) word_364=1;
        } else word_364=1;
        break;
    }
    case 9: {
        if(word_364==0) {
            field_370+=params_340[1];params_340[1]*=0.95f;
            scale_x_11c+=params_340[3];scale_y_120=scale_x_11c;params_340[3]*=0.8f;
            if(owner_348->action_id_13c==619 && owner_348->sequence_index_13e==4) {params_340[3]=0.75f;params_340[1]=7.0f;word_364=1;}
            if(owner_348->action_id_13c!=619) {word_364=2;return;}
        }
        if(word_364==1) {
            field_370+=params_340[1];params_340[1]*=0.9f;
            scale_x_11c=params_340[3]+scale_x_11c;scale_y_120=scale_x_11c;params_340[3]=0.95f*params_340[3];
            if(color_a_113>5) color_a_113-=5; else RETIRE();
        }
        if(!related_34c) {word_364=2;return;}
        double cosine=lookup_orientation_cosine_quantized_abs(-params_340[0]);
        x_ec=static_cast<float>(cosine*field_370*facing_104+related_34c->x_ec);
        double sine=lookup_orientation_sine_quantized_abs(-params_340[0]);
        y_f0=static_cast<float>(sine*field_370+related_34c->y_f0);
        if(word_364==2) {if(color_a_113>10) color_a_113-=10; else RETIRE();}break;
    }
    case 10:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        if(word_364==0) {
            if(owner_348->action_id_13c!=619) {word_364=2;return;}
            if(scale_y_120<static_cast<double>(0.1f)) scale_y_120+=0.005f;
            else {scale_y_120=0.1f;byte_184=1;word_364=1;}
        }
        if(word_364==1) {
            if(owner_348->action_id_13c!=619) {word_364=2;return;}
            if(owner_348->sequence_index_13e==4) {
                float packet[3];packet[0]=rotation_12c;select_sequence(5);packet[2]=6.0f;
                scale_x_11c=4.0f;scale_y_120=2.0f;word_364=0;word_366=0;packet[1]=0.0f;
                spawn_unparented(869,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);WAVE(11);byte_184=1;state_180=0;return;
            }
            advance_six(0);advance_phase(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        }
        if(word_364==2) {
            byte_184=0;scale_y_120*=0.99f;scale_x_11c+=0.2f;
            if(color_a_113>5) color_a_113-=5; else RETIRE();
        }
        break;
    case 11: {
        if(word_364!=0) {if(color_a_113>10) color_a_113-=10; else RETIRE();break;}
        if(time_counter_144%2==0) {
            float packet[3];packet[0]=RF(360);packet[1]=static_cast<float>(RF(30)*static_cast<double>(0.1f)+2.0);packet[2]=12.0f;
            spawn_unparented(869,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }

        if(owner_348->action_id_13c==619) {
            x_ec=static_cast<float>(100*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+105.0);
            if(owner_348->action_id_13c==619 && owner_348->sequence_index_13e==4) {select_sequence(7);return;}
        }
        if(owner_348->action_id_13c!=619) {word_364=1;return;}
        break;
    }
    case 12:
        motion_004.set_components(params_340[0],params_340[1]);params_340[1]*=0.95f;scale_x_11c*=0.98f;scale_y_120=scale_x_11c;
        if(time_counter_144>=10) {if(color_a_113<10) RETIRE();color_a_113-=10;}MOVE();break;
    }
    FINISH();


}
case 900: {

    switch(sequence_index_13e) {
    case 0:case 1:case 2:case 3: {
        if(owner_348->word_174<=0) RETIRE();
        if(time_counter_144%5==0) {
            float packet[3];packet[0]=static_cast<float>(static_cast<double>(RF(60))+(params_340[0]+150.0));
            packet[1]=static_cast<float>(RF(9)+6.0);packet[2]=static_cast<float>(sequence_index_13e+14.0);
            spawn_parented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        if(time_counter_144%20==0) {
            float packet[3]={0.0f,0.0f,static_cast<float>(sequence_index_13e+8.0)};
            spawn_parented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        rotation_12c=field_378+rotation_12c;advance_six(0);
        double verticalSquared=square_float_value(y_f0-field_374);
        if(square_float_value(x_ec-field_370)+verticalSquared<=10000.0 || state_180!=0) {
            WAVE(3);float packet[3]={0.0f,0.0f,12.0f};
            spawn_unparented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);packet[2]=13.0f;
            spawn_unparented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            switch(g_battle_difficulty) {
            case 1: {float index=0.0f;do {packet[0]=static_cast<float>(index*60.0);packet[1]=6.0f;packet[2]=18.0f;
                spawn_unparented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);index+=1.0;}while(index<6.0f);break;}
            case 2: {float index=0.0f;do {packet[0]=static_cast<float>(index*36.0);packet[1]=6.0f;packet[2]=18.0f;
                spawn_unparented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);index+=1.0;}while(index<10.0f);break;}
            case 3: {float index=0.0f;do {packet[0]=static_cast<float>(index*22.5);packet[1]=6.0f;packet[2]=18.0f;
                spawn_unparented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);index+=1.0;}while(index<16.0f);break;}
            }
            RETIRE();
        }
        params_340[1]-=0.5;if(params_340[1]<6.0f) params_340[1]=6.0f;
        motion_004.set_components(params_340[0],params_340[1]);
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();MOVE();break;
    }
    case 4:case 5:case 6:case 7:
        scale_x_11c*=0.9f;scale_y_120=scale_x_11c;if(color_a_113>15) color_a_113-=15; else RETIRE();break;
    case 8:case 9:case 10:case 11: {
        if(!related_34c) RETIRE();x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;
        scale_x_11c+=0.05f;scale_y_120=scale_x_11c;if(color_a_113>10) color_a_113-=10; else RETIRE();break;
    }
    case 12:
        if(word_364<=1 && owner_348->word_174<=0) {word_364=2;byte_184=0;return;}
        if(word_364==0) {
            scale_x_11c+=0.15f;scale_y_120=scale_x_11c;
            if(scale_x_11c>1.0f) {scale_x_11c=1.0f;scale_y_120=1.0f;word_364=1;byte_184=1;return;}
        }
        if(word_364==1) {
            advance_six(0);advance_phase(0);if(--word_366<=0) byte_184=0;
            if(byte_184<=0) {word_364=2;return;}
        }
        if(word_364==2) {
            scale_x_11c*=0.99f;scale_y_120=scale_x_11c;if(color_a_113>=5) {color_a_113-=5;color_r_112-=5;color_g_111-=5;} else RETIRE();
        }
        break;
    case 13:
        scale_x_11c+=0.2f;scale_y_120=scale_x_11c;if(color_a_113>10) color_a_113-=10; else RETIRE();break;
    case 14:case 15:case 16:case 17:
        if(color_a_113<=10) RETIRE();color_a_113-=10;motion_004.set_components(params_340[0],params_340[1]);MOVE();break;
    case 18:
        if(owner_348->word_174<=0 || byte_184<=0) {
            float packet[3]={0.0f,0.0f,4.0f};spawn_parented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);RETIRE();
        }
        if(time_counter_144%20==0) {
            float packet[3]={0.0f,0.0f,10.0f};spawn_parented(900,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        rotation_12c+=2.0;motion_004.set_components(params_340[0],params_340[1]);
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();MOVE();break;
    }
    FINISH();


}
case 901: {

    switch(sequence_index_13e) {
    case 0:case 1:case 2:case 3:case 4:case 5: {

        if(owner_348->word_174<=0) {
            float packet[3]={0.0f,0.0f,6.0f};spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            packet[2]=7.0f;spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);RETIRE();
        }
        if(owner_348->action_id_13c==720) {
            if(owner_348->sequence_index_13e>=2 && owner_348->sequence_index_13e<=4) word_364=0;

            if(owner_348->sequence_index_13e==5 && owner_348->word_738==1 && owner_348->word_736==sequence_index_13e+1) {
                owner_348->word_736=0;WAVE(0);
                float packet[3];packet[0]=-atan2_degrees(target_170->y_f0-owner_348->y_f0,static_cast<float>((target_170->x_ec-owner_348->x_ec)*static_cast<double>(facing_104)));packet[1]=7.0f;packet[2]=8.0f;
                spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);packet[2]=9.0f;
                spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);packet[2]=10.0f;
                spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }

            if(owner_348->sequence_index_13e==6 && owner_348->word_738==1 && time_counter_144%5==0) {
                ++word_364;WAVE(0);
                float packet[3]={params_340[0]+owner_348->field_73c,4.0f,static_cast<float>((word_364%4)+11.0)};
                spawn_parented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);packet[2]=9.0f;
                spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }

            if(owner_348->sequence_index_13e==7 && owner_348->word_738==1 && word_364==0) {
                word_364=1;if(sequence_index_13e==0) WAVE(10);
                float packet[3]={params_340[0]+owner_348->field_73c,0.0f,19.0f};
                spawn_parented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);packet[2]=21.0f;
                spawn_parented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            }
        }
        x_ec=static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]-owner_348->field_73c)*owner_348->field_740*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]-owner_348->field_73c)*owner_348->field_740+(owner_348->y_f0+100.0));break;
    }
    case 6:case 9:
        scale_x_11c*=0.9f;scale_y_120=scale_x_11c;
        if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();break;
    case 7:case 10:
        scale_x_11c+=0.2f;scale_y_120=scale_x_11c;
        if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();break;
    case 8: {
        advance_six(5);
        if(owner_348->word_174>0 && byte_184>0) {
            params_340[1]+=0.1f;motion_004.set_components(params_340[0],params_340[1]);MOVE();
            if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();break;
        }
        float packet[3]={0.0f,0.0f,9.0f};spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        packet[2]=10.0f;spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);RETIRE();
    }
    case 11:case 12:case 13:case 14:
        rotation_12c=field_370+rotation_12c;advance_six(1);
        if(owner_348->word_174<=0 || byte_184<=0) {
            float packet[3];packet[0]=rotation_12c;packet[1]=0.0f;packet[2]=static_cast<float>(sequence_index_13e+4.0);
            spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);RETIRE();
        }
        motion_004.set_components(params_340[0],params_340[1]);MOVE();
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();break;
    case 15:case 16:case 17:case 18:
        scale_x_11c+=0.2f;scale_y_120=scale_x_11c;if(color_a_113>15) color_a_113-=15; else RETIRE();break;
    case 19:case 20: {
        if(related_34c) {

            x_ec=static_cast<float>(lookup_orientation_cosine_quantized_abs(-related_34c->params_340[0]-owner_348->field_73c)*50.0*facing_104+related_34c->x_ec);
            y_f0=static_cast<float>(lookup_orientation_sine_quantized_abs(-related_34c->params_340[0]-owner_348->field_73c)*50.0+related_34c->y_f0);
            rotation_12c=related_34c->params_340[0]+owner_348->field_73c;
        }else {word_364=1;byte_184=0;}
        if(word_364==0) {

            if(owner_348->word_174<=0) {word_364=1;byte_184=0;return;}
            if(owner_348->word_738==0 || owner_348->action_id_13c!=720 || owner_348->sequence_index_13e!=7) {word_364=1;byte_184=0;return;}
            if(time_counter_144<=60) {
                if(time_counter_144==60) byte_184=1;
            } else {
                scale_y_120+=0.1f;if(scale_y_120>1.0f) scale_y_120=1.0f;advance_six(0);
                if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
            }
        } else {
            byte_184=0;scale_y_120*=0.9f;if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        }
        break;
    }
    case 21:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}else word_364=1;
        if(word_364==0) {
            scale_x_11c=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(static_cast<double>(time_counter_144)*3.0))*0.2f+1.0);scale_y_120=scale_x_11c;
            if(color_a_113<=245) color_a_113+=10;else color_a_113=255;

            if(owner_348->word_174<=0 || owner_348->word_738==0 || owner_348->action_id_13c!=720 || owner_348->sequence_index_13e!=7) {word_364=1;return;}
        } else {
            scale_y_120*=0.98f;if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        }
        break;
    }
    FINISH();


}
case 920: {

    switch(sequence_index_13e) {
    case 1:case 3:case 5:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        if(word_364==0) {

            if(owner_348->action_id_13c<=729 || owner_348->action_id_13c>=734 || owner_348->sequence_index_13e>=2) word_364=2;
            advance_six(0);advance_phase(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        }
        if(word_364==2) {
            byte_184=0;scale_y_120*=0.99f;scale_x_11c+=0.2f;if(color_a_113>5) color_a_113-=5; else RETIRE();
        }
        break;
    case 2:case 4:case 6:
        scale_y_120+=0.2f;scale_x_11c+=0.05f;if(color_a_113>5) color_a_113-=5; else RETIRE();break;
    case 7: {
        if(word_364!=0) {if(color_a_113>10) color_a_113-=10; else RETIRE();break;}
        if(time_counter_144%2==0) {
            float packet[3];packet[0]=RF(360);packet[1]=static_cast<float>(RF(70)*static_cast<double>(0.1f)+10.0);packet[2]=12.0f;
            spawn_unparented(920,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        if(g_battle_difficulty==3 && time_counter_144%3==0) {
            double center=params_340[0]+180.0+60.0;float packet[4];
            packet[0]=static_cast<float>(center-static_cast<double>(RF(120)));packet[1]=static_cast<float>(RF(13)+12.0);packet[2]=RF(4);
            packet[3]=static_cast<float>(RF(60)*static_cast<double>(0.1f)-3.0);
            spawn_unparented(921,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
        }
        if(g_battle_difficulty==2 && time_counter_144%5==0) {
            double center=params_340[0]+180.0+40.0;float packet[4];
            packet[0]=static_cast<float>(center-static_cast<double>(RF(80)));packet[1]=static_cast<float>(RF(13)+12.0);packet[2]=RF(4);
            packet[3]=static_cast<float>(RF(60)*static_cast<double>(0.1f)-3.0);
            spawn_unparented(921,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,4);
        }
        short action=owner_348->action_id_13c;
        if(action==730 || action==731) {
            x_ec=static_cast<float>(100*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+105.0);
            if(owner_348->action_id_13c==731 && owner_348->sequence_index_13e>1) word_364=1;
        }else if(action==732 || action==733) {
            x_ec=static_cast<float>(90*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+130.0);
            if(owner_348->action_id_13c==733 && owner_348->sequence_index_13e>1) word_364=1;
        }else {word_364=1;break;}
        break;
    }
    case 9: {
        if(word_364==0) {
            field_370+=params_340[1];params_340[1]*=0.95f;
            scale_x_11c+=params_340[3];scale_y_120=scale_x_11c;params_340[3]*=0.8f;
            short action=owner_348->action_id_13c;
            if((action==731 || action==733) && owner_348->sequence_index_13e==1) {params_340[3]=0.75f;params_340[1]=7.0f;word_364=1;}
        }
        if(word_364==1) {
            field_370+=params_340[1];params_340[1]*=0.9f;
            scale_x_11c=params_340[3]+scale_x_11c;scale_y_120=scale_x_11c;params_340[3]=0.95f*params_340[3];
            if(color_a_113>5) color_a_113-=5; else RETIRE();
        }
        if(related_34c) {
            double cosine=lookup_orientation_cosine_quantized_abs(-params_340[0]);
            x_ec=static_cast<float>(cosine*field_370*facing_104+related_34c->x_ec);
            double sine=lookup_orientation_sine_quantized_abs(-params_340[0]);
            y_f0=static_cast<float>(sine*field_370+related_34c->y_f0);
        }
        if(word_364==2) {if(color_a_113>10) color_a_113-=10; else RETIRE();}break;
    }
    case 10:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        if(word_364==0) {
            if(owner_348->action_id_13c<=729) word_364=2;
            else if(owner_348->action_id_13c>=734) word_364=2;
            if(scale_y_120<static_cast<double>(0.1f)) scale_y_120+=0.005f;
            else {scale_y_120=0.1f;byte_184=1;word_364=1;}
        }
        if(word_364==1) {
            if(owner_348->action_id_13c<=729 || owner_348->action_id_13c>=734) word_364=2;

            if((owner_348->action_id_13c==731 || owner_348->action_id_13c==733) && owner_348->sequence_index_13e==1) {
                float packet[3];packet[0]=rotation_12c;
                switch(g_battle_difficulty) {
                case 3:select_sequence(5);packet[2]=6.0f;scale_x_11c=4.0f;scale_y_120=2.0f;break;
                case 2:select_sequence(3);packet[2]=4.0f;scale_x_11c=6.0f;scale_y_120=1.5f;break;
                case 1:select_sequence(3);packet[2]=2.0f;scale_x_11c=10.0f;scale_y_120=1.0f;break;
                case 0:select_sequence(1);packet[2]=2.0f;scale_x_11c=10.0f;scale_y_120=1.0f;break;
                }
                word_364=0;word_366=0;packet[1]=0.0f;
                spawn_unparented(920,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);WAVE(11);byte_184=1;state_180=0;return;
            }
            advance_six(0);advance_phase(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        }
        if(word_364==2) {byte_184=0;scale_y_120*=0.99f;scale_x_11c+=0.2f;if(color_a_113>5) color_a_113-=5; else RETIRE();}break;
    case 11: {
        if(word_364!=0) {if(color_a_113>10) color_a_113-=10; else RETIRE();break;}
        if(time_counter_144%2==0) {
            float packet[3];packet[0]=RF(360);packet[1]=static_cast<float>(RF(30)*static_cast<double>(0.1f)+2.0);packet[2]=12.0f;
            spawn_unparented(920,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
        }
        if(owner_348->action_id_13c==730 || owner_348->action_id_13c==731) {
            x_ec=static_cast<float>(100*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+105.0);
            if(owner_348->action_id_13c==731 && owner_348->sequence_index_13e==1) {select_sequence(7);return;}
        }
        if(owner_348->action_id_13c==732 || owner_348->action_id_13c==733) {
            x_ec=static_cast<float>(90*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+130.0);
            if(owner_348->action_id_13c==733 && owner_348->sequence_index_13e==1) {select_sequence(7);return;}
        }
        if(owner_348->action_id_13c<=729) word_364=1;
        else if(owner_348->action_id_13c>=734) word_364=1;
        break;
    }
    case 12:
        motion_004.set_components(params_340[0],params_340[1]);params_340[1]*=0.95f;scale_x_11c*=0.98f;scale_y_120=scale_x_11c;
        if(time_counter_144>=10) {if(color_a_113<10) RETIRE();color_a_113-=10;}MOVE();break;
    }
    FINISH();


}
case 921: {

    rotation_12c=params_340[3]+rotation_12c;
    if(frame_index_140==0) {
        if(state_180!=0) {next_sequence_frame();velocity_x_f4=0.0f;velocity_y_f8=0.0f;return;}
    } else {
        if(color_a_113<5) RETIRE();color_a_113-=5;scale_x_11c+=0.05f;scale_y_120=scale_x_11c;
    }
    MOVE();if(x_ec>1380.0f || x_ec<-100.0 || y_f0<-200.0 || y_f0>1000.0) RETIRE();FINISH();

}
case 980: {

    update_ping_pong_motion();FINISH();

}
case 989: {
 {
    if(owner_348->action_id_13c<300) RETIRE();if(owner_348->word_186>0) return;
    if(sequence_index_13e==0) {
        x_ec=static_cast<float>(static_cast<float>(facing_104)*params_340[0]+owner_348->x_ec);y_f0=owner_348->y_f0+params_340[1];
        scale_x_11c+=0.001f;scale_y_120+=0.001f;
        if(color_b_110<250) color_b_110+=5; else {color_b_110=255;color_g_111+=4;}
        if(time_counter_144>=120) {
            select_sequence(2);float packet[3]={0.0f,0.0f,3.0f};spawn_parented(989,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet,3);
            color_b_110=255;color_g_111=255;color_r_112=255;return;
        }
    }
    if(sequence_index_13e==1) {
        if(color_a_113<250) color_a_113+=5; else color_a_113=255;
        scale_x_11c-=0.002f;scale_y_120-=0.002f;
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;if(related_34c->sequence_index_13e==2) RETIRE();}
    }
    if(sequence_index_13e==2) {
        if(color_a_113<10) RETIRE();scale_x_11c*=0.9f;scale_y_120=scale_x_11c;color_a_113-=10;color_g_111-=10;color_r_112-=10;
    }
    if(sequence_index_13e==3) {
        if(color_a_113<5) RETIRE();scale_x_11c+=0.1f;scale_y_120+=0.1f;color_a_113-=5;color_g_111-=5;color_r_112-=5;
    }
    FINISH();
}

}
case 990: {
 {
    x_ec=static_cast<float>(owner_348->x_ec-82*facing_104);y_f0=static_cast<float>(owner_348->y_f0+132.0);
    if((owner_348->action_id_13c==600 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==601 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==602 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==619 && owner_348->sequence_index_13e==4)
       || (owner_348->action_id_13c==619 && owner_348->sequence_index_13e==5)
       || (owner_348->action_id_13c==731 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==731 && owner_348->sequence_index_13e==2)
       || (owner_348->action_id_13c==733 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==733 && owner_348->sequence_index_13e==2)) {}
    else RETIRE();
    FINISH();
}

}
case 998: {

    rotation_12c+=5.0;
    if(sequence_index_13e==0) {
        if(owner_348->action_id_13c>153 && owner_348->action_id_13c<158) {x_ec=static_cast<float>(57*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+60.0);}
        if(owner_348->action_id_13c>149 && owner_348->action_id_13c<154) {x_ec=static_cast<float>(57*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+94.0);}
        if(owner_348->action_id_13c==158) {x_ec=static_cast<float>(57*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+100.0);}
        if(owner_348->action_id_13c<150 || owner_348->action_id_13c>158) {next_sequence_block();owner_348->byte_751=0;}
    }
    if(sequence_index_13e==1) {if(color_a_113>=10) color_a_113-=10; else RETIRE();}FINISH();

}
case 999: {

    switch(sequence_index_13e){case 0:case 1: {
        owner_348->x_ec=x_ec;if(x_ec>1480.0f || x_ec<-200.0) RETIRE();
        if(sequence_index_13e>=1) velocity_y_f8-=gravity_100;
    }
    break;}
    x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
    if(advance_frame()) retire();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) {velocity_x_f4=15.0f;velocity_y_f8=15.0f;gravity_100=0.2f;}
    return;

}
default:advance_frame();return;
}
}
}
