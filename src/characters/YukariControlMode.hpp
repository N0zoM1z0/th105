#ifndef TH105_YUKARI_CONTROL_MODE_HPP
#define TH105_YUKARI_CONTROL_MODE_HPP

#include <stddef.h>

namespace th105 {

// Pointer-only call surfaces. Never instantiate or embed as complete owners.
class YukariControlSequenceView {
public:
    short *at(unsigned index);
};

struct YukariControlPeerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x80];
    short health_174;
};

class YukariControlModeView {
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
    void face_opponent_and_flip_horizontal_velocity();
    void dispatch_character_wave_handle(unsigned index);
    int spawn_owned_object_via_manager(int id, float x, float y,
        unsigned char direction, int variant, int params, int count);

    unsigned char pad_004[0xe8];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x10];
    signed char facing;
    unsigned char pad_105[0x37];
    short current_action;
    short sequence_index;
    unsigned char pad_140[0x28];
    YukariControlPeerView *owner_fighter;
    unsigned char pad_16c[0x4];
    YukariControlPeerView *opponent;
    short health_174;
    short max_health_176;
    unsigned char pad_178[0x3e2];
    signed char sequence_state_55a;
    unsigned char pad_55b[0x1];
    unsigned char sequence_55c[0x14];
    unsigned char pad_570[0x144];
    int control_6b4;
    int control_6b8;
    int control_6bc;
    int control_6c0;
    int control_6c4;
    int control_6c8;
    int control_6cc;
    int control_6d0;
    unsigned char pad_6d4[0x50];
    int command_724;
    int command_728;
    unsigned char pad_72c[0x38];
    short word_764;
    short word_766;
    short word_768;
    short word_76a;
    short word_76c;
    short word_76e;
    unsigned char pad_770[0x8];
    float field_778;
    float field_77c;
    float field_780;
    float field_784;
    float field_788;
    unsigned char pad_78c[0x32];
    short word_7be;
    short word_7c0;
    short word_7c2;
    short word_7c4;
    short word_7c6;
    short word_7c8;
};

#define YUKARI_CTRL_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YUKARI_CTRL_CHECK(YukariControlPeerView, position_x, 0x0ec);
YUKARI_CTRL_CHECK(YukariControlPeerView, position_y, 0x0f0);
YUKARI_CTRL_CHECK(YukariControlPeerView, health_174, 0x174);

YUKARI_CTRL_CHECK(YukariControlModeView, position_x, 0x0ec);
YUKARI_CTRL_CHECK(YukariControlModeView, position_y, 0x0f0);
YUKARI_CTRL_CHECK(YukariControlModeView, facing, 0x104);
YUKARI_CTRL_CHECK(YukariControlModeView, current_action, 0x13c);
YUKARI_CTRL_CHECK(YukariControlModeView, sequence_index, 0x13e);
YUKARI_CTRL_CHECK(YukariControlModeView, owner_fighter, 0x168);
YUKARI_CTRL_CHECK(YukariControlModeView, opponent, 0x170);
YUKARI_CTRL_CHECK(YukariControlModeView, health_174, 0x174);
YUKARI_CTRL_CHECK(YukariControlModeView, max_health_176, 0x176);
YUKARI_CTRL_CHECK(YukariControlModeView, sequence_state_55a, 0x55a);
YUKARI_CTRL_CHECK(YukariControlModeView, sequence_55c, 0x55c);
YUKARI_CTRL_CHECK(YukariControlModeView, control_6b4, 0x6b4);
YUKARI_CTRL_CHECK(YukariControlModeView, command_724, 0x724);
YUKARI_CTRL_CHECK(YukariControlModeView, word_764, 0x764);
YUKARI_CTRL_CHECK(YukariControlModeView, word_76e, 0x76e);
YUKARI_CTRL_CHECK(YukariControlModeView, field_778, 0x778);
YUKARI_CTRL_CHECK(YukariControlModeView, field_788, 0x788);
YUKARI_CTRL_CHECK(YukariControlModeView, word_7be, 0x7be);
YUKARI_CTRL_CHECK(YukariControlModeView, word_7c8, 0x7c8);

#undef YUKARI_CTRL_CHECK

int __cdecl selector_random_roll(int limit);
extern int g_battle_difficulty;

} // namespace th105

#endif
