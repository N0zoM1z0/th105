#ifndef TH105_TENSHI_OBJECT_UPDATE_HPP
#define TH105_TENSHI_OBJECT_UPDATE_HPP

#include <stddef.h>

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
    float field_e8;
    float field_ec;
};

class TenshiSequenceSlotsView {
public:
    short *subscript(unsigned index);

    unsigned char opaque_000[0x4];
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

// Pointer-only fighter view used for both the owner and the opponent.
struct TenshiUpdateFighterView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x37];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x32];
    short word_174;
    unsigned char pad_176[0x10];
    short word_186;
    unsigned char pad_188[0x3d2];
    signed char byte_55a;
    unsigned char pad_55b[0x1];
    TenshiSequenceSlotsView slots_55c;
    unsigned char pad_560[0xa4];
    signed char byte_604;
    signed char byte_605;
    signed char byte_606;
    unsigned char pad_607[0x51];
    TenshiObjectFactoryView *factory_658;
    unsigned char pad_65c[0xd4];
    short word_730;
    short word_732;
    unsigned char pad_734[0x4];
    short word_738;
    unsigned char pad_73a[0x12];
    float field_74c;
    unsigned char pad_750[0x1];
    unsigned char byte_751;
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
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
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

    TenshiUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0x3];
    float field_108;
    float field_10c;
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char pad_124[0x8];
    float rotation_12c;
    TenshiSurfaceView surface_130;
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0xc];
    TenshiAuxView *aux_154;
    unsigned char pad_158[0x14];
    void *field_16c;
    TenshiUpdateFighterView *target_170;
    unsigned char pad_174[0xc];
    int field_180;
    signed char byte_184;
    unsigned char pad_185[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class TenshiObjectUpdateView : public TenshiLifetimeBase, public TenshiAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    float stage_surface_height();
    void publish_layout_scalar(float value);
    void turn_heading(float bias, float max_step, float y_offset);
    void *position_relative(int x, int y);
    void release_auxiliary();
    void update_ping_pong_motion();
    void *spawn_unparented(
        int action,
        float x,
        float y,
        unsigned char facing,
        int layer,
        const unsigned *words,
        int count);
    void *spawn_parented(
        int action,
        float x,
        float y,
        unsigned char facing,
        int layer,
        const unsigned *words,
        int count);

    unsigned char pad_338[0x4];
    signed char byte_33c;
    unsigned char pad_33d[0x3];
    float *params_340;
    unsigned char pad_344[0x4];
    TenshiUpdateFighterView *owner_348;
    TenshiObjectUpdateView *related_34c;
    unsigned char pad_350[0x14];
    short word_364;
    short word_366;
    short word_368;
    unsigned char pad_36a[0x2];
    short word_36c;
    unsigned char pad_36e[0x2];
    float field_370;
    float field_374;
    float field_378;
    float field_37c;
};

#define TENSHI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

TENSHI_UPD_CHECK(TenshiAuxView, field_e8, 0x0e8);
TENSHI_UPD_CHECK(TenshiAuxView, field_ec, 0x0ec);

TENSHI_UPD_CHECK(TenshiUpdateFighterView, x_ec, 0x0ec);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, y_f0, 0x0f0);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, facing_104, 0x104);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, action_id_13c, 0x13c);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, sequence_index_13e, 0x13e);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, frame_index_140, 0x140);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_174, 0x174);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_186, 0x186);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, byte_55a, 0x55a);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, slots_55c, 0x55c);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, byte_604, 0x604);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, byte_606, 0x606);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, factory_658, 0x658);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_730, 0x730);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_732, 0x732);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_738, 0x738);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, field_74c, 0x74c);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, byte_751, 0x751);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, terrain_y_7a4, 0x7a4);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, pillar_x_7c4, 0x7c4);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, pillar_y_7f4, 0x7f4);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, field_824, 0x824);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, field_828, 0x828);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, byte_82c, 0x82c);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_82e, 0x82e);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_830, 0x830);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, field_834, 0x834);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, field_838, 0x838);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, word_840, 0x840);

typedef char Check_TenshiLifetimeBase_size[sizeof(TenshiLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_TenshiAttackBase_size[sizeof(TenshiAttackBase) == 0x330 ? 1 : -1];

TENSHI_UPD_CHECK(TenshiObjectUpdateView, motion_004, 0x004);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, x_ec, 0x0ec);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, velocity_y_f8, 0x0f8);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, facing_104, 0x104);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, field_108, 0x108);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, field_10c, 0x10c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, color_b_110, 0x110);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, color_a_113, 0x113);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, scale_x_11c, 0x11c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, rotation_12c, 0x12c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, action_id_13c, 0x13c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, time_counter_144, 0x144);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, aux_154, 0x154);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, field_16c, 0x16c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, target_170, 0x170);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, field_180, 0x180);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, byte_184, 0x184);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, lifetime_330, 0x330);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, byte_33c, 0x33c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, params_340, 0x340);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, owner_348, 0x348);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, related_34c, 0x34c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, word_364, 0x364);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, word_368, 0x368);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, word_36c, 0x36c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, field_370, 0x370);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, field_37c, 0x37c);

#undef TENSHI_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);

extern float g_update_left, g_update_right, g_update_top;
extern int g_update_weather, g_update_selector;
extern unsigned char g_update_mode;

} // namespace th105

#endif
