#ifndef TH105_YUYUKO_OBJECT_UPDATE_HPP
#define TH105_YUYUKO_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {


extern int g_battle_difficulty;

class YuyukoUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YuyukoUpdateTargetView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x80];
    short health;
};

class YuyukoLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class YuyukoAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int set_sequence_frame(short frame);
    virtual void slot20();
    virtual void slot24();
    virtual void update_action_state();

    YuyukoUpdateMotionView sprite_state;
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
    unsigned char pad_124[0x8];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x28];
    YuyukoUpdateTargetView *opponent;
    short health;
    unsigned char pad_176[0x6];
    signed char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.





typedef char Check_YuyukoLifetimeBase_size[sizeof(YuyukoLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YuyukoAttackBase_size[sizeof(YuyukoAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine(int angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
float __cdecl sqrt_float_value(float value);

} // namespace th105

#endif
