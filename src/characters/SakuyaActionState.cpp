#include <stddef.h>
namespace th105 {
    class SakuyaActionStateView;
    bool __fastcall sakuya_state_13c_in_32_95(SakuyaActionStateView *);
    float __fastcall sakuya_surface(SakuyaActionStateView *);
    int __fastcall sakuya_on_surface(SakuyaActionStateView *);
    float __cdecl sakuya_absolute(float);
    float __cdecl sakuya_sine(float);
    float __cdecl sakuya_cosine(float);
    float __cdecl sakuya_atan(float,float);
    unsigned __cdecl sakuya_random_u32();
    int __cdecl sakuya_random(int);
    class SakuyaActionScratch {
        public:
        void reset();
        void set_oriented_components(float,float);
    };
    // Target-observed members for this root; opponent uses the same partial view.
    class SakuyaActionStateView {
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
        __forceinline void idle_motion() {
            if(!landing_slide)zero_motion();
            else {
                if(velocity_x>0.0) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0) {
                        zero_motion();
                        landing_slide=0;
                    }
                }
                if(velocity_x<0.0) {
                    velocity_x+=0.5;
                    if(velocity_x>0.0) {
                        zero_motion();
                        landing_slide=0;
                    }
                }
            }
        }
        void dispatch_action_state_vslot28();
        unsigned char landing();
        unsigned char advance();
        int crossed();
        void zero_motion();
        void effect(int,float,float,unsigned char,int);
        int spawn(int,float,float,signed char,int,const void *,int);
        signed char x_boundary();
        void layout(float);
        void event(unsigned);
        void copy_action_word();
        void finalize(int);
        void sequence_window(signed char,int,int);
        void texture(signed char,short);
        void counter(short,int);
        void secondary_cycle();
        int charge_card_gauge(int);
        void flip();
        unsigned char directional(int);
        void common_update();
        signed char shared_first(signed char,float);
        signed char shared_second(signed char,float);
        unsigned char pad_004[0xe8];
        float position_x;
        float position_y;
        float velocity_x;
        float velocity_y;
        unsigned char pad_0fc[0x4];
        float acceleration_y;
        signed char facing;
        unsigned char pad_105[0xf];
        int color_mode;
        unsigned char pad_118[0x14];
        float rotation_z;
        unsigned char pad_130[0xc];
        short current_action;
        short sequence_index;
        short frame_index;
        short frame_timer;
        int sequence_time;
        unsigned char pad_148[0x28];
        SakuyaActionStateView * opponent;
        short health;
        unsigned char pad_176[0x6];
        unsigned char skill_index;
        unsigned char pad_17d[0x3];
        int collision_result;
        signed char remaining_hits;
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
        unsigned char pad_4bc[0x149];
        signed char skill_level_1;
        signed char skill_level_2;
        signed char skill_level_3;
        unsigned char pad_608[0x2];
        signed char skill_level_6;
        unsigned char pad_60b[0x4a];
        unsigned char byte_655;
        unsigned char pad_656[0x5e];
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
        unsigned char pad_748[0x8];
        unsigned char work_flag_0;
        unsigned char work_flag_1;
        unsigned char pad_752[0x12];
        short control_word_0;
        short control_word_1;
        short control_delay;
        short control_phase;
        short control_step;
        unsigned char pad_76e[0x12];
        float policy_x;
        float policy_y;
        float policy_scale;
        unsigned char pad_78c[0x14];
        short default_center_x;
        short default_center_y;
        short word_7a4;
        short word_7a6;
    };
    extern int g_battle_difficulty;
    typedef char check_x_ec[offsetof(SakuyaActionStateView,position_x)==0xec?1:-1];
    typedef char check_y_f0[offsetof(SakuyaActionStateView,position_y)==0xf0?1:-1];
    typedef char check_velocity_x_f4[offsetof(SakuyaActionStateView,velocity_x)==0xf4?1:-1];
    typedef char check_velocity_y_f8[offsetof(SakuyaActionStateView,velocity_y)==0xf8?1:-1];
    typedef char check_acceleration_y_100[offsetof(SakuyaActionStateView,acceleration_y)==0x100?1:-1];
    typedef char check_facing_104[offsetof(SakuyaActionStateView,facing)==0x104?1:-1];
    typedef char check_field_114[offsetof(SakuyaActionStateView,color_mode)==0x114?1:-1];
    typedef char check_field_12c[offsetof(SakuyaActionStateView,rotation_z)==0x12c?1:-1];
    typedef char check_action_id_13c[offsetof(SakuyaActionStateView,current_action)==0x13c?1:-1];
    typedef char check_sequence_index_13e[offsetof(SakuyaActionStateView,sequence_index)==0x13e?1:-1];
    typedef char check_frame_index_140[offsetof(SakuyaActionStateView,frame_index)==0x140?1:-1];
    typedef char check_frame_timer_142[offsetof(SakuyaActionStateView,frame_timer)==0x142?1:-1];
    typedef char check_time_counter_144[offsetof(SakuyaActionStateView,sequence_time)==0x144?1:-1];
    typedef char check_related_170[offsetof(SakuyaActionStateView,opponent)==0x170?1:-1];
    typedef char check_word_174[offsetof(SakuyaActionStateView,health)==0x174?1:-1];
    typedef char check_byte_17c[offsetof(SakuyaActionStateView,skill_index)==0x17c?1:-1];
    typedef char check_field_180[offsetof(SakuyaActionStateView,collision_result)==0x180?1:-1];
    typedef char check_byte_184[offsetof(SakuyaActionStateView,remaining_hits)==0x184?1:-1];
    typedef char check_word_186[offsetof(SakuyaActionStateView,hit_stop)==0x186?1:-1];
    typedef char check_byte_47e[offsetof(SakuyaActionStateView,landing_slide)==0x47e?1:-1];
    typedef char check_byte_47f[offsetof(SakuyaActionStateView,byte_47f)==0x47f?1:-1];
    typedef char check_word_482[offsetof(SakuyaActionStateView,spirit)==0x482?1:-1];
    typedef char check_word_48a[offsetof(SakuyaActionStateView,pending_time_stop)==0x48a?1:-1];
    typedef char check_word_48c[offsetof(SakuyaActionStateView,time_stop)==0x48c?1:-1];
    typedef char check_word_4a8[offsetof(SakuyaActionStateView,melee_invulnerable_time)==0x4a8?1:-1];
    typedef char check_word_4ac[offsetof(SakuyaActionStateView,bullet_invulnerable_time)==0x4ac?1:-1];
    typedef char check_word_4ae[offsetof(SakuyaActionStateView,graze_time)==0x4ae?1:-1];
    typedef char check_field_4b8[offsetof(SakuyaActionStateView,weather)==0x4b8?1:-1];
    typedef char check_byte_605[offsetof(SakuyaActionStateView,skill_level_1)==0x605?1:-1];
    typedef char check_byte_606[offsetof(SakuyaActionStateView,skill_level_2)==0x606?1:-1];
    typedef char check_byte_607[offsetof(SakuyaActionStateView,skill_level_3)==0x607?1:-1];
    typedef char check_byte_60a[offsetof(SakuyaActionStateView,skill_level_6)==0x60a?1:-1];
    typedef char check_byte_655[offsetof(SakuyaActionStateView,byte_655)==0x655?1:-1];
    typedef char check_field_6b4[offsetof(SakuyaActionStateView,input_horizontal)==0x6b4?1:-1];
    typedef char check_field_6b8[offsetof(SakuyaActionStateView,input_vertical)==0x6b8?1:-1];
    typedef char check_field_6bc[offsetof(SakuyaActionStateView,input_a)==0x6bc?1:-1];
    typedef char check_field_6c0[offsetof(SakuyaActionStateView,input_b)==0x6c0?1:-1];
    typedef char check_field_6c4[offsetof(SakuyaActionStateView,input_c)==0x6c4?1:-1];
    typedef char check_field_6c8[offsetof(SakuyaActionStateView,input_d)==0x6c8?1:-1];
    typedef char check_byte_72c[offsetof(SakuyaActionStateView,fighter_category)==0x72c?1:-1];
    typedef char check_word_730[offsetof(SakuyaActionStateView,work_short_0)==0x730?1:-1];
    typedef char check_word_732[offsetof(SakuyaActionStateView,work_short_1)==0x732?1:-1];
    typedef char check_word_734[offsetof(SakuyaActionStateView,work_short_2)==0x734?1:-1];
    typedef char check_word_736[offsetof(SakuyaActionStateView,work_short_3)==0x736?1:-1];
    typedef char check_word_738[offsetof(SakuyaActionStateView,work_short_4)==0x738?1:-1];
    typedef char check_field_73c[offsetof(SakuyaActionStateView,work_float_0)==0x73c?1:-1];
    typedef char check_field_740[offsetof(SakuyaActionStateView,work_float_1)==0x740?1:-1];
    typedef char check_field_744[offsetof(SakuyaActionStateView,work_float_2)==0x744?1:-1];
    typedef char check_byte_750[offsetof(SakuyaActionStateView,work_flag_0)==0x750?1:-1];
    typedef char check_byte_751[offsetof(SakuyaActionStateView,work_flag_1)==0x751?1:-1];
    typedef char check_word_764[offsetof(SakuyaActionStateView,control_word_0)==0x764?1:-1];
    typedef char check_word_766[offsetof(SakuyaActionStateView,control_word_1)==0x766?1:-1];
    typedef char check_word_768[offsetof(SakuyaActionStateView,control_delay)==0x768?1:-1];
    typedef char check_word_76a[offsetof(SakuyaActionStateView,control_phase)==0x76a?1:-1];
    typedef char check_word_76c[offsetof(SakuyaActionStateView,control_step)==0x76c?1:-1];
    typedef char check_field_780[offsetof(SakuyaActionStateView,policy_x)==0x780?1:-1];
    typedef char check_field_784[offsetof(SakuyaActionStateView,policy_y)==0x784?1:-1];
    typedef char check_field_788[offsetof(SakuyaActionStateView,policy_scale)==0x788?1:-1];
    typedef char check_word_7a0[offsetof(SakuyaActionStateView,default_center_x)==0x7a0?1:-1];
    typedef char check_word_7a2[offsetof(SakuyaActionStateView,default_center_y)==0x7a2?1:-1];
    typedef char check_word_7a4[offsetof(SakuyaActionStateView,word_7a4)==0x7a4?1:-1];
    typedef char check_word_7a6[offsetof(SakuyaActionStateView,word_7a6)==0x7a6?1:-1];
}
namespace th105 {
#define URAND(n) static_cast<float>(static_cast<unsigned>(sakuya_random(n)))
#define KNIFE(p,r,yoff,xoff) do {if((xoff)==0.0)spawn(800,sakuya_cosine(-(p)[0])*(r)*facing+position_x,sakuya_sine(-(p)[0])*(r)+position_y+(yoff),static_cast<unsigned char>(facing),1,p,3);else spawn(800,(sakuya_cosine(-(p)[0])*(r)+(xoff))*facing+position_x,sakuya_sine(-(p)[0])*(r)+position_y+(yoff),static_cast<unsigned char>(facing),1,p,3);}while(0)
#define AIM_KNIVES() do {float dx=(opponent->position_x-position_x)*facing;work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);if(work_float_2<-10.0)work_float_2=-10.0;if(work_float_2>10.0)work_float_2=10.0;work_short_0=1;counter(200,45);}while(0)
#define AIM_KNIVES_TAIL() do {float dx=(opponent->position_x-position_x)*facing;work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);if(work_float_2<-10.0)work_float_2=-10.0;if(work_float_2>10.0)work_float_2=10.0;{work_short_0=1;counter(200,45);return;}}while(0)
#define AIM_KNIVES_HIGH() do {float dx=(opponent->position_x-position_x)*facing;work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);if(work_float_2<40.0)work_float_2=40.0;if(work_float_2>60.0)work_float_2=60.0;work_short_0=1;counter(200,45);}while(0)
#define AIM_KNIVES_HIGH_TAIL() do {float dx=(opponent->position_x-position_x)*facing;work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);if(work_float_2<40.0)work_float_2=40.0;if(work_float_2>60.0)work_float_2=60.0;{work_short_0=1;counter(200,45);return;}}while(0)
#define SPELL_FLASH(x,y,cost) do {pending_time_stop=40;word_7a4=0;word_7a6=0;event(23);effect(115,x,y,static_cast<unsigned char>(facing),1);sequence_window(0,cost,60);secondary_cycle();}while(0)
#define MOTION reinterpret_cast<SakuyaActionScratch *>(reinterpret_cast<unsigned char *>(this)+4)
#define ENTRY(n) (sequence_time==0&&frame_timer==0&&frame_index==0&&sequence_index==(n))
#define FRAME(n,f) (sequence_index==(n)&&frame_timer==0&&frame_index==(f))
#define ADVANCE_TO(n) do {if(advance())set_action_and_finalize(n);}while(0)
#define SMOKE(dir) do {effect(124,position_x+50.0-static_cast<float>(sakuya_random_u32()%100u),static_cast<float>(sakuya_random_u32()%200u)+position_y,dir,1);}while(0)
#define FALL_LAND() do {velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=sakuya_surface(this);zero_motion();return;}}while(0)
    void SakuyaActionStateView::dispatch_action_state_vslot28() {
        // Out-of-range difficulty retains the target's uninitialized stack read.
        int threshold;
        default_center_x=0;
        default_center_y=94;
        if(current_action>149&&current_action<159&&!work_flag_1) {
            work_flag_1=1;
            if(current_action>149&&current_action<154)spawn(998,57*facing+position_x,position_y+94.0,static_cast<unsigned char>(facing),1,0,0);
            if(current_action>153&&current_action<158)spawn(998,57*facing+position_x,position_y+60.0,static_cast<unsigned char>(facing),1,0,0);
            if(current_action==158)spawn(998,57*facing+position_x,position_y+100.0,static_cast<unsigned char>(facing),1,0,0);
        }
        if(word_7a6>0) {
            if(opponent->health<=0||health<=0||sakuya_state_13c_in_32_95(this))word_7a6=0;
            if(current_action>=600&&current_action<=689&&(current_action!=601||sequence_index<4))word_7a6=0;
            if(!(word_7a6%2))pending_time_stop=1;
            --word_7a6;
        }
        if(word_7a4>0) {
            if(opponent->health<=0||health<=0) {
                word_7a4=0;
                opponent->color_mode=0;
            }
            if(current_action>=600&&current_action<=689&&(current_action!=604||sequence_index<4)) {
                word_7a4=0;
                opponent->color_mode=0;
            }
            melee_invulnerable_time=2;
            bullet_invulnerable_time=2;
            pending_time_stop=2;
            opponent->color_mode=1;
            --word_7a4;
            if(word_7a4<=0)opponent->color_mode=0;
        }
        if(hit_stop||opponent->time_stop)return;
        switch(current_action) {
            case 0:
            {
                landing();
                if(velocity_x==0.0)landing_slide=0;
                idle_motion();
                break;
            }
            case 1:
            {
                landing();
                idle_motion();
                if(advance()&&!frame_index)set_action_and_finalize(2);
                return;
            }
            case 2:
            {
                landing();
                idle_motion();
                break;
            }
            case 3:
            {
                landing();
                idle_motion();
                if(advance()&&!frame_index)set_action_and_finalize(0);
                return;
            }
            case 4:
            {
                landing();
                velocity_x=6.0;
                break;
            }
            case 5:
            {
                landing();
                velocity_x=-6.0;
                break;
            }
            case 6:
            {
                if(!sequence_index) {
                    landing();
                    if(!sequence_index&&!landing_slide)zero_motion();
                }
                if(sequence_index>0) {
                    FALL_LAND();
                }
                advance();
                if(!ENTRY(1))return;
                velocity_x=0.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                landing_slide=0;
                return;
            }
            case 7:
            {
                if(!sequence_index) {
                    landing();
                    if(!sequence_index&&!landing_slide)zero_motion();
                }
                if(sequence_index>0) {
                    FALL_LAND();
                }
                advance();
                if(!ENTRY(1))return;
                velocity_x=5.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                landing_slide=0;
                return;
            }
            case 8:
            {
                if(!sequence_index) {
                    landing();
                    if(!sequence_index&&!landing_slide)zero_motion();
                }
                if(sequence_index>0) {
                    FALL_LAND();
                }
                advance();
                if(!ENTRY(1))return;
                velocity_x=-5.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                landing_slide=0;
                return;
            }
            case 9:
            {
                if(acceleration_y==0.0)acceleration_y=0.6f;
                FALL_LAND();
                break;
            }
            case 10:
            {
                landing();
                zero_motion();
                if(advance()) {
                    if(input_vertical==0)set_action_and_finalize(0);
                    else set_action_and_finalize(2);
                }
                return;
            }
            case 197:
            {
                if((!sequence_index&&frame_index<=3)||sequence_index==2)landing();
                if(sequence_index<2) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(2);
                        return;
                    }
                }
                if(advance()) {
                    if(fighter_category==2) {
                        set_action_and_finalize(700);
                        melee_invulnerable_time=3;
                        bullet_invulnerable_time=3;
                        return;
                    }
                    set_action_and_finalize(0);
                    if(input_vertical>0)set_action_and_finalize(1);
                }
                if((sequence_index==2&&frame_index==1&&frame_timer==0)) {
                    if(position_x>opponent->position_x)facing=-1;
                    if(position_x<opponent->position_x)facing=1;
                }
                if((sequence_index==0&&frame_index==4&&frame_timer==0)) {
                    velocity_y=8.0;
                    velocity_x=12.5;
                    acceleration_y=0.7f;
                }
                return;
            }
            case 198:
            {
                if((!sequence_index&&frame_index<=3)||sequence_index==2)landing();
                if(sequence_index<2) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(2);
                        return;
                    }
                }
                if(advance()) {
                    if(fighter_category==2) {
                        set_action_and_finalize(700);
                        melee_invulnerable_time=3;
                        bullet_invulnerable_time=3;
                        return;
                    }
                    set_action_and_finalize(0);
                    if(input_vertical>0)set_action_and_finalize(1);
                }
                if((sequence_index==2&&frame_index==3&&frame_timer==0)) {
                    if(position_x>opponent->position_x)facing=-1;
                    if(position_x<opponent->position_x)facing=1;
                }
                if((sequence_index==0&&frame_index==4&&frame_timer==0)) {
                    velocity_y=8.0;
                    velocity_x=-12.5;
                    acceleration_y=0.7f;
                }
                return;
            }
            case 199:
            {
                landing();
                if(advance()) {
                    if(fighter_category==2) {
                        set_action_and_finalize(700);
                        melee_invulnerable_time=3;
                        bullet_invulnerable_time=3;
                        return;
                    }
                    set_action_and_finalize(0);
                    if(input_vertical>0)set_action_and_finalize(1);
                }
                if((sequence_index==0&&frame_index==9&&frame_timer==0)) {
                    if(position_x>opponent->position_x)facing=-1;
                    if(position_x<opponent->position_x)facing=1;
                }
                return;
            }
            case 200:
            {
                landing();
                landing_slide=1;
                if(velocity_x>11.0) {
                    velocity_x-=0.75;
                    if(velocity_x<11.0)velocity_x=11.0;
                }
                advance();
                if(sequence_index==1) {
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(facing));
                    }
                    if(input_vertical<0) {
                        if(input_horizontal*facing>0)set_action_and_finalize(212);
                        else set_action_and_finalize(211);
                        return;
                    }
                    ++work_short_0;
                    if((input_horizontal*facing<=0&&work_short_0>5)||work_short_0>45) {
                        set_action_and_finalize(204);
                        return;
                    }
                }
                if((sequence_index==0&&frame_index==3&&frame_timer==0)) {
                    velocity_x=15.0;
                    effect(125,80*facing+position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    effect(126,position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    event(31);
                }
                return;
            }
            case 201:
            {
                if(!sequence_index||sequence_index==3)landing();
                if(sequence_index==3) {
                    velocity_x+=2.0;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=0.0;
                if(!static_cast<unsigned char>(sakuya_on_surface(this))) {
                    velocity_x+=10.0;
                    if(velocity_x>-10.0)velocity_x=-10.0;
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                    }
                }
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        velocity_y=0.0;
                        acceleration_y=0.0;
                        position_y=sakuya_surface(this);
                        select_sequence(3);
                        return;
                    }
                }
                if(advance()) {
                    set_action_and_finalize(0);
                    velocity_x=0.0;
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=-50.0;
                if(ENTRY(1)) {
                    velocity_y=4.0;
                    acceleration_y=0.6f;
                    velocity_x=-30.0;
                    effect(125,position_x,position_y+80.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                    effect(126,position_x,position_y+80.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                    event(31);
                }
                return;
            }
            case 202:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())) {
                    zero_motion();
                    position_y=sakuya_surface(this);
                    set_action_and_finalize(10);
                    return;
                }
                if((sequence_index==1||sequence_index==2)&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(facing));
                }
                advance();
                if((sequence_index==0&&frame_timer==0&&frame_index==2)) {
                    work_short_0=0;
                    velocity_x=11.0;
                    velocity_y=5.0;
                    acceleration_y=0.6f;
                    effect(125,80*facing+position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    effect(126,position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    event(31);
                }
                if(ENTRY(2))flip();
                return;
            }
            case 203:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())) {
                    zero_motion();
                    position_y=sakuya_surface(this);
                    set_action_and_finalize(10);
                    return;
                }
                if(sequence_index<3&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                }
                advance();
                if(!sequence_time) {
                    if(ENTRY(1)) {
                        velocity_x=-11.0;
                        velocity_y=5.0;
                        acceleration_y=0.6f;
                        effect(125,position_x,position_y+120.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                        effect(126,position_x,position_y+120.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                        event(31);
                    }
                    if(ENTRY(2))flip();
                }
                return;
            }
            case 204:
            {
                landing();
                velocity_x-=0.5;
                if(velocity_x<0.0) {
                    velocity_x=0.0;
                    landing_slide=0;
                }
                if(advance()) {
                    set_action_and_finalize(0);
                    landing_slide=0;
                }
                return;
            }
            case 208:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(static_cast<unsigned char>(sakuya_on_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance();
                if(!ENTRY(1))return;
                velocity_x=0.0;
                velocity_y=20.0;
                acceleration_y=0.7f;
                landing_slide=0;
                effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case 209:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(static_cast<unsigned char>(sakuya_on_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance();
                if(!ENTRY(1))return;
                velocity_x=10.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                landing_slide=0;
                effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case 211:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(static_cast<unsigned char>(sakuya_on_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance();
                if(!ENTRY(1))return;
                velocity_x=2.5;
                velocity_y=20.0;
                acceleration_y=0.7f;
                landing_slide=0;
                effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case 212:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(static_cast<unsigned char>(sakuya_on_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance();
                if(!ENTRY(1))return;
                velocity_x=10.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                landing_slide=0;
                effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case 214:
            {
                if (advance()) {
                    set_action_and_finalize(9);
                    return;
                }
                if(ENTRY(1))event(31);
                if(ENTRY(6)) {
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
                        if (weather == 0) work_float_1 = static_cast<float>(work_float_1 + 1.0);
                        else work_float_1 = static_cast<float>(work_float_1 + 0.5);
                    }
                    if (work_short_2 < 0) {
                        if (weather == 0) work_float_1 = static_cast<float>(work_float_1 - 1.0);
                        else work_float_1 = static_cast<float>(work_float_1 - 0.5);
                    }
                    velocity_x = sakuya_cosine(work_float_1) * work_float_0;
                    velocity_y = sakuya_sine(work_float_1) * work_float_0;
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
                        effect(125,                         sakuya_cosine(work_float_1) * 100.0 * facing + position_x,                         sakuya_sine(work_float_1) * 100.0 + position_y + 100.0,                         facing, 1);
                    }
                    if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                        if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                            MOTION->reset();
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
                    position_y = sakuya_surface(this);
                    acceleration_y = 0.0f;
                    velocity_y = 0.0f;
                    if (sequence_index < 5) {
                        MOTION->reset();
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
            {
                landing();
                if(velocity_x>0.0) {
                    velocity_x-=0.75;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                if(velocity_x<0.0) {
                    velocity_x+=0.75;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                ADVANCE_TO(0);
                return;
            }
            case 220:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(static_cast<unsigned char>(sakuya_on_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance();
                if(ENTRY(1)) {
                    velocity_x=0.0;
                    velocity_y=20.0;
                    acceleration_y=0.7f;
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
                return;
            }
            case 221:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(static_cast<unsigned char>(sakuya_on_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance();
                if(!ENTRY(1))return;
                velocity_x=10.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                landing_slide=0;
                effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case 210:
            case 222:
            {
                if(!sequence_index)landing();
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(static_cast<unsigned char>(sakuya_on_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance();
                if(ENTRY(1)) {
                    velocity_x=-10.0;
                    velocity_y=15.0;
                    acceleration_y=0.7f;
                    landing_slide=0;
                    effect(63,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
                return;
            }
            case 223:
            {
                landing();
                landing_slide=1;
                advance();
                if(sequence_index==1) {
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(facing));
                    }
                    ++work_short_0;
                    if((input_horizontal*facing<=0&&work_short_0>13)||work_short_0>45) {
                        set_action_and_finalize(204);
                        return;
                    }
                }
                if((sequence_index==0&&frame_index==3&&frame_timer==0)) {
                    velocity_x=7.5;
                    effect(125,80*facing+position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    effect(126,position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    event(31);
                }
                return;
            }
            case 224:
            {
                if(!sequence_index||sequence_index==3)landing();
                if(sequence_index==3) {
                    velocity_x+=2.0;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=0.0;
                if(!static_cast<unsigned char>(sakuya_on_surface(this))) {
                    velocity_x+=10.0;
                    if(velocity_x>-10.0)velocity_x=-10.0;
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                    }
                }
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        velocity_y=0.0;
                        acceleration_y=0.0;
                        position_y=sakuya_surface(this);
                        select_sequence(3);
                        return;
                    }
                }
                if(advance()) {
                    set_action_and_finalize(0);
                    velocity_x=0.0;
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=-50.0;
                if(ENTRY(1)) {
                    velocity_y=4.0;
                    acceleration_y=0.6f;
                    velocity_x=-30.0;
                    effect(125,position_x,position_y+80.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                    effect(126,position_x,position_y+80.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                    event(31);
                }
                return;
            }
            case 225:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())) {
                    zero_motion();
                    position_y=sakuya_surface(this);
                    set_action_and_finalize(10);
                    return;
                }
                if(sequence_index<3&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                }
                if(advance())set_action_and_finalize(9);
                if(!sequence_time) {
                    if(ENTRY(1)) {
                        velocity_x=-11.0;
                        velocity_y=5.0;
                        acceleration_y=0.6f;
                        effect(125,position_x,position_y+120.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                        effect(126,position_x,position_y+120.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                        event(31);
                    }
                    if(ENTRY(2))flip();
                }
                return;
            }
            case 226:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())) {
                    zero_motion();
                    position_y=sakuya_surface(this);
                    set_action_and_finalize(10);
                    return;
                }
                if((sequence_index==1||sequence_index==2)&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(facing));
                }
                if(advance())set_action_and_finalize(9);
                if((sequence_index==0&&frame_timer==0&&frame_index==2)) {
                    work_short_0=0;
                    velocity_x=11.0;
                    velocity_y=5.0;
                    acceleration_y=0.6f;
                    effect(125,80*facing+position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    effect(126,position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    event(31);
                }
                if(ENTRY(2))flip();
                return;
            }
            case 300:
            {
                landing();
                if(directional(0))return;
                if(landing_slide) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0) {
                        velocity_x=0.0;
                        landing_slide=0;
                    }
                }
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==3) {
                    event(27);
                    landing_slide=0;
                }
                return;
            }
            case 302:
            {
                if(directional(1))return;
                if(!sequence_index||sequence_index==2||sequence_index==4)landing();
                if(sequence_index==1) {
                    velocity_y-=acceleration_y;
                    if(sequence_time>=25)landing();
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    velocity_x-=0.75;
                    if(velocity_x<3.0)velocity_x=3.0;
                    if(sequence_time>=24) {
                        velocity_x=5.0;
                        velocity_y=-25.0;
                    }
                }
                if(sequence_index<2) {
                    if(static_cast<unsigned char>(crossed())) {
                        event(29);
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(2);
                        return;
                    }
                }
                else if(sequence_index==3&&static_cast<unsigned char>(crossed())) {
                    event(29);
                    position_y=sakuya_surface(this);
                    zero_motion();
                    select_sequence(4);
                    event(22);
                    layout(2.0f);
                    effect(58,135*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                    return;
                }
                if(!input_a)work_flag_0=0;
                ADVANCE_TO(0);
                if(sequence_time)return;
                if(!frame_timer&&!frame_index&&sequence_index==3)set_action_and_finalize(0);
                if(ENTRY(1)) {
                    velocity_x=15.0;
                    velocity_y=4.0;
                    acceleration_y=0.85f;
                }
                return;
            }
            case 303:
            {
                landing();
                if(directional(0))return;
                if(static_cast<signed char>(landing_slide)>0) {
                    velocity_x-=static_cast<double>(0.6f);
                    if(velocity_x<0.0) {
                        velocity_x=0.0;
                        landing_slide=0;
                    }
                }
                ADVANCE_TO(2);
                if(!frame_timer&&frame_index==4)event(28);
                return;
            }
            case 304:
            {
                if(sequence_index==0||(sequence_index==2&&sequence_time>=30)||sequence_index==3||sequence_index==4||(sequence_index==6&&sequence_time>=30)||sequence_index==7)landing();
                if(sequence_index==1||sequence_index==2) {
                    velocity_y-=acceleration_y;
                    velocity_x-=0.5;
                    if(velocity_x<5.0)velocity_x=5.0;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(3);
                        return;
                    }
                }
                if(sequence_index==5||sequence_index==6) {
                    velocity_y-=acceleration_y;
                    velocity_x-=0.5;
                    if(velocity_x<7.0)velocity_x=7.0;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(7);
                        return;
                    }
                }
                if(!input_a)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    velocity_x=13.5;
                    velocity_y=12.5;
                    acceleration_y=1.0;
                }
                if(!sequence_time) {
                    if(ENTRY(4))set_action_and_finalize(0);
                    if(ENTRY(5)) {
                        velocity_x=15.5;
                        velocity_y=13.5;
                        acceleration_y=1.0;
                    }
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==4)&&work_flag_0) {
                    select_sequence(4);
                    effect(62,position_x-17*facing,position_y+72.0,static_cast<unsigned char>(facing),1);
                    return;
                }
                if(sequence_index==1&&!frame_timer) {
                    if(frame_index==1) {
                        float request[3]= {
                            0.0f,1.0f,1.0f
                        };
                        spawn(849,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    }
                    if(!frame_timer) {
                        if(frame_index==2)event(29);
                        if(!frame_timer&&frame_index==4)collision_result=0;
                    }
                }
                if(sequence_index!=5)return;
                if(!frame_timer&&frame_index==1) {
                    float request[3]= {
                        0.0f,1.0f,1.0f
                    };
                    spawn(849,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                }
                if(frame_timer)return;
                if(frame_index==2)event(29);
                if(!frame_timer&&frame_index==4)collision_result=0;
                return;
            }
            case 305:
            {
                landing();
                if(directional(1))return;
                if(frame_index>4) {
                    velocity_x-=1.0;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==3)event(28);
                return;
            }
            case 306:
            {
                FALL_LAND();
                ADVANCE_TO(9);
                if(!frame_timer&&frame_index==5)event(28);
                return;
            }
            case 307:
            {
                if(!input_a)work_flag_0=0;
                FALL_LAND();
                ADVANCE_TO(9);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))event(29);
                return;
            }
            case 308:
            {
                if(!input_a)work_flag_0=0;
                FALL_LAND();
                ADVANCE_TO(9);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==6) {
                    event(28);
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    spawn(849,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                }
                if(!frame_timer&&frame_index==9)acceleration_y=0.6f;
                return;
            }
            case 309:
            {
                if(!input_a)work_flag_0=0;
                FALL_LAND();
                ADVANCE_TO(9);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==2) {
                    acceleration_y=0.8f;
                    velocity_y=12.0;
                }
                if(frame_timer)return;
                if(frame_index==4) {
                    float request[3]= {
                        0.0f,0.0f,1.0f
                    };
                    spawn(849,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                }
                if(!frame_timer&&frame_index==5)event(29);
                return;
            }
            case 310:
            {
                if(collision_result&&++work_short_0>5) {
                    collision_result=0;
                    work_short_0=0;
                }
                if(sequence_index==1) {
                    if(!sequence_time)velocity_x=15.0;
                    if(!(sequence_time%8))event(27);
                    if(collision_result&&++work_short_0>5) {
                        collision_result=0;
                        work_short_0=0;
                    }
                    if(sequence_time>30) {
                        next_sequence_block();
                        velocity_y=6.0;
                        velocity_x*=0.5;
                    }
                }
                if(sequence_index==2) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        velocity_y=0.0;
                        position_y=sakuya_surface(this);
                        set_action_and_finalize(9);
                        return;
                    }
                }
                ADVANCE_TO(9);
                return;
            }
            case 320:
            {
                landing();
                if(directional(0))return;
                if(frame_index>1) {
                    velocity_x-=2.0;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==2) {
                    event(28);
                    landing_slide=0;
                }
                return;
            }
            case 301:
            case 321:
            {
                landing();
                if(directional(0))return;
                if(landing_slide) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0) {
                        velocity_x=0.0;
                        landing_slide=0;
                    }
                }
                if(frame_index>=4) {
                    velocity_x-=1.5;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==3) {
                    velocity_x=20.0;
                    landing_slide=0;
                }
                if(!frame_timer&&frame_index==4) {
                    velocity_x=5.0;
                    event(28);
                }
                return;
            }
            case 322:
            {
                landing();
                if(directional(1))return;
                velocity_x-=0.5;
                if(velocity_x<0.0)velocity_x=0.0;
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==3) {
                    event(29);
                    landing_slide=0;
                }
                return;
            }
            case 400:
            {
                landing();
                if(!input_b)work_flag_0=0;
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            collision_result=1;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2-4.0+work_short_2*2+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,40.0,125.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(!(work_short_1%3)&&work_short_2<7) {
                        collision_result=1;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2-4.0+work_short_2*2+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,40.0,125.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,position_x-40*facing,position_y+136.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==6) {
                        AIM_KNIVES();
                    }
                }
                if(FRAME(1,3)) {
                    AIM_KNIVES();
                }
                return;
            }
            case 401:
            {
                landing();
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==5&&work_flag_0) {
                        next_sequence_block();
                        effect(62,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==7) {
                        dispatch_character_wave_handle(0);
                        counter(200,60);
                        collision_result=1;
                        charge_card_gauge(50);
                        for(int i=0,y=0;y<100;++i,y+=20) {
                            float request[3];
                            request[0]=2.0-i;
                            request[1]=25.0f;
                            request[2]=4.0f;
                            spawn(800,77*facing+position_x,position_y+40.0+y,static_cast<unsigned char>(facing),1,request,3);
                        }
                    }
                }
                if(FRAME(1,7)) {
                    dispatch_character_wave_handle(0);
                    counter(200,60);
                    collision_result=1;
                    charge_card_gauge(50);
                    for(int i=0,y=0;y<105;++i,y+=15) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=25.0f;
                        request[2]=4.0f;
                        spawn(800,77*facing+position_x,position_y+25.0+y,static_cast<unsigned char>(facing),1,request,3);
                    }
                }
                return;
            }
            case 402:
            {
                landing();
                if(!input_b)work_flag_0=0;
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            collision_result=1;
                            for(int i=-50;i<-35;i+=5) {
                                float request[3];
                                request[0]=i-work_short_2*6;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,70.0,75.0,50.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(!(work_short_1%3)&&work_short_2<5) {
                        collision_result=1;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2-4.0+work_short_2*2+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,40.0,125.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(2);
                if(ENTRY(1)) {
                    set_action_and_finalize(2);
                    return;
                }
                if(FRAME(0,5)) {
                    work_short_0=1;
                    counter(200,45);
                }
                return;
            }
            case 404:
            {
                if(sequence_index==2)landing();
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<2) {
                    select_sequence(2);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            collision_result=1;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,80.0,100.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(sequence_index==1&&!(work_short_1%3)&&work_short_2<7) {
                        collision_result=1;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,80.0,100.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(ENTRY(2)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,30*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==5) {
                        velocity_x=-6.0;
                        velocity_y=9.0;
                        acceleration_y=0.7f;
                        AIM_KNIVES();
                    }
                }
                if(FRAME(1,2)) {
                    velocity_x=-6.0;
                    velocity_y=9.0;
                    acceleration_y=0.7f;
                    AIM_KNIVES_TAIL();
                }
                return;
            }
            case 405:
            {
                if(sequence_index==2)landing();
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<2) {
                    select_sequence(2);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            collision_result=1;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,80.0,100.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(!(work_short_1%3)&&work_short_2<5) {
                        collision_result=1;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,80.0,100.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(ENTRY(2)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,30*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==5) {
                        velocity_x=-6.0;
                        velocity_y=9.0;
                        acceleration_y=0.7f;
                        AIM_KNIVES();
                    }
                }
                if(FRAME(1,2)) {
                    velocity_x=-6.0;
                    velocity_y=9.0;
                    acceleration_y=0.7f;
                    AIM_KNIVES_TAIL();
                }
                return;
            }
            case 406:
            {
                if(sequence_index==2)landing();
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<2) {
                    select_sequence(2);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            collision_result=1;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,80.0,100.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(sequence_index==1&&!(work_short_1%3)&&work_short_2<7) {
                        collision_result=1;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,80.0,100.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(ENTRY(2)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,30*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==5) {
                        velocity_x=-6.0;
                        velocity_y=9.0;
                        acceleration_y=0.7f;
                        AIM_KNIVES_HIGH();
                    }
                }
                if(FRAME(1,2)) {
                    velocity_x=-4.0;
                    velocity_y=12.0;
                    acceleration_y=0.7f;
                    AIM_KNIVES_HIGH_TAIL();
                }
                return;
            }
            case 408:
            {
                landing();
                if(frame_index>=4)velocity_x-=0.5;
                if(velocity_x<0.0)velocity_x=0.0;
                if(collision_result)work_short_0=1;
                ADVANCE_TO(0);
                if(sequence_index||frame_timer)return;
                if(frame_index==2)event(29);
                if(frame_timer)return;
                if(frame_index==4)collision_result=0;
                if(frame_timer)return;
                if(frame_index==5)collision_result=0;
                if(!frame_timer&&frame_index==6&&work_short_0==1)collision_result=1;
                return;
            }
            case 409:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())) {
                    set_action_and_finalize(10);
                    zero_motion();
                    position_y=sakuya_surface(this);
                    return;
                }
                ADVANCE_TO(9);
                return;
            }
            case 410:
            {
                landing();
                if(!input_c)work_flag_0=0;
                if(!sequence_index&&work_short_0>0) {
                    if(work_short_0%2==1&&work_short_0<=13) {
                        work_float_0+=3.0;
                        dispatch_character_wave_handle(1);
                        float request[3];
                        request[0]=30.0-work_float_0;
                        request[1]=20.0f;
                        request[2]=0.0f;
                        spawn(803,(sakuya_cosine(-request[0])*80.0+20.0)*facing+position_x,sakuya_sine(-request[0])*80.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(FRAME(0,4)) {
                    work_short_0=1;
                    counter(200,60);
                    collision_result=1;
                    charge_card_gauge(50);
                }
                if(FRAME(1,7)) {
                    dispatch_character_wave_handle(1);
                    counter(200,60);
                    collision_result=1;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=sakuya_absolute(i-3.0);
                        request[1]=35.0-request[1];
                        request[2]=0.0f;
                        spawn(801,77*facing+position_x,position_y+25.0+i*15.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                }
                return;
            }
            case 411:
            {
                landing();
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==5&&work_flag_0) {
                        next_sequence_block();
                        effect(62,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==7) {
                        dispatch_character_wave_handle(2);
                        counter(200,60);
                        collision_result=1;
                        charge_card_gauge(50);
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            float request[3];
                            request[0]=2.0-i;
                            request[1]=30.0-sakuya_absolute(2.0-i)*2.0;
                            request[2]=0.0f;
                            spawn(801,77*facing+position_x,position_y+40.0+i*20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                    }
                }
                if(FRAME(1,7)) {
                    dispatch_character_wave_handle(2);
                    counter(200,60);
                    collision_result=1;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=sakuya_absolute(i-3.0);
                        request[1]=35.0-request[1];
                        request[2]=0.0f;
                        spawn(801,77*facing+position_x,position_y+25.0+i*15.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                }
                return;
            }
            case 412:
            {
                landing();
                if(sequence_index<2&&!input_c)work_short_4=1;
                ADVANCE_TO(2);
                if(ENTRY(1))set_action_and_finalize(2);
                if(!FRAME(0,5))return;
                dispatch_character_wave_handle(2);
                collision_result=1;
                counter(200,60);
                charge_card_gauge(50);
                for(float i=0.0f;i<5.0f;i+=1.0) {
                    float request[3];
                    request[0]=0.0f;
                    request[1]=sakuya_absolute(2.0-i);
                    request[1]=40.0-request[1];
                    request[2]=0.0f;
                    spawn(802,100*facing+position_x,20.0+position_y+i*20.0,static_cast<unsigned char>(facing),1,request,3);
                }
                return;
            }
            case 414:
            {
                if(sequence_index==2)landing();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<2) {
                    select_sequence(2);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(!input_c)work_flag_0=0;
                if(!sequence_index&&work_short_0>0) {
                    if(work_short_0%2==1&&work_short_0<=13) {
                        work_float_0+=3.0;
                        dispatch_character_wave_handle(1);
                        float request[3];
                        request[0]=work_float_0+5.0;
                        request[1]=20.0f;
                        request[2]=3.0f;
                        spawn(803,sakuya_cosine(-request[0])*80.0*facing+position_x,sakuya_sine(-request[0])*80.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(ENTRY(2)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==5) {
                        work_short_0=1;
                        counter(200,60);
                        collision_result=1;
                        charge_card_gauge(50);
                    }
                    if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                }
                if(sequence_index!=1||frame_timer)return;
                if(frame_index==2) {
                    work_short_0=1;
                    counter(200,60);
                    collision_result=1;
                    charge_card_gauge(50);
                }
                if(!frame_timer&&frame_index==4)acceleration_y=0.5f;
                return;
            }
            case 415:
            {
                if(sequence_index==2)landing();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<2) {
                    select_sequence(2);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(ENTRY(2)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer) {
                        if(frame_index==5) {
                            dispatch_character_wave_handle(2);
                            counter(200,60);
                            collision_result=1;
                            charge_card_gauge(50);
                            for(float i=0.0f;i<5.0f;i+=1.0) {
                                float request[3];
                                request[0]=2.0-i;
                                request[1]=30.0-sakuya_absolute(2.0-i)*2.0;
                                request[2]=0.0f;
                                spawn(801,80*facing+position_x,position_y+60.0+i*20.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                        }
                        if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                    }
                }
                if(sequence_index!=1||frame_timer)return;
                if(frame_index==2) {
                    dispatch_character_wave_handle(2);
                    counter(200,60);
                    collision_result=1;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=sakuya_absolute(i-3.0);
                        request[1]=35.0-request[1];
                        request[2]=0.0f;
                        spawn(801,80*facing+position_x,position_y+60.0+i*20.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                }
                if(!frame_timer&&frame_index==4)acceleration_y=0.5f;
                return;
            }
            case 416:
            {
                if(sequence_index==2)landing();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<2) {
                    select_sequence(2);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(ENTRY(2)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==6) {
                        dispatch_character_wave_handle(2);
                        counter(200,60);
                        collision_result=1;
                        charge_card_gauge(50);
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            float request[3];
                            request[0]=60.0-i*2.0;
                            request[1]=30.0-sakuya_absolute(2.0-i)*2.0;
                            request[2]=0.0f;
                            spawn(801,(i*20.0+10.0)*facing+position_x,30.0+position_y+i*6.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        velocity_x=-5.0;
                        velocity_y=10.0;
                        acceleration_y=0.5f;
                    }
                }
                if(FRAME(1,2)) {
                    dispatch_character_wave_handle(2);
                    counter(200,60);
                    collision_result=1;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=60.0-i*2.0;
                        request[1]=30.0-sakuya_absolute(2.0-i)*2.0;
                        request[2]=0.0f;
                        spawn(801,(i*20.0+10.0)*facing+position_x,30.0+position_y+i*6.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    velocity_x=-5.0;
                    velocity_y=10.0;
                    acceleration_y=0.5f;
                }
                return;
            }
            case 418:
            {
                landing();
                if(frame_index<=4)velocity_x-=0.5;
                if(frame_index>=7)velocity_x-=0.75;
                if(velocity_x<0.0)velocity_x=0.0;
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==4) {
                    event(29);
                    velocity_x=20.0;
                    landing_slide=0;
                }
                return;
            }
            case 500:
            {
                if(!sequence_index||sequence_index==5)landing();
                skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    work_float_0-=1.5;
                    if(work_float_0<2.0)work_float_0=2.0;
                    MOTION->set_oriented_components(-50.0f,work_float_0);
                    if(sequence_index==2) {
                        if(collision_result&&remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            collision_result=0;
                        }
                        if(sequence_time>=35)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    collision_result=1;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(5);
                        return;
                    }
                }
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=150.0f;
                    request[2]=2.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                    request[2]=3.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                }
                effect(128,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                counter(200,120);
                dispatch_character_wave_handle(10);
                charge_card_gauge(50);
                work_float_0=22.0;
                acceleration_y=0.6f;
                MOTION->set_oriented_components(-50.0f,work_float_0);
                return;
            }
            case 501:
            {
                if(!sequence_index||sequence_index==5)landing();
                skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    work_float_0-=1.5;
                    if(work_float_0<2.0)work_float_0=2.0;
                    MOTION->set_oriented_components(-50.0f,work_float_0);
                    if(sequence_index==2) {
                        if(collision_result&&remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            collision_result=0;
                        }
                        if(sequence_time>=45)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    collision_result=1;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(5);
                        return;
                    }
                }
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=200.0f;
                    request[2]=2.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                    request[2]=3.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                }
                effect(128,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                counter(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(10);
                work_float_0=30.0;
                acceleration_y=0.6f;
                MOTION->set_oriented_components(-50.0f,work_float_0);
                return;
            }
            case 502:
            {
                if(sequence_index==5)landing();
                skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    if(sequence_index==2) {
                        if(collision_result&&remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            collision_result=0;
                        }
                        if(sequence_time>=35)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    collision_result=1;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(5);
                        return;
                    }
                    if(sequence_index==4&&sequence_time>=20) {
                        set_action_and_finalize(9);
                        return;
                    }
                }
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=150.0f;
                    request[2]=2.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                    request[2]=3.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                }
                if(static_cast<unsigned char>(crossed()))effect(128,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                counter(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(10);
                acceleration_y=0.6f;
                return;
            }
            case 503:
            {
                if(sequence_index==5)landing();
                skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    if(sequence_index==2) {
                        if(collision_result&&remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            collision_result=0;
                        }
                        if(sequence_time>=35)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    collision_result=1;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        zero_motion();
                        select_sequence(5);
                        return;
                    }
                    if(sequence_index==4&&sequence_time>=30) {
                        set_action_and_finalize(9);
                        return;
                    }
                }
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=150.0f;
                    request[2]=2.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                    request[2]=3.0f;
                    spawn(810,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                }
                if(static_cast<unsigned char>(crossed()))effect(128,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                counter(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(10);
                acceleration_y=0.6f;
                return;
            }
            case 505:
            {
                landing();
                skill_index=4;
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                float request[3];
                for(float i=0.0f;i<3.0f;i+=1.0) {
                    request[0]=i*120.0;
                    request[1]=14.0f;
                    request[2]=0.0f;
                    spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                }
                for(float i=0.0f;i<3.0f;i+=1.0) {
                    request[0]=i*120.0+60.0;
                    request[1]=14.0f;
                    request[2]=0.0f;
                    spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1,request,3);
                }
                request[0]=URAND(360);
                request[1]=15.0f;
                request[2]=2.0f;
                spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=15.0f;
                request[2]=3.0f;
                spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=-15.0f;
                request[2]=4.0f;
                spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                effect(128,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                counter(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(14);
                return;
            }
            case 506:
            {
                landing();
                skill_index=4;
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                float request[3];
                for(float i=0.0f;i<4.0f;i+=1.0) {
                    request[0]=i*90.0;
                    request[1]=15.0f;
                    request[2]=0.0f;
                    spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                }
                for(float i=0.0f;i<4.0f;i+=1.0) {
                    request[0]=i*90.0+45.0;
                    request[1]=15.0f;
                    request[2]=0.0f;
                    spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1,request,3);
                }
                request[0]=URAND(360);
                request[1]=15.0f;
                request[2]=2.0f;
                spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=15.0f;
                request[2]=3.0f;
                spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=-15.0f;
                request[2]=4.0f;
                spawn(815,position_x,position_y+118.0,static_cast<unsigned char>(facing),1,request,3);
                effect(128,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                counter(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(14);
                return;
            }
            case 520:
            {
                landing();
                skill_index=1;
                if(!input_b)work_flag_0=0;
                if(work_short_0==1) {
                    float limit;
                    if(skill_level_1==0)limit=3.0f;
                    if(skill_level_1>=1)limit=4.0f;
                    if(skill_level_1>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        request[1]=14.0-work_float_0;
                        request[2]=0.0f;
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            request[0]=i*5.0-5.0-70.0-work_float_0*3.0;
                            spawn(811,(sakuya_cosine(-request[0])*70.0+15.0)*facing+position_x,sakuya_sine(-request[0])*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                if(work_short_0==2) {
                    float limit;
                    if(skill_level_1==0)limit=3.0f;
                    if(skill_level_1>=1)limit=4.0f;
                    if(skill_level_1>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            request[0]=-70.0-work_float_0*3.0-i*5.0;
                            request[1]=14.0-work_float_0;
                            request[2]=0.0f;
                            spawn(811,(sakuya_cosine(-request[0])*70.0+15.0)*facing+position_x,sakuya_sine(-request[0])*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        work_short_0=1;
                        dispatch_character_wave_handle(11);
                        counter(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    work_short_0=2;
                    dispatch_character_wave_handle(11);
                    counter(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case 521:
            {
                landing();
                skill_index=1;
                if(!input_c)work_flag_0=0;
                if(work_short_0==1) {
                    float limit;
                    if(skill_level_1==0)limit=3.0f;
                    if(skill_level_1>=1)limit=4.0f;
                    if(skill_level_1>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        request[1]=14.0-work_float_0;
                        request[2]=0.0f;
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            request[0]=i*5.0-5.0-135.0-work_float_0*3.0;
                            spawn(811,(sakuya_cosine(-request[0])*70.0-20.0)*facing+position_x,sakuya_sine(-request[0])*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                if(work_short_0==2) {
                    float limit;
                    if(skill_level_1==0)limit=3.0f;
                    if(skill_level_1>=1)limit=4.0f;
                    if(skill_level_1>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        request[1]=14.0-work_float_0;
                        request[2]=0.0f;
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            request[0]=i*5.0-5.0-135.0-work_float_0*3.0;
                            spawn(811,(sakuya_cosine(-request[0])*70.0-20.0)*facing+position_x,sakuya_sine(-request[0])*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        work_short_0=1;
                        dispatch_character_wave_handle(11);
                        counter(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    work_short_0=2;
                    dispatch_character_wave_handle(11);
                    counter(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case 525:
            {
                landing();
                skill_index=5;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        float request[4]= {
                            -45.0f,15.0f,0.0f,0.0f
                        };
                        spawn(816,(sakuya_cosine(-request[0])*70.0-20.0)*facing+position_x,sakuya_sine(45.0f)*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,4);
                        dispatch_character_wave_handle(11);
                        counter(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    float request[4]= {
                        -45.0f,15.0f,0.0f,1.0f
                    };
                    spawn(816,(sakuya_cosine(-request[0])*70.0-20.0)*facing+position_x,sakuya_sine(45.0f)*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,4);
                    dispatch_character_wave_handle(11);
                    counter(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case 526:
            {
                landing();
                skill_index=5;
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        effect(62,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        float request[4]= {
                            -135.0f,15.0f,0.0f,0.0f
                        };
                        spawn(816,(sakuya_cosine(-request[0])*70.0+15.0)*facing+position_x,sakuya_sine(135.0f)*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,4);
                        dispatch_character_wave_handle(11);
                        counter(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    float request[4]= {
                        -135.0f,15.0f,0.0f,1.0f
                    };
                    spawn(816,(sakuya_cosine(-request[0])*70.0+15.0)*facing+position_x,sakuya_sine(135.0f)*70.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,4);
                    dispatch_character_wave_handle(11);
                    counter(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case 540:
            {
                landing();
                skill_index=2;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(FRAME(0,7)) {
                    charge_card_gauge(50);
                    counter(200,120);
                    collision_result=1;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_level_2>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=2.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-2.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=5.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-5.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=5.5f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-5.5f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=4.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-4.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-2.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(2.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-5.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(5.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-5.5f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(5.5f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-4.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(4.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(sequence_index==1&&!frame_index&&!work_flag_0) {
                    select_sequence(0);
                    frame_index=7;
                }
                return;
            }
            case 541:
            {
                landing();
                skill_index=2;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(FRAME(0,7)) {
                    charge_card_gauge(50);
                    counter(200,120);
                    collision_result=1;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_level_2>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=3.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-3.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=8.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-8.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=10.0f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-10.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=11.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-11.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-3.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(3.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-8.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(8.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-10.0f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(10.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-11.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(11.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(sequence_index==1&&!frame_index&&!work_flag_0) {
                    select_sequence(0);
                    frame_index=7;
                }
                return;
            }
            case 542:
            {
                if(sequence_index==1)landing();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<1) {
                    select_sequence(1);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==5) {
                    charge_card_gauge(50);
                    counter(200,120);
                    collision_result=1;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_level_2>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=2.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-2.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=5.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-5.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=5.5f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-5.5f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=4.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-4.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-2.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(2.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-5.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(5.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-5.5f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(5.5f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-4.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(4.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                return;
            }
            case 543:
            {
                if(sequence_index==1)landing();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<1) {
                    select_sequence(1);
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==5) {
                    charge_card_gauge(50);
                    counter(200,120);
                    collision_result=1;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_level_2>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=3.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-3.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=8.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-8.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=10.0f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-10.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=11.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(-11.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-3.0f;
                        request[1]=work_float_0*30.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(3.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-8.0f;
                        request[1]=work_float_0*27.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(8.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-10.0f;
                        request[1]=work_float_0*24.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(10.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    {
                        request[0]=-11.0f;
                        request[1]=work_float_0*21.0;
                        spawn(812,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,sakuya_sine(11.0f)*200.0+position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                return;
            }
            case 545:
            {
                landing();
                skill_index=6;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                charge_card_gauge(50);
                counter(200,120);
                collision_result=1;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_level_6) {
                    case 1:
                    {
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*45.0+45.0)*150.0-50.0)*facing+position_x,i*40.0+position_y+60.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<2.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*45.0+22.5)*150.0-50.0)*facing+position_x,i*40.0+position_y+40.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*45.0)*150.0-50.0)*facing+position_x,i*40.0+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*30.0)*150.0-50.0)*facing+position_x,(i*40.0+position_y)-20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case 546:
            {
                landing();
                skill_index=6;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(0);
                if(!ENTRY(1))return;
                charge_card_gauge(50);
                counter(200,120);
                collision_result=1;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_level_6) {
                    case 1:
                    {
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn(817,(sakuya_sine(i*45.0+22.5)*150.0-50.0)*facing+position_x,i*40.0+position_y+40.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<3.0;i+=1.0) {
                            request[0]=30.0-i*30.0;
                            spawn(817,(sakuya_sine(30.0+60.0*i)*120.0-50.0)*facing+position_x,i*40.0+position_y+60.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn(817,(sakuya_sine(i*45.0)*150.0-50.0)*facing+position_x,i*40.0+position_y+20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn(817,(sakuya_sine(i*60.0)*120.0-50.0)*facing+position_x,i*40.0+position_y+40.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn(817,(sakuya_sine(i*36.0)*150.0-50.0)*facing+position_x,i*40.0+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn(817,(sakuya_sine(i*45.0)*120.0-50.0)*facing+position_x,i*40.0+position_y+20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[0]=90.0-30.0*i;
                            spawn(817,(sakuya_sine(30.0*i)*150.0-50.0)*facing+position_x,(i*40.0+position_y)-20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn(817,(sakuya_sine(i*36.0)*120.0-50.0)*facing+position_x,i*40.0+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case 547:
            {
                if(sequence_index==4)landing();
                skill_index=6;
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<4) {
                    byte_47f=0;
                    zero_motion();
                    position_y=sakuya_surface(this);
                    select_sequence(4);
                    return;
                }
                ADVANCE_TO(0);
                if(ENTRY(4)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!ENTRY(1))return;
                velocity_x=-10.0;
                velocity_y=5.0;
                acceleration_y=0.5f;
                charge_card_gauge(50);
                counter(200,120);
                collision_result=1;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_level_6) {
                    case 1:
                    {
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*45.0+45.0)*150.0-50.0)*facing+position_x,i*40.0+position_y+60.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<2.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*45.0+22.5)*150.0-50.0)*facing+position_x,i*40.0+position_y+40.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*45.0)*150.0-50.0)*facing+position_x,i*40.0+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            spawn(817,(sakuya_sine(i*30.0)*150.0-50.0)*facing+position_x,(i*40.0+position_y)-20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn(817,(URAND(100)+50.0+0.0)*facing+position_x,URAND(250)+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case 548:
            {
                if(sequence_index==4)landing();
                skill_index=6;
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<4) {
                    byte_47f=0;
                    zero_motion();
                    position_y=sakuya_surface(this);
                    select_sequence(4);
                    return;
                }
                ADVANCE_TO(0);
                if(ENTRY(4)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!ENTRY(1))return;
                velocity_x=-10.0;
                velocity_y=5.0;
                acceleration_y=0.5f;
                charge_card_gauge(50);
                counter(200,120);
                collision_result=1;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_level_6) {
                    case 1:
                    {
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn(817,(sakuya_sine(i*45.0+22.5)*150.0-50.0)*facing+position_x,i*40.0+position_y+40.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<3.0;i+=1.0) {
                            request[0]=30.0-i*30.0;
                            spawn(817,(sakuya_sine(30.0+60.0*i)*120.0-50.0)*facing+position_x,i*40.0+position_y+60.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn(817,(sakuya_sine(i*45.0)*150.0-50.0)*facing+position_x,i*40.0+position_y+20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn(817,(sakuya_sine(i*60.0)*120.0-50.0)*facing+position_x,i*40.0+position_y+40.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn(817,(sakuya_sine(i*36.0)*150.0-50.0)*facing+position_x,i*40.0+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn(817,(sakuya_sine(i*45.0)*120.0-50.0)*facing+position_x,i*40.0+position_y+20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[0]=90.0-30.0*i;
                            spawn(817,(sakuya_sine(30.0*i)*150.0-50.0)*facing+position_x,(i*40.0+position_y)-20.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn(817,(sakuya_sine(i*36.0)*120.0-50.0)*facing+position_x,i*40.0+position_y,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case 560:
            {
                if(!sequence_index||sequence_index==4)landing();
                skill_index=3;
                if(ENTRY(2)) {
                    velocity_x=0.0;
                    velocity_y=0.0;
                }
                if(sequence_index==1&&sequence_time>=10) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    next_sequence_block();
                    velocity_x=750.0;
                    velocity_y=30.0;
                    if(skill_level_3>=4)velocity_y=15.0;
                    acceleration_y=0.25f;
                    dispatch_character_wave_handle(13);
                    return;
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        next_sequence_block();
                        zero_motion();
                        position_y=sakuya_surface(this);
                        return;
                    }
                }
                ADVANCE_TO(0);
                if(!sequence_time) {
                    if(ENTRY(3)) {
                        float request[3]= {
                            0.0f,0.0f,8.0f
                        };
                        spawn(813,position_x,position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        request[0]=10.0f;
                        request[2]=9.0f;
                        spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                        request[0]=-10.0f;
                        request[2]=10.0f;
                        spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    }
                    if(ENTRY(1)) {
                        charge_card_gauge(50);
                        counter(200,120);
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            float request[3]= {
                                0.0f,0.0f,i
                            };
                            spawn(813,position_x-8*facing,position_y+115.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                    }
                }
                if(sequence_index>=3&&skill_level_3>=4)melee_invulnerable_time=2;
                return;
            }
            case 561:
            {
                if(!sequence_index||sequence_index==4)landing();
                skill_index=3;
                if(ENTRY(2)) {
                    velocity_x=0.0;
                    velocity_y=0.0;
                }
                if(sequence_index==1&&sequence_time>=10) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    next_sequence_block();
                    velocity_x=-750.0;
                    velocity_y=30.0;
                    if(skill_level_3>=4)velocity_y=15.0;
                    acceleration_y=0.25f;
                    dispatch_character_wave_handle(13);
                    return;
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        next_sequence_block();
                        zero_motion();
                        position_y=sakuya_surface(this);
                        return;
                    }
                }
                ADVANCE_TO(0);
                if(!sequence_time) {
                    if(ENTRY(3)) {
                        float request[3]= {
                            0.0f,0.0f,8.0f
                        };
                        spawn(813,position_x,position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        request[0]=10.0f;
                        request[2]=9.0f;
                        spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                        request[0]=-10.0f;
                        request[2]=10.0f;
                        spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    }
                    if(ENTRY(1)) {
                        charge_card_gauge(50);
                        counter(200,120);
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            float request[3]= {
                                0.0f,0.0f,i
                            };
                            spawn(813,position_x-8*facing,position_y+115.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                    }
                }
                if(sequence_index>=3&&skill_level_3>=4)melee_invulnerable_time=2;
                return;
            }
            case 562:
            {
                if(sequence_index==5)landing();
                skill_index=3;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<5) {
                    select_sequence(5);
                    acceleration_y=0.0;
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(sequence_index<2&&!input_c)work_flag_0=0;
                if(work_short_0>0&&(sequence_index==2||sequence_index==3)) {
                    if(work_short_0%4==1) {
                        charge_card_gauge(10);
                        collision_result=1;
                        {
                            float dx=(opponent->position_x-position_x)*facing;
                            work_short_2=-static_cast<short>(static_cast<int>(sakuya_atan(opponent->position_y-position_y,dx)));
                            if(work_short_2<-10)work_short_2=-10;
                            if(work_short_2>10)work_short_2=10;
                        }
                        dispatch_character_wave_handle(9);
                        if(work_short_4==1) {
                            float request[3];
                            double angle=work_short_2+30.0;
                            request[0]=angle-static_cast<float>(sakuya_random_u32()%60u);
                            request[1]=15.0f;
                            request[2]=URAND(4);
                            spawn(808,44*facing+position_x,position_y+85.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        else {
                            float request[3];
                            double angle=work_short_2+30.0;
                            request[0]=angle-static_cast<float>(sakuya_random_u32()%60u);
                            request[1]=15.0f;
                            request[2]=URAND(4);
                            spawn(808,44*facing+position_x,position_y+85.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(0);
                if(ENTRY(5)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1&&sequence_time>4&&(!work_flag_0||sequence_time>25))next_sequence_block();
                if(ENTRY(1)) {
                    if(work_flag_0==1)effect(62,position_x-23*facing,position_y+107.0,static_cast<unsigned char>(facing),1);
                    float request[3]= {
                        0.0f,0.0f,4.0f
                    };
                    spawn(808,position_x-23*facing,position_y+107.0,static_cast<unsigned char>(facing),1,request,3);
                }
                if((sequence_index==2&&frame_index==2&&frame_timer==0)) {
                    work_short_0=1;
                    counter(200,120);
                }
                if(sequence_index==3&&((sequence_time>10&&!work_flag_0)||sequence_time>25))next_sequence_block();
                if(FRAME(4,5))acceleration_y=0.6f;
                return;
            }
            case 565:
            {
                landing();
                skill_index=7;
                if(!sequence_index&&collision_result==3) {
                    float request[3]= {
                        0.0f,20.0f,2.0f
                    };
                    spawn(818,position_x,position_y+200.0,1,1,request,3);
                    pending_time_stop=60;
                    next_sequence_block();
                    dispatch_character_wave_handle(16);
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(ENTRY(2)) {
                    float request[3];
                    request[1]=20.0f;
                    request[2]=0.0f;
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+176.0;
                        float angle=-i*18.0;
                        spawn(818,sakuya_cosine(angle)*300.0*facing+opponent->position_x,sakuya_sine(angle)*300.0+opponent->position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+184.0;
                        float angle=-i*18.0;
                        spawn(818,sakuya_cosine(angle)*400.0*facing+opponent->position_x,sakuya_sine(angle)*400.0+opponent->position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    dispatch_character_wave_handle(2);
                    position_x=150*facing+opponent->position_x;
                    position_y=sakuya_surface(this);
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    charge_card_gauge(50);
                    counter(200,120);
                }
                return;
            }
            case 566:
            {
                landing();
                skill_index=7;
                if(!sequence_index&&collision_result==3) {
                    float request[3]= {
                        0.0f,20.0f,2.0f
                    };
                    spawn(818,position_x,position_y+200.0,1,1,request,3);
                    pending_time_stop=60;
                    next_sequence_block();
                    dispatch_character_wave_handle(16);
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    set_action_and_finalize(0);
                    return;
                }
                if(ENTRY(2)) {
                    float request[3];
                    request[1]=20.0f;
                    request[2]=0.0f;
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+176.0;
                        float angle=-i*18.0;
                        spawn(818,sakuya_cosine(angle)*300.0*facing+opponent->position_x,sakuya_sine(angle)*300.0+opponent->position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+184.0;
                        float angle=-i*18.0;
                        spawn(818,sakuya_cosine(angle)*400.0*facing+opponent->position_x,sakuya_sine(angle)*400.0+opponent->position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    dispatch_character_wave_handle(2);
                    position_x=150*facing+opponent->position_x;
                    position_y=sakuya_surface(this);
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    charge_card_gauge(50);
                    counter(200,120);
                }
                return;
            }
            case 567:
            {
                if(sequence_index==5)landing();
                skill_index=7;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(crossed())&&sequence_index<5) {
                    select_sequence(5);
                    acceleration_y=0.0;
                    byte_47f=0;
                    position_y=sakuya_surface(this);
                    zero_motion();
                    return;
                }
                if(sequence_index<2&&!input_c)work_flag_0=0;
                if((sequence_index==2&&frame_index==2&&frame_timer==0)) {
                    {
                        float dx=(opponent->position_x-position_x)*facing;
                        work_short_2=-static_cast<short>(static_cast<int>(sakuya_atan(opponent->position_y-position_y,dx)));
                        if(work_short_2<-10)work_short_2=-10;
                        if(work_short_2>10)work_short_2=10;
                    }
                    dispatch_character_wave_handle(29);
                    collision_result=1;
                    counter(200,60);
                    charge_card_gauge(50);
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    if(work_short_4==1)spawn(824,48*facing+position_x,position_y+104.0,static_cast<unsigned char>(facing),1,request,3);
                    else spawn(824,48*facing+position_x,position_y+104.0,static_cast<unsigned char>(facing),1,request,3);
                }
                ADVANCE_TO(0);
                if(ENTRY(1)) {
                    float request[3]= {
                        0.0f,0.0f,4.0f
                    };
                    spawn(824,position_x-48*facing,position_y+104.0,static_cast<unsigned char>(facing),1,request,3);
                }
                if(ENTRY(5)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(sequence_index==1&&sequence_time>10&&(!work_flag_0||sequence_time>25))next_sequence_block();
                if(sequence_index==3&&sequence_time>40)next_sequence_block();
                if((sequence_index==4&&frame_timer==0&&frame_index==5))acceleration_y=0.6f;
                return;
            }
            case 599:
            {
                if(work_short_0>0&&frame_index<7&&work_short_0<12) {
                    work_short_2=static_cast<short>(sakuya_random_u32()%35u);
                    float request[3];
                    request[0]=-20-work_short_2;
                    request[1]=static_cast<short>(sakuya_random_u32()%5u+10);
                    request[2]=0.0f;
                    spawn(807,(work_short_0+1)*facing*20+position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    request[0]=static_cast<float>(sakuya_random_u32()%360u);
                    request[1]=0.0f;
                    request[2]=1.0f;
                    spawn(801,(work_short_0+1)*facing*20+position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    if(work_short_0==1) {
                        dispatch_character_wave_handle(0);
                        counter(200,120);
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==5)work_short_0=1;
                return;
            }
            case 600:
            {
                landing();
                texture(5,2);
                if(sequence_index==1) {
                    if(sequence_time>35) {
                        next_sequence_block();
                        return;
                    }
                    if(!(sequence_time%2)&&sequence_time<=30) {
                        float request[4];
                        request[0]=sequence_time*12+90.0;
                        request[1]=15.0f;
                        request[2]=0.0f;
                        request[3]=90.0f;
                        {
                            spawn(850,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,4);
                        }
                        request[0]=sequence_time*12+270.0;
                        {
                            spawn(850,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,4);
                        }
                    }
                }
                ADVANCE_TO(0);
                if(ENTRY(1))dispatch_character_wave_handle(50);
                if(FRAME(0,3)) {
                    SPELL_FLASH(position_x-23*facing,position_y+158.0,2);
                }
                return;
            }
            case 601:
            {
                landing();
                texture(5,2);
                if(sequence_index==4&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(0);
                if(ENTRY(2)) {
                    SPELL_FLASH(26*facing+position_x,position_y+88.0,3);
                }
                if(ENTRY(4)) {
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    spawn(851,640.0f,480.0f,1,-2,request,3);
                    dispatch_character_wave_handle(52);
                    word_7a6=300;
                }
                return;
            }
            case 602:
            {
                if(!sequence_index||sequence_index==4)landing();
                texture(5,2);
                if(sequence_index==1) {
                    if(!(sequence_time%4)) {
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn(852,60*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                        request[2]=1.0f;
                        spawn(852,60*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                        dispatch_character_wave_handle(54);
                    }
                    if(sequence_time>90) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2||sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        select_sequence(4);
                        zero_motion();
                        return;
                    }
                }
                ADVANCE_TO(0);
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    SPELL_FLASH(30*facing+position_x,position_y+85.0,3);
                }
                if(ENTRY(1)) {
                    velocity_x=0.5f;
                    velocity_y=1.0f;
                    acceleration_y=0.5f;
                }
                return;
            }
            case 603:
            {
                landing();
                texture(5,2);
                if(sequence_index==1&&sequence_time>60) {
                    next_sequence_block();
                    return;
                }
                ADVANCE_TO(0);
                if(ENTRY(1))dispatch_character_wave_handle(51);
                if((sequence_index==0&&frame_timer==0&&frame_index==3)) {
                    SPELL_FLASH(position_x-23*facing,position_y+158.0,4);
                }
                if(!ENTRY(1))return;
                float request[4];
                request[1]=15.0f;
                request[2]=0.0f;
                for(float i=0.0f;i<12.0f;i+=1.0) {
                    float angle=30.0*i;
                    request[0]=angle+15.0;
                    request[3]=i*4.0+60.0;
                    spawn(853,sakuya_cosine(-request[0])*20.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*20.0,static_cast<unsigned char>(facing),1,request,4);
                }
                return;
            }
            case 604:
            {
                landing();
                texture(5,2);
                if(sequence_index==1&&sequence_time>=60) {
                    next_sequence_block();
                    SPELL_FLASH(26*facing+position_x,position_y+88.0,5);
                }
                if(sequence_index==4&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(0);
                if(ENTRY(4)) {
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    spawn(854,640.0f,480.0f,1,-2,request,3);
                    dispatch_character_wave_handle(53);
                    pending_time_stop=40;
                    word_7a4=300;
                }
                return;
            }
            case 605:
            {
                if(!sequence_index||sequence_index==4)landing();
                texture(5,2);
                if(sequence_index==1) {
                    if(!(sequence_time%4)) {
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn(855,60*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                        request[2]=1.0f;
                        spawn(855,position_x-640*facing,position_y+300.0-URAND(400),static_cast<unsigned char>(facing),1,request,3);
                        request[2]=2.0f;
                        spawn(855,60*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                        dispatch_character_wave_handle(54);
                    }
                    if(sequence_time>90) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2||sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        select_sequence(4);
                        zero_motion();
                        return;
                    }
                }
                ADVANCE_TO(0);
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    SPELL_FLASH(30*facing+position_x,position_y+85.0,3);
                }
                if(ENTRY(1)) {
                    velocity_x=0.5f;
                    velocity_y=0.9f;
                    acceleration_y=0.5f;
                }
                return;
            }
            case 606:
            {
                landing();
                texture(5,2);
                if(sequence_index==1&&sequence_time>36) {
                    next_sequence_block();
                    return;
                }
                ADVANCE_TO(0);
                if(sequence_index||frame_timer)return;
                if(frame_index==3) {
                    SPELL_FLASH(position_x-23*facing,position_y+158.0,2);
                }
                if(frame_timer||frame_index!=8)return;
                dispatch_character_wave_handle(15);
                for(float i=0.0f;i<30.0;i+=1.0) {
                    float request[4];
                    request[0]=i*12.0;
                    request[1]=6.0f;
                    request[2]=0.0f;
                    spawn(856,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                }
                return;
            }
            case 607:
            {
                if(!sequence_index||sequence_index==4)landing();
                texture(5,2);
                if(sequence_index==1) {
                    if(!(sequence_time%2)) {
                        float request[3];
                        request[0]=URAND(60);
                        request[0]-=30.0;
                        if(!(sequence_time%10)) {
                            request[1]=URAND(50)*static_cast<double>(0.1f)+15.0;
                            request[2]=1.0f;
                            dispatch_character_wave_handle(2);
                        }
                        else {
                            request[1]=URAND(50)*static_cast<double>(0.1f)+10.0;
                            request[2]=0.0f;
                        }
                        spawn(857,(sakuya_cosine(-request[0])*200.0-100.0)*facing+position_x,position_y+110.0+sakuya_sine(-request[0])*200.0,static_cast<unsigned char>(facing),1,request,3);
                    }
                    if(sequence_time>90) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2||sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        position_y=sakuya_surface(this);
                        select_sequence(4);
                        zero_motion();
                        return;
                    }
                }
                ADVANCE_TO(0);
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    SPELL_FLASH(30*facing+position_x,position_y+85.0,3);
                }
                if(ENTRY(1)) {
                    velocity_x=0.5f;
                    velocity_y=0.9f;
                    acceleration_y=0.5f;
                }
                return;
            }
            case 608:
            {
                landing();
                texture(5,2);
                ADVANCE_TO(0);
                if(sequence_index||frame_timer)return;
                if(frame_index==3) {
                    SPELL_FLASH(position_x-35*facing,position_y+155.0,2);
                }
                if(frame_timer||frame_index!=6)return;
                float request[4];
                request[0]=2.0f;
                if(input_vertical)request[0]=88.0f;
                request[1]=100.0f;
                request[2]=0.0f;
                request[3]=14.0f;
                spawn(858,100*facing+position_x,position_y+110.0,static_cast<unsigned char>(facing),1,request,4);
                dispatch_character_wave_handle(15);
                return;
            }
            case 609:
            {
                landing();
                texture(5,2);
                if(sequence_index==1&&sequence_time>=40)next_sequence_block();
                if(sequence_index==4&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(0);
                if(sequence_time)return;
                if(!frame_timer&&!frame_index&&sequence_index==2) {
                    pending_time_stop=40;
                    event(23);
                    effect(115,26*facing+position_x,position_y+88.0,static_cast<unsigned char>(facing),1);
                    sequence_window(0,4,60);
                    word_7a4=0;
                    word_7a6=0;
                    secondary_cycle();
                }
                if(!ENTRY(4))return;
                float request[3]= {
                    0.0f,25.0f,0.0f
                };
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-180.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-60.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-120.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=60.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=120.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=30.0f;
                request[1]=5.0f;
                request[2]=0.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-150.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-30.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-90.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=90.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=150.0f;
                spawn(859,position_x,position_y+130.0,1,-1,request,3);
                request[0]=URAND(360);
                request[1]=15.0f;
                request[2]=4.0f;
                spawn(859,position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=15.0f;
                request[2]=5.0f;
                spawn(859,position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=-15.0f;
                request[2]=6.0f;
                spawn(859,position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                effect(128,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(53);
                return;
            }
            case 656:
            {
                texture(5,2);
                if(sequence_index==1&&sequence_time>36) {
                    next_sequence_block();
                    return;
                }
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        zero_motion();
                        position_y=sakuya_surface(this);
                        select_sequence(3);
                        return;
                    }
                }
                ADVANCE_TO(0);
                if(ENTRY(3)) {
                    set_action_and_finalize(9);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==3) {
                        SPELL_FLASH(position_x-23*facing,position_y+158.0,2);
                    }
                    if(!frame_timer&&frame_index==8) {
                        for(float i=0.0f;i<30.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=6.0f;
                            request[2]=0.0f;
                            spawn(856,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                    }
                }
                if((sequence_index==2&&frame_timer==0&&frame_index==1))acceleration_y=0.5f;
                return;
            }
            case 695:
            {
                landing();
                ADVANCE_TO(0);
                if(!(sequence_index==0&&frame_timer==0&&frame_index==8))return;
                event(55);
                effect(140,position_x,position_y+100.0,static_cast<unsigned char>(facing),1);
                effect(140,position_x,position_y+100.0,static_cast<unsigned char>(facing),1);
                effect(140,position_x,position_y+100.0,static_cast<unsigned char>(facing),1);
                effect(141,position_x,position_y+100.0,static_cast<unsigned char>(facing),-1);
                effect(142,position_x,position_y,static_cast<unsigned char>(facing),-1);
                return;
            }
            case 696:
            {
                landing();
                velocity_x-=0.5;
                if(velocity_x<0.0)velocity_x=0.0;
                ADVANCE_TO(0);
                if(!frame_timer&&frame_index==3) {
                    event(29);
                    landing_slide=0;
                }
                return;
            }
            case 707:
            {
                if(velocity_x>12.0) {
                    velocity_x-=0.5;
                    if(velocity_x<12.0)velocity_x=12.0;
                }
                if(advance()) {
                    set_action_and_finalize(700);
                    return;
                }
                if(FRAME(0,3)) {
                    velocity_x=15.0;
                    effect(125,80*facing+position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    effect(126,position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    event(31);
                }
                if(sequence_index==1) {
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(facing));
                    }
                    if(sequence_time>30) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                return;
            }
            case 708:
            {
                if(sequence_index==2) {
                    landing();
                    velocity_x+=2.0;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                if(!static_cast<unsigned char>(sakuya_on_surface(this))&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                }
                if(sequence_index<2) {
                    velocity_y-=0.5;
                    if(static_cast<unsigned char>(crossed())) {
                        velocity_y=0.0;
                        acceleration_y=0.0;
                        position_y=sakuya_surface(this);
                        select_sequence(2);
                        return;
                    }
                }
                if(advance()) {
                    set_action_and_finalize(700);
                    return;
                }
                if(ENTRY(1)) {
                    velocity_x=-14.0;
                    velocity_y=4.0;
                    effect(125,position_x,position_y+80.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                    effect(126,position_x,position_y+80.0,static_cast<unsigned char>(-static_cast<unsigned char>(facing)),1);
                    event(31);
                }
                return;
            }
            // These count-three packets reserve four floats; the fourth stays unwritten.
            case 710:
            {
                landing();
                if(sequence_index==1&&sequence_time>90) {
                    next_sequence_block();
                    return;
                }
                ADVANCE_TO(700);
                if(!FRAME(0,7))return;
                dispatch_character_wave_handle(15);
                switch(g_battle_difficulty) {
                    case 3:
                    {
                        for(float i=0.0f;i<30.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=8.0f;
                            request[2]=0.0f;
                            spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<10.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=6.0f;
                            request[2]=0.0f;
                            spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<30.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=8.0f;
                            request[2]=0.0f;
                            spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 1:
                    {
                        for(float i=0.0f;i<20.0;i+=1.0) {
                            float request[4];
                            request[0]=i*18.0;
                            request[1]=8.0f;
                            request[2]=0.0f;
                            spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 0:
                    {
                        for(float i=0.0f;i<15.0;i+=1.0) {
                            float request[4];
                            request[0]=i*24.0;
                            request[1]=6.0f;
                            request[2]=0.0f;
                            spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                }
                return;
            }
            case 711:
            {
                if(sequence_index==4&&sequence_time>90) {
                    next_sequence_block();
                    return;
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(sequence_index<5&&velocity_y<0.0) {
                        velocity_y=0.0;
                        velocity_x=0.0;
                    }
                    if(static_cast<unsigned char>(crossed())) {
                        zero_motion();
                        position_y=sakuya_surface(this);
                        set_action_and_finalize(709);
                        return;
                    }
                }
                if(advance()) {
                    set_action_and_finalize(704);
                    acceleration_y=0.25f;
                    return;
                }
                if(ENTRY(1)) {
                    velocity_x=policy_x;
                    velocity_y=policy_y;
                    acceleration_y=policy_scale;
                }
                if(FRAME(3,7)) {
                    acceleration_y=0.0;
                    dispatch_character_wave_handle(15);
                    switch(g_battle_difficulty) {
                        case 3:
                        {
                            for(float i=0.0f;i<30.0;i+=1.0) {
                                float request[4];
                                request[0]=i*12.0;
                                request[1]=8.0f;
                                request[2]=0.0f;
                                spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            for(float i=0.0f;i<10.0;i+=1.0) {
                                float request[4];
                                request[0]=i*12.0;
                                request[1]=6.0f;
                                request[2]=0.0f;
                                spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            break;
                        }
                        case 2:
                        {
                            for(float i=0.0f;i<30.0;i+=1.0) {
                                float request[4];
                                request[0]=i*12.0;
                                request[1]=8.0f;
                                request[2]=0.0f;
                                spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            break;
                        }
                        case 1:
                        {
                            for(float i=0.0f;i<20.0;i+=1.0) {
                                float request[4];
                                request[0]=i*18.0;
                                request[1]=8.0f;
                                request[2]=0.0f;
                                spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            break;
                        }
                        case 0:
                        {
                            for(float i=0.0f;i<15.0;i+=1.0) {
                                float request[4];
                                request[0]=i*24.0;
                                request[1]=6.0f;
                                request[2]=0.0f;
                                spawn(900,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            break;
                        }
                    }
                }
                if(FRAME(5,1))acceleration_y=0.25f;
                return;
            }
            case 720:
            {
                landing();
                if(sequence_index==1&&sequence_time>=40)next_sequence_block();
                if(sequence_index==3&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(700);
                if(!ENTRY(3))return;
                dispatch_character_wave_handle(53);
                float request[3]= {
                    URAND(360),15.0f,4.0f
                };
                spawn(901,position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=15.0f;
                request[2]=5.0f;
                spawn(901,position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                request[1]=-15.0f;
                request[2]=6.0f;
                spawn(901,position_x,position_y+130.0,static_cast<unsigned char>(facing),1,request,3);
                float angle;
                switch(g_battle_difficulty) {
                    case 3:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=URAND(360);
                        for(float i=0.0f;i<8.0f;i+=1.0) {
                            request[0]=i*45.0+angle;
                            spawn(901,position_x,position_y+130.0,1,-1,request,3);
                        }
                        return;
                    }
                    case 2:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=URAND(360);
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            request[0]=i*60.0+angle;
                            spawn(901,position_x,position_y+130.0,1,-1,request,3);
                        }
                        return;
                    }
                    case 1:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=URAND(360);
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            request[0]=i*72.0+angle;
                            spawn(901,position_x,position_y+130.0,1,-1,request,3);
                        }
                        return;
                    }
                    case 0:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=URAND(360);
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            request[0]=i*90.0+angle;
                            spawn(901,position_x,position_y+130.0,1,-1,request,3);
                        }
                        return;
                    }
                }
                return;
            }
            case 721:
            {
                if(sequence_index==4&&sequence_time>60) {
                    next_sequence_block();
                    return;
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(sequence_index<5&&velocity_y<0.0) {
                        velocity_y=0.0;
                        velocity_x=0.0;
                    }
                    if(static_cast<unsigned char>(crossed())) {
                        zero_motion();
                        position_y=sakuya_surface(this);
                        set_action_and_finalize(709);
                        return;
                    }
                }
                if(work_short_0==1&&!(sequence_time%4)) {
                    float request[3];
                    switch(g_battle_difficulty) {
                        case 3:
                        if(work_float_1<10.0f) {
                            float dx=(opponent->position_x-position_x)*facing;
                            work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                double offset=i*15.0;
                                request[0]=offset+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn(901,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                        case 2:
                        if(work_float_1<8.0f) {
                            float dx=(opponent->position_x-position_x)*facing;
                            work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                request[0]=i*15.0+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn(901,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                        case 1:
                        if(work_float_1<6.0f) {
                            float dx=(opponent->position_x-position_x)*facing;
                            work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                request[0]=i*15.0+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn(901,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                        case 0:
                        if(work_float_1<4.0f) {
                            float dx=(opponent->position_x-position_x)*facing;
                            work_float_2=-sakuya_atan(opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                request[0]=i*15.0+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn(901,sakuya_cosine(-request[0])*100.0*facing+position_x,position_y+150.0+sakuya_sine(-request[0])*100.0,static_cast<unsigned char>(facing),1,request,3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                    }
                }
                if(advance()) {
                    set_action_and_finalize(704);
                    acceleration_y=0.25f;
                    return;
                }
                if(ENTRY(1)) {
                    velocity_x=policy_x;
                    velocity_y=policy_y;
                    acceleration_y=policy_scale;
                }
                if(FRAME(3,7)) {
                    acceleration_y=0.0;
                    dispatch_character_wave_handle(1);
                    work_short_0=1;
                }
                if(FRAME(5,1))acceleration_y=0.25f;
                return;
            }
            case 722:
            {
                if(!sequence_index||sequence_index==4)landing();
                if(ENTRY(2)) {
                    velocity_x=0.0;
                    velocity_y=0.0;
                }
                if(sequence_index==1&&sequence_time>=10) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    next_sequence_block();
                    if(facing==1) {
                        if(position_x>640.0)velocity_x=-250.0-URAND(450);
                        else velocity_x=URAND(450)+250.0;
                    }
                    else {
                        if(position_x>640.0)velocity_x=URAND(450)+250.0;
                        else velocity_x=-250.0-URAND(450);
                    }
                    velocity_y=30.0;
                    acceleration_y=0.25f;
                    dispatch_character_wave_handle(13);
                    return;
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        next_sequence_block();
                        zero_motion();
                        position_y=sakuya_surface(this);
                        return;
                    }
                }
                ADVANCE_TO(700);
                if(!sequence_time) {
                    if(ENTRY(3)) {
                        float request[3]= {
                            0.0f,0.0f,8.0f
                        };
                        spawn(813,position_x,position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        request[0]=10.0f;
                        request[2]=9.0f;
                        spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                        request[0]=-10.0f;
                        request[2]=10.0f;
                        spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    }
                    if(ENTRY(1)) {
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            float request[3]= {
                                0.0f,0.0f,i
                            };
                            spawn(813,position_x-8*facing,position_y+115.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                    }
                }
                return;
            }
            case 730:
            {
                landing();
                if(sequence_index==1) {
                    if(sequence_time==40) {
                        dispatch_character_wave_handle(53);
                        word_7a4=60;
                        opponent->color_mode=1;
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn(854,640.0f,480.0f,1,-2,request,3);
                    }
                    if(sequence_time>=100) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==4&&sequence_time>=75)next_sequence_block();
                ADVANCE_TO(700);
                if(!ENTRY(3))return;
                float request[3];
                request[0]=0.0f;
                switch(g_battle_difficulty) {
                    case 3:
                    {
                        request[2]=0.0f;
                        for(float i=0.0f;i<8.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            spawn(920,(URAND(200)+position_x)-100.0,(i*30.0+(position_y-20.0)+URAND(20))-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            spawn(920,(URAND(200)+position_x)-50.0,(i*30.0+(position_y-5.0)+URAND(20))-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 2:
                    {
                        request[2]=1.0f;
                        for(float i=0.0f;i<8.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            spawn(920,(URAND(200)+position_x)-100.0,(i*30.0+(position_y-20.0)+URAND(20))-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            spawn(920,(URAND(200)+position_x)-50.0,(i*30.0+(position_y-5.0)+URAND(20))-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 1:
                    {
                        request[2]=1.0f;
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            spawn(920,(URAND(200)+position_x)-100.0,(i*30.0+(position_y+10.0)+URAND(20))-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            spawn(920,(URAND(200)+position_x)-50.0,(i*30.0+(position_y+25.0)+URAND(20))-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                    case 0:
                    {
                        request[2]=1.0f;
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            double row=i*30.0;
                            spawn(920,(URAND(200)+position_x)-100.0,URAND(20)+(position_y+10.0+row)-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[1]=URAND(30)*static_cast<double>(0.1f)+3.0;
                            double row=i*30.0;
                            spawn(920,(URAND(200)+position_x)-50.0,(position_y+25.0+row+URAND(20))-10.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(55);
                return;
            }
            case 740:
            {
                landing();
                if(sequence_index==1) {
                    switch(g_battle_difficulty) {
                        case 3:
                        threshold=60;
                        break;
                        case 2:
                        threshold=70;
                        break;
                        case 1:
                        threshold=70;
                        break;
                        case 0:
                        threshold=70;
                        break;
                    }
                    if(sequence_time>=threshold) {
                        next_sequence_block();
                        dispatch_character_wave_handle(53);
                        word_7a4=60;
                        opponent->color_mode=1;
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn(854,640.0f,480.0f,1,-2,request,3);
                        return;
                    }
                }
                if(sequence_index==3) {
                    if(sequence_time>=60)next_sequence_block();
                    if(!(sequence_time%2)&&work_float_0<20.0f) {
                        float mode;
                        switch(g_battle_difficulty) {
                            case 3:
                            mode=0.0f;
                            break;
                            case 2:
                            mode=1.0f;
                            break;
                            case 1:
                            mode=1.0f;
                            break;
                            case 0:
                            mode=2.0f;
                            break;
                        }
                        float request[3];
                        request[0]=work_float_0*18.0;
                        request[1]=3.0f;
                        request[2]=mode;
                        {
                            spawn(930,sakuya_cosine(180.0-request[0])*350.0*facing+opponent->position_x,sakuya_sine(180.0-request[0])*350.0+opponent->position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                        }
                        dispatch_character_wave_handle(0);
                        switch(g_battle_difficulty) {
                            case 2:
                            case 3:
                            {
                                request[0]=work_float_0*18.0+9.0;
                                request[1]=3.0f;
                                request[2]=mode;
                                spawn(930,sakuya_cosine(180.0-request[0])*400.0*facing+opponent->position_x,sakuya_sine(180.0-request[0])*400.0+opponent->position_y+100.0,static_cast<unsigned char>(facing),1,request,3);
                                break;
                            }
                        }
                        work_float_0+=1.0;
                    }
                }
                if(sequence_index==4&&sequence_time>=8)next_sequence_block();
                ADVANCE_TO(700);
                return;
            }
            case 770:
            {
                ADVANCE_TO(700);
                if(!FRAME(0,7))return;
                byte_655=1;
                finalize(-1);
                texture(2,-1);
                copy_action_word();
                control_step=0;
                control_phase=1;
                control_word_1=0;
                control_delay=0;
                control_word_0=0;
                event(23);
                return;
            }
            case 795:
            {
                if(!sequence_index) {
                    velocity_y-=static_cast<double>(0.3f);
                    if(static_cast<unsigned char>(crossed())) {
                        event(30);
                        select_sequence(1);
                        position_y=sakuya_surface(this);
                        zero_motion();
                        return;
                    }
                }
                ADVANCE_TO(700);
                return;
            }
            case 797:
            {
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(crossed())) {
                        event(30);
                        select_sequence(3);
                        position_x=480.0f;
                        position_y=sakuya_surface(this);
                        zero_motion();
                        return;
                    }
                }
                ADVANCE_TO(0);
                return;
            }
            case 798:
            {
                if(sequence_index==1&&sequence_time>=60) {
                    next_sequence_block();
                    return;
                }
                if(advance()) {
                    set_action_and_finalize(700);
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==1)) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn(813,position_x,position_y,static_cast<unsigned char>(facing),1,request,3);
                    dispatch_character_wave_handle(13);
                }
                return;
            }
            default:
            common_update();
            return;
        }
        advance();
    }
}
