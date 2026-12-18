#pragma once

#include "characters/CharacterEx.hpp"

// The Patchouli fighter (RTTI .?AVPatchouli@@); its own state follows CharacterEx at +0x7A4.
class Patchouli : public th105::CharacterEx {
public:
    explicit Patchouli(const th105::MatchSetup::Side *setup);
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
    short word_7aa;
    short word_7ac;
    short word_7ae;
    short word_7b0;
    unsigned char unknown_7b2[2];
    float value_7b4;
    __forceinline void aim(float low,float high);
    __forceinline void air_fan_motion();
    __forceinline void air_fan_tick(int xoff,double height);
    __forceinline void burst800(int xoff,double height);
    __forceinline void charge_effect(int xoff,double height);
    __forceinline void circle801();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse,double height,bool ahead);
    __forceinline bool entry(short seq);
    __forceinline void fan800_emit(int xoff,double height,double spread);
    __forceinline void ground810_emit(float speed,float mode);
    __forceinline void ground_face();
    __forceinline void ground_fan_tick(int xoff,double height);
    __forceinline void idle_motion();
    __forceinline void orbit825(float *p);
    __forceinline void orbit852(float *p,double radius);
    __forceinline void orbit900(float *p,float &angle);
    __forceinline void pair801_emit(int bound,double center,int xoff,double height);
    __forceinline void pair801_tick(int xoff,double height);
    __forceinline void release_flight(int sequence);
    __forceinline void reset_action_scratch();
    __forceinline void ring820_ground(float *p,int xoff);
    __forceinline void ring820_surface(float *p);
    __forceinline void spawn_offset(int object,int xoff,double yoff,float *p,int count);
    __forceinline void spell_flash(int xoff,double height,int outcome);
};

typedef char PatchouliAllocationSize[sizeof(Patchouli) == 0x7b8 ? 1 : -1];
