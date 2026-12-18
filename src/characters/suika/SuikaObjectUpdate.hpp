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
    float corner_pushback;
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
    __forceinline void retire() { --active; }

    int active;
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




typedef char Check_SuikaLifetimeBase_size[sizeof(SuikaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_SuikaAttackBase_size[sizeof(SuikaAttackBase) == 0x330 ? 1 : -1];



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
