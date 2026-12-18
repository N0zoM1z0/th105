#ifndef TH105_UDONGE_OBJECT_UPDATE_HPP
#define TH105_UDONGE_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

class UdongeUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

// Pointer-only fighter view used for both owner_character and opponent.
class UdongeUpdateOwnerView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual int set_action(short action);

    void dispatch_character_wave_handle(unsigned index);
    void reduce_card_gauge(short value);

    unsigned char pad_004[0xe8];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x48];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x32];
    short health;
    unsigned char pad_176[0x490];
    signed char skill_level_2;
    unsigned char pad_607[0x1];
    signed char skill_level_4;
    unsigned char pad_609[0x1];
    signed char skill_level_6;
    unsigned char pad_60b[0x1];
    signed char skill_level_8;
    signed char skill_level_9;
    unsigned char pad_60e[0x11e];
    unsigned char fighter_category;
    unsigned char pad_72d[0x3];
    short work_short_0;
    unsigned char pad_732[0xa];
    float work_float_0;
    unsigned char pad_740[0x11];
    unsigned char work_flag_1;
    unsigned char pad_752[0x16];
    short control_delay;
    unsigned char pad_76a[0x42];
    short word_7ac;
    short word_7ae;
    float field_7b0;
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class UdongeLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class UdongeAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int select_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual void slot24();
    virtual void update_action_state();

    UdongeUpdateMotionView sprite_state;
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
    UdongeUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0xa];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class UdongeObjectUpdateView : public UdongeLifetimeBase, public UdongeAttackBase {
public:
    virtual void update_action_state();

    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    unsigned char emit_repeated(int mode, int count200, int count201);
    void replace_secondary(int action, float scale, int a2, int a3, int a4);
    void turn_heading(float bias, float max_step, float y_offset);
    void emit_effect(int id, float x, float y, unsigned char facing, int trailing);
    void *spawn_unparented(
        int action,
        float x,
        float y,
        signed char facing,
        signed char layer,
        const void *words,
        int count);
    void *spawn_parented(
        int action,
        float x,
        float y,
        signed char facing,
        signed char layer,
        const void *words,
        int count);
    float stage_surface_height();
    void publish_bounds_descriptor(int a0, int a1, int a2, int a3, short a4, short a5, short a6);
    UdongeUpdateOwnerView *position_relative_to_owner(int x, int y);
    void update_ping_pong_motion();

    unsigned char pad_338[0x8];
    float *spawn_params;
    unsigned char pad_344[0x4];
    UdongeUpdateOwnerView *owner_character;
    UdongeObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    unsigned char pad_368[0x4];
    short work_short_4;
    unsigned char pad_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
};

#define UDONGE_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

UDONGE_UPD_CHECK(UdongeUpdateOwnerView, position_x, 0x0ec);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, position_y, 0x0f0);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, current_action, 0x13c);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, sequence_index, 0x13e);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, frame_index, 0x140);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, health, 0x174);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, skill_level_2, 0x606);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, skill_level_4, 0x608);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, skill_level_6, 0x60a);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, skill_level_8, 0x60c);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, skill_level_9, 0x60d);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, fighter_category, 0x72c);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, work_short_0, 0x730);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, work_float_0, 0x73c);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, work_flag_1, 0x751);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, control_delay, 0x768);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, word_7ac, 0x7ac);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, word_7ae, 0x7ae);
UDONGE_UPD_CHECK(UdongeUpdateOwnerView, field_7b0, 0x7b0);

typedef char Check_UdongeLifetimeBase_size[sizeof(UdongeLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_UdongeAttackBase_size[sizeof(UdongeAttackBase) == 0x330 ? 1 : -1];

UDONGE_UPD_CHECK(UdongeObjectUpdateView, sprite_state, 0x004);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, position_x, 0x0ec);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, velocity_y, 0x0f8);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, acceleration_y, 0x100);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, facing, 0x104);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, color_blue, 0x110);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, color_alpha, 0x113);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, scale_x, 0x11c);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, rotation_z, 0x12c);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, current_action, 0x13c);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, sequence_time, 0x144);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, opponent, 0x170);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, health, 0x174);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, collision_result, 0x180);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, remaining_hits, 0x184);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, lifetime_330, 0x330);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, spawn_params, 0x340);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, owner_character, 0x348);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, parent_object, 0x34c);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, work_short_0, 0x364);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, work_short_1, 0x366);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, work_short_4, 0x36c);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, work_float_0, 0x370);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, work_float_1, 0x374);
UDONGE_UPD_CHECK(UdongeObjectUpdateView, work_float_2, 0x378);

#undef UDONGE_UPD_CHECK

int __cdecl selector_random_roll(int modulus);
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);

extern int g_battle_difficulty;

}

#endif
