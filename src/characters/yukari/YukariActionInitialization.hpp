#pragma once

#include <stddef.h>
namespace th105 {
// Pointer-only views: neither the scratch prefix nor full Character is instantiated.
// Numeric states and original nominal class/TU details remain provisional.
struct YukariEntryScratchView { void reset(); };
class YukariActionEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual int set_action(short);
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
    void advance_secondary_event_effect_cycle();
    void emit_effect(short,float,float,unsigned char,int);
    int spawn_owned_object(int,float,float,unsigned char,int,float *,int);
    void publish_layout_scalar(float);
    void dispatch_event(unsigned);
    void zero_motion();
    unsigned char advance_frame_and_dispatch();
    void dispatch_character_wave_handle(unsigned);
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
    unsigned char unknown_110[0x1c];
    float rotation_z;
    unsigned char unknown_130[0xc];
    short current_action;
    unsigned char unknown_13e[0x2];
    short frame_index;
    short frame_timer;
    unsigned char unknown_144[0x38];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1];
    short hit_stop;
    unsigned char unknown_188[0x4];
    float hit_velocity_x;
    float hit_velocity_y;
    unsigned char unknown_194[0x2ea];
    unsigned char landing_slide;
    unsigned char unknown_47f[0x29];
    short melee_invulnerable_time;
    unsigned char unknown_4aa[0x15b];
    signed char skill_level_1;
    unsigned char unknown_606[0x12a];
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
    unsigned char unknown_751[0x4f];
    short default_center_x;
    short default_center_y;
    short field_7a4;
};

typedef char CheckYukari_x_ec[
    offsetof(YukariActionEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckYukari_y_f0[
    offsetof(YukariActionEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckYukari_velocity_x_f4[
    offsetof(YukariActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckYukari_velocity_y_f8[
    offsetof(YukariActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckYukari_acceleration_y_100[
    offsetof(YukariActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckYukari_facing_104[
    offsetof(YukariActionEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckYukari_field_108[
    offsetof(YukariActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckYukari_field_10c[
    offsetof(YukariActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckYukari_field_12c[
    offsetof(YukariActionEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckYukari_action_id_13c[
    offsetof(YukariActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckYukari_frame_index_140[
    offsetof(YukariActionEntryView, frame_index) == 0x140 ? 1 : -1];
typedef char CheckYukari_frame_timer_142[
    offsetof(YukariActionEntryView, frame_timer) == 0x142 ? 1 : -1];
typedef char CheckYukari_field_17c[
    offsetof(YukariActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckYukari_phase_state_180[
    offsetof(YukariActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckYukari_phase_index_184[
    offsetof(YukariActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckYukari_field_186[
    offsetof(YukariActionEntryView, hit_stop) == 0x186 ? 1 : -1];
typedef char CheckYukari_field_18c[
    offsetof(YukariActionEntryView, hit_velocity_x) == 0x18c ? 1 : -1];
typedef char CheckYukari_field_190[
    offsetof(YukariActionEntryView, hit_velocity_y) == 0x190 ? 1 : -1];
typedef char CheckYukari_field_47e[
    offsetof(YukariActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckYukari_field_4a8[
    offsetof(YukariActionEntryView, melee_invulnerable_time) == 0x4a8 ? 1 : -1];
typedef char CheckYukari_field_605[
    offsetof(YukariActionEntryView, skill_level_1) == 0x605 ? 1 : -1];
typedef char CheckYukari_field_730[
    offsetof(YukariActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckYukari_field_732[
    offsetof(YukariActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckYukari_field_734[
    offsetof(YukariActionEntryView, work_short_2) == 0x734 ? 1 : -1];
typedef char CheckYukari_field_736[
    offsetof(YukariActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckYukari_field_738[
    offsetof(YukariActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckYukari_field_73c[
    offsetof(YukariActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckYukari_field_740[
    offsetof(YukariActionEntryView, work_float_1) == 0x740 ? 1 : -1];
typedef char CheckYukari_field_74c[
    offsetof(YukariActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckYukari_field_750[
    offsetof(YukariActionEntryView, work_flag_0) == 0x750 ? 1 : -1];
typedef char CheckYukari_field_7a0[
    offsetof(YukariActionEntryView, default_center_x) == 0x7a0 ? 1 : -1];
typedef char CheckYukari_field_7a2[
    offsetof(YukariActionEntryView, default_center_y) == 0x7a2 ? 1 : -1];
typedef char CheckYukari_field_7a4[
    offsetof(YukariActionEntryView, field_7a4) == 0x7a4 ? 1 : -1];

}
