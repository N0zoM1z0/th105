#ifndef TH105_IKU_OBJECT_UPDATE_HPP
#define TH105_IKU_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

extern int g_battle_difficulty;

class IkuUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};
struct IkuUpdateFighterView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x48];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x32];
    short health;
    unsigned char pad_176[0x10];
    short hit_stop;
    unsigned char pad_188[0x47f];
    signed char skill_level_3;
    unsigned char pad_608[0x1];
    signed char skill_level_5;
    signed char skill_level_6;
    signed char skill_level_7;
    unsigned char pad_60c[0xb4];
    int input_b;
    int input_c;
    unsigned char pad_6c8[0x88];
    signed char work_flag_0;
    unsigned char work_flag_1;
    unsigned char pad_752[0x3a];
    short expiry_flag;
    unsigned char pad_78e[0x22];
    short word_7b0;
    unsigned char byte_7b2;

    void dispatch_character_wave_handle(unsigned index);
    float stage_surface_height();
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class IkuLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class IkuAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void update_action_state();

    IkuUpdateMotionView sprite_state;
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
    float rotation_x;
    unsigned char pad_128[0x4];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x28];
    IkuUpdateFighterView *opponent;
    unsigned char pad_174[0xc];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.




typedef char Check_IkuLifetimeBase_size[sizeof(IkuLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_IkuAttackBase_size[sizeof(IkuAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl sqrt_float_value(float value);

} // namespace th105

#endif
