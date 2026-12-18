#pragma once

#include "characters/CharacterEx.hpp"

// The Marisa fighter (RTTI .?AVMarisa@@); its own state follows CharacterEx at +0x7A4.
class Marisa : public th105::CharacterEx {
public:
    explicit Marisa(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    short word_7a4;
    short word_7a6;
    short word_7a8;
    unsigned char unknown_7aa[2];
    float value_7ac;
    float value_7b0;
};

typedef char MarisaAllocationSize[sizeof(Marisa) == 0x7b4 ? 1 : -1];
