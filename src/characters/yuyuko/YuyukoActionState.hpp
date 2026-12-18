#pragma once
#include <math.h>
#include <stddef.h>
namespace th105 {
class YuyukoActionStateView;
extern int g_battle_difficulty;
unsigned __cdecl yuyuko_random(int);
unsigned __cdecl yuyuko_random_u32();
float __cdecl yuyuko_atan(float,float);
float __cdecl yuyuko_sine(float);
float __cdecl yuyuko_cosine(float);
float __cdecl yuyuko_square(float);
float __fastcall yuyuko_surface(YuyukoActionStateView *);
int __fastcall yuyuko_on_surface(YuyukoActionStateView *);
struct YuyukoActionScratch { void reset(); };
// Partial receiver; never instantiate as a recovered complete Character.
class YuyukoActionStateView {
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
    void dispatch_action_state_vslot28();
    unsigned char landing();
    int crossed();
    unsigned char advance();
    void zero_motion();
    void event(unsigned);
    void layout(float);
    void effect(int,float,float,unsigned char,int);
    int spawn(int,float,float,signed char,int,const void *,int);
    void counter(short,int);
    int charge_card_gauge(int);
    void flip();
    unsigned char directional(int);
    void texture(signed char,short);
    void finalize(int);
    void copy_health();
    void sequence_window(signed char,int,int);
    void secondary_cycle();
    void common_update();

    __forceinline void idle_motion() {
        if(!landing_slide)zero_motion();
        else {
        if(velocity_x>0.0f) {
            velocity_x=static_cast<float>(velocity_x-0.5);
            if(velocity_x<0.0f){zero_motion();landing_slide=0;}
        }
        if(velocity_x<0.0f) {
            velocity_x=static_cast<float>(velocity_x+0.5);
            if(velocity_x>0.0f){zero_motion();landing_slide=0;}
        }
        }
    }
    __forceinline void ground_face() {
        if(position_x>static_cast<double>(peer()->position_x))facing=-1;
        if(position_x<static_cast<double>(peer()->position_x))facing=1;
    }
    __forceinline void dash_dust(bool reverse) {
        double base=position_x+50.0;
        effect(124,static_cast<float>(base-static_cast<float>(yuyuko_random_u32()%100u)),
               static_cast<float>(static_cast<float>(yuyuko_random_u32()%200u)+position_y),reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
    }
    __forceinline void dash_effects(bool reverse,double height,bool ahead) {
        effect(125,ahead?80*static_cast<signed char>(reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing))+position_x:position_x,
               position_y+height,reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
        effect(126,position_x,position_y+height,
               reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
        event(31);
    }
    __forceinline void release_flight(int sequence) {
        if(static_cast<unsigned char>(facing)==1) {
            if(position_x>peer()->position_x) {
                facing=-1;velocity_x=-velocity_x;
                select_sequence(sequence);
            } else select_sequence(sequence);
        } else {
            if(position_x<peer()->position_x) {
                facing=-facing;
                velocity_x=-velocity_x;
                select_sequence(sequence);
            } else select_sequence(sequence);
        }
    }

    __forceinline void spawn_offset(int object,int xoff,double yoff,float *p,int count) {
        int direction=static_cast<unsigned char>(facing);
        float y=yoff==0.0?position_y:(yoff<0.0?static_cast<float>(position_y-(-yoff)):static_cast<float>(position_y+yoff));
        float x=xoff==0?position_x:(xoff<0?
            static_cast<float>(position_x-static_cast<float>(-xoff*static_cast<signed char>(direction))):
            static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x)));
        spawn(object,x,y,direction,1,p,count);
    }
    __forceinline YuyukoActionStateView *peer() { return opponent; }
    __forceinline YuyukoActionStateView *owner() { return owner_fighter; }
    __forceinline int signed_facing() { return facing; }
    __forceinline void reset_action_scratch() {
        reinterpret_cast<YuyukoActionScratch *>(reinterpret_cast<unsigned char *>(this)+4)->reset();
    }
    __forceinline void decelerate(double amount,bool clear) {
        velocity_x=static_cast<float>(velocity_x-amount);
        if(velocity_x<0.0f){velocity_x=0.0f;if(clear)landing_slide=0;}
    }
    __forceinline void mode848(float mode,int xoff=0,double height=0.0) {
        float p[3]={0.0f,0.0f,mode};spawn_offset(848,xoff,height,p,3);
    }

