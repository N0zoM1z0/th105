#pragma once

#include <stddef.h>
namespace th105 {
// Pointer-only views; never instantiate/embed complete Character owners.
struct AyaEntryScratchView { void reset(); };
class AyaActionEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual int set_action_and_finalize(short);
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
    unsigned char advance_frame_and_dispatch();
    void dispatch_character_wave_handle(unsigned int);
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
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x34];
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
    float work_float_2;
    float work_float_3;
    float work_float_4;
    unsigned char work_flag_0;
};

typedef char CheckAya_velocity_x_f4[
    offsetof(AyaActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckAya_velocity_y_f8[
    offsetof(AyaActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckAya_acceleration_y_100[
    offsetof(AyaActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckAya_field_108[
    offsetof(AyaActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckAya_field_10c[
    offsetof(AyaActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckAya_action_id_13c[
    offsetof(AyaActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckAya_field_13e[
    offsetof(AyaActionEntryView, sequence_index) == 0x13e ? 1 : -1];
typedef char CheckAya_frame_index_140[
    offsetof(AyaActionEntryView, frame_index) == 0x140 ? 1 : -1];
typedef char CheckAya_frame_timer_142[
    offsetof(AyaActionEntryView, frame_timer) == 0x142 ? 1 : -1];
typedef char CheckAya_field_144[
    offsetof(AyaActionEntryView, sequence_time) == 0x144 ? 1 : -1];
typedef char CheckAya_field_17c[
    offsetof(AyaActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckAya_phase_state_180[
    offsetof(AyaActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckAya_phase_index_184[
    offsetof(AyaActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckAya_field_47e[
    offsetof(AyaActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckAya_field_730[
    offsetof(AyaActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char CheckAya_field_732[
    offsetof(AyaActionEntryView, work_short_1) == 0x732 ? 1 : -1];
typedef char CheckAya_field_734[
    offsetof(AyaActionEntryView, work_short_2) == 0x734 ? 1 : -1];
typedef char CheckAya_field_736[
    offsetof(AyaActionEntryView, work_short_3) == 0x736 ? 1 : -1];
typedef char CheckAya_field_738[
    offsetof(AyaActionEntryView, work_short_4) == 0x738 ? 1 : -1];
typedef char CheckAya_field_73c[
    offsetof(AyaActionEntryView, work_float_0) == 0x73c ? 1 : -1];
typedef char CheckAya_field_740[
    offsetof(AyaActionEntryView, work_float_1) == 0x740 ? 1 : -1];
typedef char CheckAya_field_744[
    offsetof(AyaActionEntryView, work_float_2) == 0x744 ? 1 : -1];
typedef char CheckAya_field_748[
    offsetof(AyaActionEntryView, work_float_3) == 0x748 ? 1 : -1];
typedef char CheckAya_field_74c[
    offsetof(AyaActionEntryView, work_float_4) == 0x74c ? 1 : -1];
typedef char CheckAya_field_750[
    offsetof(AyaActionEntryView, work_flag_0) == 0x750 ? 1 : -1];

}
