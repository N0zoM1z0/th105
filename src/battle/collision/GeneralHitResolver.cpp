#include "battle/collision/Collision.hpp"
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
    PatRecord88 *frame = candidate->attack_state.prepared_frame;
    bool boosted_path = false;

    if (static_cast<signed char>(
            is_in_hit_reaction(fighter)) == 0 &&
        fighter->hit_exchange_hold_frames == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.related_object, fighter);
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
    signed char action_bias = frame->action_offset;
    if (fighter->hit_reaction_points >= HitReactionThreshold) {
        candidate->attack_state.collision_result = 1;
        fighter->hit_reaction_points = 0;
        fighter->limit += frame->hit_limit_gain;
        fighter->hit_exchange_hold_frames = 0;
        candidate->attack_state.related_object->combo_limit = fighter->limit;
        fighter->reset_transform();

        bool boost_gate =
            (fighter->attack_state.collision_frame->state_flags & PatCounterHitWindow) != 0 ||
            (fighter->first_hit_counter_window != 0 &&
             candidate->attack_state.related_object->combo_hits == 0);
        if (get_game_mode() == GAME_MODE_PRACTICE &&
            g_practice_settings->counter_hit_policy == PracticeCounterHitForced &&
            candidate->attack_state.related_object->combo_hits == 0) {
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
            unsigned short action = frame->action_code;
            selected_action = action == 0x46 ? 0x47 : action;
        } else if (static_cast<signed char>(is_y_at_or_below_stage_surface(fighter)) != 0 &&
                   (fighter->attack_state.collision_frame->state_flags & PatUseAirborneReaction) == 0) {
            unsigned short action = frame->alternate_action_code;
            if (action != 0) {
                if (boosted_path) {
                    if (action == 0x47) selected_action = 0x4a;
                    else if (action == 0x49) selected_action = 0x58;
                    else selected_action = action;
                } else {
                    selected_action = action;
                    goto action_decided;
                }
            } else if ((fighter->attack_state.collision_frame->state_flags & 1) != 0) {
                if ((candidate->attack_state.prepared_frame->attack_flags & 1) != 0)
                    selected_action = static_cast<unsigned short>(action_bias + 0x38);
                else
                    selected_action = static_cast<unsigned short>(action_bias + 0x32);
            } else if ((fighter->attack_state.collision_frame->state_flags & 2) != 0) {
                selected_action = static_cast<unsigned short>(action_bias + 0x3e);
            }
        } else {
            unsigned short action = frame->action_code;
            if (action != 0) {
                if (boosted_path) {
                    if (action == 0x47) selected_action = 0x4a;
                    else if (action == 0x49) selected_action = 0x58;
                    else selected_action = action;
                } else selected_action = action;
            } else selected_action = 0x46;
        }
    } else {
        candidate->attack_state.collision_result = 7;
        fighter->limit += frame->hit_limit_gain;
        candidate->attack_state.related_object->combo_limit = fighter->limit;
        fighter->hit_exchange_hold_frames = 0x14;
    }

action_decided:
    if (static_cast<signed char>(
            is_in_hit_reaction(fighter)) == 0) {
        for (int i = 0; i <= action_bias && i < 3; ++i) {
            emit_effect_at_collision_center(0xc9, fighter->facing);
        }
        if (action_bias >= 2) {
            emit_effect_at_collision_center(0xc9, fighter->facing);
        }
    }

    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    candidate->attack_state.hit_stop = frame->source_hitstop;
    fighter->attack_state.hit_stop = frame->target_hitstop;

    short hit_quantity;
    if (boosted_path) {
        candidate->attack_state.related_object->combo_modifiers |= ComboCounterHit;
        fighter->attack_state.hit_velocity_x = frame->target_hit_velocity_x * 1.5;
        fighter->attack_state.hit_velocity_y = frame->target_hit_velocity_y * 1.5;
        fighter->untech_time = static_cast<short>(
            ((frame->target_untech_frames * 3) / 2) *
            candidate->attack_state.related_object->combo_rate);
        hit_quantity = static_cast<short>(
            (static_cast<short>(candidate->calculate_descriptor_scaled_quantity_1c()) * 4) / 3);
        emit_effect_at_collision_center(0x36, candidate->facing);
    } else {
        fighter->attack_state.hit_velocity_x = frame->target_hit_velocity_x;
        fighter->attack_state.hit_velocity_y = frame->target_hit_velocity_y;
        fighter->untech_time = static_cast<short>(
            frame->target_untech_frames *
            candidate->attack_state.related_object->combo_rate);
        hit_quantity = static_cast<short>(
            candidate->calculate_descriptor_scaled_quantity_1c());
    }

    // Native low-16-bit resource quantity is distinct from hit_quantity.
    short resource_amount = static_cast<short>(
        candidate->attack_state.related_object->card_gain_multiplier *
            frame->owner_capped_counter_quantity);
    candidate->attack_state.related_object->add_card_gauge(static_cast<unsigned short>(resource_amount));
    if (candidate->attack_state.related_object->card_gauge_drain_fraction > 0.0f) {
        float resource_quantity = static_cast<float>(resource_amount);
        pending_card_gauge_drain[fighter->player_index] += static_cast<short>(
            resource_quantity * candidate->attack_state.related_object->card_gauge_drain_fraction);
    } else {
        fighter->add_card_gauge(hit_quantity / 20);
    }

    ++candidate->attack_state.related_object->combo_hits;
    candidate->attack_state.related_object->combo_rate *=
        static_cast<float>(frame->owner_multiplier_per) / 1000.0;
    candidate->attack_state.related_object->combo_modifiers |= frame->owner_combo_modifier_bits;
    candidate->attack_state.related_object->combo_damage += hit_quantity;
    if (candidate->attack_state.related_object->damage_heal_fraction > 0.0f) {
        pending_hit_healing[candidate->attack_state.related_object->player_index] +=
            static_cast<short>(
                hit_quantity * candidate->attack_state.related_object->damage_heal_fraction);
    }

    fighter->attack_state.round_damage += hit_quantity;
    if (fighter->defeat_state_at_collision_start == FighterDefeatNone) {
        fighter->attack_state.health -= hit_quantity;
        if (fighter->attack_state.health <= 0) {
            fighter->attack_state.health = 0;
            on_fighter_defeated(fighter);
            selected_action = frame->action_code == 0x46 ? 0x47 :
                frame->action_code;
        }
    }

    if (candidate->attack_state.collision_result != 7 || fighter->attack_state.health <= 0) {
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
