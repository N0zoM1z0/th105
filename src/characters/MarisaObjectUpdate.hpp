#pragma once

#include <stddef.h>

namespace th105 {

class Fighter;

class MarisaUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

class MarisaSpawnOwnerView {
public:
    void emit_effect(int code, float x, float y, unsigned char direction, int trailing);
    void dispatch_character_wave_handle(unsigned index);
    int spawn_owned(int action, float x, float y, unsigned char direction, int layer, const void *words, int count);

    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x8];
    signed char facing;
    unsigned char pad_105[0x27];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x32];
    short health;
    unsigned char pad_176[0xa];
    int collision_result;
    unsigned char pad_184[0x2];
    short hit_stop;
    unsigned char pad_188[0x47e];
    signed char skill_level_2;
    unsigned char pad_607[0x3];
    signed char skill_level_6;
    unsigned char pad_60b[0x2];
    signed char skill_level_9;
    signed char skill_level_10;
    unsigned char pad_60f[0x121];
    short work_short_0;
    unsigned char pad_732[0x4];
    short work_short_3;
    short work_short_4;
    unsigned char pad_73a[0x2];
    float work_float_0;
    float work_float_1;
    unsigned char pad_744[0xd];
    unsigned char work_flag_1;
    unsigned char pad_752[0x52];
    short word_7a4;
    short word_7a6;
    short word_7a8;
    unsigned char pad_7aa[0x2];
    float field_7ac;
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class MarisaLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class MarisaAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int select_frame(short);
    virtual unsigned char next_sequence_frame();
    virtual void slot24();
    virtual void update_action_state();

    MarisaUpdateMotionView sprite_state;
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
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x28];
    MarisaSpawnOwnerView *opponent;
    unsigned char pad_174[0x8];
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185;
    short hit_stop;
    unsigned char pad_188[0x1a8];
};

// Primary pointer-only receiver. No allocation or complete class-size claim.
class MarisaObjectUpdateView : public MarisaLifetimeBase, public MarisaAttackBase {
public:
    virtual void update_action_state();

    unsigned char advance_frame();
    unsigned char advance_six(int);
    unsigned char advance_phase(int);
    unsigned char emit_repeated(int, int, int);
    void emit_effect(int, float, float, unsigned char, int);
    void *spawn_parented(int, float, float, unsigned char, int, const void *, int);
    void *spawn_unparented(int, float, float, unsigned char, int, const void *, int);
    float stage_surface_height();
    void set_secondary_alpha(unsigned char);
    void replace_secondary(int, float, int, int, int);
    void turn_heading(float, float, float);
    void update_ping_pong_motion();
    Fighter *position_relative_to_owner(int, int);

    unsigned char pad_338[0x8];
    float *spawn_params;
    unsigned char pad_344[0x4];
    MarisaSpawnOwnerView *owner_character;
    MarisaObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    unsigned char pad_36a[0x6];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    unsigned char pad_37c[0x8];
    short graze_count;
};

#define MARISA_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

typedef char Check_MarisaLifetimeBase_size[sizeof(MarisaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_MarisaAttackBase_size[sizeof(MarisaAttackBase) == 0x330 ? 1 : -1];

MARISA_UPD_CHECK(MarisaSpawnOwnerView, position_x, 0x0ec);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, position_y, 0x0f0);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, velocity_x, 0x0f4);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, velocity_y, 0x0f8);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, facing, 0x104);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, rotation_z, 0x12c);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, current_action, 0x13c);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, sequence_index, 0x13e);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, frame_index, 0x140);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, health, 0x174);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, collision_result, 0x180);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, hit_stop, 0x186);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, skill_level_2, 0x606);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, skill_level_6, 0x60a);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, skill_level_9, 0x60d);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, skill_level_10, 0x60e);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, work_short_0, 0x730);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, work_short_3, 0x736);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, work_short_4, 0x738);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, work_float_0, 0x73c);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, work_float_1, 0x740);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, work_flag_1, 0x751);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_7a4, 0x7a4);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_7a6, 0x7a6);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_7a8, 0x7a8);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, field_7ac, 0x7ac);

MARISA_UPD_CHECK(MarisaObjectUpdateView, sprite_state, 0x004);
MARISA_UPD_CHECK(MarisaObjectUpdateView, position_x, 0x0ec);
MARISA_UPD_CHECK(MarisaObjectUpdateView, position_y, 0x0f0);
MARISA_UPD_CHECK(MarisaObjectUpdateView, velocity_x, 0x0f4);
MARISA_UPD_CHECK(MarisaObjectUpdateView, velocity_y, 0x0f8);
MARISA_UPD_CHECK(MarisaObjectUpdateView, acceleration_y, 0x100);
MARISA_UPD_CHECK(MarisaObjectUpdateView, facing, 0x104);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_blue, 0x110);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_green, 0x111);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_red, 0x112);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_alpha, 0x113);
MARISA_UPD_CHECK(MarisaObjectUpdateView, scale_x, 0x11c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, scale_y, 0x120);
MARISA_UPD_CHECK(MarisaObjectUpdateView, rotation_z, 0x12c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, current_action, 0x13c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, sequence_index, 0x13e);
MARISA_UPD_CHECK(MarisaObjectUpdateView, frame_index, 0x140);
MARISA_UPD_CHECK(MarisaObjectUpdateView, frame_timer, 0x142);
MARISA_UPD_CHECK(MarisaObjectUpdateView, sequence_time, 0x144);
MARISA_UPD_CHECK(MarisaObjectUpdateView, opponent, 0x170);
MARISA_UPD_CHECK(MarisaObjectUpdateView, skill_index, 0x17c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, collision_result, 0x180);
MARISA_UPD_CHECK(MarisaObjectUpdateView, remaining_hits, 0x184);
MARISA_UPD_CHECK(MarisaObjectUpdateView, hit_stop, 0x186);
MARISA_UPD_CHECK(MarisaObjectUpdateView, lifetime_330, 0x330);
MARISA_UPD_CHECK(MarisaObjectUpdateView, spawn_params, 0x340);
MARISA_UPD_CHECK(MarisaObjectUpdateView, owner_character, 0x348);
MARISA_UPD_CHECK(MarisaObjectUpdateView, parent_object, 0x34c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, work_short_0, 0x364);
MARISA_UPD_CHECK(MarisaObjectUpdateView, work_short_1, 0x366);
MARISA_UPD_CHECK(MarisaObjectUpdateView, work_short_2, 0x368);
MARISA_UPD_CHECK(MarisaObjectUpdateView, work_float_0, 0x370);
MARISA_UPD_CHECK(MarisaObjectUpdateView, work_float_1, 0x374);
MARISA_UPD_CHECK(MarisaObjectUpdateView, work_float_2, 0x378);
MARISA_UPD_CHECK(MarisaObjectUpdateView, graze_count, 0x384);

#undef MARISA_UPD_CHECK

unsigned __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl atan2_degrees(float, float);
float __cdecl square_float_value(float);
extern int g_battle_difficulty;

}  // namespace th105
