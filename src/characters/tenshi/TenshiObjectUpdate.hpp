#ifndef TH105_TENSHI_OBJECT_UPDATE_HPP
#define TH105_TENSHI_OBJECT_UPDATE_HPP

#include <stddef.h>
#include <deque>
#include "battle/spell/SpellRuntime.hpp"

namespace th105 {

class TenshiUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

class TenshiSurfaceView {
public:
    void fill_stage_surface_range(float a, float b, float c);

    unsigned char opaque_000[0xc];
};

struct TenshiAuxView {
    unsigned char pad_000[0xe8];
    float position_x;
    float position_y;
};

class TenshiObjectFactoryView {
public:
    virtual void slot00();
    virtual void *spawn(
        void *a,
        void *b,
        int action,
        float x,
        float y,
        unsigned char facing,
        int layer,
        const unsigned *words,
        int count);
};
struct TenshiUpdateFighterView {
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
    unsigned char pad_176[0x10];
    short hit_stop;
    unsigned char pad_188[0x3d2];
    signed char hand_count;
    unsigned char pad_55b[0x1];
    std::deque<FighterSequenceSlot> hand;
    unsigned char pad_570[0x94];
    signed char skill_level_0;
    signed char skill_level_1;
    signed char skill_level_2;
    unsigned char pad_607[0x51];
    TenshiObjectFactoryView *factory_658;
    unsigned char pad_65c[0xd4];
    short work_short_0;
    short work_short_1;
    unsigned char pad_734[0x4];
    short work_short_4;
    unsigned char pad_73a[0x12];
    float work_float_4;
    unsigned char pad_750[0x1];
    unsigned char work_flag_1;
    unsigned char pad_752[0x52];
    float terrain_y_7a4[8];
    float pillar_x_7c4[12];
    float pillar_y_7f4[12];
    float field_824;
    float field_828;
    unsigned char byte_82c;
    unsigned char pad_82d[0x1];
    short word_82e;
    short word_830;
    unsigned char pad_832[0x2];
    int field_834;
    int field_838;
    unsigned char pad_83c[0x4];
    short word_840;

    void dispatch_character_wave_handle(unsigned index);
    void publish_layout_scalar(float value);
    float stage_surface_height();
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class TenshiLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
    unsigned char pad_334[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class TenshiAttackBase {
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

    TenshiUpdateMotionView sprite_state;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x8];
    signed char facing;
    unsigned char pad_105[0x3];
    float center_x;
    float center_y;
    unsigned char color_blue;
    unsigned char color_green;
    unsigned char color_red;
    unsigned char color_alpha;
    unsigned char pad_114[0x8];
    float scale_x;
    float scale_y;
    unsigned char pad_124[0x8];
    float rotation_z;
    TenshiSurfaceView surface_130;
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0xc];
    TenshiAuxView *aux_sprite;
    unsigned char pad_158[0x14];
    void *related_object;
    TenshiUpdateFighterView *opponent;
    unsigned char pad_174[0xc];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.





typedef char Check_TenshiLifetimeBase_size[sizeof(TenshiLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_TenshiAttackBase_size[sizeof(TenshiAttackBase) == 0x330 ? 1 : -1];



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);


extern int g_announced_weather, g_battle_difficulty;
extern unsigned char g_battle_stage;

} // namespace th105

#endif
