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
// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class YukariLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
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





typedef char Check_YukariLifetimeBase_size[sizeof(YukariLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YukariAttackBase_size[sizeof(YukariAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
int __cdecl square_int_value(int value);
float __cdecl lookup_orientation_sine(int angle);

} // namespace th105

#endif
