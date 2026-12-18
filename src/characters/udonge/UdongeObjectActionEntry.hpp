#ifndef TH105_UDONGE_OBJECT_ACTION_ENTRY_HPP
#define TH105_UDONGE_OBJECT_ACTION_ENTRY_HPP
#include <stddef.h>

namespace th105 {
// Pointer-only partial primary call view. Never construct or embed this receiver.
class UdongeObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual int set_sequence_frame(short frame);
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void initialize_action_entry();
    void continue_action_980();
    void dispatch_character_wave_handle(unsigned index);
    void *spawn_parented(int action,float x,float y,unsigned char facing,int layer,const unsigned *words,int count);
    void *spawn_unparented(int action,float x,float y,unsigned char facing,int layer,const unsigned *words,int count);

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
    unsigned char unknown_110[0x3];
    unsigned char color_alpha;
    unsigned char unknown_114[0x8];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char unknown_130[0xc];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x30];
    UdongeObjectEntryView *opponent;
    unsigned char unknown_174[0x8];
    unsigned char skill_index;
    unsigned char unknown_17d[0x7];
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    unsigned char unknown_344[0x4];
    UdongeObjectEntryView *owner_character;
    unsigned char unknown_34c[0x18];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short work_short_5;
};

typedef char CheckUdongeObjectEntryView_x_ec[
    offsetof(UdongeObjectEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckUdongeObjectEntryView_y_f0[
    offsetof(UdongeObjectEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_velocity_x_f4[
    offsetof(UdongeObjectEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_velocity_y_f8[
    offsetof(UdongeObjectEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_acceleration_y_100[
    offsetof(UdongeObjectEntryView, acceleration_y) == 0x100 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_facing_104[
    offsetof(UdongeObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_108[
    offsetof(UdongeObjectEntryView, center_x) == 0x108 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_10c[
    offsetof(UdongeObjectEntryView, center_y) == 0x10c ? 1 : -1];
typedef char CheckUdongeObjectEntryView_alpha_113[
    offsetof(UdongeObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_11c[
    offsetof(UdongeObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_120[
    offsetof(UdongeObjectEntryView, scale_y) == 0x120 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_124[
    offsetof(UdongeObjectEntryView, rotation_x) == 0x124 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_128[
    offsetof(UdongeObjectEntryView, rotation_y) == 0x128 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_12c[
    offsetof(UdongeObjectEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckUdongeObjectEntryView_action_id_13c[
    offsetof(UdongeObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckUdongeObjectEntryView_sequence_id_13e[
    offsetof(UdongeObjectEntryView, sequence_index) == 0x13e ? 1 : -1];
typedef char CheckUdongeObjectEntryView_peer_170[
    offsetof(UdongeObjectEntryView, opponent) == 0x170 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_17c[
    offsetof(UdongeObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckUdongeObjectEntryView_phase_index_184[
    offsetof(UdongeObjectEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_parameters_340[
    offsetof(UdongeObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_owner_348[
    offsetof(UdongeObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_364[
    offsetof(UdongeObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_366[
    offsetof(UdongeObjectEntryView, work_short_1) == 0x366 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_368[
    offsetof(UdongeObjectEntryView, work_short_2) == 0x368 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_36a[
    offsetof(UdongeObjectEntryView, work_short_3) == 0x36a ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_36c[
    offsetof(UdongeObjectEntryView, work_short_4) == 0x36c ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_370[
    offsetof(UdongeObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_374[
    offsetof(UdongeObjectEntryView, work_float_1) == 0x374 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_378[
    offsetof(UdongeObjectEntryView, work_float_2) == 0x378 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_37c[
    offsetof(UdongeObjectEntryView, work_float_3) == 0x37c ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_380[
    offsetof(UdongeObjectEntryView, work_float_4) == 0x380 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_384[
    offsetof(UdongeObjectEntryView, graze_count) == 0x384 ? 1 : -1];
typedef char CheckUdongeObjectEntryView_field_386[
    offsetof(UdongeObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

class UdongeEntryMotionView { public: void set_components(float angle,float magnitude); };
int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y,float x);
}
#endif
