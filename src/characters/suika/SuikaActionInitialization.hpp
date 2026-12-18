#pragma once

#include <stddef.h>
namespace th105 {
// Pointer-only virtual receiver. Never instantiate or embed as a full Character.
// Original nominal layout/TU and numeric-state meanings remain provisional.
class SuikaActionEntryView {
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
    void dispatch_character_wave_handle(unsigned);
    int spawn_owned_object(int,float,float,unsigned char,int,float *,int);
    void initialize_common_action_entry();

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x4];
    float acceleration_y;
    unsigned char facing;
    unsigned char unknown_105[0x3];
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
    unsigned char unknown_744[0x4];
    float work_float_3;
    float work_float_4;
    unsigned char work_flag_0;
};

typedef char CheckSuika_x_ec[
    offsetof(SuikaActionEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckSuika_y_f0[
    offsetof(SuikaActionEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckSuika_velocity_x_f4[
    offsetof(SuikaActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckSuika_velocity_y_f8[
    offsetof(SuikaActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckSuika_acceleration_y_100[
    offsetof(SuikaActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckSuika_facing_104[
    offsetof(SuikaActionEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckSuika_field_108[
    offsetof(SuikaActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckSuika_field_10c[
    offsetof(SuikaActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckSuika_action_id_13c[
    offsetof(SuikaActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckSuika_field_17c[
    offsetof(SuikaActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckSuika_phase_state_180[
    offsetof(SuikaActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckSuika_phase_index_184[
    offsetof(SuikaActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckSuika_field_47e[
    offsetof(SuikaActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckSuika_field_730[
    offsetof(SuikaActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckSuika_field_732[
    offsetof(SuikaActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckSuika_field_734[
    offsetof(SuikaActionEntryView, work_short_2) == 0x734 ? 1 : -1];
typedef char CheckSuika_field_736[
    offsetof(SuikaActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckSuika_field_738[
    offsetof(SuikaActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckSuika_field_73c[
    offsetof(SuikaActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckSuika_field_740[
    offsetof(SuikaActionEntryView, work_float_1) == 0x740 ? 1 : -1];
typedef char CheckSuika_field_748[
    offsetof(SuikaActionEntryView, work_float_3) == 0x748 ? 1 : -1];
typedef char CheckSuika_field_74c[
    offsetof(SuikaActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckSuika_field_750[
    offsetof(SuikaActionEntryView, work_flag_0) == 0x750 ? 1 : -1];

int __cdecl selector_random_roll(int);
}
