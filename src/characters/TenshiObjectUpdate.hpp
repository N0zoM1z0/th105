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
    float position_x;
    float position_y;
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
    TenshiSequenceSlotsView slots_55c;
    unsigned char pad_560[0xa4];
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
    signed char draw_layer;
    unsigned char pad_33d[0x3];
    float *spawn_params;
    unsigned char pad_344[0x4];
    TenshiUpdateFighterView *owner_character;
    TenshiObjectUpdateView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    unsigned char pad_36a[0x2];
    short work_short_4;
    unsigned char pad_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
};

#define TENSHI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

TENSHI_UPD_CHECK(TenshiAuxView, position_x, 0x0e8);
TENSHI_UPD_CHECK(TenshiAuxView, position_y, 0x0ec);

TENSHI_UPD_CHECK(TenshiUpdateFighterView, position_x, 0x0ec);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, position_y, 0x0f0);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, facing, 0x104);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, current_action, 0x13c);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, sequence_index, 0x13e);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, frame_index, 0x140);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, health, 0x174);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, hit_stop, 0x186);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, hand_count, 0x55a);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, slots_55c, 0x55c);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, skill_level_0, 0x604);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, skill_level_2, 0x606);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, factory_658, 0x658);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, work_short_0, 0x730);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, work_short_1, 0x732);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, work_short_4, 0x738);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, work_float_4, 0x74c);
TENSHI_UPD_CHECK(TenshiUpdateFighterView, work_flag_1, 0x751);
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

TENSHI_UPD_CHECK(TenshiObjectUpdateView, sprite_state, 0x004);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, position_x, 0x0ec);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, velocity_y, 0x0f8);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, facing, 0x104);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, center_x, 0x108);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, center_y, 0x10c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, color_blue, 0x110);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, color_alpha, 0x113);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, scale_x, 0x11c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, rotation_z, 0x12c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, current_action, 0x13c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, sequence_time, 0x144);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, aux_sprite, 0x154);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, related_object, 0x16c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, opponent, 0x170);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, collision_result, 0x180);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, remaining_hits, 0x184);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, lifetime_330, 0x330);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, draw_layer, 0x33c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, spawn_params, 0x340);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, owner_character, 0x348);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, parent_object, 0x34c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, work_short_0, 0x364);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, work_short_2, 0x368);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, work_short_4, 0x36c);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, work_float_0, 0x370);
TENSHI_UPD_CHECK(TenshiObjectUpdateView, work_float_3, 0x37c);

#undef TENSHI_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);


extern int g_announced_weather, g_battle_difficulty;
extern unsigned char g_battle_stage;

} // namespace th105

#endif
