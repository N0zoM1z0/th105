#include <stddef.h>
#include "engine/BattleMath.hpp"

namespace th105 {
class AyaActionStateView;
float __fastcall aya_surface(AyaActionStateView *);
int __fastcall aya_on_surface(AyaActionStateView *);
extern int g_battle_difficulty;

class AyaActionScratch {
public:
    void reset();
    void set_oriented_components(float, float);
};

struct AyaPeerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x10];
    signed char facing;
    unsigned char pad_105[0x387];
    short time_stop;
};

class AyaActionStateView {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void set_action_and_finalize(int action_id);
    virtual void select_sequence(int sequence_index);
    virtual void set_sequence_frame(int frame_index);
    virtual void next_sequence_block();

    void dispatch_action_state_vslot28();
    void dispatch_character_wave_handle(unsigned);
    unsigned char landing();
    unsigned char advance();
    int crossed();
    void zero_motion();
    void effect(int, float, float, unsigned char, int);
    int spawn(int, float, float, signed char, int, const void *, int);
    signed char x_boundary();
    void layout(float);
    void event(unsigned);
    void copy_action_word();
    void finalize(int);
    void sequence_window(signed char, int, int);
    void texture(signed char, short);
    void counter(short, int);
    void secondary_cycle();
    int charge_card_gauge(int);
    void flip();
    unsigned char directional(int);
    void common_update();
    signed char shared_first(signed char, float);
    signed char shared_second(signed char, float);

    unsigned char pad_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char pad_105[0x27];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x20];
    AyaActionStateView *owner_fighter;
    unsigned char pad_16c[0x4];
    AyaPeerView *opponent;
    unsigned char pad_174[0x8];
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    unsigned char pad_184[0x2];
    short hit_stop;
    unsigned char pad_188[0x2f6];
    unsigned char landing_slide;
    unsigned char pad_47f[0x3];
    short spirit;
    unsigned char pad_484[0x6];
    short pending_time_stop;
    unsigned char pad_48c[0x1c];
    short melee_invulnerable_time;
    unsigned char pad_4aa[0x2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char pad_4b0[0x8];
    int weather;
    unsigned char pad_4bc[0x14a];
    signed char skill_level_2;
    signed char skill_level_3;
    signed char skill_level_4;
    signed char skill_level_5;
    signed char skill_level_6;
    unsigned char pad_60b[0x3];
    signed char skill_level_10;
    unsigned char pad_60f[0x46];
    unsigned char byte_655;
    unsigned char pad_656[0x5e];
    int input_horizontal;
    int input_vertical;
    unsigned int input_a;
    unsigned int input_b;
    unsigned int input_c;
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
    unsigned char pad_748[0x4];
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
};

#define AYA_ASSERT_OFFSET(type, field, expected) \
    typedef char aya_assert_offset_##type##_##field[(offsetof(type, field) == (expected)) ? 1 : -1]

AYA_ASSERT_OFFSET(AyaPeerView, position_x, 0x0ec);
AYA_ASSERT_OFFSET(AyaPeerView, position_y, 0x0f0);
AYA_ASSERT_OFFSET(AyaPeerView, facing, 0x104);
AYA_ASSERT_OFFSET(AyaPeerView, time_stop, 0x48c);

AYA_ASSERT_OFFSET(AyaActionStateView, position_x, 0x0ec);
AYA_ASSERT_OFFSET(AyaActionStateView, position_y, 0x0f0);
AYA_ASSERT_OFFSET(AyaActionStateView, velocity_x, 0x0f4);
AYA_ASSERT_OFFSET(AyaActionStateView, velocity_y, 0x0f8);
AYA_ASSERT_OFFSET(AyaActionStateView, acceleration_y, 0x100);
AYA_ASSERT_OFFSET(AyaActionStateView, facing, 0x104);
AYA_ASSERT_OFFSET(AyaActionStateView, rotation_z, 0x12c);
AYA_ASSERT_OFFSET(AyaActionStateView, current_action, 0x13c);
AYA_ASSERT_OFFSET(AyaActionStateView, sequence_index, 0x13e);
AYA_ASSERT_OFFSET(AyaActionStateView, frame_index, 0x140);
AYA_ASSERT_OFFSET(AyaActionStateView, frame_timer, 0x142);
AYA_ASSERT_OFFSET(AyaActionStateView, sequence_time, 0x144);
AYA_ASSERT_OFFSET(AyaActionStateView, owner_fighter, 0x168);
AYA_ASSERT_OFFSET(AyaActionStateView, opponent, 0x170);
AYA_ASSERT_OFFSET(AyaActionStateView, skill_index, 0x17c);
AYA_ASSERT_OFFSET(AyaActionStateView, collision_result, 0x180);
AYA_ASSERT_OFFSET(AyaActionStateView, hit_stop, 0x186);
AYA_ASSERT_OFFSET(AyaActionStateView, landing_slide, 0x47e);
AYA_ASSERT_OFFSET(AyaActionStateView, spirit, 0x482);
AYA_ASSERT_OFFSET(AyaActionStateView, pending_time_stop, 0x48a);
AYA_ASSERT_OFFSET(AyaActionStateView, melee_invulnerable_time, 0x4a8);
AYA_ASSERT_OFFSET(AyaActionStateView, bullet_invulnerable_time, 0x4ac);
AYA_ASSERT_OFFSET(AyaActionStateView, graze_time, 0x4ae);
AYA_ASSERT_OFFSET(AyaActionStateView, weather, 0x4b8);
AYA_ASSERT_OFFSET(AyaActionStateView, skill_level_2, 0x606);
AYA_ASSERT_OFFSET(AyaActionStateView, skill_level_3, 0x607);
AYA_ASSERT_OFFSET(AyaActionStateView, skill_level_4, 0x608);
AYA_ASSERT_OFFSET(AyaActionStateView, skill_level_5, 0x609);
AYA_ASSERT_OFFSET(AyaActionStateView, skill_level_6, 0x60a);
AYA_ASSERT_OFFSET(AyaActionStateView, skill_level_10, 0x60e);
AYA_ASSERT_OFFSET(AyaActionStateView, byte_655, 0x655);
AYA_ASSERT_OFFSET(AyaActionStateView, input_horizontal, 0x6b4);
AYA_ASSERT_OFFSET(AyaActionStateView, input_vertical, 0x6b8);
AYA_ASSERT_OFFSET(AyaActionStateView, input_a, 0x6bc);
AYA_ASSERT_OFFSET(AyaActionStateView, input_b, 0x6c0);
AYA_ASSERT_OFFSET(AyaActionStateView, input_c, 0x6c4);
AYA_ASSERT_OFFSET(AyaActionStateView, input_d, 0x6c8);
AYA_ASSERT_OFFSET(AyaActionStateView, fighter_category, 0x72c);
AYA_ASSERT_OFFSET(AyaActionStateView, work_short_0, 0x730);
AYA_ASSERT_OFFSET(AyaActionStateView, work_short_1, 0x732);
AYA_ASSERT_OFFSET(AyaActionStateView, work_short_2, 0x734);
AYA_ASSERT_OFFSET(AyaActionStateView, work_short_3, 0x736);
AYA_ASSERT_OFFSET(AyaActionStateView, work_short_4, 0x738);
AYA_ASSERT_OFFSET(AyaActionStateView, work_float_0, 0x73c);
AYA_ASSERT_OFFSET(AyaActionStateView, work_float_1, 0x740);
AYA_ASSERT_OFFSET(AyaActionStateView, work_float_2, 0x744);
AYA_ASSERT_OFFSET(AyaActionStateView, work_float_4, 0x74c);
AYA_ASSERT_OFFSET(AyaActionStateView, work_flag_0, 0x750);
AYA_ASSERT_OFFSET(AyaActionStateView, work_flag_1, 0x751);
AYA_ASSERT_OFFSET(AyaActionStateView, control_word_0, 0x764);
AYA_ASSERT_OFFSET(AyaActionStateView, control_word_1, 0x766);
AYA_ASSERT_OFFSET(AyaActionStateView, control_delay, 0x768);
AYA_ASSERT_OFFSET(AyaActionStateView, control_phase, 0x76a);
AYA_ASSERT_OFFSET(AyaActionStateView, control_step, 0x76c);
AYA_ASSERT_OFFSET(AyaActionStateView, default_center_x, 0x7a0);
AYA_ASSERT_OFFSET(AyaActionStateView, default_center_y, 0x7a2);
#undef AYA_ASSERT_OFFSET

#define URAND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define JITTER_ANGLE(p,opposite) do {if(opposite)(p)[0]=static_cast<float>(URAND(40)*static_cast<double>(0.1f)+(work_float_1+180.0)-2.0);else(p)[0]=static_cast<float>(URAND(40)*static_cast<double>(0.1f)+work_float_1-2.0);}while(0)
#define WIDE_ANGLE(p,opposite) do {if(opposite)(p)[0]=static_cast<float>(URAND(30)+(work_float_1+180.0)-15.0);else(p)[0]=static_cast<float>(URAND(30)+work_float_1-15.0);}while(0)
#define ORBIT_SPAWN(p,radius,range,offset) do {spawn(903,static_cast<float>((URAND(range)+(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-(p)[0]))*(radius)*facing+position_x))-(offset)),static_cast<float>((URAND(range)+(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-(p)[0]))*(radius)+(position_y+100.0)))-(offset)),facing,1,p,3);}while(0)
#define MOTION reinterpret_cast<AyaActionScratch *>(reinterpret_cast<unsigned char *>(this)+4)
#define ENTRY(n) (sequence_time==0&&frame_timer==0&&frame_index==0&&sequence_index==(n))
#define FRAME(n,f) (sequence_index==(n)&&frame_timer==0&&frame_index==(f))
#define ADVANCE_TO(n) do {if(advance())set_action_and_finalize(n);}while(0)
#define CHOOSE_FOLLOWUP(up) do {if(facing*input_horizontal>0){if(input_vertical<0)work_short_0=1;if(input_vertical>0)work_short_0=(up)?-1:0;if(!input_vertical)work_short_0=0;}if(!input_horizontal){if(input_vertical<0)work_short_0=2;if(input_vertical>0)work_short_0=(up)?-2:0;if(!input_vertical)work_short_0=0;}if(facing*input_horizontal<0){facing=-facing;if(input_vertical<0)work_short_0=1;if(input_vertical>0)work_short_0=(up)?-1:0;if(!input_vertical)work_short_0=0;}}while(0)
#define AIM_SHORT() do {float dx=static_cast<float>((static_cast<double>(opponent->position_x)-position_x)*facing);work_short_2=static_cast<short>(-static_cast<int>(atan2_degrees(opponent->position_y-position_y,dx)));}while(0)
#define SMOKE(dir) do {effect(124,static_cast<float>((position_x+50.0)-static_cast<float>(mt19937_next_u32()%100u)),static_cast<float>(static_cast<float>(mt19937_next_u32()%200u)+position_y),(dir),1);}while(0)

void AyaActionStateView::dispatch_action_state_vslot28() {
default_center_x=0;default_center_y=101;
if(current_action>149&&current_action<159&&!work_flag_1){
 work_flag_1=1;
 if(current_action>149&&current_action<154)spawn(998,57*facing+position_x,position_y+94.0,facing,1,0,0);
 if(current_action>153&&current_action<158)spawn(998,57*facing+position_x,position_y+60.0,facing,1,0,0);
 if(current_action==158)spawn(998,57*facing+position_x,position_y+100.0,facing,1,0,0);
}
if(hit_stop||opponent->time_stop)return;

switch(current_action){
case 0:{landing();if(velocity_x==0.0)landing_slide=0;if (!landing_slide) { zero_motion(); break; } if (velocity_x > 0.0f) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) { zero_motion(); landing_slide = 0; } } if (velocity_x < 0.0f) { velocity_x = static_cast<float>(velocity_x + 0.5); if (velocity_x > 0.0f) { zero_motion(); landing_slide = 0; break; } } break;}

case 1:{
 landing();
 if(!landing_slide)zero_motion();
 else{
  if(velocity_x>0.0){velocity_x-=0.5;if(velocity_x<0.0){zero_motion();landing_slide=0;}}
  if(velocity_x<0.0){velocity_x+=0.5;if(velocity_x>0.0){zero_motion();landing_slide=0;}}
 }
 if(advance()&&!frame_index)set_action_and_finalize(2);return;
}

case 2:{landing();if (!landing_slide) { zero_motion(); break; } if (velocity_x > 0.0f) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) { zero_motion(); landing_slide = 0; } } if (velocity_x < 0.0f) { velocity_x = static_cast<float>(velocity_x + 0.5); if (velocity_x > 0.0f) { zero_motion(); landing_slide = 0; break; } } break;}

case 3:{
 landing();
 if(!landing_slide)zero_motion();
 else{
  if(velocity_x>0.0){velocity_x-=0.5;if(velocity_x<0.0){zero_motion();landing_slide=0;}}
  if(velocity_x<0.0){velocity_x+=0.5;if(velocity_x>0.0){zero_motion();landing_slide=0;}}
 }
 if(advance()&&!frame_index)set_action_and_finalize(0);return;
}

case 4:{landing();velocity_x=5.5f;break;}

case 5:{landing();velocity_x=-5.5f;break;}

case 6:{
 if(!sequence_index){landing();if(!sequence_index&&!landing_slide)zero_motion();}
 if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=aya_surface(this);zero_motion();return;}}
 advance();if(!(!frame_timer&&!frame_index&&sequence_index==1))return;
 velocity_x=0.0;velocity_y=18.0;acceleration_y=0.75f;landing_slide=0;return;
}

