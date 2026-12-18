#ifndef TH105_MARISA_OBJECT_ACTION_ENTRY_HPP
#define TH105_MARISA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

struct MarisaEntryMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
};

struct MarisaAuxiliaryView {
    unsigned char pad_000[0xe8];
    float position_x;
    float position_y;
    unsigned char pad_0f0[0x8];
    float scale_x;
    float scale_y;
    unsigned char pad_100[0x4];
    unsigned char facing;
};

struct MarisaOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x7c];
    MarisaOwnerView *opponent;
    unsigned char pad_174[0x638];
    float field_7ac;

    int spawn_owned(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
};

// Pointer-only primary call view. Never construct or embed this receiver.
class MarisaObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual int select_frame(short frame);
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void initialize_action_entry();

    void continue_action_980();
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);
    void replace_auxiliary(short resource);
    void *spawn_parented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);

    MarisaEntryMotionView sprite_state;
    unsigned char pad_005[0xe7];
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
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char pad_130[0x4];
    unsigned char screen_space;
    unsigned char pad_135[0x7];
    short current_action;
    short sequence_index;
    short frame_index;
    unsigned char pad_142[0x2];
    int sequence_time;
    unsigned char pad_148[0xc];
    MarisaAuxiliaryView *aux_sprite;
    unsigned char pad_158[0x18];
    MarisaOwnerView *opponent;
    unsigned char pad_174[0x8];
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char pad_185[0x1bb];
    float *spawn_params;
    short word_344;
    unsigned char pad_346[0x2];
    MarisaOwnerView *owner_character;
    MarisaObjectEntryView *parent_object;
    unsigned char pad_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char pad_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short work_short_5;
};

typedef char CheckMarisaAux_facing_104[offsetof(MarisaAuxiliaryView, facing) == 0x104 ? 1 : -1];
typedef char CheckMarisaOwner_target_170[offsetof(MarisaOwnerView, opponent) == 0x170 ? 1 : -1];
typedef char CheckMarisaOwner_field_7ac[offsetof(MarisaOwnerView, field_7ac) == 0x7ac ? 1 : -1];
typedef char CheckMarisaEntry_x_ec[offsetof(MarisaObjectEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckMarisaEntry_facing_104[offsetof(MarisaObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckMarisaEntry_color_a_113[offsetof(MarisaObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckMarisaEntry_rotation_12c[offsetof(MarisaObjectEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckMarisaEntry_action_id_13c[offsetof(MarisaObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckMarisaEntry_aux_154[offsetof(MarisaObjectEntryView, aux_sprite) == 0x154 ? 1 : -1];
typedef char CheckMarisaEntry_target_170[offsetof(MarisaObjectEntryView, opponent) == 0x170 ? 1 : -1];
typedef char CheckMarisaEntry_byte_184[offsetof(MarisaObjectEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckMarisaEntry_params_340[offsetof(MarisaObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckMarisaEntry_owner_348[offsetof(MarisaObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckMarisaEntry_word_364[offsetof(MarisaObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckMarisaEntry_field_370[offsetof(MarisaObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckMarisaEntry_word_386[offsetof(MarisaObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
extern int g_battle_difficulty;

} // namespace th105

#endif
