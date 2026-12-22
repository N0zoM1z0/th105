#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/GameMode.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

namespace th105 {

namespace {
const int HitReactionThreshold = 100;
}

// JP1.06a general hit resolver; see docs/GENERAL_HIT_RESOLVER_2026_10_27.md.

void CBattleManagerBase::resolve_general_attack_hit(
    ::AttackObject *candidate,
    Character *fighter)
{
    CharacterFrameData *frame = candidate->attack_state.prepared_frame;
    bool boosted_path = false;

    if (static_cast<signed char>(
            is_in_hit_reaction(fighter)) == 0 &&
        fighter->hit_exchange_hold_frames == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.credited_fighter, fighter);
    }

    if (fighter->hit_reaction_gain_scale != 0.0f) {
        double increment;
        unsigned current_flags;
        if ((candidate->attack_state.prepared_frame->attack_flags & PatBypassFrameReactionResistance) != 0) {
            increment = static_cast<float>(frame->hit_reaction_gain);
        } else {
            current_flags = fighter->attack_state.collision_frame->state_flags;
            if ((current_flags & PatSuppressHitReactionGain) != 0) {
                goto threshold_done;
            }
            if ((current_flags & PatHalveHitReactionGain) != 0) {
                increment = static_cast<float>(
                    frame->hit_reaction_gain) *
                    fighter->hit_reaction_gain_scale * 0.5;
                goto apply_hit_reaction_gain;
            }
            increment = static_cast<float>(frame->hit_reaction_gain);
        }
        increment *= fighter->hit_reaction_gain_scale;
apply_hit_reaction_gain:
        fighter->hit_reaction_points += static_cast<short>(increment);
    }
threshold_done:

    int selected_action = -1;
    signed char action_bias = frame->reaction_action_offset;
    if (fighter->hit_reaction_points >= HitReactionThreshold) {
        candidate->attack_state.collision_result = CollisionHitConfirm;
        fighter->hit_reaction_points = 0;
        fighter->limit += frame->hit_limit_gain;
        fighter->hit_exchange_hold_frames = 0;
        candidate->attack_state.credited_fighter->combo_limit = fighter->limit;
        fighter->reset_transform();

        bool boost_gate =
            (fighter->attack_state.collision_frame->state_flags & PatCounterHitWindow) != 0 ||
            (fighter->first_hit_counter_window != 0 &&
             candidate->attack_state.credited_fighter->combo_hits == 0);
        if (get_game_mode() == GAME_MODE_PRACTICE &&
            g_practice_settings->counter_hit_policy == PracticeCounterHitForced &&
            candidate->attack_state.credited_fighter->combo_hits == 0) {
            boost_gate = true;
        }
        if ((candidate->attack_state.prepared_frame->attack_flags & PatCounterHitEligible) != 0 && boost_gate) {
            boosted_path = true;
            ++action_bias;
            if (action_bias > 3) {
                action_bias = 3;
            }
        }

        if (fighter->attack_state.health <= 0 || fighter->limit >= 100) {
            unsigned short action = frame->airborne_hit_action;
            selected_action = action == FighterAirHit ? FighterAirHitLaunched : action;
        } else if (static_cast<signed char>(is_y_at_or_below_stage_surface(fighter)) != 0 &&
                   (fighter->attack_state.collision_frame->state_flags & PatUseAirborneReaction) == 0) {
            unsigned short action = frame->ground_hit_action_override;
            if (action != 0) {
                if (boosted_path) {
                    if (action == FighterAirHitLaunched) selected_action = FighterAirHitLaunchedWallBounce;
                    else if (action == FighterAirHitBlownBack) selected_action = FighterAirHitBlownBackGroundBounce;
                    else selected_action = action;
                } else {
                    selected_action = action;
                    goto action_decided;
                }
            } else if ((fighter->attack_state.collision_frame->state_flags & PatStandingFrame) != 0) {
                if ((candidate->attack_state.prepared_frame->attack_flags & PatAlternateStandingReaction) != 0)
                    selected_action = static_cast<unsigned short>(action_bias + FighterAlternateStandingHitFirst);
                else
                    selected_action = static_cast<unsigned short>(action_bias + FighterStandingHitFirst);
            } else if ((fighter->attack_state.collision_frame->state_flags & PatCrouchingFrame) != 0) {
                selected_action = static_cast<unsigned short>(action_bias + FighterCrouchingHitFirst);
            }
        } else {
            unsigned short action = frame->airborne_hit_action;
            if (action != 0) {
                if (boosted_path) {
                    if (action == FighterAirHitLaunched) selected_action = FighterAirHitLaunchedWallBounce;
                    else if (action == FighterAirHitBlownBack) selected_action = FighterAirHitBlownBackGroundBounce;
                    else selected_action = action;
                } else selected_action = action;
            } else selected_action = FighterAirHit;
        }
    } else {
        candidate->attack_state.collision_result = CollisionHitBelowReactionThreshold;
        fighter->limit += frame->hit_limit_gain;
        candidate->attack_state.credited_fighter->combo_limit = fighter->limit;
        fighter->hit_exchange_hold_frames = 0x14;
    }

action_decided:
    if (static_cast<signed char>(
            is_in_hit_reaction(fighter)) == 0) {
        for (int i = 0; i <= action_bias && i < 3; ++i) {
            emit_effect_at_collision_center(CommonEffectSmallOrb, fighter->facing);
        }
        if (action_bias >= 2) {
            emit_effect_at_collision_center(CommonEffectSmallOrb, fighter->facing);
        }
    }

    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    candidate->attack_state.hit_stop = frame->source_hitstop;
    fighter->attack_state.hit_stop = frame->target_hitstop;

