#ifndef TH105_SUIKA_CONTROL_MODE_HPP
#define TH105_SUIKA_CONTROL_MODE_HPP
#include <stddef.h>
namespace th105 {
// Pointer-only call surfaces. Never instantiate or embed as complete owners.
class SuikaControlSequenceView { public: short *at(unsigned index); };
struct SuikaControlPeerView {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    unsigned char unknown_0f4[0x80];
    short health;
};
class SuikaControlModeView {
public:
    virtual void slot_00();
    virtual void slot_04();
    virtual int set_action(short action);
    virtual int set_sequence(int sequence);
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void slot_1c();
    virtual void slot_20();
    virtual void slot_24();
    virtual void slot_28();
    virtual void slot_2c();
    virtual void slot_30();
    virtual void slot_34();
    virtual void slot_38();
    virtual void slot_3c();
    virtual void slot_40();
    virtual void slot_44();
    virtual void slot_48();
    virtual void slot_4c();
    virtual void slot_50();
    virtual void slot_54();
    virtual void update_cpu_action_policy();
    void update_control_mode();
    void zero_velocity_acceleration();
    void face_opponent_and_flip_horizontal_velocity();

    unsigned char unknown_004[0xe8];
    float position_x;
    unsigned char unknown_0f0[0x4];
    float velocity_x;
    unsigned char unknown_0f8[0xc];
    unsigned char facing;
    unsigned char unknown_105[0xe];
    unsigned char color_alpha;
    unsigned char unknown_114[0x28];
    short current_action;
    short sequence_index;
    unsigned char unknown_140[0x30];
    SuikaControlPeerView * opponent;
    unsigned char unknown_174[0xc];
    int collision_result;
    signed char remaining_hits;
    unsigned char unknown_185[0x3d5];
    signed char hand_count;
    unsigned char unknown_55b[0x159];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    int input_ab;
    int input_bc;
    unsigned char unknown_6d4[0x50];
    int primary_command_flags;
    int secondary_command_flags;
    unsigned char unknown_72c[0x38];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char unknown_76e[0x12];
    float policy_x;
    float policy_y;
    float policy_scale;
};
typedef char SuikaControlModeView_offset_0ec[offsetof(SuikaControlModeView, position_x) == 0xec ? 1 : -1];
typedef char SuikaControlModeView_offset_0f4[offsetof(SuikaControlModeView, velocity_x) == 0xf4 ? 1 : -1];
typedef char SuikaControlModeView_offset_104[offsetof(SuikaControlModeView, facing) == 0x104 ? 1 : -1];
typedef char SuikaControlModeView_offset_113[offsetof(SuikaControlModeView, color_alpha) == 0x113 ? 1 : -1];
typedef char SuikaControlModeView_offset_13c[offsetof(SuikaControlModeView, current_action) == 0x13c ? 1 : -1];
typedef char SuikaControlModeView_offset_13e[offsetof(SuikaControlModeView, sequence_index) == 0x13e ? 1 : -1];
typedef char SuikaControlModeView_offset_170[offsetof(SuikaControlModeView, opponent) == 0x170 ? 1 : -1];
typedef char SuikaControlModeView_offset_180[offsetof(SuikaControlModeView, collision_result) == 0x180 ? 1 : -1];
typedef char SuikaControlModeView_offset_184[offsetof(SuikaControlModeView, remaining_hits) == 0x184 ? 1 : -1];
typedef char SuikaControlModeView_offset_55a[offsetof(SuikaControlModeView, hand_count) == 0x55a ? 1 : -1];
typedef char SuikaControlModeView_offset_6b4[offsetof(SuikaControlModeView, input_horizontal) == 0x6b4 ? 1 : -1];
typedef char SuikaControlModeView_offset_6b8[offsetof(SuikaControlModeView, input_vertical) == 0x6b8 ? 1 : -1];
typedef char SuikaControlModeView_offset_6bc[offsetof(SuikaControlModeView, input_a) == 0x6bc ? 1 : -1];
typedef char SuikaControlModeView_offset_6c0[offsetof(SuikaControlModeView, input_b) == 0x6c0 ? 1 : -1];
typedef char SuikaControlModeView_offset_6c4[offsetof(SuikaControlModeView, input_c) == 0x6c4 ? 1 : -1];
typedef char SuikaControlModeView_offset_6c8[offsetof(SuikaControlModeView, input_d) == 0x6c8 ? 1 : -1];
typedef char SuikaControlModeView_offset_6cc[offsetof(SuikaControlModeView, input_ab) == 0x6cc ? 1 : -1];
typedef char SuikaControlModeView_offset_6d0[offsetof(SuikaControlModeView, input_bc) == 0x6d0 ? 1 : -1];
typedef char SuikaControlModeView_offset_724[offsetof(SuikaControlModeView, primary_command_flags) == 0x724 ? 1 : -1];
typedef char SuikaControlModeView_offset_728[offsetof(SuikaControlModeView, secondary_command_flags) == 0x728 ? 1 : -1];
typedef char SuikaControlModeView_offset_764[offsetof(SuikaControlModeView, control_word_0) == 0x764 ? 1 : -1];
typedef char SuikaControlModeView_offset_766[offsetof(SuikaControlModeView, control_word_1) == 0x766 ? 1 : -1];
typedef char SuikaControlModeView_offset_768[offsetof(SuikaControlModeView, control_delay) == 0x768 ? 1 : -1];
typedef char SuikaControlModeView_offset_76a[offsetof(SuikaControlModeView, control_phase) == 0x76a ? 1 : -1];
typedef char SuikaControlModeView_offset_76c[offsetof(SuikaControlModeView, control_step) == 0x76c ? 1 : -1];
typedef char SuikaControlModeView_offset_780[offsetof(SuikaControlModeView, policy_x) == 0x780 ? 1 : -1];
typedef char SuikaControlModeView_offset_784[offsetof(SuikaControlModeView, policy_y) == 0x784 ? 1 : -1];
typedef char SuikaControlModeView_offset_788[offsetof(SuikaControlModeView, policy_scale) == 0x788 ? 1 : -1];
typedef char SuikaControlPeerView_offset_0ec[offsetof(SuikaControlPeerView, position_x) == 0xec ? 1 : -1];
typedef char SuikaControlPeerView_offset_0f0[offsetof(SuikaControlPeerView, position_y) == 0xf0 ? 1 : -1];
typedef char SuikaControlPeerView_offset_174[offsetof(SuikaControlPeerView, health) == 0x174 ? 1 : -1];
int __cdecl selector_random_roll(int limit);
}
#endif
