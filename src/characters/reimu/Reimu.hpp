#pragma once

#include "characters/CharacterEx.hpp"
#include <stddef.h>

// The Reimu fighter (RTTI .?AVReimu@@); its own state follows CharacterEx at +0x7A4.
class Reimu : public th105::CharacterEx {
public:
    explicit Reimu(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    enum { CAST_STORY_BOUNDARY_PATTERN = 730, STORY_BOUNDARY_PATTERN = 902 };
    enum OrbSpellAction {
        BEGIN_SEVEN_ORB_SPELL = 619,
        RELEASE_SEVEN_ORB_SPELL = 669,
        SEVEN_ORB_OBJECT = 869
    };
    // Object 902 selects these sequences using the third float of its spawn packet.
    enum BoundarySequence {
        INNER_BOUNDARY = 0,
        OUTER_BOUNDARY = 1,
        CROSSING_SHOT = 2,
        EDGE_FLASH = 3
    };

    enum { KNOCKDOWN_EFFECT = 951 };
    enum KnockdownEffectSequence {
        EFFECT_FOLLOW_TUMBLE = 0,
        EFFECT_WAIT_ON_STAGE = 1,
        EFFECT_FOLLOW_GETUP = 3
    };

    short knockdown_effect_spawned;
    // Corresponding edges are interleaved in the original fighter.
    float inner_boundary_min_x;
    float outer_boundary_min_x;
    float inner_boundary_max_x;
    float outer_boundary_max_x;
    float inner_boundary_max_y;
    float outer_boundary_max_y;
    float inner_boundary_min_y;
    float outer_boundary_min_y;
    short orb_charge_ticks;
    short orb_charges;
    short orb_charge_locked;
    __forceinline void emit_fighter_effect_byte_direction(int code, float x, float y,
                                                          unsigned char direction, int trailing);
};

typedef char ReimuBoundaryOffsets[offsetof(Reimu, knockdown_effect_spawned) == 0x7a4 &&
                                          offsetof(Reimu, inner_boundary_min_x) == 0x7a8 &&
                                          offsetof(Reimu, outer_boundary_min_x) == 0x7ac &&
                                          offsetof(Reimu, inner_boundary_max_x) == 0x7b0 &&
                                          offsetof(Reimu, outer_boundary_max_x) == 0x7b4 &&
                                          offsetof(Reimu, inner_boundary_max_y) == 0x7b8 &&
                                          offsetof(Reimu, outer_boundary_max_y) == 0x7bc &&
                                          offsetof(Reimu, inner_boundary_min_y) == 0x7c0 &&
                                          offsetof(Reimu, outer_boundary_min_y) == 0x7c4
                                      ? 1
                                      : -1];
typedef char ReimuOrbChargeOffsets[offsetof(Reimu, orb_charge_ticks) == 0x7c8 &&
                                           offsetof(Reimu, orb_charges) == 0x7ca &&
                                           offsetof(Reimu, orb_charge_locked) == 0x7cc
                                       ? 1
                                       : -1];
typedef char ReimuAllocationSize[sizeof(Reimu) == 0x7d0 ? 1 : -1];
