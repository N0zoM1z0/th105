#pragma once

#include "characters/CharacterEx.hpp"

// The Patchouli fighter (RTTI .?AVPatchouli@@); its own state follows CharacterEx at +0x7A4.
class Patchouli : public th105::CharacterEx {
public:
    explicit Patchouli(const th105::MatchSetup::Side *setup);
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
    short word_7aa;
    short word_7ac;
    short word_7ae;
    short word_7b0;
    unsigned char unknown_7b2[2];
    float value_7b4;
};

typedef char PatchouliAllocationSize[sizeof(Patchouli) == 0x7b8 ? 1 : -1];