    __forceinline void charge_flash(int xoff,double height) {
        next_sequence_block();
        int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+height);
        float x=static_cast<float>(position_x-static_cast<float>(-xoff*static_cast<signed char>(direction)));
        effect(62,x,y,direction,1);
    }
    __forceinline void aim_fan() {
        float dx=static_cast<float>((peer()->position_x-position_x)*static_cast<double>(signed_facing()));
        work_short_2=static_cast<short>(-static_cast<short>(static_cast<int>(yuyuko_atan(peer()->position_y-position_y,dx))));
        if(work_short_2<-20)work_short_2=-20;
        if(work_short_2>20)work_short_2=20;
        work_short_0=1;counter(200,45);
    }

    __forceinline void fan_charge() {
        effect(62,position_x,static_cast<float>(position_y+150.0),static_cast<unsigned char>(facing),1);
        next_sequence_block();
    }

    __forceinline void circle801(float *p) {
        spawn(801,static_cast<float>(yuyuko_cosine(-p[0])*100.0*facing+position_x),
              static_cast<float>(yuyuko_sine(p[0])*100.0+position_y+100.0),
              static_cast<unsigned char>(facing),1,p,3);
    }

    __forceinline void spread810_loop(float *p,double base,int count) {
        for(int n=0;n<count;++n){p[0]=static_cast<float>(base-n*10);spawn_offset(810,38,177.0,p,3);}
    }
    __forceinline void spread810(double base) {
        float p[3];p[1]=6.0f;p[2]=12.0f;
        if(skill_level_0>=4)spread810_loop(p,base,6);
        else if(skill_level_0>=1)spread810_loop(p,base,5);
        else spread810_loop(p,base,4);
        charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(10);
    }
    __forceinline void shot811(float angle) {
        float p[3];p[1]=6.0f;p[2]=12.0f;p[0]=angle;
        spawn_offset(811,38,177.0,p,3);charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(6);
    }

    __forceinline void arc812_emit(float limit,double angle_scale,double speed_scale) {
        if(work_float_1<limit) {
            float p[4];p[0]=static_cast<float>(80.0-work_float_1*9.0);
            p[1]=static_cast<float>(yuyuko_sine(static_cast<float>(work_float_1*angle_scale))*speed_scale+2.0);
            p[2]=0.0f;p[3]=work_float_1;
            spawn(812,static_cast<float>((yuyuko_cosine(-p[0])*100.0+(work_float_1*5.0-85.0))*facing+position_x),
                  static_cast<float>(yuyuko_sine(-p[0])*40.0+(static_cast<double>(position_y)+120.0)),
                  static_cast<unsigned char>(facing),1,p,4);
        }
        work_float_1=static_cast<float>(work_float_1+1.0);
    }

    __forceinline void spread815(int step,double bias,bool ground_first) {
        collision_result=1;float p[3]={0.0f,0.0f,0.0f};spawn_offset(815,95,150.0,p,3);p[2]=1.0f;
        for(int n=0;n<step*5;n+=step){p[0]=static_cast<float>(n-bias);spawn_offset(815,95,150.0,p,3);}
        if(ground_first){charge_card_gauge(50);dispatch_character_wave_handle(12);}else{dispatch_character_wave_handle(12);charge_card_gauge(50);}
        counter(200,120);
    }

    __forceinline void ring820(float mode) {
        charge_card_gauge(50);counter(200,120);dispatch_character_wave_handle(13);collision_result=1;
        float p[3];int n=0;
        for(int angle=0;angle<360;++n,angle+=60) {
            p[0]=static_cast<float>(angle);p[1]=300.0f;p[2]=mode;
            spawn(820,static_cast<float>((yuyuko_cosine(static_cast<float>(static_cast<float>(n)*60.0))*300.0+50.0)*facing+position_x),
                  static_cast<float>(yuyuko_sine(static_cast<float>(static_cast<float>(n)-6.0))*300.0+(position_y+170.0)),
                  static_cast<unsigned char>(facing),1,p,3);
        }
    }

