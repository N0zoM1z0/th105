#pragma once

#include "characters/CharacterEx.hpp"

// The Iku fighter (RTTI .?AVIku@@); its own state follows CharacterEx at +0x7A4.
class Iku : public th105::CharacterEx {
public:
    explicit Iku(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    int field_7a4;
    int field_7a8;
    int field_7ac;
    short word_7b0;
    short word_7b2;
    float float_7b4;
};

typedef char IkuAllocationSize[sizeof(Iku) == 0x7b8 ? 1 : -1];
