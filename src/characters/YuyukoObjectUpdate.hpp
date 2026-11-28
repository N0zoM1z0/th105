#ifndef TH105_YUYUKO_OBJECT_UPDATE_HPP
#define TH105_YUYUKO_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

extern float g_update_left, g_update_right, g_update_top;
extern int g_match_identifier;

class YuyukoUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YuyukoUpdateTargetView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x80];
    short word_174;
};

struct YuyukoUpdateOwnerView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x37];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x2e];
    YuyukoUpdateTargetView *target_170;
    short word_174;
    unsigned char pad_176[0x10];
    short word_186;
    unsigned char pad_188[0x47e];
    signed char byte_606;
    unsigned char pad_607[0x2];
    signed char byte_609;
    unsigned char pad_60a[0x2];
    signed char byte_60c;
    unsigned char pad_60d[0xa7];
    int field_6b4;
    int field_6b8;
    unsigned char pad_6bc[0x95];
    unsigned char byte_751;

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

    YuyukoUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0xb];
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char pad_124[0x8];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0x28];
    YuyukoUpdateTargetView *target_170;
    short word_174;
    unsigned char pad_176[0x6];
    signed char byte_17c;
    unsigned char pad_17d[0x3];
    int field_180;
    signed char byte_184;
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
    signed char byte_33c;
    unsigned char pad_33d[0x3];
    float *params_340;
    unsigned char pad_344[0x4];
    YuyukoUpdateOwnerView *owner_348;
    YuyukoObjectUpdateView *related_34c;
    unsigned char pad_350[0x14];
    short word_364;
    short word_366;
    unsigned char pad_368[0x4];
    short word_36c;
    unsigned char pad_36e[0x2];
    float field_370;
    float field_374;
    float field_378;
    float field_37c;
    float field_380;
};

#define YUYUKO_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, x_ec, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, y_f0, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, word_174, 0x174);

YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, x_ec, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, y_f0, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, facing_104, 0x104);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, action_id_13c, 0x13c);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, sequence_index_13e, 0x13e);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, frame_index_140, 0x140);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, target_170, 0x170);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, word_174, 0x174);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, word_186, 0x186);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_606, 0x606);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_609, 0x609);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_60c, 0x60c);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_6b4, 0x6b4);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_6b8, 0x6b8);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_751, 0x751);

typedef char Check_YuyukoLifetimeBase_size[sizeof(YuyukoLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YuyukoAttackBase_size[sizeof(YuyukoAttackBase) == 0x330 ? 1 : -1];

YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, motion_004, 0x004);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, x_ec, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, y_f0, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, velocity_x_f4, 0x0f4);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, velocity_y_f8, 0x0f8);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, facing_104, 0x104);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_b_110, 0x110);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_g_111, 0x111);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_r_112, 0x112);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_a_113, 0x113);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, scale_x_11c, 0x11c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, scale_y_120, 0x120);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, rotation_12c, 0x12c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, action_id_13c, 0x13c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, sequence_index_13e, 0x13e);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, frame_index_140, 0x140);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, frame_timer_142, 0x142);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, time_counter_144, 0x144);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, target_170, 0x170);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_174, 0x174);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, byte_17c, 0x17c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_180, 0x180);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, byte_184, 0x184);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, lifetime_330, 0x330);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, byte_33c, 0x33c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, params_340, 0x340);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, owner_348, 0x348);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, related_34c, 0x34c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_364, 0x364);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_366, 0x366);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_36c, 0x36c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_370, 0x370);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_374, 0x374);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_378, 0x378);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_37c, 0x37c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_380, 0x380);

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
