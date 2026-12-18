#pragma once

#include <stddef.h>

namespace th105 {

class AliceObjectUpdateView;

struct AliceUpdateMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
    int selector_random_range(int a, int b);
};

struct AliceUpdateOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x10];
    signed char facing;
    unsigned char pad_105[0x37];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x2e];
    AliceUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0xa];
    int collision_result;
    unsigned char pad_184[0x480];
    signed char skill_level_0;
    unsigned char pad_605[0x2];
    signed char skill_level_3;
    signed char skill_level_4;
    unsigned char pad_609[0x4];
    signed char skill_level_9;
    unsigned char pad_60e[0x1];
    unsigned char skill_level_11;
    unsigned char pad_610[0xa4];
    int input_horizontal;
    int input_vertical;
    unsigned int input_a;
    unsigned int input_b;
    unsigned int input_c;
    unsigned char pad_6c8[0x89];
    unsigned char work_flag_1;
    unsigned char pad_752[0x3a];
    short expiry_flag;
    short word_78e;
    unsigned char pad_790[0x14];
    short word_7a4;
    short word_7a6;
    unsigned char pad_7a8[0x4];
    short word_7ac;
    unsigned char pad_7ae[0x2];
    float doll_x_7b0[4];
    float doll_y_7c0[4];
    unsigned char byte_7d0;
    unsigned char doll_flag_7d1[4];

    void dispatch_character_wave_handle(unsigned index);
    void publish_battle_layout_scalar(float value);
    void dispatch_indexed_event_member(unsigned index);
};

// CharacterObject's non-primary lifetime subobject at +0x330.
class AliceLifetimeBase {
public:
    int lifetime_330;
    unsigned char pad_334[0x4];
};

// Primary AttackObject subobject at +0x000..+0x330.
class AliceAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void set_action(short action_id);
    virtual int select_sequence(short sequence_id);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int select_frame(short frame_id);
    virtual unsigned char next_sequence_frame();
    virtual void slot24();
    virtual void update_action_state();

    AliceUpdateMotionView sprite_state;
    unsigned char pad_005[0xe7];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char pad_105[0xb];
    unsigned char color_blue;
    unsigned char color_green;
    unsigned char color_red;
    unsigned char color_alpha;
    unsigned char pad_114[0x8];
    float scale_x;
    float scale_y;
    unsigned char pad_124[0x8];
    float rotation_z;
    unsigned char pad_130[0x5];
    unsigned char render_to_battle;
    unsigned char pad_136[0x6];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x28];
    AliceUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0x2];
    int round_damage;
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view; do not instantiate as a recovered allocation.
class AliceObjectUpdateView : public AliceLifetimeBase, public AliceAttackBase {
public:
    virtual void update_action_state();

    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    unsigned char emit_repeated(int mode, int count200, int count201);
    void replace_secondary(int, float, int, int, int);
    void release_secondary();
    void release_auxiliary();
    void turn_heading(float bias, float max_step, float y_offset);
    float stage_surface_height();
    int has_crossed_stage_surface_while_descending();
    void publish_battle_layout_scalar(float value);
    void emit_effect(int effect_code, float x, float y, unsigned char direction, int trailing);
    unsigned char update_owner_tracking_and_proximity();
    unsigned char update_flight_state(short expected_state);
    void *spawn_unparented(int action_id, float x, float y, signed char facing, signed char layer, const void *payload, int count);
    void *spawn_parented(int action_id, float x, float y, signed char facing, signed char layer, const void *payload, int count);
    void publish_bounds_descriptor(int x1, int y1, int x2, int y2, short m10, short m12, short m14);
    void *position_relative_to_owner(int, int);
    void update_ping_pong_motion();
    __forceinline bool retire_on_collision5() {
        if (collision_result == 5) { --lifetime_330; return true; }
        return false;
    }
    __forceinline bool emit_or_retire(int mode, int c1, int c2) {
        if (emit_repeated(mode, c1, c2)) { --lifetime_330; return true; }
        return false;
    }
    __forceinline bool is_oob() const {
        return position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 || position_y < -160.0;
    }
    __forceinline bool is_vx_over5() const {
        return velocity_x > 5.0f;
    }

    unsigned char pad_338[0x4];
    signed char draw_layer;
    unsigned char pad_33d[0x3];
    float *spawn_params;
    unsigned char pad_344[0x4];
    AliceUpdateOwnerView *owner_character;
    AliceObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char pad_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    unsigned char pad_384[0x4];
    short word_388;
};

#define ALICE_OBJ_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

