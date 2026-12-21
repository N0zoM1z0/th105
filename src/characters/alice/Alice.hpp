#pragma once

#include "characters/CharacterEx.hpp"

// The Alice fighter (RTTI .?AVAlice@@); its own state follows CharacterEx at +0x7A4.
class Alice : public th105::CharacterEx {
public:
    explicit Alice(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum OrbitDollAction {
        COMMAND_ONE_ORBIT_DOLL = 565,
        COMMAND_ALL_ORBIT_DOLLS = 566,
        SUMMON_ORBIT_DOLL = 568
    };
    enum { ORBIT_DOLL_COUNT = 0 };

    union {
        short doll_counters[4];
        unsigned int doll_counter_pair; // Defeat clears the first two counters together.
    };
    short doll_orbit_phase;
    unsigned char unknown_7ae[2];
    float doll_x[4];
    float doll_y[4];
    unsigned char orbit_doll_command_pending;
    unsigned char doll_flags[4];
    unsigned char unknown_7d5[3];
    __forceinline void dash_dust(bool reverse);
    __forceinline void idle_motion();
};

typedef char AliceAllocationSize[sizeof(Alice) == 0x7d8 ? 1 : -1];
typedef char AliceDollCounterLayout[
    offsetof(Alice, doll_counter_pair) == 0x7a4 &&
    offsetof(Alice, doll_orbit_phase) == 0x7ac &&
    offsetof(Alice, orbit_doll_command_pending) == 0x7d0 ? 1 : -1];
