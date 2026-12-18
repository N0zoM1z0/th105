#pragma once
#include <math.h>
#include <stddef.h>
namespace th105 {
class PatchouliActionStateView;
extern int g_battle_difficulty;
unsigned __cdecl patchouli_random(int);
unsigned __cdecl patchouli_random_u32();
float __cdecl patchouli_atan(float,float);
float __cdecl patchouli_sine(float);
float __cdecl patchouli_cosine(float);
float __cdecl patchouli_square(float);
float __fastcall patchouli_surface(PatchouliActionStateView *);
int __fastcall patchouli_on_surface(PatchouliActionStateView *);
struct PatchouliActionScratch { void reset(); };
// Pointer-only extension; never instantiate as a recovered complete Character.
class PatchouliActionStateView {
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
        if(position_x>static_cast<double>(opponent->position_x))facing=-1;
        if(position_x<static_cast<double>(opponent->position_x))facing=1;
    }
    __forceinline void dash_dust(bool reverse) {
        double base=position_x+50.0;
        effect(124,static_cast<float>(base-static_cast<float>(patchouli_random_u32()%100u)),
               static_cast<float>(static_cast<float>(patchouli_random_u32()%200u)+position_y),reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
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
            if(position_x>opponent->position_x) {
                facing=-1;velocity_x=-velocity_x;
                select_sequence(sequence);
            } else select_sequence(sequence);
        } else {
            if(position_x<opponent->position_x) {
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
    __forceinline void ring820_ground(float *p,int xoff) {
        for(int angle=0;angle<360;angle+=45) {
            p[0]=static_cast<float>(patchouli_random(30)+angle);
            if(p[0]<0.0f || p[0]<180.0f)work_short_0=1;else work_short_0=-1;
            spawn(820,patchouli_cosine(-p[0])*50.0+position_x+static_cast<float>(xoff*facing),
                  patchouli_sine(-p[0])*50.0*0.25+position_y,
                  static_cast<unsigned char>(facing),static_cast<unsigned char>(work_short_0),p,3);
        }
    }

    __forceinline void aim(float low,float high) {
        float dx=static_cast<float>((opponent->position_x-position_x)*static_cast<double>(facing));
        work_float_2=-patchouli_atan(opponent->position_y-position_y,dx);
        if(work_float_2<low)work_float_2=low;
        if(work_float_2>high)work_float_2=high;
    }
    __forceinline void charge_effect(int xoff,double height) {
        int direction=static_cast<unsigned char>(facing);
        float y=static_cast<float>(position_y+height);
        float x=xoff<0?static_cast<float>(position_x-static_cast<float>(-xoff*static_cast<signed char>(direction))):
            static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x));
        effect(62,x,y,direction,1);next_sequence_block();
    }
    __forceinline void fan800_emit(int xoff,double height,double spread) {
        collision_result=1;charge_card_gauge(10);
        float p[3]={static_cast<float>(-15*work_short_1+static_cast<double>(work_float_2)+spread),12.0f,0.0f};
        spawn_offset(800,xoff,height,p,3);dispatch_character_wave_handle(0);++work_short_1;
    }
    __forceinline void ground_fan_tick(int xoff,double height) {
        if(work_short_0>0) {
            ++work_short_0;
            if(!sequence_index) {
                if(work_short_0%3==1 && work_short_1<3)fan800_emit(xoff,height,15.0);
            } else if(work_short_0%3==1 && work_short_1<5)fan800_emit(xoff,height,30.0);
        }
    }
    __forceinline void air_fan_tick(int xoff,double height) {
        if(work_short_0>0) {
            ++work_short_0;
            if(!sequence_index && work_short_0%3==1 && work_short_1<3)fan800_emit(xoff,height,15.0);
            if(sequence_index==1 && work_short_0%3==1 && work_short_1<5)fan800_emit(xoff,height,30.0);
        }
    }
    __forceinline void air_fan_motion() {
        if(sequence_index==2)landing();
        if(!input_b)work_flag_0=0;
        if(sequence_index<=1) {
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())) {
                zero_motion();select_sequence(2);position_y=patchouli_surface(this);
            }
        }
    }

    __forceinline void burst800(int xoff,double height) {
        if(work_short_0>0) {
        work_short_0=0;
        if(!sequence_index) {
            float p[3];float n=0.0f;collision_result=1;
            for(;n<4.0f;n=static_cast<float>(n+1.0)) {
                p[0]=static_cast<float>(n*40.0-60.0);p[1]=15.0f;p[2]=2.0f;
                spawn_offset(800,xoff,height,p,3);
            }
        } else {
            float p[3];float n=0.0f;collision_result=1;
            for(;n<7.0f;n=static_cast<float>(n+1.0)) {
                p[0]=static_cast<float>(n*25.0-75.0);p[1]=15.0f;p[2]=2.0f;
                spawn_offset(800,xoff,height,p,3);
            }
        }
        }
    }
    __forceinline void pair801_emit(int bound,double center,int xoff,double height) {
        collision_result=1;charge_card_gauge(5);
        float p[3]={static_cast<float>(static_cast<float>(patchouli_random(bound))-center),25.0f,6.0f};
        spawn_offset(801,xoff,height,p,3);p[2]=7.0f;spawn_offset(801,xoff,height,p,3);
        dispatch_character_wave_handle(2);++work_short_1;
    }
    __forceinline void pair801_tick(int xoff,double height) {
        if(work_short_0>0) {
            ++work_short_0;
            if(!sequence_index) {
                if(work_short_0%2==1 && work_short_1<5)pair801_emit(16,8.0,xoff,height);
            } else if(sequence_index==1 && work_short_0%2==1 && work_short_1<10)pair801_emit(30,15.0,xoff,height);
        }
    }
    __forceinline void circle801() {
        float p[3];p[1]=5.0f;p[2]=0.0f;
        for(int angle=0;angle<315;angle+=45){p[0]=static_cast<float>(angle);spawn_offset(801,100,140.0,p,3);}
        p[2]=2.0f;spawn_offset(801,100,140.0,p,3);
    }

    __forceinline void ground810_emit(float speed,float mode) {
        float p[3]={0.0f,speed,mode};spawn_offset(810,60,114.0,p,3);
        int direction=static_cast<unsigned char>(facing);
        effect(128,static_cast<float>(200*static_cast<signed char>(direction)+static_cast<double>(position_x)),
               position_y,direction,-1);
    }
    __forceinline void ring820_surface(float *p) {
        for(int angle=0;angle<360;angle+=45) {
            p[0]=static_cast<float>(patchouli_random(30)+angle);
            if(p[0]<0.0f || p[0]<180.0f)work_short_0=1;else work_short_0=-1;
            double wave=patchouli_sine(-p[0])*75.0*0.25;
            spawn(820,
                patchouli_cosine(-p[0])*75.0+position_x,
                patchouli_surface(this)+wave,static_cast<unsigned char>(facing),static_cast<unsigned char>(work_short_0),p,3);
        }
    }
    __forceinline void orbit825(float *p) {
        spawn(825,(patchouli_cosine(-p[0])*200.0-100.0)*facing+position_x,
              patchouli_sine(-p[0])*200.0+position_y+100.0,
              static_cast<unsigned char>(facing),1,p,3);
    }

    __forceinline void spell_flash(int xoff,double height,int outcome) {
        pending_time_stop=40;event(23);
        int direction=static_cast<unsigned char>(facing);float y=static_cast<float>(position_y+height);
        float x=xoff<0?static_cast<float>(position_x-static_cast<float>(-xoff*static_cast<signed char>(direction))):
            static_cast<float>(xoff*static_cast<signed char>(direction)+static_cast<double>(position_x));
        effect(115,x,y,direction,1);sequence_window(0,outcome,60);secondary_cycle();
    }
    __forceinline void orbit852(float *p,double radius) {
        spawn(852,patchouli_cosine(-p[0])*radius*facing+position_x,
              patchouli_sine(p[0])*radius+(static_cast<double>(position_y)+100.0),
              static_cast<unsigned char>(facing),1,p,3);
    }

    __forceinline bool entry(short seq) {
        return !sequence_time && !frame_timer && !frame_index && sequence_index==seq;
    }
    __forceinline void reset_action_scratch() {
        reinterpret_cast<PatchouliActionScratch *>(reinterpret_cast<unsigned char *>(this)+4)->reset();
    }
    __forceinline void orbit900(float *p,float &angle) {
        spawn(900,patchouli_cosine(-angle)*150.0*facing+position_x,
              patchouli_sine(-angle)*150.0+(static_cast<double>(position_y)+100.0),
              static_cast<unsigned char>(facing),1,p,3);
    }

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0x37];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x20];
    PatchouliActionStateView * owner_fighter;
    unsigned char unknown_16c[0x4];
    PatchouliActionStateView * opponent;
    short health;
    unsigned char unknown_176[0x6];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char unknown_185[0x1];
    short hit_stop;
    unsigned char unknown_188[0x2f6];
    unsigned char landing_slide;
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
    signed char skill_level_1;
    signed char skill_level_2;
    signed char skill_level_3;
    signed char skill_level_4;
    signed char skill_level_5;
    signed char skill_level_6;
    unsigned char unknown_60b[0x2];
    signed char skill_level_9;
    unsigned char unknown_60e[0x47];
    unsigned char byte_655;
    unsigned char unknown_656[0x56];
    float corner_pushback;
    unsigned char unknown_6b0[0x4];
    int input_horizontal;
    int input_vertical;
    unsigned int input_a;
    unsigned int input_b;
    unsigned int input_c;
    int input_d;
    unsigned char unknown_6cc[0x60];
    unsigned char fighter_category;
    unsigned char unknown_72d[0x3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    unsigned char unknown_738[0x4];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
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
    short word_7a4;
    unsigned char unknown_7a6[0xa];
    short word_7b0;
    unsigned char unknown_7b2[0x2];
    float field_7b4;
};

