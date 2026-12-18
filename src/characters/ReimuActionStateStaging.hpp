#pragma once

#include <stddef.h>
#include "characters/CharacterObjectRuntime.hpp"

namespace th105 {

// Typed receiver/peer views and prelude helper shared by the exact Reimu
// Fighter +0x28 action-state root (0x00478FA0) in ReimuActionStateRoot.cpp.
// Numeric field labels preserve unresolved meanings; never instantiate as a
// recovered complete Fighter layout.
struct ReimuPreludePeerView {
    unsigned char reserved_000[0xec];
    float position_x;
    float position_y;
    unsigned char reserved_0f4[0x80];
    short health;
    unsigned char reserved_176[0x316];
    short time_stop;
};

// The range wrapper ignores ECX, but Reimu callers supply the subobject at +4.
class ReimuRandomReceiverView {
public:
    int selector_random_range(int lower, int upper);
};

class ReimuActionStatePreludeView {
public:
    virtual void slot_00();
    virtual void slot_04();
    virtual int set_action(short action);
    virtual int set_sequence(int sequence);
    virtual void slot_10();
    virtual unsigned char next_sequence_block();

    // Action 730 proves signed char direction (reuses -1 in EBX via push ebx).
    int spawn_owned_object_via_manager(
        int object_id, float x, float y, signed char direction, int arg5, int arg6, int arg7);
    int spawn_owned_object_via_manager(
        int object_id, float x, float y, signed char direction, int arg5,
        const float *parameters, int parameter_count);
    bool run_checked_prelude();
    // True completes the entry/low path; false hands action>300 to later source.
    bool run_checked_low_dispatch();
    // Entry, low table and middle/high actions through798; later actions remain pending.
    bool run_checked_action_dispatch();
    // Complete void-ABI candidate for the Reimu Fighter +0x28 action-state root.
    void run_action_dispatch_root();
    void update_common_action_state();
    void publish_texture_state(signed char texture_index, short duration);
    void set_word_48a(short value);
    void finalize_sequence_entry(int outcome);
    void copy_action_word_176_to_174();
    void dispatch_indexed_sequence_window_45c8b0(signed char relative_index, int outcome, int source_token);
    void advance_secondary_event_effect_cycle();
    // True handles action0..10; false leaves other actions to later phases.
    bool try_run_checked_low_action();
    // True handles actions71..78; this is another staging phase.
    bool try_run_checked_recovery_action();
    // Actions88/89/145 and197..204, without an original boundary claim.
    bool try_run_checked_movement_attack_action();
    // Remaining low-table actions and direct action300.
    bool try_run_checked_late_low_action();
    void consume_spirit(short amount, int floor_value);
    int charge_card_gauge(int value);
    void dispatch_character_wave_handle(unsigned int index);
    unsigned char try_dispatch_directional_action_208_210(int option);
    unsigned char is_at_stage_surface();
    void face_opponent_and_flip_horizontal_velocity();
    void emit_fighter_effect(int code, float x, float y, unsigned char direction, int trailing);
    __forceinline void emit_fighter_effect_byte_direction(
        int code, float x, float y, unsigned char direction, int trailing)
    {
        emit_fighter_effect(code, x, y, static_cast<int>(direction), trailing);
    }
    signed char classify_fighter_x_boundary();
    void publish_battle_layout_scalar(float value);
    void dispatch_indexed_event_member(unsigned int event);
    unsigned char resolve_stage_surface_landing_transition();
    unsigned char advance_frame_and_dispatch();
    int has_crossed_stage_surface_while_descending();
    void zero_velocity_acceleration();
    ReimuRandomReceiverView *random_receiver_004() {
        return reinterpret_cast<ReimuRandomReceiverView *>(
            reinterpret_cast<unsigned char *>(this) + 4);
    }