case 7:{
 if(!sequence_index){landing();if(!sequence_index&&!landing_slide)zero_motion();}
 if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=aya_surface(this);zero_motion();return;}}
 advance();if(!(!frame_timer&&!frame_index&&sequence_index==1))return;
 velocity_x=8.0;velocity_y=18.0;acceleration_y=0.75f;landing_slide=0;return;
}

case 8:{
 if(!sequence_index){landing();if(!sequence_index&&!landing_slide)zero_motion();}
 if(sequence_index>0){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=aya_surface(this);zero_motion();return;}}
 advance();if(!(!frame_timer&&!frame_index&&sequence_index==1))return;
 velocity_x=-8.0;velocity_y=18.0;acceleration_y=0.75f;landing_slide=0;return;
}

case 9:{if(acceleration_y==0.0f)acceleration_y=0.6f;velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=aya_surface(this);zero_motion();return;}break;}

case 10:{landing();zero_motion();if(advance()){if(!input_vertical)set_action_and_finalize(0);else set_action_and_finalize(2);}return;}

case 197:{
 if((!sequence_index&&frame_index<=4)||sequence_index==2)landing();
 if(!frame_timer&&frame_index==5)spawn(990,position_x,position_y,facing,1,0,0);
 if(sequence_index<2)velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){position_y=aya_surface(this);zero_motion();select_sequence(2);return;}
 if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
 if(sequence_index==2&&frame_index==2&&!frame_timer){if(position_x>opponent->position_x)facing=-1;if(position_x<opponent->position_x)facing=1;}
 if(sequence_index==0&&frame_index==5&&!frame_timer){velocity_y=4.8f;velocity_x=15.0;acceleration_y=0.4f;}return;
}

case 198:{
 if((!sequence_index&&frame_index<=4)||sequence_index==2)landing();
 if(!frame_timer&&frame_index==5)spawn(990,position_x,position_y,facing,1,0,0);
 if(sequence_index<2)velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){position_y=aya_surface(this);zero_motion();select_sequence(2);return;}
 if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
 if(sequence_index==2&&frame_index==2&&!frame_timer){if(position_x>opponent->position_x)facing=-1;if(position_x<opponent->position_x)facing=1;}
 if(sequence_index==0&&frame_index==5&&!frame_timer){velocity_y=4.8f;velocity_x=-15.0;acceleration_y=0.4f;}return;
}

case 199:{
 landing();if(!frame_timer&&frame_index==5)spawn(990,position_x,position_y,facing,1,0,0);
 if(advance()){if(fighter_category==2){set_action_and_finalize(700);melee_invulnerable_time=3;bullet_invulnerable_time=3;return;}set_action_and_finalize(0);if(input_vertical>0)set_action_and_finalize(1);}
 if(sequence_index==0&&frame_index==17&&!frame_timer){if(position_x>opponent->position_x)facing=-1;if(position_x<opponent->position_x)facing=1;}return;
}

case 200:{
 landing();landing_slide=1;if(velocity_x>10.0){velocity_x-=0.5;if(velocity_x<10.0)velocity_x=10.0;}advance();
 if(sequence_index==1){if(!(sequence_time%5)){SMOKE(facing);}if(input_vertical<0){if(input_horizontal*facing>0)set_action_and_finalize(212);else set_action_and_finalize(211);return;}++work_short_0;if((input_horizontal*facing<=0&&work_short_0>5)||work_short_0>45){set_action_and_finalize(204);return;}}
 if(ENTRY(1)){velocity_x=18.5;effect(125,80*facing+position_x,position_y+80.0,facing,1);effect(126,position_x,position_y+80.0,facing,1);event(31);}return;
}

case 201:{
 if(!sequence_index||sequence_index==3)landing();
 if(sequence_index==3){velocity_x+=2.0;if(velocity_x>0.0)velocity_x=0.0;}
 if(!static_cast<unsigned char>(aya_on_surface(this))&&!(sequence_time%5)){SMOKE(static_cast<unsigned char>(-facing));}
 if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0;position_y=aya_surface(this);select_sequence(3);return;}}
 if(advance()){set_action_and_finalize(0);velocity_x=0.0;return;}
 if(ENTRY(1)&&!work_short_0){work_short_0=1;velocity_x=-17.0;velocity_y=3.5;acceleration_y=0.75f;effect(125,position_x,position_y+80.0,static_cast<unsigned char>(-facing),1);effect(126,position_x,position_y+80.0,static_cast<unsigned char>(-facing),1);event(31);}return;
}

case 202:{
 velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){ zero_motion(); position_y = aya_surface(this); set_action_and_finalize(10); return; }
 if(sequence_index==1&&!(sequence_time%5)){SMOKE(facing);}advance();
 if(!sequence_index&&frame_index==2&&!frame_timer){work_short_0=0;velocity_x=12.0;velocity_y=4.0;acceleration_y=0.45f;effect(125,80*facing+position_x,position_y+110.0,facing,1);effect(126,position_x,position_y+110.0,facing,1);event(31);}
 if(ENTRY(2))flip();return;
}

case 203:{
 velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){ zero_motion(); position_y = aya_surface(this); set_action_and_finalize(10); return; }
 if(sequence_index==1&&!(sequence_time%5)){SMOKE(static_cast<unsigned char>(-facing));}advance();
 if(!sequence_index&&frame_index==3&&!frame_timer){velocity_x=-12.0;velocity_y=4.0;acceleration_y=0.45f;effect(125,position_x,position_y+120.0,static_cast<unsigned char>(-facing),1);effect(126,position_x,position_y+120.0,static_cast<unsigned char>(-facing),1);event(31);}if(ENTRY(2))flip();return;
}

case 204:{landing();velocity_x-=1.5;if(velocity_x<0.0){velocity_x=0.0;landing_slide=0;}if(advance()){set_action_and_finalize(0);landing_slide=0;}return;}

case 208:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=0.0;velocity_y=22.5;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 209:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=10.0;velocity_y=18.0;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 210:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=-10.0;velocity_y=18.0;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 211:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=3.0;velocity_y=18.0;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 212:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=12.0;velocity_y=18.0;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 214:{
 if(advance()){set_action_and_finalize(9);return;}
 if(ENTRY(6)){set_action_and_finalize(9);return;}
 if(ENTRY(1))event(31);
 if(input_vertical>0){
  if(input_horizontal*facing>0)work_short_1=-45;
  else if(input_horizontal*facing<0)work_short_1=-135;
  else work_short_1=-90;
 }else if(input_vertical<0){
  if(input_horizontal*facing>0)work_short_1=45;
  else if(input_horizontal*facing<0)work_short_1=135;
  else work_short_1=90;
 }else{
  if(input_horizontal*facing>0)work_short_1=0;
  else if(input_horizontal*facing<0)work_short_1=180;
 }
 if(sequence_index==5||sequence_index==6)velocity_y-=acceleration_y;
 if(sequence_index>0&&sequence_index<5){
  ++work_short_3;work_short_2=static_cast<short>(work_short_1-static_cast<int>(work_float_1));
  if(work_short_2>180)work_short_2-=360;
  if(work_short_2<-180)work_short_2+=360;
  if(work_short_2>0){if(!weather)work_float_1+=2.0;else work_float_1+=1.0;}
  if(work_short_2<0){if(!weather)work_float_1-=2.0;else work_float_1-=1.0;}
  velocity_x=lookup_orientation_cosine_quantized_abs(work_float_1)*work_float_0;
  velocity_y=lookup_orientation_sine_quantized_abs(work_float_1)*work_float_0;
  if(position_y>680.0&&velocity_y>0.0)velocity_y=0.0;
  work_float_0+=static_cast<double>(0.3f);if(work_float_0>12.0)work_float_0=12.0;
  if(!weather)counter(5,1);else counter(10,1);
  rotation_z=-work_float_1;if(velocity_x<0.0f)rotation_z=180.0-work_float_1;
  if(velocity_x<0.0f&&sequence_index==1)select_sequence(3);
  if(velocity_x>=0.0f&&sequence_index==3)select_sequence(1);
  if(velocity_x<0.0f&&sequence_index==2)select_sequence(4);
  if(velocity_x>=0.0f&&sequence_index==4)select_sequence(2);
  if(sequence_time%5==1){effect(125,static_cast<float>(lookup_orientation_cosine_quantized_abs(work_float_1)*100.0*facing+position_x),static_cast<float>(lookup_orientation_sine_quantized_abs(work_float_1)*100.0+position_y+100.0),facing,1);}
  if((!input_d&&work_short_3>10)||spirit<=0){
   if((!input_d&&work_short_3>10)||spirit<=0){
    MOTION->reset();
    if(sequence_index==1||sequence_index==2){
     if(facing==1){if(position_x>opponent->position_x){facing=-1;velocity_x=-velocity_x;select_sequence(6);}else select_sequence(5);}
     else if(position_x<opponent->position_x){facing=-facing;velocity_x=-velocity_x;select_sequence(6);}else select_sequence(5);
    }
    if(sequence_index==3||sequence_index==4){
     if(facing==1){if(position_x>opponent->position_x){facing=-1;velocity_x=-velocity_x;select_sequence(5);}else select_sequence(6);}
     else if(position_x<opponent->position_x){facing=-facing;velocity_x=-velocity_x;select_sequence(5);}
     else select_sequence(6);
    }return;
   }
  }
 }
 if(static_cast<unsigned char>(crossed())){
  position_y=aya_surface(this);velocity_y=0.0;acceleration_y=0.0;
  if(sequence_index<5){MOTION->reset();set_action_and_finalize(215);return;}
  set_action_and_finalize(10);zero_motion();return;
 }return;
}

case 215:{landing();if(velocity_x>0.0){velocity_x-=0.75;if(velocity_x<0.0)velocity_x=0.0;}if(velocity_x<0.0){velocity_x+=0.75;if(velocity_x>0.0)velocity_x=0.0;}ADVANCE_TO(0);return;}

case 220:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=0.0;velocity_y=22.5;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 221:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=10.0;velocity_y=18.0;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 222:{
 if(!sequence_index)landing();if(static_cast<unsigned char>(crossed())){ set_action_and_finalize(10); position_y = aya_surface(this); zero_motion(); return; }
 if(static_cast<unsigned char>(aya_on_surface(this))||velocity_y>0.0)graze_time=2;
 if(sequence_index>0){velocity_y-=acceleration_y;if(velocity_y<-20.0)velocity_y=-20.0;}
 if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
 advance();if(!ENTRY(1))return;velocity_x=-10.0;velocity_y=18.0;acceleration_y=0.85f;landing_slide=0;effect(63,position_x,position_y,facing,1);return;
}

case 223:{
 landing();landing_slide=1;advance();
 if(sequence_index==1){if(!(sequence_time%5)){SMOKE(facing);}++work_short_0;if((input_horizontal*facing<=0&&work_short_0>15)||work_short_0>45){set_action_and_finalize(204);return;}}
 if(ENTRY(1)){velocity_x=7.0;effect(125,80*facing+position_x,position_y+80.0,facing,1);effect(126,position_x,position_y+80.0,facing,1);event(31);}return;
}

case 224:{
 if(!sequence_index||sequence_index==3)landing();
 if(sequence_index==3){velocity_x+=2.0;if(velocity_x>0.0)velocity_x=0.0;}
 if(!static_cast<unsigned char>(aya_on_surface(this))&&!(sequence_time%5)){SMOKE(static_cast<unsigned char>(-facing));}
 if(sequence_index<3){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){velocity_y=0.0;position_y=aya_surface(this);select_sequence(3);return;}}
 if(advance()){set_action_and_finalize(0);velocity_x=0.0;return;}
 if(ENTRY(1)&&!work_short_0){work_short_0=1;velocity_x=-17.0;velocity_y=4.0;acceleration_y=0.75f;effect(125,position_x,position_y+80.0,static_cast<unsigned char>(-facing),1);effect(126,position_x,position_y+80.0,static_cast<unsigned char>(-facing),1);event(31);}return;
}

case 225:{
 velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){ zero_motion(); position_y = aya_surface(this); set_action_and_finalize(10); return; }
 if(sequence_index==2&&!(sequence_time%5)){SMOKE(static_cast<unsigned char>(-facing));}ADVANCE_TO(9);
 if(ENTRY(1)){velocity_x=-12.0;velocity_y=4.0;acceleration_y=0.45f;effect(125,position_x,position_y+120.0,static_cast<unsigned char>(-facing),1);effect(126,position_x,position_y+120.0,static_cast<unsigned char>(-facing),1);event(31);}return;
}

case 226:{
 velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){ zero_motion(); position_y = aya_surface(this); set_action_and_finalize(10); return; }
 if(sequence_index==1&&!(sequence_time%5)){SMOKE(facing);}ADVANCE_TO(9);
 if(ENTRY(1)){work_short_0=0;velocity_x=12.0;velocity_y=4.0;acceleration_y=0.45f;effect(125,80*facing+position_x,position_y+110.0,facing,1);effect(126,position_x,position_y+110.0,facing,1);event(31);}
 if(ENTRY(2))flip();return;
}

case 300:{landing();if(directional(0))return;if(landing_slide){velocity_x-=0.5;if(velocity_x<0.0){velocity_x=0.0;landing_slide=0;}}ADVANCE_TO(0);if(!frame_timer&&frame_index==2){event(27);landing_slide=0;}return;}

case 301:{landing();if(directional(0))return;if(landing_slide){velocity_x-=0.5;if(velocity_x<0.0){velocity_x=0.0;landing_slide=0;}}ADVANCE_TO(0);if(!frame_timer&&frame_index==3){velocity_x=10.0;event(27);landing_slide=0;}if(frame_index>3){velocity_x-=1.0;if(velocity_x<0.0)velocity_x=0.0;}return;}

