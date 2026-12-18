#pragma once

#include "characters/CharacterEx.hpp"

// The Remilia fighter (RTTI .?AVRemilia@@); its own state follows CharacterEx at +0x7A4.
class Remilia : public th105::CharacterEx {
public:
    explicit Remilia(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);
};

typedef char RemiliaAllocationSize[sizeof(Remilia) == 0x7a4 ? 1 : -1];
