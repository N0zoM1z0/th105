#pragma once

#include "characters/CharacterEx.hpp"

// The Yuyuko fighter (RTTI .?AVYuyuko@@); its own state follows CharacterEx at +0x7A4.
class Yuyuko : public th105::CharacterEx {
public:
    explicit Yuyuko(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum StoryAction { ENTER_STORY_HOVER = 730, STORY_HOVER = 731 };
    enum StoryHoverSequence {
        STORY_HOVER_APPEARANCE = 0,
        STORY_HOVER_WINDUP = 1,
        STORY_HOVER_BARRAGE = 2
    };
    enum StoryObjectAction { STORY_SPIRAL_EMITTER = 920, STORY_HOVER_AURA = 922 };

    int spiral_wave_ticks;
    int unread_spiral_countdown;
    int spiral_waves_emitted;
    unsigned unused_reset_value;
    __forceinline void aim_fan();
    __forceinline void arc_sphere_bloom_emit(float limit, double angle_scale, double speed_scale);
    __forceinline void charge_flash(int xoff, double height);
    __forceinline void circle_shot_c(float *packet);
    __forceinline void dash_dust(bool reverse);
    __forceinline void dash_effects(bool reverse, double height, bool ahead);
    __forceinline void decelerate(double amount, bool clear);
    __forceinline void difficulty_story_meikai_mystery_spot(float *packet, bool every_wave);
    __forceinline void difficulty_story_chou_no_hane(float *packet, int period, double turn);
    __forceinline void fade_alpha();
    __forceinline void fan_charge();
    __forceinline void finish_story_state();
    __forceinline void ground_face();
    __forceinline void idle_motion();
    __forceinline void spawn_melee(float variant, int xoff = 0, double height = 0.0);
    __forceinline void orbit_spell(int object, float *packet, bool reverse);
    __forceinline th105::Character *owner();
    __forceinline void pair_ageha_shisou(bool air);
    __forceinline th105::Character *peer();
    __forceinline void petal_sakasa_byoubu(int xoff, double height);
    __forceinline void release_flight(int sequence);
    __forceinline void ring_shikkai_houkou(float variant);
    __forceinline void ring_spell(int object, bool growing);
    __forceinline void fire_koushi_no_rei(float angle);
    __forceinline int signed_facing();
    __forceinline void spawn_offset(int object, int xoff, double yoff, float *packet, int count);
    __forceinline void spell_flash(int xoff, double height, int outcome);
    __forceinline void spread_yuukochou(double base);
    __forceinline void spread_yuukochou_loop(float *packet, double base, int count);
    __forceinline void spread_mishou_no_hikari(int step, double bias, bool ground_first);
};

typedef char YuyukoStoryCounterOffsets[offsetof(Yuyuko, spiral_wave_ticks) == 0x7a4 &&
                                               offsetof(Yuyuko, spiral_waves_emitted) == 0x7ac
                                           ? 1
                                           : -1];
typedef char YuyukoAllocationSize[sizeof(Yuyuko) == 0x7b4 ? 1 : -1];