case 302:{
 landing();if(directional(1))return;if(frame_index<4&&!input_a)work_flag_0=0;
 if(!sequence_index){if(velocity_x>0.0)velocity_x-=1.5;if(velocity_x<0.0)velocity_x=0.0;if(!frame_timer){if(frame_index==4)velocity_x=15.5;if(!frame_timer&&frame_index==6)event(27);}}
 if(sequence_index==1){if(velocity_x>0.0)velocity_x-=1.5;if(velocity_x<0.0)velocity_x=0.0;if(!frame_timer){if(frame_index==1)velocity_x=25.0;if(!frame_timer&&frame_index==3)event(27);}}
 ADVANCE_TO(0);if(ENTRY(1))set_action_and_finalize(0);
 if(FRAME(0,4)&&work_flag_0==1){effect(62,7*facing+position_x,position_y+180.0,facing,1);next_sequence_block();}return;
}

case 303:{landing();if(directional(0))return;if(static_cast<signed char>(landing_slide)>0){velocity_x-=static_cast<double>(0.6f);if(velocity_x<0.0){velocity_x=0.0;landing_slide=0;}}ADVANCE_TO(2);if(!frame_timer&&frame_index==2)event(27);return;}

case 304:{
 landing();if(directional(1))return;if(frame_index<4&&!input_a)work_flag_0=0;
 if(advance()||ENTRY(1)){set_action_and_finalize(2);return;}
 if(!sequence_index){
  if(!frame_timer&&frame_index==3){if(work_flag_0==1){next_sequence_block();effect(62,64*facing+position_x,position_y+108.0,facing,1);return;}velocity_x=10.0;event(28);}
  if(!frame_timer&&frame_index==5)velocity_x=5.0;
  if(frame_index>=5){velocity_x-=0.75;if(velocity_x<0.0)velocity_x=0.0;}
 }
 if(sequence_index==1){if(!frame_timer){if(frame_index==1){velocity_x=20.0;event(28);}if(!frame_timer&&frame_index==3)velocity_x=10.0;}if(frame_index>=3){velocity_x-=0.75;if(velocity_x<0.0)velocity_x=0.0;}}return;
}

case 305:{landing();if(directional(1))return;velocity_x-=0.75;if(velocity_x<0.0)velocity_x=0.0;ADVANCE_TO(0);if(!frame_timer&&frame_index==3)event(27);return;}

case 306:{velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=aya_surface(this);zero_motion();return;}ADVANCE_TO(9);if(!frame_timer&&frame_index==2)event(27);return;}

case 307:{velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=aya_surface(this);zero_motion();return;}ADVANCE_TO(9);if(frame_index>2&&frame_index<8){MOTION->set_oriented_components(-20.0f,work_float_0);work_float_0-=1.5;if(work_float_0<6.0)work_float_4=6.0;}if(!frame_timer){if(frame_index==3)event(28);if(!frame_timer&&frame_index==8)acceleration_y=0.6f;}return;}

case 308:{if(sequence_index==2)landing();if(static_cast<unsigned char>(crossed())&&sequence_index<2){select_sequence(2);position_y=aya_surface(this);zero_motion();return;}ADVANCE_TO(0);if(FRAME(0,4)){dispatch_character_wave_handle(14);velocity_x=6.0;velocity_y=-18.0;}return;}

case 309:{if(!sequence_index){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);position_y=aya_surface(this);zero_motion();return;}}ADVANCE_TO(0);if(ENTRY(1))set_action_and_finalize(9);if(!sequence_index&&!frame_timer){if(frame_index==3){event(29);velocity_y=7.5;acceleration_y=0.75f;}if(!frame_timer&&frame_index==7)acceleration_y=0.5f;}return;}

case 310:{
 if(collision_result&&++work_short_0>5){collision_result=0;work_short_0=0;}
 if(sequence_index==1){if(!sequence_time)velocity_x=15.0;if(!(sequence_time%8))event(27);if(collision_result&&++work_short_0>5){collision_result=0;work_short_0=0;}if(sequence_time>30){next_sequence_block();velocity_y=6.0;velocity_x*=0.5;}}
 if(sequence_index==2){velocity_y-=acceleration_y;if(velocity_y+position_y<=aya_surface(this)&&velocity_y<0.0){velocity_y=0.0;position_y=aya_surface(this);set_action_and_finalize(9);return;}}
 ADVANCE_TO(9);return;
}

case 320:{landing();if(directional(0))return;if(landing_slide){velocity_x-=0.5;if(velocity_x<0.0){velocity_x=0.0;landing_slide=0;}}ADVANCE_TO(0);if(!frame_timer&&frame_index==2){event(27);landing_slide=0;}return;}

case 321:{landing();if(directional(0))return;if(landing_slide){velocity_x-=0.5;if(velocity_x<0.0){velocity_x=0.0;landing_slide=0;}}ADVANCE_TO(0);if(!frame_timer&&frame_index==3){velocity_x=10.0;event(27);landing_slide=0;}if(frame_index>3){velocity_x-=1.0;if(velocity_x<0.0)velocity_x=0.0;}return;}

case 322:{landing();if(directional(1))return;if(!sequence_index){if(velocity_x>0.0)velocity_x-=1.5;if(velocity_x<0.0)velocity_x=0.0;if(!frame_timer){if(frame_index==4)velocity_x=15.5;if(!frame_timer&&frame_index==6)event(27);}}ADVANCE_TO(0);return;}

case 400:{
 landing();if(sequence_index<2&&!input_b)work_flag_0=0;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}

 if(!sequence_index){
  if(!frame_timer&&frame_index==3&&work_flag_0==1){next_sequence_block();effect(62,position_x+0.0,position_y+216.0,facing,1);return;}
  if(!frame_timer&&frame_index==4){charge_card_gauge(10);AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;counter(200,45);collision_result=1;
   float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
   spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
  }
 }
 if(FRAME(1,2)){charge_card_gauge(30);AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;counter(200,45);collision_result=1;
  float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
  spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2+15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2-15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
 }return;
}

case 401:{
 landing();if(sequence_index<2&&!input_b)work_flag_0=0;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}

 if(!sequence_index){
  if(!frame_timer&&frame_index==3&&work_flag_0==1){next_sequence_block();effect(62,position_x+0.0,position_y+216.0,facing,1);return;}
  if(!frame_timer&&frame_index==4){AIM_SHORT();if(work_short_2<-60)work_short_2=-60;if(work_short_2>-30)work_short_2=-30;counter(200,45);collision_result=1;charge_card_gauge(10);
   float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
   spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
  }
 }
 if(FRAME(1,2)){AIM_SHORT();if(work_short_2>-30)work_short_2=-30;if(work_short_2<-60)work_short_2=-60;counter(200,45);collision_result=1;charge_card_gauge(30);
  float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
  spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2+15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2-15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,83*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
 }return;
}

case 402:{landing();ADVANCE_TO(2);if(!frame_timer&&frame_index==4){dispatch_character_wave_handle(1);charge_card_gauge(30);collision_result=1;counter(200,45);float packet[3]={0.0f,20.0f,0.0f};spawn(807,100*facing+position_x,position_y+70.0,facing,1,packet,3);}return;}

case 404:{
 if(sequence_index==2)landing();if(sequence_index<2&&!input_b)work_flag_0=0;
 if((!sequence_index&&frame_index>6)||(sequence_index==1&&frame_index>4))velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){select_sequence(2);position_y=aya_surface(this);zero_motion();return;}
 ADVANCE_TO(0);if(ENTRY(1)||ENTRY(2)){set_action_and_finalize(9);return;}

 if(!sequence_index){
  if(!frame_timer&&frame_index==3&&work_flag_0==1){next_sequence_block();effect(62,position_x-14*facing,position_y+226.0,facing,1);return;}
  if(!frame_timer&&frame_index==4){AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;counter(200,45);collision_result=1;charge_card_gauge(10);
   float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
   spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
  }
 }
 if(FRAME(1,2)){AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;counter(200,45);collision_result=1;charge_card_gauge(30);
  float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
  spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2+15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2-15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
 }return;
}

case 406:{
 if(sequence_index==2)landing();if(sequence_index<2&&!input_b)work_flag_0=0;
 if((!sequence_index&&frame_index>6)||(sequence_index==1&&frame_index>4))velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){select_sequence(2);position_y=aya_surface(this);zero_motion();return;}
 ADVANCE_TO(0);if(ENTRY(1)||ENTRY(2)){set_action_and_finalize(9);return;}

 if(!sequence_index){
  if(!frame_timer&&frame_index==3&&work_flag_0==1){next_sequence_block();effect(62,position_x-14*facing,position_y+226.0,facing,1);return;}
  if(!frame_timer&&frame_index==4){AIM_SHORT();if(work_short_2<20)work_short_2=20;if(work_short_2>40)work_short_2=40;counter(200,45);collision_result=1;charge_card_gauge(10);
   float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
   spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
  }
 }
 if(FRAME(1,2)){AIM_SHORT();if(work_short_2<20)work_short_2=20;if(work_short_2>40)work_short_2=40;counter(200,45);collision_result=1;charge_card_gauge(30);
  float packet[3]={static_cast<float>(work_short_2),20.0f,0.0f};
  spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2+15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);
  packet[0]=work_short_2-15.0;packet[1]=20.0f;packet[2]=0.0f;
  spawn(800,70*facing+position_x,position_y+126.0,facing,1,packet,3);dispatch_character_wave_handle(0);
 }return;
}

case 408:{landing();velocity_x-=0.5;if(velocity_x<0.0)velocity_x=0.0;ADVANCE_TO(0);if(!frame_timer&&frame_index==6)event(29);return;}

case 409:{velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=aya_surface(this);return;}ADVANCE_TO(9);return;}

case 410:{
 landing();if(sequence_index<2&&!input_c)work_flag_0=0;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}

 if(!sequence_index&&!frame_timer){
  if(frame_index==4&&work_flag_0==1){next_sequence_block();effect(62,7*facing+position_x,position_y+180.0,facing,1);}
  if(!frame_timer&&frame_index==6){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(2);float packet[3]={-40.0f,4.0f,0.0f};spawn(801,110*facing+position_x,position_y+100.0,facing,1,packet,3);}
 }
 if(FRAME(1,3)){counter(200,60);collision_result=1;charge_card_gauge(50);AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;dispatch_character_wave_handle(2);
  float packet[3]={50.0f,-4.0f,0.0f};spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
  packet[0]=-50.0f;packet[1]=4.0f;packet[2]=0.0f;spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
 }return;
}

case 411:{
 landing();if(sequence_index<2&&!input_c)work_flag_0=0;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}
 if(FRAME(0,6)){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(3);float packet[3]={0.0f,25.0f,0.0f};spawn(804,110*facing+position_x,position_y,facing,1,packet,3);}
 if(FRAME(1,3)){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(3);float packet[3]={0.0f,25.0f,0.0f};spawn(804,110*facing+position_x,position_y,facing,1,packet,3);}return;
}

case 412:{
 landing();if(sequence_index<2&&!input_c)work_flag_0=0;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}

 if(!sequence_index&&!frame_timer){
  if(frame_index==4&&work_flag_0==1){next_sequence_block();effect(62,7*facing+position_x,position_y+180.0,facing,1);}
  if(!frame_timer&&frame_index==6){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(2);float packet[3]={40.0f,-4.0f,0.0f};spawn(801,110*facing+position_x,position_y+50.0,facing,1,packet,3);}
 }
 if(FRAME(1,3)){counter(200,60);collision_result=1;charge_card_gauge(50);AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;dispatch_character_wave_handle(2);
  float packet[3]={50.0f,-4.0f,0.0f};spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
  packet[0]=-50.0f;packet[1]=4.0f;packet[2]=0.0f;spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
 }return;
}

