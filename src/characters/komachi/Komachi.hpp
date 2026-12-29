#pragma once

#include "characters/CharacterEx.hpp"

// The Komachi fighter (RTTI .?AVKomachi@@); its own state follows CharacterEx at +0x7A4.
class Komachi : public th105::CharacterEx {
public:
    explicit Komachi(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum { REQUEST_ORB_BURSTS = 412, BURSTABLE_ORB = 826 };
    enum OrbSequence { ORB_DRIFT = 0, ORB_BURST = 1, ORB_BURST_FLASH = 2 };

    short unused_reset_word;
    int orb_burst_ticks;
    __forceinline void accelerate_trial_welcome();
    __forceinline void aim(float low, float high);
    __forceinline void aim_short();
    __forceinline void burst_lazy_fuyuurei_a();
    __forceinline void check_story_card_damage_expiry();
    __forceinline void charge(int xoff, double height);
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void decelerate(double amount, bool clear);
    __forceinline void emit_shot_c(float *params, double xoff, double yoff);
    __forceinline bool at_sequence_start(short seq);
    __forceinline void face_peer();
    __forceinline void fan_shot_c(double spread, double second, float second_speed, double xoff,
                                  double yoff, bool charged, float low, float high);
    __forceinline void grab_peer();
    __forceinline void ground_shot_b(bool reverse, float low, float high);
    __forceinline void ground_reaper_scythe(float variant, float upgraded_variant);
    __forceinline void ground_mugen_no_michi(unsigned &control);
    __forceinline void ground_lazy_fuyuurei_b(unsigned &control);
    __forceinline void ground_lonely_jibakurei_b(unsigned &control);
    __forceinline void high_jump(float vx, float vy, float gravity, bool clamp, bool floor_after);
    __forceinline void idle_motion();
    __forceinline void movement_trial_welcome(unsigned &control, unsigned &alternate,
                                              bool clear_first);
    __forceinline void attack_far_a();
    __forceinline void normal_jump(float vx);
    __forceinline th105::Character *owner();
    __forceinline void pair_mugen_no_michi(float heading);
    __forceinline th105::Character *peer();
    __forceinline void primary_lazy_fuyuurei_b();
    __forceinline void push_peer_away();
    __forceinline void recovery_jump(float vx);
    __forceinline void ring_dakkon_no_gi_a();
    __forceinline void ring_dakkon_no_gi_a_at(float *params, int xoff);
    __forceinline void fire_reaper_scythe(float variant, float upgraded_variant);
    __forceinline int signed_facing();
    __forceinline void skill_cost(int wave);
    __forceinline void spawn_offset(int object, int xoff, double height, float *params, int count);
    __forceinline void spawn_ring_dakkon_no_gi_a(float *params, int xoff);
    __forceinline void spell_flash(int xoff, double height, int outcome);
    __forceinline void spell_ground_particles(int object, int random_range, double bias,
                                              double speed, float variant);
    __forceinline void start_shot_b(float low, float high, bool early_flag);
    __forceinline void stream_shot_b(int limit, double bias, int x, double y, bool reverse,
                                     bool narrow);
    __forceinline void stream_jibakurei(double speed);
    __forceinline bool sweep_dakkon_no_gi_a(float heading, double speed, int timeout);
    __forceinline void sweep_entry();
    __forceinline unsigned char ufacing();
};

typedef char KomachiOrbBurstOffset[offsetof(Komachi, orb_burst_ticks) == 0x7a8 ? 1 : -1];
typedef char KomachiAllocationSize[sizeof(Komachi) == 0x7ac ? 1 : -1];
