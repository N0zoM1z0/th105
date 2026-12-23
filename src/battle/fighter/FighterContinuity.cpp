#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattleState.hpp"
#include "battle/fighter/FighterContinuity.hpp"

namespace th105 {

enum { CardChargeFullSound = 0x24 };

void __fastcall process_fighter_transient_status(Character *fighter)
{
    if (fighter->time_stop != 0) {
        --fighter->time_stop;
    }
    if (fighter->pending_time_stop != 0) {
        fighter->time_stop = fighter->pending_time_stop;
        fighter->pending_time_stop = 0;
    }

    fighter->outgoing_push_x = 0.0f;
    fighter->horizontal_movement_scale = 1.0f;
    fighter->vertical_movement_scale = 1.0f;

    if (fighter->attack_state.health < 0) {
        fighter->attack_state.health = 0;
    }
    if (fighter->health_bar_target < 0) {
        fighter->health_bar_target = 0;
    }
    if (fighter->attack_state.health > fighter->attack_state.max_health) {
        fighter->attack_state.health = fighter->attack_state.max_health;
    }
    if (!is_in_hit_reaction(fighter)) {
        fighter->health_bar_target = fighter->attack_state.health;
    }

    fighter->cut_in.update();

    if (fighter->render_countdown > 0) {
        --fighter->render_countdown;
    }

    if (fighter->weather_seal_time != 0) {
        fighter->weather = WEATHER_NONE;
    } else {
        fighter->weather = g_weather;
    }

    // Walk the owning character's byte representation once. Independent
    // pointers to the two tables introduce a second address in VC8.
    const size_t levels_offset = offsetof(Character, skill_levels);
    const size_t learned_delta = offsetof(Character, learned_skill_levels) - levels_offset;
    unsigned char *entry = reinterpret_cast<unsigned char *>(fighter) + levels_offset;
    if (fighter->force_max_skill_levels != 0) {
        int remaining = sizeof(fighter->skill_levels);
        do {
            *entry = static_cast<signed char>(entry[learned_delta]) < 0 ? 0 : 4;
            ++entry;
        } while (--remaining != 0);
    } else {
        int remaining = sizeof(fighter->skill_levels);
        do {
            unsigned int const value = entry[learned_delta];
            *entry++ = static_cast<signed char>(value) < 0 ? 0 : value;
        } while (--remaining != 0);
    }
}

void __fastcall update_spirit_recovery(Character *fighter)
{
    short const previous_capacity = fighter->max_spirit;
    if (previous_capacity < FullSpiritCapacity) {
        short const accumulated = fighter->orb_repair_progress;
        if (accumulated < OrbRepairThreshold) {
            if (fighter->weather == WEATHER_SUNSHOWER) {
                fighter->orb_repair_progress = accumulated + 50;
            } else {
                if (previous_capacity <= 4 * SpiritPerOrb) {
                    fighter->orb_repair_progress = accumulated + 5;
                }
                if (previous_capacity <= 3 * SpiritPerOrb) {
                    fighter->orb_repair_progress += 2;
                }
                if (previous_capacity <= 2 * SpiritPerOrb) {
                    fighter->orb_repair_progress += 3;
                }
                if (previous_capacity <= SpiritPerOrb) {
                    fighter->orb_repair_progress += 8;
                }
                if (previous_capacity <= 0) {
                    fighter->orb_repair_progress += 10;
                }
            }

            if (fighter->orb_repair_progress >= OrbRepairThreshold) {
                g_info_manager->emit_record_effect(InfoEffectObject::SpiritOrbRestored,
                    fighter->player_index,
                    previous_capacity / SpiritPerOrb);
                fighter->max_spirit += SpiritPerOrb;
                fighter->orb_repair_progress = 0;
            }
        }
    }

    if (fighter->spirit_regen_delay != 0) {
        --fighter->spirit_regen_delay;
        return;
    }

    if (fighter->weather == WEATHER_HAIL) {
        fighter->spirit += 12;
    } else {
        fighter->spirit += 6;
    }
    if (fighter->max_spirit < fighter->spirit) {
        fighter->spirit = fighter->max_spirit;
    }
}

void __fastcall decrement_fighter_timers_and_cleanup(Character *fighter)
{
    if (fighter->attack_state.opponent->time_stop != 0) {
        return;
    }
    if (fighter->attack_state.hit_stop != 0) {
        --fighter->attack_state.hit_stop;
        return;
    }

    short const overlay_ticks = fighter->spell_overlay_ticks;
    if (overlay_ticks > 0) {
        fighter->spell_overlay_ticks = overlay_ticks - 1;
    }
    if (fighter->hit_reaction_points != 0) {
        --fighter->hit_reaction_points;
    }

    if (fighter->limit != 0) {
        if (fighter->current_action >= FighterGetUpForward && fighter->current_action <= FighterGuardOrRecoveryEnd - 1) {
            fighter->hit_exchange_hold_frames = 0;
            fighter->limit = 0;
        } else if (fighter->hit_exchange_hold_frames == 0 &&
                   !is_in_hit_reaction(fighter)) {
            fighter->hit_exchange_hold_frames = 0;
            fighter->limit = 0;
        }
    }
    if (fighter->hit_exchange_hold_frames != 0) {
        if (is_in_hit_reaction(fighter)) {
            fighter->hit_exchange_hold_frames = 0;
        } else {
            --fighter->hit_exchange_hold_frames;
        }
    }

    if (fighter->melee_invulnerable_time != 0) {
        --fighter->melee_invulnerable_time;
    }
    if (fighter->grab_invulnerable_time != 0) {
        --fighter->grab_invulnerable_time;
    }
    if ((fighter->attack_state.collision_frame->state_flags & PatRefreshThrowImmunity) != 0) {
        fighter->grab_invulnerable_time = 10;
    }
    if (fighter->bullet_invulnerable_time != 0) {
        --fighter->bullet_invulnerable_time;
    }
    if (fighter->guard_disabled_time != 0) {
        --fighter->guard_disabled_time;
    }
    if (fighter->graze_time != 0) {
        --fighter->graze_time;
    }
    if (fighter->story_time_remaining_frames > 0) {
        --fighter->story_time_remaining_frames;
    }

    short &skill_and_card_lock_frames = fighter->skill_and_card_lock_frames;
    short &weather_seal_time = fighter->weather_seal_time;
    if (skill_and_card_lock_frames > 0) {
        --skill_and_card_lock_frames;
    }
    if (weather_seal_time > 0) {
        --weather_seal_time;
    }

    const signed char standard_hand_limit = StandardHandCapacity;
    if (fighter->card_gauge >= CardChargePerDraw &&
        fighter->hand_count < standard_hand_limit &&
        fighter->fighter_category != FighterCategoryStoryOpponent) {
        fighter->draw_card_into_hand();
        // Notify and clear the charge even if the draw queue was empty.
        fighter->dispatch_indexed_event_member(CardChargeFullSound);
        fighter->card_gauge = 0;
        update_spirit_recovery(fighter);
        return;
    }
    if (fighter->hand_count >= standard_hand_limit) {
        fighter->card_gauge = 0;
    }

    update_spirit_recovery(fighter);
}

} // namespace th105
