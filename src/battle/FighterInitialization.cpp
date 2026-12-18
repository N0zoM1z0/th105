#include "Collision.hpp"
#include "SpellData.hpp"
#include "SpellRuntime.hpp"

#include "input/InputManager.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

#include <cstring>
#include <deque>

// The target outlines these two checked deque operations.
extern template th105::FighterSequenceSlot &
    std::deque<th105::FighterSequenceSlot>::operator[](unsigned int);
extern template void std::deque<th105::FighterSequenceSlot>::_Tidy();

namespace th105 {
extern int g_weather;

void __fastcall initialize_fighter_phase_631e0(Fighter *fighter);

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace {

typedef std::deque<FighterSequenceSlot> FighterSequenceDeque;
typedef char FighterSequenceDeque_size[
    sizeof(FighterSequenceDeque) == sizeof(FighterSequenceController) ? 1 : -1];
typedef char FighterSelectionCount_offset[
    offsetof(Fighter, spell_lookup_4f0) + offsetof(SpellDataOwner, selection_ids_34) +
        offsetof(ShortDeque8, live_count_10) == 0x534 ? 1 : -1];

struct OwnedManagerInitializationView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void reset_08();
};

struct FighterPhaseSubobject710 {
    std::deque<short> history_00;
};

typedef char FighterAnimation_action_offset[
    offsetof(Fighter, current_action) == offsetof(AnimationSequenceObjectView, current_action) ? 1 : -1];

__forceinline FighterSequenceSlot *checked_front_sequence_slot(
    FighterSequenceController *controller)
{
    return &reinterpret_cast<FighterSequenceDeque *>(controller)->begin()[0];
}

__forceinline void store_word(Fighter *fighter, unsigned offset, short value)
{
    *reinterpret_cast<short *>(
        reinterpret_cast<unsigned char *>(fighter) + offset) = value;
}

__forceinline void store_byte(
    Fighter *fighter,
    unsigned offset,
    unsigned char value)
{
    *(reinterpret_cast<unsigned char *>(fighter) + offset) = value;
}

__forceinline void store_int(Fighter *fighter, unsigned offset, int value)
{
    *reinterpret_cast<int *>(
        reinterpret_cast<unsigned char *>(fighter) + offset) = value;
}

} // namespace

// The native deque assign is semantically void.  Linked callers in the target
// may observe its incidental EAX, so the ledger retains that ABI uncertainty;
// return types do not participate in the x86 decorated symbol.
void __fastcall initialize_fighter_phase_631e0(Fighter *fighter)
{
    unsigned char packed =
        static_cast<unsigned>(fighter->input_d) > 0;
    packed += packed;
    packed |= static_cast<unsigned>(fighter->input_c) > 0;
    packed += packed;
    packed |= static_cast<unsigned>(fighter->input_b) > 0;
    packed += packed;
    packed |= static_cast<unsigned>(fighter->input_a) > 0;
    packed += packed;
    packed |= fighter->input_vertical > 0;
    packed += packed;
    packed |= fighter->input_vertical < 0;
    packed += packed;
    packed |= fighter->input_horizontal > 0;
    packed += packed;
    packed |= fighter->input_horizontal < 0;

    unsigned short packed_input = packed;
    reinterpret_cast<FighterPhaseSubobject710 *>(
        reinterpret_cast<unsigned char *>(fighter) + 0x710)
        ->history_00.assign(
            0x5a,
            reinterpret_cast<short const &>(packed_input));
}

