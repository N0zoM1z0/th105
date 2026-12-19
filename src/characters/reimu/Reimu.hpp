#pragma once

#include "characters/CharacterEx.hpp"

namespace th105 {
class ReimuRandomReceiverView;
}

// The Reimu fighter (RTTI .?AVReimu@@); its own state follows CharacterEx at +0x7A4.
class Reimu : public th105::CharacterEx {
public:
    explicit Reimu(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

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
    unsigned char unknown_7ce[2];
    __forceinline void emit_fighter_effect_byte_direction( int code, float x, float y, unsigned char direction, int trailing);
    th105::ReimuRandomReceiverView * random_receiver_004();
};

typedef char ReimuAllocationSize[sizeof(Reimu) == 0x7d0 ? 1 : -1];
