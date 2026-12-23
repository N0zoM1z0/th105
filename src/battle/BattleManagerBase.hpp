#pragma once

#include <list>
#include "battle/effects/BattleEnvironment.hpp"
#include <stddef.h>

class AnimationObject;
class AttackObject;

namespace th105 {

class Character;
struct MatchSetup;
struct LocalAabb;
struct ShapeWords;
struct WorldAabb;

// enter_battle_phase arguments and the pipeline each one selects.
enum BattlePhase {
    BattlePhaseEntrance = 0,   // the fighters enter; the BGM or scenario starts
    BattlePhaseRoundIntro = 1, // waits for the HUD's round-start request
    BattlePhaseFight = 2,
    BattlePhaseKnockout = 3, // the round or story card is over
    BattlePhaseMatchEnd = 4,
    BattlePhaseResult = 5, // win quote or story epilogue lines
    BattlePhaseEndMenu = 6,
};

// What update_frame returns to the battle scene.
enum BattleFrameResult {
    BattleFrameContinue = 0,
    BattleFrameLeave = 1,  // back to character or scenario select
    BattleFrameQuit = 2,   // back to the title
    BattleFrameEnding = 3, // the story is complete
};

// The 17-slot base vtable at 0x006C3624 owns the collision lists. Normal,
// Arcade and Story keep the prefix and override different phase slots.
// RTTI places the empty Environment base at +4.
struct CBattleManagerBase : ::Environment {
    CBattleManagerBase();
    virtual ~CBattleManagerBase();
    virtual void prepare_battle_setup(MatchSetup *setup) = 0;
    virtual void on_runtime_reset();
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

    // 0x0046BE30: draw the stage, fighters and effects before the HUD.
    void render_world_layers();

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
    void accumulate_collision_extents(const LocalAabb *first, const LocalAabb *second);
    void accumulate_float_collision_extents(WorldAabb *first, WorldAabb *second);
    int test_and_accumulate_float_aabb_overlap(WorldAabb *first, WorldAabb *second);
    void transform_local_aabb_to_world(const ::AnimationObject *actor, const LocalAabb *local,
                                       WorldAabb *world);
    void accumulate_descriptor_extents(const LocalAabb *first, const struct ShapeWords *descriptor,
                                       const LocalAabb *second);
    void accumulate_descriptor_pair_extents(const LocalAabb *first,
                                            const struct ShapeWords *first_descriptor,
                                            const LocalAabb *second,
                                            const struct ShapeWords *second_descriptor);
    bool try_reversal_contact(::AttackObject *candidate, Character *fighter);
    bool try_graze_attack(::AttackObject *candidate, Character *fighter);
    void emit_effect_at_collision_center(short effect_code, unsigned char direction);
    int test_descriptor_point_inside(const LocalAabb *aabb, const struct ShapeWords *descriptor,
                                     int x, int y);
    int test_aabb_against_descriptor_shape(const LocalAabb *first,
                                           const struct ShapeWords *descriptor,
                                           const LocalAabb *second);
    int test_descriptor_shapes_overlap(const LocalAabb *first,
                                       const struct ShapeWords *first_descriptor,
                                       const LocalAabb *second,
                                       const struct ShapeWords *second_descriptor);
    // A hit in any pair contributes to the shared collision extents.
    int test_attack_against_primary_box(::AttackObject *first, ::AttackObject *second);
    int test_hurt_boxes_overlap(::AttackObject *source, ::AttackObject *other);
    int test_attack_against_hurt_boxes(::AttackObject *source, ::AttackObject *other);
    bool try_damage_object(::AttackObject *source, ::AttackObject *other);
    bool try_reflect_object(::AttackObject *source, ::AttackObject *other);
    void resolve_object_clash(::AttackObject *left, ::AttackObject *right);
    void reset_hit_exchange_scratch(Character *owner, Character *fighter);
    void apply_guard_crush(::AttackObject *candidate, Character *fighter);
    // These two apply chip and guard costs; return true if the guard broke.
    bool apply_matched_guard(::AttackObject *candidate, Character *fighter);
    bool apply_wrong_stance_guard(::AttackObject *candidate, Character *fighter);
    // Returns true when a guard outcome handled the incoming attack.
    bool resolve_guard(::AttackObject *candidate, Character *fighter);
    void resolve_general_attack_hit(::AttackObject *candidate, Character *fighter);
    void apply_forwarded_damage(::AttackObject *candidate, Character *fighter, int base_damage,
                                int combo_rate_per_thousand, short combo_hit_delta,
                                signed char use_live_damage_scale);
    void resolve_attack_candidate_against_fighter(::AttackObject *candidate, Character *fighter);
    void resolve_attacks_on_objects();
    void resolve_object_clashes();
    void resolve_fighter_body_collision();
    void run_attack_projectile_collision_phase();

    unsigned frame_counter;
    // Cleared before each HUD update, then set by the round-start cue.
    int round_start_request;
    Character *fighters[2];
    unsigned char unused_after_fighters[0x08];
    // Running intersection bounds in collision coordinates.
    int overlap_left;
    int overlap_top;
    int overlap_right;
    int overlap_bottom;
    // Rebuilt per side at the start of the collision pass. The object
    // hit list admits both attackers and reflectors; each response tests
    // its own gates before accepting a pair.
    std::list< ::AttackObject *> fighter_hit_candidates[2];
    std::list< ::AttackObject *> objects_with_hurt_boxes[2];
    std::list< ::AttackObject *> object_hit_candidates[2];
    // Clear before collecting candidates; apply after both sides resolve.
    // Healing goes to the fighter credited with the attack; drain goes to the defender.
    // Both totals accumulate as ints and narrow to signed shorts on apply.
    int collision_healing_by_side[2];
    int collision_card_drain_by_side[2];
    // What update_frame returns while a menu is up (a BattleFrameResult).
    int scene_result;
    // Selects the pipeline update_frame runs this frame (a BattlePhase).
    int battle_phase;
};

extern CBattleManagerBase *g_scene_renderer;

typedef char BattleManagerBaseSize[sizeof(CBattleManagerBase) == 0x8c ? 1 : -1];
typedef char BattleManagerBaseRoundStartOffset
    [offsetof(CBattleManagerBase, round_start_request) == 0x08 ? 1 : -1];
typedef char BattleManagerBaseCollisionOffsets
    [offsetof(CBattleManagerBase, overlap_left) == 0x1c &&
             offsetof(CBattleManagerBase, fighter_hit_candidates) == 0x2c &&
             offsetof(CBattleManagerBase, objects_with_hurt_boxes) == 0x44 &&
             offsetof(CBattleManagerBase, object_hit_candidates) == 0x5c &&
             offsetof(CBattleManagerBase, collision_healing_by_side) == 0x74 &&
             offsetof(CBattleManagerBase, collision_card_drain_by_side) == 0x7c &&
             offsetof(CBattleManagerBase, battle_phase) == 0x88
         ? 1
         : -1];

} // namespace th105
