#pragma once

#include "characters/CharacterEx.hpp"
#include "characters/youmu/YoumuObjectRecords.hpp"

#include <deque>

// The Youmu fighter (RTTI .?AVYoumu@@); its own state follows CharacterEx at +0x7A4.
class Youmu : public th105::CharacterEx {
public:
    explicit Youmu(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    virtual void update_shared_state();  // +0x40 history override, 0x00539B70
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
    unsigned char unknown_7fd[3];
    __forceinline void opening_brake(double amount, bool clear_motion);
    __forceinline bool sequence_entry(short sequence);
};

typedef char YoumuAllocationSize[sizeof(Youmu) == 0x800 ? 1 : -1];

typedef char YoumuRecordOffset[offsetof(Youmu, record) == 0x7a4 ? 1 : -1];
typedef char YoumuDequeOffset[offsetof(Youmu, records) == 0x7d0 ? 1 : -1];