void Fighter::initialize_fighter_battle_state()
{
    if (input_binding != 0) {
        reinterpret_cast<CInputManager *>(
            *reinterpret_cast<void **>(input_binding))->reset_counters();
    }
    reinterpret_cast<OwnedManagerInitializationView *>(owned_manager_658)
        ->reset_08();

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
    reset_input_snapshot_4633a0();
    initialize_fighter_phase_631e0(this);

    position_x = static_cast<float>(
        (player_index == 1) * 320.0 + 480.0);
    facing = static_cast<unsigned char>(
        1 - (player_index == 1) * 2);
    position_y = 0.0f;
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    body_overlap_x_6a4 = 0.0f;
    body_overlap_y_6a8 = 0.0f;
    peer_component_6ac = 0.0f;
    hit_velocity_x = 0.0f;
    hit_velocity_y = 0.0f;
    acceleration_x = 0.0f;
    acceleration_y = 0.0f;
    reinterpret_cast<FighterActionScratch *>(
        reinterpret_cast<unsigned char *>(this) + 4)
        ->reset_fighter_action_scratch();

    hit_stop = 0;
    store_word(this, 0x48a, 0);
    time_stop = 0;
    melee_invulnerable_time = 0;
    grab_invulnerable_time = 0;
    bullet_invulnerable_time = 0;
    graze_time = 0;
    store_word(this, 0x4b0, 0);
    store_word(this, 0x4b2, 0);
    weather = g_weather;
    max_health = 10000;
    health = 10000;
    value_47c = 10000;
    guard_disabled_time = 0;
    untech_time = 0;
    value_4a0 = 0;
    limit = 0;
    graze_count = 0;
    field_4a4 = 0;
    hit_by_melee = 0;
    store_byte(this, 0x47e, 0);
    store_byte(this, 0x47f, 0);
    store_byte(this, 0x480, 0);
    store_word(this, 0x4b4, 0);
    card_gauge = 0;
    max_spirit = 1000;
    spirit = 1000;
    spirit_regen_delay = 0;
    combo_rate = 1.0f;
    store_word(this, 0x488, 0);
    store_word(this, 0x6a0, 0);
    attack_multiplier = 1.0f;
    combo_hits = 0;
    damage_taken_multiplier = 1.0f;
    combo_damage = 0;
    threshold_scale_4c4 = 1.0f;
    combo_modifiers = 0;
    source_modifier_4c8 = 1.0f;
    gate_4e4 = 0;
    source_modifier_4cc = 1.0f;
    unknown_4e5 = 0;
    card_gain_multiplier = 1.0f;
    gate_4e6 = 0;
    unknown_4e7 = 0;
    factor_4d4 = 0.0f;
    combo_limit = 0;
    scale_4d8 = 0.0f;
    x_scale_4dc = 1.0f;
    y_scale_4e0 = 1.0f;

    std::memset(unknown_624, -1, 0x20);
    std::memset(scalar_modifier_table_604, 0, sizeof(scalar_modifier_table_604));

    unknown_184[0] = 0;
    collision_result = 0;
    reinterpret_cast<AnimationSequenceObjectView *>(this)
        ->set_action_and_finalize(0);
    state_4ea = 0;
    store_byte(this, 0x4e9, 0);
    terminal_finalize_4eb = 0;
    store_byte(this, 0x4ec, 0);
    store_byte(this, 0x4e8, 0);
    gate_4ed = 0;
    field_724 = 0;
    field_728 = 0;
    store_byte(this, 0x135, 1);
    store_byte(this, 0x688, 0);
    store_int(this, 0x670, 0);
    store_int(this, 0x648, 0);
    store_int(this, 0x644, 0);
    store_byte(this, 0x654, 0);
    statistic_enable_655 = 0;
    statistic_candidate_64c = -1;

    if (fighter_category == 2) {
        SpellDataOwner *lookup = &spell_lookup_4f0;
        lookup->set_sequence_mode(0);
        hand_size = static_cast<signed char>(
            spell_lookup_4f0.selection_ids_34.size());
        hand_count = 0;
        reinterpret_cast<FighterSequenceDeque *>(&sequence_controller_55c)->clear();
        for (int i = 0; i < hand_size; ++i) {
            prepare_next_spell_sequence_entry();
        }

        FighterSequenceSlot *front =
            checked_front_sequence_slot(&sequence_controller_55c);
        const int first_id = front->record_id_00;
        SpellRecordView *record =
            lookup->find_local_then_common_spell_record(first_id);
        health = max_health = record->value_1e;
        store_byte(this, 0x6a2, 0);

        front = checked_front_sequence_slot(&sequence_controller_55c);
        if (front->record_id_00 < 200) {
            const FighterSequenceSlot &selected =
                (*reinterpret_cast<FighterSequenceDeque *>(&sequence_controller_55c))[0];
            const int selected_id = selected.record_id_00;
            record = lookup->find_local_then_common_spell_record(selected_id);
            post_advance_value_650 = record->value_3c;
            reinterpret_cast<AnimationSequenceObjectView *>(this)
                ->set_action_and_finalize(700);
            return;
        }
        post_advance_value_650 = -1;
        reinterpret_cast<AnimationSequenceObjectView *>(this)
            ->set_action_and_finalize(700);
        return;
    }

    spell_lookup_4f0.set_sequence_mode(1);
    hand_size = 5;
    hand_count = 0;
    reinterpret_cast<FighterSequenceDeque *>(&sequence_controller_55c)->clear();
    store_byte(this, 0x6a2, 0);
    statistic_candidate_64c = -1;
    post_advance_value_650 = -1;
}

} // namespace th105
