#pragma once

#include "characters/CharacterEx.hpp"

// The Patchouli fighter (RTTI .?AVPatchouli@@); its own state follows CharacterEx at +0x7A4.
class Patchouli : public th105::CharacterEx {
public:
    explicit Patchouli(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum { ELEMENT_ORB_CARD = 205, CAST_ELEMENT_ORBS = 605, ELEMENT_ORB = 855 };
    enum ElementOrbPhase { ORB_APPEARING = 0, ORB_ARMED = 1, ORB_RECHARGING = 2, ORB_EXPIRING = 3 };

    short element_orb_ticks;
    short story_target_respawn_ticks; // -1 after the target is issued.
    short story_ring_cooldown_ticks;
    short story_lattice_tick;
    short unused_reset_word;
    short story_lattice_ring;
    short linked_shot_redirect_ticks;
    float skill_pushback_speed;
    __forceinline void aim(float low, float high);
    __forceinline void air_fan_motion();
    __forceinline void air_fan_tick(int xoff, double height);
    __forceinline void burst_back_shot_b(int xoff, double height);
    __forceinline void charge_effect(int xoff, double height);
    __forceinline void circle_shot_c();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline bool at_sequence_start(short seq);
    __forceinline void fan_shot_4b_emit(int xoff, double height, double spread);
    __forceinline void ground_summer_red_emit(float speed, float variant);
    __forceinline void ground_face();
    __forceinline void ground_fan_tick(int xoff, double height);
    __forceinline void idle_motion();
    __forceinline void orbit_autumn_edge(float *params);
    __forceinline void orbit_elemental_harvester(float *params, double radius);
    __forceinline void orbit_story_akiba_summer(float *params, float &angle);
    __forceinline void pair_shot_c_emit(int bound, double center, int xoff, double height);
    __forceinline void pair_shot_c_tick(int xoff, double height);
    __forceinline void release_flight(int sequence);
    __forceinline void ring_spring_wind_ground(float *params, int xoff);
    __forceinline void ring_spring_wind_surface(float *params);
    __forceinline void spawn_offset(int object, int xoff, double yoff, float *params, int count);
    __forceinline void spell_flash(int xoff, double height, int outcome);
};

typedef char
    PatchouliStateOffsets[offsetof(Patchouli, element_orb_ticks) == 0x7a4 &&
                                  offsetof(Patchouli, story_target_respawn_ticks) == 0x7a6 &&
                                  offsetof(Patchouli, story_ring_cooldown_ticks) == 0x7a8 &&
                                  offsetof(Patchouli, story_lattice_tick) == 0x7aa &&
                                  offsetof(Patchouli, story_lattice_ring) == 0x7ae &&
                                  offsetof(Patchouli, linked_shot_redirect_ticks) == 0x7b0 &&
                                  offsetof(Patchouli, skill_pushback_speed) == 0x7b4
                              ? 1
                              : -1];
typedef char PatchouliAllocationSize[sizeof(Patchouli) == 0x7b8 ? 1 : -1];
