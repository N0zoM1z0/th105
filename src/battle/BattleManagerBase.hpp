#pragma once

#include <list>
#include "battle/effects/BattleEnvironment.hpp"
#include <stddef.h>

namespace th105 {

class Character;
struct MatchSetup;
struct ActorPosition;
struct AttackCandidate;
struct CollisionAabb;
struct CollisionObject;
struct LocalAabb;
struct ShapeWords;
struct WorldAabb;

// The 17-slot base vtable at 0x006C3624 owns the collision lists. Normal,
// Arcade and Story keep the prefix and override different phase slots.
// RTTI places the empty Environment base at +4.
struct CBattleManagerBase : ::Environment {
    CBattleManagerBase();
    virtual ~CBattleManagerBase();
    virtual void prepare_battle_setup(MatchSetup *setup) = 0;
    virtual void slot_08();
    virtual int update_frame() = 0;
    virtual int run_pipeline_and_transition() = 0;
    virtual int run_reset_pipeline() = 0;
    virtual int run_full_pipeline() = 0;
    virtual int run_120_frame_pipeline() = 0;
    virtual int run_180_frame_pipeline() = 0;
    virtual int run_info_phase_pipeline() = 0;
    virtual int constant_one() = 0;
    virtual void on_fighter_defeated(Character *fighter) = 0;
    virtual void advance_round_resolution() = 0;
    virtual void enter_battle_phase(int value) = 0;
    virtual void render_battle();
    virtual void update_presentation();
    virtual void update_battle_input() = 0;

    // 0x0046AE70: bind the two fighters, reset the round and enter phase 0.
    void initialize_fighter_pair();
    // 0x0046AF90: the fighters' and their objects' action updates.
    void run_fighter_action_phase();
    // 0x0046AFA0: the fighters' movement, status and timers.
    void run_fighter_physics_phase();
    // 0x0046AFB0: presentation, HUD and camera at the end of a frame.
    void finish_frame();

    // Collision resolution, run on the manager's lists each frame.
    void reset_collision_extents();
    void accumulate_collision_extents(const CollisionAabb *first, const CollisionAabb *second);
    void accumulate_float_collision_extents(
        WorldAabb *first,
        WorldAabb *second);
    int test_and_accumulate_float_aabb_overlap(
        WorldAabb *first,
        WorldAabb *second);
    void transform_local_aabb_to_world(
        const ActorPosition *actor,
        const LocalAabb *local,
        WorldAabb *world);
    void accumulate_descriptor_extents(
        const struct CollisionAabb *first,
        const struct ShapeWords *descriptor,
        const struct CollisionAabb *second);
    void accumulate_descriptor_pair_extents(
        const struct CollisionAabb *first,
        const struct ShapeWords *first_descriptor,
        const struct CollisionAabb *second,
        const struct ShapeWords *second_descriptor);
    bool try_frame_flag_pair_outcome(
        AttackCandidate *candidate,
        Character *fighter);
    bool try_candidate_flag_outcome(
        AttackCandidate *candidate,
        Character *fighter);
    void emit_effect_at_collision_center(short effect_code, unsigned char direction);
    int test_descriptor_point_inside(
        const struct CollisionAabb *aabb,
        const struct ShapeWords *descriptor,
        int x,
        int y);
    int test_aabb_against_descriptor_shape(
        const struct CollisionAabb *first,
        const struct ShapeWords *descriptor,
        const struct CollisionAabb *second);
    int test_descriptor_shapes_overlap(
        const struct CollisionAabb *first,
        const struct ShapeWords *first_descriptor,
        const struct CollisionAabb *second,
        const struct ShapeWords *second_descriptor);
    int test_group_a_against_primary_box(
        CollisionObject *first,
        CollisionObject *second);
    int test_group_b_against_group_b(
        CollisionObject *source,
        CollisionObject *other);
    int test_group_a_against_group_b(
        CollisionObject *source,
        CollisionObject *other);
    bool try_group_a_vs_group_b_interaction(
        CollisionObject *source,
        CollisionObject *other);
    bool try_group_b_pair_response(
        CollisionObject *source,
        CollisionObject *other);
    void resolve_group_b_object_clash(
        CollisionObject *left,
        CollisionObject *right);
    void reset_hit_exchange_scratch(Character *owner, Character *fighter);
    void apply_terminal_outcome(
        AttackCandidate *candidate,
        Character *fighter);
    bool try_outcome_path_a(AttackCandidate *candidate, Character *fighter);
    bool try_outcome_path_b(AttackCandidate *candidate, Character *fighter);
    bool dispatch_outcome_path(AttackCandidate *candidate, Character *fighter);
    void resolve_general_attack_hit(
        AttackCandidate *candidate,
        Character *fighter);
    void apply_forwarded_quantity_to_pair(
        AttackCandidate *candidate,
        Character *fighter,
        int quantity,
        int scalar_per_thousand,
        short forwarded_counter_delta,
        signed char use_dynamic_scalar);
    void resolve_attack_candidate_against_fighter(
        AttackCandidate *candidate,
        Character *fighter);
    void resolve_attacks_on_objects();
    void resolve_object_clashes();
    void resolve_fighter_body_collision();
    void run_attack_projectile_collision_phase();

    unsigned frame_counter;
    int pending;
    Character *fighters[2];
    unsigned char reserved_14[0x08];
    // Running intersection bounds in collision coordinates.
    int overlap_left;
    int overlap_top;
    int overlap_right;
    int overlap_bottom;
    // Each side's collision candidates, rebuilt every frame: everything
    // that can attack a fighter, everything that can be hit, and the
    // objects that attack other objects.
    std::list<void *> fighter_attackers[2];
    std::list<void *> hittable_objects[2];
    std::list<void *> object_attackers[2];
    int deferred_74[2];
    int deferred_7c[2];
    // What update_frame returns while a menu is up: 0 keep playing, else
    // the scene's exit code.
    int scene_result;
    // Selects the pipeline update_frame runs this frame (0..6).
    int battle_phase;
};

extern CBattleManagerBase *g_scene_renderer;

typedef char BattleManagerBaseSize[sizeof(CBattleManagerBase) == 0x8c ? 1 : -1];
typedef char BattleManagerBaseCollisionOffsets[
    offsetof(CBattleManagerBase, overlap_left) == 0x1c &&
    offsetof(CBattleManagerBase, fighter_attackers) == 0x2c &&
    offsetof(CBattleManagerBase, hittable_objects) == 0x44 &&
    offsetof(CBattleManagerBase, object_attackers) == 0x5c &&
    offsetof(CBattleManagerBase, deferred_74) == 0x74 &&
    offsetof(CBattleManagerBase, battle_phase) == 0x88 ? 1 : -1];

} // namespace th105
