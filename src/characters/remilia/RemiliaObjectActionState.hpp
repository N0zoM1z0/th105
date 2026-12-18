#ifndef TH105_REMILIA_OBJECT_UPDATE_HPP
#define TH105_REMILIA_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

class RemiliaUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct RemiliaUpdateOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x40];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x32];
    short health;
    unsigned char pad_176[0x10];
    short hit_stop;
    unsigned char pad_188[0x5a8];
    short work_short_0;
    unsigned char pad_732[0x1f];
    unsigned char work_flag_1;

    void dispatch_character_wave_handle(unsigned index);
};
class RemiliaLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class RemiliaAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void select_sequence(short sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void dispatch_slot20();
    virtual void slot24();
    virtual void update_action_state();

    RemiliaUpdateMotionView sprite_state;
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
    RemiliaUpdateOwnerView *opponent;
    unsigned char pad_174[0xc];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.




typedef char Check_RemiliaLifetimeBase_size[sizeof(RemiliaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_RemiliaAttackBase_size[sizeof(RemiliaAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);

} // namespace th105

#endif
