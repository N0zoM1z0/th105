#ifndef TH105_SUIKA_CONTROL_MODE_HPP
#define TH105_SUIKA_CONTROL_MODE_HPP
#include <stddef.h>
namespace th105 {
// Pointer-only call surfaces. Never instantiate or embed as complete owners.
class SuikaControlSequenceView { public: short *at(unsigned index); };
struct SuikaControlPeerView {
    unsigned char unknown_000[0xec];
    float field_0ec;
    float field_0f0;
    unsigned char unknown_0f4[0x80];
    short field_174;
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
    float field_0ec;
    unsigned char unknown_0f0[0x4];
    float field_0f4;
    unsigned char unknown_0f8[0xc];
    unsigned char field_104;
    unsigned char unknown_105[0xe];
    unsigned char field_113;
    unsigned char unknown_114[0x28];
    short field_13c;
    short field_13e;
    unsigned char unknown_140[0x30];
    SuikaControlPeerView * field_170;
    unsigned char unknown_174[0xc];
    int field_180;
    signed char field_184;
    unsigned char unknown_185[0x3d5];
    signed char field_55a;
    unsigned char unknown_55b[0x159];
    int field_6b4;
    int field_6b8;
    int field_6bc;
    int field_6c0;
    int field_6c4;
    int field_6c8;
    int field_6cc;
    int field_6d0;
    unsigned char unknown_6d4[0x50];
    int field_724;
    int field_728;
    unsigned char unknown_72c[0x38];
    short field_764;
    short field_766;
    short field_768;
    short field_76a;
    short field_76c;
    unsigned char unknown_76e[0x12];
    float field_780;
    float field_784;
    float field_788;
};
typedef char SuikaControlModeView_offset_0ec[offsetof(SuikaControlModeView, field_0ec) == 0xec ? 1 : -1];
typedef char SuikaControlModeView_offset_0f4[offsetof(SuikaControlModeView, field_0f4) == 0xf4 ? 1 : -1];
typedef char SuikaControlModeView_offset_104[offsetof(SuikaControlModeView, field_104) == 0x104 ? 1 : -1];
typedef char SuikaControlModeView_offset_113[offsetof(SuikaControlModeView, field_113) == 0x113 ? 1 : -1];
typedef char SuikaControlModeView_offset_13c[offsetof(SuikaControlModeView, field_13c) == 0x13c ? 1 : -1];
typedef char SuikaControlModeView_offset_13e[offsetof(SuikaControlModeView, field_13e) == 0x13e ? 1 : -1];
typedef char SuikaControlModeView_offset_170[offsetof(SuikaControlModeView, field_170) == 0x170 ? 1 : -1];
typedef char SuikaControlModeView_offset_180[offsetof(SuikaControlModeView, field_180) == 0x180 ? 1 : -1];
typedef char SuikaControlModeView_offset_184[offsetof(SuikaControlModeView, field_184) == 0x184 ? 1 : -1];
typedef char SuikaControlModeView_offset_55a[offsetof(SuikaControlModeView, field_55a) == 0x55a ? 1 : -1];
typedef char SuikaControlModeView_offset_6b4[offsetof(SuikaControlModeView, field_6b4) == 0x6b4 ? 1 : -1];
typedef char SuikaControlModeView_offset_6b8[offsetof(SuikaControlModeView, field_6b8) == 0x6b8 ? 1 : -1];
typedef char SuikaControlModeView_offset_6bc[offsetof(SuikaControlModeView, field_6bc) == 0x6bc ? 1 : -1];
typedef char SuikaControlModeView_offset_6c0[offsetof(SuikaControlModeView, field_6c0) == 0x6c0 ? 1 : -1];
typedef char SuikaControlModeView_offset_6c4[offsetof(SuikaControlModeView, field_6c4) == 0x6c4 ? 1 : -1];
typedef char SuikaControlModeView_offset_6c8[offsetof(SuikaControlModeView, field_6c8) == 0x6c8 ? 1 : -1];
typedef char SuikaControlModeView_offset_6cc[offsetof(SuikaControlModeView, field_6cc) == 0x6cc ? 1 : -1];
typedef char SuikaControlModeView_offset_6d0[offsetof(SuikaControlModeView, field_6d0) == 0x6d0 ? 1 : -1];
typedef char SuikaControlModeView_offset_724[offsetof(SuikaControlModeView, field_724) == 0x724 ? 1 : -1];
typedef char SuikaControlModeView_offset_728[offsetof(SuikaControlModeView, field_728) == 0x728 ? 1 : -1];
typedef char SuikaControlModeView_offset_764[offsetof(SuikaControlModeView, field_764) == 0x764 ? 1 : -1];
typedef char SuikaControlModeView_offset_766[offsetof(SuikaControlModeView, field_766) == 0x766 ? 1 : -1];
typedef char SuikaControlModeView_offset_768[offsetof(SuikaControlModeView, field_768) == 0x768 ? 1 : -1];
typedef char SuikaControlModeView_offset_76a[offsetof(SuikaControlModeView, field_76a) == 0x76a ? 1 : -1];
typedef char SuikaControlModeView_offset_76c[offsetof(SuikaControlModeView, field_76c) == 0x76c ? 1 : -1];
typedef char SuikaControlModeView_offset_780[offsetof(SuikaControlModeView, field_780) == 0x780 ? 1 : -1];
typedef char SuikaControlModeView_offset_784[offsetof(SuikaControlModeView, field_784) == 0x784 ? 1 : -1];
typedef char SuikaControlModeView_offset_788[offsetof(SuikaControlModeView, field_788) == 0x788 ? 1 : -1];
typedef char SuikaControlPeerView_offset_0ec[offsetof(SuikaControlPeerView, field_0ec) == 0xec ? 1 : -1];
typedef char SuikaControlPeerView_offset_0f0[offsetof(SuikaControlPeerView, field_0f0) == 0xf0 ? 1 : -1];
typedef char SuikaControlPeerView_offset_174[offsetof(SuikaControlPeerView, field_174) == 0x174 ? 1 : -1];
int __cdecl selector_random_roll(int limit);
}
#endif
