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

// Pointer-only fighter view used for both the owner and the opponent.
struct IkuUpdateFighterView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x48];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x32];
    short word_174;
    unsigned char pad_176[0x10];
    short word_186;
    unsigned char pad_188[0x47f];
    signed char byte_607;
    unsigned char pad_608[0x1];
    signed char byte_609;
    signed char byte_60a;
    signed char byte_60b;
    unsigned char pad_60c[0xb4];
    int field_6c0;
    int field_6c4;
    unsigned char pad_6c8[0x88];
    signed char byte_750;
    unsigned char byte_751;
    unsigned char pad_752[0x3a];
    short word_78c;
    unsigned char pad_78e[0x22];
    short word_7b0;
    unsigned char byte_7b2;

    void dispatch_character_wave_handle(unsigned index);
    float stage_surface_height();
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class IkuLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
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

    IkuUpdateMotionView motion_004;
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
    float field_124;
    unsigned char pad_128[0x4];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0x28];
    IkuUpdateFighterView *target_170;
    unsigned char pad_174[0xc];
    int field_180;
    signed char byte_184;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class IkuObjectUpdateView : public IkuLifetimeBase, public IkuAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    void *spawn_parented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    float stage_surface_height();
    void set_sprite_uv_size(float u, float v);
    void turn_heading(float bias, float max_step, float y_offset);
    void update_ping_pong_motion();
    void set_secondary_flags(unsigned char a, unsigned char b);
    void set_secondary_alpha(unsigned char alpha);
    void *position_relative(int x, int y);
    void emit_fighter_effect_433cc0(int action, float x, float y, int facing, int layer);
    void publish_bounds(int a, int b, int c, int d, short e, short f, short g);

    unsigned char pad_338[0x8];
    float *params_340;
    unsigned char pad_344[0x4];
    IkuUpdateFighterView *owner_348;
    IkuObjectUpdateView *related_34c;
    unsigned char pad_350[0x14];
    short word_364;
    short word_366;
    short word_368;
    short word_36a;
    unsigned char pad_36c[0x4];
    float field_370;
    float field_374;
    float field_378;
    unsigned char pad_37c[0xa];
    short word_386;
};

#define IKU_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

IKU_UPD_CHECK(IkuUpdateFighterView, x_ec, 0x0ec);
IKU_UPD_CHECK(IkuUpdateFighterView, y_f0, 0x0f0);
IKU_UPD_CHECK(IkuUpdateFighterView, action_id_13c, 0x13c);
IKU_UPD_CHECK(IkuUpdateFighterView, sequence_index_13e, 0x13e);
IKU_UPD_CHECK(IkuUpdateFighterView, frame_index_140, 0x140);
IKU_UPD_CHECK(IkuUpdateFighterView, word_174, 0x174);
IKU_UPD_CHECK(IkuUpdateFighterView, word_186, 0x186);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_607, 0x607);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_609, 0x609);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_60a, 0x60a);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_60b, 0x60b);
IKU_UPD_CHECK(IkuUpdateFighterView, field_6c0, 0x6c0);
IKU_UPD_CHECK(IkuUpdateFighterView, field_6c4, 0x6c4);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_750, 0x750);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_751, 0x751);
IKU_UPD_CHECK(IkuUpdateFighterView, word_78c, 0x78c);
IKU_UPD_CHECK(IkuUpdateFighterView, word_7b0, 0x7b0);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_7b2, 0x7b2);

typedef char Check_IkuLifetimeBase_size[sizeof(IkuLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_IkuAttackBase_size[sizeof(IkuAttackBase) == 0x330 ? 1 : -1];

IKU_UPD_CHECK(IkuObjectUpdateView, motion_004, 0x004);
IKU_UPD_CHECK(IkuObjectUpdateView, x_ec, 0x0ec);
IKU_UPD_CHECK(IkuObjectUpdateView, velocity_y_f8, 0x0f8);
IKU_UPD_CHECK(IkuObjectUpdateView, facing_104, 0x104);
IKU_UPD_CHECK(IkuObjectUpdateView, color_b_110, 0x110);
IKU_UPD_CHECK(IkuObjectUpdateView, color_a_113, 0x113);
IKU_UPD_CHECK(IkuObjectUpdateView, scale_x_11c, 0x11c);
IKU_UPD_CHECK(IkuObjectUpdateView, field_124, 0x124);
IKU_UPD_CHECK(IkuObjectUpdateView, rotation_12c, 0x12c);
IKU_UPD_CHECK(IkuObjectUpdateView, action_id_13c, 0x13c);
IKU_UPD_CHECK(IkuObjectUpdateView, time_counter_144, 0x144);
IKU_UPD_CHECK(IkuObjectUpdateView, target_170, 0x170);
IKU_UPD_CHECK(IkuObjectUpdateView, field_180, 0x180);
IKU_UPD_CHECK(IkuObjectUpdateView, byte_184, 0x184);
IKU_UPD_CHECK(IkuObjectUpdateView, lifetime_330, 0x330);
IKU_UPD_CHECK(IkuObjectUpdateView, params_340, 0x340);
IKU_UPD_CHECK(IkuObjectUpdateView, owner_348, 0x348);
IKU_UPD_CHECK(IkuObjectUpdateView, related_34c, 0x34c);
IKU_UPD_CHECK(IkuObjectUpdateView, word_364, 0x364);
IKU_UPD_CHECK(IkuObjectUpdateView, word_36a, 0x36a);
IKU_UPD_CHECK(IkuObjectUpdateView, field_370, 0x370);
IKU_UPD_CHECK(IkuObjectUpdateView, field_378, 0x378);
IKU_UPD_CHECK(IkuObjectUpdateView, word_386, 0x386);

#undef IKU_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl sqrt_float_value(float value);

} // namespace th105

#endif
