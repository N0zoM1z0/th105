#ifndef TH105_YUKARI_OBJECT_ACTION_ENTRY_HPP
#define TH105_YUKARI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class YukariEntryMotionView {
public:
    void set_components(float angle, float magnitude);
    int random_range(int lower, int upper);

    unsigned char opaque_000[0xe8];
};

struct YukariAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float position_x;
    float position_y;
    unsigned char unknown_0f0[0x8];
    float scale_x;
    float scale_y;
    unsigned char unknown_100[0x4];
    unsigned char facing;
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
// Slot names and complete owner layout remain provisional.
// Local slot0C call view uses a signed-WORD carrier in a four-byte slot.
// The existing shared selector implementation/prototype is not changed.
class YukariObjectEntryView {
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
    float stage_height();
    void *spawn_parented(int action, float x, float y, unsigned char facing,
                         int layer, const unsigned *words, int count);
    void *spawn_unparented(int action, float x, float y, unsigned char facing,
                           int layer, const unsigned *words, int count);

    YukariEntryMotionView sprite_state;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x8];
    signed char facing;
    unsigned char unknown_105[0x3];
    float center_x;
    float center_y;
    unsigned char unknown_110[0x3];
    unsigned char color_alpha;
    unsigned char unknown_114[0x8];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char unknown_130[0x4];
    unsigned char screen_space;
    unsigned char render_to_battle;
    unsigned char unknown_136[0x6];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x14];
    YukariAuxiliaryView *aux_sprite;
    unsigned char unknown_158[0x24];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int int_180;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    short word_344;
    unsigned char unknown_346[0x2];
    YukariObjectEntryView *owner_character;
    unsigned char unknown_34c[0x18];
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
    unsigned char unknown_388[0x281];
    signed char skill_level_5;
};

typedef char CheckYukariAux_x_e8[offsetof(YukariAuxiliaryView, position_x) == 0xe8 ? 1 : -1];
typedef char CheckYukariAux_scale_x_f8[offsetof(YukariAuxiliaryView, scale_x) == 0xf8 ? 1 : -1];
typedef char CheckYukariAux_facing_104[offsetof(YukariAuxiliaryView, facing) == 0x104 ? 1 : -1];
typedef char CheckYukariObj_motion_004[offsetof(YukariObjectEntryView, sprite_state) == 0x004 ? 1 : -1];
typedef char CheckYukariObj_x_ec[offsetof(YukariObjectEntryView, position_x) == 0x0ec ? 1 : -1];
typedef char CheckYukariObj_facing_104[offsetof(YukariObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckYukariObj_field_108[offsetof(YukariObjectEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckYukariObj_alpha_113[offsetof(YukariObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckYukariObj_scale_x_11c[offsetof(YukariObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckYukariObj_byte_134[offsetof(YukariObjectEntryView, screen_space) == 0x134 ? 1 : -1];
typedef char CheckYukariObj_action_id_13c[offsetof(YukariObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckYukariObj_aux_154[offsetof(YukariObjectEntryView, aux_sprite) == 0x154 ? 1 : -1];
typedef char CheckYukariObj_byte_17c[offsetof(YukariObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckYukariObj_params_340[offsetof(YukariObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckYukariObj_owner_348[offsetof(YukariObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckYukariObj_word_364[offsetof(YukariObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckYukariObj_field_370[offsetof(YukariObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckYukariObj_word_386[offsetof(YukariObjectEntryView, work_short_5) == 0x386 ? 1 : -1];
typedef char CheckYukariObj_byte_609[offsetof(YukariObjectEntryView, skill_level_5) == 0x609 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

} // namespace th105

#endif