case 414:{
 if(sequence_index==2)landing();
 if(sequence_index<2){if((!sequence_index&&frame_index>8)||(sequence_index==1&&frame_index>5))velocity_y-=acceleration_y;if(!input_c)work_flag_0=0;if(static_cast<unsigned char>(crossed())){select_sequence(2);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(9);return;}if(ENTRY(2)){set_action_and_finalize(9);return;}

 if(!sequence_index&&!frame_timer){
  if(frame_index==4&&work_flag_0==1){next_sequence_block();effect(62,7*facing+position_x,position_y+187.0,facing,1);}
  if(!frame_timer&&frame_index==6){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(2);float packet[3]={-50.0f,4.0f,0.0f};spawn(801,110*facing+position_x,position_y+156.0,facing,1,packet,3);}
 }
 if(FRAME(1,3)){counter(200,60);collision_result=1;charge_card_gauge(50);AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;dispatch_character_wave_handle(2);
  float packet[3]={50.0f,-4.0f,0.0f};spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
  packet[0]=-50.0f;packet[1]=4.0f;packet[2]=0.0f;spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
 }return;
}

case 415:{
 if(sequence_index==2)landing();if(sequence_index<2){if((!sequence_index&&frame_index>8)||(sequence_index==1&&frame_index>5))velocity_y-=acceleration_y;if(!input_c)work_flag_0=0;if(static_cast<unsigned char>(crossed())){select_sequence(2);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(0);if(ENTRY(1)||ENTRY(2)){set_action_and_finalize(9);return;}
 if(!frame_timer&&frame_index==6){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(3);float packet[3]={0.0f,25.0f,0.0f};spawn(804,110*facing+position_x,position_y,facing,1,packet,3);}return;
}

case 416:{
 if(sequence_index==2)landing();
 if(sequence_index<2){if((!sequence_index&&frame_index>8)||(sequence_index==1&&frame_index>5))velocity_y-=acceleration_y;if(!input_c)work_flag_0=0;if(static_cast<unsigned char>(crossed())){select_sequence(2);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(9);return;}if(ENTRY(2)){set_action_and_finalize(9);return;}

 if(!sequence_index&&!frame_timer){
  if(frame_index==4&&work_flag_0==1){next_sequence_block();effect(62,7*facing+position_x,position_y+187.0,facing,1);}
  if(!frame_timer&&frame_index==6){counter(200,60);collision_result=1;charge_card_gauge(50);dispatch_character_wave_handle(2);float packet[3]={50.0f,-4.0f,0.0f};spawn(801,110*facing+position_x,position_y+50.0,facing,1,packet,3);}
 }
 if(FRAME(1,3)){counter(200,60);collision_result=1;charge_card_gauge(50);AIM_SHORT();if(work_short_2<-10)work_short_2=-10;if(work_short_2>10)work_short_2=10;dispatch_character_wave_handle(2);
  float packet[3]={50.0f,-4.0f,0.0f};spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
  packet[0]=-50.0f;packet[1]=4.0f;packet[2]=0.0f;spawn(801,116*facing+position_x,position_y+105.0,facing,1,packet,3);
 }return;
}

case 418:{
 if((!sequence_index&&frame_index<=2)||sequence_index==2)landing();ADVANCE_TO(0);
 if(sequence_index<2){
  if(!sequence_index){
   if(frame_index<3){velocity_x-=1.0;if(velocity_x<0.0)velocity_x=0.0;}
   if(frame_index>2&&frame_index<9){MOTION->set_oriented_components(-20.0f,work_float_0);work_float_0-=1.5;if(work_float_0<6.0)work_float_4=6.0;}
   if(!frame_timer){if(frame_index==4)event(28);if(!frame_timer&&frame_index==9)acceleration_y=0.5f;}
  }
  velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=aya_surface(this);velocity_y=0.0;}
 }
 if(sequence_index==2){velocity_x-=2.0;if(velocity_x<0.0)velocity_x=0.0;}return;
}

case 500:{landing();skill_index=0;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}if(FRAME(0,4)){dispatch_character_wave_handle(4);collision_result=1;counter(200,120);charge_card_gauge(50);float packet[3]={0.0f,25.0f,0.0f};spawn(810,60*facing+position_x,position_y,facing,1,packet,3);}return;}

case 502:{if(sequence_index==1)landing();skill_index=0;if(!sequence_index){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){next_sequence_block();position_y=aya_surface(this);zero_motion();return;}}ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(9);return;}if(FRAME(0,4)){dispatch_character_wave_handle(4);collision_result=1;counter(200,120);charge_card_gauge(50);velocity_x=-4.0;velocity_y=6.0;acceleration_y=0.5f;float packet[3]={60.0f,20.0f,1.0f};spawn(810,53*facing+position_x,position_y+76.0,facing,1,packet,3);}return;}

case 505:{
 landing();skill_index=4;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}
 if(FRAME(0,4)){dispatch_character_wave_handle(14);counter(200,120);collision_result=1;charge_card_gauge(50);int count;if(skill_level_4>=4)count=4;if(skill_level_4<=3)count=3;if(skill_level_4<=1)count=2;
  float packet[3];for(int i=0;i<count;++i){packet[0]=i*-20+20.0;packet[1]=25.0f;packet[2]=0.0f;
   spawn(811,(lookup_orientation_cosine_quantized_abs(-packet[0])*100.0+100.0)*facing+position_x,lookup_orientation_sine_quantized_abs(-packet[0])*100.0+(position_y+100.0),facing,1,packet,3);
  }
 }return;
}

case 506:{
 landing();skill_index=4;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}
 if(FRAME(0,4)){dispatch_character_wave_handle(14);counter(200,120);collision_result=1;charge_card_gauge(50);int count;if(skill_level_4>=4)count=4;if(skill_level_4<=3)count=3;if(skill_level_4<=1)count=2;
  float packet[3];for(int i=0;i<count;++i){packet[0]=i*-20-30.0;packet[1]=25.0f;packet[2]=0.0f;
   spawn(811,(lookup_orientation_cosine_quantized_abs(-packet[0])*100.0+100.0)*facing+position_x,lookup_orientation_sine_quantized_abs(-packet[0])*100.0+(position_y+100.0),facing,1,packet,3);
  }
 }return;
}

case 507:{
 if(sequence_index==2)landing();skill_index=4;if(!sequence_index){if(frame_index>=8)velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=aya_surface(this);zero_motion();return;}}ADVANCE_TO(0);if(ENTRY(1)||ENTRY(2)){set_action_and_finalize(9);return;}
 if(!sequence_index){
  if(!frame_timer&&frame_index==4){dispatch_character_wave_handle(14);counter(200,120);collision_result=1;charge_card_gauge(50);int count;if(skill_level_4>=4)count=4;if(skill_level_4<=3)count=3;if(skill_level_4<=1)count=2;
   float packet[3];for(int i=0;i<count;++i){packet[0]=i*-20+20.0;packet[1]=25.0f;packet[2]=0.0f;
    spawn(811,(lookup_orientation_cosine_quantized_abs(-packet[0])*100.0+47.0)*facing+position_x,lookup_orientation_sine_quantized_abs(-packet[0])*100.0+(position_y+121.0),facing,1,packet,3);
   }
  }
  if(!frame_timer&&frame_index==8)acceleration_y=0.5f;
 }return;
}

case 508:{
 if(sequence_index==2)landing();skill_index=4;if(!sequence_index){if(frame_index>=8)velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(2);position_y=aya_surface(this);zero_motion();return;}}ADVANCE_TO(0);if(ENTRY(1)||ENTRY(2)){set_action_and_finalize(9);return;}
 if(!sequence_index){
  if(!frame_timer&&frame_index==4){dispatch_character_wave_handle(14);counter(200,120);collision_result=1;charge_card_gauge(50);int count;if(skill_level_4>=4)count=4;if(skill_level_4<=3)count=3;if(skill_level_4<=1)count=2;
   float packet[3];for(int i=0;i<count;++i){packet[0]=i*20+30.0;packet[1]=25.0f;packet[2]=0.0f;
    spawn(811,(lookup_orientation_cosine_quantized_abs(-packet[0])*100.0+47.0)*facing+position_x,lookup_orientation_sine_quantized_abs(-packet[0])*100.0+(position_y+121.0),facing,1,packet,3);
   }
  }
  if(!frame_timer&&frame_index==8)acceleration_y=0.5f;
 }return;
}

case 510:{landing();skill_index=0;ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}if(FRAME(0,4)){dispatch_character_wave_handle(16);collision_result=1;counter(200,120);charge_card_gauge(50);float packet[3]={0.0f,0.0f,1.0f};spawn(812,175*facing+position_x,position_y+130.0,facing,1,packet,3);packet[1]=150.0f;packet[2]=0.0f;float n=0.0f;do{packet[0]=n*45.0;spawn(812,175*facing+position_x,position_y+130.0,facing,1,packet,3);n+=1.0;}while(n<8.0);n=0.0f;do{packet[0]=n*60.0+30.0;packet[1]=15.0f;packet[2]=2.0f;if(packet[0]>=0.0&&packet[0]<=180.0)spawn(812,175*facing+position_x,position_y,facing,1,packet,3);else spawn(812,175*facing+position_x,position_y,facing,-1,packet,3);n+=1.0;}while(n<6.0);}return;}

case 520:{
 if(!sequence_index||sequence_index==4||sequence_index==5)landing();skill_index=1;
 if(sequence_index==1&&(collision_result==2||collision_result==7)){next_sequence_block();velocity_x=-8.0;velocity_y=12.5;return;}
 if(sequence_index==2||sequence_index==3){velocity_x+=static_cast<double>(0.15f);if(velocity_x>0.0)velocity_x=0.0;velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(5);zero_motion();position_y=aya_surface(this);return;}}
 if(sequence_index==4){velocity_x-=1.5;if(velocity_x<0.0)velocity_x=0.0;}
 ADVANCE_TO(0);if(ENTRY(1)){float packet=0.0f;spawn(815,position_x,position_y+45.0,facing,1,&packet,1);effect(127,position_x,position_y,facing,-1);MOTION->set_oriented_components(0.0f,25.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}
 if(sequence_index==1&&sequence_time>20)select_sequence(4);if(ENTRY(5))set_action_and_finalize(0);return;
}

