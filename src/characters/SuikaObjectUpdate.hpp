#ifndef TH105_SUIKA_OBJECT_UPDATE_HPP
#define TH105_SUIKA_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

class SuikaUpdateMotionView {
public:
    void set_components(float angle, float magnitude);
    int selector_random_range(int min_value, int max_value);

    unsigned char opaque_000[0xe8];
};

// Pointer-only fighter view used for both owner_character and opponent.
struct SuikaUpdateOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x10];
    signed char facing;
    unsigned char pad_105[0x37];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x32];
    short health;
    unsigned char pad_176[0x332];
    short melee_invulnerable_time;
    unsigned char pad_4aa[0x2];
    short bullet_invulnerable_time;
    unsigned char pad_4ae[0x4];
    short weather_seal_time;
    unsigned char pad_4b4[0x4];
    int weather;
    unsigned char pad_4bc[0x149];
    signed char skill_level_1;
    unsigned char pad_606[0x1];
    signed char skill_level_3;
    signed char skill_level_4;
    unsigned char pad_609[0x2];
    signed char skill_level_7;
    unsigned char pad_60c[0x1];
    signed char skill_level_9;
    unsigned char pad_60e[0x9e];
    float field_6ac;
    unsigned char pad_6b0[0x80];
    short work_short_0;
    short work_short_1;
    unsigned char pad_734[0x8];
    float work_float_0;
    unsigned char pad_740[0x11];
    unsigned char work_flag_1;

    void dispatch_character_wave_handle(unsigned index);
    void publish_battle_layout_scalar(float value);
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class SuikaLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class SuikaAttackBase {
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

    SuikaUpdateMotionView sprite_state;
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
    SuikaUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0xa];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class SuikaObjectUpdateView : public SuikaLifetimeBase, public SuikaAttackBase {
public:
    virtual void update_action_state();

    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    unsigned char emit_repeated(int mode, int count200, int count201);
    void replace_secondary(int action, float scale, int a2, int a3, int a4);
    void release_secondary();
    void release_auxiliary();
    void turn_heading(float bias, float max_step, float y_offset);
    float stage_surface_height();
    int has_crossed_stage_surface_while_descending();
    void publish_battle_layout_scalar(float value);
    void emit_effect(int id, float x, float y, unsigned char facing, int trailing);
    void forward_hit_quantity(int a0, int a1, short a2, signed char a3);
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
    void publish_bounds_descriptor(int a0, int a1, int a2, int a3, short a4, short a5, short a6);
    SuikaUpdateOwnerView *position_relative_to_owner(int x, int y);
    void update_ping_pong_motion();

    unsigned char pad_338[0x8];
    float *spawn_params;
    short word_344;
    unsigned char pad_346[0x2];
    SuikaUpdateOwnerView *owner_character;
    SuikaObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    unsigned char pad_368[0x8];
    float work_float_0;
    float work_float_1;
};

#define SUIKA_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

SUIKA_UPD_CHECK(SuikaUpdateOwnerView, position_x, 0x0ec);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, position_y, 0x0f0);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, facing, 0x104);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, current_action, 0x13c);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, sequence_index, 0x13e);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, frame_index, 0x140);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, health, 0x174);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, melee_invulnerable_time, 0x4a8);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, bullet_invulnerable_time, 0x4ac);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, weather_seal_time, 0x4b2);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, weather, 0x4b8);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, skill_level_1, 0x605);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, skill_level_3, 0x607);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, skill_level_4, 0x608);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, skill_level_7, 0x60b);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, skill_level_9, 0x60d);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, field_6ac, 0x6ac);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, work_short_0, 0x730);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, work_short_1, 0x732);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, work_float_0, 0x73c);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, work_flag_1, 0x751);

typedef char Check_SuikaLifetimeBase_size[sizeof(SuikaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_SuikaAttackBase_size[sizeof(SuikaAttackBase) == 0x330 ? 1 : -1];

SUIKA_UPD_CHECK(SuikaObjectUpdateView, sprite_state, 0x004);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, position_x, 0x0ec);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, velocity_y, 0x0f8);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, acceleration_y, 0x100);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, facing, 0x104);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, color_blue, 0x110);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, color_alpha, 0x113);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, scale_x, 0x11c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, rotation_z, 0x12c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, current_action, 0x13c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, sequence_time, 0x144);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, opponent, 0x170);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, health, 0x174);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, collision_result, 0x180);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, remaining_hits, 0x184);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, lifetime_330, 0x330);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, spawn_params, 0x340);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, word_344, 0x344);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, owner_character, 0x348);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, parent_object, 0x34c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, work_short_0, 0x364);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, work_short_1, 0x366);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, work_float_0, 0x370);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, work_float_1, 0x374);

#undef SUIKA_UPD_CHECK

int __cdecl selector_random_roll(int modulus);
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl lookup_orientation_sine(int degrees);
float __cdecl lookup_orientation_cosine(int degrees);
float __cdecl lookup_orientation_ratio_quantized_abs(int degrees);
float __cdecl square_float_value(float value);
float __cdecl atan2_degrees(float y, float x);
float __cdecl absolute_scalar_float(float value);

extern int g_battle_difficulty;

}

#endif
