#pragma once

#include "battle/effects/BattleEnvironment.hpp"

#include "CollisionList.hpp"
#include "battle/GameMode.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/fighter/FighterInputSnapshot.hpp"
#include "battle/spell/SpellData.hpp"

namespace th105 {

struct Fighter;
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
    unsigned char facing;
    unsigned char unknown_105[0x53];
    PatRecord88 *collision_frame;
    unsigned char unknown_15c[0x0c];
    Fighter *owner_fighter;
    Fighter *related_object;
    Fighter *related_fighter_170;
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

    FighterSequenceSlot *entry_at_checked(int index);
    void grow_storage(unsigned additional_slots);
    void enqueue_record(const FighterSequenceSlot *record);
};

struct Fighter {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    unsigned char facing;
    unsigned char unknown_105[0x2b];
    BattleEnvironment environment;
    short current_action;
    unsigned char unknown_13e[0x1a];
    FighterFrame *collision_frame;
    unsigned char unknown_15c[0x14];
    Fighter *opponent;
    short health;
    short max_health;
    int round_damage;
    unsigned char unknown_17c[0x04];
    unsigned collision_result;
    unsigned char unknown_184[0x02];
    unsigned short hit_stop;
    unsigned char unknown_188[0x04];
    float hit_velocity_x;
    float hit_velocity_y;
    unsigned char unknown_194[0x04];
    short prepared_health;
    unsigned char unknown_19a[0x196];
    int record_key_330;
    signed char player_index;
    unsigned char unknown_335[0x147];
    short health_bar_target;
    unsigned char landing_slide;
    unsigned char byte_47f;
    unsigned char byte_480;
    unsigned char unknown_481;
    short spirit;
    short max_spirit;
    short spirit_regen_delay;
    short accumulated_counter_488;
    unsigned short pending_time_stop;
    short time_stop;
    short guard_disabled_time;
    unsigned char hit_by_melee;
    unsigned char combo_modifiers;
    unsigned char unknown_492[0x02];
    float combo_rate;
    short combo_hits;
    short combo_damage;
    short combo_limit;
    short untech_time;
    short value_4a0;
    short limit;
    short field_4a4;
    short graze_count;
    short melee_invulnerable_time;
    short grab_invulnerable_time;
    short bullet_invulnerable_time;
    short graze_time;
    short gate_4b0;
    short weather_seal_time;
    short gate_4b4;
    unsigned char trigger_4b6;
    unsigned char unknown_4b7;
    int weather;
    float attack_multiplier;
    float damage_taken_multiplier;
    float threshold_scale_4c4;
    float source_modifier_4c8;
    float source_modifier_4cc;
    float card_gain_multiplier;
    float factor_4d4;
    float scale_4d8;
    float x_scale_4dc;
    float y_scale_4e0;
    unsigned char gate_4e4;
    unsigned char unknown_4e5;
    unsigned char gate_4e6;
    unsigned char unknown_4e7;
    signed char terminal_delay;
    unsigned char terminal_pending;
    unsigned char state_4ea;
    unsigned char terminal_finalize;
    unsigned char unknown_4ec;
    unsigned char gate_4ed;
    unsigned char unknown_4ee[0x02];
    SpellDataOwner spell_lookup_4f0;
    short card_gauge;
    signed char hand_count;
    signed char hand_size;
    FighterSequenceController hand;
    unsigned char unknown_570[0x94];
    signed char skill_levels[0x20];
    signed char skill_card_levels[4][4];
    unsigned char unknown_634[0x10];
    int field_644;
    int field_648;
    int statistic_candidate;
    int post_advance_value;
    unsigned char byte_654;
    unsigned char statistic_enable_655;
    unsigned char unknown_656[0x02];
    void *object_manager;
    unsigned char groups_65c[0x14];
    int field_670;
    unsigned char phase_674[0x14];
    unsigned char field_688;
    unsigned char unknown_689[3];
    unsigned char textures_68c[0x14];
    short word_6a0;
    unsigned char byte_6a2;
    unsigned char byte_6a3;
    float body_overlap_x;
    float body_overlap_y;
    float corner_pushback;
    void *input_binding;
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    int input_ab;
    int input_bc;
    FighterInputSnapshotValues previous_input;

    void dispatch_indexed_sequence_window(
        signed char relative_index,
        int outcome,
        int source_token);
    unsigned char rotate_front_spell_sequence_entry_to_back();
    int released_a;
    int released_b;
    int released_c;
    int released_d;
    int released_ab;
    int released_bc;
    signed char snapshot_timer_70c;
    unsigned char unknown_70d[0x17];
    int primary_command_flags;
    int secondary_command_flags;
    signed char fighter_category;