case 521:{
 if(!sequence_index||sequence_index==6)landing();skill_index=1;
 if(sequence_index==1&&(collision_result==2||collision_result==7)){next_sequence_block();velocity_x=-8.0;velocity_y=12.5;return;}
 if(sequence_index==2||sequence_index==3||sequence_index==4||sequence_index==5){if(sequence_index==2||sequence_index==3){velocity_x+=static_cast<double>(0.15f);if(velocity_x>0.0)velocity_x=0.0;}velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(6);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(0);if(ENTRY(1)){float packet=-45.0f;spawn(815,position_x,position_y+45.0,facing,1,&packet,1);effect(127,position_x,position_y,facing,-1);MOTION->set_oriented_components(-45.0f,25.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}
 if(sequence_index==1&&sequence_time>20){collision_result=1;select_sequence(4);acceleration_y=0.6f;velocity_y*=0.5;velocity_x*=0.25;}return;
}

case 522:{
 if(sequence_index==6)landing();skill_index=1;
 if(sequence_index==1&&(collision_result==2||collision_result==7)){next_sequence_block();velocity_x=-8.0;velocity_y=12.5;return;}
 if(sequence_index==2||sequence_index==3||sequence_index==4||sequence_index==5){if(sequence_index==2||sequence_index==3){velocity_x+=static_cast<double>(0.15f);if(velocity_x>0.0)velocity_x=0.0;}velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(6);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(0);if(ENTRY(1)){float packet=0.0f;spawn(815,position_x,position_y+45.0,facing,1,&packet,1);MOTION->set_oriented_components(0.0f,25.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}
 if(sequence_index==1&&sequence_time>20){collision_result=1;select_sequence(4);velocity_x*=0.5;}return;
}

case 523:{
 if(sequence_index==6)landing();skill_index=1;
 if(sequence_index==1&&(collision_result==2||collision_result==7)){next_sequence_block();velocity_x=-8.0;velocity_y=12.5;return;}
 if(sequence_index==1||sequence_index==2||sequence_index==3||sequence_index==4||sequence_index==5){if(sequence_index==2||sequence_index==3){velocity_x+=static_cast<double>(0.15f);if(velocity_x>0.0)velocity_x=0.0;}if(sequence_index>1)velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){velocity_y=0.0;if(sequence_index>1)zero_motion();select_sequence(6);position_y=aya_surface(this);return;}}
 if(sequence_index==6){velocity_x-=1.5;if(velocity_x<0.0)velocity_x=0.0;}
 ADVANCE_TO(0);if(ENTRY(1)){float packet=45.0f;spawn(815,position_x,position_y+45.0,facing,1,&packet,1);MOTION->set_oriented_components(45.0f,25.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}
 if(sequence_index==1&&sequence_time>20){select_sequence(4);acceleration_y=0.6f;velocity_y*=0.5;velocity_x*=0.25;}return;
}

case 525:{
 if(!sequence_index||sequence_index==3||sequence_index==4)landing();
 if(sequence_index==1){if(collision_result!=0&&collision_result!=3){next_sequence_block();return;}if(sequence_time>=30){select_sequence(3);velocity_x*=0.5;return;}if(sequence_time>=20&&(input_b>0||input_c>0)){CHOOSE_FOLLOWUP(0);set_action_and_finalize(529);return;}}
 if(sequence_index==2){if(sequence_time>=20){next_sequence_block();return;}if((input_a>0||input_b>0||input_c>0)){CHOOSE_FOLLOWUP(0);set_action_and_finalize(529);return;}}
 if(sequence_index==3||sequence_index==4){velocity_x-=static_cast<double>(0.35f);if(velocity_x<0.0)velocity_x=0.0;}
 ADVANCE_TO(0);if(ENTRY(1)){float packet[3]={0.0f,0.0f,0.0f};spawn(816,position_x,position_y+45.0,facing,1,packet,3);effect(127,position_x,position_y,facing,-1);MOTION->set_oriented_components(0.0f,20.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}return;
}

case 526:{
 if(!sequence_index||sequence_index==5)landing();
 if(sequence_index==1){if(collision_result!=0&&collision_result!=3){next_sequence_block();return;}if(sequence_time>=30){select_sequence(3);velocity_x*=0.5;velocity_y*=0.5;return;}if(sequence_time>=20&&(input_a>0||input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);set_action_and_finalize(529);return;}}
 if(sequence_index==2){if(sequence_time>=20){next_sequence_block();velocity_x*=0.5;velocity_y*=0.5;return;}if((input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);set_action_and_finalize(529);return;}}
 if(sequence_index==3||sequence_index==4){velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(5);position_y=aya_surface(this);zero_motion();return;}}
 ADVANCE_TO(0);if(ENTRY(1)){float packet[3]={-45.0f,0.0f,0.0f};spawn(816,position_x,position_y+45.0,facing,1,packet,3);effect(127,position_x,position_y,facing,-1);MOTION->set_oriented_components(-45.0f,20.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}return;
}

case 527:{
 if(sequence_index==5)landing();
 if(sequence_index==1){if(collision_result!=0&&collision_result!=3){next_sequence_block();return;}if(sequence_time>=30){select_sequence(3);velocity_x*=0.5;velocity_y*=0.5;return;}if(sequence_time>=20&&(input_a>0||input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);set_action_and_finalize(529);return;}}
 if(sequence_index==2){if(sequence_time>=20){next_sequence_block();velocity_x*=0.5;velocity_y*=0.5;return;}if((input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);set_action_and_finalize(529);return;}}
 if(sequence_index==3||sequence_index==4){velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(5);position_y=aya_surface(this);zero_motion();return;}}
 ADVANCE_TO(0);if(ENTRY(1)){float packet[3]={0.0f,0.0f,0.0f};spawn(816,position_x,position_y+45.0,facing,1,packet,3);effect(127,position_x,position_y,facing,-1);MOTION->set_oriented_components(0.0f,20.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}return;
}

case 528:{
 if(sequence_index==5)landing();
 if(sequence_index==1){if(collision_result!=0&&collision_result!=3){next_sequence_block();return;}if(static_cast<unsigned char>(crossed())){ velocity_y = 0.0f; select_sequence(5); position_y = aya_surface(this); return; }if(sequence_time>=30){select_sequence(3);velocity_x*=0.5;velocity_y*=0.5;return;}if(sequence_time>=20&&(input_a>0||input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);set_action_and_finalize(529);return;}}
 if(sequence_index==2){if(static_cast<unsigned char>(crossed())){ velocity_y = 0.0f; select_sequence(5); position_y = aya_surface(this); return; }if(sequence_time>=20){next_sequence_block();velocity_x*=0.5;velocity_y*=0.5;return;}if((input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);set_action_and_finalize(529);return;}}
 if(sequence_index==3||sequence_index==4){velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(5);position_y=aya_surface(this);zero_motion();return;}}if(sequence_index==5&&velocity_x>0.0){velocity_x-=0.75;if(velocity_x<0.0)velocity_x=0.0;}
 ADVANCE_TO(0);if(ENTRY(1)){float packet[3]={45.0f,0.0f,0.0f};spawn(816,position_x,position_y+45.0,facing,1,packet,3);effect(127,position_x,position_y,facing,-1);MOTION->set_oriented_components(45.0f,20.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(5);}return;
}

case 529:{
 if(sequence_index==16||sequence_index==19)landing();
 if(sequence_index==2||sequence_index==5||sequence_index==8||sequence_index==11||sequence_index==14){
  if(sequence_time>=20){next_sequence_block();return;}
  if(((!work_short_4&&skill_level_5>=2)||(work_short_4==1&&skill_level_5>=4))&&(input_a>0||input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);++work_short_4;set_action_and_finalize(529);return;}
 }
 if(sequence_index==3||sequence_index==6||sequence_index==9||sequence_index==12||sequence_index==15){
  if(sequence_time>=5){if(static_cast<unsigned char>(aya_on_surface(this)))select_sequence(16);else select_sequence(17);velocity_x*=0.5;if(velocity_y>0.0)velocity_y*=0.5;return;}
  if(!work_short_4&&skill_level_5>=4&&(input_a>0||input_b>0||input_c>0)){CHOOSE_FOLLOWUP(1);work_short_4=1;set_action_and_finalize(529);return;}
 }
 if(sequence_index<=15&&static_cast<unsigned char>(crossed())){select_sequence(19);position_y=aya_surface(this);velocity_y=0.0;return;}
 if(sequence_index==16){velocity_x-=0.5;if(velocity_x<0.0)velocity_x=0.0;}
 if(sequence_index==17||sequence_index==18){velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(19);position_y=aya_surface(this);velocity_y=0.0;return;}}
 if(sequence_index==19){velocity_x-=1.0;if(velocity_x<0.0)velocity_x=0.0;}
 ADVANCE_TO(0);
 if(!sequence_time){
  if(!frame_timer&&!frame_index&&sequence_index==1){
   float packet[3];
   if(work_short_0==0){packet[0]=0.0f;packet[1]=80.0f;packet[2]=0.0f;select_sequence(1);MOTION->set_oriented_components(0.0f,20.0f);}
   if(work_short_0==1){packet[0]=-45.0f;packet[1]=100.0f;packet[2]=0.0f;select_sequence(4);MOTION->set_oriented_components(-45.0f,20.0f);}
   if(work_short_0==2){packet[0]=-90.0f;packet[1]=120.0f;packet[2]=0.0f;select_sequence(10);MOTION->set_oriented_components(-90.0f,20.0f);}
   if(work_short_0==-1){packet[0]=45.0f;packet[1]=100.0f;packet[2]=0.0f;select_sequence(7);MOTION->set_oriented_components(45.0f,20.0f);}
   if(work_short_0==-2){packet[0]=90.0f;packet[1]=100.0f;packet[2]=0.0f;select_sequence(13);MOTION->set_oriented_components(90.0f,20.0f);}
   spawn(816,position_x,packet[2]+position_y,facing,1,packet,3);
   if(static_cast<unsigned char>(aya_on_surface(this)))effect(127,position_x,position_y,facing,-1);
   dispatch_character_wave_handle(5);
  }
  if(ENTRY(17)){set_action_and_finalize(0);zero_motion();}
 }return;
}

case 530:{
 if(sequence_index==4)landing();skill_index=9;
 if(sequence_index==2||sequence_index==3){velocity_x-=3.0;if(velocity_x<3.0)velocity_x=3.0;velocity_y-=acceleration_y;if(sequence_index==2&&frame_index<=11&&velocity_y<=-1.0)velocity_y=-1.0;if(static_cast<unsigned char>(crossed())){select_sequence(4);position_y=aya_surface(this);zero_motion();return;}}
 ADVANCE_TO(0);if(ENTRY(2))acceleration_y=0.5f;if(FRAME(0,5)){velocity_x=40.0;velocity_y=10.0;effect(127,position_x,position_y,facing,-1);}
 if(FRAME(2,5)){float packet[2]={15.0f,30.0f};spawn(817,position_x-static_cast<float>(130*facing),static_cast<float>(position_y+50.0),static_cast<signed char>(-facing),1,packet,3);MOTION->set_oriented_components(0.0f,25.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(19);return;}return;
}

case 532:{
 if(sequence_index==4)landing();skill_index=9;
 if(sequence_index==2||sequence_index==3){velocity_x-=3.0;if(velocity_x<3.0)velocity_x=3.0;velocity_y-=acceleration_y;if(sequence_index==2&&frame_index<=11&&velocity_y<=-1.0)velocity_y=-1.0;if(static_cast<unsigned char>(crossed())){select_sequence(4);position_y=aya_surface(this);zero_motion();return;}}
 ADVANCE_TO(0);if(ENTRY(2))acceleration_y=0.5f;if(FRAME(0,5)){velocity_x=40.0;velocity_y=10.0;effect(127,position_x,position_y,facing,-1);}
 if(FRAME(2,5)){float packet[2]={15.0f,30.0f};spawn(817,position_x-static_cast<float>(130*facing),static_cast<float>(position_y+50.0),static_cast<signed char>(-facing),1,packet,3);MOTION->set_oriented_components(0.0f,25.0f);counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(19);return;}return;
}

case 540:{
 skill_index=2;
 if(FRAME(0,5)){float packet[3]={0.0f,0.0f,0.0f};dispatch_character_wave_handle(6);counter(200,120);collision_result=1;charge_card_gauge(50);spawn(820,position_x,position_y,facing,1,packet,3);}
 if(sequence_index==1){
  if(sequence_time>60){select_sequence(5);acceleration_y=0.5f;return;}
  if(input_vertical<0){
   if(input_horizontal*facing>0){
    select_sequence(2);dispatch_character_wave_handle(7);velocity_x=8.0;velocity_y=12.0;acceleration_y=0.5f;
    float packet[3]={135.0f,20.0f,4.0f};spawn(820,position_x,position_y,facing,1,packet,3);packet[2]=5.0f;spawn(820,position_x,position_y,facing,1,packet,3);
    if(skill_level_2>=4){packet[2]=6.0f;packet[0]=150.0f;spawn(820,position_x,position_y,facing,1,packet,3);packet[0]=120.0f;spawn(820,position_x,position_y,facing,1,packet,3);}return;
   }
   if(input_horizontal*facing<0){
    dispatch_character_wave_handle(7);select_sequence(4);velocity_x=-8.0;velocity_y=12.0;acceleration_y=0.5f;
    float packet[3]={45.0f,20.0f,4.0f};spawn(820,position_x,position_y,facing,1,packet,3);packet[2]=5.0f;spawn(820,position_x,position_y,facing,1,packet,3);
    if(skill_level_2>=4){packet[2]=6.0f;packet[0]=30.0f;spawn(820,position_x,position_y,facing,1,packet,3);packet[0]=60.0f;spawn(820,position_x,position_y,facing,1,packet,3);}return;
   }
   dispatch_character_wave_handle(7);select_sequence(3);velocity_x=0.0;velocity_y=12.0;acceleration_y=0.5f;
   float packet[3]={90.0f,20.0f,4.0f};spawn(820,position_x,position_y,facing,1,packet,3);packet[2]=5.0f;spawn(820,position_x,position_y,facing,1,packet,3);
   if(skill_level_2>=4){packet[2]=6.0f;packet[0]=105.0f;spawn(820,position_x,position_y,facing,1,packet,3);packet[0]=75.0f;spawn(820,position_x,position_y,facing,1,packet,3);}return;
  }
 }
 if(sequence_index>1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(9);if(ENTRY(3)||ENTRY(4)){set_action_and_finalize(9);return;}if(ENTRY(5))set_action_and_finalize(9);return;
}

case 545:{
 if(sequence_index==2)landing();skill_index=6;
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){
  dispatch_character_wave_handle(23);layout(5.0f);float packet[3]={0.0f,0.0f,0.0f};spawn(821,position_x,position_y,facing,1,packet,3);
  for(int angle=0;angle<360;angle+=60){packet[0]=angle+30.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}
  select_sequence(2);position_y=aya_surface(this);zero_motion();return;
 }
 ADVANCE_TO(0);if(FRAME(0,4)){counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(15);MOTION->set_oriented_components(70.0f,25.0f);float packet[3]={70.0f,0.0f,2.0f};spawn(821,20*facing+position_x,position_y,facing,1,packet,3);}return;
}

case 546:{
 if(sequence_index==2)landing();skill_index=6;
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){
  dispatch_character_wave_handle(23);layout(5.0f);float packet[3]={0.0f,0.0f,5.0f};spawn(821,position_x,position_y,facing,-1,packet,3);packet[2]=6.0f;spawn(821,position_x,position_y,facing,-1,packet,3);
  for(int angle=0;angle<360;angle+=60){packet[0]=angle+30.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}
  packet[0]=0.0f;packet[1]=17.5f;packet[2]=3.0f;spawn(821,position_x,0.0f,facing,1,packet,3);spawn(821,position_x,0.0f,static_cast<unsigned char>(-facing),1,packet,3);
  if(skill_level_6>=4){packet[1]=30.0f;spawn(821,position_x,0.0f,facing,1,packet,3);spawn(821,position_x,0.0f,static_cast<unsigned char>(-facing),1,packet,3);}
  select_sequence(2);position_y=aya_surface(this);zero_motion();collision_result=1;return;
 }
 ADVANCE_TO(0);if(FRAME(0,4)){counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(15);MOTION->set_oriented_components(70.0f,25.0f);float packet[3]={70.0f,0.0f,2.0f};spawn(821,20*facing+position_x,position_y,facing,1,packet,3);}return;
}

case 550:{
 skill_index=10;if(!sequence_index||sequence_index==7)landing();
 if(sequence_index==2&&collision_result){next_sequence_block();zero_motion();return;}
 if(sequence_index>0&&sequence_index<7)velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<7){select_sequence(7);position_y=aya_surface(this);zero_motion();return;}
 if(sequence_index==1||sequence_index==2){
  if(absolute_scalar_float(position_x-opponent->position_x)<=100.0)work_short_0=1;
  if(work_short_0==1)velocity_x*=static_cast<double>(0.92f);
  if(facing*input_horizontal>0)velocity_x+=(static_cast<double>(skill_level_10)*static_cast<double>(0.1f)+0.25);
  if(facing*input_horizontal<0)velocity_x-=(static_cast<double>(skill_level_10)*static_cast<double>(0.1f)+0.25);
  if(velocity_x>10.0)velocity_x=10.0;if(velocity_x<-12.0)velocity_x=-12.0;
 }
 if(sequence_index==5||sequence_index==6){
  if(facing*input_horizontal>0)velocity_x+=0.25;if(facing*input_horizontal<0)velocity_x-=0.25;
  if(velocity_x>12.0)velocity_x=12.0;if(velocity_x<-12.0)velocity_x=-12.0;
  if(sequence_index==6||(sequence_index==5&&frame_index>=3)){if(input_c>0){set_action_and_finalize(554);select_sequence(6);return;}if(input_b>0){set_action_and_finalize(554);return;}if(input_a>0){set_action_and_finalize(554);select_sequence(3);return;}}
 }
 ADVANCE_TO(0);
 if(ENTRY(1)){counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(15);velocity_x=10.0;velocity_y=25.0;acceleration_y=1.25f;spawn(990,position_x,position_y,facing,1,0,0);effect(128,200*facing+position_x,position_y,facing,-1);}
 if(ENTRY(5)){velocity_x=-6.0;velocity_y=12.0;acceleration_y=0.5f;}
 return;
}

case 551:{
 skill_index=10;if(!sequence_index||sequence_index==7)landing();
 if(sequence_index==2&&collision_result){next_sequence_block();zero_motion();return;}
 if(sequence_index>0&&sequence_index<7)velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<7){select_sequence(7);position_y=aya_surface(this);zero_motion();return;}
 if(sequence_index==1||sequence_index==2){
  if(absolute_scalar_float(position_x-opponent->position_x)<=300.0)work_short_0=1;
  if(work_short_0==1)velocity_x*=static_cast<double>(0.92f);
  if(facing*input_horizontal>0)velocity_x+=(static_cast<double>(skill_level_10)*static_cast<double>(0.1f)+0.25);
  if(facing*input_horizontal<0)velocity_x-=(static_cast<double>(skill_level_10)*static_cast<double>(0.1f)+0.25);
  if(velocity_x>25.0)velocity_x=25.0;if(velocity_x<-12.0)velocity_x=-12.0;
 }
 if(sequence_index==5||sequence_index==6){
  if(facing*input_horizontal>0)velocity_x+=0.25;if(facing*input_horizontal<0)velocity_x-=0.25;
  if(velocity_x>12.0)velocity_x=12.0;if(velocity_x<-12.0)velocity_x=-12.0;
  if(sequence_index==6||(sequence_index==5&&frame_index>=3)){if(input_c>0){set_action_and_finalize(554);select_sequence(6);return;}if(input_b>0){set_action_and_finalize(554);return;}if(input_a>0){set_action_and_finalize(554);select_sequence(3);return;}}
 }
 ADVANCE_TO(0);
 if(ENTRY(1)){counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(15);velocity_x=25.0;velocity_y=25.0;acceleration_y=1.0f;spawn(990,position_x,position_y,facing,1,0,0);effect(128,200*facing+position_x,position_y,facing,-1);}
 if(ENTRY(5)){velocity_x=-6.0;velocity_y=12.0;acceleration_y=0.5f;}
 return;
}

case 552:{
 skill_index=10;if(sequence_index==7)landing();
 if(sequence_index==2&&collision_result){next_sequence_block();zero_motion();return;}
 if(sequence_index>0&&sequence_index<7)velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<7){select_sequence(7);position_y=aya_surface(this);zero_motion();return;}
 if(sequence_index==1||sequence_index==2){
  if(absolute_scalar_float(position_x-opponent->position_x)<=100.0)work_short_0=1;
  if(work_short_0==1)velocity_x*=static_cast<double>(0.92f);
  if(facing*input_horizontal>0)velocity_x+=0.25;
  if(facing*input_horizontal<0)velocity_x-=0.25;
  if(velocity_x>25.0)velocity_x=25.0;if(velocity_x<-12.0)velocity_x=-12.0;
 }
 if(sequence_index==5||sequence_index==6){
  if(facing*input_horizontal>0)velocity_x+=0.25;if(facing*input_horizontal<0)velocity_x-=0.25;
  if(velocity_x>12.0)velocity_x=12.0;if(velocity_x<-12.0)velocity_x=-12.0;
  if(sequence_index==6&&input_c>0){set_action_and_finalize(554);select_sequence(6);return;}if(sequence_index==6&&input_b>0){set_action_and_finalize(554);return;}if(sequence_index==6&&input_a>0){set_action_and_finalize(554);select_sequence(3);return;}
 }
 ADVANCE_TO(0);
 if(ENTRY(1)){counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(15);velocity_x=10.0;velocity_y=25.0;acceleration_y=1.25f;spawn(990,position_x,position_y,facing,1,0,0);}
 if(ENTRY(5)){velocity_x=-6.0;velocity_y=12.0;acceleration_y=0.5f;}
 return;
}

case 553:{
 skill_index=10;if(sequence_index==7)landing();
 if(sequence_index==2&&collision_result){next_sequence_block();zero_motion();return;}
 if(sequence_index>0&&sequence_index<7)velocity_y-=acceleration_y;
 if(static_cast<unsigned char>(crossed())&&sequence_index<7){select_sequence(7);position_y=aya_surface(this);zero_motion();return;}
 if(sequence_index==1||sequence_index==2){
  if(absolute_scalar_float(position_x-opponent->position_x)<=300.0)work_short_0=1;
  if(work_short_0==1)velocity_x*=static_cast<double>(0.92f);
  if(facing*input_horizontal>0)velocity_x+=0.25;
  if(facing*input_horizontal<0)velocity_x-=0.25;
  if(velocity_x>25.0)velocity_x=25.0;if(velocity_x<-12.0)velocity_x=-12.0;
 }
 if(sequence_index==5||sequence_index==6){
  if(facing*input_horizontal>0)velocity_x+=0.25;if(facing*input_horizontal<0)velocity_x-=0.25;
  if(velocity_x>12.0)velocity_x=12.0;if(velocity_x<-12.0)velocity_x=-12.0;
  if(sequence_index==6&&input_c>0){set_action_and_finalize(554);select_sequence(6);return;}if(sequence_index==6&&input_b>0){set_action_and_finalize(554);return;}if(sequence_index==6&&input_a>0){set_action_and_finalize(554);select_sequence(3);return;}
 }
 ADVANCE_TO(0);
 if(ENTRY(1)){counter(200,120);charge_card_gauge(50);dispatch_character_wave_handle(15);velocity_x=25.0;velocity_y=25.0;acceleration_y=1.0f;spawn(990,position_x,position_y,facing,1,0,0);}
 if(ENTRY(5)){velocity_x=-6.0;velocity_y=12.0;acceleration_y=0.5f;}
 return;
}

case 554:{
 if(sequence_index==2||sequence_index==5)landing();
 if(ENTRY(0)){zero_motion();landing_slide=0;work_short_0=0;}
 if(ENTRY(3)){landing_slide=0;work_short_0=0;}if(ENTRY(6)){velocity_x*=0.25;velocity_y*=0.25;acceleration_y=0.0;}
 skill_index=10;
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){
  layout(5.0f);float packet[3];for(int angle=0;angle<360;angle+=60){packet[0]=angle+30.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}
  select_sequence(2);position_y=aya_surface(this);zero_motion();return;
 }
 if(sequence_index==3||sequence_index==4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(5);position_y=aya_surface(this);zero_motion();return;}}
 if(sequence_index==6){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(5);position_y=aya_surface(this);zero_motion();return;}}
 if(advance()){select_sequence(4);return;}
 if(ENTRY(3)||ENTRY(6)){set_action_and_finalize(0);return;}
 if(FRAME(0,4)){dispatch_character_wave_handle(15);MOTION->set_oriented_components(70.0f,25.0f);charge_card_gauge(25);}
 if(FRAME(3,4)){dispatch_character_wave_handle(15);charge_card_gauge(25);}
 if(FRAME(6,3)){
  work_float_2=-atan2_degrees(opponent->position_y-position_y,static_cast<float>((static_cast<double>(opponent->position_x)-position_x)*facing));
  if(work_float_2>75.0)work_float_2=75.0;if(work_float_2<-30.0)work_float_2=-30.0;
  float packet[3]={work_float_2,15.0f,0.0f};spawn(822,47*facing+position_x,position_y+106.0,facing,1,packet,3);
  MOTION->set_oriented_components(0.0f,25.0f);counter(200,120);charge_card_gauge(25);dispatch_character_wave_handle(19);collision_result=1;velocity_y=7.5;velocity_x=-7.5;acceleration_y=0.5f;
 }return;
}