    short hit_damage;
    if (boosted_path) {
        candidate->attack_state.credited_fighter->combo_modifiers |= ComboCounterHit;
        fighter->attack_state.hit_velocity_x = frame->target_hit_velocity_x * 1.5;
        fighter->attack_state.hit_velocity_y = frame->target_hit_velocity_y * 1.5;
        fighter->untech_time = static_cast<short>(
            ((frame->target_untech_frames * 3) / 2) *
            candidate->attack_state.credited_fighter->combo_rate);
        hit_damage = static_cast<short>(
            (static_cast<short>(candidate->calculate_scaled_hit_damage()) * 4) / 3);
        emit_effect_at_collision_center(CommonEffectCounterBanner, candidate->facing);
    } else {
        fighter->attack_state.hit_velocity_x = frame->target_hit_velocity_x;
        fighter->attack_state.hit_velocity_y = frame->target_hit_velocity_y;
        fighter->untech_time = static_cast<short>(
            frame->target_untech_frames *
            candidate->attack_state.credited_fighter->combo_rate);
        hit_damage = static_cast<short>(
            candidate->calculate_scaled_hit_damage());
    }

    // The attacker's card award comes from the prepared frame, not the HP loss.
    short hit_card_award = static_cast<short>(
        candidate->attack_state.credited_fighter->card_gain_multiplier *
            frame->hit_card_gain);
    candidate->attack_state.credited_fighter->add_card_gauge(static_cast<unsigned short>(hit_card_award));
    if (candidate->attack_state.credited_fighter->card_gauge_drain_fraction > 0.0f) {
        float card_award_float = static_cast<float>(hit_card_award);
        collision_card_drain_by_side[fighter->player_index] += static_cast<short>(
            card_award_float * candidate->attack_state.credited_fighter->card_gauge_drain_fraction);
    } else {
        fighter->add_card_gauge(hit_damage / 20);
    }

    ++candidate->attack_state.credited_fighter->combo_hits;
    candidate->attack_state.credited_fighter->combo_rate *=
        static_cast<float>(frame->combo_rate_per_thousand) / 1000.0;
    candidate->attack_state.credited_fighter->combo_modifiers |= frame->owner_combo_modifier_bits;
    candidate->attack_state.credited_fighter->combo_damage += hit_damage;
    if (candidate->attack_state.credited_fighter->damage_heal_fraction > 0.0f) {
        collision_healing_by_side[candidate->attack_state.credited_fighter->player_index] +=
            static_cast<short>(
                hit_damage * candidate->attack_state.credited_fighter->damage_heal_fraction);
    }

    fighter->attack_state.round_damage += hit_damage;
    if (fighter->defeat_state_at_collision_start == FighterDefeatNone) {
        fighter->attack_state.health -= hit_damage;
        if (fighter->attack_state.health <= 0) {
            fighter->attack_state.health = 0;
            on_fighter_defeated(fighter);
            selected_action = frame->airborne_hit_action == FighterAirHit ? FighterAirHitLaunched :
                frame->airborne_hit_action;
        }
    }

    if (candidate->attack_state.collision_result != CollisionHitBelowReactionThreshold || fighter->attack_state.health <= 0) {
        update_fighter_facing_from_other_x(fighter);
    }
    if (static_cast<short>(selected_action) >= 0) {
        fighter->set_action(static_cast<short>(selected_action));
    }
    emit_effect_at_collision_center(
        frame->effect, candidate->facing);
    reset_collision_extents();
    dispatch_indexed_event(frame->indexed_event);
}

} // namespace th105
