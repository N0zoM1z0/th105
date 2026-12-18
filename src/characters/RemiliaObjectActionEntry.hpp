#ifndef TH105_REMILIA_OBJECT_ACTION_ENTRY_HPP
#define TH105_REMILIA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class RemiliaEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct RemiliaAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float position_x;
    float position_y;
    unsigned char unknown_0f0[0x8];
    float scale_x;
    float scale_y;
    unsigned char unknown_100[0x4];
    signed char facing;
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
// Slot names and complete owner layout remain provisional.
class RemiliaObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void select_sequence(short sequence);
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
    void *spawn_parented(int action, float x, float y, signed char facing,
                         int layer, const unsigned *words, int count);
    void replace_secondary(int key, float half_width, int subdivisions,
                           int bands, int blend);
    void replace_auxiliary(short resource);

    RemiliaEntryMotionView sprite_state;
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
    unsigned char unknown_130[0xc];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x14];
    RemiliaAuxiliaryView *aux_sprite;
    unsigned char unknown_158[0x24];
    unsigned char skill_index;
    unsigned char unknown_17d[0x7];
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    short word_344;
    unsigned char unknown_346[0x1e];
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

typedef char CheckRemiliaAux_x_e8[offsetof(RemiliaAuxiliaryView, position_x) == 0xe8 ? 1 : -1];
typedef char CheckRemiliaAux_scale_x_f8[offsetof(RemiliaAuxiliaryView, scale_x) == 0xf8 ? 1 : -1];
typedef char CheckRemiliaAux_facing_104[offsetof(RemiliaAuxiliaryView, facing) == 0x104 ? 1 : -1];
typedef char CheckRemiliaObj_motion_004[offsetof(RemiliaObjectEntryView, sprite_state) == 0x004 ? 1 : -1];
typedef char CheckRemiliaObj_x_ec[offsetof(RemiliaObjectEntryView, position_x) == 0x0ec ? 1 : -1];
typedef char CheckRemiliaObj_facing_104[offsetof(RemiliaObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckRemiliaObj_field_108[offsetof(RemiliaObjectEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckRemiliaObj_alpha_113[offsetof(RemiliaObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckRemiliaObj_scale_x_11c[offsetof(RemiliaObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckRemiliaObj_action_id_13c[offsetof(RemiliaObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckRemiliaObj_aux_154[offsetof(RemiliaObjectEntryView, aux_sprite) == 0x154 ? 1 : -1];
typedef char CheckRemiliaObj_byte_17c[offsetof(RemiliaObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckRemiliaObj_params_340[offsetof(RemiliaObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckRemiliaObj_word_364[offsetof(RemiliaObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckRemiliaObj_field_370[offsetof(RemiliaObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckRemiliaObj_word_386[offsetof(RemiliaObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

int __cdecl selector_random_roll(int limit);

} // namespace th105

#endif
