#pragma once

#include "battle/animation/AttackObject.hpp"
#include "battle/fighter/FighterPhaseRenderState.hpp"
#include "battle/fighter/SpellCutIn.hpp"
#include "battle/GameMode.hpp"
#include "battle/ComboModifiers.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/fighter/FighterInputSnapshot.hpp"
#include "battle/spell/SpellData.hpp"
#include "characters/FighterCommandBits.hpp"

#include <deque>
#include <map>

class ICharacterObjectManager;
class CharacterObject;

namespace th105 {

typedef std::map<int, PatGroup *> CharacterActionTree;

enum SpiritMeterLimits {
    SpiritPerOrb = 200,
    FullSpiritCapacity = 1000,
    OrbRepairThreshold = 4800
};

enum FighterDefeatState {
    FighterDefeatNone = 0,
    FighterDefeatRegular = 1,
    FighterDefeatStory = 2,
};

// The abstract base publishes the 24-slot table at 0x006C2BE4. CharacterEx
// overrides the shared action-state slots and starts its fields at +0x730.
class Character : public ::AttackObject {
public:
    explicit Character(const MatchSetup::Side *setup);
    virtual ~Character() = 0;

    virtual void prepare_render_transform();
    virtual void update_shared_state();
    virtual void initialize_battle_state();
    virtual void update_movement_action_state();
    virtual unsigned char handle_system_command(int command) = 0;
    virtual void dispatch_input() = 0;
    virtual unsigned char build_command_flags() = 0;
    virtual void update_cpu_action_policy() = 0;
    virtual void update_control_mode() = 0;

    int character_key;
    signed char player_index;
    unsigned char palette;
    DesignTextureHandle face_texture;
    CSprite face_sprite;
    SpellCutIn cut_in;
    short health_bar_target;
    // Selected actions keep or decay existing dash motion while this is set.
    signed char carry_dash_momentum;
    unsigned char air_action_count; // Air dashes and flight starts since the last reset.
    unsigned char unread_airborne_latch;
    short spirit;
    short max_spirit;
    short spirit_regen_delay;
    short orb_repair_progress;
    unsigned short pending_time_stop;
    short time_stop;
    short guard_disabled_time;
    unsigned char contact_was_nonprojectile; // Last admitted attack overlap, even if guarded or grazed.
    unsigned char combo_modifiers;
    float combo_rate;
    short combo_hits;
    short combo_damage;
    short combo_limit;
    short untech_time;
    short hit_reaction_points;
    short limit;
    // A hit below the reaction threshold keeps the exchange alive without hitstun.
    short hit_exchange_hold_frames;
    short graze_count;
    short melee_invulnerable_time;
    short grab_invulnerable_time;
    short bullet_invulnerable_time;
    short graze_time;
    short skill_and_card_lock_frames; // Blocks the skill-motion and card branch, not normal attacks.
    short weather_seal_time;
    short healing_card_frames;
    unsigned char weather_card_drain_active;
    int weather;
    float attack_multiplier;
    float damage_taken_multiplier;
    float hit_reaction_gain_scale;
    float drizzle_damage_multiplier;
    float hail_damage_multiplier;
    float card_gain_multiplier;
    float damage_heal_fraction;
    float card_gauge_drain_fraction;
    // Frame-local multipliers for displacement, not for the stored velocity.
    float horizontal_movement_scale;
    float vertical_movement_scale;
    unsigned char wrong_stance_guard_crush;
    unsigned char force_max_skill_levels;
    unsigned char first_hit_counter_window;
    unsigned char hide_card_hand;
    signed char round_marks;
    unsigned char defeat_state;
    // Latched at the start of collision processing, before hits can set defeat_state.
    unsigned char defeat_state_at_collision_start;
    unsigned char lost_match;
    unsigned char phase_ready;
    unsigned char bypass_guard_direction_check; // Only checked outside guard/recovery.
    SpellDeck spell_deck;
    short card_gauge;
    signed char hand_count;
    signed char hand_capacity;
    std::deque<FighterSequenceSlot> hand;
    CSprite unused_sprite;
    // Effective levels are rebuilt from the learned slots each frame.
    // Negative learned levels disable that skill variant.
    signed char skill_levels[0x20];
    signed char learned_skill_levels[0x20];
    int story_card_damage_remaining;
    int story_card_damage_threshold;
    int story_time_remaining_frames;
    int story_time_limit_frames;
    unsigned char unread_story_flag;
    // The declaration arms the result; round resolution can invalidate it.
    unsigned char story_spell_result_eligible;
    ICharacterObjectManager *object_manager;
    std::deque<PatGroup> pat_groups;
    // Frames the render history keeps recording; at or below zero it drains.
    int render_countdown;
    FighterPhaseRenderState render_history;
    unsigned char unused_render_flag;
    std::deque<unsigned> spell_background_handles;
    short spell_overlay_ticks; // Positive values tick down; -1 stays active.
    signed char spell_background_index;
    float body_overlap_x;
    float unread_cleared_offset; // Only observed being cleared during battle initialization.
    // Add to the opponent's facing-relative X motion before their movement scale.
    float outgoing_push_x;
    PlayerInputLink *input_binding;
    int input_horizontal;
    int input_vertical;
    unsigned input_a;
    unsigned input_b;
    unsigned input_c;
    unsigned input_d;
    unsigned input_ab;
    unsigned input_bc;
    FighterInputSnapshotValues previous_input;
    unsigned released_a;
    unsigned released_b;
    unsigned released_c;
    unsigned released_d;
    unsigned released_ab;
    unsigned released_bc;
    signed char buffered_press_frames;
    std::deque<short> input_history;
    unsigned primary_command_flags;
    unsigned secondary_command_flags;
    signed char fighter_category; // Selected at construction, after binding this side's input.

