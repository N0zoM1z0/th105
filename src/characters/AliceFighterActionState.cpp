#include <stddef.h>
namespace th105 {
unsigned __cdecl mt19937_next_u32();
// Pointer-only primary call view; the concrete owner is not recovered.
class AliceFighterActionStateView {
public:
 virtual void scalar_delete_slot_00();
        virtual int set_action_sequence_and_finalize(short, int);
        virtual int set_action_and_finalize(short);
        virtual int select_sequence(int);
        virtual int reset_sequence();
        virtual unsigned char next_sequence_block();
        virtual int previous_sequence_block();
        virtual int set_sequence_frame(short);
         unsigned char resolve_stage_surface_landing_transition();
 unsigned char advance_frame_and_dispatch();
 int has_crossed_stage_surface_while_descending();
 void zero_velocity_acceleration();
 unsigned char try_dispatch_directional_action_208_210(int);
 void dispatch_indexed_event_member(unsigned);
 void dispatch_character_wave_handle(unsigned);
 void emit_fighter_effect_433cc0(int,float,float,unsigned char,int);
 void consume_spirit(short,int);
 int charge_card_gauge(int);
 void face_opponent_and_flip_horizontal_velocity();
 int spawn_owned_object_via_manager(int,float,float,signed char,int,const void *,int);
 void publish_texture_state(signed char,short);
 void dispatch_indexed_sequence_window_45c8b0(signed char,int,int);
 void advance_secondary_event_effect_cycle();
 void finalize_sequence_entry(int);
 void copy_action_word_176_to_174();
 void update_common_action_state();
 __forceinline void idle_motion() {
  if(!landing_slide)zero_velocity_acceleration();else {
   if(velocity_x>0.0){velocity_x-=0.5;if(velocity_x<0.0){zero_velocity_acceleration();landing_slide=0;}}
   if(velocity_x<0.0){velocity_x+=0.5;if(velocity_x>0.0){zero_velocity_acceleration();landing_slide=0;}}
  }
 }
 __forceinline void dash_dust(bool reverse) {
  double base=position_x+50.0;
  emit_fighter_effect_433cc0(124,
   static_cast<float>(base-static_cast<float>(mt19937_next_u32()%100u)),
   static_cast<float>(static_cast<float>(mt19937_next_u32()%200u)+position_y),
   reverse?static_cast<unsigned char>(-facing):static_cast<unsigned char>(facing),1);
 }
 void dispatch_action_state();
 unsigned char unknown_004[0xe8];
 float position_x;
 float position_y;
 float velocity_x;
 float velocity_y;
 unsigned char unknown_0fc[0x4];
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
 unsigned char unknown_148[0x28];
 AliceFighterActionStateView * opponent;
 short health;
 unsigned char unknown_176[0xa];
 int collision_result;
 unsigned char unknown_184[0x2];
 short hit_stop;
 unsigned char unknown_188[0x2f6];
 unsigned char landing_slide;
 unsigned char unknown_47f[0x3];
 short spirit;
 unsigned char unknown_484[0x6];
 short pending_time_stop;
 short time_stop;
 unsigned char unknown_48e[0x1a];
 short melee_invulnerable_time;
 unsigned char unknown_4aa[0x2];
 short bullet_invulnerable_time;
 unsigned short graze_time;
 unsigned char unknown_4b0[0x8];
 unsigned weather;
 unsigned char unknown_4bc[0x149];
 signed char skill_level_1;
 unsigned char unknown_606[0x3];
 signed char skill_level_5;
 unsigned char unknown_60a[0x5];
 signed char skill_level_11;
 unsigned char unknown_610[0x45];
 unsigned char byte_655;
 unsigned char unknown_656[0x5e];
 int input_horizontal;
 int input_vertical;
 unsigned input_a;
 int input_b;
 int input_c;
 int input_d;
 unsigned char unknown_6cc[0x60];
 unsigned char fighter_category;
 unsigned char unknown_72d[0x3];
 short work_short_0;
 union {short work_short_1; unsigned char byte_732;};
 short work_short_2;
 short work_short_3;
 unsigned char unknown_738[0x4];
 float work_float_0;
 float work_float_1;
 unsigned char unknown_744[0xc];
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
 union {int field_7a4; struct {short word_7a4; short word_7a6;};};
 unsigned char unknown_7a8[0x4];
 short word_7ac;
 unsigned char unknown_7ae[0x2];
 float field_7b0[4];
 float field_7c0[4];
 unsigned char byte_7d0;
};
struct AliceFighterScratchView { void reset(); };
float __fastcall alice_stage_surface_height_at_x(AliceFighterActionStateView *);
int __fastcall is_y_at_or_below_stage_surface(void *);
extern int g_battle_difficulty;
unsigned __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int);
float __cdecl atan2_degrees(float,float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
typedef char check_x_ec[offsetof(AliceFighterActionStateView,position_x)==0xec?1:-1];
typedef char check_y_f0[offsetof(AliceFighterActionStateView,position_y)==0xf0?1:-1];
typedef char check_velocity_x_f4[offsetof(AliceFighterActionStateView,velocity_x)==0xf4?1:-1];
typedef char check_velocity_y_f8[offsetof(AliceFighterActionStateView,velocity_y)==0xf8?1:-1];
typedef char check_acceleration_y_100[offsetof(AliceFighterActionStateView,acceleration_y)==0x100?1:-1];
typedef char check_facing_104[offsetof(AliceFighterActionStateView,facing)==0x104?1:-1];
typedef char check_orientation_12c[offsetof(AliceFighterActionStateView,rotation_z)==0x12c?1:-1];
typedef char check_action_id_13c[offsetof(AliceFighterActionStateView,current_action)==0x13c?1:-1];
typedef char check_sequence_index_13e[offsetof(AliceFighterActionStateView,sequence_index)==0x13e?1:-1];
typedef char check_frame_index_140[offsetof(AliceFighterActionStateView,frame_index)==0x140?1:-1];
typedef char check_frame_timer_142[offsetof(AliceFighterActionStateView,frame_timer)==0x142?1:-1];
typedef char check_time_counter_144[offsetof(AliceFighterActionStateView,sequence_time)==0x144?1:-1];
typedef char check_related_170[offsetof(AliceFighterActionStateView,opponent)==0x170?1:-1];
typedef char check_word_174[offsetof(AliceFighterActionStateView,health)==0x174?1:-1];
typedef char check_field_180[offsetof(AliceFighterActionStateView,collision_result)==0x180?1:-1];
typedef char check_word_186[offsetof(AliceFighterActionStateView,hit_stop)==0x186?1:-1];
typedef char check_byte_47e[offsetof(AliceFighterActionStateView,landing_slide)==0x47e?1:-1];
typedef char check_word_482[offsetof(AliceFighterActionStateView,spirit)==0x482?1:-1];
typedef char check_word_48a[offsetof(AliceFighterActionStateView,pending_time_stop)==0x48a?1:-1];
typedef char check_word_48c[offsetof(AliceFighterActionStateView,time_stop)==0x48c?1:-1];
typedef char check_word_4a8[offsetof(AliceFighterActionStateView,melee_invulnerable_time)==0x4a8?1:-1];
typedef char check_word_4ac[offsetof(AliceFighterActionStateView,bullet_invulnerable_time)==0x4ac?1:-1];
typedef char check_word_4ae[offsetof(AliceFighterActionStateView,graze_time)==0x4ae?1:-1];
typedef char check_field_4b8[offsetof(AliceFighterActionStateView,weather)==0x4b8?1:-1];
typedef char check_byte_605[offsetof(AliceFighterActionStateView,skill_level_1)==0x605?1:-1];
typedef char check_byte_609[offsetof(AliceFighterActionStateView,skill_level_5)==0x609?1:-1];
typedef char check_byte_60f[offsetof(AliceFighterActionStateView,skill_level_11)==0x60f?1:-1];
typedef char check_byte_655[offsetof(AliceFighterActionStateView,byte_655)==0x655?1:-1];
typedef char check_field_6b4[offsetof(AliceFighterActionStateView,input_horizontal)==0x6b4?1:-1];
typedef char check_field_6b8[offsetof(AliceFighterActionStateView,input_vertical)==0x6b8?1:-1];
typedef char check_field_6bc[offsetof(AliceFighterActionStateView,input_a)==0x6bc?1:-1];
typedef char check_field_6c0[offsetof(AliceFighterActionStateView,input_b)==0x6c0?1:-1];
typedef char check_field_6c4[offsetof(AliceFighterActionStateView,input_c)==0x6c4?1:-1];
typedef char check_field_6c8[offsetof(AliceFighterActionStateView,input_d)==0x6c8?1:-1];
typedef char check_byte_72c[offsetof(AliceFighterActionStateView,fighter_category)==0x72c?1:-1];
typedef char check_word_730[offsetof(AliceFighterActionStateView,work_short_0)==0x730?1:-1];
typedef char check_byte_732[offsetof(AliceFighterActionStateView,byte_732)==0x732?1:-1];
typedef char check_word_732[offsetof(AliceFighterActionStateView,work_short_1)==0x732?1:-1];
typedef char check_word_734[offsetof(AliceFighterActionStateView,work_short_2)==0x734?1:-1];
typedef char check_word_736[offsetof(AliceFighterActionStateView,work_short_3)==0x736?1:-1];
typedef char check_field_73c[offsetof(AliceFighterActionStateView,work_float_0)==0x73c?1:-1];
typedef char check_field_740[offsetof(AliceFighterActionStateView,work_float_1)==0x740?1:-1];
typedef char check_byte_750[offsetof(AliceFighterActionStateView,work_flag_0)==0x750?1:-1];
typedef char check_byte_751[offsetof(AliceFighterActionStateView,work_flag_1)==0x751?1:-1];
typedef char check_word_764[offsetof(AliceFighterActionStateView,control_word_0)==0x764?1:-1];
typedef char check_word_766[offsetof(AliceFighterActionStateView,control_word_1)==0x766?1:-1];
typedef char check_word_768[offsetof(AliceFighterActionStateView,control_delay)==0x768?1:-1];
typedef char check_word_76a[offsetof(AliceFighterActionStateView,control_phase)==0x76a?1:-1];
typedef char check_word_76c[offsetof(AliceFighterActionStateView,control_step)==0x76c?1:-1];
typedef char check_word_7a0[offsetof(AliceFighterActionStateView,default_center_x)==0x7a0?1:-1];
typedef char check_word_7a2[offsetof(AliceFighterActionStateView,default_center_y)==0x7a2?1:-1];
typedef char check_word_7a4[offsetof(AliceFighterActionStateView,word_7a4)==0x7a4?1:-1];
typedef char check_word_7a6[offsetof(AliceFighterActionStateView,word_7a6)==0x7a6?1:-1];
typedef char check_field_7a4[offsetof(AliceFighterActionStateView,field_7a4)==0x7a4?1:-1];
typedef char check_word_7ac[offsetof(AliceFighterActionStateView,word_7ac)==0x7ac?1:-1];
typedef char check_field_7b0[offsetof(AliceFighterActionStateView,field_7b0)==0x7b0?1:-1];
typedef char check_field_7c0[offsetof(AliceFighterActionStateView,field_7c0)==0x7c0?1:-1];
typedef char check_byte_7d0[offsetof(AliceFighterActionStateView,byte_7d0)==0x7d0?1:-1];
}
// JP1.06a Alice Fighter +0x28 root; offsets retain descriptive names where semantics are unknown.
// See docs/ALICE_FIGHTER_UPDATE_2026_10_25.md.

