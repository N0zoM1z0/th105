#ifndef TH105_KOMACHI_OBJECT_UPDATE_HPP
#define TH105_KOMACHI_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

class KomachiUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct KomachiUpdateOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x48];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x32];
    short health;
    unsigned char pad_176[0x366];
    float field_4dc;
    unsigned char pad_4e0[0x124];
    signed char skill_level_0;
    unsigned char pad_605[0x5];
    signed char skill_level_6;
    signed char skill_level_7;
    unsigned char pad_60c[0x124];
    short work_short_0;
    unsigned char pad_732[0x6];
    short work_short_4;
    unsigned char pad_73a[0x52];
    short expiry_flag;
    short word_78e;
    unsigned char pad_790[0x18];
    int field_7a8;

    void dispatch_character_wave_handle(unsigned index);
    void publish_battle_layout_scalar(float value);
};
class KomachiLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class KomachiAttackBase {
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

    KomachiUpdateMotionView sprite_state;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char pad_105[0xe];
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
    KomachiUpdateOwnerView *opponent;
    unsigned char pad_174[0xc];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.




typedef char Check_KomachiLifetimeBase_size[sizeof(KomachiLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_KomachiAttackBase_size[sizeof(KomachiAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
extern int g_battle_difficulty;

} // namespace th105

#endif
