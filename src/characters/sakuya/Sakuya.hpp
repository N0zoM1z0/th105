#pragma once

#include "characters/CharacterEx.hpp"
#include <stddef.h>

// The Sakuya fighter (RTTI .?AVSakuya@@); its own state follows CharacterEx at +0x7A4.
class Sakuya : public th105::CharacterEx {
public:
    explicit Sakuya(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum TimeStopObjectAction {
        ALTERNATING_STOP_SCREEN_EFFECT = 851,
        CONTINUOUS_STOP_SCREEN_EFFECT = 854,
        TIME_STOP_KNIFE_VOLLEY = 920,
        TIME_STOP_KNIFE_RING = 930
    };

    short continuous_time_stop_ticks;
    short alternating_time_stop_ticks;
    __forceinline void idle_motion();
};

typedef char SakuyaTimeStopOffsets[offsetof(Sakuya, continuous_time_stop_ticks) == 0x7a4 &&
                                           offsetof(Sakuya, alternating_time_stop_ticks) == 0x7a6
                                       ? 1
                                       : -1];
typedef char SakuyaAllocationSize[sizeof(Sakuya) == 0x7a8 ? 1 : -1];
