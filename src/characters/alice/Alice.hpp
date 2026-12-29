#pragma once

#include "characters/CharacterEx.hpp"

// The Alice fighter (RTTI .?AVAlice@@); its own state follows CharacterEx at +0x7A4.
class Alice : public th105::CharacterEx {
public:
    explicit Alice(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum OrbitDollAction {
        COMMAND_ONE_ORBIT_DOLL = 565,
        COMMAND_ALL_ORBIT_DOLLS = 566,
        SUMMON_ORBIT_DOLL = 568
    };
    enum PlacedDollAction {
        COMMAND_PLACED_DOLLS = 560,
        FIRE_DOLL_CHAIN = 570,
        FIRE_DOLL_CHAIN_VARIANT = 571,
        SPELL_COMMAND_PLACED_DOLLS = 609
    };
    enum PlacedDollObject {
        DEPLOYABLE_DOLL = 805,
        COMMANDED_DOLL = 825,
        DOLL_CHAIN_PROJECTILE = 827,
        SPELL_COMMANDED_DOLL = 859
    };
    enum { ORBIT_DOLL_COUNT = 0, PLACED_DOLL_COUNT = 1 };

    union {
        short doll_counters[4];
        unsigned int doll_counter_pair; // Defeat clears the first two counters together.
    };
    short doll_orbit_phase;
    float placed_doll_x[4];
    float placed_doll_y[4];
    unsigned char orbit_doll_command_pending;
    unsigned char placed_doll_consumed[4];
    __forceinline void dash_dust(bool reverse);
    __forceinline void idle_motion();
};

typedef char AliceAllocationSize[sizeof(Alice) == 0x7d8 ? 1 : -1];
typedef char AliceDollCounterLayout[offsetof(Alice, doll_counter_pair) == 0x7a4 &&
                                            offsetof(Alice, doll_orbit_phase) == 0x7ac &&
                                            offsetof(Alice, placed_doll_x) == 0x7b0 &&
                                            offsetof(Alice, placed_doll_y) == 0x7c0 &&
                                            offsetof(Alice, orbit_doll_command_pending) == 0x7d0 &&
                                            offsetof(Alice, placed_doll_consumed) == 0x7d1
                                        ? 1
                                        : -1];
