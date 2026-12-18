#pragma once
#include <stddef.h>

namespace th105 {
class CommonActionEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual int set_action(short);
    void initialize_common_action_entry();
    void zero_motion();
    void advance_secondary_event_effect_cycle();
    void emit_effect(short,float,float,unsigned char,int);
    void publish_layout_scalar(float);
    void dispatch_event(unsigned);
    void dispatch_sequence_window(signed char,int,int);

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
    unsigned char unknown_110[0x1c];
    float rotation_z;
    unsigned char unknown_130[0xc];
    short current_action;
    unsigned char unknown_13e[0x42];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1];
    short hit_stop;
    unsigned char unknown_188[0x4];
    float hit_velocity_x;
    float hit_velocity_y;
    unsigned char unknown_194[0x2ea];
    unsigned char landing_slide;
    unsigned char field_47f;
    unsigned char unknown_480[0xa];
    short pending_time_stop;
    unsigned char unknown_48c[0xce];
    signed char hand_count;
    unsigned char unknown_55b[0xc9];
    // Four card rows share the alternatives in each column.
    signed char skill_card_levels[4][4];
    unsigned char unknown_634[0x80];
    int input_horizontal;
    int input_vertical;
    unsigned char unknown_6bc[0xc];
    unsigned input_d;
    unsigned char unknown_6cc[0x58];
    unsigned char primary_command_flags;
    unsigned char unknown_725[0xb];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    unsigned char unknown_750[0x28];
    float motion_x;
    float motion_y;
    unsigned char unknown_780[0x20];
    short default_center_x;
    short default_center_y;
};

typedef char CheckCommonActionEntryView_x_ec[
    offsetof(CommonActionEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckCommonActionEntryView_y_f0[
    offsetof(CommonActionEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckCommonActionEntryView_velocity_x_f4[
    offsetof(CommonActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckCommonActionEntryView_velocity_y_f8[
    offsetof(CommonActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckCommonActionEntryView_acceleration_y_100[
    offsetof(CommonActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckCommonActionEntryView_facing_104[
    offsetof(CommonActionEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_108[
    offsetof(CommonActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_10c[
    offsetof(CommonActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckCommonActionEntryView_field_12c[
    offsetof(CommonActionEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckCommonActionEntryView_action_id_13c[
    offsetof(CommonActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckCommonActionEntryView_phase_state_180[
    offsetof(CommonActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckCommonActionEntryView_phase_index_184[
    offsetof(CommonActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_186[
    offsetof(CommonActionEntryView, hit_stop) == 0x186 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_18c[
    offsetof(CommonActionEntryView, hit_velocity_x) == 0x18c ? 1 : -1];
typedef char CheckCommonActionEntryView_field_190[
    offsetof(CommonActionEntryView, hit_velocity_y) == 0x190 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_47e[
    offsetof(CommonActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckCommonActionEntryView_field_47f[
    offsetof(CommonActionEntryView, field_47f) == 0x47f ? 1 : -1];
typedef char CheckCommonActionEntryView_field_48a[
    offsetof(CommonActionEntryView, pending_time_stop) == 0x48a ? 1 : -1];
typedef char CheckCommonActionEntryView_field_55a[
    offsetof(CommonActionEntryView, hand_count) == 0x55a ? 1 : -1];
typedef char CheckCommonActionEntryView_skill_levels_624[
    offsetof(CommonActionEntryView, skill_card_levels) == 0x624 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_6b4[
    offsetof(CommonActionEntryView, input_horizontal) == 0x6b4 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_6b8[
    offsetof(CommonActionEntryView, input_vertical) == 0x6b8 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_6c8[
    offsetof(CommonActionEntryView, input_d) == 0x6c8 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_724[
    offsetof(CommonActionEntryView, primary_command_flags) == 0x724 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_730[
    offsetof(CommonActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_732[
    offsetof(CommonActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_734[
    offsetof(CommonActionEntryView, work_short_2) == 0x734 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_736[
    offsetof(CommonActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_738[
    offsetof(CommonActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_73c[
    offsetof(CommonActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckCommonActionEntryView_field_740[
    offsetof(CommonActionEntryView, work_float_1) == 0x740 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_744[
    offsetof(CommonActionEntryView, work_float_2) == 0x744 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_748[
    offsetof(CommonActionEntryView, work_float_3) == 0x748 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_74c[
    offsetof(CommonActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckCommonActionEntryView_field_778[
    offsetof(CommonActionEntryView, motion_x) == 0x778 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_77c[
    offsetof(CommonActionEntryView, motion_y) == 0x77c ? 1 : -1];
typedef char CheckCommonActionEntryView_field_7a0[
    offsetof(CommonActionEntryView, default_center_x) == 0x7a0 ? 1 : -1];
typedef char CheckCommonActionEntryView_field_7a2[
    offsetof(CommonActionEntryView, default_center_y) == 0x7a2 ? 1 : -1];

}