    void consume_spirit(short amount, int floor_value);
    void add_card_gauge(short amount);
    void reduce_card_gauge(short amount);
    void emit_fighter_effect_433cc0(
        int effect_code,
        float x,
        float y,
        int direction,
        int trailing_value);
    void advance_fighter_sequence_55c();
    void finalize_sequence_entry_45bb10(int index);
    void reset_for_roster(Fighter *other);
    void copy_action_word_176_to_174();
    void advance_secondary_event_effect_cycle();
    void update_scripted_input_state();
    bool is_front_sequence_entry_ready_55a(signed char index);
    unsigned char consume_spell_sequence_entry();
    void prepare_next_spell_sequence_entry();
    void set_pending_gate_48a(short value);
    void update_cpu_input();
    int reset_input_snapshot();
    Fighter *initialize_fighter_base_from_setup(const MatchSetup::Side *setup);
    void initialize_fighter_battle_state();
    void load_pat_data_and_palette_resources();
    void load_indexed_character_wave_resources();
    void initialize_fighter_spell_resources();
    void crush_spirit_orbs(char count);
    unsigned char try_dispatch_signed_gate_actions_208_210();
    unsigned char try_dispatch_flagged_gate_actions_220_224();
    unsigned char try_dispatch_flagged_gate_actions_225_226();
    void set_action_and_finalize_command(int action_id, int window_value);
    short lookup_command_gate_value(short command_key);
    unsigned char try_dispatch_threshold_gated_actions_208_210(
        int window_value,
        int bypass_window_gate);
    unsigned char try_dispatch_mirrored_gate_actions_200_201(
        int window_value,
        int action_201_override);
    unsigned char try_dispatch_action_202(
        int window_value,
        int bypass_window_gate,
        int repeat_limit,
        int same_action_minimum);
    unsigned char try_dispatch_action_203(
        int window_value,
        int bypass_window_gate,
        int repeat_limit,
        int same_action_minimum);
    unsigned char try_dispatch_action_214_with_direction_angle(
        int window_value,
        int bypass_window_gate,
        int maximum_count);
    unsigned char try_dispatch_front_word_actions_690_696(
        int window_value);
    int select_outcome_path_from_frame_flags(unsigned frame_flags);
    signed char classify_fighter_x_boundary();
    int test_proposed_x_against_stage_height(float delta_x);
};

typedef char Fighter_spell_owner_layout[
    sizeof(SpellDataOwner) == 0x68 &&
    offsetof(Fighter, spell_lookup_4f0) == 0x4f0 &&
    offsetof(Fighter, card_gauge) == 0x558 &&
    offsetof(Fighter, hand) == 0x55c ? 1 : -1];

bool __fastcall update_fighter_facing_from_other_x(Fighter *fighter);

struct CollisionContext {
    unsigned char unknown_00[0x0c];
    Fighter *fighters[2];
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
        Fighter *fighter);
    bool try_candidate_flag_outcome(
        AttackCandidate *candidate,
        Fighter *fighter);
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
    void reset_hit_exchange_scratch(Fighter *owner, Fighter *fighter);
    void apply_terminal_outcome(
        AttackCandidate *candidate,
        Fighter *fighter);
    bool try_outcome_path_a(AttackCandidate *candidate, Fighter *fighter);
    bool try_outcome_path_b(AttackCandidate *candidate, Fighter *fighter);
    bool dispatch_outcome_path(AttackCandidate *candidate, Fighter *fighter);
    void resolve_general_attack_hit(
        AttackCandidate *candidate,
        Fighter *fighter);
    void apply_forwarded_quantity_to_pair(
        AttackCandidate *candidate,
        Fighter *fighter,
        int quantity,
        int scalar_per_thousand,
        short forwarded_counter_delta,
        signed char use_dynamic_scalar);
    void resolve_attack_candidate_against_fighter(
        AttackCandidate *candidate,
        Fighter *fighter);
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
    virtual void publish_roster_fighter_20(Fighter *fighter);
};

extern EffectSink *g_effect_sink;

void __fastcall reset_fighter_fields_6bc_728(CollisionContext *context);
void __fastcall reset_fighter_fields_6b4_728(CollisionContext *context);
bool __fastcall is_state_13c_in_32_95(Fighter *fighter);
int __fastcall is_state_13c_in_96_c7(Fighter *fighter);
int __fastcall is_positive_y_and_state_window(Fighter *fighter);
float __fastcall stage_surface_height_at_x(Fighter *fighter);
int __fastcall is_y_at_or_below_stage_surface(Fighter *fighter);
void dispatch_indexed_event(unsigned index);
void __fastcall prepare_collision_geometry_from_frame(void *object);

struct ActorPosition {
    unsigned char unknown_00[0xec];
    float x;
    float y;
    unsigned char unknown_f4[0x10];
    unsigned char facing;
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
