#pragma once

#include <stddef.h>

namespace th105 {
// Pointer-only ABI views, not complete allocations.
class SakuyaMotionView {
public:
 unsigned char pad_000[0xe8];
 float x_e8;
 float y_ec;
 float vx_f0;
 float vy_f4;
 __forceinline bool is_outside_wide() const {
  return x_e8 > 1680.0 || x_e8 < -400.0 || y_ec > 1000.0 || y_ec < -160.0f;
 }
};
class SakuyaObjectUpdateView {
public:
 virtual void slot00();virtual void slot04();virtual void slot08();
 virtual int select_sequence(short);
 virtual void slot10();virtual unsigned char next_sequence_block();
 virtual void slot18();virtual int set_sequence_frame(short);
 virtual unsigned char next_sequence_frame();virtual void slot24();virtual void update_action_state();
 unsigned char emit_repeated(int,int,int);
 void replace_secondary(int,float,int,int,int);
 void release_secondary();
 void set_secondary_alpha(unsigned char);
 void dispatch_character_wave_handle(unsigned);
 float stage_surface_height();
 void turn_heading(float,float,float);
 void *spawn_parented(int,float,float,int,int,const unsigned *,int);
 void *spawn_unparented(int,float,float,int,int,const unsigned *,int);
 int spawn_owned(int,float,float,int,int,const unsigned *,int);
 void update_ping_pong_motion();
 void advance_orbit();

