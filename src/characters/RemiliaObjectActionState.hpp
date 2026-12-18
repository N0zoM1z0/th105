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

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class RemiliaLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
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
class RemiliaObjectUpdateView : public RemiliaLifetimeBase, public RemiliaAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_phase(int limit);
    void replace_secondary(short key, float width, int subdivisions, int bands, int blend);
    void turn_heading(float bias, float max_step, float y_offset);
    void *position_relative(int x, int y);
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    float stage_surface_height_at_x();
    void update_ping_pong_motion();

    unsigned char pad_338[0x8];
    float *spawn_params;
    unsigned char pad_344[0x4];
    RemiliaUpdateOwnerView *owner_character;
    RemiliaObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    unsigned char pad_366[0xa];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
};

#define REMILIA_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, position_x, 0x0ec);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, position_y, 0x0f0);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, velocity_x, 0x0f4);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, velocity_y, 0x0f8);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, current_action, 0x13c);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, sequence_index, 0x13e);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, frame_index, 0x140);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, health, 0x174);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, hit_stop, 0x186);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, work_short_0, 0x730);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, work_flag_1, 0x751);

typedef char Check_RemiliaLifetimeBase_size[sizeof(RemiliaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_RemiliaAttackBase_size[sizeof(RemiliaAttackBase) == 0x330 ? 1 : -1];

REMILIA_UPD_CHECK(RemiliaObjectUpdateView, sprite_state, 0x004);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, position_x, 0x0ec);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, position_y, 0x0f0);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, velocity_x, 0x0f4);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, velocity_y, 0x0f8);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, facing, 0x104);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_blue, 0x110);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_green, 0x111);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_red, 0x112);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_alpha, 0x113);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, scale_x, 0x11c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, scale_y, 0x120);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, rotation_z, 0x12c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, current_action, 0x13c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, sequence_index, 0x13e);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, frame_index, 0x140);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, frame_timer, 0x142);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, sequence_time, 0x144);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, opponent, 0x170);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, collision_result, 0x180);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, remaining_hits, 0x184);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, lifetime_330, 0x330);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, spawn_params, 0x340);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, owner_character, 0x348);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, parent_object, 0x34c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, work_short_0, 0x364);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, work_float_0, 0x370);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, work_float_1, 0x374);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, work_float_2, 0x378);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, work_float_3, 0x37c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, work_float_4, 0x380);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, graze_count, 0x384);

#undef REMILIA_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);

} // namespace th105

#endif
