#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/spell/SpellRuntime.hpp"

#include "input/InputManager.hpp"
#include "characters/CharacterObjectManager.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "characters/FighterInputHistory.hpp"

#include <cstring>
#include <deque>

// The target outlines these two checked deque operations.
extern template th105::FighterSequenceSlot &
    std::deque<th105::FighterSequenceSlot>::operator[](unsigned int);
extern template void std::deque<th105::FighterSequenceSlot>::_Tidy();

namespace th105 {
extern int g_weather;

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace {

typedef std::deque<FighterSequenceSlot> FighterSequenceDeque;
typedef char FighterSequenceDeque_size[
    sizeof(FighterSequenceDeque) == 0x14 ? 1 : -1];
typedef char FighterDrawQueueCount_offset[
    offsetof(Character, spell_deck) + offsetof(SpellDeck, draw_queue) +
        offsetof(ShortDequeLayout, live_count) == 0x534 ? 1 : -1];

__forceinline FighterSequenceSlot *checked_front_sequence_slot(
    FighterSequenceDeque *controller)
{
    return &controller->begin()[0];
}

__forceinline void store_word(Character *fighter, unsigned offset, short value)
{
    *reinterpret_cast<short *>(
        reinterpret_cast<unsigned char *>(fighter) + offset) = value;
}

__forceinline void store_int(Character *fighter, unsigned offset, int value)
{
    *reinterpret_cast<int *>(
        reinterpret_cast<unsigned char *>(fighter) + offset) = value;
}

} // namespace

// The native deque assign is semantically void.  Linked callers in the target
// may observe its incidental EAX, so the ledger retains that ABI uncertainty;
// return types do not participate in the x86 decorated symbol.
void __fastcall reset_input_history(Character *fighter)
{
    // A refill seeds held buttons and absolute directions. Live samples
    // instead record button edges and use directions relative to facing.
    unsigned char packed = fighter->input_d > 0;
    packed += packed;
    packed |= fighter->input_c > 0;
    packed += packed;
    packed |= fighter->input_b > 0;
    packed += packed;
    packed |= fighter->input_a > 0;
    packed += packed;
    packed |= fighter->input_vertical > 0;
    packed += packed;
    packed |= fighter->input_vertical < 0;
    packed += packed;
    packed |= fighter->input_horizontal > 0;
    packed += packed;
    packed |= fighter->input_horizontal < 0;

    const short sample = packed;
    fighter->input_history.assign(FIGHTER_INPUT_HISTORY_SAMPLES, sample);
}

void Character::initialize_battle_state()
{
    if (input_binding != 0) {
        input_binding->manager->reset_counters();
    }
    object_manager->release_all();

    input_horizontal = 0;
    input_vertical = 0;
    input_a = 0;
    input_b = 0;
    input_c = 0;
    input_d = 0;
    input_ab = 0;
    input_bc = 0;
    released_a = 0;
    released_b = 0;
    released_c = 0;
    released_d = 0;
    released_ab = 0;
    released_bc = 0;
    reset_input_snapshot();
    reset_input_history(this);

    position_x = static_cast<float>(
        (player_index == 1) * 320.0 + 480.0);
    facing = static_cast<unsigned char>(
        1 - (player_index == 1) * 2);
    position_y = 0.0f;
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    body_overlap_x = 0.0f;
    unread_cleared_offset = 0.0f;
    outgoing_push_x = 0.0f;
    attack_state.hit_velocity_x = 0.0f;
    attack_state.hit_velocity_y = 0.0f;
    acceleration_x = 0.0f;
    acceleration_y = 0.0f;
    reset_transform();

    attack_state.hit_stop = 0;
    pending_time_stop = 0;
    time_stop = 0;
    melee_invulnerable_time = 0;
    grab_invulnerable_time = 0;
    bullet_invulnerable_time = 0;
    graze_time = 0;
    skill_and_card_lock_frames = 0;
    weather_seal_time = 0;
    weather = g_weather;
    attack_state.max_health = 10000;
    attack_state.health = 10000;
    health_bar_target = 10000;
    guard_disabled_time = 0;
    untech_time = 0;
    hit_reaction_points = 0;
    limit = 0;
    graze_count = 0;
    hit_exchange_hold_frames = 0;
    contact_was_nonprojectile = 0;
    carry_dash_momentum = 0;
    air_action_count = 0;
    unread_airborne_latch = 0;
    healing_card_frames = 0;
    card_gauge = 0;
    max_spirit = FullSpiritCapacity;
    spirit = FullSpiritCapacity;
    spirit_regen_delay = 0;
    combo_rate = 1.0f;
    orb_repair_progress = 0;
    spell_overlay_ticks = 0;
    attack_multiplier = 1.0f;
    combo_hits = 0;
    damage_taken_multiplier = 1.0f;
    combo_damage = 0;
    hit_reaction_gain_scale = 1.0f;
    combo_modifiers = 0;
    drizzle_damage_multiplier = 1.0f;
    wrong_stance_guard_crush = 0;
    hail_damage_multiplier = 1.0f;
    force_max_skill_levels = 0;
    card_gain_multiplier = 1.0f;
    first_hit_counter_window = 0;
    hide_card_hand = 0;
    damage_heal_fraction = 0.0f;
    combo_limit = 0;
    card_gauge_drain_fraction = 0.0f;
    horizontal_movement_scale = 1.0f;
    vertical_movement_scale = 1.0f;

    std::memset(learned_skill_levels, -1, sizeof(learned_skill_levels));
    std::memset(skill_levels, 0, sizeof(skill_levels));

    attack_state.remaining_hits = 0;
    attack_state.collision_result = 0;
    set_action(FighterStand);
    defeat_state_at_collision_start = FighterDefeatNone;
    defeat_state = FighterDefeatNone;
    lost_match = 0;
    phase_ready = 0;
    round_marks = 0;
    bypass_guard_direction_check = 0;
    primary_command_flags = 0;
    secondary_command_flags = 0;
    stage_projection_enabled = 1;
    unused_render_flag = 0;
    render_countdown = 0;
    story_card_damage_threshold = 0;
    story_card_damage_remaining = 0;
    unread_story_flag = 0;
    story_spell_result_eligible = 0;
    story_time_remaining_frames = -1;

    if (fighter_category == FighterCategoryStoryOpponent) {
        SpellDeck *lookup = &spell_deck;
        lookup->reset_draw_queue(0);
        hand_capacity = static_cast<signed char>(
            spell_deck.draw_queue.size());
        hand_count = 0;
        hand.clear();
        for (int i = 0; i < hand_capacity; ++i) {
            draw_card_into_hand();
        }

        FighterSequenceSlot *front =
            checked_front_sequence_slot(&hand);
        const int first_id = front->record_id;
        SpellCardRecord *record =
            lookup->find_local_then_common_spell_record(first_id);
        attack_state.health = attack_state.max_health = record->kind_payload;
        spell_background_index = 0;

        front = checked_front_sequence_slot(&hand);
        if (front->record_id < 200) {
            const FighterSequenceSlot &selected =
                hand[0];
            const int selected_id = selected.record_id;
            record = lookup->find_local_then_common_spell_record(selected_id);
            story_time_limit_frames = record->story_time_limit_frames;
            set_action(700);
            return;
        }
        story_time_limit_frames = -1;
        set_action(700);
        return;
    }

    spell_deck.reset_draw_queue(1);
    hand_capacity = StandardHandCapacity;
    hand_count = 0;
    hand.clear();
    spell_background_index = 0;
    story_time_remaining_frames = -1;
    story_time_limit_frames = -1;
}

} // namespace th105