case 560:{
 landing();skill_index=3;
 if(work_short_0==1){if(!(work_short_1%4)&&work_short_1*0.25<=skill_level_3+5){
  float packet[3];packet[0]=(static_cast<float>(static_cast<unsigned>(selector_random_roll(400)))+position_x)-200.0;packet[1]=(position_y+175.0)+175.0;packet[2]=0.0f;
  spawn(825,static_cast<float>(1380.0-1480*(facing==1)),static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(300)))+(position_y+300.0)),facing,1,packet,3);
 }++work_short_1;}
 ADVANCE_TO(0);if(FRAME(0,1)){dispatch_character_wave_handle(17);work_short_0=1;collision_result=1;counter(200,120);charge_card_gauge(50);}return;
}

case 561:{
 landing();skill_index=3;
 if(work_short_0==1){if(!(work_short_1%4)&&work_short_1*0.25<=skill_level_3+5){
  float packet[3];packet[0]=(static_cast<float>(static_cast<unsigned>(selector_random_roll(400)))+opponent->position_x)-200.0;packet[1]=(opponent->position_y+175.0)+175.0;packet[2]=0.0f;
  spawn(825,static_cast<float>(1380.0-1480*(facing==1)),static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(300)))+(position_y+300.0)),facing,1,packet,3);
 }++work_short_1;}
 ADVANCE_TO(0);if(FRAME(0,1)){dispatch_character_wave_handle(17);work_short_0=1;collision_result=1;counter(200,120);charge_card_gauge(50);}return;
}

case 565:{landing();ADVANCE_TO(0);if(FRAME(0,8)){float packet[3];packet[0]=(position_y<=aya_surface(this))?0.0f:1.0f;packet[1]=0.0f;packet[2]=0.0f;spawn(826,position_x+0.0,position_y+100.0,facing,1,packet,3);dispatch_character_wave_handle(13);counter(200,120);charge_card_gauge(50);}return;}

case 567:{if(advance()){set_action_and_finalize(9);acceleration_y=0.6f;}if(FRAME(0,8)){float packet[3];packet[0]=(position_y<=aya_surface(this))?0.0f:1.0f;packet[1]=0.0f;packet[2]=0.0f;spawn(826,position_x+0.0,position_y+100.0,facing,1,packet,3);dispatch_character_wave_handle(13);counter(200,120);charge_card_gauge(50);}return;}

case 600:{
 landing();texture(2,2);if(sequence_index==1&&sequence_time>60){next_sequence_block();return;}ADVANCE_TO(0);
 if(!sequence_index&&!frame_timer){
  if(frame_index==3){pending_time_stop=40;event(23);effect(115,44*facing+position_x,position_y+138.0,facing,1);sequence_window(0,3,60);secondary_cycle();}
  if(!frame_timer&&frame_index==6){spawn(850,80*facing+position_x,position_y,facing,1,0,0);dispatch_character_wave_handle(9);}
 }return;
}

case 601:{
 landing();texture(2,2);if(sequence_index==1){layout(5.0f);if(sequence_time>90){next_sequence_block();return;}}if(sequence_index==2&&sequence_time>60){next_sequence_block();return;}ADVANCE_TO(0);
 if(!sequence_index&&!frame_timer){
  if(frame_index==3){pending_time_stop=40;event(23);effect(115,44*facing+position_x,position_y+138.0,facing,1);sequence_window(0,5,60);secondary_cycle();}
  if(!frame_timer&&frame_index==6){spawn(851,position_x,position_y,facing,1,0,0);dispatch_character_wave_handle(10);}
 }return;
}

case 602:{
 landing();texture(2,2);if(sequence_index==1){layout(2.0f);if(sequence_time>30){next_sequence_block();return;}}if(advance()){set_action_and_finalize(0);texture(2,240);}
 if(!sequence_index&&!frame_timer){
  if(frame_index==3){pending_time_stop=40;event(23);effect(115,44*facing+position_x,position_y+138.0,facing,1);sequence_window(0,4,60);secondary_cycle();}
  if(!frame_timer&&frame_index==6){float packet[3]={0.0f,0.0f,0.0f};spawn(852,position_x,position_y,facing,1,packet,3);dispatch_character_wave_handle(11);}
 }return;
}

case 603:{
 texture(2,2);if(sequence_index==1&&sequence_time>=40){next_sequence_block();return;}if(sequence_index==1&&sequence_time>=40){next_sequence_block();return;}
 if(sequence_index>1){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){set_action_and_finalize(10);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(9);
 if(ENTRY(1)){pending_time_stop=40;event(23);effect(115,position_x,position_y+120.0,facing,1);sequence_window(0,3,60);secondary_cycle();}
 if(ENTRY(3)){dispatch_character_wave_handle(24);float packet[3]={0.0f,0.0f,8.0f};spawn(853,position_x,position_y,facing,1,packet,3);
  for(int n=0;n<4;++n){packet[0]=static_cast<float>(static_cast<unsigned>(selector_random_roll(60)))+60.0;packet[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(10)))+15.0;packet[2]=4.0f;spawn(853,position_x,position_y,facing,1,packet,3);}
  for(int n=0;n<8;++n){packet[0]=static_cast<float>(static_cast<unsigned>(selector_random_roll(100)))+40.0;packet[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(15)))+5.0;packet[2]=6.0f;spawn(853,position_x,position_y,facing,1,packet,3);}
  velocity_x=0.0;velocity_y=17.5;acceleration_y=0.5f;
 }
 if(FRAME(0,5)){float packet[3]={0.0f,0.0f,0.0f};dispatch_character_wave_handle(6);spawn(853,position_x,position_y,facing,1,packet,3);}return;
}

