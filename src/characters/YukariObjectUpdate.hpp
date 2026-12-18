#ifndef TH105_YUKARI_OBJECT_UPDATE_HPP
#define TH105_YUKARI_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

extern int g_battle_difficulty;


class YukariUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YukariUpdateAuxView {
    unsigned char pad_000[0xe8];
    float position_x;
    float position_y;
};

struct YukariUpdateTargetView {
    unsigned char pad_000[0xec];
    float position_x;
    unsigned char pad_0f0[0x14];
    signed char facing;
    unsigned char pad_105[0x6f];
    short health;
};

// Pointer-only owner view (the spawning fighter).
class YukariUpdateOwnerView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);

    void release_auxiliary();
    float stage_surface_height();
    void publish_layout_scalar(float value);
    void dispatch_character_wave_handle(unsigned index);

    unsigned char pad_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char pad_105[0xe];
    unsigned char color_alpha;
    unsigned char pad_114[0x18];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x32];
    short health;
    unsigned char pad_176[0x10];
    short hit_stop;
    unsigned char pad_188[0x47e];
    signed char skill_level_2;
    unsigned char pad_607[0x1];
    signed char skill_level_4;
    signed char skill_level_5;
    signed char skill_level_6;
    unsigned char pad_60b[0x1];
    signed char skill_level_8;
    unsigned char pad_60d[0x9f];
    float field_6ac;
    unsigned char pad_6b0[0xa1];
    unsigned char work_flag_1;
    unsigned char pad_752[0x52];
    short word_7a4;
    short word_7a6;
    unsigned char byte_7a8;
    unsigned char pad_7a9[0x3];
    float bridge_7ac[4];
    short word_7bc;
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class YukariLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class YukariAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual void slot24();
    virtual void update_action_state();

    YukariUpdateMotionView sprite_state;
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
    unsigned char pad_148[0xc];
    YukariUpdateAuxView *aux_sprite;
    unsigned char pad_158[0x18];
    YukariUpdateTargetView *opponent;
    unsigned char pad_174[0xc];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class YukariObjectUpdateView : public YukariLifetimeBase, public YukariAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    void release_auxiliary();
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void *position_relative(int x, int y);
    float stage_surface_height();
    void replace_secondary(int key, float width, int subdivisions, int bands, int blend);
    void release_secondary();
    void set_secondary_alpha(unsigned char alpha);
    void publish_layout_scalar(float value);
    void dispatch_character_wave_handle(unsigned index);
    void turn_heading(float bias, float max_step, float y_offset);
    void update_ping_pong_motion();
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    void *spawn_parented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);

    unsigned char pad_338[0x8];
    float *spawn_params;
    short word_344;
    unsigned char pad_346[0x2];
    YukariUpdateOwnerView *owner_character;
    YukariObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    unsigned char pad_368[0x2];
    short work_short_3;
    short work_short_4;
    unsigned char pad_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
};

#define YUKARI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YUKARI_UPD_CHECK(YukariUpdateAuxView, position_x, 0x0e8);
YUKARI_UPD_CHECK(YukariUpdateAuxView, position_y, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateTargetView, position_x, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateTargetView, facing, 0x104);
YUKARI_UPD_CHECK(YukariUpdateTargetView, health, 0x174);

YUKARI_UPD_CHECK(YukariUpdateOwnerView, position_x, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, position_y, 0x0f0);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, velocity_x, 0x0f4);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, velocity_y, 0x0f8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, acceleration_y, 0x100);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, facing, 0x104);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, color_alpha, 0x113);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, rotation_z, 0x12c);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, current_action, 0x13c);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, sequence_index, 0x13e);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, frame_index, 0x140);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, health, 0x174);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, hit_stop, 0x186);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, skill_level_2, 0x606);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, skill_level_4, 0x608);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, skill_level_5, 0x609);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, skill_level_6, 0x60a);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, skill_level_8, 0x60c);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_6ac, 0x6ac);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, work_flag_1, 0x751);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7a4, 0x7a4);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7a6, 0x7a6);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_7a8, 0x7a8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, bridge_7ac, 0x7ac);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7bc, 0x7bc);

typedef char Check_YukariLifetimeBase_size[sizeof(YukariLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YukariAttackBase_size[sizeof(YukariAttackBase) == 0x330 ? 1 : -1];

YUKARI_UPD_CHECK(YukariObjectUpdateView, sprite_state, 0x004);
YUKARI_UPD_CHECK(YukariObjectUpdateView, position_x, 0x0ec);
YUKARI_UPD_CHECK(YukariObjectUpdateView, position_y, 0x0f0);
YUKARI_UPD_CHECK(YukariObjectUpdateView, velocity_x, 0x0f4);
YUKARI_UPD_CHECK(YukariObjectUpdateView, velocity_y, 0x0f8);
YUKARI_UPD_CHECK(YukariObjectUpdateView, acceleration_y, 0x100);
YUKARI_UPD_CHECK(YukariObjectUpdateView, facing, 0x104);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_blue, 0x110);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_green, 0x111);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_red, 0x112);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_alpha, 0x113);
YUKARI_UPD_CHECK(YukariObjectUpdateView, scale_x, 0x11c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, scale_y, 0x120);
YUKARI_UPD_CHECK(YukariObjectUpdateView, rotation_z, 0x12c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, current_action, 0x13c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, sequence_index, 0x13e);
YUKARI_UPD_CHECK(YukariObjectUpdateView, frame_index, 0x140);
YUKARI_UPD_CHECK(YukariObjectUpdateView, frame_timer, 0x142);
YUKARI_UPD_CHECK(YukariObjectUpdateView, sequence_time, 0x144);
YUKARI_UPD_CHECK(YukariObjectUpdateView, aux_sprite, 0x154);
YUKARI_UPD_CHECK(YukariObjectUpdateView, opponent, 0x170);
YUKARI_UPD_CHECK(YukariObjectUpdateView, collision_result, 0x180);
YUKARI_UPD_CHECK(YukariObjectUpdateView, remaining_hits, 0x184);
YUKARI_UPD_CHECK(YukariObjectUpdateView, lifetime_330, 0x330);
YUKARI_UPD_CHECK(YukariObjectUpdateView, spawn_params, 0x340);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_344, 0x344);
YUKARI_UPD_CHECK(YukariObjectUpdateView, owner_character, 0x348);
YUKARI_UPD_CHECK(YukariObjectUpdateView, parent_object, 0x34c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, work_short_0, 0x364);
YUKARI_UPD_CHECK(YukariObjectUpdateView, work_short_1, 0x366);
YUKARI_UPD_CHECK(YukariObjectUpdateView, work_short_3, 0x36a);
YUKARI_UPD_CHECK(YukariObjectUpdateView, work_short_4, 0x36c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, work_float_0, 0x370);
YUKARI_UPD_CHECK(YukariObjectUpdateView, work_float_1, 0x374);
YUKARI_UPD_CHECK(YukariObjectUpdateView, work_float_2, 0x378);

#undef YUKARI_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
int __cdecl square_int_value(int value);
float __cdecl lookup_orientation_sine(int angle);

} // namespace th105

#endif
