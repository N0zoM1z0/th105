#pragma once

#include "characters/CharacterEx.hpp"

// The Remilia fighter (RTTI .?AVRemilia@@); its own state follows CharacterEx at +0x7A4.
class Remilia : public th105::CharacterEx {
public:
    explicit Remilia(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);
    __forceinline void aim_shot_b(float low, float high);
    __forceinline void aim_unbounded();
    __forceinline void air_shot_b(float low, float high, int x, double y);
    __forceinline void burst_story_vampire_swoop(float *params, int count, double bias);
    __forceinline void burst_story_remilia_stalker(float *params, int count, double bias);
    __forceinline void charge(int xoff, double y);
    __forceinline void contact_interval();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void decelerate(double amount, bool clear);
    __forceinline void diving_sealing_fear(float vx);
    __forceinline bool at_sequence_start(short seq);
    __forceinline void fan_shot_b(int count, int random_range, double bias, double speed, int x,
                                  double y);
    __forceinline void fan_demons_dinner_fork(double offset, bool charged);
    __forceinline void ground_servant_flier(unsigned &control, float speed);
    __forceinline void ground_chain_gang(unsigned &control);
    __forceinline void ground_demons_dinner_fork(unsigned &control, double offset);
    __forceinline void ground_demon_lord_walk_b(float angle);
    __forceinline void ground_face();
    __forceinline void hover(double height);
    __forceinline void idle_motion();
    __forceinline void rearm_hit_periodically();
    __forceinline void normal_jump(float vx, float vy);
    __forceinline void spawn_shot_c(float angle, float speed, int x, double y);
    __forceinline void spawn_vampire_claw(float variant);
    __forceinline void spawn_melee(float variant);
    __forceinline void random_story_vampire_swoop(int range);
    __forceinline void recovery_jump(float vx, float vy);
    __forceinline void ring_demon_lord_walk_a();
    __forceinline void ring_servant_flier(float speed, bool charged);
    __forceinline void ring_story_vampire_swoop(float *params, int count);
    __forceinline void ring_story_remilia_stalker(float *params, int count, double step);
    __forceinline void fire_shot_b(float low, float high, int count, int range, double bias,
                                   double speed, int x, double y, bool air);
    __forceinline void spawn_offset(int object, int xoff, double height, float *params, int count);
    __forceinline void spell_finish();
    __forceinline void spell_flash(int xoff, double height, int outcome);
    __forceinline void start_shot_c(int x, double y, float angle);
    __forceinline void teleport_story_vampire_swoop(float vx, float vy);
};

typedef char RemiliaAllocationSize[sizeof(Remilia) == 0x7a4 ? 1 : -1];
