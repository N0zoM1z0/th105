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

struct YuyukoUpdateOwnerView {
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
    YuyukoUpdateTargetView *opponent;
    short health;
    unsigned char pad_176[0x10];
    short hit_stop;
    unsigned char pad_188[0x47e];
    signed char skill_level_2;
    unsigned char pad_607[0x2];
    signed char skill_level_5;
    unsigned char pad_60a[0x2];
    signed char skill_level_8;
    unsigned char pad_60d[0xa7];
    int input_horizontal;
    int input_vertical;
    unsigned char pad_6bc[0x95];
    unsigned char work_flag_1;

    void dispatch_character_wave_handle(unsigned index);
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class YuyukoLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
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
class YuyukoObjectUpdateView : public YuyukoLifetimeBase, public YuyukoAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void replace_secondary(int key, float width, int subdivisions, int bands, int blend);
    void set_secondary_alpha(unsigned char alpha);
    void *position_relative(int x, int y);
    float stage_surface_height();
    void turn_heading(float bias, float max_step, float y_offset);
    void publish_bounds(int a, int b, int c, int d, short e, short f, short g);
    void update_ping_pong_motion();
    void emit_fighter_effect_433cc0(int action, float x, float y, int facing, int layer);
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    void *spawn_parented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);

    unsigned char pad_338[0x4];
    signed char draw_layer;
    unsigned char pad_33d[0x3];
    float *spawn_params;
    unsigned char pad_344[0x4];
    YuyukoUpdateOwnerView *owner_character;
    YuyukoObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    unsigned char pad_368[0x4];
    short work_short_4;
    unsigned char pad_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
};

#define YUYUKO_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, position_x, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, position_y, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, health, 0x174);

YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, position_x, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, position_y, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, facing, 0x104);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, current_action, 0x13c);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, sequence_index, 0x13e);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, frame_index, 0x140);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, opponent, 0x170);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, health, 0x174);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, hit_stop, 0x186);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, skill_level_2, 0x606);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, skill_level_5, 0x609);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, skill_level_8, 0x60c);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, input_horizontal, 0x6b4);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, input_vertical, 0x6b8);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, work_flag_1, 0x751);

typedef char Check_YuyukoLifetimeBase_size[sizeof(YuyukoLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YuyukoAttackBase_size[sizeof(YuyukoAttackBase) == 0x330 ? 1 : -1];

YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, sprite_state, 0x004);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, position_x, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, position_y, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, velocity_x, 0x0f4);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, velocity_y, 0x0f8);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, facing, 0x104);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_blue, 0x110);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_green, 0x111);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_red, 0x112);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_alpha, 0x113);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, scale_x, 0x11c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, scale_y, 0x120);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, rotation_z, 0x12c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, current_action, 0x13c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, sequence_index, 0x13e);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, frame_index, 0x140);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, frame_timer, 0x142);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, sequence_time, 0x144);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, opponent, 0x170);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, health, 0x174);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, skill_index, 0x17c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, collision_result, 0x180);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, remaining_hits, 0x184);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, lifetime_330, 0x330);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, draw_layer, 0x33c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, spawn_params, 0x340);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, owner_character, 0x348);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, parent_object, 0x34c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_short_0, 0x364);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_short_1, 0x366);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_short_4, 0x36c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_float_0, 0x370);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_float_1, 0x374);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_float_2, 0x378);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_float_3, 0x37c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, work_float_4, 0x380);

#undef YUYUKO_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine(int angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
float __cdecl sqrt_float_value(float value);

} // namespace th105

#endif
