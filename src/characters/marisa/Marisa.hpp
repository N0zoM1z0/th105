#pragma once

#include "characters/CharacterEx.hpp"

// The Marisa fighter (RTTI .?AVMarisa@@); its own state follows CharacterEx at +0x7A4.
class Marisa : public th105::CharacterEx {
public:
    explicit Marisa(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    short word_7a4;
    short word_7a6;
    short word_7a8;
    unsigned char unknown_7aa[2];
    float value_7ac;
    float value_7b0;
    __forceinline void aim_short(short low,short high);
    __forceinline void aimed900(int xoff,double height);
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse,double height,bool ahead);
    __forceinline void decelerate(double step,bool clear);
    __forceinline bool entry(short seq);
    __forceinline void ground_face();
    __forceinline void idle_motion();
    __forceinline th105::Character * peer();
    __forceinline void reset_action_scratch();
    __forceinline void rising_trail();
    __forceinline void shot800_fan(int xoff,double height,int angle_step=-10);
    __forceinline void shot825_burst(bool air,bool phase);
    __forceinline int signed_facing();
    __forceinline void spawn_offset(int object,int xoff,double height,float *p,int count);
    __forceinline void spell_flash(int xoff,double height,int window);
};

typedef char MarisaAllocationSize[sizeof(Marisa) == 0x7b4 ? 1 : -1];