namespace th105 {
#define D(x) static_cast<double>(x)
#define RESOLVE() resolve_stage_surface_landing_transition()
#define FRAME() advance_frame_and_dispatch()
#define ZERO() zero_velocity_acceleration()
#define CROSSED() static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
#define GROUND() alice_stage_surface_height_at_x(this)
#define ACTION(x) set_action_and_finalize(x)
#define SEQUENCE(x) select_sequence(x)
#define BLOCK() next_sequence_block()
#define GATE(x) try_dispatch_directional_action_208_210(x)
#define EVENT(x) dispatch_indexed_event_member(x)
#define WAVE(x) dispatch_character_wave_handle(x)
#define ADJUST(x,y) consume_spirit(x,y)
#define SCALE(x) charge_card_gauge(x)
#define EFFECT(n,x,y,d,z) emit_fighter_effect_433cc0(n,x,y,d,z)
#define SPAWN(n,x,y,d,z,p,c) spawn_owned_object_via_manager(n,x,y,d,z,p,c)
void AliceFighterActionStateView::dispatch_action_state()
{


 default_center_x=0; default_center_y=100;
 ++word_7ac; if(word_7ac>=360) word_7ac=0;
 if(health<=0) field_7a4=0;
 if(current_action>149 && current_action<159 && work_flag_1==0) {
  work_flag_1=1;
  if(current_action>149 && current_action<154)
   SPAWN(998,static_cast<float>(60*facing+position_x),static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),1,0,0);
  if(current_action>153 && current_action<158)
   SPAWN(998,static_cast<float>(60*facing+position_x),static_cast<float>(position_y+60.0),static_cast<unsigned char>(facing),1,0,0);
  if(current_action==158)
   SPAWN(998,static_cast<float>(60*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,0,0);
 }
 if(hit_stop!=0 || opponent->time_stop!=0) return;
 switch(current_action) {
case 0: RESOLVE();if(velocity_x==0.0)landing_slide=0;idle_motion();break;
case 1: RESOLVE();idle_motion();if(FRAME()&&!frame_index)ACTION(2);return;
case 2: RESOLVE();idle_motion();break;
case 3: RESOLVE();idle_motion();if(FRAME()&&!frame_index)ACTION(0);return;
case 4: RESOLVE();velocity_x=6.0;break;
case 5: RESOLVE();velocity_x=-6.0;break;

    case 6:
        if (!static_cast<unsigned short>(sequence_index)) {
            resolve_stage_surface_landing_transition();
            if (!static_cast<unsigned short>(sequence_index) && !landing_slide)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y =
                velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                position_y = alice_stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (static_cast<unsigned>(sequence_time)
            || static_cast<unsigned short>(frame_timer)
            || static_cast<unsigned short>(frame_index)
            || static_cast<unsigned short>(sequence_index) != 1)
            return;
        velocity_x = 0.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        landing_slide = 0;
        return;

    case 7:
        if (!static_cast<unsigned short>(sequence_index)) {
            resolve_stage_surface_landing_transition();
            if (!static_cast<unsigned short>(sequence_index) && !landing_slide)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y =
                velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                position_y = alice_stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (static_cast<unsigned>(sequence_time)
            || static_cast<unsigned short>(frame_timer)
            || static_cast<unsigned short>(frame_index)
            || static_cast<unsigned short>(sequence_index) != 1)
            return;
        velocity_x = 5.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        landing_slide = 0;
        return;

    case 8:
        if (!static_cast<unsigned short>(sequence_index)) {
            resolve_stage_surface_landing_transition();
            if (!static_cast<unsigned short>(sequence_index) && !landing_slide)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y =
                velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                position_y = alice_stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (static_cast<unsigned>(sequence_time)
            || static_cast<unsigned short>(frame_timer)
            || static_cast<unsigned short>(frame_index)
            || static_cast<unsigned short>(sequence_index) != 1)
            return;
        velocity_x = -5.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        landing_slide = 0;
        return;


    case 9:
        if (!acceleration_y)
            acceleration_y = 0.6000000238418579f;
        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        break;

    case 10:
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_frame_and_dispatch()) {
            if (!static_cast<unsigned>(input_vertical))
                set_action_and_finalize(0);
            else
                set_action_and_finalize(2);
        }
        return;


    case 197: {


        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action_and_finalize(700);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action_and_finalize(0);
            if (input_vertical > 0)
                set_action_and_finalize(1);
        }
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 8)
            zero_velocity_acceleration();
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 13) {
            if (position_x > opponent->position_x)
                facing = -1;
            if (position_x < opponent->position_x)
                facing = 1;
        }
        return;
    }

    case 198: {


        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action_and_finalize(700);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action_and_finalize(0);
            if (input_vertical > 0)
                set_action_and_finalize(1);
        }
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 8)
            zero_velocity_acceleration();
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 13) {
            if (position_x > opponent->position_x)
                facing = -1;
            if (position_x < opponent->position_x)
                facing = 1;
        }
        return;
    }

    case 199: {


        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action_and_finalize(700);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action_and_finalize(0);
            if (input_vertical > 0)
                set_action_and_finalize(1);
        }
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 5) {
            if (position_x > opponent->position_x)
                facing = -1;
            if (position_x < opponent->position_x)
                facing = 1;
        }
        return;
    }

    case 200: {

        int input_product;

        resolve_stage_surface_landing_transition();
        landing_slide = 1;
        if (velocity_x > 9.0f) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 9.0f)
                velocity_x = 9.0f;
        }
        advance_frame_and_dispatch();
        if (static_cast<unsigned short>(sequence_index) == 1) {
            if (!(sequence_time % 5)) {
                dash_dust(false);
            }
            if (input_vertical<0) {
                input_product = static_cast<signed char>(static_cast<unsigned char>(facing))
                    * input_horizontal;
                if (input_product > 0)
                    set_action_and_finalize(212);
                else
                    set_action_and_finalize(211);
                return;
            }
            ++work_short_0;
            if ((facing*input_horizontal<=0 && work_short_0>5) || work_short_0>45) {
                set_action_and_finalize(204);
                return;
            }
        }
        if (!static_cast<unsigned short>(sequence_index)
            && static_cast<unsigned short>(frame_index) == 2
            && !static_cast<unsigned short>(frame_timer)) {
            velocity_x = 10.0f;
            emit_fighter_effect_433cc0(
                125,
                position_x + static_cast<float>(80 * facing),
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    }

    case 201: {


        if (!static_cast<unsigned short>(sequence_index)
            && static_cast<__int16>(static_cast<unsigned short>(frame_index)) <= 1)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned short>(sequence_index) == 3) {
            resolve_stage_surface_landing_transition();
            velocity_x = static_cast<float>(velocity_x + 2.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && !(sequence_time % 5)) {
            dash_dust(true);
        }
        if (static_cast<__int16>(static_cast<unsigned short>(sequence_index)) < 3) {
            velocity_y =
                velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = alice_stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(0);
            velocity_x = 0.0f;
            return;
        }
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 2) {
            velocity_x = -10.0f;
            velocity_y = 4.5f;
            acceleration_y = 0.6000000238418579f;
            emit_fighter_effect_433cc0(
                125,
                position_x,
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(-facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(-facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    }

    case 202: {


        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = alice_stage_surface_height_at_x(this);
            set_action_and_finalize(10);
            return;
        }
        if ((static_cast<unsigned short>(sequence_index) == 1 || static_cast<unsigned short>(sequence_index) == 2)
            && !(sequence_time % 5)) {
            dash_dust(false);
        }
        advance_frame_and_dispatch();
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 2) {
            work_short_0 = 0;
            velocity_x = 8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_fighter_effect_433cc0(
                125,
                position_x + static_cast<float>(80 * facing),
                static_cast<float>(position_y + 110.0),
                static_cast<unsigned char>(facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 110.0),
                static_cast<unsigned char>(facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case 203: {


        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = alice_stage_surface_height_at_x(this);
            frame_timer = 0;
            set_action_and_finalize(10);
            return;
        }
        if (static_cast<__int16>(static_cast<unsigned short>(sequence_index)) < 3
            && !(sequence_time % 5)) {
            dash_dust(true);
        }
        advance_frame_and_dispatch();
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 1) {
            velocity_x = -8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_fighter_effect_433cc0(
                125,
                position_x,
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case 204:
        resolve_stage_surface_landing_transition();
        velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            landing_slide = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(0);
            landing_slide = 0;
        }
        return;


    case 208:
        if (!static_cast<unsigned short>(sequence_index))
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (static_cast<__int16>(static_cast<unsigned short>(sequence_index)) > 0) {
            velocity_y = velocity_y - acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        advance_frame_and_dispatch();
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            velocity_x = 0.0f;
            velocity_y = 19.0f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_fighter_effect_433cc0(
                63,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        }
        return;

    case 211:
        if (!static_cast<unsigned short>(sequence_index))
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (static_cast<__int16>(static_cast<unsigned short>(sequence_index)) > 0) {
            velocity_y = velocity_y - acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        advance_frame_and_dispatch();
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            velocity_x = 2.0f;
            velocity_y = 19.0f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_fighter_effect_433cc0(
                63,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        }
        return;


    case 214: {
        if (FRAME()) { ACTION(9); return; }
        if (sequence_time==0) {
            if (frame_timer==0 && frame_index==0 && sequence_index==1) EVENT(31);
            if (sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==6) { ACTION(9); return; }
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
                    velocity_x = lookup_orientation_cosine_quantized_abs(work_float_1) * work_float_0;
                    velocity_y = lookup_orientation_sine_quantized_abs(work_float_1) * work_float_0;
                    if (position_y > 680.0 && velocity_y > 0.0) velocity_y = 0.0f;
                    work_float_0 = static_cast<float>(work_float_0 + static_cast<double>(0.3f));
                    if (work_float_0 > 12.0f) work_float_0 = 12.0f;
                    if (weather == 0) consume_spirit(5, 1);
                    else consume_spirit(10, 1);
                    rotation_z = -work_float_1;
                    if (velocity_x < 0.0) rotation_z = 180.0 - work_float_1;
                    if (velocity_x < 0.0 && sequence_index == 1) select_sequence(3);
                    if (velocity_x >= 0.0 && sequence_index == 3) select_sequence(1);
                    if (velocity_x < 0.0 && sequence_index == 2) select_sequence(4);
                    if (velocity_x >= 0.0 && sequence_index == 4) select_sequence(2);
                    if (sequence_time % 5 == 1) {
                        emit_fighter_effect_433cc0(125,                         lookup_orientation_cosine_quantized_abs(work_float_1) * 100.0 * facing + position_x,                         lookup_orientation_sine_quantized_abs(work_float_1) * 100.0 + position_y + 100.0,                         facing, 1);
                    }
                    if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                        if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                            reinterpret_cast<AliceFighterScratchView *>(reinterpret_cast<unsigned char *>(this)+4)->reset();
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
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    position_y = alice_stage_surface_height_at_x(this);
                    velocity_y = 0.0f;
                    acceleration_y = 0.0f;
                    if (sequence_index < 5) {
                        reinterpret_cast<AliceFighterScratchView *>(reinterpret_cast<unsigned char *>(this)+4)->reset();
                        set_action_and_finalize(215);
                    }
                    else {
                        set_action_and_finalize(10);
                        zero_velocity_acceleration();
                    }
                }
                return;
            }
    case 215:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - 0.75);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 0.75);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        return;


    case 220:
        if (!static_cast<unsigned short>(sequence_index))
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (static_cast<__int16>(static_cast<unsigned short>(sequence_index)) > 0) {
            velocity_y = velocity_y - acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        advance_frame_and_dispatch();
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            velocity_x = 0.0f;
            velocity_y = 19.0f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_fighter_effect_433cc0(
                63,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        }
        return;

    case 209:
    case 212:
    case 221:
        if (!static_cast<unsigned short>(sequence_index))
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (static_cast<__int16>(static_cast<unsigned short>(sequence_index)) > 0) {
            velocity_y = velocity_y - acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        advance_frame_and_dispatch();
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            velocity_x = 9.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_fighter_effect_433cc0(
                63,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        }
        return;

    case 210:
    case 222:
        if (!static_cast<unsigned short>(sequence_index))
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (static_cast<__int16>(static_cast<unsigned short>(sequence_index)) > 0) {
            velocity_y = velocity_y - acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        advance_frame_and_dispatch();
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            velocity_x = -9.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_fighter_effect_433cc0(
                63,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        }
        return;

    case 223: {


        resolve_stage_surface_landing_transition();
        landing_slide = 1;
        advance_frame_and_dispatch();
        if (static_cast<unsigned short>(sequence_index) == 1) {
            if (!(sequence_time % 5)) {
                dash_dust(false);
            }
            ++work_short_0;
            if ((facing*input_horizontal<=0 && work_short_0>=13) || work_short_0>45) {
                set_action_and_finalize(204);
                return;
            }
        }
        if (!static_cast<unsigned short>(sequence_index)
            && static_cast<unsigned short>(frame_index) == 4
            && !static_cast<unsigned short>(frame_timer)) {
            velocity_x = 5.0f;
            emit_fighter_effect_433cc0(
                125,
                position_x + static_cast<float>(80 * facing),
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    }


    case 224: {


        if (!sequence_index && frame_index <= 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned short>(sequence_index) == 3) {
            resolve_stage_surface_landing_transition();
            velocity_x = static_cast<float>(velocity_x + 2.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && !(sequence_time % 5)) {
            dash_dust(true);
        }
        if (static_cast<short>(static_cast<unsigned short>(sequence_index)) < 3) {
            velocity_y =
                velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = alice_stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(0);
            velocity_x = 0.0f;
            return;
        }
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 2) {
            velocity_x = -10.0f;
            velocity_y = 4.5f;
            acceleration_y = 0.6000000238418579f;
            emit_fighter_effect_433cc0(
                125,
                position_x,
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(-facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(-facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    }

    case 225: {


        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = alice_stage_surface_height_at_x(this);
            set_action_and_finalize(10);
            return;
        }
        if ((static_cast<unsigned short>(sequence_index) == 1 || static_cast<unsigned short>(sequence_index) == 2)
            && !(sequence_time % 5)) {
            dash_dust(true);
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(9);
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            velocity_x = -8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_fighter_effect_433cc0(
                125,
                position_x,
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    }

    case 226: {


        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = alice_stage_surface_height_at_x(this);
            set_action_and_finalize(10);
            return;
        }
        if ((static_cast<unsigned short>(sequence_index) == 1 || static_cast<unsigned short>(sequence_index) == 2)
            && !(sequence_time % 5)) {
            dash_dust(false);
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(9);
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            work_short_0 = 0;
            velocity_x = 8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_fighter_effect_433cc0(
                125,
                position_x + static_cast<float>(80 * facing),
                static_cast<float>(position_y + 110.0),
                static_cast<unsigned char>(facing),
                1);
            emit_fighter_effect_433cc0(
                126,
                position_x,
                static_cast<float>(position_y + 110.0),
                static_cast<unsigned char>(facing),
                1);
            dispatch_indexed_event_member(0x1Fu);
        }
        if (!sequence_time
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 3)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }


    case 300:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
        if (landing_slide) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 2) {
            dispatch_indexed_event_member(0x1Bu);
            landing_slide = 0;
        }
        return;

    case 301: {
        float spawn_payload[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
        if (landing_slide) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 2) {
            spawn_payload[0] = 0.0f;
            spawn_payload[1] = 0.0f;
            spawn_payload[2] = 1.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                849,
                position_x + static_cast<float>(30 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 100.0),
                facing_value,
                1,
                spawn_payload,
                3);
        }
        return;
    }

    case 302: {
        float spawn_payload[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        if (landing_slide) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 3) {
            dispatch_indexed_event_member(0x1Du);
            spawn_payload[0] = 0.0f;
            spawn_payload[1] = 0.0f;
            spawn_payload[2] = 8.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                849,
                position_x + static_cast<float>(110 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 105.0),
                facing_value,
                1,
                spawn_payload,
                3);
        }
        return;
    }

    case 303:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
        if (static_cast<signed char>(landing_slide) > 0
            || velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - 0.6000000238418579);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(2);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 2)
            velocity_x = 6.0f;
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 3)
            dispatch_indexed_event_member(0x1Cu);
        return;


    case 304: {
        float spawn_payload[3];
        int spawn_index;
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        if (velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (frame_index >= 4
            && frame_index <= 6) {
            if (static_cast<__int16>(static_cast<unsigned short>(work_short_0)) % 4 == 0
                && work_short_1 <= 4) {
                spawn_index = work_short_1;
                spawn_payload[0] = static_cast<float>(-10.0 - 13.0 * spawn_index);
                spawn_payload[1] = 30.0f;
                spawn_payload[2] = 11.0f;
                facing_value = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(
                    849,
                    static_cast<float>(position_x + 30.0),
                    static_cast<float>(position_y + 100.0),
                    facing_value,
                    1,
                    spawn_payload,
                    3);
                ++work_short_1;
            }
            ++work_short_0;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(2);
        return;
    }

    case 305:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        if (frame_index > 3) {
            velocity_x = static_cast<float>(velocity_x - 0.75);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 2)
            dispatch_indexed_event_member(0x1Du);
        return;

    case 306:
        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(9);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 4)
            dispatch_indexed_event_member(0x1Bu);
        return;


    case 307: {
        float spawn_payload[3];
        int facing_value;

        if (frame_index >= 11)
            velocity_y =
                velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
            && frame_index >= 11) {
            set_action_and_finalize(10);
            zero_velocity_acceleration();
            position_y = alice_stage_surface_height_at_x(this);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(9);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 3) {
            dispatch_indexed_event_member(0x1Du);
            spawn_payload[0] = 0.0f;
            spawn_payload[1] = 0.0f;
            spawn_payload[2] = 16.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                849,
                position_x + static_cast<float>(50 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 140.0),
                facing_value,
                1,
                spawn_payload,
                3);
        }
        return;
    }

    case 308: {
        float spawn_payload[3];

        int i;

        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(9);
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1)
            dispatch_indexed_event_member(0x1Du);
        if (!static_cast<unsigned short>(sequence_index)) {
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 4) {

                for (i = 0; i < 6; ++i) {
                    spawn_payload[0] = static_cast<float>(-static_cast<float>(i) * 60.0);
                    spawn_payload[1] = 13.0f;
                    spawn_payload[2] = 17.0f;
                    spawn_owned_object_via_manager(
                        849,
                        position_x + static_cast<float>(25 * facing),
                        static_cast<float>(position_y + 95.0),
                        static_cast<unsigned char>(facing),
                        1,
                        spawn_payload,
                        3);
                    ++work_short_1;
                }
            }
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 5) {
                velocity_x = -4.0f;
                velocity_y = 8.0f;
            }
        }
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(sequence_index) == 1)
            collision_result = 0;
        return;
    }

    case 309: {
        float spawn_payload[3];

        int i;

        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            position_y = alice_stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(9);
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1)
            dispatch_indexed_event_member(0x1Du);
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 3) {

            for (i = 0; i < 6; ++i) {
                spawn_payload[0] = static_cast<float>(-static_cast<float>(i) * 60.0);
                spawn_payload[1] = 13.0f;
                spawn_payload[2] = 24.0f;
                spawn_owned_object_via_manager(
                    849,
                    position_x + static_cast<float>(30 * facing),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing),
                    1,
                    spawn_payload,
                    3);
                ++work_short_1;
            }
        }
        if (static_cast<unsigned short>(sequence_index) == 2
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 4)
            acceleration_y = 0.5f;
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(sequence_index) == 1)
            collision_result = 0;
        return;
    }

    case 310: {
        double next_y;

        if (static_cast<unsigned>(collision_result)) {
            if (static_cast<__int16>(++work_short_0) > 5) {
                collision_result = 0;
                work_short_0 = 0;
            }
        }
        if (static_cast<unsigned short>(sequence_index) == 1) {
            if (!static_cast<unsigned>(sequence_time))
                velocity_x = 15.0f;
            if (!(sequence_time % 8))
                dispatch_indexed_event_member(0x1Bu);
            if (static_cast<unsigned>(collision_result)) {
                if (static_cast<__int16>(++work_short_0) > 5) {
                    collision_result = 0;
                    work_short_0 = 0;
                }
            }
            if (sequence_time > 30) {
                next_sequence_block();
                velocity_y = 6.0f;
                velocity_x =
                    static_cast<float>(velocity_x * 0.5);
            }
        }
        if (static_cast<unsigned short>(sequence_index) == 2) {
            velocity_y -= acceleration_y;
            next_y = static_cast<double>(velocity_y) + position_y;
            if (alice_stage_surface_height_at_x(this) >= next_y) {
                velocity_y = 0.0f;
                position_y = alice_stage_surface_height_at_x(this);
                set_action_and_finalize(9);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(9);
            return;
        }
        return;
    }

    case 320:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
        if (frame_index > 1) {
            velocity_x = static_cast<float>(velocity_x - 2.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 2) {
            dispatch_indexed_event_member(0x1Cu);
            landing_slide = 0;
        }
        return;

    case 321:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
            if (frame_index > 3) {
                velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (advance_frame_and_dispatch())
                set_action_and_finalize(0);
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 3) {
                dispatch_indexed_event_member(0x1Cu);
                velocity_x = 10.0f;
                landing_slide = 0;
            }
        return;


    case 322: {
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        velocity_x = static_cast<float>(velocity_x - 1.5);
            if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (!input_a)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            set_action_and_finalize(0);
            return;
        }
        if (!static_cast<unsigned short>(sequence_index)) {
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 7) {
                if (work_flag_0 == 1) {
                    next_sequence_block();
                    facing_value = static_cast<unsigned char>(facing);
                    emit_fighter_effect_433cc0(
                        62,
                        position_x - static_cast<float>(33 * static_cast<signed char>(facing_value)),
                        static_cast<float>(position_y + 112.0),
                        facing_value,
                        -1);
                    return;
                }
                velocity_x = 15.0f;
            }
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 9) {
                dispatch_indexed_event_member(0x1Du);
                landing_slide = 0;
            }
        }
        if (static_cast<unsigned short>(sequence_index) == 1) {
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 11)
                velocity_x = 19.0f;
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 12)
                dispatch_indexed_event_member(0x1Du);
        }
        return;
    }



 case 400: {
  RESOLVE(); if(input_b==0) work_flag_0=0;
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   if(static_cast<signed char>(work_flag_0)==1) {
    SEQUENCE(4);
    EFFECT(62,static_cast<float>(25*facing+position_x),static_cast<float>(position_y+148.0),static_cast<unsigned char>(facing),1);
    float packet[3]={-74,100,0};
    SPAWN(802,static_cast<float>(position_x-74*facing),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(2); ADJUST(200,45); collision_result=1; SCALE(30); return;
   }
   float packet[3]={-74,100,0};
   SPAWN(801,static_cast<float>(position_x-74*facing),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),1,packet,3);
   WAVE(2); ADJUST(200,45); collision_result=1; SCALE(30);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) { ACTION(0); return; }
  if(sequence_index==2 && sequence_time>=20) BLOCK();
  if(sequence_index==4 && sequence_time>=25) BLOCK();
  if(sequence_index==6 && sequence_time>=40) BLOCK();
  return;
 }

    case 401: {
        float spawn_payload[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (!static_cast<unsigned>(input_b))
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            spawn_payload[0] = -74.0f;
            spawn_payload[1] = 100.0f;
            spawn_payload[2] = 0.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(803,
                position_x - static_cast<float>(74 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 104.0),
                facing_value, 1, spawn_payload, 3);
            dispatch_character_wave_handle(2);
            collision_result = 1;
            consume_spirit(200, 45);
            charge_card_gauge(30);
        }
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 4) {
            set_action_and_finalize(0);
            return;
        }
        if (static_cast<unsigned short>(sequence_index) == 2 && sequence_time >= 30)
            next_sequence_block();
        if (static_cast<unsigned short>(sequence_index) == 4 && sequence_time >= 25)
            next_sequence_block();
        if (static_cast<unsigned short>(sequence_index) == 6 && sequence_time >= 45)
            next_sequence_block();
        return;
    }


    case 402: {
        float spawn_payload[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action_and_finalize(2);
        if (!static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 4) {
            spawn_payload[0] = 0.0f;
            spawn_payload[1] = 0.0f;
            spawn_payload[2] = 7.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(801,
                position_x + static_cast<float>(20 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 90.0),
                facing_value, 1, spawn_payload, 3);
            dispatch_character_wave_handle(2);
            consume_spirit(200, 45);
            collision_result = 1;
            charge_card_gauge(30);
        }
        return;
    }

    case 404: {
  if(sequence_index==8) RESOLVE();
  if(sequence_index==3 || sequence_index==7) velocity_y-=acceleration_y;
  if(CROSSED() && sequence_index<=7) { SEQUENCE(8); position_y=GROUND(); ZERO(); return; }
  if(input_b==0) work_flag_0=0;
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   if(static_cast<signed char>(work_flag_0)==1) {
    SEQUENCE(4); EFFECT(62,static_cast<float>(25*facing+position_x),static_cast<float>(position_y+148.0),static_cast<unsigned char>(facing),1);
    float packet[3]={-74,100,0};
    SPAWN(802,static_cast<float>(position_x-74*facing),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(2); ADJUST(200,45); collision_result=1; SCALE(30); return;
   }
   float packet[3]={-74,100,0};
   SPAWN(801,static_cast<float>(position_x-74*facing),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),1,packet,3);
   WAVE(2); ADJUST(200,45); collision_result=1; SCALE(30);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) { ACTION(9); return; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==8) ACTION(9);
  if(sequence_index==2 && sequence_time>=20) BLOCK();
  if(sequence_index==4 && sequence_time>=25) BLOCK();
  if(sequence_index==6 && sequence_time>=40) BLOCK();
  return;
 }
 case 406: {
  if(sequence_index==8) RESOLVE();
  if(sequence_index==3 || sequence_index==7) velocity_y-=acceleration_y;
  if(CROSSED() && sequence_index<=7) { SEQUENCE(8); position_y=GROUND(); ZERO(); return; }
  if(input_b==0) work_flag_0=0;
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   if(static_cast<signed char>(work_flag_0)==1) {
    SEQUENCE(4); EFFECT(62,static_cast<float>(25*facing+position_x),static_cast<float>(position_y+148.0),static_cast<unsigned char>(facing),1);
    float packet[3]={-74,100,1};
    SPAWN(802,static_cast<float>(position_x-74*facing),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(2); ADJUST(200,45); collision_result=1; SCALE(30); return;
   }
   float packet[3]={-74,100,1};
   SPAWN(801,static_cast<float>(position_x-74*facing),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),1,packet,3);
   WAVE(2); ADJUST(200,45); collision_result=1; SCALE(30);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) { ACTION(9); return; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==8) ACTION(9);
  if(sequence_index==2 && sequence_time>=20) BLOCK();
  if(sequence_index==4 && sequence_time>=25) BLOCK();
  if(sequence_index==6 && sequence_time>=40) BLOCK();
  return;
 }
 case 408: {
        float spawn_payload[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        velocity_x = static_cast<float>(velocity_x - 0.25);
            if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            landing_slide = 0;
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 2) {
            spawn_payload[0] = 0.0f;
            spawn_payload[1] = 0.0f;
            spawn_payload[2] = 19.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                849,
                position_x + static_cast<float>(30 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 100.0),
                facing_value,
                1,
                spawn_payload,
                3);
        }
        return;
    }

    case 409:
        velocity_y =
            velocity_y - acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action_and_finalize(10);
            zero_velocity_acceleration();
            position_y = alice_stage_surface_height_at_x(this);
            return;
        }
        if (!advance_frame_and_dispatch())
            return;
        set_action_and_finalize(9);
        return;



    case 410: {
        float spawn_payload[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (!static_cast<unsigned>(input_c))
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 3) {
            spawn_payload[0] = -45.0f;
            spawn_payload[1] = 40.0f;
            spawn_payload[2] = 0.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(805,
                position_x + static_cast<float>(5 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 108.0),
                facing_value, 1, spawn_payload, 3);
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            charge_card_gauge(30);
            collision_result = 1;
            return;
        }
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            if (!work_flag_0) {
                set_action_and_finalize(0);
                return;
            }
            facing_value = static_cast<unsigned char>(facing);
            emit_fighter_effect_433cc0(62,
                position_x - static_cast<float>(66 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 148.0), facing_value, 1);
            return;
        }
        return;
    }

    case 411: {
        float spawn_payload[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (!static_cast<unsigned>(input_c))
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 3) {
            spawn_payload[0] = 0.0f;
            spawn_payload[1] = 40.0f;
            spawn_payload[2] = 0.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                805,
                position_x + static_cast<float>(5 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 108.0),
                facing_value,
                1,
                spawn_payload,
                3);
            dispatch_character_wave_handle(2);
            collision_result = 1;
            consume_spirit(200, 60);
            charge_card_gauge(30);
            return;
        }
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            if (!work_flag_0) {
                set_action_and_finalize(0);
                return;
            }
            facing_value = static_cast<unsigned char>(facing);
            emit_fighter_effect_433cc0(
                62,
                position_x - static_cast<float>(66 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 148.0),
                facing_value,
                1);
            return;
        }
        return;
    }

    case 412: {
        float spawn_payload[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (!static_cast<unsigned>(input_c))
            work_flag_0 = 0;
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 10)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(sequence_index)) {
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 9) {
                spawn_payload[0] = -80.0f;
                spawn_payload[1] = 40.0f;
                spawn_payload[2] = 0.0f;
                facing_value = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(
                    805,
                    position_x + static_cast<float>(5 * static_cast<signed char>(facing_value)),
                    static_cast<float>(position_y + 108.0),
                    facing_value,
                    1,
                    spawn_payload,
                    3);
                dispatch_character_wave_handle(2);
                collision_result = 1;
                consume_spirit(200, 60);
                charge_card_gauge(30);
                return;
            }
            if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 10)
                velocity_x = 34.0f;
        }
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 1) {
            if (!work_flag_0) {
                set_action_and_finalize(0);
                return;
            }
            facing_value = static_cast<unsigned char>(facing);
            emit_fighter_effect_433cc0(
                62,
                position_x - static_cast<float>(66 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 148.0),
                facing_value,
                1);
            return;
        }
        return;
    }


    case 414: {
  if(sequence_index==2) RESOLVE();
  if(input_c==0) work_flag_0=0;
  if(sequence_index==1 && frame_index>=12) velocity_y-=acceleration_y;
  if((sequence_index==0 || (sequence_index==1 && frame_index>=12)) && CROSSED()) {
   SEQUENCE(2); position_y=GROUND(); ZERO(); return;
  }
  if(FRAME()) ACTION(0);
  if(sequence_index==0) {
   if(frame_timer==0 && frame_index==6) {
    float packet[3]={45,40,0};
    SPAWN(805,static_cast<float>(20*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(2); ADJUST(200,60); collision_result=1; SCALE(30); return;
   }
   if(frame_timer==0 && frame_index==11 && static_cast<signed char>(work_flag_0)==1) {
    EFFECT(62,static_cast<float>(position_x-47*facing),static_cast<float>(position_y+185.0),static_cast<unsigned char>(facing),1); BLOCK(); return;
   }
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ACTION(9); return; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==2) ACTION(9);
  return;
 }
 case 415: {
  if(sequence_index==2) RESOLVE();
  if(input_c==0) work_flag_0=0;
  if(sequence_index==1 && frame_index>=12) velocity_y-=acceleration_y;
  if((sequence_index==0 || (sequence_index==1 && frame_index>=12)) && CROSSED()) {
   SEQUENCE(2); position_y=GROUND(); ZERO(); return;
  }
  if(FRAME()) ACTION(0);
  if(sequence_index==0) {
   if(frame_timer==0 && frame_index==6) {
    float packet[3]={0,40,0};
    SPAWN(805,static_cast<float>(20*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(2); collision_result=1; ADJUST(200,60); SCALE(30); return;
   }
   if(frame_timer==0 && frame_index==11 && static_cast<signed char>(work_flag_0)==1) {
    EFFECT(62,static_cast<float>(position_x-47*facing),static_cast<float>(position_y+185.0),static_cast<unsigned char>(facing),1); BLOCK(); return;
   }
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ACTION(9); return; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==2) ACTION(9);
  return;
 }
 case 416: {
  if(sequence_index==2) RESOLVE();
  if(input_c==0) work_flag_0=0;
  if(sequence_index==1 && frame_index>=12) velocity_y-=acceleration_y;
  if((sequence_index==0 || (sequence_index==1 && frame_index>=12)) && CROSSED()) {
   SEQUENCE(2); position_y=GROUND(); ZERO(); return;
  }
  if(FRAME()) ACTION(0);
  if(sequence_index==0) {
   if(frame_timer==0 && frame_index==5) {
    float packet[3]={80,40,0};
    SPAWN(805,static_cast<float>(20*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(2); collision_result=1; ADJUST(200,60); SCALE(30); return;
   }
   if(frame_timer==0 && frame_index==8 && static_cast<signed char>(work_flag_0)==1) {
    EFFECT(62,static_cast<float>(position_x-47*facing),static_cast<float>(position_y+185.0),static_cast<unsigned char>(facing),1); BLOCK(); return;
   }
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ACTION(9); return; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==2) ACTION(9);
  return;
 }
 case 418:
  RESOLVE(); if(GATE(1)) return;
  velocity_x-=D(0.35f); if(velocity_x<0.0f) { velocity_x=0; landing_slide=0; }
  if(FRAME()) ACTION(0);
  if(frame_timer==0 && frame_index==2) {
   float packet[3]={0,0,21};
   SPAWN(849,static_cast<float>(position_x+0.0),static_cast<float>(position_y+50.0),static_cast<unsigned char>(facing),-1,packet,3); EVENT(29);
  }
  if(frame_timer==0 && frame_index==3) {
   float packet[3]={0,0,23};
   SPAWN(849,static_cast<float>(position_x+0.0),static_cast<float>(position_y+50.0),static_cast<unsigned char>(facing),1,packet,3); EVENT(29);
  }
  if(frame_timer==0 && frame_index==4) {
   float packet[3]={0,0,21};
   SPAWN(849,static_cast<float>(position_x+0.0),static_cast<float>(position_y+50.0),static_cast<unsigned char>(facing),-1,packet,3); EVENT(29);
  }
  if(frame_timer==0 && frame_index==5) {
   float packet[3]={0,0,23};
   SPAWN(849,static_cast<float>(position_x+0.0),static_cast<float>(position_y+50.0),static_cast<unsigned char>(facing),1,packet,3); EVENT(29);
  }
  return;
    case 500: {
        float spawn_payload[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 3) {
            spawn_payload[0] = 20.0f;
            spawn_payload[1] = 30.0f;
            spawn_payload[2] = 0.0f;
            collision_result = 1;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(810,
                position_x + static_cast<float>(8 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 100.0),
                facing_value, 1, spawn_payload, 3);
            dispatch_character_wave_handle(3);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }

    case 501: {
        float spawn_payload[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 3) {
            spawn_payload[0] = -25.0f;
            spawn_payload[1] = 30.0f;
            spawn_payload[2] = 0.0f;
            collision_result = 1;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(810,
                position_x + static_cast<float>(8 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 100.0),
                facing_value, 1, spawn_payload, 3);
            dispatch_character_wave_handle(3);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }


    case 505: {
        float spawn_payload[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 7) {
            spawn_payload[0] = 0.0f;
            spawn_payload[1] = 25.0f;
            spawn_payload[2] = 0.0f;
            collision_result = 1;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(811,
                position_x + static_cast<float>(8 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 100.0),
                facing_value, 1, spawn_payload, 3);
            dispatch_character_wave_handle(10);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }

    case 506: {
        float spawn_payload[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!static_cast<unsigned short>(sequence_index)
            && !static_cast<unsigned short>(frame_timer)
            && static_cast<unsigned short>(frame_index) == 7) {
            spawn_payload[0] = -45.0f;
            spawn_payload[1] = 25.0f;
            spawn_payload[2] = 0.0f;
            collision_result = 1;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(811,
                position_x + static_cast<float>(8 * static_cast<signed char>(facing_value)),
                static_cast<float>(position_y + 100.0),
                facing_value, 1, spawn_payload, 3);
            dispatch_character_wave_handle(10);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }


    case 507: {
        float spawn_payload[3];
        int facing_value;
        if (static_cast<unsigned short>(sequence_index) == 3)
            resolve_stage_surface_landing_transition();
        if (static_cast<short>(static_cast<unsigned short>(sequence_index)) < 3) {
            velocity_y =
                velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = alice_stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                velocity_x = -5.0f;
                velocity_y = 5.0f;
                acceleration_y = 0.5f;
            }
            if (!frame_timer && frame_index == 6) {
                spawn_payload[0] = 0.0f;
                spawn_payload[1] = 25.0f;
                spawn_payload[2] = 0.0f;
                collision_result = 1;
                facing_value = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(811,
                    position_x + static_cast<float>(17 * static_cast<signed char>(facing_value)),
                    static_cast<float>(position_y + 104.0),
                    facing_value, 1, spawn_payload, 3);
                dispatch_character_wave_handle(10);
                consume_spirit(200, 120);
                charge_card_gauge(30);
            }
        }
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 3)
            set_action_and_finalize(9);
        return;
    }

    case 508: {
        float spawn_payload[3];
        int facing_value;
        if (static_cast<unsigned short>(sequence_index) == 3)
            resolve_stage_surface_landing_transition();
        if (static_cast<short>(static_cast<unsigned short>(sequence_index)) < 3) {
            velocity_y =
                velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = alice_stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                velocity_x = -5.0f;
                velocity_y = 5.0f;
                acceleration_y = 0.5f;
            }
            if (!frame_timer && frame_index == 6) {
                spawn_payload[0] = 45.0f;
                spawn_payload[1] = 25.0f;
                spawn_payload[2] = 0.0f;
                collision_result = 1;
                facing_value = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(811,
                    position_x + static_cast<float>(17 * static_cast<signed char>(facing_value)),
                    static_cast<float>(position_y + 104.0),
                    facing_value, 1, spawn_payload, 3);
                dispatch_character_wave_handle(10);
                consume_spirit(200, 120);
                charge_card_gauge(30);
            }
        }
        if (!static_cast<unsigned>(sequence_time)
            && !static_cast<unsigned short>(frame_timer)
            && !static_cast<unsigned short>(frame_index)
            && static_cast<unsigned short>(sequence_index) == 3)
            set_action_and_finalize(9);
        return;
    }

 case 520: {
  if(sequence_index==0 || sequence_index==4 || sequence_index==8) RESOLVE();
  if(input_b==0) work_flag_0=0;
  if((sequence_index==2 || sequence_index==3) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=3; break; case 1: case 2: work_short_1=4; break; case 3: case 4: work_short_1=5; break; }
   if(sequence_time%6==0 && work_short_0<work_short_1) {
    collision_result=1; SCALE(10); ++work_short_0;
    float packet[3]; packet[0]=static_cast<float>(-25*work_short_0+70); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if((sequence_index==6 || sequence_index==7) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=5; break; case 1: case 2: work_short_1=6; break; case 3: case 4: work_short_1=7; break; }
   if(sequence_time%3==0 && work_short_0<work_short_1) {
    collision_result=1; ++work_short_0; SCALE(10);
    float packet[3]; packet[0]=static_cast<float>((5-work_short_0)*15); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if(sequence_index==1 || sequence_index==2 || sequence_index==3 || sequence_index==5 || sequence_index==6 || sequence_index==7) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { position_y=GROUND(); ZERO(); SEQUENCE(8); return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==3 && static_cast<signed char>(work_flag_0)==1) {
   SEQUENCE(4); EFFECT(62,static_cast<float>(position_x-4*facing),static_cast<float>(position_y+116.0),static_cast<unsigned char>(facing),-1); return;
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { velocity_x=-7.5f; velocity_y=12.5f; acceleration_y=0.7f; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==5) { velocity_x=-6; velocity_y=17.5f; acceleration_y=0.7f; }
  return;
 }
 case 521: {
  if(sequence_index==0 || sequence_index==4 || sequence_index==8) RESOLVE();
  if(input_b==0) work_flag_0=0;
  if((sequence_index==2 || sequence_index==3) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=3; break; case 1: case 2: work_short_1=4; break; case 3: case 4: work_short_1=5; break; }
   if(sequence_time%6==0 && work_short_0<work_short_1) {
    collision_result=1; SCALE(10); ++work_short_0;
    float packet[3]; packet[0]=static_cast<float>(-25*work_short_0+40); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if((sequence_index==6 || sequence_index==7) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=5; break; case 1: case 2: work_short_1=6; break; case 3: case 4: work_short_1=7; break; }
   if(sequence_time%3==0 && work_short_0<work_short_1) {
    collision_result=1; ++work_short_0; SCALE(10);
    float packet[3]; packet[0]=static_cast<float>((5-work_short_0)*15); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if(sequence_index==1 || sequence_index==2 || sequence_index==3 || sequence_index==5 || sequence_index==6 || sequence_index==7) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { position_y=GROUND(); ZERO(); SEQUENCE(8); return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==3 && static_cast<signed char>(work_flag_0)==1) {
   SEQUENCE(4); EFFECT(62,static_cast<float>(position_x-4*facing),static_cast<float>(position_y+116.0),static_cast<unsigned char>(facing),-1); return;
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { velocity_x=-7.5f; velocity_y=12.5f; acceleration_y=0.7f; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==5) { velocity_x=-6; velocity_y=17.5f; acceleration_y=0.7f; }
  return;
 }
 case 522: {
  if(sequence_index==8) RESOLVE();
  if(input_b==0) work_flag_0=0;
  if((sequence_index==2 || sequence_index==3) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=3; break; case 1: case 2: work_short_1=4; break; case 3: case 4: work_short_1=5; break; }
   if(sequence_time%6==0 && work_short_0<work_short_1) {
    collision_result=1; SCALE(10); ++work_short_0;
    float packet[3]; packet[0]=static_cast<float>(-25*work_short_0+70); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if((sequence_index==6 || sequence_index==7) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=5; break; case 1: case 2: work_short_1=6; break; case 3: case 4: work_short_1=7; break; }
   if(sequence_time%3==0 && work_short_0<work_short_1) {
    collision_result=1; ++work_short_0; SCALE(10);
    float packet[3]; packet[0]=static_cast<float>((5-work_short_0)*15); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if(sequence_index==1 || sequence_index==2 || sequence_index==3 || sequence_index==5 || sequence_index==6 || sequence_index==7) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { position_y=GROUND(); ZERO(); SEQUENCE(8); return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==3 && static_cast<signed char>(work_flag_0)==1) {
   SEQUENCE(4); EFFECT(62,static_cast<float>(position_x-4*facing),static_cast<float>(position_y+116.0),static_cast<unsigned char>(facing),-1); return;
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { velocity_x=-7.5f; velocity_y=12.5f; acceleration_y=0.7f; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==5) { velocity_x=-6; velocity_y=17.5f; acceleration_y=0.7f; }
  return;
 }
 case 523: {
  if(sequence_index==8) RESOLVE();
  if(input_b==0) work_flag_0=0;
  if((sequence_index==2 || sequence_index==3) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=3; break; case 1: case 2: work_short_1=4; break; case 3: case 4: work_short_1=5; break; }
   if(sequence_time%6==0 && work_short_0<work_short_1) {
    collision_result=1; SCALE(10); ++work_short_0;
    float packet[3]; packet[0]=static_cast<float>(-25*work_short_0+40); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if((sequence_index==6 || sequence_index==7) && sequence_time>=0) {
   switch(skill_level_1) { case 0: work_short_1=5; break; case 1: case 2: work_short_1=6; break; case 3: case 4: work_short_1=7; break; }
   if(sequence_time%3==0 && work_short_0<work_short_1) {
    collision_result=1; ++work_short_0; SCALE(10);
    float packet[3]; packet[0]=static_cast<float>((5-work_short_0)*15); packet[1]=15; packet[2]=0;
    SPAWN(815,static_cast<float>(14*facing+position_x),static_cast<float>(position_y+111.0),static_cast<unsigned char>(facing),1,packet,3);
    WAVE(5); if(work_short_0==1) ADJUST(200,120);
   }
  }
  if(sequence_index==1 || sequence_index==2 || sequence_index==3 || sequence_index==5 || sequence_index==6 || sequence_index==7) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { position_y=GROUND(); ZERO(); SEQUENCE(8); return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==3 && static_cast<signed char>(work_flag_0)==1) {
   SEQUENCE(4); EFFECT(62,static_cast<float>(position_x-4*facing),static_cast<float>(position_y+116.0),static_cast<unsigned char>(facing),-1); return;
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { velocity_x=-7.5f; velocity_y=12.5f; acceleration_y=0.7f; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==5) { velocity_x=-6; velocity_y=17.5f; acceleration_y=0.7f; }
  return;
 }
 case 525: {
  RESOLVE(); if(input_b==0) work_flag_0=0;
  if(sequence_index==1 && sequence_time>15) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_index==0) {
   if(frame_timer==0 && frame_index==8 && static_cast<signed char>(work_flag_0)==1) { BLOCK(); EFFECT(62,static_cast<float>(position_x-33*facing),static_cast<float>(position_y+112.0),static_cast<unsigned char>(facing),-1); return; }
   if(frame_timer==0 && frame_index==10) {
    for(float n=0;n<skill_level_5+1;n+=1.0) {
     float packet[3]; packet[0]=2.0+n*2.0; packet[1]=n*2.0+21.0; packet[2]=0;
     SPAWN(816,static_cast<float>(124*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
    }
    WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50);
   }
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ACTION(0); return; }
  if(sequence_index==2 && frame_timer==0 && frame_index==2) {
   for(float n=0;n<skill_level_5+3;n+=1.0) {
    float packet[3]; packet[0]=1.0+n*2.0; packet[1]=n*2.0+21.0; packet[2]=0;
    SPAWN(816,static_cast<float>(124*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
   }
   WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50);
  }
  return;
 }
 case 526: {
  RESOLVE(); if(input_c==0) work_flag_0=0;
  if(sequence_index==1 && sequence_time>15) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_index==0) {
   if(frame_timer==0 && frame_index==8 && static_cast<signed char>(work_flag_0)==1) { BLOCK(); EFFECT(62,static_cast<float>(position_x-33*facing),static_cast<float>(position_y+112.0),static_cast<unsigned char>(facing),-1); return; }
   if(frame_timer==0 && frame_index==10) {
    for(float n=0;n<skill_level_5+1;n+=1.0) {
     float packet[3]; packet[0]=10.0+n*2.0; packet[1]=n*2.0+21.0; packet[2]=0;
     SPAWN(816,static_cast<float>(124*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
    }
    WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50);
   }
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ACTION(0); return; }
  if(sequence_index==2 && frame_timer==0 && frame_index==2) {
   for(float n=0;n<skill_level_5+3;n+=1.0) {
    float packet[3]; packet[0]=2.0+n*2.0; packet[1]=n*2.0+21.0; packet[2]=0;
    SPAWN(816,static_cast<float>(124*facing+position_x),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
   }
   WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50);
  }
  return;
 }
 case 530: {
  RESOLVE(); if(input_b==0) work_flag_0=0;
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==3) {
   float packet[3]={3,5,0}; SPAWN(817,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
   WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50);
  }
  return;
 }
 case 531: {
  RESOLVE(); if(input_c==0) work_flag_0=0;
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==3) {
   float packet[3]={3,5,9}; SPAWN(817,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1,packet,3);
   WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50);
  }
  return;
 }
 case 540: {
  RESOLVE(); if(sequence_index==2 && sequence_time>=20) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   WAVE(3); ADJUST(200,120); collision_result=1; SCALE(50);
   float packet[4]={4,15,0,30};
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=-4; packet[1]=15; packet[3]=15;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=8; packet[1]=14; packet[3]=45;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=-8; packet[1]=14; packet[3]=0;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(0);
  return;
 }
 case 541: {
  RESOLVE(); if(sequence_index==2 && sequence_time>=10) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   WAVE(3); ADJUST(200,120); collision_result=1; SCALE(50);
   float packet[4]={5,17,0,0};
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=10; packet[1]=17; packet[3]=5;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=5; packet[1]=12; packet[3]=10;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=10; packet[1]=12; packet[3]=15;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(0);
  return;
 }
 case 542: {
  if(sequence_index==8) RESOLVE();
  if(sequence_index==2 && sequence_time>=20) { acceleration_y=0.5f; BLOCK(); return; }
  if(sequence_index==3 || sequence_index==7) {
   velocity_y-=acceleration_y; if(CROSSED()) { SEQUENCE(8); position_y=GROUND(); ZERO(); return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   WAVE(3); ADJUST(200,120); collision_result=1; SCALE(50);
   float packet[4]={4,15,0,30};
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=-4; packet[1]=15; packet[3]=15;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=8; packet[1]=14; packet[3]=45;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=-8; packet[1]=14; packet[3]=0;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) { ACTION(9); return; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==8) ACTION(9);
  return;
 }
 case 543: {
  if(sequence_index==8) RESOLVE();
  if(sequence_index==2 && sequence_time>=20) { acceleration_y=0.5f; BLOCK(); return; }
  if(sequence_index==3 || sequence_index==7) {
   velocity_y-=acceleration_y; if(CROSSED()) { SEQUENCE(8); position_y=GROUND(); ZERO(); return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   WAVE(3); ADJUST(200,120); collision_result=1; SCALE(50);
   float packet[4]={5,17,0,0};
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=10; packet[1]=17; packet[3]=5;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=5; packet[1]=12; packet[3]=10;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=10; packet[1]=12; packet[3]=15;
   SPAWN(820,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,4);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) { ACTION(9); return; }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==8) ACTION(9);
  return;
 }
 case 545: {
  RESOLVE();
  if((sequence_index==1 || sequence_index==2) && sequence_time%7==0 && work_short_0<=6) {
   float packet[3]; packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%110)-60.0);
   packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%170)+10.0); packet[2]=0;
   if(static_cast<unsigned>(selector_random_roll(100))<=50) work_short_1=1; else work_short_1=-1;
   SPAWN(821,static_cast<float>(facing*packet[0]+position_x),static_cast<float>(position_y+packet[1]),static_cast<unsigned char>(facing),byte_732,packet,3);
   ++work_short_0;
  }
  if(sequence_index==2 && sequence_time>=40) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ADJUST(200,120); SCALE(50); }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(0);
  return;
 }
 case 546: {
  RESOLVE();
  if(sequence_index==1) {
   if(sequence_time%7==0 && work_short_0<=7) {
    float packet[3]; packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%110)-60.0);
    packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%170)+10.0); packet[2]=0;
    if(static_cast<unsigned>(selector_random_roll(100))<=50) work_short_1=1; else work_short_1=-1;
    SPAWN(821,static_cast<float>(facing*packet[0]+position_x),static_cast<float>(position_y+packet[1]),static_cast<unsigned char>(facing),byte_732,packet,3);
    ++work_short_0;
   }
   if(sequence_index==1 && sequence_time>=60) { BLOCK(); velocity_x=0; return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { velocity_x=5; ADJUST(200,120); SCALE(50); }
  return;
 }
 case 547: {
  if(sequence_index==4) RESOLVE();
  if((sequence_index==1 || sequence_index==2) && sequence_time%7==0 && work_short_0<=6) {
   float packet[3]; packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%110)-60.0);
   packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%170)+10.0); packet[2]=0;
   if(static_cast<unsigned>(selector_random_roll(100))<=50) work_short_1=1; else work_short_1=-1;
   SPAWN(821,static_cast<float>(facing*packet[0]+position_x),static_cast<float>(position_y+packet[1]),static_cast<unsigned char>(facing),byte_732,packet,3);
   ++work_short_0;
  }
  if(sequence_index==2 && sequence_time>=30) { BLOCK();return; }
  if(sequence_index<=2) velocity_y-=D(0.1f);
  if(sequence_index==3) { velocity_y-=acceleration_y; if(CROSSED()) { ZERO(); position_y=GROUND(); BLOCK();return; } }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ADJUST(200,120); SCALE(50); }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(9);
  return;
 }
 case 548: {
  if(sequence_index==4) RESOLVE();
  if((sequence_index==1 || sequence_index==2) && sequence_time%7==0 && work_short_0<=10) {
   float packet[3]; packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%110)-60.0);
   packet[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%170)+10.0); packet[2]=0;
   if(static_cast<unsigned>(selector_random_roll(100))<=50) work_short_1=1; else work_short_1=-1;
   SPAWN(821,static_cast<float>(facing*packet[0]+position_x),static_cast<float>(position_y+packet[1]),static_cast<unsigned char>(facing),byte_732,packet,3);
   ++work_short_0;
  }
  if(sequence_index==2 && sequence_time>=50) { BLOCK();return; }
  if(sequence_index<=2) velocity_y-=D(0.1f);
  if(sequence_index==3) { velocity_y-=acceleration_y; if(CROSSED()) { ZERO(); position_y=GROUND(); BLOCK();return; } }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { ADJUST(200,120); SCALE(50); }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(9);
  return;
 }
 case 560:
  RESOLVE();
  if((sequence_index==1 && sequence_time>=10) || (sequence_index==2 && sequence_time>=10)) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) { WAVE(3); ADJUST(200,120); collision_result=1; SCALE(50); }
  return;
 case 565:
  RESOLVE();
  if(sequence_index==1 && sequence_time>12) BLOCK();
  if(sequence_index==2 && sequence_time>18) BLOCK();
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==6) { WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50); }
  return;
 case 566:
  RESOLVE();
  if(sequence_index==0 && sequence_time==1) byte_7d0=0;
  if(sequence_index==1 && sequence_time>12) BLOCK();
  if(sequence_index==2 && sequence_time>33) BLOCK();
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==6) { WAVE(3); collision_result=1; ADJUST(200,120); SCALE(50); }
  return;
 case 568:
  RESOLVE(); if(FRAME()) ACTION(0);
  if(frame_timer==0 && frame_index==8) {
   WAVE(3); ADJUST(200,45); collision_result=1; SCALE(50);
   ++word_7a4; if(word_7a4>=3) word_7a4=3;
   float packet[3]; packet[0]=0; packet[1]=0; packet[2]=word_7a4;
   SPAWN(830,static_cast<float>(position_x+0.0),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),-1,packet,3);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(0);
  return;
 case 570: {
  RESOLVE(); if(sequence_index==2 && sequence_time>=18) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   WAVE(13); ADJUST(200,120); collision_result=1; SCALE(50);
   float packet[3]; short const index=word_7a6;
   // Native count is four; this arm has no store to packet[3].
   if(index>0) packet[0]=-atan2_degrees(static_cast<float>(field_7c0[index-1]-position_y-115.0),static_cast<float>((field_7b0[index-1]-position_x-13*facing)*facing));
   else packet[0]=0;
   packet[1]=30; if(skill_level_11>=4) packet[2]=3; else packet[2]=0;
   SPAWN(827,static_cast<float>(13*facing+position_x),static_cast<float>(position_y+115.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=0; packet[1]=0; packet[2]=2;
   SPAWN(827,static_cast<float>(13*facing+position_x),static_cast<float>(position_y+115.0),static_cast<unsigned char>(facing),-1,packet,4);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(0);
  return;
 }
 case 571: {
  RESOLVE(); if(sequence_index==2 && sequence_time>=18) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   WAVE(13); ADJUST(200,120); collision_result=1; SCALE(50);
   float packet[3]; short const index=word_7a6;
   // As in570, the fourth transmitted word is not assigned by this arm.
   if(index>0) packet[0]=-atan2_degrees(static_cast<float>(field_7c0[index-1]-position_y-115.0),static_cast<float>((field_7b0[index-1]-position_x-13*facing)*facing));
   else packet[0]=0;
   packet[1]=30; if(skill_level_11>=4) packet[2]=6; else packet[2]=5;
   SPAWN(827,static_cast<float>(13*facing+position_x),static_cast<float>(position_y+115.0),static_cast<unsigned char>(facing),-1,packet,4);
   packet[0]=0; packet[1]=0; packet[2]=2;
   SPAWN(827,static_cast<float>(13*facing+position_x),static_cast<float>(position_y+115.0),static_cast<unsigned char>(facing),-1,packet,4);
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==4) ACTION(0);
  return;
 }
 case 600: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1 && sequence_time>=39) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-34*facing),static_cast<float>(position_y+114.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,1,60); advance_secondary_event_effect_cycle();
  }
  if(sequence_index==2 && frame_index==2 && frame_timer==0) {
   WAVE(20); float packet[3]={0,0,0};
   SPAWN(850,static_cast<float>(125*facing+position_x),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),1,packet,3);
  }
  return;
 }
 case 601: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1 && sequence_time>=39) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(frame_timer==0 && frame_index==2) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-44*facing),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,2,60); advance_secondary_event_effect_cycle();
  }
  if(frame_timer==0 && frame_index==6) {
   WAVE(22);
   for(int n=0;n<360;n+=60) {
    float packet[4]; packet[0]=0; packet[1]=0; packet[2]=0; packet[3]=static_cast<float>(n);
    SPAWN(851,static_cast<float>(32*facing+position_x),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),-1,packet,4);
   }
  }
  return;
 }
 case 602: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1 && sequence_time>60) BLOCK();
  if(sequence_index==2 && sequence_time>18) BLOCK();
  if(FRAME()) ACTION(0);
  if(sequence_index!=0) return;
  if(frame_timer==0 && frame_index==3) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-60*facing),static_cast<float>(position_y+147.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,2,60); advance_secondary_event_effect_cycle();
  }
  if(frame_timer==0 && frame_index==4) {
   float packet[3]={0,0,0};
   SPAWN(852,static_cast<float>(position_x-50*facing),static_cast<float>(position_y+184.0),static_cast<unsigned char>(facing),-1,packet,3);
  }
  return;
 }
 case 603: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1 && sequence_time>=39) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-34*facing),static_cast<float>(position_y+114.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,3,60); advance_secondary_event_effect_cycle();
  }
  if(sequence_index==2 && frame_index==2 && frame_timer==0) {
   WAVE(24); float packet[3]={0,0,0};
   SPAWN(853,static_cast<float>(125*facing+position_x),static_cast<float>(position_y+120.0),static_cast<unsigned char>(facing),1,packet,3);
  }
  return;
 }
 case 604: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1 && sequence_time>=39) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(frame_timer==0 && frame_index==2) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-44*facing),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,4,60); advance_secondary_event_effect_cycle();
  }
  if(frame_timer==0 && frame_index==6) {
   WAVE(26);
   for(int n=0;n<720;n+=60) {
    float packet[4]; packet[0]=0; packet[1]=0; packet[2]=0; packet[3]=static_cast<float>(n);
    SPAWN(854,static_cast<float>(32*facing+position_x),static_cast<float>(position_y+104.0),static_cast<unsigned char>(facing),-1,packet,4);
   }
  }
  return;
 }
 case 605: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1 && sequence_time>80) BLOCK();
  if(sequence_index==2 && sequence_time>18) BLOCK();
  if(FRAME()) ACTION(0);
  if(sequence_index!=0) return;
  if(frame_timer==0 && frame_index==3) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-60*facing),static_cast<float>(position_y+147.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,4,60); advance_secondary_event_effect_cycle();
  }
  if(frame_timer==0 && frame_index==4) {
   for(int n=0;n<6;++n) {
    float packet[4]; packet[0]=0; packet[1]=0; packet[2]=0; packet[3]=static_cast<float>(n);
    SPAWN(855,static_cast<float>(position_x-50*facing),static_cast<float>(position_y+184.0),static_cast<unsigned char>(facing),-1,packet,4);
   }
  }
  return;
 }
 case 606: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1) {
   if(sequence_time%2==0 && work_short_0<=7) {
    WAVE(28);
    float packet[4]; packet[0]=static_cast<float>((work_short_0%4)*6-60.0); packet[1]=work_short_0*3.0+20.0;
    packet[2]=0; packet[3]=work_short_0;
    SPAWN(856,position_x,static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),-1,packet,4); ++work_short_0;
   }
   if(sequence_time>=20) BLOCK();
  }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) WAVE(28);
  if(sequence_index==0 && frame_timer==0 && frame_index==3) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-60*facing),static_cast<float>(position_y+147.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,2,60); advance_secondary_event_effect_cycle();
  }
  return;
 }
 case 607: {
  RESOLVE(); publish_texture_state(3,2); if(FRAME()) ACTION(0);
  if(frame_timer==0 && frame_index==4) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-63*facing),static_cast<float>(position_y+150.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,4,60); advance_secondary_event_effect_cycle();
  }
  if(frame_timer==0 && frame_index==9) {
   WAVE(5); float packet[3]={-30,30,0};
   SPAWN(857,static_cast<float>(20*facing+position_x),static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),1,packet,3);
  }
  return;
 }
 case 608: {
  RESOLVE(); publish_texture_state(3,2);
  if(sequence_index==1 && (sequence_time>480 || static_cast<unsigned>(input_d)>0)) { BLOCK(); return; }
  if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==3) {
   pending_time_stop=40; EVENT(23);
   EFFECT(115,static_cast<float>(position_x-60*facing),static_cast<float>(position_y+147.0),static_cast<unsigned char>(facing),1);
   dispatch_indexed_sequence_window_45c8b0(0,3,60); advance_secondary_event_effect_cycle();
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   float packet[3]={0,0,1};
   SPAWN(858,static_cast<float>(30*facing+position_x),static_cast<float>(position_y+130.0),static_cast<unsigned char>(facing),1,packet,3);
  }
  return;
 }
 case 609:
  RESOLVE(); publish_texture_state(3,2); if(FRAME()) ACTION(0);
  if(sequence_index==0) {
   if(frame_timer==0 && frame_index==2) {
    pending_time_stop=40; EVENT(23);
    EFFECT(115,static_cast<float>(13*facing+position_x),static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),1);
    dispatch_indexed_sequence_window_45c8b0(0,2,60); advance_secondary_event_effect_cycle();
   }
   melee_invulnerable_time=6; bullet_invulnerable_time=6;
  }
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) WAVE(35);
  publish_texture_state(3,2); publish_texture_state(3,2);
  if(sequence_index==2 && sequence_time>=24) BLOCK();
  return;
 case 695:
  RESOLVE(); if(FRAME()) ACTION(0);
  if(sequence_index==0 && frame_timer==0 && frame_index==7) {
   EVENT(55);
   EFFECT(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
   EFFECT(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
   EFFECT(140,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
   EFFECT(141,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),-1);
   EFFECT(142,position_x,position_y,static_cast<unsigned char>(facing),-1);
  }
  return;

    case 696:
        resolve_stage_surface_landing_transition();
        velocity_x = static_cast<float>(velocity_x - 1.5);
            if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
        if (static_cast<unsigned short>(sequence_index))
            return;
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 8)
            velocity_x = 15.0f;
        if (!static_cast<unsigned short>(frame_timer) && static_cast<unsigned short>(frame_index) == 9) {
            dispatch_indexed_event_member(0x1Du);
            landing_slide = 0;
        }
        return;

 case 710: {
  RESOLVE();
  if(sequence_index==0 && frame_index==3 && sequence_time%8==0 && work_short_0>0) {
   float packet[3]; packet[0]=-100.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(60)));
   packet[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(30)))+15.0; packet[2]=0;
   SPAWN(900,static_cast<float>(position_x-20*facing),static_cast<float>(position_y+105.0),static_cast<unsigned char>(facing),-1,packet,3);
   WAVE(31); --work_short_0;
  }
  if(sequence_index==1 && sequence_time>=120) { BLOCK(); return; }
  if(FRAME()) ACTION(700);
  if(sequence_index==0 && frame_timer==0 && frame_index==2) {
   switch(g_battle_difficulty) { case 3: work_short_0=15; break; case 2: work_short_0=13; break; case 1: work_short_0=11; break; case 0: work_short_0=9; break; }
  }
  return;
 }
 case 711: {
  if(sequence_index==0 || sequence_index==3) RESOLVE();
  if(sequence_index==2 && sequence_time%8==0 && work_short_0>0) {
   float packet[3]; packet[0]=-80.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(60)));
   packet[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(30)))+15.0; packet[2]=0;
   SPAWN(900,static_cast<float>(position_x-45*facing),static_cast<float>(position_y+108.0),static_cast<unsigned char>(facing),-1,packet,3);
   WAVE(31); --work_short_0;
  }
  if(sequence_index==1 || sequence_index==2) {
   velocity_y-=acceleration_y;
   if(work_short_0>0) {
    if(velocity_y<-1.0f) velocity_y=-1;
    velocity_x+=D(0.2f); if(velocity_x>-1.0f) velocity_x=-1;
   }
   if(CROSSED()) { position_y=GROUND(); ZERO(); SEQUENCE(3); return; }
  }
  if(FRAME()) ACTION(0);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   velocity_x=-7.5f; velocity_y=16.5f; acceleration_y=0.5f;
   switch(g_battle_difficulty) { case 3: work_short_0=15; break; case 2: work_short_0=13; break; case 1: work_short_0=11; break; case 0: work_short_0=9; break; }
  }
  return;
 }
 case 720:
  RESOLVE(); if(sequence_index==1 && sequence_time>=120) { BLOCK(); return; }
  if(FRAME()) ACTION(700);
  if(sequence_time!=0 || frame_timer!=0 || frame_index!=0 || sequence_index!=1) return;
  work_float_0=static_cast<float>(static_cast<unsigned>(selector_random_roll(30)));
  switch(g_battle_difficulty) {
  case 3:
   for(float n=0;n<12;n+=1.0) {
    float packet[4]; packet[0]=n*30.0+work_float_0; packet[1]=15; packet[2]=0; packet[3]=0;
    SPAWN(901,position_x,static_cast<float>(position_y+105.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  case 2:
   for(float n=0;n<9;n+=1.0) {
    float packet[4]; packet[0]=n*40.0+work_float_0; packet[1]=15; packet[2]=0; packet[3]=0;
    SPAWN(901,position_x,static_cast<float>(position_y+105.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  case 1:
   for(float n=0;n<6;n+=1.0) {
    float packet[4]; packet[0]=n*60.0+work_float_0; packet[1]=15; packet[2]=0; packet[3]=0;
    SPAWN(901,position_x,static_cast<float>(position_y+105.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  case 0:
   for(float n=0;n<4;n+=1.0) {
    float packet[4]; packet[0]=n*90.0+work_float_0; packet[1]=15; packet[2]=0; packet[3]=0;
    SPAWN(901,position_x,static_cast<float>(position_y+105.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  default: return;
  }
 case 721:
  RESOLVE(); if(FRAME()) ACTION(700);
  if(frame_timer!=0 || frame_index!=8) return;
  work_float_0=-atan2_degrees(static_cast<float>(opponent->position_y+100.0-position_y),static_cast<float>(facing*(opponent->position_x-position_x)));
  switch(g_battle_difficulty) {
  case 3:
   for(float n=0;n<4;n+=1.0) {
    double offset=n*10.0;
    float packet[4]; packet[0]=offset+(work_float_0-15.0); packet[1]=n*3.0+15.0; packet[2]=0; packet[3]=1;
    SPAWN(901,position_x,static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  case 2:
   for(float n=0;n<3;n+=1.0) {
    double offset=n*10.0;
    float packet[4]; packet[0]=offset+(work_float_0-10.0); packet[1]=n*3.0+15.0; packet[2]=0; packet[3]=1;
    SPAWN(901,position_x,static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  case 1:
   for(float n=0;n<2;n+=1.0) {
    float packet[4]; packet[0]=10.0*n+work_float_0; packet[1]=n*3.0+15.0; packet[2]=0; packet[3]=1;
    SPAWN(901,position_x,static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  case 0:
   for(float n=0;n<1;n+=1.0) {
    float packet[4]; packet[0]=work_float_0; packet[1]=n*3.0+15.0; packet[2]=0; packet[3]=1;
    SPAWN(901,position_x,static_cast<float>(position_y+110.0),static_cast<unsigned char>(facing),-1,packet,4); WAVE(32);
   }
   return;
  default: return;
  }
 case 730: {
  if(sequence_index==0 || sequence_index==7) RESOLVE();
  if(sequence_index==4 && sequence_time>=210) { BLOCK(); acceleration_y=0.2f; }
  if(sequence_index==1 || sequence_index==2 || sequence_index==3) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { SEQUENCE(7); ZERO(); position_y=GROUND(); return; }
  }
  if(sequence_index==5 || sequence_index==6) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { SEQUENCE(7); ZERO(); position_y=GROUND(); return; }
  }
  if(FRAME()) ACTION(700);
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1) {
   velocity_x=5; velocity_y=static_cast<float>(static_cast<unsigned>(selector_random_roll(35)))*D(0.1f)+11.5; acceleration_y=0.3f;
  }
  if(sequence_time!=0 || frame_timer!=0 || frame_index!=0 || sequence_index!=4) return;
  ZERO();
  float const heading=static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));
  WAVE(33);
  switch(g_battle_difficulty) {
  case 3:
   for(float n=0;n<6;n+=1.0) {
    float packet[3]; packet[0]=n*60.0+heading; packet[1]=20; packet[2]=0;
    SPAWN(902,position_x,static_cast<float>(position_y+110.0),static_cast<signed char>(2*(control_phase==4)-1),-1,packet,3);
   }
   return;
  case 2:
   for(float n=0;n<5;n+=1.0) {
    float packet[3]; packet[0]=n*72.0+heading; packet[1]=20; packet[2]=0;
    SPAWN(902,position_x,static_cast<float>(position_y+110.0),static_cast<signed char>(2*(control_phase==4)-1),-1,packet,3);
   }
   return;
  case 1:
   for(float n=0;n<4;n+=1.0) {
    float packet[3]; packet[0]=n*90.0+heading; packet[1]=20; packet[2]=0;
    SPAWN(902,position_x,static_cast<float>(position_y+110.0),static_cast<signed char>(2*(control_phase==4)-1),-1,packet,3);
   }
   return;
  case 0:
   for(float n=0;n<3;n+=1.0) {
    float packet[3]; packet[0]=n*120.0+heading; packet[1]=20; packet[2]=0;
    SPAWN(902,position_x,static_cast<float>(position_y+110.0),static_cast<signed char>(2*(control_phase==4)-1),-1,packet,3);
   }
   return;
  default: return;
  }
 }
 case 770:
  if(FRAME()) ACTION(700);
  if(sequence_index!=0 || frame_timer!=0 || frame_index!=6) return;
  byte_655=1; finalize_sequence_entry(-1); publish_texture_state(3,-1); copy_action_word_176_to_174();
  control_step=0; control_phase=1; control_word_1=0; control_delay=0; control_word_0=0; EVENT(23); return;
 case 795:
  if(sequence_index==0) {
   velocity_y-=D(0.3f);
   if(CROSSED()) { EVENT(30); SEQUENCE(1); position_y=GROUND(); ZERO(); return; }
  }
  if(FRAME()) ACTION(700);
  return;
 case 797:
  if(sequence_index<=2) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { EVENT(30); SEQUENCE(3); position_y=GROUND(); velocity_y=0; return; }
  }
  if(sequence_index==3) {
   velocity_x-=0.75;
   if(velocity_x<0.0f) { velocity_x=0; position_x=480; }
   if(position_x>480.0) position_x=480;
  }
  if(FRAME()) ACTION(0);
  return;
 case 798:
  if(sequence_index<=2) {
   velocity_y-=acceleration_y;
   if(CROSSED()) { EVENT(30); SEQUENCE(3); position_y=GROUND(); velocity_y=0; return; }
  }
  if(sequence_index==3) {
   velocity_x-=0.75;
   if(velocity_x<0.0f) { velocity_x=0; position_x=800; }
   if(position_x<800.0) position_x=800;
  }
  if(FRAME()) ACTION(700);
  return;
 default: update_common_action_state(); return;
 }
 FRAME();
}
#undef D
#undef RESOLVE
#undef FRAME
#undef ZERO
#undef CROSSED
#undef GROUND
#undef ACTION
#undef SEQUENCE
#undef BLOCK
#undef GATE
#undef EVENT
#undef WAVE
#undef ADJUST
#undef SCALE
#undef EFFECT
#undef SPAWN
} // namespace th105
