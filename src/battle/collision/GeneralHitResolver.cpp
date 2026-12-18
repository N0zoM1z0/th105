#include "battle/collision/Collision.hpp"
#include "battle/GameMode.hpp"
#include "battle/BattleManagerVirtuals.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

namespace th105 {
// JP1.06a general hit resolver; see docs/GENERAL_HIT_RESOLVER_2026_10_27.md.
struct BattleInputGate;
extern BattleInputGate *g_battle_input_gate;

void CollisionContext::resolve_general_attack_hit(
    AttackCandidate *candidate,
    Character *fighter)
{
    AttackCandidateFrame *frame = candidate->prepared_frame;
    bool boosted_path = false;

    if (static_cast<signed char>(
            is_state_13c_in_32_95(fighter)) == 0 &&
        fighter->field_4a4 == 0) {
        reset_hit_exchange_scratch(candidate->related_object, fighter);
    }

    if (fighter->threshold_scale_4c4 != 0.0f) {
        double increment;
        unsigned current_flags;
        if ((candidate->prepared_frame->flags_50 & 0x20) != 0) {
            increment = static_cast<float>(frame->threshold_increment);
        } else {
            current_flags = fighter->attack_state.collision_frame->flags_4c;
            if ((current_flags & 0x80) != 0) {
                goto threshold_done;
            }
            if ((current_flags & 0x100) != 0) {
                increment = static_cast<float>(
                    frame->threshold_increment) *
                    fighter->threshold_scale_4c4 * 0.5;
                goto apply_threshold_increment;
            }
            increment = static_cast<float>(frame->threshold_increment);
        }
        increment *= fighter->threshold_scale_4c4;
apply_threshold_increment:
        fighter->value_4a0 += static_cast<short>(increment);
    }
threshold_done:

    int selected_action = -1;
    signed char action_bias = frame->action_offset;
    if (fighter->value_4a0 >= 100) {
        candidate->collision_result = 1;
        fighter->value_4a0 = 0;
        fighter->limit += frame->result_accumulator_increment;
        fighter->field_4a4 = 0;
        candidate->related_object->combo_limit = fighter->limit;
        reinterpret_cast<FighterActionScratch *>(
            reinterpret_cast<unsigned char *>(fighter) + 4)
            ->reset_fighter_action_scratch();

        bool boost_gate =
            (fighter->attack_state.collision_frame->flags_4c & 0x40) != 0 ||
            (fighter->gate_4e6 != 0 &&
             candidate->related_object->combo_hits == 0);
        if (get_game_mode() == GAME_MODE_PRACTICE &&
            *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_battle_input_gate) + 0x24) == 0 &&
            candidate->related_object->combo_hits == 0) {
            boost_gate = true;
        }
        if ((candidate->prepared_frame->flags_50 & 0x400) != 0 && boost_gate) {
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
                   (fighter->attack_state.collision_frame->flags_4c & 4) == 0) {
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
            } else if ((fighter->attack_state.collision_frame->flags_4c & 1) != 0) {
                if ((candidate->prepared_frame->flags_50 & 1) != 0)
                    selected_action = static_cast<unsigned short>(action_bias + 0x38);
                else
                    selected_action = static_cast<unsigned short>(action_bias + 0x32);
            } else if ((fighter->attack_state.collision_frame->flags_4c & 2) != 0) {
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
        candidate->collision_result = 7;
        fighter->limit += frame->result_accumulator_increment;
        candidate->related_object->combo_limit = fighter->limit;
        fighter->field_4a4 = 0x14;
    }

action_decided:
    if (static_cast<signed char>(
            is_state_13c_in_32_95(fighter)) == 0) {
        for (int i = 0; i <= action_bias && i < 3; ++i) {
            emit_effect_at_collision_center(0xc9, fighter->facing);
        }
        if (action_bias >= 2) {
            emit_effect_at_collision_center(0xc9, fighter->facing);
        }
    }

    candidate->remaining_hits = candidate->prepared_remaining_hits - 1;
    candidate->hit_stop = frame->source_hitstop;
    fighter->attack_state.hit_stop = frame->target_hitstop;

    short hit_quantity;
    if (boosted_path) {
        candidate->related_object->combo_modifiers |= 0x20;
        fighter->attack_state.hit_velocity_x = frame->response_3c * 1.5;
        fighter->attack_state.hit_velocity_y = frame->response_40 * 1.5;
        fighter->untech_time = static_cast<short>(
            ((frame->boosted_response_quantity * 3) / 2) *
            candidate->related_object->combo_rate);
        hit_quantity = static_cast<short>(
            (static_cast<short>(candidate->calculate_descriptor_scaled_quantity_1c()) * 4) / 3);
        emit_effect_at_collision_center(0x36, candidate->facing);
    } else {
        fighter->attack_state.hit_velocity_x = frame->response_3c;
        fighter->attack_state.hit_velocity_y = frame->response_40;
        fighter->untech_time = static_cast<short>(
            frame->boosted_response_quantity *
            candidate->related_object->combo_rate);
        hit_quantity = static_cast<short>(
            candidate->calculate_descriptor_scaled_quantity_1c());
    }

    // Native low-16-bit resource quantity is distinct from hit_quantity.
    short resource_amount = static_cast<short>(
        candidate->related_object->card_gain_multiplier *
            frame->owner_capped_counter_quantity);
    candidate->related_object->add_card_gauge(static_cast<unsigned short>(resource_amount));
    if (candidate->related_object->scale_4d8 > 0.0f) {
        float resource_quantity = static_cast<float>(resource_amount);
        deferred_7c[fighter->player_index] += static_cast<short>(
            resource_quantity * candidate->related_object->scale_4d8);
    } else {
        fighter->add_card_gauge(hit_quantity / 20);
    }

    ++candidate->related_object->combo_hits;
    candidate->related_object->combo_rate *=
        static_cast<float>(frame->owner_multiplier_per) / 1000.0;
    candidate->related_object->combo_modifiers |= frame->owner_flag_bits;
    candidate->related_object->combo_damage += hit_quantity;
    if (candidate->related_object->factor_4d4 > 0.0f) {
        deferred_74[candidate->related_object->player_index] +=
            static_cast<short>(
                hit_quantity * candidate->related_object->factor_4d4);
    }

    fighter->attack_state.round_damage += hit_quantity;
    if (fighter->state_4ea == 0) {
        fighter->attack_state.health -= hit_quantity;
        if (fighter->attack_state.health <= 0) {
            fighter->attack_state.health = 0;
            reinterpret_cast<CBattleManager *>(this)
                ->mark_terminal_pending_if_state_not_3_472490(fighter);
            selected_action = frame->action_code == 0x46 ? 0x47 :
                frame->action_code;
        }
    }

    if (candidate->collision_result != 7 || fighter->attack_state.health <= 0) {
        update_fighter_facing_from_other_x(fighter);
    }
    if (static_cast<short>(selected_action) >= 0) {
        reinterpret_cast<AnimationSequenceObjectView *>(fighter)
            ->set_action_and_finalize(static_cast<short>(selected_action));
    }
    emit_effect_at_collision_center(
        frame->effect, candidate->facing);
    reset_collision_extents();
    dispatch_indexed_event(frame->indexed_event);
}

} // namespace th105