case 604:{landing();ADVANCE_TO(0);if(ENTRY(1)){set_action_and_finalize(0);return;}if(work_short_0>0){if(work_short_0==1){dispatch_character_wave_handle(2);float packet[3]={30.0f,-4.0f,0.0f};spawn(854,116*facing+position_x,position_y+105.0,facing,1,packet,3);packet[0]=-30.0f;packet[1]=4.0f;packet[2]=0.0f;spawn(854,116*facing+position_x,position_y+105.0,facing,1,packet,3);}if(work_short_0==6){dispatch_character_wave_handle(2);float packet[3]={45.0f,-4.0f,0.0f};spawn(854,116*facing+position_x,position_y+105.0,facing,1,packet,3);packet[0]=-45.0f;packet[1]=4.0f;packet[2]=0.0f;spawn(854,116*facing+position_x,position_y+105.0,facing,1,packet,3);}if(work_short_0==11){dispatch_character_wave_handle(2);float packet[3]={60.0f,-4.0f,0.0f};spawn(854,116*facing+position_x,position_y+105.0,facing,1,packet,3);packet[0]=-60.0f;packet[1]=4.0f;packet[2]=0.0f;spawn(854,116*facing+position_x,position_y+105.0,facing,1,packet,3);}++work_short_0;}
 if(!sequence_index&&!frame_timer){if(frame_index==2){pending_time_stop=40;event(23);effect(115,8*facing+position_x,position_y+176.0,facing,1);sequence_window(0,2,60);secondary_cycle();}if(!frame_timer&&frame_index==5)work_short_0=1;}return;
}

case 605:{
 landing();texture(2,2);if(advance()){set_action_and_finalize(0);texture(2,60);}
 if(!sequence_index&&!frame_timer){
  if(frame_index==3){pending_time_stop=40;event(23);effect(115,44*facing+position_x,position_y+138.0,facing,1);sequence_window(0,2,60);secondary_cycle();}
  if(!frame_timer&&frame_index==6){spawn(855,position_x+0.0,position_y+100.0,facing,1,0,0);dispatch_character_wave_handle(12);}
 }return;
}

case 606:{
 if(!sequence_index||sequence_index==4||sequence_index==9)landing();texture(2,2);
 if(sequence_index==1&&collision_result==1){float packet[3]={0.0f,0.0f,0.0f};spawn(856,position_x,position_y,facing,1,packet,3);select_sequence(5);zero_motion();shared_first(1,opponent->position_x);shared_second(1,position_y);position_x=opponent->position_x;position_y=opponent->position_y;return;}
 if(sequence_index==2||sequence_index==3){velocity_x-=0.5;if(velocity_x<5.0)velocity_x=5.0;velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(4);zero_motion();position_y=aya_surface(this);event(30);return;}}
 if(sequence_index==5){shared_first(1,opponent->position_x);shared_second(1,position_y);position_x=opponent->position_x;position_y=opponent->position_y;if(sequence_time>=60){position_y=opponent->position_y;next_sequence_block();return;}}
 if(sequence_index==6){
  if(work_float_0==0.0&&input_horizontal){work_float_0=static_cast<float>(input_horizontal);velocity_y+=1.0;}
  if(work_float_0>0.0&&input_horizontal<0){work_float_0=static_cast<float>(input_horizontal);velocity_y+=1.0;}
  if(work_float_0<0.0&&input_horizontal>0){work_float_0=static_cast<float>(input_horizontal);velocity_y+=1.0;}
  if(velocity_y>15.0)velocity_y=15.0;velocity_y-=static_cast<double>(0.1f);if(velocity_x<-6.0)velocity_x=-6.0;
  if(static_cast<unsigned char>(crossed()))velocity_y=0.0;
  shared_first(1,opponent->position_x);shared_second(1,position_y);position_x=opponent->position_x;
  float packet[3];
  if(--work_short_0<=0){
   if(!work_short_1&&opponent->position_x<640.0)work_short_1=1;
   if(position_y<960.0){
    dispatch_character_wave_handle(22);
    if(!(work_short_1%2)){packet[0]=0.0f;packet[1]=120.0f;packet[2]=1.0f;spawn(856,1380.0f,static_cast<float>((position_y+300.0)-static_cast<float>(static_cast<unsigned>(selector_random_roll(400)))),-1,1,packet,3);++work_short_1;work_short_0=static_cast<short>(30-work_short_1);if(work_short_0<15)work_short_0=15;}
    else{packet[0]=0.0f;packet[1]=120.0f;packet[2]=1.0f;spawn(856,-100.0f,static_cast<float>((position_y+300.0)-static_cast<float>(static_cast<unsigned>(selector_random_roll(400)))),1,1,packet,3);++work_short_1;work_short_0=static_cast<short>(30-work_short_1);if(work_short_0<10)work_short_0=10;}
   }
  }
  if(sequence_time>=20&&--work_short_2<=0&&position_y<960.0){
   if(!(work_short_3%2)){packet[0]=4.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));packet[1]=work_short_3+120.0;packet[2]=3.0f;spawn(856,1380.0f,static_cast<float>(static_cast<unsigned>(selector_random_roll(200)))+position_y,-1,1,packet,3);}
   else{packet[0]=4.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));packet[1]=work_short_3+120.0;packet[2]=3.0f;spawn(856,-100.0f,static_cast<float>(static_cast<unsigned>(selector_random_roll(200)))+position_y,1,1,packet,3);}
   ++work_short_3;work_short_2=static_cast<short>(25-work_short_3);if(work_short_2<10)work_short_2=10;
  }
  if(sequence_time>=100&&!(sequence_time%14)&&position_y<960.0){
   if(!(work_short_4%2)){packet[0]=4.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));packet[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(50)))+150.0;packet[2]=2.0f;spawn(856,1380.0f,static_cast<float>(static_cast<unsigned>(selector_random_roll(200)))+position_y,-1,1,packet,3);}
   else{packet[0]=4.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));packet[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(50)))+150.0;packet[2]=2.0f;spawn(856,-100.0f,static_cast<float>(static_cast<unsigned>(selector_random_roll(200)))+position_y,1,1,packet,3);}++work_short_4;
  }
  if(sequence_time>=300){packet[0]=90.0f;packet[1]=30.0f;packet[2]=5.0f;spawn(856,640.0f,position_y+100.0,1,1,packet,3);packet[0]=-90.0f;spawn(856,640.0f,position_y+100.0,1,1,packet,3);packet[2]=4.0f;spawn(856,opponent->position_x,position_y+100.0,1,1,packet,3);next_sequence_block();return;}
 }
 if(sequence_index==7){position_x=opponent->position_x;velocity_y=40.0;if(position_y>1280.0)position_y=1280.0;if(sequence_time>=40){velocity_y=-30.0;acceleration_y=0.5f;next_sequence_block();shared_first(0,opponent->position_x);shared_second(0,position_y);return;}}
 if(sequence_index==8){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){next_sequence_block();position_y=aya_surface(this);zero_motion();return;}}
 if(advance()){set_action_and_finalize(0);texture(2,60);}
 if(ENTRY(1)){dispatch_character_wave_handle(21);velocity_x=60.0;velocity_y=16.0;acceleration_y=0.15f;float packet[3];for(int angle=0;angle<360;angle+=36){packet[0]=angle+30.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}}
 if(ENTRY(2)){velocity_x*=0.25;velocity_y=2.0;}
 if(ENTRY(5)){set_action_and_finalize(0);return;}
 if(FRAME(0,3)){pending_time_stop=40;event(23);effect(115,position_x-80*facing,position_y+130.0,facing,1);sequence_window(0,5,60);secondary_cycle();}return;
}

case 611:{landing();texture(2,2);if(advance()){set_action_and_finalize(0);texture(2,60);}
 if(!sequence_index&&!frame_timer){if(frame_index==2){pending_time_stop=40;event(23);effect(115,32*facing+position_x,position_y+144.0,facing,1);sequence_window(0,1,60);secondary_cycle();}if(!frame_timer&&frame_index==8){float packet[3]={position_y==0.0?0.0f:1.0f,0.0f,0.0f};spawn(861,position_x+0.0,position_y+100.0,facing,1,packet,3);dispatch_character_wave_handle(13);}}return;
}

case 612:{
 if(!sequence_index||sequence_index==4||sequence_index==5)landing();if(sequence_index<2)texture(2,2);
 if(sequence_index==1){if(!(sequence_time%5))effect(127,position_x,0.0f,facing,-1);if(collision_result==2||collision_result==7||x_boundary()){next_sequence_block();velocity_x=-10.0;velocity_y=14.0;return;}}
 if(sequence_index==2||sequence_index==3){velocity_x+=static_cast<double>(0.15f);if(velocity_x>0.0)velocity_x=0.0;velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(5);zero_motion();position_y=aya_surface(this);return;}}if(sequence_index==4){velocity_x-=2.5;if(velocity_x<0.0)velocity_x=0.0;}
 ADVANCE_TO(0);if(FRAME(0,3)){pending_time_stop=40;event(23);effect(115,position_x-77*facing,position_y+144.0,facing,1);sequence_window(0,3,60);secondary_cycle();}
 if(ENTRY(1)){float packet[2]={0.0f,0.0f};spawn(862,position_x,position_y+45.0,facing,1,packet,1);effect(127,position_x,position_y,facing,-1);MOTION->set_oriented_components(0.0f,40.0f);dispatch_character_wave_handle(5);}
 if(sequence_index==1&&sequence_time>20)select_sequence(4);if(ENTRY(5))set_action_and_finalize(0);return;
}

case 661:{texture(2,2);if(advance()){set_action_and_finalize(9);texture(2,60);acceleration_y=0.6f;}
 if(!sequence_index&&!frame_timer){if(frame_index==2){pending_time_stop=40;event(23);effect(115,32*facing+position_x,position_y+144.0,facing,1);sequence_window(0,1,60);secondary_cycle();}if(!frame_timer&&frame_index==8){float packet[3]={position_y==0.0?0.0f:1.0f,0.0f,0.0f};spawn(861,position_x+0.0,position_y+100.0,facing,1,packet,3);dispatch_character_wave_handle(13);}}return;
}

case 662:{
 if(sequence_index==6)landing();if(sequence_index<2)texture(2,2);
 if(sequence_index==1){if(!(sequence_time%5))effect(127,position_x,0.0f,facing,-1);if(collision_result==2||collision_result==7||x_boundary()){next_sequence_block();velocity_x=-10.0;velocity_y=14.0;return;}}
 if(sequence_index==2||sequence_index==3||sequence_index==4||sequence_index==5){if(sequence_index==2||sequence_index==3){velocity_x+=static_cast<double>(0.15f);if(velocity_x>0.0)velocity_x=0.0;}velocity_y-=0.5;if(static_cast<unsigned char>(crossed())){select_sequence(6);zero_motion();position_y=aya_surface(this);return;}}
 ADVANCE_TO(0);if(FRAME(0,3)){pending_time_stop=40;event(23);effect(115,position_x-77*facing,position_y+144.0,facing,1);sequence_window(0,3,60);secondary_cycle();}
 if(ENTRY(1)){float packet[2]={0.0f,0.0f};spawn(862,position_x,position_y+45.0,facing,1,packet,2);if(position_y-aya_surface(this)<=150.0)effect(127,position_x,aya_surface(this),facing,-1);MOTION->set_oriented_components(0.0f,40.0f);dispatch_character_wave_handle(5);}
 if(sequence_index==1&&sequence_time>20){select_sequence(4);velocity_x*=0.5;}return;
}

case 695:{landing();ADVANCE_TO(0);if(FRAME(0,7)){event(55);effect(140,position_x,position_y+100.0,facing,1);effect(140,position_x,position_y+100.0,facing,1);effect(140,position_x,position_y+100.0,facing,1);effect(141,position_x,position_y+100.0,facing,-1);effect(142,position_x,position_y,facing,-1);}return;}

case 696:{landing();ADVANCE_TO(0);if(FRAME(0,3))event(29);return;}

case 710:{
 if(!sequence_index||sequence_index==6)landing();
 if(sequence_index==1||sequence_index==2){
  if(work_short_0==1){if(work_short_2<=60)++work_short_2;else{position_y=opponent->position_y;facing=-facing;float packet[3]={0.0f,35.0f,0.0f};spawn(900,static_cast<float>(-960*facing+640),position_y,facing,1,packet,3);dispatch_character_wave_handle(5);work_short_0=2;}}
  if(work_short_0==3){velocity_x=-60.0;if(x_boundary()==facing){float packet[3]={0.0f,0.0f,5.0f};spawn(900,position_x-300*facing,position_y+150.0,facing,1,packet,3);work_short_0=0;select_sequence(3);return;}}
 }
 if(sequence_index==3&&work_short_0==1){velocity_x=10.0;velocity_y=-2.0;acceleration_y=0.45f;select_sequence(4);return;}
 if(sequence_index==4||sequence_index==5){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(6);position_y=aya_surface(this);zero_motion();return;}}
 if(advance()){set_action_and_finalize(700);return;}
 if(ENTRY(1)){dispatch_character_wave_handle(5);float packet[3]={0.0f,35.0f,0.0f};spawn(900,position_x,position_y,facing,1,packet,3);}
 if(FRAME(0,2)){float packet[3]={0.0f,0.0f,5.0f};spawn(821,position_x,position_y,facing,-1,packet,3);packet[2]=6.0f;spawn(821,position_x,position_y,facing,-1,packet,3);for(int angle=0;angle<480;angle+=60){packet[0]=angle+45.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}}return;
}

case 720:{landing();if(advance()){set_action_and_finalize(700);return;}if(!frame_timer&&frame_index==8){float packet[3];float base;switch(g_battle_difficulty){case 3:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<6.0;shot+=1.0){packet[0]=shot*60.0+base;packet[1]=10.0f;packet[2]=3.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<6.0;shot+=1.0){packet[0]=shot*60.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<6.0;shot+=1.0){packet[0]=shot*60.0+30.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}case 2:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<5.0;shot+=1.0){packet[0]=shot*72.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<5.0;shot+=1.0){packet[0]=shot*72.0+36.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}case 1:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<4.0;shot+=1.0){packet[0]=shot*90.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<4.0;shot+=1.0){packet[0]=shot*90.0+45.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}case 0:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<3.0;shot+=1.0){packet[0]=shot*120.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<3.0;shot+=1.0){packet[0]=shot*120.0+60.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}}dispatch_character_wave_handle(20);}return;}

