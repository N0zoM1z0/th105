#pragma once

#include <stddef.h>
namespace th105 {
// Pointer-only receiver and scratch views; never instantiate/embed full owners.
struct MarisaEntryScratchView { void reset(); };
class MarisaActionEntryView {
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
    void face_opponent_and_flip_horizontal_velocity();
    int has_crossed_stage_surface_while_descending();
    int spawn_owned_object(int,float,float,unsigned char,int,float *,int);
    void dispatch_character_wave_handle(unsigned);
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
    unsigned char unknown_740[0xc];
    float work_float_4;
    unsigned char work_flag_0;
    unsigned char unknown_751[0x53];
    short field_7a4;
    unsigned char unknown_7a6[0x2];
    short field_7a8;
};

typedef char CheckMarisa_x_ec[
    offsetof(MarisaActionEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckMarisa_y_f0[
    offsetof(MarisaActionEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckMarisa_velocity_x_f4[
    offsetof(MarisaActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckMarisa_velocity_y_f8[
    offsetof(MarisaActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckMarisa_acceleration_y_100[
    offsetof(MarisaActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckMarisa_facing_104[
    offsetof(MarisaActionEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckMarisa_field_108[
    offsetof(MarisaActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckMarisa_field_10c[
    offsetof(MarisaActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckMarisa_action_id_13c[
    offsetof(MarisaActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckMarisa_field_17c[
    offsetof(MarisaActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckMarisa_phase_state_180[
    offsetof(MarisaActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckMarisa_phase_index_184[
    offsetof(MarisaActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckMarisa_field_47e[
    offsetof(MarisaActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckMarisa_field_730[
    offsetof(MarisaActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckMarisa_field_732[
    offsetof(MarisaActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckMarisa_field_734[
    offsetof(MarisaActionEntryView, work_short_2) == 0x734 ? 1 : -1];
typedef char CheckMarisa_field_736[
    offsetof(MarisaActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckMarisa_field_738[
    offsetof(MarisaActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckMarisa_field_73c[
    offsetof(MarisaActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckMarisa_field_74c[
    offsetof(MarisaActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckMarisa_field_750[
    offsetof(MarisaActionEntryView, work_flag_0) == 0x750 ? 1 : -1];
typedef char CheckMarisa_field_7a4[
    offsetof(MarisaActionEntryView, field_7a4) == 0x7a4 ? 1 : -1];
typedef char CheckMarisa_field_7a8[
    offsetof(MarisaActionEntryView, field_7a8) == 0x7a8 ? 1 : -1];

}
