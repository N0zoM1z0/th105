#include <stddef.h>
namespace th105 {
    class MarisaActionStateView;
    extern int g_battle_difficulty;
    unsigned __cdecl marisa_random(int);
    unsigned __cdecl marisa_random_u32();
    float __cdecl marisa_atan(float,float);
    float __cdecl marisa_square(float);
    float __cdecl marisa_sine(float);
    float __cdecl marisa_cosine(float);
    float __fastcall marisa_surface(MarisaActionStateView *);
    unsigned char __fastcall marisa_on_surface(MarisaActionStateView *);
    struct MarisaActionScratch {
        void reset();
    };
    // Target-observed member widths and sequence vslots for this action root.
    // Every accessed offset is checked below; the opponent uses the same view.
    class MarisaActionStateView {
    public:
        virtual void scalar_delete_slot_00();
        virtual int set_action_sequence_and_finalize(short, int);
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
        signed char classify_fighter_x_boundary();
        unsigned char advance();
        void zero_motion();
        void event(unsigned);
        void flip();
        unsigned char directional(int);
        void layout(float);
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
        __forceinline MarisaActionStateView *peer() {
            return opponent;
        }
        __forceinline int signed_facing() {
            return facing;
        }
        __forceinline bool entry(short seq) {
            return !sequence_time && !frame_timer && !frame_index && sequence_index==seq;
        }
        __forceinline void reset_action_scratch() {
            reinterpret_cast<MarisaActionScratch *>(reinterpret_cast<unsigned char *>(this)+4)->reset();
        }
        __forceinline void dash_dust(bool reverse) {
            double base=position_x+50.0;
            effect(124,             static_cast<float>(base-static_cast<float>(marisa_random_u32()%100u)),             static_cast<float>(static_cast<float>(marisa_random_u32()%200u)+position_y),             reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
        }
        __forceinline void dash_effects(bool reverse,double height,bool ahead) {
            effect(125,             ahead?static_cast<float>(80*facing+static_cast<double>(position_x)):position_x,             static_cast<float>(position_y+height),             reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
            effect(126,position_x,static_cast<float>(position_y+height),             reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
            event(31);
        }
        __forceinline void decelerate(double step,bool clear) {
            velocity_x=static_cast<float>(velocity_x-step);
            if(velocity_x<0.0f){
                velocity_x=0.0f;
                if(clear)landing_slide=0;
            }
        }
        __forceinline void spawn_offset(int object,int xoff,double height,float *p,int count) {
            spawn(object,             xoff==0?position_x:xoff<0?static_cast<float>(position_x-static_cast<float>(-xoff*facing)):static_cast<float>(xoff*facing+static_cast<double>(position_x)),             height==0.0?position_y:height<0.0?static_cast<float>(position_y-(-height)):static_cast<float>(position_y+height),             facing,1,p,count);
        }
        __forceinline void aimed900(int xoff,double height) {
            flip();
            float dx=static_cast<float>((peer()->position_x-position_x)*signed_facing());
            float p[3];
            work_float_2=-marisa_atan(peer()->position_y-position_y,dx);
            p[0]=work_float_2;
            p[1]=15.0f;
            p[2]=static_cast<float>(marisa_random(4));
            spawn_offset(900,xoff,height,p,3);
            p[2]=4.0f;
            spawn_offset(900,xoff,height,p,3);
            dispatch_character_wave_handle(0);
        }
        __forceinline void spell_flash(int xoff,double height,int window) {
            pending_time_stop=40;
            event(23);
            effect(115,static_cast<float>(xoff<0?position_x-static_cast<float>(-xoff*signed_facing()):xoff*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+height),static_cast<unsigned char>(facing),1);
            sequence_window(0,window,60);
            secondary_cycle();
        }
        __forceinline void shot825_burst(bool air,bool phase) {
            if(work_short_0>0 && (sequence_index==2 || sequence_index==3)){
                if(work_short_0%4==1){
                    if(phase)charge_card_gauge(10);
                    collision_result=1;
                    aim_short(-10,10);
                    dispatch_character_wave_handle(9);
                    if(!air)effect(129,position_x,position_y,static_cast<unsigned char>(facing),-1);
                    if(air?work_short_4==1:work_flag_0==1){
                        double base=work_short_2+30.0;
                        float p[3];
                        p[0]=static_cast<float>(base-static_cast<float>(marisa_random_u32()%60u));
                        p[1]=15.0f;
                        p[2]=static_cast<float>(marisa_random(4));
                        spawn_offset(825,44,85.0,p,3);
                    }
                    else{
                        double base=work_short_2+30.0;
                        float p[3];
                        p[0]=static_cast<float>(base-static_cast<float>(marisa_random_u32()%60u));
                        p[1]=15.0f;
                        p[2]=static_cast<float>(marisa_random(4));
                        spawn_offset(825,44,85.0,p,3);
                    }
                }
                ++work_short_0;
            }
        }
        __forceinline void rising_trail() {
            float p[3];
            p[0]=static_cast<float>(static_cast<float>(marisa_random_u32()%60u)+95.0-30.0);
            float speed=static_cast<float>(static_cast<double>(static_cast<float>(marisa_random(100)))*static_cast<double>(0.1f));
            p[1]=static_cast<float>(speed+10.0);
            p[2]=static_cast<float>(marisa_random_u32()&3u);
            spawn_offset(810,40,51.0,p,3);
        }
        __forceinline void aim_short(short low,short high) {
            float dx=static_cast<float>((peer()->position_x-position_x)*signed_facing());
            work_short_2=static_cast<short>(-static_cast<short>(static_cast<int>(marisa_atan(peer()->position_y-position_y,dx))));
            if(work_short_2<low)work_short_2=low;
            if(work_short_2>high)work_short_2=high;
        }
        __forceinline void shot800_fan(int xoff,double height,int angle_step=-10) {
            if(work_short_0>0){
                ++work_short_0;
                if(!work_flag_0){
                    if(work_short_0%3==1 && work_short_1<3){
                        collision_result=1;
                        charge_card_gauge(10);
                        float p[3]={
                            static_cast<float>(work_short_2+angle_step*work_short_1),2.0f,0.0f
                        };
                        spawn_offset(800,xoff,height,p,3);
                        dispatch_character_wave_handle(0);
                        ++work_short_1;
                    }
                }
                else{
                    if(work_short_0%3==1 && work_short_1<5){
                        collision_result=1;
                        charge_card_gauge(10);
                        float p[3]={
                            static_cast<float>(work_short_2+angle_step*work_short_1),2.0f,0.0f
                        };
                        spawn_offset(800,xoff,height,p,3);
                        dispatch_character_wave_handle(0);
                        ++work_short_1;
                    }
                }
            }
        }
        __forceinline void idle_motion() {
            if(!landing_slide)zero_motion();
            else {
                if(velocity_x>0.0f){
                    velocity_x=static_cast<float>(velocity_x-0.5);
                    if(velocity_x<0.0f){
                        zero_motion();
                        landing_slide=0;
                    }
                }
                if(velocity_x<0.0f){
                    velocity_x=static_cast<float>(velocity_x+0.5);
                    if(velocity_x>0.0f){
                        zero_motion();
                        landing_slide=0;
                    }
                }
            }
        }
        __forceinline void ground_face() {
            if(position_x>peer()->position_x)facing=255;
            if(position_x<peer()->position_x)facing=1;
        }
        unsigned char pad_004[0xe8];
        float position_x;
        float position_y;
        float velocity_x;
        float velocity_y;
        unsigned char pad_0fc[0x4];
        float acceleration_y;
        signed char facing;
        unsigned char pad_105[0x3];
        float center_x;
        float center_y;
        unsigned char pad_110[0x1c];
        float rotation_z;
        unsigned char pad_130[0xc];
        short current_action;
        short sequence_index;
        short frame_index;
        short frame_timer;
        int sequence_time;
        unsigned char pad_148[0x20];
        MarisaActionStateView * owner_fighter;
        unsigned char pad_16c[0x4];
        MarisaActionStateView * opponent;
        short health;
        unsigned char pad_176[0x6];
        unsigned char skill_index;
        unsigned char pad_17d[0x3];
        int collision_result;
        unsigned char remaining_hits;
        unsigned char pad_185[0x1];
        short hit_stop;
        unsigned char pad_188[0x2f6];
        unsigned char landing_slide;
        unsigned char byte_47f;
        unsigned char pad_480[0x2];
        short spirit;
        unsigned char pad_484[0x6];
        short pending_time_stop;
        short time_stop;
        unsigned char pad_48e[0x1a];
        short melee_invulnerable_time;
        unsigned char pad_4aa[0x2];
        short bullet_invulnerable_time;
        short graze_time;
        unsigned char pad_4b0[0x8];
        int weather;
        unsigned char pad_4bc[0x14d];
        signed char skill_level_5;
        unsigned char pad_60a[0x1];
        signed char skill_level_7;
        unsigned char pad_60c[0x3];
        signed char skill_level_11;
        unsigned char pad_610[0x45];
        unsigned char byte_655;
        unsigned char pad_656[0x56];
        float corner_pushback;
        unsigned char pad_6b0[0x4];
        int input_horizontal;
        int input_vertical;
        int input_a;
        int input_b;
        int input_c;
        int input_d;
        unsigned char pad_6cc[0x60];
        unsigned char fighter_category;
        unsigned char pad_72d[0x3];
        short work_short_0;
        short work_short_1;
        short work_short_2;
        short work_short_3;
        short work_short_4;
        unsigned char pad_73a[0x2];
        float work_float_0;
        float work_float_1;
        float work_float_2;
        float work_float_3;
        float work_float_4;
        unsigned char work_flag_0;
        unsigned char work_flag_1;
        unsigned char pad_752[0x12];
        short control_word_0;
        short control_word_1;
        short control_delay;
        short control_phase;
        short control_step;
        unsigned char pad_76e[0x32];
        short default_center_x;
        short default_center_y;
        short word_7a4;
        short word_7a6;
        short word_7a8;
        unsigned char pad_7aa[0x2];
        float field_7ac;
        float field_7b0;
    };
    typedef char check_x_ec[offsetof(MarisaActionStateView,position_x)==0xec?1:-1];
    typedef char check_y_f0[offsetof(MarisaActionStateView,position_y)==0xf0?1:-1];
    typedef char check_velocity_x_f4[offsetof(MarisaActionStateView,velocity_x)==0xf4?1:-1];
    typedef char check_velocity_y_f8[offsetof(MarisaActionStateView,velocity_y)==0xf8?1:-1];
    typedef char check_acceleration_y_100[offsetof(MarisaActionStateView,acceleration_y)==0x100?1:-1];
    typedef char check_facing_104[offsetof(MarisaActionStateView,facing)==0x104?1:-1];
    typedef char check_action_id_13c[offsetof(MarisaActionStateView,current_action)==0x13c?1:-1];
    typedef char check_sequence_index_13e[offsetof(MarisaActionStateView,sequence_index)==0x13e?1:-1];
    typedef char check_frame_index_140[offsetof(MarisaActionStateView,frame_index)==0x140?1:-1];
    typedef char check_frame_timer_142[offsetof(MarisaActionStateView,frame_timer)==0x142?1:-1];
    typedef char check_time_counter_144[offsetof(MarisaActionStateView,sequence_time)==0x144?1:-1];
    typedef char check_owner_168[offsetof(MarisaActionStateView,owner_fighter)==0x168?1:-1];
    typedef char check_related_170[offsetof(MarisaActionStateView,opponent)==0x170?1:-1];
    typedef char check_field_108[offsetof(MarisaActionStateView,center_x)==0x108?1:-1];
    typedef char check_field_10c[offsetof(MarisaActionStateView,center_y)==0x10c?1:-1];
    typedef char check_field_12c[offsetof(MarisaActionStateView,rotation_z)==0x12c?1:-1];
    typedef char check_word_174[offsetof(MarisaActionStateView,health)==0x174?1:-1];
    typedef char check_byte_17c[offsetof(MarisaActionStateView,skill_index)==0x17c?1:-1];
    typedef char check_field_180[offsetof(MarisaActionStateView,collision_result)==0x180?1:-1];
    typedef char check_byte_184[offsetof(MarisaActionStateView,remaining_hits)==0x184?1:-1];
    typedef char check_word_186[offsetof(MarisaActionStateView,hit_stop)==0x186?1:-1];
    typedef char check_byte_47e[offsetof(MarisaActionStateView,landing_slide)==0x47e?1:-1];
    typedef char check_byte_47f[offsetof(MarisaActionStateView,byte_47f)==0x47f?1:-1];
    typedef char check_word_482[offsetof(MarisaActionStateView,spirit)==0x482?1:-1];
    typedef char check_word_48a[offsetof(MarisaActionStateView,pending_time_stop)==0x48a?1:-1];
    typedef char check_word_48c[offsetof(MarisaActionStateView,time_stop)==0x48c?1:-1];
    typedef char check_word_4a8[offsetof(MarisaActionStateView,melee_invulnerable_time)==0x4a8?1:-1];
    typedef char check_word_4ac[offsetof(MarisaActionStateView,bullet_invulnerable_time)==0x4ac?1:-1];
    typedef char check_word_4ae[offsetof(MarisaActionStateView,graze_time)==0x4ae?1:-1];
    typedef char check_field_4b8[offsetof(MarisaActionStateView,weather)==0x4b8?1:-1];
    typedef char check_byte_609[offsetof(MarisaActionStateView,skill_level_5)==0x609?1:-1];
    typedef char check_byte_60b[offsetof(MarisaActionStateView,skill_level_7)==0x60b?1:-1];
    typedef char check_byte_60f[offsetof(MarisaActionStateView,skill_level_11)==0x60f?1:-1];
    typedef char check_byte_655[offsetof(MarisaActionStateView,byte_655)==0x655?1:-1];
    typedef char check_field_6ac[offsetof(MarisaActionStateView,corner_pushback)==0x6ac?1:-1];
    typedef char check_field_6b4[offsetof(MarisaActionStateView,input_horizontal)==0x6b4?1:-1];
    typedef char check_field_6b8[offsetof(MarisaActionStateView,input_vertical)==0x6b8?1:-1];
    typedef char check_field_6bc[offsetof(MarisaActionStateView,input_a)==0x6bc?1:-1];
    typedef char check_field_6c0[offsetof(MarisaActionStateView,input_b)==0x6c0?1:-1];
    typedef char check_field_6c4[offsetof(MarisaActionStateView,input_c)==0x6c4?1:-1];
    typedef char check_field_6c8[offsetof(MarisaActionStateView,input_d)==0x6c8?1:-1];
    typedef char check_byte_72c[offsetof(MarisaActionStateView,fighter_category)==0x72c?1:-1];
    typedef char check_word_730[offsetof(MarisaActionStateView,work_short_0)==0x730?1:-1];
    typedef char check_word_732[offsetof(MarisaActionStateView,work_short_1)==0x732?1:-1];
    typedef char check_word_734[offsetof(MarisaActionStateView,work_short_2)==0x734?1:-1];
    typedef char check_word_736[offsetof(MarisaActionStateView,work_short_3)==0x736?1:-1];
    typedef char check_word_738[offsetof(MarisaActionStateView,work_short_4)==0x738?1:-1];
    typedef char check_field_73c[offsetof(MarisaActionStateView,work_float_0)==0x73c?1:-1];
    typedef char check_field_740[offsetof(MarisaActionStateView,work_float_1)==0x740?1:-1];
    typedef char check_field_744[offsetof(MarisaActionStateView,work_float_2)==0x744?1:-1];
    typedef char check_field_748[offsetof(MarisaActionStateView,work_float_3)==0x748?1:-1];
    typedef char check_field_74c[offsetof(MarisaActionStateView,work_float_4)==0x74c?1:-1];
    typedef char check_byte_750[offsetof(MarisaActionStateView,work_flag_0)==0x750?1:-1];
    typedef char check_byte_751[offsetof(MarisaActionStateView,work_flag_1)==0x751?1:-1];
    typedef char check_word_764[offsetof(MarisaActionStateView,control_word_0)==0x764?1:-1];
    typedef char check_word_766[offsetof(MarisaActionStateView,control_word_1)==0x766?1:-1];
    typedef char check_word_768[offsetof(MarisaActionStateView,control_delay)==0x768?1:-1];
    typedef char check_word_76a[offsetof(MarisaActionStateView,control_phase)==0x76a?1:-1];
    typedef char check_word_76c[offsetof(MarisaActionStateView,control_step)==0x76c?1:-1];
    typedef char check_word_7a0[offsetof(MarisaActionStateView,default_center_x)==0x7a0?1:-1];
    typedef char check_word_7a2[offsetof(MarisaActionStateView,default_center_y)==0x7a2?1:-1];
    typedef char check_word_7a4[offsetof(MarisaActionStateView,word_7a4)==0x7a4?1:-1];
    typedef char check_word_7a6[offsetof(MarisaActionStateView,word_7a6)==0x7a6?1:-1];
    typedef char check_word_7a8[offsetof(MarisaActionStateView,word_7a8)==0x7a8?1:-1];
    typedef char check_field_7ac[offsetof(MarisaActionStateView,field_7ac)==0x7ac?1:-1];
    typedef char check_field_7b0[offsetof(MarisaActionStateView,field_7b0)==0x7b0?1:-1];
}
// Original Japanese v1.06a action root at 0x004A3710.
// Canonical unit: exact-first-marisa-action-state.
namespace th105 {
    void MarisaActionStateView::dispatch_action_state_vslot28() {
        default_center_x=0;
        default_center_y=106;
        if(word_7a6>0){
            if((current_action>=600 && current_action!=615) || (current_action==615 && !frame_index)){
                word_7a6=0;
                word_7a8=0;
                word_7a4=0;
                field_7ac=0.0f;
                field_7b0=0.0f;
            }
            --word_7a6;
            --word_7a8;
            if(health<=0 || peer()->health<=0){
                word_7a6=0;
                word_7a8=0;
                word_7a4=0;
            }
            if(current_action>=50 && current_action<=149){
                word_7a8=0;
                word_7a4=0;
            }
            if(word_7a8<=0){
                word_7a8=0;
                word_7a4=0;
            }
            if(!word_7a4){
                if(field_7b0>3.0f){
                    field_7b0=static_cast<float>(field_7b0-static_cast<double>(0.1f));
                    if(field_7b0<3.0f)field_7b0=3.0f;
                }
                if(field_7b0<3.0f){
                    field_7b0=static_cast<float>(field_7b0+static_cast<double>(0.1f));
                    if(field_7b0>3.0f)field_7b0=3.0f;
                }
            }
            if(word_7a4>=1 && word_7a4<=7){
                // Native 4A38CD/38FF compares the adjusted value with 3, then stores 12.
                if(field_7b0>12.0f){
                    field_7b0=static_cast<float>(field_7b0-static_cast<double>(0.1f));
                    if(field_7b0<3.0f)field_7b0=12.0f;
                }
                if(field_7b0<12.0f){
                    field_7b0=static_cast<float>(field_7b0+static_cast<double>(0.1f));
                    if(field_7b0>3.0f)field_7b0=12.0f;
                }
                if(word_7a8%5==0 && word_7a4==1 && word_7a8>0)word_7a4=static_cast<short>(marisa_random(4)+2);
            }
            if(word_7a4==8){
                if(field_7b0>0.5f){
                    field_7b0=static_cast<float>(field_7b0-static_cast<double>(0.1f));
                    if(field_7b0<0.5f)field_7b0=0.5f;
                }
                if(field_7b0<0.5f){
                    field_7b0=static_cast<float>(field_7b0+static_cast<double>(0.1f));
                    if(field_7b0>0.5f)field_7b0=0.5f;
                }
            }
            field_7ac-=field_7b0;
        }
        else{
            word_7a6=0;
            word_7a8=0;
            word_7a4=0;
            field_7ac=0.0f;
            field_7b0=0.0f;
        }
        if(current_action==720){
            if(sequence_index==1){
                work_float_1=static_cast<float>(work_float_1+4.0);
                if(work_float_1>=120.0)work_float_1=120.0f;
                if(work_float_2>3.0f){
                    work_float_2=static_cast<float>(work_float_2-static_cast<double>(0.1f));
                    if(work_float_2<=3.0f)work_float_2=3.0f;
                }
                if(work_float_2<3.0f){
                    work_float_2=static_cast<float>(work_float_2+static_cast<double>(0.1f));
                    if(work_float_2>=3.0f)work_float_2=3.0f;
                }
                work_float_0+=work_float_2;
            }
            if(sequence_index>=2 && sequence_index<=5){
                if(work_float_2>3.0f){
                    work_float_2=static_cast<float>(work_float_2-static_cast<double>(0.1f));
                    if(work_float_2<=3.0f)work_float_2=3.0f;
                }
                if(work_float_2<3.0f){
                    work_float_2=static_cast<float>(work_float_2+static_cast<double>(0.1f));
                    if(work_float_2>=3.0f)work_float_2=3.0f;
                }
                work_float_0+=work_float_2;
            }
            if(sequence_index==6){
                // Native compares against 12 before adjustment, then clamps to 11.
                if(work_float_2>12.0f){
                    work_float_2=static_cast<float>(work_float_2-static_cast<double>(0.1f));
                    if(work_float_2<=11.0f)work_float_2=11.0f;
                }
                if(work_float_2<12.0f){
                    work_float_2=static_cast<float>(work_float_2+static_cast<double>(0.1f));
                    if(work_float_2>=11.0f)work_float_2=11.0f;
                }
                work_float_0+=work_float_2;
            }
            if(sequence_index==7){
                if(work_float_2>0.5f){
                    work_float_2=static_cast<float>(work_float_2-static_cast<double>(0.1f));
                    if(work_float_2<=0.5f)work_float_2=0.5f;
                }
                if(work_float_2<0.5f){
                    work_float_2=static_cast<float>(work_float_2+static_cast<double>(0.1f));
                    if(work_float_2>=0.5f)work_float_2=0.5f;
                }
                work_float_0+=work_float_2;
            }
        }
        if(current_action>149 && current_action<159 && !work_flag_1){
            work_flag_1=1;
            if(current_action>149 && current_action<154)spawn_offset(998,57,94.0,0,0);
            if(current_action>153 && current_action<158)spawn_offset(998,57,60.0,0,0);
            if(current_action==158)spawn_offset(998,57,100.0,0,0);
        }
        if(hit_stop || peer()->time_stop)return;
        switch(current_action){
        case 0:
            landing();
            if(velocity_x==0.0f)landing_slide=0;
            idle_motion();
            break;
        case 1:
            landing();
            idle_motion();
            if(advance() && !frame_index)set_action_and_finalize(2);
            return;
        case 2:
            landing();
            idle_motion();
            break;
        case 3:
            landing();
            idle_motion();
            if(advance() && !frame_index)set_action_and_finalize(0);
            return;
        case 4:
            landing();
            velocity_x=6.0f;
            break;
        case 5:
            landing();
            velocity_x=-5.0f;
            break;
        case 6:
            {
                if(!sequence_index) {
                    landing();
                    if(!sequence_index && !landing_slide)zero_motion();
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        set_action_and_finalize(10);
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                advance();
                if(entry(1)){
                    velocity_x=(0.0f);
                    velocity_y=16.0f;
                    acceleration_y=0.75f;
                    landing_slide=0;
                }
            }
            return;
        case 7:
            {
                if(!sequence_index) {
                    landing();
                    if(!sequence_index && !landing_slide)zero_motion();
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        set_action_and_finalize(10);
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                advance();
                if(entry(1)){
                    velocity_x=(5.0f);
                    velocity_y=16.0f;
                    acceleration_y=0.75f;
                    landing_slide=0;
                }
            }
            return;
        case 8:
            {
                if(!sequence_index) {
                    landing();
                    if(!sequence_index && !landing_slide)zero_motion();
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        set_action_and_finalize(10);
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                advance();
                if(entry(1)){
                    velocity_x=(-4.0f);
                    velocity_y=16.0f;
                    acceleration_y=0.75f;
                    landing_slide=0;
                }
            }
            return;
        case 9:
            if(acceleration_y==0.0f)acceleration_y=0.6f;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                set_action_and_finalize(10);
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            break;
        case 10:
            landing();
            zero_motion();
            if(advance()){
                if(input_vertical)set_action_and_finalize(2);
                else set_action_and_finalize(0);
            }
            return;
        case 197:
            if((!sequence_index && frame_index<=4) || sequence_index==2)landing();
            if(sequence_index<2)velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<2){
                position_y=marisa_surface(this);
                zero_motion();
                select_sequence(2);
                return;
            }
            if(advance()){
                if(fighter_category==2){
                    set_action_and_finalize(700);
                    melee_invulnerable_time=3;
                    bullet_invulnerable_time=3;
                    return;
                }
                set_action_and_finalize(0);
                if(input_vertical>0)set_action_and_finalize(1);
            }
            if(sequence_index==2 && frame_index==3 && !frame_timer)ground_face();
            if(!sequence_index && frame_index==5 && !frame_timer){
                velocity_y=6.0f;
                velocity_x=14.5f;
                acceleration_y=0.5f;
            }
            return;
        case 198:
            if((!sequence_index && frame_index<=3) || sequence_index==2)landing();
            if(sequence_index<2)velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<2){
                position_y=marisa_surface(this);
                zero_motion();
                select_sequence(2);
                return;
            }
            if(advance()){
                if(fighter_category==2){
                    set_action_and_finalize(700);
                    melee_invulnerable_time=3;
                    bullet_invulnerable_time=3;
                    return;
                }
                set_action_and_finalize(0);
                if(input_vertical>0)set_action_and_finalize(1);
            }
            if(sequence_index==2 && frame_index==3 && !frame_timer)ground_face();
            if(!sequence_index && frame_index==4 && !frame_timer){
                velocity_y=6.0f;
                velocity_x=-14.5f;
                acceleration_y=0.5f;
            }
            return;
        case 199:
            landing();
            if(advance()){
                if(fighter_category==2){
                    set_action_and_finalize(700);
                    melee_invulnerable_time=3;
                    bullet_invulnerable_time=3;
                    return;
                }
                set_action_and_finalize(0);
                if(input_vertical>0)set_action_and_finalize(1);
            }
            if(!sequence_index && frame_index==12 && !frame_timer)ground_face();
            return;
        case 200:
            landing();
            landing_slide=1;
            if(velocity_x>12.0f){
                velocity_x=static_cast<float>(velocity_x-0.5);
                if(velocity_x<12.0f)velocity_x=12.0f;
            }
            advance();
            if(sequence_index==1){
                if(sequence_time%5==0)dash_dust(false);
                if(input_vertical<0){
                    if(input_horizontal*signed_facing()>0)set_action_and_finalize(212);
                    else set_action_and_finalize(211);
                    return;
                }
                ++work_short_0;
                if((input_horizontal*signed_facing()<=0 && work_short_0>5) || work_short_0>45){
                    set_action_and_finalize(204);
                    return;
                }
            }
            if(!sequence_index && frame_index==3 && !frame_timer){
                velocity_x=15.0f;
                dash_effects(false,80.0,true);
            }
            return;
        case 201:
            if(!sequence_index || sequence_index==3)landing();
            if(sequence_index==3){
                velocity_x=static_cast<float>(velocity_x+2.0);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(!marisa_on_surface(this) && sequence_time%5==0)dash_dust(true);
            if(sequence_index<3){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    position_y=marisa_surface(this);
                    select_sequence(3);
                    return;
                }
            }
            if(advance()){
                set_action_and_finalize(0);
                zero_motion();
                return;
            }
            if(entry(1)){
                velocity_x=-14.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,80.0,false);
            }
            return;
        case 202:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                zero_motion();
                position_y=marisa_surface(this);
                set_action_and_finalize(10);
                return;
            }
            if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);
            advance();
            if(!sequence_index && !frame_timer && frame_index==2){
                work_short_0=0;
                velocity_x=11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(false,110.0,true);
            }
            if(entry(2))flip();
            return;
        case 203:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                zero_motion();
                position_y=marisa_surface(this);
                set_action_and_finalize(10);
                return;
            }
            if(sequence_index<3 && sequence_time%5==0)dash_dust(true);
            advance();
            if(!sequence_index && !frame_timer && frame_index==3){
                velocity_x=-11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,120.0,false);
            }
            if(entry(2))flip();
            return;
        case 204:
            landing();
            velocity_x=static_cast<float>(velocity_x-0.5);
            if(velocity_x<0.0f){
                velocity_x=0.0f;
                landing_slide=0;
            }
            if(advance()){
                set_action_and_finalize(0);
                landing_slide=0;
            }
            return;
        case 208:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
                if(marisa_on_surface(this) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance();
                if(!entry(1))return;
                {
                    velocity_x=(0.0f);
                    velocity_y=(22.5f);
                    acceleration_y=(0.85f);
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case 211:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
                if(marisa_on_surface(this) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance();
                if(!entry(1))return;
                {
                    velocity_x=(3.0f);
                    velocity_y=(22.5f);
                    acceleration_y=(0.85f);
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case 212:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
                if(marisa_on_surface(this) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance();
                if(!entry(1))return;
                {
                    velocity_x=(10.0f);
                    velocity_y=(16.0f);
                    acceleration_y=(0.7f);
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
            // Flight rate, release gates and facing reloads follow the complete target CFG.
        case 214:
            {
                if (advance()) {
                    set_action_and_finalize(9);
                    return;
                }
                if(entry(1))event(31);
                if(entry(6)){
                    set_action_and_finalize(9);
                    return;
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
                    velocity_x = marisa_cosine(work_float_1) * work_float_0;
                    velocity_y = marisa_sine(work_float_1) * work_float_0;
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
                        effect(125,                         marisa_cosine(work_float_1) * 100.0 * facing + position_x,                         marisa_sine(work_float_1) * 100.0 + position_y + 100.0,                         facing, 1);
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
                                        facing = -facing;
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
                                    facing = -facing;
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
                    position_y = marisa_surface(this);
                    acceleration_y = 0.0f;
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
            if(velocity_x>0.0f){
                velocity_x=static_cast<float>(velocity_x-0.75);
                if(velocity_x<0.0f)velocity_x=0.0f;
            }
            if(velocity_x<0.0f){
                velocity_x=static_cast<float>(velocity_x+0.75);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(advance())set_action_and_finalize(0);
            return;
        case 220:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
                if(marisa_on_surface(this) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance();
                if(entry(1)) {
                    velocity_x=(0.0f);
                    velocity_y=(22.5f);
                    acceleration_y=(0.85f);
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case 209:
            case 221:{
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
                if(marisa_on_surface(this) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance();
                if(entry(1)) {
                    velocity_x=(10.0f);
                    velocity_y=(18.0f);
                    acceleration_y=(0.85f);
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case 210:
            case 222:{
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
                if(marisa_on_surface(this) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance();
                if(entry(1)) {
                    velocity_x=(-10.0f);
                    velocity_y=(18.0f);
                    acceleration_y=(0.85f);
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case 223:
            landing();
            landing_slide=1;
            advance();
            if(!sequence_time && !frame_timer && !frame_index){
                if(sequence_index!=1)return;
                if(!work_short_0){
                    velocity_x=7.5f;
                    dash_effects(false,80.0,true);
                }
            }
            if(sequence_index==1){
                if(sequence_time%5==0)dash_dust(false);
                ++work_short_0;
                if((input_horizontal*signed_facing()<=0 && work_short_0>15) || work_short_0>45){
                    set_action_and_finalize(204);
                    return;
                }
            }
            return;
        case 224:
            if(!sequence_index || sequence_index==3)landing();
            if(sequence_index==3){
                velocity_x=static_cast<float>(velocity_x+2.0);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(!marisa_on_surface(this) && sequence_time%5==0)dash_dust(true);
            if(sequence_index<3){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    position_y=marisa_surface(this);
                    select_sequence(3);
                    return;
                }
            }
            if(advance()){
                set_action_and_finalize(0);
                velocity_x=0.0f;
                acceleration_y=0.0f;
                return;
            }
            if(entry(1) && !work_short_0){
                work_short_0=1;
                velocity_x=-14.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,80.0,false);
            }
            return;
        case 225:
            if(sequence_index>=1)velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                zero_motion();
                position_y=marisa_surface(this);
                set_action_and_finalize(10);
                return;
            }
            if(sequence_index>=2 && sequence_time%5==0)dash_dust(true);
            if(advance())set_action_and_finalize(9);
            if(entry(1)){
                velocity_x=-11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,120.0,false);
            }
            return;
        case 226:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                zero_motion();
                position_y=marisa_surface(this);
                set_action_and_finalize(10);
                return;
            }
            if(sequence_index==1 && sequence_time%5==0)dash_dust(false);
            if(advance())set_action_and_finalize(9);
            if(entry(1)){
                work_short_0=0;
                velocity_x=11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(false,110.0,true);
            }
            if(entry(2))flip();
            return;
        case 300:
            landing();
            if(directional(0))return;
            if(landing_slide)decelerate(0.5,true);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer && frame_index==4){
                event(27);
                landing_slide=0;
            }
            return;
        case 301:
            landing();
            if(directional(0))return;
            if(landing_slide)decelerate(0.5,true);
            if(frame_index>4)decelerate(1.5,false);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer){
                if(frame_index==3)velocity_x=30.0f;
                if(!frame_timer && frame_index==4){
                    velocity_x=10.0f;
                    event(27);
                    landing_slide=0;
                }
            }
            if(frame_index>3)decelerate(0.5,false);
            return;
        case 302:
            if(sequence_index==0 || sequence_index==1 || sequence_index==4)landing();
            if(frame_index<2 && !input_a)work_flag_0=0;
            if(!sequence_index){
                if(velocity_x>0.0f)velocity_x=static_cast<float>(velocity_x-0.75);
                if(velocity_x<0.0f)velocity_x=0.0f;
            }
            if(entry(2)){
                dispatch_character_wave_handle(17);
                velocity_x=15.5f;
                velocity_y=6.5f;
                acceleration_y=0.55f;
            }
            if(entry(3)){
                dispatch_character_wave_handle(17);
                velocity_x=18.5f;
                velocity_y=7.5f;
                acceleration_y=0.55f;
            }
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1){
                if(!work_flag_0 && sequence_time<2){
                    next_sequence_block();
                    return;
                }
                if(sequence_time>12){
                    select_sequence(3);
                    return;
                }
                if(sequence_time==2)effect(62,position_x,static_cast<float>(position_y+68.0),static_cast<unsigned char>(facing),1);
            }
            if(sequence_index==3 || sequence_index==2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    dispatch_character_wave_handle(18);
                    select_sequence(4);
                    position_y=marisa_surface(this);
                    velocity_y=0.0f;
                    velocity_x=5.0f;
                    return;
                }
            }
            if(sequence_index==4)decelerate(0.5,false);
            return;
        case 303:
            landing();
            if(directional(0))return;
            if(static_cast<signed char>(landing_slide)>0)decelerate(static_cast<double>(0.6f),true);
            if(advance())set_action_and_finalize(2);
            if(!frame_timer && frame_index==3)event(27);
            return;
        case 304:
            landing();
            if(directional(1))return;
            if(velocity_x>0.0f)decelerate(2.0,false);
            if(!input_a)work_flag_0=0;
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                set_action_and_finalize(0);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==4){
                if(work_flag_0==1){
                    next_sequence_block();
                    effect(62,static_cast<float>(75*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+98.0),static_cast<unsigned char>(facing),1);
                    return;
                }
                velocity_x=15.0f;
                event(28);
            }
            if(sequence_index==1 && !frame_timer){
                if(frame_index==1){
                    velocity_x=25.0f;
                    event(28);
                }
                if(!frame_timer && frame_index==4)velocity_x=0.0f;
            }
            return;
        case 305:
            landing();
            if(directional(1))return;
            if(frame_index>4)decelerate(1.0,false);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer && frame_index==4)event(28);
            return;
        case 306:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                set_action_and_finalize(10);
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(sequence_index==1 && sequence_time>12)next_sequence_block();
            if(advance())set_action_and_finalize(9);
            if(!sequence_index && frame_index==1 && !frame_timer)event(27);
            return;
        case 307:
            if(!input_a)work_flag_0=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                set_action_and_finalize(10);
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(advance())set_action_and_finalize(9);
            if(entry(1)){
                set_action_and_finalize(9);
                return;
            }
            if(!sequence_index){
                if(!frame_timer && frame_index==3 && work_flag_0==1){
                    next_sequence_block();
                    return;
                }
                if(!frame_timer && frame_index==5){
                    dispatch_character_wave_handle(1);
                    velocity_x=-8.0f;
                    velocity_y=7.0f;
                    acceleration_y=0.5f;
                    float p[3]={
                        0.0f,0.0f,1.0f
                    };
                    spawn_offset(848,67,110.0,p,3);
                }
            }
            if(sequence_index==1){
                if(!frame_index){
                    if(!work_flag_0 && sequence_time<5){
                        select_sequence(0);
                        frame_index=3;
                        return;
                    }
                    if(sequence_time==5)effect(62,static_cast<float>(position_x-static_cast<float>(70*signed_facing())),static_cast<float>(position_y+180.0),static_cast<unsigned char>(facing),1);
                }
                if(!frame_timer && frame_index==3){
                    dispatch_character_wave_handle(1);
                    velocity_x=-8.0f;
                    velocity_y=7.0f;
                    acceleration_y=0.5f;
                    // The target writes only slots 0/1 while passing count 3.
                    float p[3];
                    p[0]=0.0f;
                    p[1]=20.0f;
                    spawn_offset(804,67,110.0,p,3);
                }
            }
            return;
        case 308:
            if(!input_a)work_flag_0=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                set_action_and_finalize(10);
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(advance())set_action_and_finalize(9);
            if(entry(1)){
                set_action_and_finalize(9);
                return;
            }
            if(!sequence_index){
                if(!frame_timer && frame_index==3 && work_flag_0==1){
                    next_sequence_block();
                    return;
                }
                if(!frame_timer && frame_index==5){
                    dispatch_character_wave_handle(1);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    float p[3]={
                        60.0f,1.0f,1.0f
                    };
                    spawn_offset(848,30,30.0,p,3);
                }
            }
            if(sequence_index==1){
                if(!frame_index){
                    if(!work_flag_0 && sequence_time<5){
                        select_sequence(0);
                        frame_index=3;
                        return;
                    }
                    if(sequence_time==5)effect(62,static_cast<float>(position_x-static_cast<float>(70*signed_facing())),static_cast<float>(position_y+180.0),static_cast<unsigned char>(facing),1);
                }
                if(!frame_timer && frame_index==3){
                    dispatch_character_wave_handle(1);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    // The target writes only slots 0/1 while passing count 3.
                    float p[3];
                    p[0]=60.0f;
                    p[1]=20.0f;
                    spawn_offset(804,30,30.0,p,3);
                }
            }
            return;
        case 309:
            velocity_y-=acceleration_y;
            velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.3f));
            if(velocity_x<2.0f)velocity_x=2.0f;
            if(static_cast<unsigned char>(crossed())){
                set_action_and_finalize(10);
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(advance())set_action_and_finalize(9);
            if(!sequence_index && frame_index==3 && !frame_timer){
                event(29);
                velocity_x=10.0f;
                velocity_y=15.0f;
                acceleration_y=0.85f;
            }
            return;
        case 310:
            //4A74D4 TEST AH,5/JP rejects unordered values: clamp only ordered FX<0.
            if(sequence_index==2){
                decelerate(1.0,false);
                landing();
            }
            else{
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    select_sequence(2);
                    position_y=marisa_surface(this);
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    collision_result=1;
                }
            }
            if(advance()){
                if(input_vertical>0){
                    set_action_and_finalize(2);
                    return;
                }
                set_action_and_finalize(3);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==7)event(29);
            return;
        case 320:
            landing();
            if(directional(0))return;
            if(frame_index>1)decelerate(2.0,false);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer && frame_index==2){
                event(28);
                landing_slide=0;
            }
            return;
        case 321:
            landing();
            if(directional(0))return;
            if(frame_index>3)decelerate(0.5,false);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer && frame_index==3){
                event(28);
                velocity_x=7.5f;
                landing_slide=0;
            }
            return;
        case 322:
            landing();
            if(directional(1))return;
            if(frame_index>5)decelerate(3.0,false);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer){
                if(frame_index==4){
                    velocity_x=15.0f;
                    float p[3]={
                        0.0f,0.0f,0.0f
                    };
                    spawn(848,position_x,position_y,static_cast<unsigned char>(facing),1,p,3);
                }
                if(!frame_timer && frame_index==5){
                    event(29);
                    landing_slide=0;
                }
            }
            return;
        case 400:
            landing();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)work_flag_0=0;
            shot800_fan(94,102.0);
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1){
                if((!work_flag_0 && sequence_time>=2 && sequence_time<5) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==5)effect(62,static_cast<float>(position_x-12*signed_facing()),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                aim_short(-10,10);
                work_short_0=1;
                counter(200,45);
            }
            return;
        case 401:
            landing();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)work_flag_0=0;
            shot800_fan(96,130.0);
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1){
                if((!work_flag_0 && sequence_time>=2 && sequence_time<5) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==5)effect(62,static_cast<float>(position_x-12*signed_facing()),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                aim_short(-40,-20);
                work_short_0=1;
                counter(200,45);
            }
            return;
        case 402:
            landing();
            if(!input_b)work_flag_0=0;
            if(work_short_0>=0){
                --work_short_0;
                if(!work_short_0 && sequence_index<4){
                    collision_result=1;
                    dispatch_character_wave_handle(0);
                    charge_card_gauge(5);
                    float p[3];
                    p[0]=static_cast<float>(static_cast<float>(marisa_random_u32()%30u)-15.0);
                    p[1]=static_cast<float>(15+2*work_short_1);
                    p[2]=static_cast<float>(static_cast<float>(marisa_random_u32()&3u)+2.0);
                    spawn_offset(800,87,67.0,p,3);
                    work_short_0=4;
                    ++work_short_1;
                }
            }
            if(advance())set_action_and_finalize(2);
            if(sequence_index==3 && (!work_flag_0 || sequence_time>=30)){
                next_sequence_block();
                return;
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                work_short_0=1;
                counter(200,45);
                effect(62,static_cast<float>(90*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+70.0),static_cast<unsigned char>(facing),1);
            }
            return;
        case 404:
            if(sequence_index==3)landing();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)work_flag_0=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<3){
                select_sequence(3);
                byte_47f=0;
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            shot800_fan(80,115.0);
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1){
                if((!work_flag_0 && sequence_time>=2 && sequence_time<=4) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==5)effect(62,static_cast<float>(position_x-25*signed_facing()),static_cast<float>(position_y+125.0),static_cast<unsigned char>(facing),1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                velocity_x=-6.0f;
                velocity_y=6.0f;
                acceleration_y=0.5f;
                aim_short(-10,10);
                work_short_0=1;
                counter(200,45);
            }
            if(entry(3))set_action_and_finalize(9);
            return;
        case 406:
            if(sequence_index==3)landing();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)work_flag_0=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<3){
                select_sequence(3);
                byte_47f=0;
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            shot800_fan(69,87.0,10);
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1){
                if((!work_flag_0 && sequence_time>=2 && sequence_time<=4) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==5 && work_flag_0==1)effect(62,static_cast<float>(position_x-25*signed_facing()),static_cast<float>(position_y+125.0),static_cast<unsigned char>(facing),1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                velocity_x=-6.0f;
                velocity_y=6.0f;
                acceleration_y=0.5f;
                aim_short(20,40);
                work_short_0=1;
                counter(200,45);
            }
            if(entry(3))set_action_and_finalize(9);
            return;
        case 408:
            landing();
            decelerate(0.75,false);
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer && frame_index==6){
                dispatch_character_wave_handle(1);
                float p[3]={
                    0.0f,2.0f,1.0f
                };
                spawn_offset(848,106,103.0,p,3);
            }
            return;
        case 409:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed())){
                set_action_and_finalize(10);
                zero_motion();
                position_y=marisa_surface(this);
                return;
            }
            if(advance())set_action_and_finalize(9);
            return;
        case 410:
            landing();
            if(!input_c)work_flag_0=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                aim_short(-20,20);
                dispatch_character_wave_handle(2);
                counter(200,60);
                collision_result=1;
                charge_card_gauge(50);
                if(work_short_4){
                    float p[3]={
                        static_cast<float>(work_short_2),5.0f,1.0f
                    };
                    spawn_offset(801,44,85.0,p,3);
                }
                else{
                    float p[3]={
                        static_cast<float>(work_short_2),5.0f,0.0f
                    };
                    spawn_offset(801,44,85.0,p,3);
                }
            }
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1 && sequence_time>0){
                if((!work_flag_0 && sequence_time<=9) || sequence_time>=30){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==10){
                    effect(62,static_cast<float>(position_x-static_cast<float>(23*signed_facing())),static_cast<float>(position_y+93.0),static_cast<unsigned char>(facing),1);
                    work_short_4=1;
                }
            }
            if(sequence_index==3 && sequence_time>20)next_sequence_block();
            return;
        case 411:
            landing();
            if(sequence_index<2 && !input_c)work_flag_0=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                charge_card_gauge(50);
                aim_short(-10,10);
                dispatch_character_wave_handle(4);
                collision_result=1;
                counter(200,60);
                if(work_short_4==1)spawn_offset(803,44,85.0,0,0);
                else spawn_offset(803,44,85.0,0,0);
            }
            if(advance())set_action_and_finalize(0);
            if((sequence_index==1 && sequence_time>4 && (!work_flag_0 || sequence_time>25)) || (sequence_index==4 && sequence_time>8))next_sequence_block();
            return;
        case 412:
            landing();
            if(sequence_index<2 && !input_c)work_short_4=1;
            if(sequence_index==2 && frame_index==1 && !frame_timer){
                dispatch_character_wave_handle(7);
                float p[3]={
                    0.0f,0.0f,0.0f
                };
                collision_result=1;
                counter(200,60);
                charge_card_gauge(50);
                if(work_short_4==1)spawn_offset(802,70,162.0,p,3);
                else spawn_offset(802,70,162.0,p,3);
            }
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1 && sequence_time>4)next_sequence_block();
            return;
        case 414:
            if(sequence_index==5)landing();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                select_sequence(5);
                byte_47f=0;
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(!input_c)work_flag_0=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                counter(200,60);
                collision_result=1;
                charge_card_gauge(50);
                aim_short(-40,40);
                dispatch_character_wave_handle(2);
                if(work_short_4){
                    float p[3]={
                        static_cast<float>(work_short_2),0.0f,1.0f
                    };
                    spawn_offset(801,48,104.0,p,3);
                }
                else{
                    float p[3]={
                        static_cast<float>(work_short_2),0.0f,0.0f
                    };
                    spawn_offset(801,48,104.0,p,3);
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(5)){
                set_action_and_finalize(9);
                return;
            }
            if(sequence_index==1){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.01f));
                if((!work_flag_0 && sequence_time<=9) || sequence_time>30){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==10){
                    work_short_4=1;
                    effect(62,static_cast<float>(position_x-static_cast<float>(23*signed_facing())),static_cast<float>(position_y+107.0),static_cast<unsigned char>(facing),1);
                }
            }
            if(sequence_index==3 && sequence_time>20){
                next_sequence_block();
                return;
            }
            if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            return;
        case 415:
            if(sequence_index==6)landing();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<6){
                select_sequence(6);
                byte_47f=0;
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(sequence_index<2 && !input_c)work_flag_0=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                aim_short(-10,10);
                dispatch_character_wave_handle(4);
                collision_result=1;
                counter(200,60);
                charge_card_gauge(50);
                if(work_short_4==1){
                    float p[3]={
                        static_cast<float>(work_short_2),2.0f,0.0f
                    };
                    spawn_offset(803,48,104.0,p,3);
                }
                else{
                    float p[3]={
                        static_cast<float>(work_short_2),2.0f,0.0f
                    };
                    spawn_offset(803,48,104.0,p,3);
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(6)){
                set_action_and_finalize(9);
                return;
            }
            if((sequence_index==1 && sequence_time>4 && (!work_flag_0 || sequence_time>25)) || (sequence_index==4 && sequence_time>8)){
                next_sequence_block();
                return;
            }
            if(sequence_index==5 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            return;
        case 416:
            if(sequence_index==1)landing();
            if(!sequence_index){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    next_sequence_block();
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                set_action_and_finalize(9);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                dispatch_character_wave_handle(2);
                velocity_x=-4.0f;
                velocity_y=8.0f;
                acceleration_y=0.5f;
                float p[3]={
                    60.0f,0.0f,0.0f
                };
                collision_result=1;
                counter(200,60);
                charge_card_gauge(50);
                spawn_offset(801,30,30.0,p,3);
            }
            return;
        case 418:
            landing();
            decelerate(0.5,false);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer){
                if(frame_index==4){
                    float p[3]={
                        0.0f,0.0f,0.0f
                    };
                    spawn_offset(848,0,0.0,p,3);
                }
                if(!frame_timer && frame_index==5){
                    event(29);
                    landing_slide=0;
                }
            }
            return;
        case 420:
            landing();
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1 && sequence_time>=2){
                next_sequence_block();
                return;
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                collision_result=1;
                word_7a8=40;
                word_7a4=1;
                work_short_0=1;
                counter(200,60);
            }
            return;
        case 421:
            landing();
            if(advance())set_action_and_finalize(2);
            if(sequence_index==2 && !frame_timer && frame_index==2){
                collision_result=1;
                word_7a8=40;
                word_7a4=1;
                work_short_0=1;
                counter(200,60);
            }
            return;
        case 422:
            if(sequence_index==3)landing();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<3){
                select_sequence(3);
                byte_47f=0;
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(advance())set_action_and_finalize(0);
            if(sequence_index==1 && sequence_time>=2){
                next_sequence_block();
                return;
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                collision_result=1;
                velocity_x=-6.0f;
                velocity_y=6.0f;
                acceleration_y=0.5f;
                word_7a8=40;
                word_7a4=1;
                work_short_0=1;
                counter(200,60);
            }
            if(entry(3))set_action_and_finalize(9);
            return;
        case 430:
            landing();
            if(sequence_index<2 && !input_c)work_flag_0=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                counter(200,120);
                word_7a8=60;
                word_7a4=8;
                collision_result=1;
                charge_card_gauge(50);
            }
            if(advance())set_action_and_finalize(0);
            if((sequence_index==1 && sequence_time>16) || (sequence_index==3 && sequence_time>20))next_sequence_block();
            return;
        case 431:
            landing();
            if(advance())set_action_and_finalize(2);
            if(sequence_index==2 && !frame_timer && frame_index==2){
                collision_result=1;
                word_7a8=60;
                word_7a4=8;
                work_short_0=1;
                counter(200,120);
            }
            if(sequence_index==3 && sequence_time>20)next_sequence_block();
            return;
        case 432:
            if(sequence_index==5)landing();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                select_sequence(5);
                byte_47f=0;
                position_y=marisa_surface(this);
                zero_motion();
                return;
            }
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                counter(200,120);
                collision_result=1;
                word_7a8=60;
                word_7a4=8;
                charge_card_gauge(50);
            }
            if(advance())set_action_and_finalize(0);
            if(entry(5)){
                set_action_and_finalize(9);
                return;
            }
            if(sequence_index==1){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.01f));
                if(sequence_time>16){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==3 && sequence_time>20){
                next_sequence_block();
                return;
            }
            if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            return;
        case 500:
            if(sequence_index==4)landing();
            skill_index=0;
            if(sequence_index==1){
                if(sequence_time>20){
                    set_action_and_finalize(504);
                    return;
                }
                if(sequence_time%3==0){
                    float p[3];
                    p[0]=static_cast<float>(static_cast<float>(marisa_random_u32()%60u)+180.0-30.0);
                    p[1]=15.0f;
                    p[2]=static_cast<float>(marisa_random_u32()&3u);
                    spawn_offset(810,-95,100.0,p,3);
                }
                if(collision_result!=0 && collision_result!=1 && collision_result!=3){
                    next_sequence_block();
                    velocity_x=-5.0f;
                    velocity_y=10.0f;
                    acceleration_y=0.35f;
                    return;
                }
            }
            if(sequence_index==2 || sequence_index==3){
                velocity_y-=acceleration_y;
                velocity_x=static_cast<float>(static_cast<double>(0.1f)+velocity_x);
                if(velocity_x>-1.0f)velocity_x=-1.0f;
                if(static_cast<unsigned char>(crossed())){
                    position_y=marisa_surface(this);
                    zero_motion();
                    select_sequence(4);
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                float p[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(849,109,84.0,p,3);
                double y=position_y;
                if(marisa_surface(this)==y)effect(128,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),-1);
                velocity_x=20.0f;
                counter(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(6);
            }
            return;
        case 504:
            if(sequence_index==2)landing();
            skill_index=0;
            if(sequence_index==0 || sequence_index==1){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    position_y=marisa_surface(this);
                    zero_motion();
                    select_sequence(2);
                }
            }
            if(advance())set_action_and_finalize(0);
            return;
        case 505:
            if(sequence_index==3)landing();
            skill_index=4;
            if(sequence_index==1 || sequence_index==2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    position_y=marisa_surface(this);
                    zero_motion();
                    select_sequence(3);
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                charge_card_gauge(50);
                // Four native stores at 4AA153/169/175/17C, while the request count is three.
                float p[4]={
                    0.0f,27.5f,0.0f,0.0f
                };
                spawn_offset(811,109,84.0,p,3);
                effect(127,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),-1);
                velocity_x=-7.5f;
                velocity_y=10.0f;
                acceleration_y=0.55f;
                counter(200,120);
                dispatch_character_wave_handle(26);
            }
            return;
        case 506:
            if(sequence_index==3)landing();
            skill_index=4;
            if(sequence_index==1 || sequence_index==2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    position_y=marisa_surface(this);
                    zero_motion();
                    select_sequence(3);
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                charge_card_gauge(50);
                float p[4]={
                    -30.0f,27.5f,0.0f,0.0f
                };
                spawn_offset(811,109,84.0,p,3);
                effect(127,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),-1);
                velocity_x=-7.5f;
                velocity_y=10.0f;
                acceleration_y=0.55f;
                counter(200,120);
                dispatch_character_wave_handle(26);
            }
            return;
        case 510:
            case 512:
            if(sequence_index==4)landing();
            skill_index=8;
            if(sequence_index==1 || sequence_index==2 || sequence_index==3){
                velocity_x=static_cast<float>(velocity_x-0.75);
                if(velocity_x<2.0f)velocity_x=2.0f;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    position_y=marisa_surface(this);
                    zero_motion();
                    select_sequence(4);
                    rotation_z=0.0f;
                }
                if(sequence_index==1){
                    work_float_0=static_cast<float>(work_float_0+2.0);
                    rotation_z=static_cast<float>(rotation_z-25.0);
                    if(rotation_z<-720.0f){
                        next_sequence_block();
                        rotation_z=0.0f;
                        return;
                    }
                }
                if(sequence_index==3 && sequence_time>=24){
                    set_action_and_finalize(9);
                    return;
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                float p[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(812,50,50.0,p,3);
                p[2]=1.0f;
                spawn_offset(812,50,50.0,p,3);
                velocity_x=17.5f;
                velocity_y=12.5f;
                acceleration_y=0.45f;
                counter(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(6);
                center_x=0.0f;
                center_y=100.0f;
            }
            return;
        case 520:
            if(!sequence_index || sequence_index==4)landing();
            skill_index=1;
            if(sequence_index==1){
                if(sequence_time>20)next_sequence_block();
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-0.75);
                decelerate(0.5,false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(crossed())){
                next_sequence_block();
                position_y=marisa_surface(this);
                zero_motion();
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                float p[3]={
                    -85.0f,0.0f,1.0f
                };
                spawn_offset(849,61,232.0,p,3);
                effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(5);
                counter(200,120);
                charge_card_gauge(50);
                velocity_x=12.5f;
                velocity_y=17.5f;
                acceleration_y=0.6f;
            }
            return;
        case 521:
            if(!sequence_index || sequence_index==4)landing();
            skill_index=1;
            if(sequence_index==1){
                if(sequence_time>20)next_sequence_block();
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-0.75);
                decelerate(static_cast<double>(0.4f),false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(crossed())){
                next_sequence_block();
                position_y=marisa_surface(this);
                zero_motion();
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                float p[3]={
                    -85.0f,0.0f,1.0f
                };
                spawn_offset(849,61,232.0,p,3);
                effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(5);
                counter(200,120);
                charge_card_gauge(50);
                velocity_x=15.0f;
                velocity_y=25.0f;
                acceleration_y=0.6f;
            }
            return;
        case 525:
            if(!sequence_index || sequence_index==4)landing();
            skill_index=5;
            if(sequence_index==1){
                if(sequence_time>20){
                    next_sequence_block();
                    velocity_y=static_cast<float>(velocity_y*0.5);
                }
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.55f));
                decelerate(0.5,false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(crossed())){
                next_sequence_block();
                position_y=marisa_surface(this);
                zero_motion();
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                float p[3];
                p[0]=-85.0f;
                p[1]=0.0f;
                if(skill_level_5>=4)p[2]=5.0f;
                if(skill_level_5<=3)p[2]=4.0f;
                if(skill_level_5<=1)p[2]=3.0f;
                spawn_offset(849,61,232.0,p,3);
                effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(28);
                counter(200,120);
                charge_card_gauge(50);
                velocity_x=7.0f;
                velocity_y=30.0f;
                acceleration_y=0.5f;
                collision_result=1;
            }
            if(entry(3))collision_result=1;
            return;
        case 526:
            if(!sequence_index || sequence_index==4)landing();
            skill_index=5;
            if(sequence_index==1){
                if(sequence_time>30)next_sequence_block();
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.55f));
                decelerate(0.5,false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(crossed())){
                next_sequence_block();
                position_y=marisa_surface(this);
                zero_motion();
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                float p[3]={
                    -85.0f,0.0f,3.0f
                };
                spawn_offset(849,61,232.0,p,3);
                effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(28);
                counter(200,120);
                charge_card_gauge(50);
                velocity_x=25.0f;
                velocity_y=20.0f;
                acceleration_y=0.5f;
                collision_result=1;
            }
            if(entry(3))collision_result=1;
            return;
        case 530:
            landing();
            skill_index=9;
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer && frame_index==5){
                float p[3]={
                    -70.0f,30.0f,0.0f
                };
                spawn_offset(817,18,164.0,p,3);
                effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(30);
                counter(200,120);
                charge_card_gauge(50);
                collision_result=1;
            }
            return;
        case 531:
            landing();
            skill_index=9;
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer && frame_index==5){
                float p[3]={
                    -70.0f,50.0f,0.0f
                };
                spawn_offset(817,18,164.0,p,3);
                effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(30);
                counter(200,120);
                charge_card_gauge(50);
                collision_result=1;
            }
            return;
        case 540:
            landing();
            skill_index=2;
            if(sequence_index<=1 && !input_b)work_flag_0=0;
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                set_action_and_finalize(0);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                charge_card_gauge(50);
                counter(200,120);
                collision_result=1;
                float p[3]={
                    4.0f,0.0f,0.0f
                };
                spawn_offset(820,70,165.0,p,3);
                dispatch_character_wave_handle(7);
            }
            if(sequence_index==1 && !frame_index && !work_flag_0){
                select_sequence(0);
                frame_index=7;
            }
            return;
        case 541:
            landing();
            skill_index=2;
            if(sequence_index<=1 && !input_c)work_flag_0=0;
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                set_action_and_finalize(0);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                charge_card_gauge(50);
                counter(200,120);
                collision_result=1;
                float p[3]={
                    10.0f,0.0f,0.0f
                };
                spawn_offset(820,70,165.0,p,3);
                dispatch_character_wave_handle(7);
            }
            if(sequence_index==1 && !frame_index && !work_flag_0){
                select_sequence(0);
                frame_index=7;
            }
            return;
        case 542:
            if(sequence_index==2)landing();
            skill_index=2;
            if(sequence_index<2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    zero_motion();
                    select_sequence(2);
                    position_y=marisa_surface(this);
                    return;
                }
            }
            if(sequence_index<=1 && !input_b)work_flag_0=0;
            if(advance())set_action_and_finalize(9);
            if(entry(1)){
                set_action_and_finalize(9);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==6){
                dispatch_character_wave_handle(7);
                velocity_x=-4.0f;
                velocity_y=8.0f;
                acceleration_y=0.5f;
                collision_result=1;
                float p[3]={
                    0.0f,0.0f,1.0f
                };
                spawn_offset(820,30,62.0,p,3);
                counter(200,120);
                charge_card_gauge(50);
            }
            return;
        case 545:
            landing();
            skill_index=6;
            if(sequence_index<=1 && !input_b)work_flag_0=0;
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                set_action_and_finalize(0);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                charge_card_gauge(50);
                counter(200,120);
                collision_result=1;
                float p=0.0f;
                spawn_offset(821,70,165.0,&p,1);
                dispatch_character_wave_handle(7);
            }
            if(sequence_index==1 && !frame_index && !work_flag_0){
                select_sequence(0);
                frame_index=7;
            }
            return;
        case 547:
            if(sequence_index==2)landing();
            skill_index=2;
            if(sequence_index<2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    zero_motion();
                    select_sequence(2);
                    position_y=marisa_surface(this);
                    return;
                }
            }
            if(sequence_index<=1 && !input_b)work_flag_0=0;
            if(advance())set_action_and_finalize(9);
            if(entry(1)){
                set_action_and_finalize(9);
                return;
            }
            if(!sequence_index){
                if(!frame_timer && frame_index==8 && work_flag_0==1){
                    next_sequence_block();
                    return;
                }
                if(!frame_timer && frame_index==6){
                    collision_result=1;
                    dispatch_character_wave_handle(7);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    spawn_offset(816,30,62.0,0,0);
                    counter(200,120);
                    charge_card_gauge(50);
                }
            }
            return;
        case 550:
            landing();
            skill_index=10;
            if(advance())set_action_and_finalize(9);
            if(!frame_timer && frame_index==5){
                float p[3];
                p[0]=-90.0f;
                p[1]=20.0f;
                p[2]=static_cast<float>(marisa_random(6));
                spawn_offset(822,53,124.0,p,3);
            }
            return;
        case 551:
            landing();
            skill_index=10;
            if(advance())set_action_and_finalize(9);
            if(!frame_timer && frame_index==5){
                float p[3];
                p[0]=180.0f;
                p[1]=20.0f;
                p[2]=static_cast<float>(marisa_random(6));
                spawn_offset(822,53,124.0,p,3);
            }
            return;
        case 560:
            {
                landing();
                skill_index=3;
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_b))work_flag_0=0;
                shot825_burst(false,false);
                if(advance())set_action_and_finalize(0);
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!work_flag_0){
                            next_sequence_block();
                            return;
                        }
                        if(sequence_time==10)effect(62,static_cast<float>(position_x-static_cast<float>(23*signed_facing())),static_cast<float>(position_y+(95.0)),static_cast<unsigned char>(facing),1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(825,-24,95.0,p,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    work_short_0=1;
                    counter(200,120);
                    charge_card_gauge(50);
                }
                if(sequence_index==3 && ((sequence_time>10 && !work_flag_0) || sequence_time>25)){
                    next_sequence_block();
                    return;
                }
            }
            return;
        case 561:
            {
                landing();
                skill_index=3;
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_c))work_flag_0=0;
                shot825_burst(false,true);
                if(advance())set_action_and_finalize(0);
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!work_flag_0){
                            next_sequence_block();
                            return;
                        }
                        if(sequence_time==10)effect(62,static_cast<float>(position_x-static_cast<float>(23*signed_facing())),static_cast<float>(position_y+(95.0)),static_cast<unsigned char>(facing),1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(825,-24,95.0,p,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    work_short_0=1;
                    counter(200,120);
                }
                if(sequence_index==3 && ((sequence_time>10 && !work_flag_0) || sequence_time>25)){
                    next_sequence_block();
                    return;
                }
            }
            return;
        case 562:
            {
                if(sequence_index==5)landing();
                skill_index=3;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                        select_sequence(5);
                        byte_47f=0;
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_b))work_flag_0=0;
                shot825_burst(true,true);
                if(advance())set_action_and_finalize(0);
                if(entry(5)){
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!work_flag_0){
                            next_sequence_block();
                            return;
                        }
                        if(sequence_time==10)effect(62,static_cast<float>(position_x-static_cast<float>(23*signed_facing())),static_cast<float>(position_y+(107.0)),static_cast<unsigned char>(facing),1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(825,-23,107.0,p,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    work_short_0=1;
                    counter(200,120);
                }
                if(sequence_index==3 && ((sequence_time>10 && !work_flag_0) || sequence_time>25)){
                    next_sequence_block();
                }
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case 563:
            {
                if(sequence_index==5)landing();
                skill_index=3;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                        select_sequence(5);
                        byte_47f=0;
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_c))work_flag_0=0;
                shot825_burst(true,true);
                if(advance())set_action_and_finalize(0);
                if(entry(5)){
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!work_flag_0){
                            next_sequence_block();
                            return;
                        }
                        if(sequence_time==10)effect(62,static_cast<float>(position_x-static_cast<float>(23*signed_facing())),static_cast<float>(position_y+(107.0)),static_cast<unsigned char>(facing),1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(825,-23,107.0,p,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    work_short_0=1;
                    counter(200,120);
                }
                if(sequence_index==3 && ((sequence_time>10 && !work_flag_0) || sequence_time>25)){
                    next_sequence_block();
                }
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case 565:
            {
                landing();
                skill_index=7;
                if(sequence_index<2 && !(input_b))work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    {
                        charge_card_gauge(50);
                        collision_result=1;
                        dispatch_character_wave_handle(29);
                    }
                    aim_short(-10,10);
                    dispatch_character_wave_handle(4);
                    counter(200,60);
                    float p[3];
                    p[0]=0.0f;
                    p[1]=0.0f;
                    if(skill_level_7<=3)p[2]=0.0f;
                    else p[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(85.0);
                    if(work_short_4==1)                 spawn(826,static_cast<float>((44)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                    else                 spawn(826,static_cast<float>((44)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                }
                if(advance())set_action_and_finalize(0);
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(826,-24,95.0,p,3);
                }
                if(sequence_index==1 && sequence_time>10 && (!work_flag_0 || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
            }
            return;
        case 566:
            {
                landing();
                skill_index=7;
                if(sequence_index<2 && !(input_c))work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    {
                        charge_card_gauge(50);
                        collision_result=1;
                        dispatch_character_wave_handle(29);
                    }
                    aim_short(-10,10);
                    dispatch_character_wave_handle(4);
                    counter(200,60);
                    float p[3];
                    p[0]=0.0f;
                    p[1]=0.0f;
                    if(skill_level_7<=3)p[2]=0.0f;
                    else p[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(85.0);
                    if(work_short_4==1)                 spawn(826,static_cast<float>((44)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                    else                 spawn(826,static_cast<float>((44)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                }
                if(advance())set_action_and_finalize(0);
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(826,-24,95.0,p,3);
                }
                if(sequence_index==1 && sequence_time>10 && (!work_flag_0 || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
            }
            return;
        case 567:
            {
                if(sequence_index==5)landing();
                skill_index=7;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                        select_sequence(5);
                        byte_47f=0;
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                if(sequence_index<2 && !(input_b))work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    aim_short(-10,10);
                    {
                        dispatch_character_wave_handle(29);
                        collision_result=1;
                    }
                    counter(200,60);
                    charge_card_gauge(50);
                    float p[3];
                    p[0]=0.0f;
                    p[1]=0.0f;
                    if(skill_level_7<=3)p[2]=0.0f;
                    else p[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(104.0);
                    if(work_short_4==1)                 spawn(826,static_cast<float>((48)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                    else                 spawn(826,static_cast<float>((48)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                }
                if(advance())set_action_and_finalize(0);
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(826,-48,104.0,p,3);
                }
                if(entry(5)){
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1 && sequence_time>10 && (!work_flag_0 || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case 568:
            {
                if(sequence_index==5)landing();
                skill_index=7;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                        select_sequence(5);
                        byte_47f=0;
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                if(sequence_index<2 && !(input_c))work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    aim_short(-10,10);
                    {
                        dispatch_character_wave_handle(29);
                        collision_result=1;
                    }
                    counter(200,60);
                    charge_card_gauge(50);
                    float p[3];
                    p[0]=0.0f;
                    p[1]=0.0f;
                    if(skill_level_7<=3)p[2]=0.0f;
                    else p[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(104.0);
                    if(work_short_4==1)                 spawn(826,static_cast<float>((48)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                    else                 spawn(826,static_cast<float>((48)*static_cast<signed char>(direction)+position_x),y,direction,1,p,3);
                }
                if(advance())set_action_and_finalize(0);
                if(entry(1)){
                    float p[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(826,-48,104.0,p,3);
                }
                if(entry(5)){
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1 && sequence_time>10 && (!work_flag_0 || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case 570:
            {
                landing();
                skill_index=11;
                if(sequence_index<2 && !input_c)work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    collision_result=1;
                    dispatch_character_wave_handle(34);
                    counter(200,60);
                    float p[3]={
                        30.0f,0.0f,4.0f
                    };
                    if(work_short_4==1){
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance())set_action_and_finalize(0);
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(10))next_sequence_block();
            }
            return;
        case 571:
            {
                landing();
                skill_index=11;
                if(sequence_index<2 && !input_c)work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    collision_result=1;
                    dispatch_character_wave_handle(34);
                    counter(200,60);
                    float p[3]={
                        45.0f,0.0f,4.0f
                    };
                    if(work_short_4==1){
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,44,85.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance())set_action_and_finalize(0);
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(20))next_sequence_block();
            }
            return;
        case 572:
            {
                if(sequence_index==5)landing();
                skill_index=11;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                        select_sequence(5);
                        byte_47f=0;
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                if(sequence_index<2 && !input_c)work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    collision_result=1;
                    dispatch_character_wave_handle(34);
                    counter(200,60);
                    float p[3]={
                        30.0f,0.0f,4.0f
                    };
                    if(work_short_4==1){
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance())set_action_and_finalize(0);
                if(entry(5)){
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(10))next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case 573:
            {
                if(sequence_index==5)landing();
                skill_index=11;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed()) && sequence_index<5){
                        select_sequence(5);
                        byte_47f=0;
                        position_y=marisa_surface(this);
                        zero_motion();
                        return;
                    }
                }
                if(sequence_index<2 && !input_c)work_flag_0=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    collision_result=1;
                    dispatch_character_wave_handle(34);
                    counter(200,60);
                    float p[3]={
                        45.0f,0.0f,4.0f
                    };
                    if(work_short_4==1){
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(827,44,85.0,p,3);
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                p[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_level_11<=3)p[2]=0.0f;
                                else p[2]=6.0f;
                                spawn_offset(827,48,104.0,p,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance())set_action_and_finalize(0);
                if(entry(5)){
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(20))next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case 599:
            if(work_short_0>0 && frame_index<7 && work_short_0<12){
                work_short_2=static_cast<short>(marisa_random_u32()%35u);
                float p[3];
                p[0]=static_cast<float>(-20-work_short_2);
                p[1]=static_cast<float>(static_cast<short>(static_cast<short>(marisa_random_u32()%5u)+10));
                p[2]=0.0f;
                spawn(807,static_cast<float>((work_short_0+1)*signed_facing()*20+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),1,p,3);
                p[0]=static_cast<float>(marisa_random_u32()%360u);
                p[1]=0.0f;
                p[2]=1.0f;
                spawn(801,static_cast<float>((work_short_0+1)*signed_facing()*20+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),1,p,3);
                if(work_short_0==1){
                    dispatch_character_wave_handle(0);
                    counter(200,120);
                }
                ++work_short_0;
            }
            if(advance())set_action_and_finalize(0);
            if(!frame_timer && frame_index==5)work_short_0=1;
            return;
        case 600:
            landing();
            texture(5,2);
            if(sequence_index==1){
                if(sequence_time>60){
                    next_sequence_block();
                    return;
                }
                if(sequence_time%10==0)effect(127,static_cast<float>(position_x-static_cast<float>(100*signed_facing())),position_y,static_cast<unsigned char>(facing),-1);
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && frame_index==2 && !frame_timer)spell_flash(-23,94.0,3);
            if(entry(1)){
                spawn_offset(990,-80,130.0,0,0);
                dispatch_character_wave_handle(10);
                float p[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(850,25,87.0,p,3);
                p[2]=2.0f;
                spawn_offset(850,25,87.0,p,3);
                p[2]=4.0f;
                spawn_offset(850,25,87.0,p,3);
            }
            return;
        case 601:
            landing();
            texture(5,2);
            if(sequence_index==1){
                if(sequence_time>90){
                    next_sequence_block();
                    return;
                }
                if(sequence_time%10==0)effect(127,static_cast<float>(position_x-static_cast<float>(100*signed_facing())),position_y,static_cast<unsigned char>(facing),-1);
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && frame_index==2 && !frame_timer)spell_flash(-23,94.0,3);
            if(entry(1)){
                spawn_offset(990,-80,130.0,0,0);
                dispatch_character_wave_handle(10);
                float p[3]={
                    0.0f,2.0f,0.0f
                };
                spawn_offset(851,25,87.0,p,3);
                p[1]=-2.0f;
                spawn_offset(851,25,87.0,p,3);
                p[1]=0.0f;
                p[2]=2.0f;
                spawn_offset(851,25,87.0,p,3);
            }
            return;
        case 602:
            landing();
            texture(5,2);
            if(sequence_index==1){
                if(sequence_time%10==0 && sequence_time<=90){
                    float p[3]={
                        0.0f,0.0f,5.0f
                    };
                    spawn_offset(852,25,150.0,p,3);
                    effect(127,static_cast<float>(position_x-static_cast<float>(100*signed_facing())),position_y,static_cast<unsigned char>(facing),-1);
                }
                if(sequence_time>120){
                    next_sequence_block();
                    return;
                }
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(18,83.0,5);
            if(entry(1)){
                spawn_offset(990,-80,130.0,0,0);
                dispatch_character_wave_handle(11);
                float p[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(852,25,150.0,p,3);
                p[2]=2.0f;
                spawn_offset(852,25,150.0,p,3);
                p[2]=4.0f;
                spawn_offset(852,25,150.0,p,3);
            }
            return;
        case 603:
            if(sequence_index==6)landing();
            texture(5,2);
            if(sequence_index==1)velocity_y-=acceleration_y;
            if(sequence_index==3){
                if(sequence_time%10==0 && sequence_time<=90){
                    float p[3]={
                        work_float_0,0.0f,5.0f
                    };
                    spawn_offset(853,30,53.0,p,3);
                }
                if(signed_facing()*input_horizontal>0 || input_vertical<0)work_float_0=static_cast<float>(work_float_0-static_cast<double>(0.2f));
                if(signed_facing()*input_horizontal<0 || input_vertical>0)work_float_0=static_cast<float>(work_float_0+static_cast<double>(0.2f));
                velocity_x=static_cast<float>(marisa_cosine(static_cast<float>(180.0-work_float_0))*3.0);
                velocity_y=static_cast<float>(marisa_sine(static_cast<float>(180.0-work_float_0))*3.0);
                if(sequence_time>120){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==4 || sequence_index==5){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    zero_motion();
                    position_y=marisa_surface(this);
                    select_sequence(6);
                    return;
                }
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(18,83.0,5);
            if(sequence_index==1 && !frame_timer){
                if(!frame_index){
                    velocity_x=-4.0f;
                    velocity_y=23.0f;
                    acceleration_y=0.6f;
                }
                if(!frame_timer && frame_index==9){
                    velocity_x=static_cast<float>(velocity_x*static_cast<double>(0.2f));
                    velocity_y=static_cast<float>(static_cast<double>(0.2f)*velocity_y);
                    acceleration_y=0.0f;
                    zero_motion();
                }
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                dispatch_character_wave_handle(11);
                float p[3];
                work_float_0=60.0f;
                p[0]=work_float_0;
                p[1]=0.0f;
                p[2]=0.0f;
                spawn_offset(853,30,53.0,p,3);
                p[2]=2.0f;
                spawn_offset(853,30,53.0,p,3);
                p[2]=4.0f;
                spawn_offset(853,30,53.0,p,3);
            }
            if(sequence_index==4 && !frame_timer && frame_index==1)acceleration_y=0.5f;
            return;
        case 604:
            landing();
            texture(5,2);
            if(sequence_index==1 && sequence_time>120){
                next_sequence_block();
                return;
            }
            if(entry(1)){
                dispatch_character_wave_handle(10);
                float p=0.0f;
                spawn_offset(853,-25,150.0,&p,1);
                p=90.0f;
                spawn_offset(853,-25,150.0,&p,1);
                p=180.0f;
                spawn_offset(853,-25,150.0,&p,1);
                p=270.0f;
                spawn_offset(853,-25,150.0,&p,1);
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(-2,120.0,3);
            return;
        case 605:
            if(sequence_index==4)landing();
            if(sequence_index<2)texture(5,2);
            if(collision_result==1 && !work_short_1){
                work_short_1=1;
                dispatch_character_wave_handle(14);
            }
            if(sequence_index==1){
                if((classify_fighter_x_boundary()!=0 && collision_result!=1 && ((facing==1 && position_x>640.0f) || (facing==-1 && position_x<640.0f))) || (!remaining_hits && collision_result==2)){
                    next_sequence_block();
                    velocity_x=-2.5f;
                    velocity_y=15.0f;
                    acceleration_y=0.5f;
                }
                float p[3];
                p[0]=static_cast<float>(static_cast<float>(marisa_random_u32()%60u)-30.0);
                p[1]=static_cast<float>(marisa_random_u32()%10u+15u);
                p[2]=2.0f;
                spawn(810,static_cast<float>(position_x-static_cast<float>(90*signed_facing())),static_cast<float>(position_y+95.0),static_cast<unsigned char>(-facing),1,p,3);
            }
            if(sequence_index==2 || sequence_index==3){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    zero_motion();
                    position_y=marisa_surface(this);
                    select_sequence(4);
                    return;
                }
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer && frame_index==2){
                pending_time_stop=40;
                event(23);
                sequence_window(0,2,60);
                secondary_cycle();
                effect(115,static_cast<float>(position_x-0.0),static_cast<float>(position_y+70.0),static_cast<unsigned char>(facing),1);
            }
            if(entry(1)){
                remaining_hits=20;
                velocity_x=30.0f;
                dispatch_character_wave_handle(13);
                float p[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(857,0,0.0,p,3);
                if(marisa_on_surface(this))effect(127,position_x,0.0f,static_cast<unsigned char>(facing),1);
            }
            if(sequence_index==1 && !frame_timer){
                if(collision_result!=0){
                    collision_result=0;
                    velocity_x=10.0f;
                }
                else{
                    collision_result=0;
                    velocity_x=25.0f;
                }
            }
            return;
        case 606:
            if(!sequence_index || sequence_index==4)landing();
            texture(5,2);
            if(sequence_index==1){
                if(sequence_time>40)next_sequence_block();
                if(sequence_time%3==0){
                    float p[3];
                    p[0]=static_cast<float>(static_cast<float>(marisa_random_u32()%60u)+95.0-30.0);
                    p[1]=15.0f;
                    p[2]=static_cast<float>(marisa_random_u32()&3u);
                    spawn_offset(810,40,51.0,p,3);
                }
                if(collision_result){
                    ++work_short_0;
                    if(work_short_0>3){
                        work_short_0=0;
                        collision_result=0;
                    }
                }
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.85f));
                decelerate(static_cast<double>(0.35f),false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(crossed())){
                next_sequence_block();
                position_y=marisa_surface(this);
                zero_motion();
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer && frame_index==3){
                pending_time_stop=40;
                event(23);
                sequence_window(0,3,60);
                secondary_cycle();
                effect(115,static_cast<float>(66*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+81.0),static_cast<unsigned char>(facing),1);
            }
            if(entry(1)){
                float p[3]={
                    -80.0f,0.0f,2.0f
                };
                spawn_offset(849,61,232.0,p,3);
                effect(127,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(15);
                velocity_x=15.0f;
                velocity_y=32.5f;
                acceleration_y=0.6f;
            }
            return;
        case 607:
            if(sequence_index==4)landing();
            if(sequence_index<3)texture(5,2);
            if(sequence_index==1 && sequence_time>60){
                next_sequence_block();
                dispatch_character_wave_handle(16);
                float p[3]={
                    0.0f,0.0f,3.0f
                };
                spawn_offset(858,-200,275.0,p,3);
                p[2]=4.0f;
                spawn_offset(858,-200,275.0,p,3);
            }
            if(sequence_index==2 && work_short_0==1){
                next_sequence_block();
                zero_motion();
                acceleration_y=0.5f;
                position_y=1600.0f;
            }
            if(sequence_index==3){
                velocity_y=static_cast<float>(velocity_y-0.5);
                if(static_cast<unsigned char>(crossed())){
                    next_sequence_block();
                    position_y=marisa_surface(this);
                    zero_motion();
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(1)){
                float p[3]={
                    0.0f,0.0f,1.0f
                };
                spawn_offset(858,0,0.0,p,3);
                pending_time_stop=40;
                event(23);
                sequence_window(0,5,60);
                secondary_cycle();
                effect(115,static_cast<float>(66*signed_facing()+static_cast<double>(position_x)),static_cast<float>(position_y+81.0),static_cast<unsigned char>(facing),1);
                velocity_x=-30.0f;
            }
            return;
        case 608:
            landing();
            texture(5,2);
            if(sequence_index<5 && work_short_0>0){
                if(sequence_index<=3 && work_short_0%4==1){
                    dispatch_character_wave_handle(19);
                    float p[4];
                    p[0]=static_cast<float>(static_cast<double>(static_cast<float>(marisa_random(40)))-20.0);
                    p[1]=10.0f;
                    p[2]=static_cast<float>(marisa_random(4));
                    p[3]=0.0f;
                    spawn_offset(859,25,87.0,p,4);
                }
                ++work_short_0;
            }
            if(sequence_index==1 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(sequence_index==3 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(advance())set_action_and_finalize(0);
            if(entry(5)){
                set_action_and_finalize(0);
                return;
            }
            if(entry(1))spell_flash(-23,94.0,1);
            if(entry(6))spell_flash(-25,106.0,1);
            if(sequence_index==2 && frame_index==2 && !frame_timer)work_short_0=1;
            if(sequence_index==7 && frame_index==2 && !frame_timer)work_short_0=1;
            return;
        case 658:
            if(sequence_index==5)landing();
            else texture(5,2);
            if(work_short_0>0){
                if(sequence_index<=3 && work_short_0%4==1){
                    dispatch_character_wave_handle(19);
                    float p[4];
                    p[0]=static_cast<float>(static_cast<double>(static_cast<float>(marisa_random(40)))-20.0);
                    p[1]=10.0f;
                    p[2]=static_cast<float>(marisa_random(4));
                    p[3]=0.0f;
                    spawn_offset(859,25,107.0,p,4);
                }
                ++work_short_0;
            }
            if(sequence_index==1 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(sequence_index==3 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(sequence_index==4){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    select_sequence(5);
                    zero_motion();
                    position_y=marisa_surface(this);
                    return;
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(5)){
                set_action_and_finalize(9);
                return;
            }
            if(entry(1))spell_flash(-23,106.0,1);
            if(sequence_index==2 && frame_index==2 && !frame_timer)work_short_0=1;
            if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.3f;
            return;
        case 611:
            if(sequence_index==3)landing();
            texture(5,2);
            if(sequence_index==1 || sequence_index==2){
                velocity_y-=acceleration_y;
                velocity_x=static_cast<float>(velocity_x+0.75);
                if(velocity_x>-1.0f)velocity_x=-1.0f;
                if(velocity_x>0.0f)velocity_x=0.0f;
                if(static_cast<unsigned char>(crossed())){
                    position_y=marisa_surface(this);
                    zero_motion();
                    select_sequence(3);
                }
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer && frame_index==9)spell_flash(-23,94.0,2);
            if(entry(1)){
                dispatch_character_wave_handle(20);
                float p[4]={
                    0.0f,25.0f,0.0f,0.0f
                };
                velocity_x=-25.0f;
                velocity_y=10.0f;
                acceleration_y=0.5f;
                spawn_offset(860,73,95.0,p,4);
                effect(127,static_cast<float>(200*signed_facing()+static_cast<double>(position_x)),position_y,static_cast<unsigned char>(facing),-1);
            }
            return;
        case 610:
            landing();
            if(sequence_index==1){
                float p[4]={
                    static_cast<float>((15*work_short_1+work_short_0)*6),10.0f,static_cast<float>(work_short_1%4),0.0f
                };
                spawn_offset(861,28,185.0,p,4);
                ++work_short_1;
                ++work_short_0;
                if(sequence_index==1 && sequence_time>60){
                    next_sequence_block();
                    return;
                }
            }
            if(advance())set_action_and_finalize(0);
            if(entry(5)){
                set_action_and_finalize(0);
                return;
            }
            if(!sequence_index && frame_index==2 && !frame_timer){
                pending_time_stop=40;
                event(23);
                effect(115,static_cast<float>(position_x-20*signed_facing()),static_cast<float>(position_y+80.0),static_cast<unsigned char>(facing),1);
                sequence_window(0,1,60);
            }
            if(entry(6))spell_flash(-25,106.0,4);
            if(!sequence_index && frame_index==5 && !frame_timer){
                work_short_0=1;
                float p[4]={
                    0.0f,0.0f,4.0f,0.0f
                };
                spawn_offset(861,28,185.0,p,4);
                p[2]=5.0f;
                p[3]=0.0f;
                spawn_offset(861,28,185.0,p,4);
            }
            if(sequence_index==7 && frame_index==2 && !frame_timer)work_short_0=1;
            return;
        case 612:
            landing();
            if(advance())set_action_and_finalize(0);
            if(!sequence_index){
                if(!frame_timer && frame_index==5){
                    float p[4]={
                        0.0f,0.0f,0.0f,0.0f
                    };
                    spawn_offset(863,70,165.0,p,4);
                    dispatch_character_wave_handle(7);
                }
                if(!sequence_index && frame_index==3 && !frame_timer){
                    pending_time_stop=40;
                    event(23);
                    effect(115,static_cast<float>(position_x-22*signed_facing()),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),1);
                    sequence_window(0,1,60);
                }
            }
            return;
        case 613:
            if(sequence_index==2)landing();
            if(sequence_index<2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    zero_motion();
                    select_sequence(2);
                    position_y=marisa_surface(this);
                    return;
                }
            }
            if(sequence_index==1 && sequence_time>20){
                set_action_and_finalize(9);
                return;
            }
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer){
                if(frame_index==3){
                    velocity_x=0.0f;
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    spell_flash(-46,150.0,1);
                }
                if(!frame_timer && frame_index==6){
                    dispatch_character_wave_handle(7);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    float p[4]={
                        0.0f,0.0f,1.0f,0.0f
                    };
                    spawn_offset(863,30,62.0,p,4);
                }
            }
            return;
        case 615:
            landing();
            texture(5,2);
            if(advance())set_action_and_finalize(0);
            {
                if(!sequence_index && !frame_timer && frame_index==7){
                    dispatch_character_wave_handle(24);
                    word_7a6=600;
                    word_7a4=0;
                    float p[3];
                    float n=0.0f;
                    do{
                        p[0]=static_cast<float>(90.0*n);
                        p[1]=0.0f;
                        p[2]=static_cast<float>(n+0.0);
                        spawn(865,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1,p,3);
                        n=static_cast<float>(n+1.0);
                    }
                    while(n<4.0f);
                    for(int angle=0;angle<360;angle+=45){
                        p[0]=static_cast<float>(static_cast<double>(angle)+30.0+static_cast<double>(static_cast<float>(marisa_random(40))));
                        p[1]=13.0f;
                        p[2]=2.0f;
                        if(p[0]>=0.0f && p[0]<=180.0f)spawn(848,position_x,position_y,facing,1,p,3);
                        else spawn(848,position_x,position_y,facing,-1,p,3);
                    }
                }
                if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(-36,83.0,2);
            }
            return;
        case 619:
            landing();
            texture(5,2);
            if((sequence_index==1 && sequence_time>=45) || (sequence_index==4 && sequence_time>=90) || (sequence_index==5 && sequence_time>=40)){
                next_sequence_block();
                return;
            }
            if(advance())set_action_and_finalize(0);
            if(entry(4))spawn_offset(990,-80,130.0,0,0);
            if(!sequence_index && !frame_timer){
                if(frame_index==3)spell_flash(-16,100.0,5);
                if(!frame_timer && frame_index==5){
                    float p[3]={
                        0.0f,0.0f,11.0f
                    };
                    spawn_offset(869,100,105.0,p,3);
                    dispatch_character_wave_handle(10);
                    ++work_short_1;
                }
            }
            return;
        case 695:
            landing();
            if(advance())set_action_and_finalize(0);
            if(!sequence_index && !frame_timer && frame_index==4){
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
            if(frame_index>5)decelerate(3.0,false);
            if(advance())set_action_and_finalize(0);
            if(!frame_timer){
                if(frame_index==4){
                    velocity_x=15.0f;
                    float p[3]={
                        0.0f,0.0f,0.0f
                    };
                    spawn_offset(848,0,0.0,p,3);
                }
                if(!frame_timer && frame_index==5){
                    event(29);
                    landing_slide=0;
                }
            }
            return;
        case 707:
            landing();
            if(velocity_x>12.0f){
                velocity_x=static_cast<float>(velocity_x-0.5);
                if(velocity_x<12.0f)velocity_x=12.0f;
            }
            if(advance()){
                set_action_and_finalize(700);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==3){
                velocity_x=15.0f;
                dash_effects(false,80.0,true);
            }
            if(sequence_index==1){
                if(sequence_time%5==0)dash_dust(false);
                if(sequence_time>30){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==2)decelerate(0.5,false);
            return;
        case 708:
            if(!sequence_index || sequence_index==2)landing();
            if(sequence_index==2){
                velocity_x=static_cast<float>(velocity_x+2.0);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(!marisa_on_surface(this)){
                if(sequence_time%5==0)dash_dust(true);
                // 4B256B narrows velocity before the QWORD prediction at 4B257F.
                velocity_y=static_cast<float>(velocity_y-0.5);
                double predicted=static_cast<double>(velocity_y)+position_y;
                if(marisa_surface(this)>=predicted && velocity_y<0.0f){
                    velocity_y=0.0f;
                    position_y=marisa_surface(this);
                    select_sequence(2);
                    return;
                }
            }
            if(advance()){
                set_action_and_finalize(700);
                return;
            }
            if(entry(1)){
                velocity_x=-14.0f;
                velocity_y=4.0f;
                dash_effects(true,80.0,false);
            }
            return;
        case 710:
            landing();
            if(advance())set_action_and_finalize(700);
            if(!sequence_index && !frame_timer && frame_index==5)aimed900(94,102.0);
            if(sequence_index==1 && sequence_time>60)next_sequence_block();
            return;
        case 711:
            if(!sequence_index)landing();
            else{
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())){
                    zero_motion();
                    position_y=marisa_surface(this);
                    set_action_and_finalize(709);
                    return;
                }
            }
            if(advance())set_action_and_finalize(700);
            if(entry(1)){
                velocity_y=14.0f;
                velocity_x=static_cast<float>(static_cast<double>(static_cast<float>(marisa_random(10)))-5.0);
                acceleration_y=0.3f;
            }
            if(sequence_index==1 && !frame_timer && frame_index==7){
                aimed900(72,88.0);
                velocity_x=-10.0f;
                velocity_y=5.0f;
                acceleration_y=0.3f;
            }
            if(sequence_index==2 && sequence_time>20)next_sequence_block();
            return;
        case 720:
            if(!sequence_index && frame_index>=3)velocity_y-=acceleration_y;
            if(sequence_index==1){
                velocity_y=static_cast<float>(velocity_y*static_cast<double>(0.9f));
                velocity_x=static_cast<float>(static_cast<double>(0.9f)*velocity_x);
                if(sequence_time>=72){
                    select_sequence(4);
                    velocity_x=0.0f;
                    velocity_y=0.0f;
                    return;
                }
            }
            if(entry(2)){
                if(position_x<640.0f)work_float_4=static_cast<float>(static_cast<double>(static_cast<float>(marisa_random(360)))+700.0);
                else work_float_4=static_cast<float>(580.0-static_cast<double>(static_cast<float>(marisa_random(360))));
                work_float_3=static_cast<float>(static_cast<double>(static_cast<float>(marisa_random(260)))+60.0);
                if(position_x>work_float_4)facing=-1;
                else facing=1;
            }
            if(sequence_index==3){
                work_short_3=0;
                work_short_4=0;
                velocity_x=static_cast<float>((work_float_4-position_x)*static_cast<double>(0.05f)*signed_facing());
                velocity_y=static_cast<float>((work_float_3-position_y)*static_cast<double>(0.05f));
                double dy=marisa_square(work_float_3-position_y);
                if(marisa_square(work_float_4-position_x)+dy<=900.0){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==4){
                work_short_3=0;
                work_short_4=0;
            }
            if(sequence_index==5 && sequence_time>=20){
                work_short_4=1;
                if(sequence_time%5==0)work_short_3=static_cast<short>(static_cast<short>(marisa_random(6))+1);
            }
            if(sequence_index==6 && sequence_time>=20)work_short_4=1;
            if(sequence_index==7 && sequence_time>=60)work_short_4=1;
            if(advance())set_action_and_finalize(700);
            if(!sequence_index && !frame_timer && frame_index==3){
                velocity_x=3.0f;
                velocity_y=14.0f;
                acceleration_y=0.3f;
            }
            if(entry(1)){
                float p[3];
                switch(g_battle_difficulty){
                case 3:
                    {
                        for(float n=0.0f;n<6.0f;n=static_cast<float>(n+1.0)){
                            p[0]=static_cast<float>(60.0*n);
                            p[1]=0.0f;
                            p[2]=n;
                            spawn_offset(901,0,100.0,p,3);
                        }
                    }
                    break;
                case 2:
                    {
                        for(float n=0.0f;n<5.0f;n=static_cast<float>(n+1.0)){
                            p[0]=static_cast<float>(72.0*n);
                            p[1]=0.0f;
                            p[2]=n;
                            spawn_offset(901,0,100.0,p,3);
                        }
                    }
                    break;
                case 1:
                    {
                        for(float n=0.0f;n<4.0f;n=static_cast<float>(n+1.0)){
                            p[0]=static_cast<float>(90.0*n);
                            p[1]=0.0f;
                            p[2]=n;
                            spawn_offset(901,0,100.0,p,3);
                        }
                    }
                    break;
                case 0:
                    {
                        for(float n=0.0f;n<3.0f;n=static_cast<float>(n+1.0)){
                            p[0]=static_cast<float>(120.0*n);
                            p[1]=0.0f;
                            p[2]=n;
                            spawn_offset(901,0,100.0,p,3);
                        }
                    }
                    break;
                }
                work_float_0=0.0f;
                work_float_1=0.0f;
                work_float_2=3.0f;
                work_short_0=0;
                work_short_1=0;
            }
            return;
        case 730:
            landing();
            if(sequence_index==1 && sequence_time>=30){
                next_sequence_block();
                return;
            }
            if(advance())set_action_and_finalize(731);
            if(!sequence_index && !frame_timer && frame_index==5){
                float p[3]={
                    0.0f,0.0f,11.0f
                };
                spawn_offset(920,100,105.0,p,3);
                dispatch_character_wave_handle(10);
                ++work_short_1;
            }
            return;
        case 731:
            {
                landing();
                if(sequence_index==1){
                    switch(g_battle_difficulty){
                    case 3:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>8.0f)work_float_0=8.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case 2:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>7.0)work_float_0=7.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case 1:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>6.0f)work_float_0=6.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case 0:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>4.0f)work_float_0=4.0f;
                        if(sequence_time>=60){
                            next_sequence_block();
                            return;
                        }
                        break;
                    }
                }
                else{
                    work_float_0=static_cast<float>(work_float_0-0.5);
                    if(work_float_0<0.0f)work_float_0=0.0f;
                }
                if(sequence_index==2 && sequence_time>=60){
                    next_sequence_block();
                    return;
                }
                corner_pushback=-work_float_0;
                if((peer()->position_x>position_x && peer()->facing==1) || (peer()->position_x<position_x && peer()->facing==-1))corner_pushback=work_float_0;
                if(advance())set_action_and_finalize(700);
                if(entry(1))spawn_offset(990,-80,130.0,0,0);
            }
            return;
        case 732:
            landing();
            if(sequence_index==1 && sequence_time>=30){
                next_sequence_block();
                return;
            }
            if(advance())set_action_and_finalize(733);
            if(!sequence_index && !frame_timer && frame_index==5){
                float p[3]={
                    -35.0f,0.0f,11.0f
                };
                spawn_offset(920,90,130.0,p,3);
                dispatch_character_wave_handle(10);
                ++work_short_1;
            }
            return;
        case 733:
            {
                landing();
                if(sequence_index==1){
                    switch(g_battle_difficulty){
                    case 3:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>8.0f)work_float_0=8.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case 2:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>7.0)work_float_0=7.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case 1:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>6.0f)work_float_0=6.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case 0:
                        work_float_0=static_cast<float>(work_float_0+0.5);
                        if(work_float_0>4.0f)work_float_0=4.0f;
                        if(sequence_time>=60){
                            next_sequence_block();
                            return;
                        }
                        break;
                    }
                }
                else{
                    work_float_0=static_cast<float>(work_float_0-0.5);
                    if(work_float_0<0.0f)work_float_0=0.0f;
                }
                if(sequence_index==2 && sequence_time>=60){
                    next_sequence_block();
                    return;
                }
                corner_pushback=-work_float_0;
                if((peer()->position_x>position_x && peer()->facing==1) || (peer()->position_x<position_x && peer()->facing==-1))corner_pushback=work_float_0;
                if(advance())set_action_and_finalize(700);
                if(entry(1))spawn_offset(990,-80,130.0,0,0);
            }
            return;
        case 770:
            if(advance())set_action_and_finalize(700);
            if(!sequence_index && !frame_timer && frame_index==5){
                byte_655=1;
                finalize(-1);
                texture(5,-1);
                copy_health();
                control_step=0;
                control_phase=1;
                control_word_1=0;
                control_delay=0;
                control_word_0=0;
                event(23);
            }
            return;
        case 795:
            if(!sequence_index){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.3f));
                if(static_cast<unsigned char>(crossed())){
                    select_sequence(1);
                    position_y=marisa_surface(this);
                    zero_motion();
                    return;
                }
            }
            if(advance())set_action_and_finalize(700);
            return;
        case 797:
            {
                if(!sequence_index){
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())){
                        next_sequence_block();
                        position_y=marisa_surface(this);
                        velocity_y=0.0f;
                        return;
                    }
                }
                if(sequence_index==1){
                    velocity_x=static_cast<float>(velocity_x-0.75);
                    if(velocity_x<=0.0f){
                        velocity_x=0.0f;
                        ++work_short_0;
                        if(work_short_0>=2){
                            next_sequence_block();
                            velocity_x=-5.0f;
                            velocity_y=5.0f;
                        }
                    }
                }
                if(sequence_index==2 || sequence_index==3){
                    velocity_y=static_cast<float>(velocity_y-0.25);
                    if(static_cast<unsigned char>(crossed())){
                        zero_motion();
                        position_y=marisa_surface(this);
                        select_sequence(4);
                        event(30);
                        position_x=(480.0f);
                        return;
                    }
                }
                if(advance())set_action_and_finalize((0));
            }
            return;
        case 798:
            {
                if(!sequence_index){
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())){
                        next_sequence_block();
                        position_y=marisa_surface(this);
                        velocity_y=0.0f;
                        return;
                    }
                }
                if(sequence_index==1){
                    velocity_x=static_cast<float>(velocity_x-0.75);
                    if(velocity_x<=0.0f){
                        velocity_x=0.0f;
                        ++work_short_0;
                        if(work_short_0>=2){
                            next_sequence_block();
                            velocity_x=-5.0f;
                            velocity_y=5.0f;
                        }
                    }
                }
                if(sequence_index==2 || sequence_index==3){
                    velocity_y=static_cast<float>(velocity_y-0.25);
                    if(static_cast<unsigned char>(crossed())){
                        zero_motion();
                        position_y=marisa_surface(this);
                        select_sequence(4);
                        event(30);
                        position_x=(800.0f);
                        return;
                    }
                }
                if(advance())set_action_and_finalize((700));
            }
            return;
        default:common_update();
            return;
        }
        advance();
    }
}
