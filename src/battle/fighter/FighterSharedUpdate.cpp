#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/WeatherIds.hpp"
#include <math.h>
#include <stddef.h>
#include "characters/CharacterEx.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);
extern int g_weather;
extern short g_weather_timer;

void CharacterEx::update_shared_state()
{
    if (weather_seal_time > 0 && time_stop == 0) {
        seal_aura_active = 1;
    } else if (seal_aura_duration <= 0) {
        seal_aura_active = 0;
    }

    th105::Character *const peer = attack_state.opponent;
    if (peer->current_action >= FighterSpellActionFirst && peer->current_action <= FighterSpellActionLast)
        opponent_in_spell_action = 1;
    else
        opponent_in_spell_action = 0;

    const short current_health = attack_state.health;
    if (current_health <= 0) {
        skill_and_card_lock_frames = 0;
        weather_seal_time = 0;
        healing_card_frames = 0;
    }
    if (peer->attack_state.health <= 0) {
        skill_and_card_lock_frames = 0;
        weather_seal_time = 0;
    }

    if (current_health <= 0 && fighter_category == FighterCategoryStoryOpponent &&
        current_action >= FighterHitReactionFirst && current_action <= FighterHitReactionLast) {
        set_story_card_banner(0);
        publish_texture_state(0, 0);
    }

    if (healing_card_frames > 0) {
        if (is_in_hit_reaction(this))
            healing_card_frames = 0;

        // Even the frame that cancels the effect still heals and decrements.
        attack_state.health += 4;
        if (attack_state.health >= attack_state.max_health)
            attack_state.health = attack_state.max_health;

        if (healing_card_frames % 15 == 0) {
            emit_effect(
                CommonEffectPowerAuraGreen, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        if (healing_card_frames % 10 == 0) {
            const double y = position_y;
            if (stage_surface_height_at_x(this) >= y) {
                emit_effect(
                    CommonEffectFlashAuraGreen, position_x, position_y, static_cast<unsigned char>(facing), -1);
            }
        }
        --healing_card_frames;
    }

    if (weather_card_drain_active == 1) {
        if (g_weather != WEATHER_NONE) {
            if (g_weather_timer >= 3) {
                g_weather_timer -= 3;
            } else {
                g_weather_timer = 0;
                weather_card_drain_active = 0;
            }
        } else {
            weather_card_drain_active = 0;
        }
    }

    if (limit >= 100 && limit_effect_shown == 0) {
        const float burst_y = static_cast<float>(position_y + 100.0);
        emit_effect(
            CommonEffectComboLimit, position_x, burst_y, static_cast<unsigned char>(facing), -1);
        const float ring_y = static_cast<float>(position_y + 100.0);
        emit_effect(
            CommonEffectComboLimitB, position_x, ring_y, static_cast<unsigned char>(facing), -1);
        limit_effect_shown = 1;
    }

    if ((current_action < FighterHitReactionFirst || current_action > FighterHitReactionLast) && hit_exchange_hold_frames <= 0)
        limit_effect_shown = 0;

    float zero = 0.0f;
    if (seal_aura_active) {
        if (seal_aura_duration > 0)
            --seal_aura_duration;
        else
            seal_aura_active = 0;

        if (seal_aura_period <= 0) {
            seal_aura_period = selector_random_roll(60) + 60;

            float parameters[3];
            parameters[0] = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(360)));
            parameters[1] = static_cast<float>(
                static_cast<double>(static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(60)))) +
                90.0);
            parameters[2] = 0.0f;

            const float vertical_offset = static_cast<float>(
                25.0 - static_cast<double>(static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(50)))));
            spawn_owned_object_via_manager(
                FighterObjectParticle,
                static_cast<float>(
                    static_cast<double>(static_cast<float>(
                        static_cast<unsigned int>(selector_random_roll(100))) + position_x) -
                    50.0),
                vertical_offset + position_y,
                static_cast<unsigned char>(facing),
                static_cast<unsigned char>(
                    1 - 2 * (vertical_offset >= 0.0f)),
                parameters,
                3);
            zero = 0.0f;
                } else {
            --seal_aura_period;
                }
    }

    const int weather_id = weather;
    attack_state.skill_index = -1;

    if (weather_id != WEATHER_BLUE_SKY || weather_seal_time > 0) {
        skill_cancel_blocked_0 = 1;
        skill_cancel_blocked_1 = 1;
        skill_cancel_blocked_2 = 1;
        skill_cancel_blocked_3 = 1;
        skill_cancel_blocked_4 = 1;
    }

    card_gain_multiplier = 1.0f;
    wrong_stance_guard_crush = 0;
    attack_multiplier = 1.0f;
    force_max_skill_levels = 0;
    damage_taken_multiplier = 1.0f;
    first_hit_counter_window = 0;
    hail_damage_multiplier = 1.0f;
    hide_card_hand = 0;
    drizzle_damage_multiplier = 1.0f;
    guard_disabled_time = 0;
    hit_reaction_gain_scale = 1.0f;
    damage_heal_fraction = zero;
    card_gauge_drain_fraction = zero;

    if (weather_seal_time != 0)
        return;

    switch (weather_id) {
    case WEATHER_DRIZZLE:
        drizzle_damage_multiplier = 1.25f;
        return;

    case WEATHER_CLOUDY:
        card_gain_multiplier = 2.0f;
        return;

    case WEATHER_BLUE_SKY:
        if (current_action <= FighterSkillActionFirst - 1 || current_action >= FighterSpellActionFirst) {
            skill_cancel_blocked_0 = 0;
            skill_cancel_blocked_1 = 0;
            skill_cancel_blocked_2 = 0;
            skill_cancel_blocked_3 = 0;
            skill_cancel_blocked_4 = 0;
        }
        return;

    case WEATHER_HAIL:
        hail_damage_multiplier = 1.25f;
        return;

    case WEATHER_HEAVY_FOG:
        damage_heal_fraction = 0.5f;
        return;

    case WEATHER_SNOW:
        card_gauge_drain_fraction = 0.5f;
        return;

    case WEATHER_SUNSHOWER:
        wrong_stance_guard_crush = 1;
        return;

    case WEATHER_SPRINKLE:
        force_max_skill_levels = 1;
        return;

    case WEATHER_FIRST_HIT_BOOST:
        first_hit_counter_window = 1;
        return;

    case WEATHER_MOUNTAIN_VAPOR:
        hide_card_hand = 1;
        return;

    case WEATHER_RIVER_MIST:
        if (current_action <= FighterSkillActionLast &&
            (current_action <= FighterHeldDazed - 1 || current_action >= FighterHeldRangeEnd)) {
            th105::Character *const peer = attack_state.opponent;
            const float delta_x = peer->position_x - position_x;
            const float absolute_delta_x = static_cast<float>(fabs(delta_x));
            float adjustment = static_cast<float>(
                (absolute_delta_x - 480.0) * 0.009999999776482582);
            if (adjustment > 3.0f)
                adjustment = 3.0f;
            else if (adjustment < -3.0f)
                adjustment = -3.0f;

            // River Mist writes the peer's slot because this fighter will read it.
            peer->outgoing_push_x =
                ((peer->position_x < position_x && facing == 1) ||
                 (peer->position_x > position_x && facing == -1))
                    ? peer->outgoing_push_x - adjustment
                    : adjustment;
        }
        return;

    case WEATHER_TYPHOON:
        hit_reaction_gain_scale = zero;
        guard_disabled_time = 1;
        return;

    default:
        return;
    }
}

} // namespace th105
