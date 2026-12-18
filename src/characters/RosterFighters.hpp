#pragma once

#include "CharacterEx.hpp"
#include "characters/youmu/YoumuObjectRecords.hpp"

// The current RTTI names the concrete fighters at global scope. Keep their
// complete allocation extents while leaving unobserved tail fields unnamed.
#define TH105_DECLARE_ROSTER_FIGHTER(Name, Extent, Tail)                       \
    class Name : public th105::CharacterEx {                                  \
    public:                                                                   \
        explicit Name(const th105::MatchSetup::Side *setup);                  \
        virtual void update_slot_28();                                         \
        virtual void finalize_action();                                        \
        virtual void initialize_battle_state();                                \
        virtual void dispatch_input();                                         \
        virtual void update_cpu_action_policy();                               \
        virtual void update_control_mode();                                    \
        virtual unsigned char handle_character_event(int event_code);          \
        Tail                                                                   \
    };                                                                        \
    typedef char Name##AllocationSize[sizeof(Name) == Extent ? 1 : -1]

TH105_DECLARE_ROSTER_FIGHTER(Reimu,    0x7d0, unsigned char unknown_7a4[0x2c];);
TH105_DECLARE_ROSTER_FIGHTER(Marisa,   0x7b4, unsigned char unknown_7a4[0x10];);
TH105_DECLARE_ROSTER_FIGHTER(Sakuya,   0x7a8, unsigned char unknown_7a4[4];);
TH105_DECLARE_ROSTER_FIGHTER(Alice,    0x7d8, unsigned char unknown_7a4[0x34];);
TH105_DECLARE_ROSTER_FIGHTER(Patchouli,0x7b8, unsigned char unknown_7a4[0x14];);
TH105_DECLARE_ROSTER_FIGHTER(Youmu,    0x800,
    virtual void update_shared_state();  /* +0x40 history override, 0x00539B70 */
    th105::YoumuObjectRecord record;
    std::deque<th105::YoumuObjectRecord> records;
    unsigned char unknown_7e4[0x1c];);
TH105_DECLARE_ROSTER_FIGHTER(Remilia,  0x7a4, );
TH105_DECLARE_ROSTER_FIGHTER(Yuyuko,   0x7b4, unsigned char unknown_7a4[0x10];);
TH105_DECLARE_ROSTER_FIGHTER(Yukari,   0x7cc,
    unsigned char try_dispatch_mirrored_gate_actions_200_201(
        int window_value, int action_201_override);
    short word_7a4;
    short word_7a6;
    unsigned char byte_7a8;
    unsigned char unknown_7a9[3];
    float bridge_7ac;
    unsigned char unknown_7b0[0xc];
    short word_7bc;
    short word_7be;
    short word_7c0;
    short word_7c2;
    short word_7c4;
    short word_7c6;
    short word_7c8;
    unsigned char unknown_7ca[2];);
TH105_DECLARE_ROSTER_FIGHTER(Suika,    0x7a8, unsigned char unknown_7a4[4];);
TH105_DECLARE_ROSTER_FIGHTER(Udonge,   0x7bc, unsigned char unknown_7a4[0x18];);
TH105_DECLARE_ROSTER_FIGHTER(Komachi,  0x7ac, unsigned char unknown_7a4[8];);
TH105_DECLARE_ROSTER_FIGHTER(Aya,      0x7a4, );
TH105_DECLARE_ROSTER_FIGHTER(Iku,      0x7b8,
    unsigned char unknown_7a4[0xc];
    short word_7b0;
    short word_7b2;
    float float_7b4;);
TH105_DECLARE_ROSTER_FIGHTER(Tenshi,   0x844, unsigned char unknown_7a4[0xa0];);

#undef TH105_DECLARE_ROSTER_FIGHTER

typedef char YoumuRecordOffset[offsetof(Youmu, record) == 0x7a4 ? 1 : -1];
typedef char YoumuDequeOffset[offsetof(Youmu, records) == 0x7d0 ? 1 : -1];
