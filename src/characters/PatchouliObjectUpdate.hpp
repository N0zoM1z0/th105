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
    float position_x;
    float position_y;
};

// Pointer-only fighter view used for both owner_character and opponent.
struct PatchouliUpdateFighterView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x10];
    signed char facing;
    unsigned char pad_105[0x37];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    unsigned char pad_144[0x30];
    short health;
    unsigned char pad_176[0xa];
    int collision_result;
    unsigned char pad_184[0x2];
    short hit_stop;
    unsigned char pad_188[0x2fa];
    short spirit;
    unsigned char pad_484[0x24];
    short melee_invulnerable_time;
    unsigned char pad_4aa[0x2];
    short bullet_invulnerable_time;
    unsigned char pad_4ae[0x156];
    signed char skill_level_0;
    signed char skill_level_1;
    unsigned char pad_606[0x1];
    signed char skill_level_3;
    unsigned char pad_608[0x2];
    signed char skill_level_6;
    signed char skill_level_7;
    unsigned char pad_60c[0x124];
    short work_short_0;
    unsigned char pad_732[0x1f];
    unsigned char work_flag_1;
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

    PatchouliUpdateMotionView sprite_state;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x8];
    signed char facing;
    unsigned char pad_105[0xb];
    unsigned char color_blue;
    unsigned char color_green;
    unsigned char color_red;
    unsigned char color_alpha;
    unsigned char pad_114[0x8];
    float scale_x;
    float scale_y;
    unsigned char pad_124[0x4];
    float rotation_y;
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0xc];
    PatchouliAuxView *aux_sprite;
    unsigned char pad_158[0x18];
    PatchouliUpdateFighterView *opponent;
    short health;
    unsigned char pad_176[0xa];
    int collision_result;
    signed char remaining_hits;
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
    signed char draw_layer;
    unsigned char pad_33d[0x3];
    float *spawn_params;
    unsigned char pad_344[0x4];
    PatchouliUpdateFighterView *owner_character;
    PatchouliObjectUpdateView *parent_object;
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
};

#define PATCHOULI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

PATCHOULI_UPD_CHECK(PatchouliAuxView, position_x, 0x0e8);
PATCHOULI_UPD_CHECK(PatchouliAuxView, position_y, 0x0ec);

PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, position_x, 0x0ec);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, position_y, 0x0f0);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, facing, 0x104);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, current_action, 0x13c);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, sequence_index, 0x13e);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, frame_index, 0x140);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, frame_timer, 0x142);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, health, 0x174);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, collision_result, 0x180);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, hit_stop, 0x186);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, spirit, 0x482);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, melee_invulnerable_time, 0x4a8);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, bullet_invulnerable_time, 0x4ac);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, skill_level_0, 0x604);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, skill_level_1, 0x605);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, skill_level_3, 0x607);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, skill_level_6, 0x60a);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, skill_level_7, 0x60b);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, work_short_0, 0x730);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, work_flag_1, 0x751);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_7a4, 0x7a4);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_7a6, 0x7a6);
PATCHOULI_UPD_CHECK(PatchouliUpdateFighterView, word_7b0, 0x7b0);

typedef char Check_PatchouliLifetimeBase_size[sizeof(PatchouliLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_PatchouliAttackBase_size[sizeof(PatchouliAttackBase) == 0x330 ? 1 : -1];

PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, sprite_state, 0x004);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, position_x, 0x0ec);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, velocity_y, 0x0f8);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, facing, 0x104);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, color_blue, 0x110);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, color_alpha, 0x113);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, scale_x, 0x11c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, rotation_y, 0x128);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, rotation_z, 0x12c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, current_action, 0x13c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, sequence_time, 0x144);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, aux_sprite, 0x154);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, opponent, 0x170);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, health, 0x174);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, collision_result, 0x180);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, remaining_hits, 0x184);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, lifetime_330, 0x330);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, draw_layer, 0x33c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, spawn_params, 0x340);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, owner_character, 0x348);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, parent_object, 0x34c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, work_short_0, 0x364);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, work_short_4, 0x36c);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, work_float_0, 0x370);
PATCHOULI_UPD_CHECK(PatchouliObjectUpdateView, work_float_2, 0x378);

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
