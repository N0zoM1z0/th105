#pragma once

#include "characters/CharacterEx.hpp"

// The Iku fighter (RTTI .?AVIku@@); its own state follows CharacterEx at +0x7A4.
class Iku : public th105::CharacterEx {
public:
    explicit Iku(const th105::MatchSetup::Side *setup);
    virtual void update_slot_28();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void dispatch_input();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    int field_7a4;
    int field_7a8;
    int field_7ac;
    short word_7b0;
    short word_7b2;
    float float_7b4;
    __forceinline void advance_or_action(short action);
    __forceinline void advance_spell_frame();
    __forceinline void begin_effect();
    __forceinline void begin_spell_effect();
    __forceinline void clamp_x(float upper, float lower);
    __forceinline void clamp_y(float upper, float lower);
    __forceinline void emit_813_aimed(int variant);
    __forceinline void emit_823(bool second, bool wave_first);
    __forceinline void emit_860_triplet(bool reverse_first);
    __forceinline void emit_920_ring(float speed, double offset, float *payload);
    __forceinline void emit_object818(float *payload);
    __forceinline void emit_object818_phase(int count);
    __forceinline void emit_object860_triplet(bool reverse_first);
    __forceinline void emit_six_ring(float speed, bool ahead, float *payload);
    __forceinline void emit_six_ring(float speed, bool ahead);
    __forceinline void emit_upper_object(int object, float *payload);
    __forceinline void finish_effect(int outcome);
    __forceinline void finish_spell_effect(int outcome);
    __forceinline void middle_cost(int floor, int scaled);
    __forceinline void middle_decelerate(double amount);
    __forceinline void middle_fan800(int ahead, double height, double first, int step, int limit);
    __forceinline bool middle_frame(short frame);
    __forceinline void middle_ring(int object, int ahead, float speed, bool on_surface, float *payload);
    __forceinline void middle_ring(int object, int ahead, float speed, bool on_surface);
    __forceinline void middle_scatter801(bool second_sequence);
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
    __forceinline void start_object818_emission(bool second_variant);
    __forceinline void steer(bool fixed_limit);
};

typedef char IkuAllocationSize[sizeof(Iku) == 0x7b8 ? 1 : -1];
