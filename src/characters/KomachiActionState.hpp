#pragma once
#include <stddef.h>
#include <deque>
#include "battle/SpellRuntime.hpp"
namespace th105 {
class KomachiActionStateView;
extern int g_battle_difficulty;

unsigned __cdecl komachi_random(int);
unsigned __cdecl komachi_random_u32();
float __cdecl komachi_atan(float,float);
float __cdecl sqrt_float_value(float);
float __cdecl absolute_scalar_float(float);
float __cdecl komachi_sine(float);
float __cdecl komachi_cosine(float);
float __fastcall komachi_surface(KomachiActionStateView *);
unsigned char __fastcall komachi_on_surface(KomachiActionStateView *);
struct KomachiActionScratch { void reset(); };
// Partial receiver; never instantiate as a recovered complete Fighter.
class KomachiActionStateView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short,int);
    virtual int set_action_and_finalize(short);
    virtual int select_sequence(int);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short);
    void dispatch_character_wave_handle(unsigned);
    void forward_hit_quantity(int,int,short,signed char);
    void dispatch_action_state_vslot28();
    unsigned char landing();
    int crossed();
    signed char classify_fighter_x_boundary();
    unsigned char advance();
    void zero_motion();
    void set_velocity_polar(float,float);
    void event(unsigned);
    void flip();
    unsigned char directional(int);
    void layout(float);
    // Byte direction is a manager-proved call view; signed char matches target push -1 in 510/511.
    int spawn(int,float,float,signed char,int,const void *,int);
    void effect(int,float,float,unsigned char,int);
    void counter(short,int);
    int charge_card_gauge(int);
    void texture(signed char,short);
    void finalize(int);
    void copy_health();
    void sequence_window(signed char,int,int);
    void secondary_cycle();
    void common_update();

    __forceinline KomachiActionStateView *peer() { return opponent; }
    __forceinline KomachiActionStateView *owner() { return owner_fighter; }
    __forceinline int signed_facing() { return facing; }
    __forceinline unsigned char ufacing() { return static_cast<unsigned char>(facing); }
    __forceinline bool entry(short seq) {
        return !sequence_time && !frame_timer && !frame_index && sequence_index==seq;
    }
    __forceinline void reset_action_scratch() {
        reinterpret_cast<KomachiActionScratch *>(reinterpret_cast<unsigned char *>(this)+4)->reset();
    }
    __forceinline void dash_dust(bool reverse) {
        effect(124,
               static_cast<float>(position_x + 50.0 - static_cast<float>(komachi_random_u32()%100u)),
               static_cast<float>(static_cast<float>(komachi_random_u32()%200u)+position_y),
               reverse?static_cast<unsigned char>(-facing):ufacing(),1);
    }
    __forceinline void dash_effects(bool reverse,double height,bool ahead) {
        effect(125,
               ahead?static_cast<float>(80*static_cast<signed char>(reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing))+static_cast<double>(position_x)):position_x,
               static_cast<float>(position_y+height),
               reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
        effect(126,position_x,static_cast<float>(position_y+height),
               reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
        event(31);
    }

    __forceinline void idle_motion() {
        if(!landing_slide){zero_motion();}
        else{
            if(velocity_x>0.0f){velocity_x=static_cast<float>(velocity_x-0.5);if(velocity_x<0.0f){zero_motion();landing_slide=0;}}
            if(velocity_x<0.0f){velocity_x=static_cast<float>(velocity_x+0.5);if(velocity_x>0.0f){zero_motion();landing_slide=0;}}
        }
    }
    __forceinline void normal_jump(float vx) {
        if(!sequence_index){landing();if(!sequence_index && !landing_slide)zero_motion();}
        if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=komachi_surface(this);zero_motion();return;}}
        advance();if(entry(1)){velocity_x=vx;velocity_y=15.0f;acceleration_y=0.6f;landing_slide=0;}
    }
    __forceinline void face_peer() {
        if(position_x>static_cast<double>(peer()->position_x))facing=-1;
        if(position_x<static_cast<double>(peer()->position_x))facing=1;
    }
    __forceinline void card_expiration() {
        field_644 = field_648 - round_damage;
        if (field_644 <= 0 && current_action >= 700 && work_flag_2 == 1) {
            if ((facing == 1 && position_x > peer()->position_x) ||
                (facing == -1 && position_x < peer()->position_x))
                facing = static_cast<signed char>(-facing);
            set_action_and_finalize(149);
            work_flag_2 = 0;
            field_654 = 0;
            effect(68, position_x, static_cast<float>(position_y + 100.0), ufacing(), 1);
        }
    }
    __forceinline void recovery_jump(float vx) {
        if(!sequence_index || sequence_index==3)landing();
        else{velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){position_y=komachi_surface(this);zero_motion();select_sequence(3);return;}}
        if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
        if(sequence_index==3 && frame_index==1 && !frame_timer)face_peer();
        if(entry(1)){velocity_y=6.0f;velocity_x=vx;acceleration_y=0.5f;}
    }

    __forceinline void high_jump(
        float vx, float vy, float gravity, bool clamp, bool floor_after) {
        if (!sequence_index)
            landing();

        if (static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);
            position_y = komachi_surface(this);
            zero_motion();
            return;
        }

        if (!floor_after && (komachi_on_surface(this) || velocity_y > 0.0f))
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (clamp && velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (floor_after && (komachi_on_surface(this) || velocity_y > 0.0f))
            graze_time = 2;

        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance();

        if (entry(1)) {
            velocity_x = vx;
            velocity_y = vy;
            acceleration_y = gravity;
            landing_slide = 0;
            effect(63, position_x, position_y, ufacing(), 1);
        }
    }

    __forceinline void decelerate(double amount,bool clear) {
        velocity_x=static_cast<float>(velocity_x-amount);
        if(velocity_x<0.0f){velocity_x=0.0f;if(clear)landing_slide=0;}
    }
    __forceinline void normal301() {
        if(landing_slide)decelerate(0.5,true);
        if(velocity_x>0.0f && frame_index>=7)decelerate(0.5,false);
        if(advance())set_action_and_finalize(0);
        if(!frame_timer){if(frame_index==4){event(29);landing_slide=0;}
            if(!frame_timer){if(frame_index==3)velocity_x=10.0f;if(!frame_timer && frame_index==7)velocity_x=static_cast<float>(velocity_x*0.25);}}
    }
    __forceinline void charge(int xoff,double height) {
        next_sequence_block();int direction=ufacing();float y=static_cast<float>(position_y+height);
        float x=xoff<0?static_cast<float>(position_x-(-xoff)*static_cast<signed char>(direction)):static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x));
        effect(62,x,y,static_cast<unsigned char>(direction),1);
    }
    __forceinline void ring817() {
        event(29);
        for(int angle=0;angle<360;angle+=45){
            float p[3]={static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0)),10.0f,2.0f};
            spawn_ring817(p,228);
        }
    }
    __forceinline void spawn_offset(int object,int xoff,double height,float *p,int count) {
        int direction=ufacing();float y=static_cast<float>(position_y+height);
        float x=xoff==0?position_x:(xoff<0?static_cast<float>(position_x-(-xoff)*static_cast<signed char>(direction)):static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x)));
        spawn(object,x,y,static_cast<signed char>(direction),1,p,count);
    }
    __forceinline void aim(float low,float high) {
        float dx=static_cast<float>((peer()->position_x-position_x)*static_cast<double>(facing));
        work_float_2=-komachi_atan(peer()->position_y-position_y,dx);
        if(work_float_2<low)work_float_2=low;if(work_float_2>high)work_float_2=high;
    }
    __forceinline void start800(float low,float high,bool early_flag) {
        charge_card_gauge(30);if(early_flag)work_short_0=1;aim(low,high);work_short_0=1;counter(200,45);
    }
    __forceinline void stream800(int limit,double bias,int x,double y,bool reverse,bool narrow) {
        if(work_short_1%2==0 && work_short_2<limit){
            dispatch_character_wave_handle(0);float p[3];
            if(narrow){p[0]=static_cast<float>(work_float_2-static_cast<double>(work_short_2)+6.0);p[1]=static_cast<float>(work_short_2*1.5+9.0);}
            else if(reverse){p[0]=static_cast<float>(work_float_2-work_short_2*5.0+bias);p[1]=static_cast<float>(static_cast<double>(work_short_2)+10.0);}
            else{double step=work_short_2*5.0;p[0]=static_cast<float>(step+work_float_2-bias);p[1]=static_cast<float>(static_cast<double>(work_short_2)+10.0);}
            p[2]=static_cast<float>(work_short_2%3);spawn_offset(800,x,y,p,3);++work_short_2;
        }
        ++work_short_1;
    }
    __forceinline void ground800(bool reverse,float low,float high) {
        landing();if(!input_b)work_flag_0=0;
        if(work_short_0==1){if(!sequence_index)stream800(6,15.0,113,128.0,reverse,false);if(sequence_index==1)stream800(10,25.0,113,128.0,reverse,false);}
        if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
        if(!sequence_index){
            if(!frame_timer && frame_index==3 && work_flag_0==1){charge(-35,155.0);return;}
            if(!frame_timer && frame_index==5)start800(low,high,false);
        }
        if(sequence_index==1 && !frame_timer && frame_index==3)start800(low,high,false);
    }
    __forceinline void emit801(float *p,double xoff,double yoff) {
        if(xoff==0.0) {
            spawn(801,
                  static_cast<float>(komachi_cosine(-p[0])*150.0*facing+position_x),
                  static_cast<float>(komachi_sine(-p[0])*150.0+position_y+yoff),
                  static_cast<unsigned char>(facing),1,p,3);
        } else {
            spawn(801,
                  static_cast<float>((komachi_cosine(-p[0])*150.0+xoff)*facing+position_x),
                  static_cast<float>(komachi_sine(-p[0])*150.0+position_y+yoff),
                  static_cast<unsigned char>(facing),1,p,3);
        }
    }
    __forceinline void fan801(double spread,double second,float second_speed,double xoff,double yoff,bool charged,float low,float high) {
        charge_card_gauge(50);dispatch_character_wave_handle(2);collision_result=1;counter(200,60);aim(low,high);
        float p[3]={static_cast<float>(work_float_2+spread),20.0f,2.0f};emit801(p,xoff,yoff);
        p[0]=static_cast<float>(work_float_2-spread);emit801(p,xoff,yoff);
        if(charged){p[0]=static_cast<float>(work_float_2+second);p[1]=second_speed;p[2]=2.0f;emit801(p,xoff,yoff);p[0]=static_cast<float>(work_float_2-second);emit801(p,xoff,yoff);}
    }

    __forceinline void skill_cost(int wave) {counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(wave);}
    __forceinline void shot811(float mode,float extra) {
        float p[3]={0.0f,0.0f,mode};spawn(811,position_x,position_y,ufacing(),1,p,3);
        if(skill_level_4>=4){p[2]=extra;spawn(811,position_x,position_y,ufacing(),1,p,3);}skill_cost(16);
    }
    __forceinline void ground811(float mode,float extra) {
        landing();skill_index=4;if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
        if(!sequence_index && !frame_timer && frame_index==10)shot811(mode,extra);
    }
    __forceinline void stream815(double speed) {
        landing();skill_index=1;
        if(work_short_0==1){
            int limit=5;if(skill_level_1>=2)limit=6;if(skill_level_1>=4)limit=8;
            if(work_short_1<limit){
                if(!(work_short_2%3)){float p[3];p[0]=static_cast<float>(-80.0-static_cast<double>(static_cast<float>(komachi_random(20))));p[1]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(50)))*static_cast<double>(0.1f)+speed);p[2]=0.0f;
                    spawn(815,static_cast<float>(113*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);++work_short_1;}
                ++work_short_2;
            }
        }
        if(advance())set_action_and_finalize(0);
        if(!frame_timer && frame_index==10){work_short_0=1;dispatch_character_wave_handle(12);counter(200,120);charge_card_gauge(50);}
    }
    __forceinline bool sweep817(float mode,double speed,int timeout) {
        if(remaining_hits>0 && collision_result && ++work_short_0>=5){collision_result=0;work_short_0=0;}
        if(!(sequence_time%5)){dispatch_character_wave_handle(29);float p[3]={mode,static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(5)))+speed),0.0f};spawn_offset(817,120,140.0,p,3);}
        if(!(sequence_time%15)){
            for(int angle=0;angle<360;angle+=60){float p[3]={static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(30)))+(static_cast<double>(angle)+30.0)),10.0f,2.0f};
                spawn_ring817(p,120);}
        }
        if(sequence_time>=timeout){next_sequence_block();return true;}return false;
    }
    __forceinline void sweep_entry() {effect(127,position_x,position_y,ufacing(),-1);dispatch_character_wave_handle(18);counter(200,120);charge_card_gauge(50);}

    __forceinline void pair821(float mode) {
        float p[3]={mode,10.0f,0.0f};spawn(821,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
        p[2]=4.0f;spawn(821,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),-1,p,3);skill_cost(19);
    }
    __forceinline void ground821(int &control) {
        landing();skill_index=6;if(!control)work_flag_0=0;if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
        if(!sequence_index){
            if(!frame_timer && frame_index==7 && work_flag_0){charge(-100,164.0);return;}
            if(!frame_timer && frame_index==10)pair821(1.0f);
        }
        if(sequence_index==1 && !frame_timer && frame_index==4)pair821(2.0f);
    }
    __forceinline void accelerate822() {
        work_float_0=static_cast<float>(work_float_0+static_cast<double>(0.2f));double limit=skill_level_10*1.5+4.0;
        if(limit<work_float_0)work_float_0=static_cast<float>(limit);
    }
    __forceinline void publish822() {
        KomachiActionStateView *other=peer();corner_pushback=work_float_0;
        if((other->position_x>position_x && other->facing==1) ||
           (other->position_x<position_x && other->facing==-1))corner_pushback=-work_float_0;
    }
    __forceinline void movement822(int &control,int &alternate,bool clear_first) {
        landing();skill_index=10;if(!control)work_flag_0=0;
        if(!sequence_index && frame_index>=4){accelerate822();publish822();}
        if(sequence_index==1){
            accelerate822();
            if(!(sequence_time%3)){float p[3]={static_cast<float>(komachi_random(360)),static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(150)))+250.0),0.0f};spawn(822,position_x,position_y,facing,1,p,3);}
            publish822();
            if(sequence_time>=10){
                if(!work_flag_0 || sequence_time>=90){if(clear_first){collision_result=0;next_sequence_block();}else{next_sequence_block();collision_result=0;}return;}
                if(static_cast<unsigned int>(alternate)>0){select_sequence(3);collision_result=0;return;}
            }
        }
        if(sequence_index==2){work_float_0=static_cast<float>(work_float_0-static_cast<double>(0.4f));if(work_float_0<0.0f)work_float_0=0.0f;corner_pushback=work_float_0;if(facing==peer()->facing)corner_pushback=-work_float_0;}
        if(advance())set_action_and_finalize(0);
        if(entry(1)){dispatch_character_wave_handle(20);collision_result=1;}if(entry(3))set_action_and_finalize(0);
        if(!sequence_index && !frame_timer && frame_index==5){counter(200,120);charge_card_gauge(50);}
        if(sequence_index==2 && !frame_timer && frame_index==3){dispatch_character_wave_handle(16);
            for(int angle=0;angle<360;angle+=60){float p[3]={static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(30)))+(static_cast<double>(angle)+30.0)),10.0f,2.0f};spawn_ring817(p,120);}
        }
    }

    __forceinline void primary825() {dispatch_character_wave_handle(14);float p[3]={static_cast<float>(work_float_2-work_short_2*25.0+25.0),7.0f,0.0f};spawn_offset(825,90,180.0,p,3);++work_short_2;}
    __forceinline void ground825(int &control) {
        landing();skill_index=3;if(sequence_index<2 && !control)work_flag_0=0;
        if(work_short_0==1){
            if(!sequence_index){if(!(work_short_1%6)){collision_result=1;if(work_short_2<(skill_level_3>=4)+3)primary825();}}
            else if(!(work_short_1%6)){
                collision_result=1;int high=skill_level_3>=4;
                if(work_short_2<high+3)primary825();
                else if(work_short_3<high+2){dispatch_character_wave_handle(14);float p[3]={static_cast<float>(work_float_2-work_short_3*25.0+12.5),7.0f,0.0f};spawn_offset(825,90,180.0,p,3);++work_short_3;}
            }++work_short_1;
        }
        if(advance())set_action_and_finalize(0);if(entry(1)){set_action_and_finalize(0);return;}
        if(!sequence_index){
            if(!frame_timer && frame_index==3 && work_flag_0){charge(10,135.0);return;}
            if(!frame_timer && frame_index==5){work_short_0=1;counter(200,120);charge_card_gauge(50);aim(-20.0f,10.0f);}
        }
        if(sequence_index==1 && !frame_timer && frame_index==2){work_short_0=1;counter(200,120);charge_card_gauge(50);aim(-20.0f,10.0f);}
    }
    __forceinline void aim_short() {
        float dx=static_cast<float>((peer()->position_x-position_x)*static_cast<double>(facing));
        work_short_2=static_cast<short>(-static_cast<short>(static_cast<int>(komachi_atan(peer()->position_y-position_y,dx))));
        if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;
    }
    __forceinline void burst808() {
        float p[3];p[0]=static_cast<float>(static_cast<double>(work_short_2)+30.0-static_cast<double>(static_cast<float>(komachi_random_u32()%60u)));p[1]=15.0f;p[2]=static_cast<float>(komachi_random(4));spawn_offset(808,44,85.0,p,3);
    }
    __forceinline void ground827(int &control) {
        landing();if(!control)work_flag_0=0;
        if(work_short_0==1){
            if(!sequence_index){if(!(work_short_1%5) && work_short_2<1){dispatch_character_wave_handle(14);float p[3]={static_cast<float>(work_short_2*-60.0),7.0f,0.0f};spawn_offset(827,90,180.0,p,3);++work_short_2;}++work_short_1;}
            if(sequence_index==1){if(!(work_short_1%5) && work_short_2<2){dispatch_character_wave_handle(14);float p[3]={static_cast<float>(45.0-work_short_2*90.0),7.0f,0.0f};spawn_offset(827,90,180.0,p,3);++work_short_2;}++work_short_1;}
        }
        if(advance())set_action_and_finalize(0);if(entry(1))set_action_and_finalize(0);
        if(!sequence_index){
            if(!frame_timer && frame_index==3 && work_flag_0){charge(10,135.0);return;}
            if(!frame_timer && frame_index==4){work_short_0=1;counter(200,120);charge_card_gauge(50);}
        }
        if(sequence_index==1 && !frame_timer && frame_index==2){work_short_0=1;counter(200,120);charge_card_gauge(50);}
    }

    __forceinline void spell_flash(int xoff,double height,int outcome) {
        pending_time_stop=40;event(23);int direction=ufacing();float y=static_cast<float>(position_y+height);
        float x=xoff==0?position_x:(xoff<0?static_cast<float>(position_x-(-xoff)*static_cast<signed char>(direction)):static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x)));
        effect(115,x,y,static_cast<unsigned char>(direction),1);sequence_window(0,outcome,60);secondary_cycle();
    }
    __forceinline void ring817_at(float *p,int xoff) {
        for(int angle=0;angle<360;angle+=45){p[0]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(40)))+(static_cast<double>(angle)+30.0));p[1]=13.0f;p[2]=2.0f;
            spawn_ring817(p,xoff);}
    }
    __forceinline void spell_ground_particles(int object,int random_range,double bias,double speed,float mode) {
        float p[3];p[0]=static_cast<float>(bias-static_cast<double>(static_cast<float>(komachi_random(random_range))));p[1]=static_cast<float>(static_cast<double>(static_cast<float>(komachi_random(5)))+speed);p[2]=mode;
        spawn(object,static_cast<float>(80*signed_facing()+static_cast<double>(position_x)),position_y,ufacing(),1,p,3);
    }
    __forceinline void grab_peer() {peer()->set_action_and_finalize(102);peer()->zero_motion();next_sequence_block();}

    __forceinline void spawn_ring817(float *p,int xoff) {
        if(p[0]>=0.0f && p[0]<=180.0f){
            int direction=ufacing();float y=position_y;float x=xoff==0?position_x:static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x));
            spawn(817,x,y,static_cast<signed char>(direction),1,p,3);
        }else{
            int direction=ufacing();float y=position_y;float x=xoff==0?position_x:static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x));
            spawn(817,x,y,static_cast<signed char>(direction),-1,p,3);
        }
    }

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float field_fc;
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0x27];
    float rotation_z;
    unsigned char unknown_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x20];
    KomachiActionStateView *owner_fighter;
    unsigned char unknown_16c[0x4];
    KomachiActionStateView *opponent;
    short health;
    unsigned char unknown_176[0x2];
    int round_damage;
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char unknown_185;
    short hit_stop;
    unsigned char unknown_188[0x4];
    float hit_velocity_x;
    float hit_velocity_y;
    unsigned char unknown_194[0x2ea];
    signed char landing_slide;
    unsigned char byte_47f;
    unsigned char unknown_480[0x2];
    short spirit;
    unsigned char unknown_484[0x6];
    short pending_time_stop;
    short time_stop;
    unsigned char unknown_48e[0x1a];
    short melee_invulnerable_time;
    unsigned char unknown_4aa[0x2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char unknown_4b0[0x8];
    int weather;
    unsigned char unknown_4bc[0x9e];
    signed char hand_count;
    unsigned char unknown_55b;
    std::deque<FighterSequenceSlot> cards_55c;
    unsigned char unknown_570[0x95];
    signed char skill_level_1;
    unsigned char skill_level_2;
    signed char skill_level_3;
    signed char skill_level_4;
    signed char skill_level_5;
    unsigned char skill_level_6;
    unsigned char unknown_60b;
    signed char skill_level_8;
    unsigned char unknown_60d;
    signed char skill_level_10;
    unsigned char unknown_60f[0x35];
    int field_644;
    int field_648;
    unsigned char unknown_64c[0x8];
    unsigned char field_654;
    unsigned char byte_655;
    unsigned char unknown_656[0x56];
    float corner_pushback;
    unsigned char unknown_6b0[0x4];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    unsigned char unknown_6cc[0x60];
    unsigned char fighter_category;
    unsigned char unknown_72d[0x3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    unsigned char unknown_748[0x8];
    unsigned char work_flag_0;
    unsigned char unknown_751;
    unsigned char work_flag_2;
    unsigned char unknown_753[0x11];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char unknown_76e[0x32];
    short default_center_x;
    short default_center_y;
    unsigned char unknown_7a4[0x4];
    int field_7a8;
};

typedef char check_komachi_x_ec[offsetof(KomachiActionStateView,position_x)==0xec?1:-1];
typedef char check_komachi_y_f0[offsetof(KomachiActionStateView,position_y)==0xf0?1:-1];
typedef char check_komachi_velocity_x_f4[offsetof(KomachiActionStateView,velocity_x)==0xf4?1:-1];
typedef char check_komachi_velocity_y_f8[offsetof(KomachiActionStateView,velocity_y)==0xf8?1:-1];
typedef char check_komachi_field_fc[offsetof(KomachiActionStateView,field_fc)==0xfc?1:-1];
typedef char check_komachi_acceleration_y_100[offsetof(KomachiActionStateView,acceleration_y)==0x100?1:-1];
typedef char check_komachi_facing_104[offsetof(KomachiActionStateView,facing)==0x104?1:-1];
typedef char check_komachi_field_12c[offsetof(KomachiActionStateView,rotation_z)==0x12c?1:-1];
typedef char check_komachi_action_id_13c[offsetof(KomachiActionStateView,current_action)==0x13c?1:-1];
typedef char check_komachi_sequence_index_13e[offsetof(KomachiActionStateView,sequence_index)==0x13e?1:-1];
typedef char check_komachi_frame_index_140[offsetof(KomachiActionStateView,frame_index)==0x140?1:-1];
typedef char check_komachi_frame_timer_142[offsetof(KomachiActionStateView,frame_timer)==0x142?1:-1];
typedef char check_komachi_time_counter_144[offsetof(KomachiActionStateView,sequence_time)==0x144?1:-1];
typedef char check_komachi_fighter_168[offsetof(KomachiActionStateView,owner_fighter)==0x168?1:-1];
typedef char check_komachi_fighter_170[offsetof(KomachiActionStateView,opponent)==0x170?1:-1];
typedef char check_komachi_word_174[offsetof(KomachiActionStateView,health)==0x174?1:-1];
typedef char check_komachi_hit_178[offsetof(KomachiActionStateView,round_damage)==0x178?1:-1];
typedef char check_komachi_field_17c[offsetof(KomachiActionStateView,skill_index)==0x17c?1:-1];
typedef char check_komachi_field_180[offsetof(KomachiActionStateView,collision_result)==0x180?1:-1];
typedef char check_komachi_byte_184[offsetof(KomachiActionStateView,remaining_hits)==0x184?1:-1];
typedef char check_komachi_word_186[offsetof(KomachiActionStateView,hit_stop)==0x186?1:-1];
typedef char check_komachi_field_18c[offsetof(KomachiActionStateView,hit_velocity_x)==0x18c?1:-1];
typedef char check_komachi_field_190[offsetof(KomachiActionStateView,hit_velocity_y)==0x190?1:-1];
typedef char check_komachi_byte_47e[offsetof(KomachiActionStateView,landing_slide)==0x47e?1:-1];
typedef char check_komachi_byte_47f[offsetof(KomachiActionStateView,byte_47f)==0x47f?1:-1];
typedef char check_komachi_word_482[offsetof(KomachiActionStateView,spirit)==0x482?1:-1];
typedef char check_komachi_word_48a[offsetof(KomachiActionStateView,pending_time_stop)==0x48a?1:-1];
typedef char check_komachi_word_48c[offsetof(KomachiActionStateView,time_stop)==0x48c?1:-1];
typedef char check_komachi_word_4a8[offsetof(KomachiActionStateView,melee_invulnerable_time)==0x4a8?1:-1];
typedef char check_komachi_word_4ac[offsetof(KomachiActionStateView,bullet_invulnerable_time)==0x4ac?1:-1];
typedef char check_komachi_word_4ae[offsetof(KomachiActionStateView,graze_time)==0x4ae?1:-1];
typedef char check_komachi_field_4b8[offsetof(KomachiActionStateView,weather)==0x4b8?1:-1];
typedef char check_komachi_byte_55a[offsetof(KomachiActionStateView,hand_count)==0x55a?1:-1];
typedef char check_komachi_cards_55c[offsetof(KomachiActionStateView,cards_55c)==0x55c?1:-1];
typedef char check_komachi_byte_605[offsetof(KomachiActionStateView,skill_level_1)==0x605?1:-1];
typedef char check_komachi_byte_606[offsetof(KomachiActionStateView,skill_level_2)==0x606?1:-1];
typedef char check_komachi_byte_607[offsetof(KomachiActionStateView,skill_level_3)==0x607?1:-1];
typedef char check_komachi_byte_608[offsetof(KomachiActionStateView,skill_level_4)==0x608?1:-1];
typedef char check_komachi_byte_609[offsetof(KomachiActionStateView,skill_level_5)==0x609?1:-1];
typedef char check_komachi_byte_60a[offsetof(KomachiActionStateView,skill_level_6)==0x60a?1:-1];
typedef char check_komachi_byte_60c[offsetof(KomachiActionStateView,skill_level_8)==0x60c?1:-1];
typedef char check_komachi_byte_60e[offsetof(KomachiActionStateView,skill_level_10)==0x60e?1:-1];
typedef char check_komachi_field_644[offsetof(KomachiActionStateView,field_644)==0x644?1:-1];
typedef char check_komachi_field_648[offsetof(KomachiActionStateView,field_648)==0x648?1:-1];
typedef char check_komachi_field_654[offsetof(KomachiActionStateView,field_654)==0x654?1:-1];
typedef char check_komachi_byte_655[offsetof(KomachiActionStateView,byte_655)==0x655?1:-1];
typedef char check_komachi_field_6ac[offsetof(KomachiActionStateView,corner_pushback)==0x6ac?1:-1];
typedef char check_komachi_field_6b4[offsetof(KomachiActionStateView,input_horizontal)==0x6b4?1:-1];
typedef char check_komachi_field_6b8[offsetof(KomachiActionStateView,input_vertical)==0x6b8?1:-1];
typedef char check_komachi_field_6bc[offsetof(KomachiActionStateView,input_a)==0x6bc?1:-1];
typedef char check_komachi_field_6c0[offsetof(KomachiActionStateView,input_b)==0x6c0?1:-1];
typedef char check_komachi_field_6c4[offsetof(KomachiActionStateView,input_c)==0x6c4?1:-1];
typedef char check_komachi_field_6c8[offsetof(KomachiActionStateView,input_d)==0x6c8?1:-1];
typedef char check_komachi_byte_72c[offsetof(KomachiActionStateView,fighter_category)==0x72c?1:-1];
typedef char check_komachi_word_730[offsetof(KomachiActionStateView,work_short_0)==0x730?1:-1];
typedef char check_komachi_word_732[offsetof(KomachiActionStateView,work_short_1)==0x732?1:-1];
typedef char check_komachi_word_734[offsetof(KomachiActionStateView,work_short_2)==0x734?1:-1];
typedef char check_komachi_word_736[offsetof(KomachiActionStateView,work_short_3)==0x736?1:-1];
typedef char check_komachi_word_738[offsetof(KomachiActionStateView,work_short_4)==0x738?1:-1];
typedef char check_komachi_field_73c[offsetof(KomachiActionStateView,work_float_0)==0x73c?1:-1];
typedef char check_komachi_field_740[offsetof(KomachiActionStateView,work_float_1)==0x740?1:-1];
typedef char check_komachi_field_744[offsetof(KomachiActionStateView,work_float_2)==0x744?1:-1];
typedef char check_komachi_byte_750[offsetof(KomachiActionStateView,work_flag_0)==0x750?1:-1];
typedef char check_komachi_field_752[offsetof(KomachiActionStateView,work_flag_2)==0x752?1:-1];
typedef char check_komachi_word_764[offsetof(KomachiActionStateView,control_word_0)==0x764?1:-1];
typedef char check_komachi_word_766[offsetof(KomachiActionStateView,control_word_1)==0x766?1:-1];
typedef char check_komachi_word_768[offsetof(KomachiActionStateView,control_delay)==0x768?1:-1];
typedef char check_komachi_word_76a[offsetof(KomachiActionStateView,control_phase)==0x76a?1:-1];
typedef char check_komachi_word_76c[offsetof(KomachiActionStateView,control_step)==0x76c?1:-1];
typedef char check_komachi_word_7a0[offsetof(KomachiActionStateView,default_center_x)==0x7a0?1:-1];
typedef char check_komachi_word_7a2[offsetof(KomachiActionStateView,default_center_y)==0x7a2?1:-1];
typedef char check_komachi_field_7a8[offsetof(KomachiActionStateView,field_7a8)==0x7a8?1:-1];
}
