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

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class YoumuLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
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
class YoumuObjectUpdateView : public YoumuLifetimeBase, public YoumuAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void turn_heading(float bias, float max_step, float y_offset);
    void *position_relative(int x, int y);
    void *spawn_unparented(int action, float x, float y, unsigned char facing, signed char layer, const unsigned *words, int count);
    float stage_surface_height_at_x();
    void update_ping_pong_motion();
    void publish_bounds_descriptor(int x1, int y1, int x2, int y2, short m10, short m12, short m14);
    void emit_fighter_effect(int code, float x, float y, unsigned char direction, int trailing);
    unsigned char apply_owner_record(unsigned index);

    unsigned char pad_338[0x4];
    signed char draw_layer;
    unsigned char pad_33d[0x3];
    float *spawn_params;
    short word_344;
    unsigned char pad_346[0x2];
    YoumuUpdateOwnerView *owner_character;
    YoumuObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    unsigned char pad_36a[0x6];
    float work_float_0;
    float work_float_1;
    unsigned char pad_378[0xc];
    short graze_count;
};

#define YOUMU_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YOUMU_UPD_CHECK(YoumuUpdateOwnerView, position_x, 0x0ec);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, position_y, 0x0f0);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, velocity_x, 0x0f4);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, velocity_y, 0x0f8);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, facing, 0x104);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, color_alpha, 0x113);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, current_action, 0x13c);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, sequence_index, 0x13e);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, frame_index, 0x140);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, opponent, 0x170);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, health, 0x174);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, hit_stop, 0x186);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, skill_level_3, 0x607);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, skill_level_7, 0x60b);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, skill_level_11, 0x60f);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, work_short_0, 0x730);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, expiry_flag, 0x78c);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_78e, 0x78e);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, byte_7e5, 0x7e5);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_7e6, 0x7e6);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_7e8, 0x7e8);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_7ea, 0x7ea);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, field_7f0, 0x7f0);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, field_7f4, 0x7f4);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, field_7f8, 0x7f8);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, byte_7fc, 0x7fc);

typedef char Check_YoumuLifetimeBase_size[sizeof(YoumuLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YoumuAttackBase_size[sizeof(YoumuAttackBase) == 0x330 ? 1 : -1];

YOUMU_UPD_CHECK(YoumuObjectUpdateView, sprite_state, 0x004);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, position_x, 0x0ec);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, position_y, 0x0f0);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, velocity_x, 0x0f4);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, velocity_y, 0x0f8);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, acceleration_y, 0x100);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, facing, 0x104);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, color_blue, 0x110);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, color_green, 0x111);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, color_red, 0x112);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, color_alpha, 0x113);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, color_mode, 0x114);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, scale_x, 0x11c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, scale_y, 0x120);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, rotation_z, 0x12c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, current_action, 0x13c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, sequence_index, 0x13e);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, frame_index, 0x140);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, frame_timer, 0x142);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, sequence_time, 0x144);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, opponent, 0x170);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, health, 0x174);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, skill_index, 0x17c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, collision_result, 0x180);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, remaining_hits, 0x184);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, lifetime_330, 0x330);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, draw_layer, 0x33c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, spawn_params, 0x340);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, word_344, 0x344);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, owner_character, 0x348);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, parent_object, 0x34c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, work_short_0, 0x364);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, work_short_1, 0x366);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, work_short_2, 0x368);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, work_float_0, 0x370);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, work_float_1, 0x374);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, graze_count, 0x384);

#undef YOUMU_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);

} // namespace th105

#endif