typedef char check_x_ec[offsetof(PatchouliActionStateView,position_x)==0xec?1:-1];
typedef char check_y_f0[offsetof(PatchouliActionStateView,position_y)==0xf0?1:-1];
typedef char check_velocity_x_f4[offsetof(PatchouliActionStateView,velocity_x)==0xf4?1:-1];
typedef char check_velocity_y_f8[offsetof(PatchouliActionStateView,velocity_y)==0xf8?1:-1];
typedef char check_acceleration_y_100[offsetof(PatchouliActionStateView,acceleration_y)==0x100?1:-1];
typedef char check_facing_104[offsetof(PatchouliActionStateView,facing)==0x104?1:-1];
typedef char check_action_id_13c[offsetof(PatchouliActionStateView,current_action)==0x13c?1:-1];
typedef char check_sequence_index_13e[offsetof(PatchouliActionStateView,sequence_index)==0x13e?1:-1];
typedef char check_frame_index_140[offsetof(PatchouliActionStateView,frame_index)==0x140?1:-1];
typedef char check_frame_timer_142[offsetof(PatchouliActionStateView,frame_timer)==0x142?1:-1];
typedef char check_time_counter_144[offsetof(PatchouliActionStateView,sequence_time)==0x144?1:-1];
typedef char check_field_168[offsetof(PatchouliActionStateView,owner_fighter)==0x168?1:-1];
typedef char check_related_170[offsetof(PatchouliActionStateView,opponent)==0x170?1:-1];
typedef char check_word_174[offsetof(PatchouliActionStateView,health)==0x174?1:-1];
typedef char check_byte_17c[offsetof(PatchouliActionStateView,skill_index)==0x17c?1:-1];
typedef char check_field_180[offsetof(PatchouliActionStateView,collision_result)==0x180?1:-1];
typedef char check_byte_184[offsetof(PatchouliActionStateView,remaining_hits)==0x184?1:-1];
typedef char check_word_186[offsetof(PatchouliActionStateView,hit_stop)==0x186?1:-1];
typedef char check_byte_47e[offsetof(PatchouliActionStateView,landing_slide)==0x47e?1:-1];
typedef char check_byte_47f[offsetof(PatchouliActionStateView,byte_47f)==0x47f?1:-1];
typedef char check_word_482[offsetof(PatchouliActionStateView,spirit)==0x482?1:-1];
typedef char check_word_48a[offsetof(PatchouliActionStateView,pending_time_stop)==0x48a?1:-1];
typedef char check_word_48c[offsetof(PatchouliActionStateView,time_stop)==0x48c?1:-1];
typedef char check_word_4a8[offsetof(PatchouliActionStateView,melee_invulnerable_time)==0x4a8?1:-1];
typedef char check_word_4ac[offsetof(PatchouliActionStateView,bullet_invulnerable_time)==0x4ac?1:-1];
typedef char check_word_4ae[offsetof(PatchouliActionStateView,graze_time)==0x4ae?1:-1];
typedef char check_field_4b8[offsetof(PatchouliActionStateView,weather)==0x4b8?1:-1];
typedef char check_byte_604[offsetof(PatchouliActionStateView,skill_level_0)==0x604?1:-1];
typedef char check_byte_605[offsetof(PatchouliActionStateView,skill_level_1)==0x605?1:-1];
typedef char check_byte_606[offsetof(PatchouliActionStateView,skill_level_2)==0x606?1:-1];
typedef char check_byte_607[offsetof(PatchouliActionStateView,skill_level_3)==0x607?1:-1];
typedef char check_byte_608[offsetof(PatchouliActionStateView,skill_level_4)==0x608?1:-1];
typedef char check_byte_609[offsetof(PatchouliActionStateView,skill_level_5)==0x609?1:-1];
typedef char check_byte_60a[offsetof(PatchouliActionStateView,skill_level_6)==0x60a?1:-1];
typedef char check_byte_60d[offsetof(PatchouliActionStateView,skill_level_9)==0x60d?1:-1];
typedef char check_byte_655[offsetof(PatchouliActionStateView,byte_655)==0x655?1:-1];
typedef char check_field_6ac[offsetof(PatchouliActionStateView,corner_pushback)==0x6ac?1:-1];
typedef char check_field_6b4[offsetof(PatchouliActionStateView,input_horizontal)==0x6b4?1:-1];
typedef char check_field_6b8[offsetof(PatchouliActionStateView,input_vertical)==0x6b8?1:-1];
typedef char check_field_6bc[offsetof(PatchouliActionStateView,input_a)==0x6bc?1:-1];
typedef char check_field_6c0[offsetof(PatchouliActionStateView,input_b)==0x6c0?1:-1];
typedef char check_field_6c4[offsetof(PatchouliActionStateView,input_c)==0x6c4?1:-1];
typedef char check_field_6c8[offsetof(PatchouliActionStateView,input_d)==0x6c8?1:-1];
typedef char check_byte_72c[offsetof(PatchouliActionStateView,fighter_category)==0x72c?1:-1];
typedef char check_word_730[offsetof(PatchouliActionStateView,work_short_0)==0x730?1:-1];
typedef char check_word_732[offsetof(PatchouliActionStateView,work_short_1)==0x732?1:-1];
typedef char check_word_734[offsetof(PatchouliActionStateView,work_short_2)==0x734?1:-1];
typedef char check_word_736[offsetof(PatchouliActionStateView,work_short_3)==0x736?1:-1];
typedef char check_field_73c[offsetof(PatchouliActionStateView,work_float_0)==0x73c?1:-1];
typedef char check_field_740[offsetof(PatchouliActionStateView,work_float_1)==0x740?1:-1];
typedef char check_field_744[offsetof(PatchouliActionStateView,work_float_2)==0x744?1:-1];
typedef char check_field_748[offsetof(PatchouliActionStateView,work_float_3)==0x748?1:-1];
typedef char check_field_74c[offsetof(PatchouliActionStateView,work_float_4)==0x74c?1:-1];
typedef char check_byte_750[offsetof(PatchouliActionStateView,work_flag_0)==0x750?1:-1];
typedef char check_byte_751[offsetof(PatchouliActionStateView,work_flag_1)==0x751?1:-1];
typedef char check_word_764[offsetof(PatchouliActionStateView,control_word_0)==0x764?1:-1];
typedef char check_word_766[offsetof(PatchouliActionStateView,control_word_1)==0x766?1:-1];
typedef char check_word_768[offsetof(PatchouliActionStateView,control_delay)==0x768?1:-1];
typedef char check_word_76a[offsetof(PatchouliActionStateView,control_phase)==0x76a?1:-1];
typedef char check_word_76c[offsetof(PatchouliActionStateView,control_step)==0x76c?1:-1];
typedef char check_word_7a0[offsetof(PatchouliActionStateView,default_center_x)==0x7a0?1:-1];
typedef char check_word_7a2[offsetof(PatchouliActionStateView,default_center_y)==0x7a2?1:-1];
typedef char check_word_7a4[offsetof(PatchouliActionStateView,word_7a4)==0x7a4?1:-1];
typedef char check_word_7b0[offsetof(PatchouliActionStateView,word_7b0)==0x7b0?1:-1];
typedef char check_field_7b4[offsetof(PatchouliActionStateView,field_7b4)==0x7b4?1:-1];
}
