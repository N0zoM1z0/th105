#pragma once

#include "characters/CharacterEx.hpp"

// The Udonge fighter (RTTI .?AVUdonge@@); its own state follows CharacterEx at +0x7A4.
class Udonge : public th105::CharacterEx {
public:
    explicit Udonge(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    short unused_reset_word;
    short opacity;
    float opacity_scale;
    short bullet_shroud_ticks;
    short illusion_shot_ticks;
    float cone_half_angle;
    float self_buff_level;
    int self_buff_ticks;
    __forceinline void aim_short(short lo, short hi);
    __forceinline void aim_to_peer();
    __forceinline void beam_pair_disorder_eye(float *params);
    __forceinline void begin_beams_disorder_eye(bool diagonal);
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline bool at_sequence_start(short seq);
    __forceinline void expand_cone();
    __forceinline void face_without_velocity();
    __forceinline void fan_shot_b(int xoff, double height, bool aimed);
    __forceinline void fan_shot_c(int xoff, double height, bool charged, bool air = false);
    __forceinline void idle_motion();
    __forceinline void orbit_mind_starmine(float *params);
    __forceinline void orbit_story_obsessioner(float *params);
    __forceinline bool peer_in_cone();
    __forceinline void spawn_at_peer(int object, float *params);
    __forceinline void spawn_offset(int object, int xoff, double height, float *params, int count,
                                    int layer = 1);
    __forceinline void spell_flash(int xoff, double height, int window);
    int reset_action_visual_state();
};

typedef char UdongeAllocationSize[sizeof(Udonge) == 0x7bc ? 1 : -1];
typedef char UdongeIllusionOffsets[offsetof(Udonge, opacity_scale) == 0x7a8 &&
                                           offsetof(Udonge, bullet_shroud_ticks) == 0x7ac &&
                                           offsetof(Udonge, illusion_shot_ticks) == 0x7ae &&
                                           offsetof(Udonge, cone_half_angle) == 0x7b0
                                       ? 1
                                       : -1];
typedef char UdongeSelfBuffStateLayout[offsetof(Udonge, self_buff_level) == 0x7b4 &&
                                               offsetof(Udonge, self_buff_ticks) == 0x7b8
                                           ? 1
                                           : -1];
