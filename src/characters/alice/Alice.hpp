#pragma once

#include "characters/CharacterEx.hpp"

// The Alice fighter (RTTI .?AVAlice@@); its own state follows CharacterEx at +0x7A4.
class Alice : public th105::CharacterEx {
public:
    explicit Alice(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    short doll_counters[4];
    short word_7ac;
    unsigned char unknown_7ae[2];
    float doll_x[4];
    float doll_y[4];
    unsigned char byte_7d0;
    unsigned char doll_flags[4];
    unsigned char unknown_7d5[3];
};

typedef char AliceAllocationSize[sizeof(Alice) == 0x7d8 ? 1 : -1];
