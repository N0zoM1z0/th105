#pragma once

#include "characters/CharacterEx.hpp"

// The Tenshi fighter (RTTI .?AVTenshi@@); its own state follows CharacterEx at +0x7A4.
class Tenshi : public th105::CharacterEx {
public:
    explicit Tenshi(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum OrbiterAction {
        SUMMON_SKILL_ORBITERS = 525,
        RELEASE_ONE_ORBITER = 526,
        RELEASE_ALL_ORBITERS = 527,
        SKILL_ORBITER = 816
    };
    enum OrbiterReleaseCommand {
        ORBITER_HOLD = 0,
        ORBITER_RELEASE_AIMED = 1,
        ORBITER_RELEASE_GROUP = 2
    };
    enum OrbiterSequence {
        ORBITER_ATTACHED = 0,
        ORBITER_AIMED_SHOT = 1,
        ORBITER_TRAVELING_ORBIT = 2
    };

    enum TerrainSegmentAction {
        BACKDROP_TERRAIN_SEGMENT = 960,
        QUAKE_TERRAIN_SEGMENT = 961,
        FINALE_TERRAIN_SEGMENT = 962
    };

    enum { FINALE_INTRO_EFFECT = 997 };
    enum FinaleIntroState {
        FINALE_INTRO_NOT_SPAWNED = 0,
        FINALE_INTRO_FALLING = 1,
        FINALE_INTRO_LANDED = 2
    };

    float terrain_segment_heights[8];
    float pillar_x[12];
    float pillar_y[12];
    float next_rain_pillar_slot;
    float terrain_backdrop_shift;
    unsigned char terrain_targets_active;
    short orbiter_window_ticks;
    short orbiter_release_command;
    int held_orbiter_count;
    int armor_buff_frames;
    int pillar_rain_tick;
    short finale_intro_state;
    __forceinline void aim(float low, float high);
    __forceinline void burst_hisou_no_ken_b(int offset, float variant);
    __forceinline void spawn_random_heading_ring(float *params, float count, double step, int xoff,
                                                 double yoff, bool surface, int object);
    __forceinline short current_card_id();
    __forceinline void dash_hisou_no_ken_a();
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void smoke_b_pair();
    __forceinline void ground_face();
    __forceinline void idle_motion();
    __forceinline void spawn_vertical_pair();
    __forceinline void recover_air_sequence();
    __forceinline void spawn_object_ring(double height);
    __forceinline void spell_flash(int xoff, double yoff, int outcome);
};

typedef char TenshiAllocationSize[sizeof(Tenshi) == 0x844 ? 1 : -1];
typedef char TenshiTerrainOffsets[offsetof(Tenshi, terrain_segment_heights) == 0x7a4 &&
                                          offsetof(Tenshi, terrain_backdrop_shift) == 0x828 &&
                                          offsetof(Tenshi, terrain_targets_active) == 0x82c
                                      ? 1
                                      : -1];
typedef char TenshiOrbiterOffsets[offsetof(Tenshi, orbiter_window_ticks) == 0x82e &&
                                          offsetof(Tenshi, orbiter_release_command) == 0x830 &&
                                          offsetof(Tenshi, held_orbiter_count) == 0x834
                                      ? 1
                                      : -1];
typedef char TenshiArmorBuffOffset[offsetof(Tenshi, armor_buff_frames) == 0x838 ? 1 : -1];
typedef char TenshiStoryOffsets[offsetof(Tenshi, next_rain_pillar_slot) == 0x824 &&
                                        offsetof(Tenshi, pillar_rain_tick) == 0x83c &&
                                        offsetof(Tenshi, finale_intro_state) == 0x840
                                    ? 1
                                    : -1];
