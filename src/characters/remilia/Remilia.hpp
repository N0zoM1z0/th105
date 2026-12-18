#pragma once

#include "characters/CharacterEx.hpp"

// The Remilia fighter (RTTI .?AVRemilia@@); its own state follows CharacterEx at +0x7A4.
class Remilia : public th105::CharacterEx {
public:
    explicit Remilia(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);
    __forceinline void aim800(float low, float high);
    __forceinline void aim_unbounded();
    __forceinline void air800(float low, float high, int x, double y);
    __forceinline void burst902(float *p, int count, double bias);
    __forceinline void burst903(float *p, int count, double bias);
    __forceinline void charge(int xoff, double y);
    __forceinline void contact_interval();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void decelerate(double amount, bool clear);
    __forceinline void diving826(float vx);
    __forceinline bool entry(short seq);
    __forceinline void fan800(int count, int random_range, double bias, double speed, int x, double y);
    __forceinline void fan817(double offset, bool charged);
    __forceinline void ground815(unsigned &control, float speed);
    __forceinline void ground816(unsigned &control);
    __forceinline void ground817(unsigned &control, double offset);
    __forceinline void ground821(float angle);
    __forceinline void ground_face();
    __forceinline void hover(double height);
    __forceinline void idle_motion();
    __forceinline void interval_clear();
    __forceinline void normal_jump(float vx, float vy);
    __forceinline void packet801(float angle, float speed, int x, double y);
    __forceinline void packet811(float mode);
    __forceinline void packet848(float mode);
    __forceinline void random902(int range);
    __forceinline void recovery_jump(float vx, float vy);
    __forceinline void reset_action_scratch();
    __forceinline void ring810();
    __forceinline void ring815(float speed, bool charged);
    __forceinline void ring902(float *p, int count);
    __forceinline void ring903(float *p, int count, double step);
    __forceinline void set_velocity_polar(float angle, float speed);
    __forceinline void shot800(float low, float high, int count, int range, double bias, double speed, int x, double y, bool air);
    __forceinline void spawn_offset(int object, int xoff, double height, float *p, int count);
    __forceinline void spell_finish();
    __forceinline void spell_flash(int xoff, double height, int outcome);
    __forceinline void start801(int x, double y, float angle);
    __forceinline void teleport902(float vx, float vy);
};

typedef char RemiliaAllocationSize[sizeof(Remilia) == 0x7a4 ? 1 : -1];
