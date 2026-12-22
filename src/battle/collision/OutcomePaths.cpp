#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "Collision.hpp"
#include "battle/collision/CollisionResults.hpp"

namespace th105 {

namespace {

void set_fighter_action(Character *fighter, short action)
{
    fighter->set_action(action);
}


__forceinline void reset_fighter_action_scratch_after_outcome(Character *fighter)
{
    fighter->reset_transform();
}

} // namespace

bool CBattleManagerBase::apply_matched_guard(
    ::AttackObject *candidate,
    Character *fighter)
{
    CharacterFrameData *frame = candidate->attack_state.prepared_frame;
    if (is_in_hit_reaction(fighter) == 0 && fighter->hit_exchange_hold_frames == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.credited_fighter, fighter);
    }

    if (fighter->defeat_state_at_collision_start == FighterDefeatNone) {
        const unsigned short chip_damage = static_cast<unsigned short>(
            candidate->calculate_scaled_chip_damage());
        fighter->attack_state.health -= chip_damage;
        if (fighter->attack_state.health < 1) {
            fighter->attack_state.health = 1;
        }
        if (candidate->attack_state.credited_fighter->damage_heal_fraction > 0.0f) {
            collision_healing_by_side[candidate->attack_state.credited_fighter->player_index] +=
                static_cast<short>(
                    static_cast<short>(chip_damage) *
                    candidate->attack_state.credited_fighter->damage_heal_fraction);
        }
    }

    if (frame->guard_spirit_damage != 0) {
        const short before = fighter->spirit;
        if ((candidate->attack_state.prepared_frame->attack_flags & PatProjectile) != 0) {
            fighter->spirit -= frame->guard_spirit_damage;
            fighter->spirit_regen_delay = 0x3c;
        } else if (fighter->select_guard_outcome(
                       candidate->attack_state.prepared_frame->attack_flags) == GuardAirborne) {
            fighter->spirit -=
                static_cast<short>(candidate->attack_state.prepared_frame->guard_spirit_damage) / 2;
            fighter->spirit_regen_delay = 0x3c;
        }
        if (fighter->spirit <= 0 && fighter->spirit < before) {
            apply_guard_crush(candidate, fighter);
            return true;
        }
    }

    candidate->attack_state.collision_result = CollisionGuardContact;
    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    candidate->attack_state.hit_stop = frame->source_guard_hitstop;
    fighter->attack_state.hit_stop = frame->target_guard_hitstop;
    fighter->attack_state.hit_velocity_x = frame->target_hit_velocity_x;
    fighter->attack_state.hit_velocity_y = frame->target_hit_velocity_y;
    const short adjusted_amount = static_cast<short>(
        static_cast<short>(frame->guard_card_gain) *
        candidate->attack_state.credited_fighter->card_gain_multiplier);
    candidate->attack_state.credited_fighter->add_card_gauge(adjusted_amount);
    if (candidate->attack_state.credited_fighter->card_gauge_drain_fraction > 0.0f) {
        collision_card_drain_by_side[fighter->player_index] += static_cast<short>(
            (adjusted_amount / 2) * candidate->attack_state.credited_fighter->card_gauge_drain_fraction);
    }
    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(SystemSoundGuard);
    emit_effect_at_collision_center(CommonEffectGuard, fighter->facing);
    reset_collision_extents();
    return false;
}

