#pragma once

#include <stddef.h>
namespace th105 {
// Pointer-only views; never instantiate/embed complete Fighter owners.
struct KomachiEntryScratchView { void reset(); };
class KomachiActionEntryView {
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
    void dispatch_indexed_event_member(unsigned int);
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

typedef char CheckKomachi_velocity_x_f4[
    offsetof(KomachiActionEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckKomachi_velocity_y_f8[
    offsetof(KomachiActionEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckKomachi_acceleration_y_100[
    offsetof(KomachiActionEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckKomachi_field_108[
    offsetof(KomachiActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckKomachi_field_10c[
    offsetof(KomachiActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckKomachi_action_id_13c[
    offsetof(KomachiActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckKomachi_field_17c[
    offsetof(KomachiActionEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckKomachi_phase_state_180[
    offsetof(KomachiActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckKomachi_phase_index_184[
    offsetof(KomachiActionEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckKomachi_field_47e[
    offsetof(KomachiActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char CheckKomachi_field_730[
    offsetof(KomachiActionEntryView, field_730) == 0x730 ? 1 : -1];
typedef char CheckKomachi_field_732[
    offsetof(KomachiActionEntryView, field_732) == 0x732 ? 1 : -1];
typedef char CheckKomachi_field_734[
    offsetof(KomachiActionEntryView, field_734) == 0x734 ? 1 : -1];
typedef char CheckKomachi_field_736[
    offsetof(KomachiActionEntryView, field_736) == 0x736 ? 1 : -1];
typedef char CheckKomachi_field_738[
    offsetof(KomachiActionEntryView, field_738) == 0x738 ? 1 : -1];
typedef char CheckKomachi_field_73c[
    offsetof(KomachiActionEntryView, field_73c) == 0x73c ? 1 : -1];
typedef char CheckKomachi_field_740[
    offsetof(KomachiActionEntryView, field_740) == 0x740 ? 1 : -1];
typedef char CheckKomachi_field_744[
    offsetof(KomachiActionEntryView, field_744) == 0x744 ? 1 : -1];
typedef char CheckKomachi_field_74c[
    offsetof(KomachiActionEntryView, field_74c) == 0x74c ? 1 : -1];
typedef char CheckKomachi_field_750[
    offsetof(KomachiActionEntryView, field_750) == 0x750 ? 1 : -1];

}
