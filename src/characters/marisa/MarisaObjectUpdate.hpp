#pragma once

#include <stddef.h>

namespace th105 {

class Character;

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
class MarisaLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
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



typedef char Check_MarisaLifetimeBase_size[sizeof(MarisaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_MarisaAttackBase_size[sizeof(MarisaAttackBase) == 0x330 ? 1 : -1];




unsigned __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl atan2_degrees(float, float);
float __cdecl square_float_value(float);
extern int g_battle_difficulty;

}  // namespace th105