bool CBattleManagerBase::apply_wrong_stance_guard(
    ::AttackObject *candidate,
    Character *fighter)
{
    CharacterFrameData *frame = candidate->attack_state.prepared_frame;
    if (is_in_hit_reaction(fighter) == 0 && fighter->hit_exchange_hold_frames == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.credited_fighter, fighter);
    }

    if (fighter->defeat_state_at_collision_start == FighterDefeatNone) {
        const unsigned short chip_damage = static_cast<unsigned short>(
            candidate->calculate_scaled_chip_damage());
        fighter->attack_state.health -= chip_damage;
        if (fighter->attack_state.health < 1) {
            fighter->attack_state.health = 1;
        }
        if (candidate->attack_state.credited_fighter->damage_heal_fraction > 0.0f) {
            collision_healing_by_side[candidate->attack_state.credited_fighter->player_index] +=
                static_cast<short>(
                    static_cast<short>(chip_damage) *
                    candidate->attack_state.credited_fighter->damage_heal_fraction);
        }
    }

    if ((candidate->attack_state.prepared_frame->attack_flags & PatCrushWrongStanceGuard) != 0 ||
        candidate->attack_state.owner_fighter->wrong_stance_guard_crush != 0) {
        apply_guard_crush(candidate, fighter);
        return true;
    }
    if (frame->guard_spirit_damage != 0) {
        const short before = fighter->spirit;
        if ((candidate->attack_state.prepared_frame->attack_flags & PatProjectile) != 0) {
            fighter->spirit -= static_cast<short>(frame->guard_spirit_damage) * 2;
        } else {
            fighter->spirit -= frame->guard_spirit_damage;
        }
        fighter->spirit_regen_delay = 0x3c;
        if (fighter->spirit <= 0 && fighter->spirit < before) {
            apply_guard_crush(candidate, fighter);
            return true;
        }
    }

    candidate->attack_state.collision_result = CollisionGuardContact;
    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    candidate->attack_state.hit_stop = frame->source_guard_hitstop;
    fighter->attack_state.hit_stop = frame->target_guard_hitstop;
    fighter->attack_state.hit_velocity_x = frame->target_hit_velocity_x;
    fighter->attack_state.hit_velocity_y = frame->target_hit_velocity_y;
    candidate->attack_state.credited_fighter->add_card_gauge(static_cast<short>(
        static_cast<short>(frame->guard_card_gain) *
        candidate->attack_state.credited_fighter->card_gain_multiplier));
    if (candidate->attack_state.credited_fighter->card_gauge_drain_fraction > 0.0f) {
        collision_card_drain_by_side[fighter->player_index] += static_cast<short>(
            (static_cast<short>(frame->guard_card_gain) / 2) *
            candidate->attack_state.credited_fighter->card_gauge_drain_fraction);
    }
    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(SystemSoundWrongStanceGuard);
    emit_effect_at_collision_center(CommonEffectWrongStanceGuard, fighter->facing);
    reset_collision_extents();
    return false;
}

bool CBattleManagerBase::resolve_guard(
    ::AttackObject *candidate,
    Character *fighter)
{
    switch (fighter->select_guard_outcome(
        candidate->attack_state.prepared_frame->attack_flags)) {
    case GuardNone:
        return false;
    case GuardStanding:
        if (apply_matched_guard(candidate, fighter)) {
            set_fighter_action(fighter, FighterGroundGuardCrush);
            reset_fighter_action_scratch_after_outcome(fighter);
            return true;
        }
        set_fighter_action(
            fighter,
            static_cast<short>(
                candidate->attack_state.prepared_frame->reaction_action_offset +
                FighterStandingGuardFirst));
        // The common non-case cleanup is the physical fallthrough here.
    default:
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case GuardCrouching:
        if (apply_matched_guard(candidate, fighter))
            set_fighter_action(fighter, FighterGroundGuardCrush);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(
                    candidate->attack_state.prepared_frame->reaction_action_offset +
                    FighterCrouchingGuardFirst));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case GuardAirborne:
        if (apply_matched_guard(candidate, fighter))
            set_fighter_action(fighter, FighterAirGuardCrush);
        else
            set_fighter_action(fighter, FighterAirGuard);
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case GuardStandingWrongStance:
        if (apply_wrong_stance_guard(candidate, fighter))
            set_fighter_action(fighter, FighterGroundGuardCrush);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(
                    candidate->attack_state.prepared_frame->reaction_action_offset +
                    FighterStandingWrongStanceGuardFirst));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case GuardCrouchingWrongStance:
        if (apply_wrong_stance_guard(candidate, fighter))
            set_fighter_action(fighter, FighterGroundGuardCrush);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(
                    candidate->attack_state.prepared_frame->reaction_action_offset +
                    FighterCrouchingWrongStanceGuardFirst));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case GuardWithoutActionChange:
        if (!apply_matched_guard(candidate, fighter))
            return true;
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)))
            set_fighter_action(fighter, FighterGroundGuardCrush);
        else
            set_fighter_action(fighter, FighterAirGuardCrush);
        return true;
    }
}

} // namespace th105