    __forceinline void petal826(int xoff,double height) {
        float p[3]={static_cast<float>(yuyuko_random(360)),0.0f,0.0f};spawn_offset(826,xoff,height,p,3);
    }

    __forceinline void spell_flash(int xoff,double height,int outcome) {
        pending_time_stop=40;event(23);
        effect(115,xoff==0?position_x:xoff<0?static_cast<float>(position_x-static_cast<float>(-xoff*facing)):
               static_cast<float>(xoff*facing+static_cast<double>(position_x)),
               static_cast<float>(position_y+height),static_cast<unsigned char>(facing),1);
        sequence_window(0,outcome,60);secondary_cycle();
    }
    __forceinline void orbit_spell(int object,float *p,bool reverse) {
        if(reverse) {
            spawn(object,static_cast<float>(position_x-yuyuko_cosine(-p[0])*100.0*facing),
                  static_cast<float>(yuyuko_sine(-p[0])*100.0+position_y+100.0),
                  static_cast<unsigned char>(-facing),1,p,3);
        } else {
            spawn(object,static_cast<float>(yuyuko_cosine(-p[0])*100.0*facing+position_x),
                  static_cast<float>(yuyuko_sine(-p[0])*100.0+position_y+100.0),
                  static_cast<unsigned char>(facing),1,p,3);
        }
    }
    __forceinline void ring_spell(int object,bool growing) {
        float p[3];
        for(float n=0.0f;n<12.0f;n=static_cast<float>(n+1.0)) {
            double angle=n*30.0;
            p[0]=static_cast<float>(angle);p[1]=growing?static_cast<float>(work_float_1+4.0):4.0f;p[2]=0.0f;orbit_spell(object,p,false);
            p[0]=static_cast<float>(angle);p[1]=growing?static_cast<float>(work_float_1+4.0):4.0f;p[2]=0.0f;orbit_spell(object,p,true);
            p[0]=static_cast<float>(angle+15.0);p[1]=growing?static_cast<float>(work_float_1+7.0):7.0f;p[2]=2.0f;orbit_spell(object,p,false);
            p[0]=static_cast<float>(angle+15.0);p[1]=growing?static_cast<float>(work_float_1+7.0):7.0f;p[2]=2.0f;orbit_spell(object,p,true);
        }
        dispatch_character_wave_handle(50);
    }
    __forceinline void pair857(bool air) {
        float radius=static_cast<float>(static_cast<float>(yuyuko_random(125))+50.0);
        float height=static_cast<float>(work_short_0*60.0+100.0);
        float p[3]={static_cast<float>(5.0-static_cast<float>(yuyuko_random(10))),35.0f,12.0f};
        spawn(857,static_cast<float>(signed_facing()*static_cast<double>(radius)+position_x),air?static_cast<float>(position_y+height):height,static_cast<unsigned char>(facing),-1,p,3);
        spawn(857,static_cast<float>(position_x-signed_facing()*static_cast<double>(radius)),air?static_cast<float>(position_y+height):height,static_cast<unsigned char>(facing),1,p,3);
        dispatch_character_wave_handle(16);++work_short_0;
    }
    __forceinline void difficulty900(float *p,bool every_wave) {
        float phase=static_cast<float>(yuyuko_random(360));if(!every_wave)dispatch_character_wave_handle(13);
        int n=0;
        for(int angle=0;angle<360;++n,angle+=40) {
            if(every_wave)dispatch_character_wave_handle(13);
            p[0]=static_cast<float>(static_cast<double>(angle)+phase);p[1]=700.0f;p[2]=0.0f;
            spawn(900,static_cast<float>((yuyuko_cosine(static_cast<float>(static_cast<float>(n)*60.0))*300.0+50.0)*facing+position_x),
                  static_cast<float>(yuyuko_sine(static_cast<float>(static_cast<float>(n)-6.0))*300.0+(position_y+170.0)),
                  static_cast<unsigned char>(facing),1,p,3);
        }
    }
    __forceinline void difficulty901(float *p,int period,double turn) {
        if(!sequence_time)work_float_1=static_cast<float>(yuyuko_random(360));
        if(sequence_time%period==0 && work_float_0<=100.0f) {
        dispatch_character_wave_handle(10);p[0]=static_cast<float>(work_float_0*turn+work_float_1);p[1]=6.0f;p[2]=0.0f;
        spawn_offset(901,0,120.0,p,3);p[2]=5.0f;spawn_offset(901,0,120.0,p,3);work_float_0=static_cast<float>(work_float_0+1.0);
        }
    }
    __forceinline void fade_alpha() {
        if(sequence_index==1){if(color_alpha>=6)color_alpha-=6;else color_alpha=0;}
        if(sequence_index==3){if(color_alpha<=249)color_alpha+=6;else color_alpha=255;}
    }
    __forceinline void finish_story_state() {
        byte_655=1;finalize(-1);texture(2,-1);copy_health();control_step=0;control_phase=1;
        control_word_1=0;control_delay=0;control_word_0=0;event(23);
    }

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0xe];
    unsigned char color_alpha;
    unsigned char unknown_114[0x28];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x20];
    YuyukoActionStateView * owner_fighter;
    unsigned char unknown_16c[0x4];
    YuyukoActionStateView * opponent;
    short health;
    unsigned char unknown_176[0x6];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    unsigned char unknown_184[0x2];
    short hit_stop;
    unsigned char unknown_188[0x2f6];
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
    unsigned char unknown_4bc[0x148];
    signed char skill_level_0;
    unsigned char unknown_605[0x5];
    signed char skill_level_6;
    unsigned char unknown_60b[0x4a];
    unsigned char byte_655;
    unsigned char unknown_656[0x5e];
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
    unsigned char work_flag_1;
    unsigned char unknown_752[0x12];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char unknown_76e[0x32];
    short default_center_x;
    short default_center_y;
};
typedef char check_yuyuko_x_ec[offsetof(YuyukoActionStateView,position_x)==0xec?1:-1];
typedef char check_yuyuko_y_f0[offsetof(YuyukoActionStateView,position_y)==0xf0?1:-1];
typedef char check_yuyuko_velocity_x_f4[offsetof(YuyukoActionStateView,velocity_x)==0xf4?1:-1];
typedef char check_yuyuko_velocity_y_f8[offsetof(YuyukoActionStateView,velocity_y)==0xf8?1:-1];
typedef char check_yuyuko_acceleration_y_100[offsetof(YuyukoActionStateView,acceleration_y)==0x100?1:-1];
typedef char check_yuyuko_facing_104[offsetof(YuyukoActionStateView,facing)==0x104?1:-1];
typedef char check_yuyuko_byte_113[offsetof(YuyukoActionStateView,color_alpha)==0x113?1:-1];
typedef char check_yuyuko_action_id_13c[offsetof(YuyukoActionStateView,current_action)==0x13c?1:-1];
typedef char check_yuyuko_sequence_index_13e[offsetof(YuyukoActionStateView,sequence_index)==0x13e?1:-1];
typedef char check_yuyuko_frame_index_140[offsetof(YuyukoActionStateView,frame_index)==0x140?1:-1];
typedef char check_yuyuko_frame_timer_142[offsetof(YuyukoActionStateView,frame_timer)==0x142?1:-1];
typedef char check_yuyuko_time_counter_144[offsetof(YuyukoActionStateView,sequence_time)==0x144?1:-1];
typedef char check_yuyuko_fighter_168[offsetof(YuyukoActionStateView,owner_fighter)==0x168?1:-1];
typedef char check_yuyuko_fighter_170[offsetof(YuyukoActionStateView,opponent)==0x170?1:-1];
typedef char check_yuyuko_word_174[offsetof(YuyukoActionStateView,health)==0x174?1:-1];
typedef char check_yuyuko_byte_17c[offsetof(YuyukoActionStateView,skill_index)==0x17c?1:-1];
typedef char check_yuyuko_field_180[offsetof(YuyukoActionStateView,collision_result)==0x180?1:-1];
typedef char check_yuyuko_word_186[offsetof(YuyukoActionStateView,hit_stop)==0x186?1:-1];
typedef char check_yuyuko_byte_47e[offsetof(YuyukoActionStateView,landing_slide)==0x47e?1:-1];
typedef char check_yuyuko_byte_47f[offsetof(YuyukoActionStateView,byte_47f)==0x47f?1:-1];
typedef char check_yuyuko_word_482[offsetof(YuyukoActionStateView,spirit)==0x482?1:-1];
typedef char check_yuyuko_word_48a[offsetof(YuyukoActionStateView,pending_time_stop)==0x48a?1:-1];
typedef char check_yuyuko_word_48c[offsetof(YuyukoActionStateView,time_stop)==0x48c?1:-1];
typedef char check_yuyuko_word_4a8[offsetof(YuyukoActionStateView,melee_invulnerable_time)==0x4a8?1:-1];
typedef char check_yuyuko_word_4ac[offsetof(YuyukoActionStateView,bullet_invulnerable_time)==0x4ac?1:-1];
typedef char check_yuyuko_word_4ae[offsetof(YuyukoActionStateView,graze_time)==0x4ae?1:-1];
typedef char check_yuyuko_field_4b8[offsetof(YuyukoActionStateView,weather)==0x4b8?1:-1];
typedef char check_yuyuko_byte_604[offsetof(YuyukoActionStateView,skill_level_0)==0x604?1:-1];
typedef char check_yuyuko_byte_60a[offsetof(YuyukoActionStateView,skill_level_6)==0x60a?1:-1];
typedef char check_yuyuko_byte_655[offsetof(YuyukoActionStateView,byte_655)==0x655?1:-1];
typedef char check_yuyuko_field_6b4[offsetof(YuyukoActionStateView,input_horizontal)==0x6b4?1:-1];
typedef char check_yuyuko_field_6b8[offsetof(YuyukoActionStateView,input_vertical)==0x6b8?1:-1];
typedef char check_yuyuko_field_6bc[offsetof(YuyukoActionStateView,input_a)==0x6bc?1:-1];
typedef char check_yuyuko_field_6c0[offsetof(YuyukoActionStateView,input_b)==0x6c0?1:-1];
typedef char check_yuyuko_field_6c4[offsetof(YuyukoActionStateView,input_c)==0x6c4?1:-1];
typedef char check_yuyuko_field_6c8[offsetof(YuyukoActionStateView,input_d)==0x6c8?1:-1];
typedef char check_yuyuko_byte_72c[offsetof(YuyukoActionStateView,fighter_category)==0x72c?1:-1];
typedef char check_yuyuko_word_730[offsetof(YuyukoActionStateView,work_short_0)==0x730?1:-1];
typedef char check_yuyuko_word_732[offsetof(YuyukoActionStateView,work_short_1)==0x732?1:-1];
typedef char check_yuyuko_word_734[offsetof(YuyukoActionStateView,work_short_2)==0x734?1:-1];
typedef char check_yuyuko_word_736[offsetof(YuyukoActionStateView,work_short_3)==0x736?1:-1];
typedef char check_yuyuko_word_738[offsetof(YuyukoActionStateView,work_short_4)==0x738?1:-1];
typedef char check_yuyuko_field_73c[offsetof(YuyukoActionStateView,work_float_0)==0x73c?1:-1];
typedef char check_yuyuko_field_740[offsetof(YuyukoActionStateView,work_float_1)==0x740?1:-1];
typedef char check_yuyuko_field_744[offsetof(YuyukoActionStateView,work_float_2)==0x744?1:-1];
typedef char check_yuyuko_byte_750[offsetof(YuyukoActionStateView,work_flag_0)==0x750?1:-1];
typedef char check_yuyuko_byte_751[offsetof(YuyukoActionStateView,work_flag_1)==0x751?1:-1];
typedef char check_yuyuko_word_764[offsetof(YuyukoActionStateView,control_word_0)==0x764?1:-1];
typedef char check_yuyuko_word_766[offsetof(YuyukoActionStateView,control_word_1)==0x766?1:-1];
typedef char check_yuyuko_word_768[offsetof(YuyukoActionStateView,control_delay)==0x768?1:-1];
typedef char check_yuyuko_word_76a[offsetof(YuyukoActionStateView,control_phase)==0x76a?1:-1];
typedef char check_yuyuko_word_76c[offsetof(YuyukoActionStateView,control_step)==0x76c?1:-1];
typedef char check_yuyuko_word_7a0[offsetof(YuyukoActionStateView,default_center_x)==0x7a0?1:-1];
typedef char check_yuyuko_word_7a2[offsetof(YuyukoActionStateView,default_center_y)==0x7a2?1:-1];
}
