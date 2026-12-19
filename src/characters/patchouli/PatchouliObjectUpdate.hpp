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
    __forceinline void retire() { --active; }

    int active;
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





typedef char Check_PatchouliLifetimeBase_size[sizeof(PatchouliLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_PatchouliAttackBase_size[sizeof(PatchouliAttackBase) == 0x330 ? 1 : -1];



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
