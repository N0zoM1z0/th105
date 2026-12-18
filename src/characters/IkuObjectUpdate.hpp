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
    float *spawn_params;
    unsigned char pad_344[0x4];
    IkuUpdateFighterView *owner_character;
    IkuObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    unsigned char pad_36c[0x4];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    unsigned char pad_37c[0xa];
    short work_short_5;
};

#define IKU_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

IKU_UPD_CHECK(IkuUpdateFighterView, position_x, 0x0ec);
IKU_UPD_CHECK(IkuUpdateFighterView, position_y, 0x0f0);
IKU_UPD_CHECK(IkuUpdateFighterView, current_action, 0x13c);
IKU_UPD_CHECK(IkuUpdateFighterView, sequence_index, 0x13e);
IKU_UPD_CHECK(IkuUpdateFighterView, frame_index, 0x140);
IKU_UPD_CHECK(IkuUpdateFighterView, health, 0x174);
IKU_UPD_CHECK(IkuUpdateFighterView, hit_stop, 0x186);
IKU_UPD_CHECK(IkuUpdateFighterView, skill_level_3, 0x607);
IKU_UPD_CHECK(IkuUpdateFighterView, skill_level_5, 0x609);
IKU_UPD_CHECK(IkuUpdateFighterView, skill_level_6, 0x60a);
IKU_UPD_CHECK(IkuUpdateFighterView, skill_level_7, 0x60b);
IKU_UPD_CHECK(IkuUpdateFighterView, input_b, 0x6c0);
IKU_UPD_CHECK(IkuUpdateFighterView, input_c, 0x6c4);
IKU_UPD_CHECK(IkuUpdateFighterView, work_flag_0, 0x750);
IKU_UPD_CHECK(IkuUpdateFighterView, work_flag_1, 0x751);
IKU_UPD_CHECK(IkuUpdateFighterView, expiry_flag, 0x78c);
IKU_UPD_CHECK(IkuUpdateFighterView, word_7b0, 0x7b0);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_7b2, 0x7b2);

typedef char Check_IkuLifetimeBase_size[sizeof(IkuLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_IkuAttackBase_size[sizeof(IkuAttackBase) == 0x330 ? 1 : -1];

IKU_UPD_CHECK(IkuObjectUpdateView, sprite_state, 0x004);
IKU_UPD_CHECK(IkuObjectUpdateView, position_x, 0x0ec);
IKU_UPD_CHECK(IkuObjectUpdateView, velocity_y, 0x0f8);
IKU_UPD_CHECK(IkuObjectUpdateView, facing, 0x104);
IKU_UPD_CHECK(IkuObjectUpdateView, color_blue, 0x110);
IKU_UPD_CHECK(IkuObjectUpdateView, color_alpha, 0x113);
IKU_UPD_CHECK(IkuObjectUpdateView, scale_x, 0x11c);
IKU_UPD_CHECK(IkuObjectUpdateView, rotation_x, 0x124);
IKU_UPD_CHECK(IkuObjectUpdateView, rotation_z, 0x12c);
IKU_UPD_CHECK(IkuObjectUpdateView, current_action, 0x13c);
IKU_UPD_CHECK(IkuObjectUpdateView, sequence_time, 0x144);
IKU_UPD_CHECK(IkuObjectUpdateView, opponent, 0x170);
IKU_UPD_CHECK(IkuObjectUpdateView, collision_result, 0x180);
IKU_UPD_CHECK(IkuObjectUpdateView, remaining_hits, 0x184);
IKU_UPD_CHECK(IkuObjectUpdateView, lifetime_330, 0x330);
IKU_UPD_CHECK(IkuObjectUpdateView, spawn_params, 0x340);
IKU_UPD_CHECK(IkuObjectUpdateView, owner_character, 0x348);
IKU_UPD_CHECK(IkuObjectUpdateView, parent_object, 0x34c);
IKU_UPD_CHECK(IkuObjectUpdateView, work_short_0, 0x364);
IKU_UPD_CHECK(IkuObjectUpdateView, work_short_3, 0x36a);
IKU_UPD_CHECK(IkuObjectUpdateView, work_float_0, 0x370);
IKU_UPD_CHECK(IkuObjectUpdateView, work_float_2, 0x378);
IKU_UPD_CHECK(IkuObjectUpdateView, work_short_5, 0x386);

#undef IKU_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl sqrt_float_value(float value);

} // namespace th105

#endif