    void dispatch_indexed_sequence_window(
        signed char relative_index,
        int outcome,
        int source_token);
    unsigned char rotate_front_spell_sequence_entry_to_back();
    void zero_velocity_acceleration();
    int configure_render_history(int countdown, signed char period, int color_mask);
    // Action gain applies card_gain_multiplier before crediting the meter.
    int charge_card_gauge(int base_charge);
    unsigned char try_directional_high_jump(int option);
    // These forward to g_battle_camera and do not read the fighter.
    char force_camera_center_x(char enabled, float target);
    char force_camera_center_y(char enabled, float target);
    char force_camera_scale(char enabled, float target);
    CharacterObject *spawn_owned_object_via_manager(
        int action, float x, float y, signed char facing, signed char group,
        const float *words, int word_count);
    void face_opponent_and_flip_horizontal_velocity();
    unsigned char resolve_stage_surface_landing_transition();
    void publish_texture_state(signed char spell_background_index, short duration);
    void consume_spirit(short amount, int floor_value);
    // Collision callers pass an already computed award; this caps the meter.
    void add_card_gauge(short award);
    void reduce_card_gauge(short drain);
    void apply_collision_healing(short amount);
    void discard_front_hand_entry();
    void set_story_card_banner(int hold_frames);
    void set_opponent(Character *opponent);
    void restore_health_to_max();
    void advance_secondary_event_effect_cycle();
    void update_scripted_input_state();
    void update_input();
    bool can_afford_hand_entry(signed char index);
    unsigned char consume_spell_sequence_entry();
    void draw_card_into_hand();
    void request_time_stop(short value);
    void update_cpu_input();
    int reset_input_snapshot();
    void load_pat_data_and_palette_resources();
    void load_indexed_character_wave_resources();
    void initialize_fighter_spell_resources();
    void crush_spirit_orbs(char count);
    unsigned char try_high_jump_from_direction();
    void dispatch_spell_card_action(int action_id, int window_value);
    short lookup_command_gate_value(short command_key);
    unsigned char try_high_jump_cancel(
        int window_value,
        int bypass_window_gate);
    unsigned char try_ground_dash(
        int window_value,
        int bypass_back_dash_window);
    unsigned char try_air_dash_forward(
        int window_value,
        int bypass_window_gate,
        int air_movement_limit,
        int repeat_from_sequence);
    unsigned char try_air_dash_back(
        int window_value,
        int bypass_window_gate,
        int air_movement_limit,
        int repeat_from_sequence);
    unsigned char try_use_skill_or_system_card(
        int window_value);
    short skill_card_activation_effect(int card_id) const;
    int select_guard_outcome(unsigned incoming_attack_flags);
    signed char classify_fighter_x_boundary();
    int stage_surface_blocks_x_move(float world_delta_x);
    unsigned char match_command(const char *pattern, int length, int window);
};

// 0x00464200: fill the 90-entry input history with the current packed input.
void __fastcall reset_input_history(Character *fighter);
// The stage surface under a fighter: its height at the fighter's x, and
// whether the fighter is at or below it.
float __fastcall stage_surface_height_at_x(::AnimationObject *object);
// A battle random number in [0, limit).
int __cdecl selector_random_roll(int limit);
int __fastcall is_y_at_or_below_stage_surface(::AnimationObject *object);
enum FighterReactionActionRange {
    FighterHitReactionFirst = 50,
    // The resolver adds the attacker's prepared PAT offset (0-3) to these
    // grounded bases; a frame's ground override replaces the result.
    FighterStandingHitFirst = 50,
    FighterAlternateStandingHitFirst = 56,
    FighterCrouchingHitFirst = 62,
    FighterAirHit = 70,
    // Also set when a reacting fighter leaves the stage surface.
    FighterAirHitLaunched = 71,
    FighterLastBeforeHitReaction = FighterHitReactionFirst - 1,
    FighterHitReactionLast = 149,
    // CPU policies hold back while the opponent is in 96..139.
    FighterLastBeforeDownReaction = 95,
    FighterFirstAfterDownReaction = 140,
    FighterGroundGuardCrush = 143,
    FighterAirGuardCrush = 145,
    FighterStandingGuardFirst = 150,
    FighterCrouchingGuardFirst = 154,
    FighterAirGuard = 158,
    FighterStandingWrongStanceGuardFirst = 159,
    FighterCrouchingWrongStanceGuardFirst = 163,
    FighterGuardOrRecoveryFirst = FighterStandingGuardFirst,
    FighterGroundGuardLast = FighterCrouchingGuardFirst + 3,
    FighterGuardOrRecoveryEnd = 200,
    FighterAirRecoverForward = 180,
    FighterAirRecoverBackward = 181,
};

// Attack, skill and spell card actions follow the guard and recovery range.
enum FighterAttackActionRange {
    // From here on, a cancel needs an attack that connected.
    FighterHitCancelOnlyFirst = 300,
    FighterSkillActionFirst = 500,
    FighterSkillActionLast = 599,
    FighterSpellActionFirst = 600,
    FighterSpellActionLast = 689,
};

bool __fastcall is_in_basic_movement_range(Character *fighter);
bool __fastcall is_in_hit_reaction(Character *fighter);
int __fastcall is_in_guard_or_recovery_range(Character *fighter);
// Absolute Y above zero and no remaining untech time, in a hit reaction.
int __fastcall has_expired_air_hitstun(Character *fighter);
void __fastcall update_air_recovery(Character *fighter);

typedef char CharacterPhaseSize[sizeof(FighterPhaseRenderState) == 0x14 ? 1 : -1];
typedef char CharacterSpellSize[sizeof(SpellDeck) == 0x68 ? 1 : -1];
typedef char CharacterSize[sizeof(Character) == 0x730 ? 1 : -1];
#define TH105_CHARACTER_OFFSET(member, offset) \
    typedef char CharacterOffset_##member[offsetof(Character, member) == offset ? 1 : -1]
TH105_CHARACTER_OFFSET(character_key, 0x330);
TH105_CHARACTER_OFFSET(face_sprite, 0x33c);
TH105_CHARACTER_OFFSET(cut_in, 0x3d0);
TH105_CHARACTER_OFFSET(health_bar_target, 0x47c);
TH105_CHARACTER_OFFSET(carry_dash_momentum, 0x47e);
TH105_CHARACTER_OFFSET(air_action_count, 0x47f);
TH105_CHARACTER_OFFSET(spirit, 0x482);
TH105_CHARACTER_OFFSET(max_spirit, 0x484);
TH105_CHARACTER_OFFSET(spirit_regen_delay, 0x486);
TH105_CHARACTER_OFFSET(orb_repair_progress, 0x488);
TH105_CHARACTER_OFFSET(contact_was_nonprojectile, 0x490);
TH105_CHARACTER_OFFSET(combo_modifiers, 0x491);
TH105_CHARACTER_OFFSET(hit_reaction_points, 0x4a0);
TH105_CHARACTER_OFFSET(hit_exchange_hold_frames, 0x4a4);
TH105_CHARACTER_OFFSET(hit_reaction_gain_scale, 0x4c4);
TH105_CHARACTER_OFFSET(drizzle_damage_multiplier, 0x4c8);
TH105_CHARACTER_OFFSET(hail_damage_multiplier, 0x4cc);
TH105_CHARACTER_OFFSET(damage_heal_fraction, 0x4d4);
TH105_CHARACTER_OFFSET(card_gauge_drain_fraction, 0x4d8);
TH105_CHARACTER_OFFSET(horizontal_movement_scale, 0x4dc);
TH105_CHARACTER_OFFSET(vertical_movement_scale, 0x4e0);
TH105_CHARACTER_OFFSET(wrong_stance_guard_crush, 0x4e4);
TH105_CHARACTER_OFFSET(first_hit_counter_window, 0x4e6);
TH105_CHARACTER_OFFSET(skill_and_card_lock_frames, 0x4b0);
TH105_CHARACTER_OFFSET(weather_seal_time, 0x4b2);
TH105_CHARACTER_OFFSET(healing_card_frames, 0x4b4);
TH105_CHARACTER_OFFSET(weather_card_drain_active, 0x4b6);
TH105_CHARACTER_OFFSET(weather, 0x4b8);
TH105_CHARACTER_OFFSET(bypass_guard_direction_check, 0x4ed);
TH105_CHARACTER_OFFSET(hide_card_hand, 0x4e7);
TH105_CHARACTER_OFFSET(defeat_state, 0x4e9);
TH105_CHARACTER_OFFSET(defeat_state_at_collision_start, 0x4ea);
TH105_CHARACTER_OFFSET(spell_deck, 0x4f0);
TH105_CHARACTER_OFFSET(learned_skill_levels, 0x624);
TH105_CHARACTER_OFFSET(force_max_skill_levels, 0x4e5);
TH105_CHARACTER_OFFSET(story_card_damage_remaining, 0x644);
TH105_CHARACTER_OFFSET(story_card_damage_threshold, 0x648);
TH105_CHARACTER_OFFSET(story_spell_result_eligible, 0x655);
TH105_CHARACTER_OFFSET(unread_cleared_offset, 0x6a8);
TH105_CHARACTER_OFFSET(outgoing_push_x, 0x6ac);
TH105_CHARACTER_OFFSET(input_horizontal, 0x6b4);
TH105_CHARACTER_OFFSET(previous_input, 0x6d4);
TH105_CHARACTER_OFFSET(released_bc, 0x708);
TH105_CHARACTER_OFFSET(card_gauge, 0x558);
TH105_CHARACTER_OFFSET(hand_count, 0x55a);
TH105_CHARACTER_OFFSET(hand_capacity, 0x55b);
TH105_CHARACTER_OFFSET(hand, 0x55c);
TH105_CHARACTER_OFFSET(unused_sprite, 0x570);
TH105_CHARACTER_OFFSET(skill_levels, 0x604);
TH105_CHARACTER_OFFSET(object_manager, 0x658);
TH105_CHARACTER_OFFSET(pat_groups, 0x65c);
TH105_CHARACTER_OFFSET(render_history, 0x674);
TH105_CHARACTER_OFFSET(spell_background_handles, 0x68c);
TH105_CHARACTER_OFFSET(spell_overlay_ticks, 0x6a0);
TH105_CHARACTER_OFFSET(spell_background_index, 0x6a2);
TH105_CHARACTER_OFFSET(input_history, 0x710);
TH105_CHARACTER_OFFSET(fighter_category, 0x72c);
#undef TH105_CHARACTER_OFFSET

inline short Character::skill_card_activation_effect(int card_id) const
{
    // The activation gate's ID range is wider than the learned-level array.
    // Keep the original unchecked read relative to the whole fighter.
    const int level_base = offsetof(Character, learned_skill_levels) - SKILL_CARD_FIRST_ID;
    const unsigned char *state = reinterpret_cast<const unsigned char *>(this);
    return static_cast<short>(130 + static_cast<signed char>(state[level_base + card_id]));
}

} // namespace th105
