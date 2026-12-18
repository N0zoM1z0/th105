#ifndef TH105_PATCHOULI_OBJECT_ACTION_ENTRY_HPP
#define TH105_PATCHOULI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class PatchouliEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct PatchouliAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float position_x;
    float position_y;
    unsigned char unknown_0f0[0x8];
    float scale_x;
    float scale_y;
    unsigned char unknown_100[0x4];
    unsigned char facing;
};

struct PatchouliOwnerView {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    unsigned char unknown_0f4[0x518];
    signed char skill_level_8;
};

// Pointer-only partial primary call view. Never construct or embed this receiver.
class PatchouliObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void initialize_action_entry();

    void continue_action_980();
    void replace_auxiliary(short resource);
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);
    float stage_height();
    void *spawn_parented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);

    PatchouliEntryMotionView sprite_state;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x8];
    signed char facing;
    unsigned char unknown_105[0xb];
    unsigned char color_blue;
    unsigned char color_green;
    unsigned char color_red;
    unsigned char color_alpha;
    unsigned char unknown_114[0x8];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char unknown_130[0xc];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x14];
    PatchouliAuxiliaryView *aux_sprite;
    unsigned char unknown_158[0x24];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int int_180;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1b7];
    unsigned char draw_layer;
    unsigned char unknown_33d[0x3];
    float *spawn_params;
    short word_344;
    unsigned char unknown_346[0x2];
    PatchouliOwnerView *owner_character;
    PatchouliObjectEntryView *parent_object;
    unsigned char unknown_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short work_short_5;
};

typedef char CheckPatchouliAux_x_e8[offsetof(PatchouliAuxiliaryView, position_x) == 0xe8 ? 1 : -1];
typedef char CheckPatchouliAux_scale_x_f8[offsetof(PatchouliAuxiliaryView, scale_x) == 0xf8 ? 1 : -1];
typedef char CheckPatchouliAux_facing_104[offsetof(PatchouliAuxiliaryView, facing) == 0x104 ? 1 : -1];
typedef char CheckPatchouliOwner_x_ec[offsetof(PatchouliOwnerView, position_x) == 0xec ? 1 : -1];
typedef char CheckPatchouliOwner_byte_60c[offsetof(PatchouliOwnerView, skill_level_8) == 0x60c ? 1 : -1];
typedef char CheckPatchouliObj_motion_004[offsetof(PatchouliObjectEntryView, sprite_state) == 0x004 ? 1 : -1];
typedef char CheckPatchouliObj_x_ec[offsetof(PatchouliObjectEntryView, position_x) == 0x0ec ? 1 : -1];
typedef char CheckPatchouliObj_facing_104[offsetof(PatchouliObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckPatchouliObj_color_110[offsetof(PatchouliObjectEntryView, color_blue) == 0x110 ? 1 : -1];
typedef char CheckPatchouliObj_scale_x_11c[offsetof(PatchouliObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckPatchouliObj_action_id_13c[offsetof(PatchouliObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckPatchouliObj_aux_154[offsetof(PatchouliObjectEntryView, aux_sprite) == 0x154 ? 1 : -1];
typedef char CheckPatchouliObj_byte_17c[offsetof(PatchouliObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckPatchouliObj_layer_33c[offsetof(PatchouliObjectEntryView, draw_layer) == 0x33c ? 1 : -1];
typedef char CheckPatchouliObj_params_340[offsetof(PatchouliObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckPatchouliObj_owner_348[offsetof(PatchouliObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckPatchouliObj_word_364[offsetof(PatchouliObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckPatchouliObj_field_370[offsetof(PatchouliObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckPatchouliObj_word_386[offsetof(PatchouliObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
extern int g_battle_difficulty;

} // namespace th105

#endif
