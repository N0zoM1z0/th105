#include "Collision.hpp"

namespace th105 {

// This caller consumes only AL from the current helper.  Keep the shared
// callee declaration unchanged and use a narrow caller-facing view here.

namespace {

struct FighterVirtualView {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void set_action(short action);
};

void set_fighter_action(Character *fighter, short action)
{
    reinterpret_cast<FighterVirtualView *>(fighter)->set_action(action);
}


__forceinline void reset_fighter_action_scratch_after_outcome(Character *fighter)
{
    fighter->reset_transform();
}

} // namespace

bool CBattleManagerBase::try_outcome_path_a(
    ::AttackObject *candidate,
    Character *fighter)
{
    PatRecord88 *frame = candidate->attack_state.prepared_frame;
    if (is_state_13c_in_32_95(fighter) == 0 && fighter->field_4a4 == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.related_object, fighter);
    }

    if (fighter->state_4ea == 0) {
        const unsigned short quantity = static_cast<unsigned short>(
            candidate->calculate_descriptor_scaled_quantity_20());
        fighter->attack_state.health -= quantity;
        if (fighter->attack_state.health < 1) {
            fighter->attack_state.health = 1;
        }
        if (candidate->attack_state.related_object->factor_4d4 > 0.0f) {
            deferred_74[candidate->attack_state.related_object->player_index] +=
                static_cast<short>(
                    static_cast<short>(quantity) *
                    candidate->attack_state.related_object->factor_4d4);
        }
    }

    if (frame->amount_22 != 0) {
        const short before = fighter->spirit;
        if ((candidate->attack_state.prepared_frame->flags_50 & 0x00400000) != 0) {
            fighter->spirit -= frame->amount_22;
            fighter->spirit_regen_delay = 0x3c;
        } else if (fighter->select_outcome_path_from_frame_flags(
                       candidate->attack_state.prepared_frame->flags_50) == 5) {
            fighter->spirit -=
                static_cast<short>(candidate->attack_state.prepared_frame->amount_22) / 2;
            fighter->spirit_regen_delay = 0x3c;
        }
        if (fighter->spirit <= 0 && fighter->spirit < before) {
            apply_terminal_outcome(candidate, fighter);
            return true;
        }
    }

    candidate->attack_state.collision_result = 2;
    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    candidate->attack_state.hit_stop = frame->result_2e;
    fighter->attack_state.hit_stop = frame->result_30;
    fighter->attack_state.hit_velocity_x = frame->response_3c;
    fighter->attack_state.hit_velocity_y = frame->response_40;
    const short adjusted_amount = static_cast<short>(
        static_cast<short>(frame->amount_34) *
        candidate->attack_state.related_object->card_gain_multiplier);
    candidate->attack_state.related_object->add_card_gauge(adjusted_amount);
    if (candidate->attack_state.related_object->scale_4d8 > 0.0f) {
        deferred_7c[fighter->player_index] += static_cast<short>(
            (adjusted_amount / 2) * candidate->attack_state.related_object->scale_4d8);
    }
    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(0x14);
    emit_effect_at_collision_center(0x32, fighter->facing);
    reset_collision_extents();
    return false;
}

bool CBattleManagerBase::try_outcome_path_b(
    ::AttackObject *candidate,
    Character *fighter)
{
    PatRecord88 *frame = candidate->attack_state.prepared_frame;
    if (is_state_13c_in_32_95(fighter) == 0 && fighter->field_4a4 == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.related_object, fighter);
    }

    if (fighter->state_4ea == 0) {
        const unsigned short quantity = static_cast<unsigned short>(
            candidate->calculate_descriptor_scaled_quantity_20());
        fighter->attack_state.health -= quantity;
        if (fighter->attack_state.health < 1) {
            fighter->attack_state.health = 1;
        }
        if (candidate->attack_state.related_object->factor_4d4 > 0.0f) {
            deferred_74[candidate->attack_state.related_object->player_index] +=
                static_cast<short>(
                    static_cast<short>(quantity) *
                    candidate->attack_state.related_object->factor_4d4);
        }
    }

    if ((candidate->attack_state.prepared_frame->flags_50 & 0x00080000) != 0 ||
        candidate->attack_state.owner_fighter->gate_4e4 != 0) {
        apply_terminal_outcome(candidate, fighter);
        return true;
    }
    if (frame->amount_22 != 0) {
        const short before = fighter->spirit;
        if ((candidate->attack_state.prepared_frame->flags_50 & 0x00400000) != 0) {
            fighter->spirit -= static_cast<short>(frame->amount_22) * 2;
        } else {
            fighter->spirit -= frame->amount_22;
        }
        fighter->spirit_regen_delay = 0x3c;
        if (fighter->spirit <= 0 && fighter->spirit < before) {
            apply_terminal_outcome(candidate, fighter);
            return true;
        }
    }

    candidate->attack_state.collision_result = 2;
    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    candidate->attack_state.hit_stop = frame->result_2e;
    fighter->attack_state.hit_stop = frame->result_30;
    fighter->attack_state.hit_velocity_x = frame->response_3c;
    fighter->attack_state.hit_velocity_y = frame->response_40;
    candidate->attack_state.related_object->add_card_gauge(static_cast<short>(
        static_cast<short>(frame->amount_34) *
        candidate->attack_state.related_object->card_gain_multiplier));
    if (candidate->attack_state.related_object->scale_4d8 > 0.0f) {
        deferred_7c[fighter->player_index] += static_cast<short>(
            (static_cast<short>(frame->amount_34) / 2) *
            candidate->attack_state.related_object->scale_4d8);
    }
    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(0x15);
    emit_effect_at_collision_center(0x33, fighter->facing);
    reset_collision_extents();
    return false;
}

bool CBattleManagerBase::dispatch_outcome_path(
    ::AttackObject *candidate,
    Character *fighter)
{
    switch (fighter->select_outcome_path_from_frame_flags(
        candidate->attack_state.prepared_frame->flags_50)) {
    case 0:
        return false;
    case 1:
        if (try_outcome_path_a(candidate, fighter)) {
            set_fighter_action(fighter, 0x8f);
            reset_fighter_action_scratch_after_outcome(fighter);
            return true;
        }
        set_fighter_action(
            fighter,
            static_cast<short>(candidate->attack_state.prepared_frame->action_offset + 0x96));
        // The common non-case cleanup is the physical fallthrough here.
    default:
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 3:
        if (try_outcome_path_a(candidate, fighter))
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(candidate->attack_state.prepared_frame->action_offset + 0x9a));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 5:
        if (try_outcome_path_a(candidate, fighter))
            set_fighter_action(fighter, 0x91);
        else
            set_fighter_action(fighter, 0x9e);
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 2:
        if (try_outcome_path_b(candidate, fighter))
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(candidate->attack_state.prepared_frame->action_offset + 0x9f));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 4:
        if (try_outcome_path_b(candidate, fighter))
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(candidate->attack_state.prepared_frame->action_offset + 0xa3));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 6:
        if (!try_outcome_path_a(candidate, fighter))
            return true;
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)))
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(fighter, 0x91);
        return true;
    }
}

} // namespace th105
