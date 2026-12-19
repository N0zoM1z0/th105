#pragma once

#include <stddef.h>

namespace th105 {


struct AliceUpdateMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
    int selector_random_range(int a, int b);
};

struct AliceUpdateOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x10];
    signed char facing;
    unsigned char pad_105[0x37];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x2e];
    AliceUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0xa];
    int collision_result;
    unsigned char pad_184[0x480];
    signed char skill_level_0;
    unsigned char pad_605[0x2];
    signed char skill_level_3;
    signed char skill_level_4;
    unsigned char pad_609[0x4];
    signed char skill_level_9;
    unsigned char pad_60e[0x1];
    unsigned char skill_level_11;
    unsigned char pad_610[0xa4];
    int input_horizontal;
    int input_vertical;
    unsigned int input_a;
    unsigned int input_b;
    unsigned int input_c;
    unsigned char pad_6c8[0x89];
    unsigned char work_flag_1;
    unsigned char pad_752[0x3a];
    short expiry_flag;
    short word_78e;
    unsigned char pad_790[0x14];
    short word_7a4;
    short word_7a6;
    unsigned char pad_7a8[0x4];
    short word_7ac;
    unsigned char pad_7ae[0x2];
    float doll_x_7b0[4];
    float doll_y_7c0[4];
    unsigned char byte_7d0;
    unsigned char doll_flag_7d1[4];

    void dispatch_character_wave_handle(unsigned index);
    void publish_battle_layout_scalar(float value);
    void dispatch_indexed_event_member(unsigned index);
};
class AliceLifetimeBase {
public:
    int active;
    unsigned char pad_334[0x4];
};

// Primary AttackObject subobject at +0x000..+0x330.
class AliceAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void set_action(short action_id);
    virtual int select_sequence(short sequence_id);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int select_frame(short frame_id);
    virtual unsigned char next_sequence_frame();
    virtual void slot24();
    virtual void update_action_state();

    AliceUpdateMotionView sprite_state;
    unsigned char pad_005[0xe7];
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
    unsigned char pad_130[0x5];
    unsigned char render_to_battle;
    unsigned char pad_136[0x6];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x28];
    AliceUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0x2];
    int round_damage;
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view; do not instantiate as a recovered allocation.




typedef char Check_AliceLifetimeBase_size[sizeof(AliceLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_AliceAttackBase_size[sizeof(AliceAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl lookup_orientation_sine(int);
float __cdecl lookup_orientation_cosine(int);
float __cdecl lookup_orientation_ratio_quantized_abs(int);
float __cdecl atan2_degrees(float, float);
float __cdecl absolute_scalar_float(float);
float __cdecl square_float_value(float);
int __cdecl square_int_value(int);
float __cdecl sqrt_float_value(float);
extern int g_battle_difficulty;

} // namespace th105
