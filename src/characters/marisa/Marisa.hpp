#pragma once

#include "characters/CharacterEx.hpp"
#include <stddef.h>

// The Marisa fighter (RTTI .?AVMarisa@@); its own state follows CharacterEx at +0x7A4.
class Marisa : public th105::CharacterEx {
public:
    explicit Marisa(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum OrbitalCommand {
        ORBIT_IDLE = 0,
        PICK_ORBITER_TO_FIRE = 1,
        FIRE_ORBITER_FIRST = 2,
        FIRE_ORBITER_LAST = 7,
        FIRE_ORBITER_BEAMS = 8
    };
    enum { SUMMON_ORBITERS = 615, ORBITER_OBJECT = 865 };

    short orbit_command;
    short orbit_lifetime_ticks;
    short orbit_attack_ticks;
    float orbit_angle;
    float orbit_angular_step;
    __forceinline void aim_short(short low, short high);
    __forceinline void aimed_story_polaris_unique(int xoff, double height);
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void decelerate(double step, bool clear);
    __forceinline bool at_sequence_start(short seq);
    __forceinline void ground_face();
    __forceinline void idle_motion();
    __forceinline th105::Character *peer();
    __forceinline void rising_trail();
    __forceinline void shot_b_fan(int xoff, double height, int angle_step = -10);
    __forceinline void meteonic_debris_burst(bool air, bool phase);
    __forceinline int signed_facing();
    __forceinline void spawn_offset(int object, int xoff, double height, float *params, int count);
    __forceinline void spell_flash(int xoff, double height, int window);
};

typedef char MarisaOrbiterLayout[offsetof(Marisa, orbit_command) == 0x7a4 &&
                                         offsetof(Marisa, orbit_lifetime_ticks) == 0x7a6 &&
                                         offsetof(Marisa, orbit_attack_ticks) == 0x7a8 &&
                                         offsetof(Marisa, orbit_angle) == 0x7ac &&
                                         offsetof(Marisa, orbit_angular_step) == 0x7b0
                                     ? 1
                                     : -1];
typedef char MarisaAllocationSize[sizeof(Marisa) == 0x7b4 ? 1 : -1];