 unsigned char unknown_004[0xe8];
 float position_x;
 float position_y;
 float velocity_x;
 float velocity_y;
 unsigned char unknown_0fc[0x04];
 float acceleration_y;
 signed char facing;
 unsigned char unknown_105[0x0b];
 unsigned char channel_110;
 unsigned char channel_111;
 unsigned char unknown_112;
 unsigned char color_alpha;
 unsigned char unknown_114[0x8];
 float scale_x;
 float scale_y;
 float rotation_x;
 float rotation_y;
 float rotation_z;
 unsigned char unknown_130[0xc];
 short current_action;
 short sequence_index;
 short frame_index;
 short frame_timer;
 int sequence_time;
 unsigned char unknown_148[0x28];
 SakuyaObjectUpdateView *opponent;
 unsigned char unknown_174[0x0c];
 int collision_result;
 signed char remaining_hits;
 unsigned char unknown_185;
 unsigned short update_delay_186;
 unsigned char unknown_188[0x1a8];
 int lifetime_330;
 unsigned char unknown_334[0x8];
 signed char draw_layer;
 unsigned char unknown_33d[0x3];
 float *spawn_params;
 short field_344;
 unsigned char unknown_346[0x2];
 SakuyaObjectUpdateView *owner_character;
 SakuyaObjectUpdateView *parent_object;
 unsigned char unknown_350[0x14];
 short work_short_0;
 short work_short_1;
 short work_short_2;
 short work_short_3;
 short work_short_4;
 unsigned char unknown_36e[0x2];
 float work_float_0;
 float work_float_1;
};

typedef char CheckSakuyaUpdate_gravity_100[
    offsetof(SakuyaObjectUpdateView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckSakuyaUpdate_spawn_field_33c[
    offsetof(SakuyaObjectUpdateView, draw_layer) == 0x33c ? 1 : -1];
typedef char CheckSakuyaUpdate_facing_104[
    offsetof(SakuyaObjectUpdateView, facing) == 0x104 ? 1 : -1];
typedef char CheckSakuyaUpdate_target_170[
    offsetof(SakuyaObjectUpdateView, opponent) == 0x170 ? 1 : -1];
typedef char CheckSakuyaUpdate_update_delay_186[
    offsetof(SakuyaObjectUpdateView, update_delay_186) == 0x186 ? 1 : -1];
typedef char CheckSakuyaUpdate_x_ec[
    offsetof(SakuyaObjectUpdateView, position_x) == 0xec ? 1 : -1];
typedef char CheckSakuyaUpdate_y_f0[
    offsetof(SakuyaObjectUpdateView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckSakuyaUpdate_velocity_x_f4[
    offsetof(SakuyaObjectUpdateView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckSakuyaUpdate_velocity_y_f8[
    offsetof(SakuyaObjectUpdateView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckSakuyaUpdate_channel_110[
    offsetof(SakuyaObjectUpdateView, channel_110) == 0x110 ? 1 : -1];
typedef char CheckSakuyaUpdate_channel_111[
    offsetof(SakuyaObjectUpdateView, channel_111) == 0x111 ? 1 : -1];
typedef char CheckSakuyaUpdate_alpha_113[
    offsetof(SakuyaObjectUpdateView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckSakuyaUpdate_scale_x_11c[
    offsetof(SakuyaObjectUpdateView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckSakuyaUpdate_scale_y_120[
    offsetof(SakuyaObjectUpdateView, scale_y) == 0x120 ? 1 : -1];
typedef char CheckSakuyaUpdate_field_124[
    offsetof(SakuyaObjectUpdateView, rotation_x) == 0x124 ? 1 : -1];
typedef char CheckSakuyaUpdate_field_128[
    offsetof(SakuyaObjectUpdateView, rotation_y) == 0x128 ? 1 : -1];
typedef char CheckSakuyaUpdate_angle_12c[
    offsetof(SakuyaObjectUpdateView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckSakuyaUpdate_action_id_13c[
    offsetof(SakuyaObjectUpdateView, current_action) == 0x13c ? 1 : -1];
typedef char CheckSakuyaUpdate_sequence_id_13e[
    offsetof(SakuyaObjectUpdateView, sequence_index) == 0x13e ? 1 : -1];
typedef char CheckSakuyaUpdate_frame_index_140[
    offsetof(SakuyaObjectUpdateView, frame_index) == 0x140 ? 1 : -1];
typedef char CheckSakuyaUpdate_frame_counter_142[
    offsetof(SakuyaObjectUpdateView, frame_timer) == 0x142 ? 1 : -1];
typedef char CheckSakuyaUpdate_time_counter_144[
    offsetof(SakuyaObjectUpdateView, sequence_time) == 0x144 ? 1 : -1];
typedef char CheckSakuyaUpdate_phase_state_180[
    offsetof(SakuyaObjectUpdateView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckSakuyaUpdate_phase_index_184[
    offsetof(SakuyaObjectUpdateView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckSakuyaUpdate_lifetime_330[
    offsetof(SakuyaObjectUpdateView, lifetime_330) == 0x330 ? 1 : -1];
typedef char CheckSakuyaUpdate_parameters_340[
    offsetof(SakuyaObjectUpdateView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckSakuyaUpdate_field_344[
    offsetof(SakuyaObjectUpdateView, field_344) == 0x344 ? 1 : -1];
typedef char CheckSakuyaUpdate_owner_348[
    offsetof(SakuyaObjectUpdateView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckSakuyaUpdate_parent_object_34c[
    offsetof(SakuyaObjectUpdateView, parent_object) == 0x34c ? 1 : -1];
typedef char CheckSakuyaUpdate_field_364[
    offsetof(SakuyaObjectUpdateView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckSakuyaUpdate_field_366[
    offsetof(SakuyaObjectUpdateView, work_short_1) == 0x366 ? 1 : -1];
typedef char CheckSakuyaUpdate_field_368[
    offsetof(SakuyaObjectUpdateView, work_short_2) == 0x368 ? 1 : -1];
typedef char CheckSakuyaUpdate_field_36a[
    offsetof(SakuyaObjectUpdateView, work_short_3) == 0x36a ? 1 : -1];
typedef char CheckSakuyaUpdate_field_36c[
    offsetof(SakuyaObjectUpdateView, work_short_4) == 0x36c ? 1 : -1];
typedef char CheckSakuyaUpdate_field_370[
    offsetof(SakuyaObjectUpdateView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckSakuyaUpdate_field_374[
    offsetof(SakuyaObjectUpdateView, work_float_1) == 0x374 ? 1 : -1];

int __cdecl selector_random_roll(int);
float __cdecl atan2_degrees(float,float);
float __cdecl square_float_value(float);
float __cdecl sqrt_float_value(float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);

extern int g_battle_difficulty;
}
