#ifndef TH105_PATCHOULI_OBJECT_UPDATE_HPP
#define TH105_PATCHOULI_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

class PatchouliUpdateMotionView {
public:
    void set_components(float angle, float magnitude);
    int selector_random_range(int min_value, int max_value);

    unsigned char opaque_000[0xe8];
};

struct PatchouliAuxView {
    unsigned char pad_000[0xe8];
    float x_e8;
    float y_ec;
};

// Pointer-only fighter view used for both owner_348 and target_170.
struct PatchouliUpdateFighterView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x37];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    unsigned char pad_144[0x30];
    short word_174;
    unsigned char pad_176[0xa];
    int field_180;
    unsigned char pad_184[0x2];
    short word_186;
    unsigned char pad_188[0x2fa];
    short word_482;
    unsigned char pad_484[0x24];
    short word_4a8;
    unsigned char pad_4aa[0x2];
    short word_4ac;
    unsigned char pad_4ae[0x156];
    signed char byte_604;
    signed char byte_605;
    unsigned char pad_606[0x1];
    signed char byte_607;
    unsigned char pad_608[0x2];
    signed char byte_60a;
    signed char byte_60b;
    unsigned char pad_60c[0x124];
    short word_730;
    unsigned char pad_732[0x1f];
    unsigned char byte_751;
    unsigned char pad_752[0x52];
    short word_7a4;
    short word_7a6;
    unsigned char pad_7a8[0x8];
    short word_7b0;

    void dispatch_character_wave_handle(unsigned index);
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class PatchouliLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class PatchouliAttackBase {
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

    PatchouliUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0xb];
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char pad_124[0x4];
    float angle_128;
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0xc];
    PatchouliAuxView *aux_154;
    unsigned char pad_158[0x18];
    PatchouliUpdateFighterView *target_170;
    short word_174;
    unsigned char pad_176[0xa];
    int field_180;
    signed char byte_184;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class PatchouliObjectUpdateView : public PatchouliLifetimeBase, public PatchouliAttackBase {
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
    PatchouliUpdateFighterView *position_relative_to_owner(int x, int y);
    void update_ping_pong_motion();

    unsigned char pad_338[0x4];
    signed char byte_33c;
    unsigned char pad_33d[0x3];
    float *params_340;
    unsigned char pad_344[0x4];
    PatchouliUpdateFighterView *owner_348;
    PatchouliObjectUpdateView *related_34c;
    unsigned char pad_350[0x14];
    short word_364;
    short word_366;
    short word_368;
    short word_36a;
    short word_36c;
    unsigned char pad_36e[0x2];
    float field_370;
    float field_374;
    float field_378;
};

#define PATCHOULI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

PATCHOULI_UPD_CHECK(PatchouliAuxView, x_e8, 0x0e8);
PATCHOULI_UPD_CHECK(PatchouliAuxView, y_ec, 0x0ec);

PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, x_ec, 0x0ec);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, y_f0, 0x0f0);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, facing_104, 0x104);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, action_id_13c, 0x13c);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, sequence_index_13e, 0x13e);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, frame_index_140, 0x140);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, frame_timer_142, 0x142);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_174, 0x174);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, field_180, 0x180);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_186, 0x186);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_482, 0x482);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_4a8, 0x4a8);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_4ac, 0x4ac);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, byte_604, 0x604);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, byte_605, 0x605);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, byte_607, 0x607);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, byte_60a, 0x60a);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, byte_60b, 0x60b);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_730, 0x730);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, byte_751, 0x751);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_7a4, 0x7a4);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_7a6, 0x7a6);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_7b0, 0x7b0);

typedef char Check_PatchouliLifetimeBase_size[sizeof(PatchouliLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_PatchouliAttackBase_size[sizeof(PatchouliAttackBase) == 0x330 ? 1 : -1];

PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, motion_004, 0x004);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, x_ec, 0x0ec);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, velocity_y_f8, 0x0f8);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, facing_104, 0x104);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, color_b_110, 0x110);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, color_a_113, 0x113);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, scale_x_11c, 0x11c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, angle_128, 0x128);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, rotation_12c, 0x12c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, action_id_13c, 0x13c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, time_counter_144, 0x144);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, aux_154, 0x154);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, target_170, 0x170);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, word_174, 0x174);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, field_180, 0x180);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, byte_184, 0x184);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, lifetime_330, 0x330);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, byte_33c, 0x33c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, params_340, 0x340);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, owner_348, 0x348);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, related_34c, 0x34c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, word_364, 0x364);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, word_36c, 0x36c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, field_370, 0x370);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, field_378, 0x378);

#undef PATCHOULI_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_cosine(int angle);
float __cdecl lookup_orientation_ratio_quantized_abs(int angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl absolute_scalar_float(float value);

extern int g_battle_difficulty;

} // namespace th105

#endif
