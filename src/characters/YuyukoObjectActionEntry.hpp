#ifndef TH105_YUYUKO_OBJECT_ACTION_ENTRY_HPP
#define TH105_YUYUKO_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class YuyukoEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YuyukoOwnerView {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    unsigned char unknown_0f4[0x514];
    signed char skill_level_4;
};

// Pointer-only partial primary call view. Never construct or embed this receiver.
class YuyukoObjectEntryView {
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
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);
    void *spawn_parented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);

    YuyukoEntryMotionView sprite_state;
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
    unsigned char unknown_140[0x4];
    int int_144;
    unsigned char unknown_148[0x34];
    unsigned char skill_index;
    unsigned char unknown_17d[0x7];
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    short word_344;
    unsigned char unknown_346[0x2];
    YuyukoOwnerView *owner_character;
    YuyukoObjectEntryView *parent_object;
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

typedef char CheckYuyukoOwner_x_ec[offsetof(YuyukoOwnerView, position_x) == 0xec ? 1 : -1];
typedef char CheckYuyukoOwner_byte_608[offsetof(YuyukoOwnerView, skill_level_4) == 0x608 ? 1 : -1];
typedef char CheckYuyukoObj_motion_004[offsetof(YuyukoObjectEntryView, sprite_state) == 0x004 ? 1 : -1];
typedef char CheckYuyukoObj_x_ec[offsetof(YuyukoObjectEntryView, position_x) == 0x0ec ? 1 : -1];
typedef char CheckYuyukoObj_facing_104[offsetof(YuyukoObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckYuyukoObj_field_108[offsetof(YuyukoObjectEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckYuyukoObj_alpha_113[offsetof(YuyukoObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckYuyukoObj_scale_x_11c[offsetof(YuyukoObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckYuyukoObj_action_id_13c[offsetof(YuyukoObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckYuyukoObj_int_144[offsetof(YuyukoObjectEntryView, int_144) == 0x144 ? 1 : -1];
typedef char CheckYuyukoObj_byte_17c[offsetof(YuyukoObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckYuyukoObj_params_340[offsetof(YuyukoObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckYuyukoObj_owner_348[offsetof(YuyukoObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckYuyukoObj_word_364[offsetof(YuyukoObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckYuyukoObj_field_370[offsetof(YuyukoObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckYuyukoObj_word_386[offsetof(YuyukoObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);

} // namespace th105

#endif
