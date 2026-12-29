#pragma once

#include "characters/CharacterEx.hpp"

// The Suika fighter (RTTI .?AVSuika@@); its own state follows CharacterEx at +0x7A4.
class Suika : public th105::CharacterEx {
public:
    explicit Suika(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum { SPIRIT_DRAIN_GRAB = 604, GIANT_FORM = 605, GIANT_FORM_SHRINK = 14 };

    short spirit_drain_ticks;
    short giant_form_ticks;
    __forceinline void aim_float(float minimum, float maximum);
    __forceinline void aim_short(short low, short high);
    __forceinline void burst_story_carrier();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void decelerate(double step, bool clear);
    __forceinline void ending_fragments_jirei_mitsu();
    __forceinline void ending_smoke_story_carrier();
    __forceinline bool at_sequence_start(short seq);
    __forceinline void giant_ring_story_missing_purple_power_a(float *params, float count,
                                                               double spacing, float speed,
                                                               int xoff);
    __forceinline void giant_ring_story_missing_purple_power_b(int object, float *params,
                                                               float count, double spacing,
                                                               float speed, int xoff);
    __forceinline void grab_impact_effect(int object, int xoff);
    __forceinline void ground_face();
    __forceinline void idle_motion();
    __forceinline void impact_fragments_jirei_mitsu();
    __forceinline void mist_enmu();
    __forceinline void moving_grab_pose(float rotation, double xoff, double height);
    __forceinline void moving_grab_vertical();
    __forceinline void orbit_particle_story_mou_mou_mei_mu();
    __forceinline void pose_grab_peer(float rotation, int xoff, double height);
    __forceinline void release_fragments_jirei_mitsu();
    __forceinline void suiki_a_burst(bool air, bool phase);
    __forceinline void shot_particle_story_mou_mou_mei_mu();
    __forceinline void spawn_offset(int object, int xoff, double height, float *params, int count,
                                    int layer = 1);
    __forceinline void spell_flash(int xoff, double height, int window);
    __forceinline void steer_cloud(double rate);
    __forceinline void sync_grab_peer();
    __forceinline void update_oriented_velocity();
};

typedef char SuikaSpellTimerOffsets[offsetof(Suika, spirit_drain_ticks) == 0x7a4 &&
                                            offsetof(Suika, giant_form_ticks) == 0x7a6
                                        ? 1
                                        : -1];
typedef char SuikaAllocationSize[sizeof(Suika) == 0x7a8 ? 1 : -1];
