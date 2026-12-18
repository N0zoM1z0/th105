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
        virtual void update_control_mode();                                    \
        virtual unsigned char handle_character_event(int event_code);          \
        Tail                                                                   \
    };                                                                        \
    typedef char Name##AllocationSize[sizeof(Name) == Extent ? 1 : -1]

TH105_DECLARE_ROSTER_FIGHTER(Reimu, 0x7d0,
    virtual void update_cpu_action_policy();
    short word_7a4;
    unsigned char unknown_7a6[2];
    float x_lower_0;
    float x_lower_1;
    float x_upper_0;
    float x_upper_1;
    float y_upper_0;
    float y_upper_1;
    float y_lower_0;
    float y_lower_1;
    short word_7c8;
    short word_7ca;
    short word_7cc;
    unsigned char unknown_7ce[2];);
TH105_DECLARE_ROSTER_FIGHTER(Marisa, 0x7b4,
    virtual void update_cpu_action_policy();
    short word_7a4;
    short word_7a6;
    short word_7a8;
    unsigned char unknown_7aa[2];
    float value_7ac;
    float value_7b0;);
TH105_DECLARE_ROSTER_FIGHTER(Sakuya, 0x7a8,
    short word_7a4;
    short word_7a6;);
TH105_DECLARE_ROSTER_FIGHTER(Alice, 0x7d8,
    virtual void update_cpu_action_policy();
    short doll_counters[4];
    short word_7ac;
    unsigned char unknown_7ae[2];
    float doll_x[4];
    float doll_y[4];
    unsigned char byte_7d0;
    unsigned char doll_flags[4];
    unsigned char unknown_7d5[3];);
TH105_DECLARE_ROSTER_FIGHTER(Patchouli, 0x7b8,
    short word_7a4;
    short word_7a6;
    short word_7a8;
    short word_7aa;
    short word_7ac;
    short word_7ae;
    short word_7b0;
    unsigned char unknown_7b2[2];
    float value_7b4;);
TH105_DECLARE_ROSTER_FIGHTER(Youmu,    0x800,
    virtual void update_shared_state();  /* +0x40 history override, 0x00539B70 */
    th105::YoumuObjectRecord record;
    std::deque<th105::YoumuObjectRecord> records;
    unsigned char flag_7e4;
    unsigned char byte_7e5;
    short word_7e6;
    short word_7e8;
    short word_7ea;
    short word_7ec;
    unsigned char unknown_7ee[2];
    float field_7f0;
    float field_7f4;
    float field_7f8;
    unsigned char byte_7fc;
    unsigned char unknown_7fd[3];);
TH105_DECLARE_ROSTER_FIGHTER(Remilia,  0x7a4, );
TH105_DECLARE_ROSTER_FIGHTER(Yuyuko, 0x7b4,
    int field_7a4;
    int field_7a8;
    int field_7ac;
    unsigned field_7b0;);
TH105_DECLARE_ROSTER_FIGHTER(Yukari,   0x7cc,
    unsigned char try_dispatch_mirrored_gate_actions_200_201(
        int window_value, int action_201_override);
    short word_7a4;
    short word_7a6;
    unsigned char byte_7a8;
    unsigned char byte_7a9;
    unsigned char unknown_7aa[2];
    float portal_x[2];
    float portal_y[2];
    short word_7bc;
    short word_7be;
    short word_7c0;
    short word_7c2;
    short word_7c4;
    short word_7c6;
    short word_7c8;
    unsigned char unknown_7ca[2];);
TH105_DECLARE_ROSTER_FIGHTER(Suika, 0x7a8,
    short word_7a4;
    short word_7a6;);
TH105_DECLARE_ROSTER_FIGHTER(Udonge, 0x7bc,
    short word_7a4;
    unsigned short opacity;
    float scale;
    short word_7ac;
    short word_7ae;
    float value_7b0;
    float value_7b4;
    int field_7b8;);
TH105_DECLARE_ROSTER_FIGHTER(Komachi, 0x7ac,
    short word_7a4;
    unsigned char unknown_7a6[2];
    int field_7a8;);
TH105_DECLARE_ROSTER_FIGHTER(Aya,      0x7a4,
    virtual void update_cpu_action_policy(); );
TH105_DECLARE_ROSTER_FIGHTER(Iku, 0x7b8,
    int field_7a4;
    int field_7a8;
    int field_7ac;
    short word_7b0;
    short word_7b2;
    float float_7b4;);
TH105_DECLARE_ROSTER_FIGHTER(Tenshi, 0x844,
    float terrain_y[8];
    float pillar_x[12];
    float pillar_y[12];
    float value_824;
    float field_828;
    unsigned char byte_82c;
    unsigned char unknown_82d;
    short word_82e;
    short word_830;
    unsigned char unknown_832[2];
    int field_834;
    int field_838;
    int field_83c;
    short word_840;
    unsigned char unknown_842[2];);

#undef TH105_DECLARE_ROSTER_FIGHTER

typedef char YoumuRecordOffset[offsetof(Youmu, record) == 0x7a4 ? 1 : -1];
typedef char YoumuDequeOffset[offsetof(Youmu, records) == 0x7d0 ? 1 : -1];
