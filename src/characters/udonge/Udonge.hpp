#pragma once

#include "characters/CharacterEx.hpp"

// The Udonge fighter (RTTI .?AVUdonge@@); its own state follows CharacterEx at +0x7A4.
class Udonge : public th105::CharacterEx {
public:
    explicit Udonge(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    short word_7a4;
    unsigned short opacity;
    float scale;
    short word_7ac;
    short word_7ae;
    float value_7b0;
    float value_7b4;
    int field_7b8;
};

typedef char UdongeAllocationSize[sizeof(Udonge) == 0x7bc ? 1 : -1];
