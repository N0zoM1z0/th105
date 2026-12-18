#ifndef TH105_SUIKA_OBJECT_ACTION_ENTRY_HPP
#define TH105_SUIKA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class SuikaEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

// Pointer-only call view; never construct or embed this receiver.
// Complete owner size/identity remain unknown; local slot0C signed-WORD
// carrier occupies four stack bytes without changing the shared selector.
class SuikaObjectEntryView {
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
    void *spawn_unparented(int action, float x, float y, unsigned char facing,
                           int layer, const unsigned *words, int count);

    SuikaEntryMotionView sprite_state;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x8];
    unsigned char facing;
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
    unsigned char unknown_140[0x3c];
    unsigned char skill_index;
    unsigned char unknown_17d[0x7];
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    short word_344;
    unsigned char unknown_346[0x6];
    SuikaObjectEntryView *parent_object;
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

typedef char CheckSuikaObj_motion_004[offsetof(SuikaObjectEntryView, sprite_state) == 0x004 ? 1 : -1];
typedef char CheckSuikaObj_x_ec[offsetof(SuikaObjectEntryView, position_x) == 0x0ec ? 1 : -1];
typedef char CheckSuikaObj_facing_104[offsetof(SuikaObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckSuikaObj_color_111[offsetof(SuikaObjectEntryView, color_green) == 0x111 ? 1 : -1];
typedef char CheckSuikaObj_scale_x_11c[offsetof(SuikaObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckSuikaObj_action_id_13c[offsetof(SuikaObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckSuikaObj_byte_17c[offsetof(SuikaObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckSuikaObj_params_340[offsetof(SuikaObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckSuikaObj_target_34c[offsetof(SuikaObjectEntryView, parent_object) == 0x34c ? 1 : -1];
typedef char CheckSuikaObj_word_364[offsetof(SuikaObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckSuikaObj_field_370[offsetof(SuikaObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckSuikaObj_word_386[offsetof(SuikaObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

} // namespace th105

#endif
