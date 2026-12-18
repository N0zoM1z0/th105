#pragma once

#include <stddef.h>
namespace th105 {
// Pointer-only call view; never instantiate/embed a recovered full Fighter.
class YuyukoActionEntryView {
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
    void dispatch_character_wave_handle(unsigned int);
    void initialize_common_action_entry();

    unsigned char unknown_004[0xec];
    float position_y;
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
    short field_730;
    short field_732;
    short field_734;
    short field_736;
    short field_738;
    unsigned char unknown_73a[0x2];
    float field_73c;
    float field_740;
    float field_744;
    unsigned char unknown_748[0x4];
    float field_74c;
    unsigned char field_750;
};

typedef char CheckYuyuko_y_f0[
    offsetof(YuyukoActionEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckYuyuko_velocity_x_f4[
    offsetof(YuyukoActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckYuyuko_velocity_y_f8[
    offsetof(YuyukoActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckYuyuko_acceleration_y_100[
    offsetof(YuyukoActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckYuyuko_field_108[
    offsetof(YuyukoActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckYuyuko_field_10c[
    offsetof(YuyukoActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckYuyuko_action_id_13c[
    offsetof(YuyukoActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckYuyuko_field_17c[
    offsetof(YuyukoActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckYuyuko_phase_state_180[
    offsetof(YuyukoActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckYuyuko_phase_index_184[
    offsetof(YuyukoActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckYuyuko_field_47e[
    offsetof(YuyukoActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckYuyuko_field_730[
    offsetof(YuyukoActionEntryView, field_730) == 0x730 ? 1 : -1];
typedef char CheckYuyuko_field_732[
    offsetof(YuyukoActionEntryView, field_732) == 0x732 ? 1 : -1];
typedef char CheckYuyuko_field_734[
    offsetof(YuyukoActionEntryView, field_734) == 0x734 ? 1 : -1];
typedef char CheckYuyuko_field_736[
    offsetof(YuyukoActionEntryView, field_736) == 0x736 ? 1 : -1];
typedef char CheckYuyuko_field_738[
    offsetof(YuyukoActionEntryView, field_738) == 0x738 ? 1 : -1];
typedef char CheckYuyuko_field_73c[
    offsetof(YuyukoActionEntryView, field_73c) == 0x73c ? 1 : -1];
typedef char CheckYuyuko_field_740[
    offsetof(YuyukoActionEntryView, field_740) == 0x740 ? 1 : -1];
typedef char CheckYuyuko_field_744[
    offsetof(YuyukoActionEntryView, field_744) == 0x744 ? 1 : -1];
typedef char CheckYuyuko_field_74c[
    offsetof(YuyukoActionEntryView, field_74c) == 0x74c ? 1 : -1];
typedef char CheckYuyuko_field_750[
    offsetof(YuyukoActionEntryView, field_750) == 0x750 ? 1 : -1];

}
