#ifndef TH105_SAKUYA_OBJECT_ACTION_ENTRY_HPP
#define TH105_SAKUYA_OBJECT_ACTION_ENTRY_HPP
#include <stddef.h>

namespace th105 {
// Pointer-only primary-vtable view. Never construct or embed this receiver.
// Slot names and complete owner layout remain provisional.
// Local slot0C call view uses a signed-WORD carrier in a four-byte slot.
// The existing shared selector implementation/prototype is not changed.
class SakuyaObjectEntryView {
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
    unsigned char unknown_130[0xc];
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

typedef char CheckSakuyaObject_x_ec[
    offsetof(SakuyaObjectEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckSakuyaObject_y_f0[
    offsetof(SakuyaObjectEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckSakuyaObject_velocity_x_f4[
    offsetof(SakuyaObjectEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckSakuyaObject_velocity_y_f8[
    offsetof(SakuyaObjectEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckSakuyaObject_facing_104[
    offsetof(SakuyaObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckSakuyaObject_alpha_113[
    offsetof(SakuyaObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckSakuyaObject_field_11c[
    offsetof(SakuyaObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckSakuyaObject_field_120[
    offsetof(SakuyaObjectEntryView, scale_y) == 0x120 ? 1 : -1];
typedef char CheckSakuyaObject_field_124[
    offsetof(SakuyaObjectEntryView, rotation_x) == 0x124 ? 1 : -1];
typedef char CheckSakuyaObject_field_128[
    offsetof(SakuyaObjectEntryView, rotation_y) == 0x128 ? 1 : -1];
typedef char CheckSakuyaObject_field_12c[
    offsetof(SakuyaObjectEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckSakuyaObject_action_id_13c[
    offsetof(SakuyaObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckSakuyaObject_sequence_id_13e[
    offsetof(SakuyaObjectEntryView, sequence_index) == 0x13e ? 1 : -1];
typedef char CheckSakuyaObject_field_17c[
    offsetof(SakuyaObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckSakuyaObject_phase_state_180[
    offsetof(SakuyaObjectEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckSakuyaObject_phase_index_184[
    offsetof(SakuyaObjectEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckSakuyaObject_parameters_340[
    offsetof(SakuyaObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckSakuyaObject_field_344[
    offsetof(SakuyaObjectEntryView, field_344) == 0x344 ? 1 : -1];
typedef char CheckSakuyaObject_owner_348[
    offsetof(SakuyaObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckSakuyaObject_field_364[
    offsetof(SakuyaObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckSakuyaObject_field_366[
    offsetof(SakuyaObjectEntryView, work_short_1) == 0x366 ? 1 : -1];
typedef char CheckSakuyaObject_field_368[
    offsetof(SakuyaObjectEntryView, work_short_2) == 0x368 ? 1 : -1];
typedef char CheckSakuyaObject_field_36a[
    offsetof(SakuyaObjectEntryView, work_short_3) == 0x36a ? 1 : -1];
typedef char CheckSakuyaObject_field_36c[
    offsetof(SakuyaObjectEntryView, work_short_4) == 0x36c ? 1 : -1];
typedef char CheckSakuyaObject_field_370[
    offsetof(SakuyaObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckSakuyaObject_field_374[
    offsetof(SakuyaObjectEntryView, work_float_1) == 0x374 ? 1 : -1];
typedef char CheckSakuyaObject_field_378[
    offsetof(SakuyaObjectEntryView, work_float_2) == 0x378 ? 1 : -1];
typedef char CheckSakuyaObject_field_37c[
    offsetof(SakuyaObjectEntryView, work_float_3) == 0x37c ? 1 : -1];
typedef char CheckSakuyaObject_field_380[
    offsetof(SakuyaObjectEntryView, work_float_4) == 0x380 ? 1 : -1];
typedef char CheckSakuyaObject_field_384[
    offsetof(SakuyaObjectEntryView, graze_count) == 0x384 ? 1 : -1];
typedef char CheckSakuyaObject_field_386[
    offsetof(SakuyaObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
}
#endif