ALICE_OBJ_CHECK(AliceUpdateOwnerView, position_x, 0x0ec);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, position_y, 0x0f0);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, facing, 0x104);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, current_action, 0x13c);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, sequence_index, 0x13e);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, frame_index, 0x140);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, opponent, 0x170);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, health, 0x174);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, collision_result, 0x180);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, skill_level_0, 0x604);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, skill_level_3, 0x607);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, skill_level_4, 0x608);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, skill_level_9, 0x60d);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, skill_level_11, 0x60f);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, input_horizontal, 0x6b4);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, input_vertical, 0x6b8);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, input_a, 0x6bc);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, input_b, 0x6c0);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, input_c, 0x6c4);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, work_flag_1, 0x751);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, expiry_flag, 0x78c);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, word_78e, 0x78e);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, word_7a4, 0x7a4);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, word_7a6, 0x7a6);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, word_7ac, 0x7ac);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, doll_x_7b0, 0x7b0);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, doll_y_7c0, 0x7c0);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, byte_7d0, 0x7d0);
ALICE_OBJ_CHECK(AliceUpdateOwnerView, doll_flag_7d1, 0x7d1);

typedef char Check_AliceLifetimeBase_size[sizeof(AliceLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_AliceAttackBase_size[sizeof(AliceAttackBase) == 0x330 ? 1 : -1];

ALICE_OBJ_CHECK(AliceObjectUpdateView, sprite_state, 0x004);
ALICE_OBJ_CHECK(AliceObjectUpdateView, position_x, 0x0ec);
ALICE_OBJ_CHECK(AliceObjectUpdateView, position_y, 0x0f0);
ALICE_OBJ_CHECK(AliceObjectUpdateView, velocity_x, 0x0f4);
ALICE_OBJ_CHECK(AliceObjectUpdateView, velocity_y, 0x0f8);
ALICE_OBJ_CHECK(AliceObjectUpdateView, acceleration_y, 0x100);
ALICE_OBJ_CHECK(AliceObjectUpdateView, facing, 0x104);
ALICE_OBJ_CHECK(AliceObjectUpdateView, color_blue, 0x110);
ALICE_OBJ_CHECK(AliceObjectUpdateView, color_green, 0x111);
ALICE_OBJ_CHECK(AliceObjectUpdateView, color_red, 0x112);
ALICE_OBJ_CHECK(AliceObjectUpdateView, color_alpha, 0x113);
ALICE_OBJ_CHECK(AliceObjectUpdateView, scale_x, 0x11c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, scale_y, 0x120);
ALICE_OBJ_CHECK(AliceObjectUpdateView, rotation_z, 0x12c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, render_to_battle, 0x135);
ALICE_OBJ_CHECK(AliceObjectUpdateView, current_action, 0x13c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, sequence_index, 0x13e);
ALICE_OBJ_CHECK(AliceObjectUpdateView, frame_index, 0x140);
ALICE_OBJ_CHECK(AliceObjectUpdateView, frame_timer, 0x142);
ALICE_OBJ_CHECK(AliceObjectUpdateView, sequence_time, 0x144);
ALICE_OBJ_CHECK(AliceObjectUpdateView, opponent, 0x170);
ALICE_OBJ_CHECK(AliceObjectUpdateView, health, 0x174);
ALICE_OBJ_CHECK(AliceObjectUpdateView, round_damage, 0x178);
ALICE_OBJ_CHECK(AliceObjectUpdateView, skill_index, 0x17c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, collision_result, 0x180);
ALICE_OBJ_CHECK(AliceObjectUpdateView, remaining_hits, 0x184);
ALICE_OBJ_CHECK(AliceObjectUpdateView, lifetime_330, 0x330);
ALICE_OBJ_CHECK(AliceObjectUpdateView, draw_layer, 0x33c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, spawn_params, 0x340);
ALICE_OBJ_CHECK(AliceObjectUpdateView, owner_character, 0x348);
ALICE_OBJ_CHECK(AliceObjectUpdateView, parent_object, 0x34c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_short_0, 0x364);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_short_1, 0x366);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_short_2, 0x368);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_short_3, 0x36a);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_short_4, 0x36c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_float_0, 0x370);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_float_1, 0x374);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_float_2, 0x378);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_float_3, 0x37c);
ALICE_OBJ_CHECK(AliceObjectUpdateView, work_float_4, 0x380);
ALICE_OBJ_CHECK(AliceObjectUpdateView, word_388, 0x388);

#undef ALICE_OBJ_CHECK

int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl lookup_orientation_sine(int);
float __cdecl lookup_orientation_cosine(int);
float __cdecl lookup_orientation_ratio_quantized_abs(int);
float __cdecl atan2_degrees(float, float);
float __cdecl absolute_scalar_float(float);
float __cdecl square_float_value(float);
int __cdecl square_int_value(int);
float __cdecl sqrt_float_value(float);
extern int g_battle_difficulty;

} // namespace th105
