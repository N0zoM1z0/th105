#ifndef TH105_ALICE_OBJECT_ACTION_ENTRY_HPP
#define TH105_ALICE_OBJECT_ACTION_ENTRY_HPP
#include <stddef.h>

namespace th105 {
// Pointer-only primary call view. Never construct or embed this receiver.
class AliceObjectEntryView {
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
    void continue_action_980();
    void dispatch_character_wave_handle(unsigned handle);
    void *spawn_parented(int action,float x,float y,unsigned char facing,int layer,const unsigned *words,int count);
    void *spawn_unparented(int action,float x,float y,unsigned char facing,int layer,const unsigned *words,int count);

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x8];
    unsigned char facing;
    unsigned char unknown_105[0xe];
    unsigned char color_alpha;
    unsigned char unknown_114[0x8];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char unknown_130[0x5];
    unsigned char render_to_battle;
    unsigned char unknown_136[0x6];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x30];
    AliceObjectEntryView *opponent;
    unsigned char unknown_174[0x8];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    unsigned char unknown_344[0x4];
    AliceObjectEntryView *owner_character;
    AliceObjectEntryView *parent_object;
    unsigned char unknown_350[0x14];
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

typedef char CheckAliceObjectEntryView_x_ec[
    offsetof(AliceObjectEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckAliceObjectEntryView_y_f0[
    offsetof(AliceObjectEntryView, position_y) == 0xf0 ? 1 : -1];
typedef char CheckAliceObjectEntryView_velocity_x_f4[
    offsetof(AliceObjectEntryView, velocity_x) == 0xf4 ? 1 : -1];
typedef char CheckAliceObjectEntryView_velocity_y_f8[
    offsetof(AliceObjectEntryView, velocity_y) == 0xf8 ? 1 : -1];
typedef char CheckAliceObjectEntryView_facing_104[
    offsetof(AliceObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckAliceObjectEntryView_alpha_113[
    offsetof(AliceObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_11c[
    offsetof(AliceObjectEntryView, scale_x) == 0x11c ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_120[
    offsetof(AliceObjectEntryView, scale_y) == 0x120 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_124[
    offsetof(AliceObjectEntryView, rotation_x) == 0x124 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_128[
    offsetof(AliceObjectEntryView, rotation_y) == 0x128 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_12c[
    offsetof(AliceObjectEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_135[
    offsetof(AliceObjectEntryView, render_to_battle) == 0x135 ? 1 : -1];
typedef char CheckAliceObjectEntryView_action_id_13c[
    offsetof(AliceObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckAliceObjectEntryView_sequence_id_13e[
    offsetof(AliceObjectEntryView, sequence_index) == 0x13e ? 1 : -1];
typedef char CheckAliceObjectEntryView_peer_170[
    offsetof(AliceObjectEntryView, opponent) == 0x170 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_17c[
    offsetof(AliceObjectEntryView, skill_index) == 0x17c ? 1 : -1];
typedef char CheckAliceObjectEntryView_phase_state_180[
    offsetof(AliceObjectEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char CheckAliceObjectEntryView_phase_index_184[
    offsetof(AliceObjectEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckAliceObjectEntryView_parameters_340[
    offsetof(AliceObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckAliceObjectEntryView_owner_348[
    offsetof(AliceObjectEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char CheckAliceObjectEntryView_linked_object_34c[
    offsetof(AliceObjectEntryView, parent_object) == 0x34c ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_364[
    offsetof(AliceObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_366[
    offsetof(AliceObjectEntryView, work_short_1) == 0x366 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_368[
    offsetof(AliceObjectEntryView, work_short_2) == 0x368 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_36a[
    offsetof(AliceObjectEntryView, work_short_3) == 0x36a ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_36c[
    offsetof(AliceObjectEntryView, work_short_4) == 0x36c ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_370[
    offsetof(AliceObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_374[
    offsetof(AliceObjectEntryView, work_float_1) == 0x374 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_378[
    offsetof(AliceObjectEntryView, work_float_2) == 0x378 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_37c[
    offsetof(AliceObjectEntryView, work_float_3) == 0x37c ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_380[
    offsetof(AliceObjectEntryView, work_float_4) == 0x380 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_384[
    offsetof(AliceObjectEntryView, graze_count) == 0x384 ? 1 : -1];
typedef char CheckAliceObjectEntryView_field_386[
    offsetof(AliceObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

class AliceEntryMotionView { public: void set_components(float angle,float magnitude); };
int __cdecl selector_random_roll(int limit);
}
#endif
