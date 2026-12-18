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

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class KomachiLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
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
class KomachiObjectUpdateView : public KomachiLifetimeBase, public KomachiAttackBase {
public:
    virtual void update_action_state();

    unsigned char advance_frame();
    unsigned char advance_phase(int limit);
    unsigned char advance_six(int limit);
    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char emit_owner_gated_pair();
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    float stage_surface_height();
    void set_sprite_uv_size(float u, float v);
    unsigned char has_crossed_stage_surface_while_descending();
    void turn_heading(float bias, float max_step, float y_offset);
    void update_ping_pong_motion();

    unsigned char pad_338[0x4];
    signed char draw_layer;
    unsigned char pad_33d[0x3];
    float *spawn_params;
    unsigned char pad_344[0x4];
    KomachiUpdateOwnerView *owner_character;
    unsigned char pad_34c[0x18];
    short work_short_0;
    short work_short_1;
    unsigned char pad_368[0x8];
    float work_float_0;
    float work_float_1;
    float work_float_2;
};

#define KOMACHI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, position_x, 0x0ec);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, position_y, 0x0f0);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, current_action, 0x13c);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, sequence_index, 0x13e);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, frame_index, 0x140);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, health, 0x174);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, field_4dc, 0x4dc);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, skill_level_0, 0x604);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, skill_level_6, 0x60a);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, skill_level_7, 0x60b);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, work_short_0, 0x730);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, work_short_4, 0x738);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, expiry_flag, 0x78c);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, word_78e, 0x78e);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, field_7a8, 0x7a8);

typedef char Check_KomachiLifetimeBase_size[sizeof(KomachiLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_KomachiAttackBase_size[sizeof(KomachiAttackBase) == 0x330 ? 1 : -1];

KOMACHI_UPD_CHECK(KomachiObjectUpdateView, sprite_state, 0x004);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, position_x, 0x0ec);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, position_y, 0x0f0);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, velocity_x, 0x0f4);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, velocity_y, 0x0f8);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, acceleration_y, 0x100);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, facing, 0x104);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, color_alpha, 0x113);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, scale_x, 0x11c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, scale_y, 0x120);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, rotation_z, 0x12c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, current_action, 0x13c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, sequence_index, 0x13e);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, frame_index, 0x140);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, frame_timer, 0x142);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, sequence_time, 0x144);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, opponent, 0x170);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, collision_result, 0x180);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, remaining_hits, 0x184);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, lifetime_330, 0x330);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, draw_layer, 0x33c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, spawn_params, 0x340);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, owner_character, 0x348);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, work_short_0, 0x364);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, work_short_1, 0x366);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, work_float_0, 0x370);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, work_float_1, 0x374);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, work_float_2, 0x378);

#undef KOMACHI_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
extern int g_battle_difficulty;

} // namespace th105

#endif