    unsigned char reserved_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    signed char facing;
    unsigned char reserved_105[3];
    float center_x;
    float center_y;
    unsigned char color_blue;
    unsigned char color_green;
    unsigned char color_red;
    unsigned char color_alpha;
    unsigned char reserved_114[8];
    float scale_x;
    float scale_y;
    unsigned char reserved_124[8];
    float rotation_z;
    unsigned char reserved_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char reserved_148[0x28];
    ReimuPreludePeerView *opponent;
    short health;
    unsigned char reserved_176[6];
    unsigned char skill_index;
    unsigned char reserved_17d[3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char reserved_185;
    short hit_stop;
    unsigned char reserved_188[0x2f6];
    unsigned char landing_slide;
    unsigned char byte_47f;
    unsigned char reserved_480[2];
    short spirit;
    unsigned char reserved_484[0xc];
    unsigned char hit_by_melee;
    unsigned char reserved_491[0x17];
    short melee_invulnerable_time;
    unsigned char reserved_4aa[2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char reserved_4b0[8];
    int weather;
    unsigned char reserved_4bc[0x14];
    float card_gain_multiplier;
    unsigned char reserved_4d4[0x84];
    short card_gauge;
    signed char hand_count;
    unsigned char reserved_55b[0xae];
    signed char skill_level_5;
    signed char skill_level_6;
    signed char skill_level_7;
    unsigned char reserved_60c[0x49];
    unsigned char byte_655;
    unsigned char reserved_656[0x56];
    float corner_pushback;
    unsigned char reserved_6b0[4];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    unsigned char reserved_6cc[0x60];
    unsigned char fighter_category;
    unsigned char reserved_72d[3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char reserved_73a[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    unsigned char reserved_748[8];
    unsigned char work_flag_0;
    unsigned char work_flag_1;
    unsigned char reserved_752[0x12];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char reserved_76e[0x12];
    float policy_x;
    float policy_y;
    float policy_scale;
    unsigned char reserved_78c[0x14];
    short default_center_x;
    short default_center_y;
    short word_7a4;
    unsigned char reserved_7a6[0x22];
    short timer_7c8;
    short count_7ca;
    short latch_7cc;
};

typedef char ReimuPrelude_x_offset[(offsetof(ReimuActionStatePreludeView, position_x) == 0xec) ? 1 : -1];
typedef char ReimuPrelude_y_offset[(offsetof(ReimuActionStatePreludeView, position_y) == 0xf0) ? 1 : -1];
typedef char ReimuPrelude_facing_offset[(offsetof(ReimuActionStatePreludeView, facing) == 0x104) ? 1 : -1];
typedef char ReimuPrelude_action_offset[(offsetof(ReimuActionStatePreludeView, current_action) == 0x13c) ? 1 : -1];
typedef char ReimuPrelude_peer_offset[(offsetof(ReimuActionStatePreludeView, opponent) == 0x170) ? 1 : -1];
typedef char ReimuPrelude_word174_offset[(offsetof(ReimuActionStatePreludeView, health) == 0x174) ? 1 : -1];
typedef char ReimuPrelude_state_offset[(offsetof(ReimuActionStatePreludeView, collision_result) == 0x180) ? 1 : -1];
typedef char ReimuPrelude_gate_offset[(offsetof(ReimuActionStatePreludeView, hit_stop) == 0x186) ? 1 : -1];
typedef char ReimuFinal_offsets[(offsetof(ReimuActionStatePreludeView, byte_655) == 0x655 && offsetof(ReimuActionStatePreludeView, control_word_0) == 0x764 && offsetof(ReimuActionStatePreludeView, control_word_1) == 0x766 && offsetof(ReimuActionStatePreludeView, control_delay) == 0x768 && offsetof(ReimuActionStatePreludeView, control_phase) == 0x76a && offsetof(ReimuActionStatePreludeView, control_step) == 0x76c) ? 1 : -1];
typedef char ReimuStoredMotion_offsets[(offsetof(ReimuActionStatePreludeView, policy_x) == 0x780 && offsetof(ReimuActionStatePreludeView, policy_y) == 0x784 && offsetof(ReimuActionStatePreludeView, policy_scale) == 0x788) ? 1 : -1];
typedef char ReimuHigh_offset[(offsetof(ReimuActionStatePreludeView, skill_level_7) == 0x60b) ? 1 : -1];
typedef char ReimuVisual_offsets[(offsetof(ReimuActionStatePreludeView, color_blue) == 0x110 && offsetof(ReimuActionStatePreludeView, color_alpha) == 0x113 && offsetof(ReimuActionStatePreludeView, scale_x) == 0x11c && offsetof(ReimuActionStatePreludeView, scale_y) == 0x120 && offsetof(ReimuActionStatePreludeView, remaining_hits) == 0x184 && offsetof(ReimuActionStatePreludeView, skill_level_6) == 0x60a) ? 1 : -1];
typedef char ReimuLateMid_offset[(offsetof(ReimuActionStatePreludeView, skill_level_5) == 0x609) ? 1 : -1];
typedef char ReimuCharge_offsets[(offsetof(ReimuActionStatePreludeView, skill_index) == 0x17c) ? 1 : -1];
typedef char ReimuShot_offsets[(offsetof(ReimuActionStatePreludeView, input_c) == 0x6c4 && offsetof(ReimuActionStatePreludeView, work_float_2) == 0x744) ? 1 : -1];
typedef char ReimuProjectile_offsets[(offsetof(ReimuActionStatePreludeView, byte_47f) == 0x47f && offsetof(ReimuActionStatePreludeView, card_gain_multiplier) == 0x4d0 && offsetof(ReimuActionStatePreludeView, card_gauge) == 0x558 && offsetof(ReimuActionStatePreludeView, hand_count) == 0x55a && offsetof(ReimuActionStatePreludeView, input_b) == 0x6c0 && offsetof(ReimuActionStatePreludeView, work_short_4) == 0x738 && offsetof(ReimuPreludePeerView, position_y) == 0xf0) ? 1 : -1];
typedef char ReimuMid_input_offsets[(offsetof(ReimuActionStatePreludeView, input_a) == 0x6bc && offsetof(ReimuActionStatePreludeView, work_flag_0) == 0x750) ? 1 : -1];
typedef char ReimuPrelude_effect_offset[(offsetof(ReimuActionStatePreludeView, work_flag_1) == 0x751) ? 1 : -1];
typedef char ReimuPrelude_initial_words_offset[(offsetof(ReimuActionStatePreludeView, default_center_x) == 0x7a0 && offsetof(ReimuActionStatePreludeView, default_center_y) == 0x7a2) ? 1 : -1];
typedef char ReimuPrelude_counter_offsets[(offsetof(ReimuActionStatePreludeView, timer_7c8) == 0x7c8 && offsetof(ReimuActionStatePreludeView, count_7ca) == 0x7ca && offsetof(ReimuActionStatePreludeView, latch_7cc) == 0x7cc) ? 1 : -1];
typedef char ReimuPrelude_peer_offsets[(offsetof(ReimuPreludePeerView, health) == 0x174 && offsetof(ReimuPreludePeerView, time_stop) == 0x48c) ? 1 : -1];

typedef char ReimuStage_velocity_offsets[(offsetof(ReimuActionStatePreludeView, velocity_x) == 0xf4 && offsetof(ReimuActionStatePreludeView, velocity_y) == 0xf8) ? 1 : -1];
typedef char ReimuStage_acceleration_offsets[(offsetof(ReimuActionStatePreludeView, acceleration_x) == 0xfc && offsetof(ReimuActionStatePreludeView, acceleration_y) == 0x100) ? 1 : -1];
typedef char ReimuStage_animation_offsets[(offsetof(ReimuActionStatePreludeView, sequence_index) == 0x13e && offsetof(ReimuActionStatePreludeView, frame_index) == 0x140 && offsetof(ReimuActionStatePreludeView, frame_timer) == 0x142 && offsetof(ReimuActionStatePreludeView, sequence_time) == 0x144) ? 1 : -1];
typedef char ReimuStage_low_gate_offsets[(offsetof(ReimuActionStatePreludeView, landing_slide) == 0x47e && offsetof(ReimuActionStatePreludeView, input_vertical) == 0x6b8) ? 1 : -1];

typedef char ReimuStage_recovery_offsets[(offsetof(ReimuActionStatePreludeView, rotation_z) == 0x12c && offsetof(ReimuActionStatePreludeView, hit_by_melee) == 0x490 && offsetof(ReimuActionStatePreludeView, corner_pushback) == 0x6ac && offsetof(ReimuActionStatePreludeView, work_short_0) == 0x730 && offsetof(ReimuActionStatePreludeView, work_short_1) == 0x732 && offsetof(ReimuActionStatePreludeView, word_7a4) == 0x7a4) ? 1 : -1];

typedef char ReimuStage_movement_attack_offsets[(offsetof(ReimuPreludePeerView, position_x) == 0xec && offsetof(ReimuActionStatePreludeView, center_x) == 0x108 && offsetof(ReimuActionStatePreludeView, center_y) == 0x10c && offsetof(ReimuActionStatePreludeView, melee_invulnerable_time) == 0x4a8 && offsetof(ReimuActionStatePreludeView, bullet_invulnerable_time) == 0x4ac && offsetof(ReimuActionStatePreludeView, input_horizontal) == 0x6b4 && offsetof(ReimuActionStatePreludeView, fighter_category) == 0x72c) ? 1 : -1];

typedef char ReimuStage_late_low_offsets[(offsetof(ReimuActionStatePreludeView, spirit) == 0x482 && offsetof(ReimuActionStatePreludeView, graze_time) == 0x4ae && offsetof(ReimuActionStatePreludeView, weather) == 0x4b8 && offsetof(ReimuActionStatePreludeView, input_d) == 0x6c8 && offsetof(ReimuActionStatePreludeView, work_short_2) == 0x734 && offsetof(ReimuActionStatePreludeView, work_short_3) == 0x736 && offsetof(ReimuActionStatePreludeView, work_float_0) == 0x73c && offsetof(ReimuActionStatePreludeView, work_float_1) == 0x740) ? 1 : -1];

// The complete VC8 object comparisons establish the float-return ABI for
// both quantized orientation table lookups.
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
unsigned int __cdecl mt19937_next_u32();
float __cdecl atan2_degrees(float y, float x);
float __cdecl sqrt_float_value(float value);
int __cdecl selector_random_roll(int limit);
extern int g_battle_difficulty;

// The original reset receiver is the sprite subobject at fighter+4.
struct ReimuRecoverySpriteView {
    void reset_fighter_action_scratch();
};

float __fastcall reimu_stage_surface_height_at_x(ReimuActionStatePreludeView *fighter);

} // namespace th105
