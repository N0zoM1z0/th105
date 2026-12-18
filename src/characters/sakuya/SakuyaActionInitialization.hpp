#pragma once

#include <stddef.h>

namespace th105 {

// Partial receiver layout for the Sakuya action initializer.
// Other code owns construction and storage for the full Character.
class SakuyaActionEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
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

    void zero_motion();
    void initialize_common_action_entry();

    unsigned char unknown_004[0xf0];
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x4];
    float acceleration_y;
    unsigned char unknown_104[0x4];
    float center_x;
    float center_y;
    unsigned char unknown_110[0x2c];
    short current_action;
    unsigned char unknown_13e[0x3e];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x2f9];
    unsigned char landing_slide;
    unsigned char unknown_47f[0x2b1];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[0x2];
    float work_float_0;
    float work_float_1;
    unsigned char unknown_744[0x8];
    float work_float_4;
    unsigned char work_flag_0;
};

typedef char CheckSakuya_velocity_x_f4[
    offsetof(SakuyaActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckSakuya_velocity_y_f8[
    offsetof(SakuyaActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckSakuya_acceleration_y_100[
    offsetof(SakuyaActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckSakuya_field_108[
    offsetof(SakuyaActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckSakuya_field_10c[
    offsetof(SakuyaActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckSakuya_action_id_13c[
    offsetof(SakuyaActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckSakuya_field_17c[
    offsetof(SakuyaActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckSakuya_phase_state_180[
    offsetof(SakuyaActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckSakuya_phase_index_184[
    offsetof(SakuyaActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckSakuya_field_47e[
    offsetof(SakuyaActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckSakuya_field_730[
    offsetof(SakuyaActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckSakuya_field_732[
    offsetof(SakuyaActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckSakuya_field_734[
    offsetof(SakuyaActionEntryView, work_short_2) == 0x734 ? 1 : -1];
typedef char CheckSakuya_field_736[
    offsetof(SakuyaActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckSakuya_field_738[
    offsetof(SakuyaActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckSakuya_field_73c[
    offsetof(SakuyaActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckSakuya_field_740[
    offsetof(SakuyaActionEntryView, work_float_1) == 0x740 ? 1 : -1];
typedef char CheckSakuya_field_74c[
    offsetof(SakuyaActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckSakuya_field_750[
    offsetof(SakuyaActionEntryView, work_flag_0) == 0x750 ? 1 : -1];

} // namespace th105
