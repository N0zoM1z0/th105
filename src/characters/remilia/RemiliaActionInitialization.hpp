#pragma once

#include <stddef.h>
namespace th105 {
// Pointer-only call view; never instantiate/embed a complete Character owner.
class RemiliaActionEntryView {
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
    unsigned char unknown_734[0x2];
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[0x2];
    float work_float_0;
    unsigned char unknown_740[0x4];
    float work_float_2;
    unsigned char unknown_748[0x4];
    float work_float_4;
    unsigned char work_flag_0;
};

typedef char CheckRemilia_velocity_x_f4[
    offsetof(RemiliaActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckRemilia_velocity_y_f8[
    offsetof(RemiliaActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckRemilia_acceleration_y_100[
    offsetof(RemiliaActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckRemilia_field_108[
    offsetof(RemiliaActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckRemilia_field_10c[
    offsetof(RemiliaActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckRemilia_action_id_13c[
    offsetof(RemiliaActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckRemilia_field_17c[
    offsetof(RemiliaActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckRemilia_phase_state_180[
    offsetof(RemiliaActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckRemilia_phase_index_184[
    offsetof(RemiliaActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckRemilia_field_47e[
    offsetof(RemiliaActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckRemilia_field_730[
    offsetof(RemiliaActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckRemilia_field_732[
    offsetof(RemiliaActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckRemilia_field_736[
    offsetof(RemiliaActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckRemilia_field_738[
    offsetof(RemiliaActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckRemilia_field_73c[
    offsetof(RemiliaActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckRemilia_field_744[
    offsetof(RemiliaActionEntryView, work_float_2) == 0x744 ? 1 : -1];
typedef char CheckRemilia_field_74c[
    offsetof(RemiliaActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckRemilia_field_750[
    offsetof(RemiliaActionEntryView, work_flag_0) == 0x750 ? 1 : -1];

}
