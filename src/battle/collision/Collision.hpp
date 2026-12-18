#pragma once

#include "battle/effects/BattleEnvironment.hpp"

#include "CollisionList.hpp"
#include "battle/GameMode.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/fighter/FighterInputSnapshot.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/animation/AttackObject.hpp"
#include "characters/Character.hpp"

namespace th105 {

class Character;
struct ActorPosition;
struct LocalAabb;
struct CollisionAabb;
struct WorldAabb;

void __fastcall release_owned_pointer_buffer(void *buffer);

struct HitExchangeIndexedEntry {
    unsigned char unknown_00[0x10];
    int unknown_10;
    int reset_state;
    int unknown_18;
    unsigned char reset_flag;
    unsigned char unknown_1d[0x03];
    unsigned char owned_tail[0x14];

    void reset_info_manager_indexed_entry();
};

struct InfoManager {
    unsigned char unknown_000[0x16c];
    HitExchangeIndexedEntry indexed_entries[2];
};

extern InfoManager *g_info_manager;

struct FighterActionScratch {
    unsigned char unknown_000[0x104];
    float center_x;
    float center_y;
    int color;
    int color_mode;
    unsigned char unknown_114[0x04];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;

    void reset_fighter_action_scratch();
};

typedef PatRecord88 AttackCandidateFrame;

struct FighterFrame {
    unsigned char unknown_00[0x4c];
    unsigned flags_4c;
    unsigned char unknown_50[0x04];
    LocalAabb *body_aabb;
};

struct AttackCandidate {
    unsigned char unknown_000[0x104];
    signed char facing;
    unsigned char unknown_105[0x53];
    PatRecord88 *collision_frame;
    unsigned char unknown_15c[0x0c];
    Character *owner_fighter;
    Character *related_object;
    Character *related_fighter_170;
    unsigned char unknown_174[0x08];
    signed char skill_index;
    unsigned char unknown_17d[0x03];
    unsigned collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185;
    unsigned short hit_stop;
    unsigned char unknown_188[0x18];
    unsigned char prepared_remaining_hits;
    unsigned char unknown_1a1[3];
    AttackCandidateFrame *prepared_frame;

    float calculate_forwarded_quantity();
    float calculate_base_hit_quantity();
    int calculate_descriptor_scaled_quantity_1c();
    int calculate_descriptor_scaled_quantity_20();
};

typedef PatRecord88 CollisionObjectFrame4c;
typedef PatRecord88 CollisionObjectFrame50;

struct CollisionObjectClashFrame {
    unsigned char unknown_00[0x10];
    short value_10;
    short value_12;
};

struct CollisionObject {
    unsigned char unknown_000[0x104];
    signed char facing;
    unsigned char unknown_105[0x53];
    CollisionObjectFrame50 *collision_frame;
    unsigned char unknown_15c[0x10];
    void *related_object;
    void *opponent;
    short health;
    unsigned char unknown_176[0x0a];
    unsigned collision_result;
    // Remaining hit budget in the collision pass.
    unsigned char remaining_hits;
    unsigned char unknown_185;
    unsigned short hit_stop;
    signed char counter_188;
    signed char gate_189;
    unsigned char unknown_18a[0x16];
    unsigned char prepared_remaining_hits;
    unsigned char unknown_1a1[0x03];
    CollisionObjectFrame4c *prepared_frame;
    CollisionObjectClashFrame *prepared_sequence;
};

typedef char CollisionObject_facing_offset[
    offsetof(CollisionObject, facing) == 0x104 ? 1 : -1];
typedef char CollisionObject_hit_budget_offsets[
    offsetof(CollisionObject, remaining_hits) == 0x184 &&
    offsetof(CollisionObject, prepared_remaining_hits) == 0x1a0 ? 1 : -1];
typedef char CollisionObject_hitstop_offset[
    offsetof(CollisionObject, hit_stop) == 0x186 ? 1 : -1];
typedef char CollisionObject_prepared_frame_offset[
    offsetof(CollisionObject, prepared_frame) == 0x1a4 ? 1 : -1];

struct ByteStrideRange {
    unsigned char unknown_00[0x04];
    unsigned char *begin;
    unsigned char *end;

    int count_0x88_byte_stride_entries();
};

struct FighterSequenceSlot;

struct FighterSequenceController {
    unsigned unknown_00;
    FighterSequenceSlot **slots_04;
    unsigned slot_capacity;
    unsigned head_0c;
    unsigned live_count;

    void grow_storage(unsigned additional_slots);
    void enqueue_record(const FighterSequenceSlot *record);
};


typedef char Fighter_spell_owner_layout[
    sizeof(SpellDeck) == 0x68 &&
    offsetof(Character, spell_deck) == 0x4f0 &&
    offsetof(Character, card_gauge) == 0x558 &&
    offsetof(Character, hand) == 0x55c ? 1 : -1];

bool __fastcall update_fighter_facing_from_other_x(Character *fighter);

struct CollisionContext {
    unsigned char unknown_00[0x0c];
    Character *fighters[2];
    unsigned char unknown_14[0x08];
    // Running intersection bounds in collision coordinates.
    int overlap_left;
    int overlap_top;
    int overlap_right;
    int overlap_bottom;
    CollisionList fighter_attackers[2];
    CollisionList hittable_objects[2];
    CollisionList object_attackers[2];
    int deferred_74[2];
    int deferred_7c[2];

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
};

struct EffectSink {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void unknown_08();
    virtual void *emit_effect(
        short effect_code,
        float x,
        float y,
        unsigned char direction,
        int one,
        void *context);
    virtual void unknown_10();
    virtual void unknown_14();
    virtual void phase_18(int value);
    virtual void unknown_1c();
    virtual void publish_roster_fighter_20(Character *fighter);
};

extern EffectSink *g_effect_sink;

void __fastcall reset_fighter_fields_6bc_728(CollisionContext *context);
void __fastcall reset_fighter_fields_6b4_728(CollisionContext *context);
bool __fastcall is_state_13c_in_32_95(Character *fighter);
int __fastcall is_state_13c_in_96_c7(Character *fighter);
int __fastcall is_positive_y_and_state_window(Character *fighter);
float __fastcall stage_surface_height_at_x(Character *fighter);
int __fastcall is_y_at_or_below_stage_surface(Character *fighter);
void dispatch_indexed_event(unsigned index);
void __fastcall prepare_collision_geometry_from_frame(void *object);

struct ActorPosition {
    unsigned char unknown_00[0xec];
    float x;
    float y;
    unsigned char unknown_f4[0x10];
    signed char facing;
};

struct LocalAabb {
    int left;
    int top;
    int right;
    int bottom;
};

struct CollisionAabb {
    int left;
    int top;
    int right;
    int bottom;
};

struct ShapeWords {
    int x0;
    int y0;
    int x1;
    int y1;
};

struct WorldAabb {
    float left;
    float top;
    float right;
    float bottom;
};

} // namespace th105
