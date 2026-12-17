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
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x48];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x32];
    short word_174;
    unsigned char pad_176[0x366];
    float field_4dc;
    unsigned char pad_4e0[0x124];
    signed char byte_604;
    unsigned char pad_605[0x5];
    signed char byte_60a;
    signed char byte_60b;
    unsigned char pad_60c[0x124];
    short word_730;
    unsigned char pad_732[0x6];
    short word_738;
    unsigned char pad_73a[0x52];
    short word_78c;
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

    KomachiUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float field_100;
    signed char facing_104;
    unsigned char pad_105[0xe];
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
    KomachiUpdateOwnerView *target_170;
    unsigned char pad_174[0xc];
    int field_180;
    signed char byte_184;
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
    signed char byte_33c;
    unsigned char pad_33d[0x3];
    float *params_340;
    unsigned char pad_344[0x4];
    KomachiUpdateOwnerView *owner_348;
    unsigned char pad_34c[0x18];
    short word_364;
    short word_366;
    unsigned char pad_368[0x8];
    float field_370;
    float field_374;
    float field_378;
};

#define KOMACHI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, x_ec, 0x0ec);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, y_f0, 0x0f0);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, action_id_13c, 0x13c);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, sequence_index_13e, 0x13e);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, frame_index_140, 0x140);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, word_174, 0x174);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, field_4dc, 0x4dc);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, byte_604, 0x604);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, byte_60a, 0x60a);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, byte_60b, 0x60b);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, word_730, 0x730);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, word_738, 0x738);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, word_78c, 0x78c);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, word_78e, 0x78e);
KOMACHI_UPD_CHECK(KomachiUpdateOwnerView, field_7a8, 0x7a8);

typedef char Check_KomachiLifetimeBase_size[sizeof(KomachiLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_KomachiAttackBase_size[sizeof(KomachiAttackBase) == 0x330 ? 1 : -1];

KOMACHI_UPD_CHECK(KomachiObjectUpdateView, motion_004, 0x004);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, x_ec, 0x0ec);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, y_f0, 0x0f0);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, velocity_x_f4, 0x0f4);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, velocity_y_f8, 0x0f8);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, field_100, 0x100);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, facing_104, 0x104);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, color_a_113, 0x113);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, scale_x_11c, 0x11c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, scale_y_120, 0x120);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, rotation_12c, 0x12c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, action_id_13c, 0x13c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, sequence_index_13e, 0x13e);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, frame_index_140, 0x140);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, frame_timer_142, 0x142);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, time_counter_144, 0x144);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, target_170, 0x170);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, field_180, 0x180);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, byte_184, 0x184);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, lifetime_330, 0x330);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, byte_33c, 0x33c);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, params_340, 0x340);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, owner_348, 0x348);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, word_364, 0x364);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, word_366, 0x366);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, field_370, 0x370);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, field_374, 0x374);
KOMACHI_UPD_CHECK(KomachiObjectUpdateView, field_378, 0x378);

#undef KOMACHI_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
extern int g_battle_difficulty;

} // namespace th105

#endif
