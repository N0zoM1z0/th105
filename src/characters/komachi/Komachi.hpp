#pragma once

#include "characters/CharacterEx.hpp"

// The Komachi fighter (RTTI .?AVKomachi@@); its own state follows CharacterEx at +0x7A4.
class Komachi : public th105::CharacterEx {
public:
    explicit Komachi(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum {
        REQUEST_ORB_BURSTS = 412,
        BURSTABLE_ORB = 826
    };
    enum OrbSequence {
        ORB_DRIFT = 0,
        ORB_BURST = 1,
        ORB_BURST_FLASH = 2
    };

    short unknown_7a4;
    unsigned char unknown_7a6[2];
    int orb_burst_ticks;
    __forceinline void accelerate822();
    __forceinline void aim(float low,float high);
    __forceinline void aim_short();
    __forceinline void burst808();
    __forceinline void check_story_card_damage_expiry();
    __forceinline void charge(int xoff,double height);
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse,double height,bool ahead);
    __forceinline void decelerate(double amount,bool clear);
    __forceinline void emit801(float *p,double xoff,double yoff);
    __forceinline bool entry(short seq);
    __forceinline void face_peer();
    __forceinline void fan801(double spread,double second,float second_speed,double xoff,double yoff,bool charged,float low,float high);
    __forceinline void grab_peer();
    __forceinline void ground800(bool reverse,float low,float high);
    __forceinline void ground811(float mode,float extra);
    __forceinline void ground821(unsigned &control);
    __forceinline void ground825(unsigned &control);
    __forceinline void ground827(unsigned &control);
    __forceinline void high_jump( float vx, float vy, float gravity, bool clamp, bool floor_after);
    __forceinline void idle_motion();
    __forceinline void movement822(unsigned &control,unsigned &alternate,bool clear_first);
    __forceinline void normal301();
    __forceinline void normal_jump(float vx);
    __forceinline th105::Character * owner();
    __forceinline void pair821(float mode);
    __forceinline th105::Character * peer();
    __forceinline void primary825();
    __forceinline void publish822();
    __forceinline void recovery_jump(float vx);
    __forceinline void ring817();
    __forceinline void ring817_at(float *p,int xoff);
    __forceinline void shot811(float mode,float extra);
    __forceinline int signed_facing();
    __forceinline void skill_cost(int wave);
    __forceinline void spawn_offset(int object,int xoff,double height,float *p,int count);
    __forceinline void spawn_ring817(float *p,int xoff);
    __forceinline void spell_flash(int xoff,double height,int outcome);
    __forceinline void spell_ground_particles(int object,int random_range,double bias,double speed,float mode);
    __forceinline void start800(float low,float high,bool early_flag);
    __forceinline void stream800(int limit,double bias,int x,double y,bool reverse,bool narrow);
    __forceinline void stream815(double speed);
    __forceinline bool sweep817(float mode,double speed,int timeout);
    __forceinline void sweep_entry();
    __forceinline unsigned char ufacing();
};

typedef char KomachiOrbBurstOffset[offsetof(Komachi, orb_burst_ticks) == 0x7a8 ? 1 : -1];
typedef char KomachiAllocationSize[sizeof(Komachi) == 0x7ac ? 1 : -1];
