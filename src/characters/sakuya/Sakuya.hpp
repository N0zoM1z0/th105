#pragma once

#include "characters/CharacterEx.hpp"

// The Sakuya fighter (RTTI .?AVSakuya@@); its own state follows CharacterEx at +0x7A4.
class Sakuya : public th105::CharacterEx {
public:
    explicit Sakuya(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    short word_7a4;
    short word_7a6;
    __forceinline void idle_motion();
};

typedef char SakuyaAllocationSize[sizeof(Sakuya) == 0x7a8 ? 1 : -1];
