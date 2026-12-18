#pragma once

#include "characters/CharacterEx.hpp"

// The Yukari fighter (RTTI .?AVYukari@@); its own state follows CharacterEx at +0x7A4.
class Yukari : public th105::CharacterEx {
public:
    explicit Yukari(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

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
    unsigned char unknown_7ca[2];
};

typedef char YukariAllocationSize[sizeof(Yukari) == 0x7cc ? 1 : -1];