case 721:{if(!sequence_index||sequence_index==5)landing();if(sequence_index==1||sequence_index==2){velocity_y-=acceleration_y;velocity_x*=static_cast<double>(0.98f);if(velocity_y<0.0)velocity_y=0.0;}if(sequence_index==4){velocity_y-=acceleration_y;if(static_cast<unsigned char>(crossed())){select_sequence(5);zero_motion();position_y=aya_surface(this);return;}}
 if(advance()){set_action_and_finalize(700);return;}if(ENTRY(1)){velocity_y=17.5;velocity_x=static_cast<float>(static_cast<unsigned>(selector_random_roll(10)))-5.0;acceleration_y=0.5f;}if(ENTRY(3))zero_motion();if(sequence_index==3&&!frame_timer){if(frame_index==8){float packet[3];float base;switch(g_battle_difficulty){case 3:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<6.0;shot+=1.0){packet[0]=shot*60.0+base;packet[1]=10.0f;packet[2]=3.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<6.0;shot+=1.0){packet[0]=shot*60.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<6.0;shot+=1.0){packet[0]=shot*60.0+30.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}case 2:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<5.0;shot+=1.0){packet[0]=shot*72.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<5.0;shot+=1.0){packet[0]=shot*72.0+36.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}case 1:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<4.0;shot+=1.0){packet[0]=shot*90.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<4.0;shot+=1.0){packet[0]=shot*90.0+45.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}case 0:{base=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));for(float shot=0.0f;shot<3.0;shot+=1.0){packet[0]=shot*120.0+base;packet[1]=10.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,facing,1,packet,3);}for(float shot=0.0f;shot<3.0;shot+=1.0){packet[0]=shot*120.0+60.0+base;packet[1]=6.0f;packet[2]=0.0f;spawn(901,position_x,position_y+100.0,static_cast<unsigned char>(-facing),1,packet,3);}break;}}dispatch_character_wave_handle(20);}if(!frame_timer&&frame_index==15)acceleration_y=0.5f;}return;}

case 730:{landing();if(sequence_index==1&&sequence_time>60){next_sequence_block();return;}ADVANCE_TO(700);if(!sequence_index){if(frame_index<=4&&!(sequence_time%3)){work_float_0-=16.0;if(work_float_0<=-180.0)work_float_0+=360.0;float packet[3]={work_float_0,15.0f,1.0f};if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}if(!frame_timer&&frame_index==6){float packet[3]={0.0f,15.0f,0.0f};spawn(902,80*facing+position_x,position_y,facing,1,packet,3);dispatch_character_wave_handle(10);}}return;}

case 740:{
 if(!sequence_index||sequence_index==5)landing();
 if(sequence_index==1){
  ++work_short_1;--work_short_2;
  if(work_short_2<=0){
   work_short_4-=5;if(work_short_4<10)work_short_4=10;work_short_2=work_short_4;
   float packet[3];packet[1]=URAND(30)+60.0;if(packet[1]>=90.0)packet[1]=90.0f;packet[2]=1.0f;
   dispatch_character_wave_handle(22);++work_short_3;
   if(!(work_short_3%2)){JITTER_ANGLE(packet,0);ORBIT_SPAWN(packet,1680.0,100,50.0);}
   else{JITTER_ANGLE(packet,1);ORBIT_SPAWN(packet,1680.0,100,50.0);}
   if(!(work_short_3%3)){
    packet[1]=static_cast<double>(work_short_4)+static_cast<double>(work_short_4)+100.0;if(packet[1]>=100.0)packet[1]=100.0f;packet[2]=2.0f;
    if(static_cast<unsigned>(selector_random_roll(100))<50){JITTER_ANGLE(packet,0);ORBIT_SPAWN(packet,1680.0,300,150.0);}
    else{JITTER_ANGLE(packet,1);ORBIT_SPAWN(packet,1680.0,300,150.0);}
   }
  }
  if(!work_short_0){velocity_x=(640.0-position_x)*static_cast<double>(0.2f)*facing;velocity_y=(250.0-position_y)*static_cast<double>(0.2f);}
  if(work_short_4==10){next_sequence_block();work_short_3=0;work_short_4=60;return;}
 }
 if(sequence_index==2){
  if(!(work_short_1%60))owner_fighter->dispatch_character_wave_handle(10);
  ++work_short_1;--work_short_2;--work_short_3;
  work_float_0=-atan2_degrees(opponent->position_y-position_y,static_cast<float>((static_cast<double>(opponent->position_x)-position_x)*facing));work_float_1+=1.0;
  switch(g_battle_difficulty){case 3:MOTION->set_oriented_components(work_float_0,1.5f);break;case 2:MOTION->set_oriented_components(work_float_0,1.0f);break;case 1:case 0:MOTION->set_oriented_components(work_float_0,0.75f);break;}
  if(!(work_short_1%20)){float packet[3];JITTER_ANGLE(packet,0);packet[1]=URAND(30)+60.0;packet[2]=6.0f;ORBIT_SPAWN(packet,1680.0,100,50.0);}
  switch(g_battle_difficulty){
  case 3:
   if(!(work_short_1%180)){dispatch_character_wave_handle(0);float packet[3];WIDE_ANGLE(packet,0);packet[1]=30.0f;packet[2]=9.0f;ORBIT_SPAWN(packet,600.0,100,50.0);}
   if(work_short_1%180==90){dispatch_character_wave_handle(0);float packet[3];WIDE_ANGLE(packet,1);packet[1]=30.0f;packet[2]=9.0f;ORBIT_SPAWN(packet,600.0,100,50.0);}
   break;
  case 2:
   if(!(work_short_1%360)){dispatch_character_wave_handle(0);float packet[3];WIDE_ANGLE(packet,0);packet[1]=30.0f;packet[2]=9.0f;ORBIT_SPAWN(packet,600.0,100,50.0);}
   if(work_short_1%360==180){dispatch_character_wave_handle(0);float packet[3];WIDE_ANGLE(packet,1);packet[1]=30.0f;packet[2]=9.0f;ORBIT_SPAWN(packet,600.0,100,50.0);}
   break;
  }
  if(work_short_2<=0){work_short_2=10;dispatch_character_wave_handle(22);float packet[3];packet[1]=URAND(30)+120.0;packet[2]=3.0f;
   if(static_cast<unsigned>(selector_random_roll(100))<50){JITTER_ANGLE(packet,0);ORBIT_SPAWN(packet,1680.0,300,150.0);}
   else{JITTER_ANGLE(packet,1);ORBIT_SPAWN(packet,1680.0,300,150.0);}
  }
  if(!work_short_3){work_short_4-=10;if(work_short_4<5)work_short_4=5;work_short_3=work_short_4;float packet[3];packet[1]=static_cast<double>(work_short_4)+static_cast<double>(work_short_4)+100.0;if(packet[1]>=180.0)packet[1]=180.0f;packet[2]=2.0f;
   if(static_cast<unsigned>(selector_random_roll(100))<50){JITTER_ANGLE(packet,0);ORBIT_SPAWN(packet,1680.0,300,150.0);}
   else{JITTER_ANGLE(packet,1);ORBIT_SPAWN(packet,1680.0,300,150.0);}
  }
 }
 ADVANCE_TO(0);
 if(ENTRY(1)){work_short_2=60;work_short_3=60;work_short_4=60;work_float_1=0.0;float packet[3]={0.0f,0.0f,0.0f};spawn(903,position_x,position_y,facing,1,packet,3);packet[2]=4.0f;spawn(903,position_x,position_y+100.0,facing,1,packet,3);packet[2]=5.0f;spawn(903,position_x,position_y+100.0,facing,1,packet,3);facing=-1;dispatch_character_wave_handle(21);}return;
}

case 770:{ADVANCE_TO(700);if(FRAME(0,7)){byte_655=1;finalize(-1);texture(2,-1);copy_action_word();control_step=0;control_phase=1;control_word_1=0;control_delay=0;control_word_0=0;event(23);}return;}

case 791:{advance();if(FRAME(0,5))spawn(990,position_x,position_y,facing,1,0,0);if(ENTRY(1))facing=opponent->facing;if(ENTRY(2)){float packet[3]={0.0f,0.0f,0.0f};spawn(997,position_x,position_y,facing,1,packet,3);for(int angle=0;angle<360;angle+=60){packet[0]=angle+30.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}dispatch_character_wave_handle(5);}return;}

case 795:{if(!sequence_index){velocity_y-=static_cast<double>(0.3f);if(static_cast<unsigned char>(crossed())){event(30);select_sequence(1);position_y=aya_surface(this);zero_motion();return;}}ADVANCE_TO(700);return;}

case 797:{
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){
  position_x=480.0;layout(5.0f);float packet[3]={0.0f,0.0f,0.0f};
  spawn(821,position_x,position_y,facing,1,packet,3);dispatch_character_wave_handle(15);
  for(int angle=0;angle<360;angle+=60){packet[0]=angle+30.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}
  select_sequence(2);position_y=aya_surface(this);zero_motion();return;
 }ADVANCE_TO(0);return;
}

case 798:{
 if(static_cast<unsigned char>(crossed())&&sequence_index<2){
  position_x=800.0;layout(5.0f);float packet[3]={0.0f,0.0f,0.0f};
  spawn(821,position_x,position_y,facing,1,packet,3);dispatch_character_wave_handle(15);
  for(int angle=0;angle<360;angle+=60){packet[0]=angle+30.0;packet[1]=15.0f;packet[2]=1.0f;if(packet[0]>=0.0f&&packet[0]<=180.0f)spawn(821,position_x,position_y,facing,1,packet,3);else spawn(821,position_x,position_y,facing,-1,packet,3);}
  select_sequence(2);position_y=aya_surface(this);zero_motion();return;
 }ADVANCE_TO(700);return;
}

default:common_update();return;
}
    advance();
}

typedef char Aya_off_ec[(offsetof(AyaActionStateView, position_x) == 0xec) ? 1 : -1];
typedef char Aya_off_104[(offsetof(AyaActionStateView, facing) == 0x104) ? 1 : -1];
typedef char Aya_off_12c[(offsetof(AyaActionStateView, rotation_z) == 0x12c) ? 1 : -1];
typedef char Aya_off_13c[(offsetof(AyaActionStateView, current_action) == 0x13c) ? 1 : -1];
typedef char Aya_off_168[(offsetof(AyaActionStateView, owner_fighter) == 0x168) ? 1 : -1];
typedef char Aya_off_170[(offsetof(AyaActionStateView, opponent) == 0x170) ? 1 : -1];
typedef char Aya_off_17c[(offsetof(AyaActionStateView, skill_index) == 0x17c) ? 1 : -1];
typedef char Aya_off_180[(offsetof(AyaActionStateView, collision_result) == 0x180) ? 1 : -1];
typedef char Aya_off_186[(offsetof(AyaActionStateView, hit_stop) == 0x186) ? 1 : -1];
typedef char Aya_off_47e[(offsetof(AyaActionStateView, landing_slide) == 0x47e) ? 1 : -1];
typedef char Aya_off_482[(offsetof(AyaActionStateView, spirit) == 0x482) ? 1 : -1];
typedef char Aya_off_48a[(offsetof(AyaActionStateView, pending_time_stop) == 0x48a) ? 1 : -1];
typedef char Aya_off_4a8[(offsetof(AyaActionStateView, melee_invulnerable_time) == 0x4a8) ? 1 : -1];
typedef char Aya_off_4ae[(offsetof(AyaActionStateView, graze_time) == 0x4ae) ? 1 : -1];
typedef char Aya_off_4b8[(offsetof(AyaActionStateView, weather) == 0x4b8) ? 1 : -1];
typedef char Aya_off_606[(offsetof(AyaActionStateView, skill_level_2) == 0x606) ? 1 : -1];
typedef char Aya_off_60e[(offsetof(AyaActionStateView, skill_level_10) == 0x60e) ? 1 : -1];
typedef char Aya_off_655[(offsetof(AyaActionStateView, byte_655) == 0x655) ? 1 : -1];
typedef char Aya_off_6b4[(offsetof(AyaActionStateView, input_horizontal) == 0x6b4) ? 1 : -1];
typedef char Aya_off_72c[(offsetof(AyaActionStateView, fighter_category) == 0x72c) ? 1 : -1];
typedef char Aya_off_730[(offsetof(AyaActionStateView, work_short_0) == 0x730) ? 1 : -1];
typedef char Aya_off_73c[(offsetof(AyaActionStateView, work_float_0) == 0x73c) ? 1 : -1];
typedef char Aya_off_74c[(offsetof(AyaActionStateView, work_float_4) == 0x74c) ? 1 : -1];
typedef char Aya_off_750[(offsetof(AyaActionStateView, work_flag_0) == 0x750) ? 1 : -1];
typedef char Aya_off_764[(offsetof(AyaActionStateView, control_word_0) == 0x764) ? 1 : -1];
typedef char Aya_off_7a0[(offsetof(AyaActionStateView, default_center_x) == 0x7a0) ? 1 : -1];
typedef char AyaPeer_off_ec[(offsetof(AyaPeerView, position_x) == 0xec) ? 1 : -1];
typedef char AyaPeer_off_104[(offsetof(AyaPeerView, facing) == 0x104) ? 1 : -1];
typedef char AyaPeer_off_48c[(offsetof(AyaPeerView, time_stop) == 0x48c) ? 1 : -1];
}
