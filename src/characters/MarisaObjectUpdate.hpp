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
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0x27];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x32];
    short word_174;
    unsigned char pad_176[0xa];
    int state_180;
    unsigned char pad_184[0x2];
    short word_186;
    unsigned char pad_188[0x47e];
    signed char byte_606;
    unsigned char pad_607[0x3];
    signed char byte_60a;
    unsigned char pad_60b[0x2];
    signed char byte_60d;
    signed char byte_60e;
    unsigned char pad_60f[0x121];
    short word_730;
    unsigned char pad_732[0x4];
    short word_736;
    short word_738;
    unsigned char pad_73a[0x2];
    float field_73c;
    float field_740;
    unsigned char pad_744[0xd];
    unsigned char byte_751;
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

    MarisaUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float gravity_100;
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
    unsigned char pad_148[0x28];
    MarisaSpawnOwnerView *target_170;
    unsigned char pad_174[0x8];
    unsigned char byte_17c;
    unsigned char pad_17d[0x3];
    int state_180;
    signed char byte_184;
    unsigned char pad_185;
    short word_186;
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
    float *params_340;
    unsigned char pad_344[0x4];
    MarisaSpawnOwnerView *owner_348;
    MarisaObjectUpdateView *related_34c;
    unsigned char pad_350[0x14];
    short word_364;
    short word_366;
    short word_368;
    unsigned char pad_36a[0x6];
    float field_370;
    float field_374;
    float field_378;
    unsigned char pad_37c[0x8];
    short word_384;
};

#define MARISA_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

typedef char Check_MarisaLifetimeBase_size[sizeof(MarisaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_MarisaAttackBase_size[sizeof(MarisaAttackBase) == 0x330 ? 1 : -1];

MARISA_UPD_CHECK(MarisaSpawnOwnerView, x_ec, 0x0ec);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, y_f0, 0x0f0);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, velocity_x_f4, 0x0f4);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, velocity_y_f8, 0x0f8);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, facing_104, 0x104);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, rotation_12c, 0x12c);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, action_id_13c, 0x13c);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, sequence_index_13e, 0x13e);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, frame_index_140, 0x140);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_174, 0x174);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, state_180, 0x180);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_186, 0x186);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, byte_606, 0x606);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, byte_60a, 0x60a);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, byte_60d, 0x60d);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, byte_60e, 0x60e);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_730, 0x730);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_736, 0x736);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_738, 0x738);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, field_73c, 0x73c);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, field_740, 0x740);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, byte_751, 0x751);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_7a4, 0x7a4);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_7a6, 0x7a6);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, word_7a8, 0x7a8);
MARISA_UPD_CHECK(MarisaSpawnOwnerView, field_7ac, 0x7ac);

MARISA_UPD_CHECK(MarisaObjectUpdateView, motion_004, 0x004);
MARISA_UPD_CHECK(MarisaObjectUpdateView, x_ec, 0x0ec);
MARISA_UPD_CHECK(MarisaObjectUpdateView, y_f0, 0x0f0);
MARISA_UPD_CHECK(MarisaObjectUpdateView, velocity_x_f4, 0x0f4);
MARISA_UPD_CHECK(MarisaObjectUpdateView, velocity_y_f8, 0x0f8);
MARISA_UPD_CHECK(MarisaObjectUpdateView, gravity_100, 0x100);
MARISA_UPD_CHECK(MarisaObjectUpdateView, facing_104, 0x104);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_b_110, 0x110);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_g_111, 0x111);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_r_112, 0x112);
MARISA_UPD_CHECK(MarisaObjectUpdateView, color_a_113, 0x113);
MARISA_UPD_CHECK(MarisaObjectUpdateView, scale_x_11c, 0x11c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, scale_y_120, 0x120);
MARISA_UPD_CHECK(MarisaObjectUpdateView, rotation_12c, 0x12c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, action_id_13c, 0x13c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, sequence_index_13e, 0x13e);
MARISA_UPD_CHECK(MarisaObjectUpdateView, frame_index_140, 0x140);
MARISA_UPD_CHECK(MarisaObjectUpdateView, frame_timer_142, 0x142);
MARISA_UPD_CHECK(MarisaObjectUpdateView, time_counter_144, 0x144);
MARISA_UPD_CHECK(MarisaObjectUpdateView, target_170, 0x170);
MARISA_UPD_CHECK(MarisaObjectUpdateView, byte_17c, 0x17c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, state_180, 0x180);
MARISA_UPD_CHECK(MarisaObjectUpdateView, byte_184, 0x184);
MARISA_UPD_CHECK(MarisaObjectUpdateView, word_186, 0x186);
MARISA_UPD_CHECK(MarisaObjectUpdateView, lifetime_330, 0x330);
MARISA_UPD_CHECK(MarisaObjectUpdateView, params_340, 0x340);
MARISA_UPD_CHECK(MarisaObjectUpdateView, owner_348, 0x348);
MARISA_UPD_CHECK(MarisaObjectUpdateView, related_34c, 0x34c);
MARISA_UPD_CHECK(MarisaObjectUpdateView, word_364, 0x364);
MARISA_UPD_CHECK(MarisaObjectUpdateView, word_366, 0x366);
MARISA_UPD_CHECK(MarisaObjectUpdateView, word_368, 0x368);
MARISA_UPD_CHECK(MarisaObjectUpdateView, field_370, 0x370);
MARISA_UPD_CHECK(MarisaObjectUpdateView, field_374, 0x374);
MARISA_UPD_CHECK(MarisaObjectUpdateView, field_378, 0x378);
MARISA_UPD_CHECK(MarisaObjectUpdateView, word_384, 0x384);

#undef MARISA_UPD_CHECK

unsigned __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl atan2_degrees(float, float);
float __cdecl square_float_value(float);
extern int g_battle_difficulty;

}  // namespace th105
