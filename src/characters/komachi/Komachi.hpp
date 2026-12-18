#pragma once

#include "characters/CharacterEx.hpp"

// The Komachi fighter (RTTI .?AVKomachi@@); its own state follows CharacterEx at +0x7A4.
class Komachi : public th105::CharacterEx {
public:
    explicit Komachi(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    short word_7a4;
    unsigned char unknown_7a6[2];
    int field_7a8;
};

typedef char KomachiAllocationSize[sizeof(Komachi) == 0x7ac ? 1 : -1];
