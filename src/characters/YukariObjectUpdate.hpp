#ifndef TH105_YUKARI_OBJECT_UPDATE_HPP
#define TH105_YUKARI_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

extern int g_match_identifier;
extern float g_update_left, g_update_right, g_update_top;

class YukariUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YukariUpdateAuxView {
    unsigned char pad_000[0xe8];
    float field_e8;
    float field_ec;
};

struct YukariUpdateTargetView {
    unsigned char pad_000[0xec];
    float x_ec;
    unsigned char pad_0f0[0x14];
    signed char facing_104;
    unsigned char pad_105[0x6f];
    short word_174;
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
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float field_100;
    signed char facing_104;
    unsigned char pad_105[0xe];
    unsigned char color_a_113;
    unsigned char pad_114[0x18];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x32];
    short word_174;
    unsigned char pad_176[0x10];
    short word_186;
    unsigned char pad_188[0x47e];
    signed char byte_606;
    unsigned char pad_607[0x1];
    signed char byte_608;
    signed char byte_609;
    signed char byte_60a;
    unsigned char pad_60b[0x1];
    signed char byte_60c;
    unsigned char pad_60d[0x9f];
    float field_6ac;
    unsigned char pad_6b0[0xa1];
    unsigned char byte_751;
    unsigned char pad_752[0x52];
    short word_7a4;
    short word_7a6;
    unsigned char byte_7a8;
    unsigned char pad_7a9[0x3];
    float field_7ac;
    float field_7b0;
    float field_7b4;
    float field_7b8;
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

    YukariUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float field_100;
    signed char facing_104;
    unsigned char pad_105[0xb];
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char pad_124[0x8];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0xc];
    YukariUpdateAuxView *aux_154;
    unsigned char pad_158[0x18];
    YukariUpdateTargetView *target_170;
    unsigned char pad_174[0xc];
    int field_180;
    signed char byte_184;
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
    float *params_340;
    short word_344;
    unsigned char pad_346[0x2];
    YukariUpdateOwnerView *owner_348;
    YukariObjectUpdateView *related_34c;
    unsigned char pad_350[0x14];
    short word_364;
    short word_366;
    unsigned char pad_368[0x2];
    short word_36a;
    short word_36c;
    unsigned char pad_36e[0x2];
    float field_370;
    float field_374;
    float field_378;
};

#define YUKARI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YUKARI_UPD_CHECK(YukariUpdateAuxView, field_e8, 0x0e8);
YUKARI_UPD_CHECK(YukariUpdateAuxView, field_ec, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateTargetView, x_ec, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateTargetView, facing_104, 0x104);
YUKARI_UPD_CHECK(YukariUpdateTargetView, word_174, 0x174);

YUKARI_UPD_CHECK(YukariUpdateOwnerView, x_ec, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, y_f0, 0x0f0);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, velocity_x_f4, 0x0f4);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, velocity_y_f8, 0x0f8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_100, 0x100);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, facing_104, 0x104);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, color_a_113, 0x113);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, rotation_12c, 0x12c);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, action_id_13c, 0x13c);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, sequence_index_13e, 0x13e);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, frame_index_140, 0x140);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_174, 0x174);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_186, 0x186);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_606, 0x606);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_608, 0x608);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_609, 0x609);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_60a, 0x60a);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_60c, 0x60c);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_6ac, 0x6ac);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_751, 0x751);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7a4, 0x7a4);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7a6, 0x7a6);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_7a8, 0x7a8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_7ac, 0x7ac);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_7b0, 0x7b0);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_7b4, 0x7b4);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_7b8, 0x7b8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7bc, 0x7bc);

typedef char Check_YukariLifetimeBase_size[sizeof(YukariLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YukariAttackBase_size[sizeof(YukariAttackBase) == 0x330 ? 1 : -1];

YUKARI_UPD_CHECK(YukariObjectUpdateView, motion_004, 0x004);
YUKARI_UPD_CHECK(YukariObjectUpdateView, x_ec, 0x0ec);
YUKARI_UPD_CHECK(YukariObjectUpdateView, y_f0, 0x0f0);
YUKARI_UPD_CHECK(YukariObjectUpdateView, velocity_x_f4, 0x0f4);
YUKARI_UPD_CHECK(YukariObjectUpdateView, velocity_y_f8, 0x0f8);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_100, 0x100);
YUKARI_UPD_CHECK(YukariObjectUpdateView, facing_104, 0x104);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_b_110, 0x110);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_g_111, 0x111);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_r_112, 0x112);
YUKARI_UPD_CHECK(YukariObjectUpdateView, color_a_113, 0x113);
YUKARI_UPD_CHECK(YukariObjectUpdateView, scale_x_11c, 0x11c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, scale_y_120, 0x120);
YUKARI_UPD_CHECK(YukariObjectUpdateView, rotation_12c, 0x12c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, action_id_13c, 0x13c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, sequence_index_13e, 0x13e);
YUKARI_UPD_CHECK(YukariObjectUpdateView, frame_index_140, 0x140);
YUKARI_UPD_CHECK(YukariObjectUpdateView, frame_timer_142, 0x142);
YUKARI_UPD_CHECK(YukariObjectUpdateView, time_counter_144, 0x144);
YUKARI_UPD_CHECK(YukariObjectUpdateView, aux_154, 0x154);
YUKARI_UPD_CHECK(YukariObjectUpdateView, target_170, 0x170);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_180, 0x180);
YUKARI_UPD_CHECK(YukariObjectUpdateView, byte_184, 0x184);
YUKARI_UPD_CHECK(YukariObjectUpdateView, lifetime_330, 0x330);
YUKARI_UPD_CHECK(YukariObjectUpdateView, params_340, 0x340);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_344, 0x344);
YUKARI_UPD_CHECK(YukariObjectUpdateView, owner_348, 0x348);
YUKARI_UPD_CHECK(YukariObjectUpdateView, related_34c, 0x34c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_364, 0x364);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_366, 0x366);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_36a, 0x36a);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_36c, 0x36c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_370, 0x370);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_374, 0x374);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_378, 0x378);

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
