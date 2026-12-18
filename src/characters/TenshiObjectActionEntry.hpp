#ifndef TH105_TENSHI_OBJECT_ACTION_ENTRY_HPP
#define TH105_TENSHI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class TenshiEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct TenshiAuxiliaryView {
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
class TenshiObjectEntryView {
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
    void dispatch_character_wave_handle(unsigned index);
    void *spawn_parented(int action, float x, float y, unsigned char facing,
                         int layer, const unsigned *words, int count);
    void *spawn_unparented(int action, float x, float y, unsigned char facing,
                           int layer, const unsigned *words, int count);

    TenshiEntryMotionView sprite_state;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x8];
    signed char facing;
    unsigned char unknown_105[0xc];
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
    unsigned char unknown_140[0x4];
    int int_144;
    unsigned char unknown_148[0xc];
    TenshiAuxiliaryView *aux_sprite;
    unsigned char unknown_158[0x24];
    unsigned char skill_index;
    unsigned char unknown_17d[0x7];
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1b7];
    unsigned char draw_layer;
    unsigned char unknown_33d[0x3];
    float *spawn_params;
    short word_344;
    unsigned char unknown_346[0x2];
    TenshiObjectEntryView *owner_character;
    TenshiObjectEntryView *parent_object;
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
    unsigned char unknown_388[0x4a0];
    float field_828;
};

typedef char CheckTenshiAux_x_e8[offsetof(TenshiAuxiliaryView, position_x) == 0xe8 ? 1 : -1];
typedef char CheckTenshiAux_scale_x_f8[offsetof(TenshiAuxiliaryView, scale_x) == 0xf8 ? 1 : -1];
typedef char CheckTenshiAux_facing_104[offsetof(TenshiAuxiliaryView, facing) == 0x104 ? 1 : -1];
typedef char CheckTenshiObj_motion_004[offsetof(TenshiObjectEntryView, sprite_state) == 0x004 ? 1 : -1];
typedef char CheckTenshiObj_x_ec[offsetof(TenshiObjectEntryView, position_x) == 0x0ec ? 1 : -1];
typedef char CheckTenshiObj_facing_104[offsetof(TenshiObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckTenshiObj_color_111[offsetof(TenshiObjectEntryView, color_green) == 0x111 ? 1 : -1];
typedef char CheckTenshiObj_scale_x_11c[offsetof(TenshiObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckTenshiObj_action_id_13c[offsetof(TenshiObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckTenshiObj_int_144[offsetof(TenshiObjectEntryView, int_144) == 0x144 ? 1 : -1];
typedef char CheckTenshiObj_aux_154[offsetof(TenshiObjectEntryView, aux_sprite) == 0x154 ? 1 : -1];
typedef char CheckTenshiObj_byte_17c[offsetof(TenshiObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckTenshiObj_layer_33c[offsetof(TenshiObjectEntryView, draw_layer) == 0x33c ? 1 : -1];
typedef char CheckTenshiObj_params_340[offsetof(TenshiObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckTenshiObj_owner_348[offsetof(TenshiObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckTenshiObj_word_364[offsetof(TenshiObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckTenshiObj_field_370[offsetof(TenshiObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckTenshiObj_word_386[offsetof(TenshiObjectEntryView, work_short_5) == 0x386 ? 1 : -1];
typedef char CheckTenshiObj_field_828[offsetof(TenshiObjectEntryView, field_828) == 0x828 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
extern int g_announced_weather;
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

} // namespace th105

#endif
