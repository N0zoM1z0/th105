#pragma once

#include <stddef.h>

namespace th105 {
// Pointer-only call view; never instantiate/embed a complete Character owner.
class YoumuFighterActionEntryView {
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
    int spawn_owned_object(int,float,float,unsigned char,int,float *,int);
    void dispatch_event(unsigned int);
    void zero_motion();
    void initialize_common_action_entry();

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0x3];
    float center_x;
    float center_y;
    unsigned char unknown_110[0x2c];
    short current_action;
    unsigned char unknown_13e[0x42];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x2f9];
    unsigned char landing_slide;
    unsigned char unknown_47f[0x18a];
    signed char skill_level_5;
    unsigned char unknown_60a[0x126];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[0x2];
    float work_float_0;
    unsigned char unknown_740[0xc];
    float work_float_4;
    unsigned char work_flag_0;
    unsigned char unknown_751[0x7c];
    unsigned char field_7cd;
    unsigned char unknown_7ce[0x16];
    unsigned char spawned_899_7e4;
};

typedef char CheckYoumu_x_ec[
    offsetof(YoumuFighterActionEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckYoumu_y_f0[
    offsetof(YoumuFighterActionEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckYoumu_velocity_x_f4[
    offsetof(YoumuFighterActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckYoumu_velocity_y_f8[
    offsetof(YoumuFighterActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckYoumu_acceleration_y_100[
    offsetof(YoumuFighterActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckYoumu_facing_104[
    offsetof(YoumuFighterActionEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckYoumu_field_108[
    offsetof(YoumuFighterActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckYoumu_field_10c[
    offsetof(YoumuFighterActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckYoumu_action_id_13c[
    offsetof(YoumuFighterActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckYoumu_phase_state_180[
    offsetof(YoumuFighterActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckYoumu_phase_index_184[
    offsetof(YoumuFighterActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckYoumu_field_47e[
    offsetof(YoumuFighterActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckYoumu_field_609[
    offsetof(YoumuFighterActionEntryView, skill_level_5) == 0x609 ? 1 : -1];
typedef char CheckYoumu_field_730[
    offsetof(YoumuFighterActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckYoumu_field_732[
    offsetof(YoumuFighterActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckYoumu_field_734[
    offsetof(YoumuFighterActionEntryView, work_short_2) == 0x734 ? 1 : -1];
typedef char CheckYoumu_field_736[
    offsetof(YoumuFighterActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckYoumu_field_738[
    offsetof(YoumuFighterActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckYoumu_field_73c[
    offsetof(YoumuFighterActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckYoumu_field_74c[
    offsetof(YoumuFighterActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckYoumu_field_750[
    offsetof(YoumuFighterActionEntryView, work_flag_0) == 0x750 ? 1 : -1];
typedef char CheckYoumu_field_7cd[
    offsetof(YoumuFighterActionEntryView, field_7cd) == 0x7cd ? 1 : -1];
typedef char CheckYoumu_spawned_899_7e4[
    offsetof(YoumuFighterActionEntryView, spawned_899_7e4) == 0x7e4 ? 1 : -1];

}
