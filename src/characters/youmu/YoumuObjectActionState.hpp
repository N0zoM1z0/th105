#ifndef TH105_YOUMU_OBJECT_UPDATE_HPP
#define TH105_YOUMU_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

class YoumuUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YoumuUpdateOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x8];
    signed char facing;
    unsigned char pad_105[0xe];
    unsigned char color_alpha;
    unsigned char pad_114[0x28];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x2e];
    YoumuUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0x10];
    short hit_stop;
    unsigned char pad_188[0x47f];
    signed char skill_level_3;
    unsigned char pad_608[0x3];
    signed char skill_level_7;
    unsigned char pad_60c[0x3];
    signed char skill_level_11;
    unsigned char pad_610[0x120];
    short work_short_0;
    unsigned char pad_732[0x5a];
    short expiry_flag;
    short word_78e;
    unsigned char pad_790[0x55];
    unsigned char byte_7e5;
    short word_7e6;
    short word_7e8;
    short word_7ea;
    unsigned char pad_7ec[0x4];
    float field_7f0;
    float field_7f4;
    float field_7f8;
    unsigned char byte_7fc;

    void dispatch_character_wave_handle(unsigned index);
};
class YoumuLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class YoumuAttackBase {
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

    YoumuUpdateMotionView sprite_state;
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
    int color_mode;
    unsigned char pad_118[0x4];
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
    YoumuUpdateOwnerView *opponent;
    short health;
    unsigned char pad_176[0x6];
    signed char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view, never construct or embed.




typedef char Check_YoumuLifetimeBase_size[sizeof(YoumuLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YoumuAttackBase_size[sizeof(YoumuAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);

} // namespace th105

#endif
