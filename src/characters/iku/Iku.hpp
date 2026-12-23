#pragma once

#include "characters/CharacterEx.hpp"

// The Iku fighter (RTTI .?AVIku@@); its own state follows CharacterEx at +0x7A4.
class Iku : public th105::CharacterEx {
public:
    explicit Iku(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum {
        MELEE_WARD_CARD = 207,
        CAST_MELEE_WARD = 607,
        MELEE_WARD_AURA = 857,
        STORY_REVEAL = 781,
        STORY_REVEAL_SCREEN_EFFECT = 995
    };
    enum StoryRevealSequence { REVEAL_HOLD = 0, REVEAL_RESTORE_BACKDROP = 1 };

    int story_storm_tick;
    int storm_burst_next_shot; // 1-based while emitting; zero when idle.
    int storm_burst_tick;
    short melee_ward_ticks;
    short story_reveal_tint;
    float story_backdrop_y;
    __forceinline void advance_or_action(short action);
    __forceinline void advance_spell_frame();
    __forceinline void begin_effect();
    __forceinline void begin_spell_effect();
    __forceinline void clamp_x(float upper, float lower);
    __forceinline void clamp_y(float upper, float lower);
    __forceinline void emit_static_homing_bullet_aimed(int variant);
    __forceinline void emit_upper_burst(bool second, bool wave_first);
    __forceinline void emit_ryuuguu_messenger_swarm_triplet(bool reverse_first);
    __forceinline void emit_story_thunder_thornfish_ring(float speed, double offset,
                                                         float *payload);
    __forceinline void emit_ryuujin_lightning(float *payload);
    __forceinline void emit_ryuujin_lightning_phase(int count);
    __forceinline void emit_six_ring(float speed, bool ahead, float *payload);
    __forceinline void emit_six_ring(float speed, bool ahead);
    __forceinline void emit_upper_object(int object, float *payload);
    __forceinline void finish_effect(int outcome);
    __forceinline void finish_spell_effect(int outcome);
    __forceinline void middle_cost(int floor, int scaled);
    __forceinline void middle_decelerate(double amount);
    __forceinline void middle_fan_shot_b(int ahead, double height, double first, int step,
                                         int limit);
    __forceinline bool middle_frame(short frame);
    __forceinline void middle_ring(int object, int ahead, float speed, bool on_surface,
                                   float *payload);
    __forceinline void middle_ring(int object, int ahead, float speed, bool on_surface);
    __forceinline void middle_scatter_shot_c(bool second_sequence);
    __forceinline void opening_brake(double amount, bool clear_motion);
    __forceinline void opening_effect_pair(bool reverse, bool ahead, double height);
    __forceinline void opening_face_and_select_exit(int sequence);
    __forceinline void opening_face_and_select_exit_frame(int sequence);
    __forceinline void opening_periodic_effect(bool reverse);
    __forceinline unsigned random_roll(int limit);
    __forceinline void restore_surface_motion();
    __forceinline signed char reverse_facing();
    __forceinline bool sequence_entry(short sequence);
    __forceinline int signed_facing();
    __forceinline void spawn_middle(int object, int ahead, double height, float *payload);
    __forceinline void start_ryuujin_lightning_emission(bool second_variant);
    __forceinline void steer(bool fixed_limit);
};

typedef char IkuStateOffsets
    [offsetof(Iku, story_storm_tick) == 0x7a4 && offsetof(Iku, storm_burst_next_shot) == 0x7a8 &&
             offsetof(Iku, storm_burst_tick) == 0x7ac && offsetof(Iku, melee_ward_ticks) == 0x7b0 &&
             offsetof(Iku, story_reveal_tint) == 0x7b2 && offsetof(Iku, story_backdrop_y) == 0x7b4
         ? 1
         : -1];
typedef char IkuAllocationSize[sizeof(Iku) == 0x7b8 ? 1 : -1];
