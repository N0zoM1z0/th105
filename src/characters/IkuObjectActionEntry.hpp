#ifndef TH105_IKU_OBJECT_ACTION_ENTRY_HPP
#define TH105_IKU_OBJECT_ACTION_ENTRY_HPP
#include <stddef.h>

namespace th105 {
// Pointer-only primary-vtable view. Never construct or embed this receiver.
// Slot names and complete owner layout remain provisional.
// Local slot0C call view uses a signed-WORD carrier in a four-byte slot.
// The existing shared selector implementation/prototype is not changed.
class IkuObjectEntryView {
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
    void replace_secondary(int key,float half_width,int subdivisions,int bands,int blend);
    float stage_height();
    void *spawn_parented(int action, float x, float y, unsigned char facing,
                         int layer, const unsigned *words, int count);
    void *spawn_unparented(int action, float x, float y, unsigned char facing,
                           int layer, const unsigned *words, int count);

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x8];
    unsigned char facing;
    unsigned char unknown_105[0xe];
    unsigned char color_alpha;
    unsigned char unknown_114[0x8];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char unknown_130[0x4];
    unsigned char screen_space;
    unsigned char unknown_135[0x7];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x3c];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    short field_344;
    unsigned char unknown_346[0x2];
    unsigned char *owner_character;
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
};

typedef char CheckIkuObjectEntryView_x_ec[
    offsetof(IkuObjectEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckIkuObjectEntryView_y_f0[
    offsetof(IkuObjectEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckIkuObjectEntryView_velocity_x_f4[
    offsetof(IkuObjectEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckIkuObjectEntryView_velocity_y_f8[
    offsetof(IkuObjectEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckIkuObjectEntryView_facing_104[
    offsetof(IkuObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckIkuObjectEntryView_alpha_113[
    offsetof(IkuObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_11c[
    offsetof(IkuObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_120[
    offsetof(IkuObjectEntryView, scale_y) == 0x120 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_124[
    offsetof(IkuObjectEntryView, rotation_x) == 0x124 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_128[
    offsetof(IkuObjectEntryView, rotation_y) == 0x128 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_12c[
    offsetof(IkuObjectEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_134[
    offsetof(IkuObjectEntryView, screen_space) == 0x134 ? 1 : -1];
typedef char CheckIkuObjectEntryView_action_id_13c[
    offsetof(IkuObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckIkuObjectEntryView_sequence_id_13e[
    offsetof(IkuObjectEntryView, sequence_index) == 0x13e ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_17c[
    offsetof(IkuObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckIkuObjectEntryView_phase_state_180[
    offsetof(IkuObjectEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckIkuObjectEntryView_phase_index_184[
    offsetof(IkuObjectEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckIkuObjectEntryView_parameters_340[
    offsetof(IkuObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_344[
    offsetof(IkuObjectEntryView, field_344) == 0x344 ? 1 : -1];
typedef char CheckIkuObjectEntryView_owner_348[
    offsetof(IkuObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_364[
    offsetof(IkuObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_366[
    offsetof(IkuObjectEntryView, work_short_1) == 0x366 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_368[
    offsetof(IkuObjectEntryView, work_short_2) == 0x368 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_36a[
    offsetof(IkuObjectEntryView, work_short_3) == 0x36a ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_36c[
    offsetof(IkuObjectEntryView, work_short_4) == 0x36c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_370[
    offsetof(IkuObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_374[
    offsetof(IkuObjectEntryView, work_float_1) == 0x374 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_378[
    offsetof(IkuObjectEntryView, work_float_2) == 0x378 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_37c[
    offsetof(IkuObjectEntryView, work_float_3) == 0x37c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_380[
    offsetof(IkuObjectEntryView, work_float_4) == 0x380 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_384[
    offsetof(IkuObjectEntryView, graze_count) == 0x384 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_386[
    offsetof(IkuObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

class IkuEntryMotionView {
public:
    void set_components(float angle, float magnitude);
};
int __cdecl selector_random_roll(int limit);
}
#endif
