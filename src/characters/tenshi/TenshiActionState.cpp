#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <cmath>
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/info/InfoManager.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "engine/BattleMath.hpp"
#include "audio/BgmTransition.hpp"
#include "audio/BgmPlayback.hpp"
#include <math.h>
#include <stddef.h>
#include "battle/spell/Spell.hpp"
#include <deque>
#include "characters/AnimationSequenceVirtuals.hpp"
#include "battle/BattleState.hpp"
#include "characters/ObjectScriptMacros.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/tenshi/TenshiActions.hpp"

using namespace th105;

// 0x0063D3E0: per-frame behaviour of Tenshi's current action.
__forceinline void Tenshi::idle_motion()
{
    if (!carry_dash_momentum)
        zero_velocity_acceleration();
    else {
        if (velocity_x > 0.0f) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
        if (velocity_x < 0.0f) {
            velocity_x = velocity_x + 0.5;
            if (velocity_x > 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
    }
}

__forceinline void Tenshi::dash_dust(bool reverse)
{
    double base = position_x + 50.0;
    emit_effect(CommonEffectDashLineAlternate, base - static_cast<float>(mt19937_next_u32() % 100u),
                (mt19937_next_u32() % 200u) + position_y,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
}

__forceinline void Tenshi::dash_effects(bool reverse, double height, bool ahead)
{
    emit_effect(
        CommonEffectDashRing,
        ahead ? 80 * static_cast<signed char>(reverse ? static_cast<unsigned char>(-facing)
                                                      : static_cast<unsigned char>(facing)) +
                    position_x
              : position_x,
        position_y + height,
        reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
    emit_effect(CommonEffectDashBurst, position_x, position_y + height,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
    dispatch_indexed_event_member(SystemSoundDash);
}

__forceinline void Tenshi::ground_face()
{
    if (position_x > attack_state.opponent->position_x)
        facing = -1;
    if (position_x < attack_state.opponent->position_x)
        facing = 1;
}

__forceinline void Tenshi::recover_air_sequence()
{
    position_y = stage_surface_height_at_x(this);
    zero_velocity_acceleration();
    select_sequence(2);
}

__forceinline void Tenshi::aim(float low, float high)
{
    float dx = (attack_state.opponent->position_x - position_x) * facing;
    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx);
    if (angle_2 < low)
        angle_2 = low;
    if (angle_2 > high)
        angle_2 = high;
}

__forceinline void Tenshi::spawn_object_ring(double height)
{
    float packet[4];
    for (float n = 0.0f; n < 10.0f; n = n + 1.0) {
        packet[3] = n * 36.0 + 18.0;
        packet[0] = packet[3] + 90.0;
        packet[1] = 15.0f;
        packet[2] = 0.0f;
        {
            spawn_owned_object_via_manager(
                TenshiObjectShotC,
                lookup_orientation_cosine_quantized_abs(-packet[3]) * 80.0 * facing + position_x,
                lookup_orientation_sine_quantized_abs(-packet[3]) * 80.0 + position_y + height,
                facing, 1, packet, 3);
        }
        packet[2] = 2.0f;
        {
            spawn_owned_object_via_manager(
                TenshiObjectShotC,
                lookup_orientation_cosine_quantized_abs(-packet[3]) * 80.0 * facing + position_x,
                lookup_orientation_sine_quantized_abs(-packet[3]) * 80.0 + position_y + height,
                facing, 1, packet, 3);
        }
    }
}

__forceinline void Tenshi::spawn_vertical_pair()
{
    float packet[3] = {0.0f, 1.0f, 1.0f};
    spawn_owned_object_via_manager(TenshiObjectHeavenEarthPress, position_x, position_y + 200.0,
                                   facing, 1, packet, 3);
    packet[1] = -1.0f;
    packet[2] = 1.0f;
    spawn_owned_object_via_manager(TenshiObjectHeavenEarthPress, position_x, position_y - 100.0,
                                   facing, 1, packet, 3);
    consume_spirit(200, 120);
    charge_card_gauge(50);
}

__forceinline void Tenshi::burst_hisou_no_ken_b(int offset, float mode)
{
    float packet[3] = {0.0f, 20.0f, mode};
    for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
        packet[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + n * 45.0;
        if (packet[0] >= 0.0f && packet[0] <= 180.0f) {
            int direction = static_cast<unsigned char>(facing);
            float y = position_y;
            float x = offset * static_cast<signed char>(direction) + position_x;
            spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, x, y, direction, 1, packet, 3);
        } else {
            int direction = static_cast<unsigned char>(facing);
            float y = position_y;
            float x = offset * static_cast<signed char>(direction) + position_x;
            spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, x, y, direction, -1, packet, 3);
        }
    }
}

__forceinline void Tenshi::dash_hisou_no_ken_a()
{
    float packet[3];
    packet[0] = static_cast<unsigned>(selector_random_roll(360));
    packet[1] = static_cast<unsigned>(selector_random_roll(6));
    packet[2] = 0.0f;
    int direction = static_cast<unsigned char>(facing);
    float y = position_y + 112.0;
    float x = 36 * static_cast<signed char>(direction) + position_x;
    spawn_owned_object_via_manager(TenshiObjectHisouNoKenA, x, y, direction, -1, packet, 3);
}

__forceinline void Tenshi::spell_flash(int xoff, double yoff, int outcome)
{
    pending_time_stop = 40;
    dispatch_indexed_event_member(SystemSoundSpellDeclare);
    emit_effect(CommonEffectSpellCall,
                xoff == 0 ? position_x
                          : (xoff < 0 ? position_x - (-xoff * facing) : xoff * facing + position_x),
                position_y + yoff, facing, 1);
    dispatch_indexed_sequence_window(0, outcome, 60);
    advance_secondary_event_effect_cycle();
}

__forceinline void Tenshi::burst_payload(float *packet, float count, double step, int xoff,
                                         double yoff, bool surface, int object)
{
    for (float n = 0.0f; n < count; n = n + 1.0) {
        packet[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + n * step;
        if (packet[0] >= 0.0f && packet[0] <= 180.0f) {
            int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                object, xoff == 0 ? position_x : static_cast<float>(xoff * facing + position_x),
                surface ? stage_surface_height_at_x(this)
                        : (yoff == 0.0 ? position_y : static_cast<float>(position_y + yoff)),
                direction, 1, packet, 3);
        } else {
            int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                object, xoff == 0 ? position_x : static_cast<float>(xoff * facing + position_x),
                surface ? stage_surface_height_at_x(this)
                        : (yoff == 0.0 ? position_y : static_cast<float>(position_y + yoff)),
                direction, -1, packet, 3);
        }
    }
}

__forceinline void Tenshi::smoke_b_pair()
{
    emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
    emit_effect(CommonEffectSmokeB, position_x, position_y, -facing, -1);
}

__forceinline short Tenshi::card()
{
    return hand[0].record_id;
}

void Tenshi::update_action()
{
    default_center_x = 0;
    default_center_y = 95;
    orbiter_release_command = ORBITER_HOLD;
    if (orbiter_window_ticks > 0)
        --orbiter_window_ticks;
    if (armor_buff_frames > 0) {
        --armor_buff_frames;
        hit_reaction_gain_scale = 0.0f;
        damage_taken_multiplier = damage_taken_multiplier * 0.75;
        guard_disabled_time = 1;
    }
    if ((current_action >= FighterHitReactionFirst && current_action <= FighterHitReactionLast) ||
        held_orbiter_count <= 0 || attack_state.opponent->attack_state.health <= 0)
        orbiter_window_ticks = 0;
    if (attack_state.health <= 0 || attack_state.opponent->attack_state.health <= 0)
        armor_buff_frames = 0;
    if (current_action >= FighterSpellActionFirst && current_action <= FighterSpellActionLast &&
        (current_action != TenshiSpellMunenMusou || sequence_index < 1))
        armor_buff_frames = 0;
    if (attack_state.health <= 0 && fighter_category == FighterCategoryStoryOpponent &&
        current_action >= FighterAirHit && current_action <= FighterHitReactionLast) {
        if (hand_count > 0 && (card() <= 15 || card() >= 248))
            announce_weather(WEATHER_NONE);
        terrain_targets_active = 0;
    }
    if (fighter_category == FighterCategoryStoryOpponent && hand_count == 1 &&
        finale_intro_state == FINALE_INTRO_NOT_SPAWNED && attack_state.health <= 0) {
        if (card() >= 16 && card() <= 19) {
            finale_intro_state = FINALE_INTRO_FALLING;
            float payload[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(FINALE_INTRO_EFFECT, position_x, position_y + 100.0,
                                           facing, 1, payload, 3);
            set_bgm_volume(2000, 0);
        }
    }
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 94.0, facing, 1, 0, 0);
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 60.0, facing, 1, 0, 0);
        if (current_action == FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 100.0, facing, 1, 0, 0);
    }
    if (attack_state.hit_stop || attack_state.opponent->time_stop)
        return;
    switch (current_action) {
    // The entry guards re-read after each callback.
    case FighterStand:
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f)
            carry_dash_momentum = 0;
        idle_motion();
        break;
    case FighterCrouchDown:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_frame_and_dispatch() && frame_index == 0)
            set_action(FighterCrouch);
        return;
    case FighterCrouch:
        resolve_stage_surface_landing_transition();
        idle_motion();
        break;
    case FighterStandUp:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_frame_and_dispatch() && frame_index == 0)
            set_action(FighterStand);
        return;
    case FighterWalkForward:
        resolve_stage_surface_landing_transition();
        velocity_x = 4.5f;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.5f;
        break;
    case FighterNeutralJump:
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 0.0f;
            velocity_y = 16.5f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterForwardJump:
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 6.0f;
            velocity_y = 16.5f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterBackwardJump:
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = -6.0f;
            velocity_y = 16.5f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterFall:
        if (acceleration_y == 0.0f)
            acceleration_y = 0.6f;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        break;
    case FighterLand:
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_frame_and_dispatch()) {
            if (input_vertical == 0)
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;
    case FighterDefeated:
        resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            if (color_alpha > 3)
                color_alpha -= 3;
            else
                color_alpha = 0;
        }
        if (sequence_index == 4 && finale_intro_state == FINALE_INTRO_LANDED) {
            if (++count_0 == 300) {
                start_scene_fade_in(0xffffffffu, 20);
                publish_battle_layout_scalar(10.0f);
                dispatch_character_wave_handle(54);
                count_0 = 0;
                float payload[3] = {0.0f, 0.0f, 0.0f};
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    payload[2] = n;
                    spawn_owned_object_via_manager(FINALE_TERRAIN_SEGMENT, n * 160.0 + 80.0, 0.0f,
                                                   1, -1, payload, 3);
                }
                next_sequence_block();
                count_0 = 0;
            }
            if (count_0 >= 280) {
                state_1 = 3;
                dispatch_character_wave_handle(56);
            } else if (count_0 >= 180) {
                if (count_0 % 10 == 0) {
                    dispatch_character_wave_handle(18);
                    publish_battle_layout_scalar(4.0f);
                }
                state_1 = 2;
            } else if (count_0 >= 60) {
                if (count_0 % 10 == 0) {
                    dispatch_character_wave_handle(18);
                    publish_battle_layout_scalar(2.0f);
                }
                state_1 = 1;
            }
        }
        if (sequence_index == 5) {
            if (count_0 % 10 == 0)
                publish_battle_layout_scalar(10.0f);
            ++count_0;
            int i = 0;
            float *position = &terrain_segment_heights[0];
            for (; i < 8; ++i, ++position) {
                *position = *position + 40.0;
                if (*position >= 1000.0f) {
                    set_action(TenshiScarletWeatherRhapsodyTerrainStage);
                    change_stage(6, 0);
                    attack_state.opponent->position_x = 480.0f;
                    attack_state.opponent->position_y =
                        stage_surface_height_at_x(attack_state.opponent);
                    attack_state.opponent->facing = 1;
                    attack_state.opponent->zero_velocity_acceleration();
                    attack_state.opponent->set_action(FighterStand);
                    position_y = stage_surface_height_at_x(this) + 150.0;
                    facing = -1;
                    position_x = 800.0f;
                    zero_velocity_acceleration();
                    return;
                }
            }
        }
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_START(2)) {
            if (fighter_category == FighterCategoryStoryOpponent && hand_count == 1 &&
                card() >= 16 && card() <= 19)
                select_sequence(4);
            else if (!lost_match) {
                if (hand_count > 0 && fighter_category == FighterCategoryStoryOpponent &&
                    card() >= 248)
                    restore_health_to_max();
                set_action(FighterGetUp);
                defeat_state = FighterDefeatNone;
                phase_ready = 1;
            }
        }
        return;

    case FighterGetUpForward:
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                recover_air_sequence();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == FighterCategoryStoryOpponent) {
                set_action(FighterStoryIdle);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (sequence_index == 2 && frame_index == 2 && !frame_timer)
            ground_face();
        if (sequence_index == 0 && frame_index == 2 && !frame_timer) {
            velocity_y = 6.0f;
            velocity_x = 14.5f;
            acceleration_y = 0.5f;
        }
        return;
    case FighterGetUpBack:
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                recover_air_sequence();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == FighterCategoryStoryOpponent) {
                set_action(FighterStoryIdle);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (sequence_index == 2 && frame_index == 2 && !frame_timer)
            ground_face();
        if (sequence_index == 0 && frame_index == 2 && !frame_timer) {
            velocity_y = 6.0f;
            velocity_x = -14.5f;
            acceleration_y = 0.5f;
        }
        return;
    case FighterGetUp:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            if (fighter_category == FighterCategoryStoryOpponent) {
                set_action(FighterStoryIdle);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (sequence_index == 0 && frame_index == 10 && !frame_timer)
            ground_face();
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            if (input_vertical < 0) {
                if (input_horizontal * facing > 0)
                    set_action(FighterDashHighJumpForward);
                else
                    set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 5) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 4 && !frame_timer) {
            velocity_x = 11.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundDashBack:
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = velocity_x + 1.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (AT_SEQUENCE_START(1)) {
            velocity_x = -12.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirDashForward:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0)
            dash_dust(false);
        advance_frame_and_dispatch();
        if (sequence_index == 0 && !frame_timer && frame_index == 3) {
            work_short_0 = 0;
            velocity_x = 11.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(false, 110.0, true);
        }
        if (AT_SEQUENCE_START(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterAirDashBack:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index < 3 && sequence_time % 5 == 0)
            dash_dust(true);
        advance_frame_and_dispatch();
        if (sequence_time == 0) {
            if (!frame_timer && !frame_index && sequence_index == 1) {
                velocity_x = -11.0f;
                velocity_y = 4.0f;
                acceleration_y = 0.5f;
                dash_effects(true, 120.0, false);
            }
            if (AT_SEQUENCE_START(2))
                face_opponent_and_flip_horizontal_velocity();
        }
        return;
    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.5;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    case FighterHighJumpNeutral: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        {
            velocity_x = 0.0f;
            velocity_y = 22.5f;
            acceleration_y = 0.85f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterHighJumpForward: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        {
            velocity_x = 10.0f;
            velocity_y = 18.0f;
            acceleration_y = 0.85f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterHighJumpBack: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        {
            velocity_x = -10.0f;
            velocity_y = 18.0f;
            acceleration_y = 0.85f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterDashHighJump: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        {
            velocity_x = 3.0f;
            velocity_y = 22.5f;
            acceleration_y = 0.85f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterDashHighJumpForward: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        {
            velocity_x = 10.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterFlight: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0) {
            if (frame_timer == 0 && frame_index == 0 && sequence_index == 1)
                dispatch_indexed_event_member(SystemSoundDash);
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
                set_action(FighterFall);
                return;
            }
        }
        if (input_vertical > 0) {
            if (facing * input_horizontal > 0)
                heading_1 = -45;
            else if (facing * input_horizontal < 0)
                heading_1 = -135;
            else
                heading_1 = -90;
        } else if (input_vertical < 0) {
            if (facing * input_horizontal > 0)
                heading_1 = 45;
            else if (facing * input_horizontal < 0)
                heading_1 = 135;
            else
                heading_1 = 90;
        } else {
            if (facing * input_horizontal > 0)
                heading_1 = 0;
            else if (facing * input_horizontal < 0)
                heading_1 = 180;
        }
        if (sequence_index == 5 || sequence_index == 6)
            velocity_y -= acceleration_y;
        if (sequence_index > 0 && sequence_index < 5) {
            ++count_3;
            turn_2 = heading_1 - (static_cast<int>(angle_1));
            if (turn_2 > 180)
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 + 1.5;
                else
                    angle_1 = angle_1 + 0.5;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 - 1.5;
                else
                    angle_1 = angle_1 - 0.5;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0 && velocity_y > 0.0)
                velocity_y = 0.0f;
            speed_0 = speed_0 + 0.3f;
            if (speed_0 > 12.0f)
                speed_0 = 12.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(5, 1);
            else
                consume_spirit(10, 1);
            rotation_z = -angle_1;
            if (velocity_x < 0.0)
                rotation_z = 180.0 - angle_1;
            if (velocity_x < 0.0 && sequence_index == 1)
                select_sequence(3);
            if (velocity_x >= 0.0 && sequence_index == 3)
                select_sequence(1);
            if (velocity_x < 0.0 && sequence_index == 2)
                select_sequence(4);
            if (velocity_x >= 0.0 && sequence_index == 4)
                select_sequence(2);
            if (sequence_time % 5 == 1) {
                emit_effect(
                    CommonEffectDashRing,
                    lookup_orientation_cosine_quantized_abs(angle_1) * 100.0 * facing + position_x,
                    lookup_orientation_sine_quantized_abs(angle_1) * 100.0 + position_y + 100.0,
                    facing, 1);
            }
            if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                    reset_transform();
                    if (sequence_index == 1 || sequence_index == 2) {
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(6);
                            } else
                                select_sequence(5);
                        } else {
                            if (position_x < attack_state.opponent->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(6);
                            } else
                                select_sequence(5);
                        }
                    }
                    if (sequence_index == 3 || sequence_index == 4) {
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(5);
                            } else
                                select_sequence(6);
                            return;
                        }
                        if (position_x < attack_state.opponent->position_x) {
                            facing = -facing;
                            velocity_x = -velocity_x;
                            select_sequence(5);
                        } else
                            select_sequence(6);
                    }
                    return;
                }
            }
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            if (sequence_index < 5) {
                reset_transform();
                set_action(FighterFlightLanding);
            } else {
                set_action(FighterLand);
                zero_velocity_acceleration();
            }
        }
        return;
    }
    case FighterFlightLanding:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            velocity_x = velocity_x - 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x = velocity_x + 0.75;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case FighterBorderEscapeJump: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 0.0f;
            velocity_y = 22.5f;
            acceleration_y = 0.85f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterBorderEscapeJumpForward: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 10.0f;
            velocity_y = 18.0f;
            acceleration_y = 0.85f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterBorderEscapeJumpBack: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = -10.0f;
            velocity_y = 18.0f;
            acceleration_y = 0.85f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }

        return;
    }
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 11) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 5 && !frame_timer) {
            velocity_x = 5.5f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundBorderEscapeBack:
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = velocity_x + 1.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (AT_SEQUENCE_START(1)) {
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.3f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirBorderEscapeBack:
        if (sequence_index >= 1)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index >= 2 && sequence_time % 5 == 0)
            dash_dust(true);
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (sequence_time == 0) {
            if (!frame_timer && !frame_index && sequence_index == 1) {
                velocity_x = -11.0f;
                velocity_y = 4.0f;
                acceleration_y = 0.5f;
                dash_effects(true, 120.0, false);
            }
            if (AT_SEQUENCE_START(2))
                face_opponent_and_flip_horizontal_velocity();
        }
        return;
    case FighterAirBorderEscapeForward:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0)
            dash_dust(false);
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (sequence_index == 0 && !frame_timer && frame_index == 3) {
            work_short_0 = 0;
            velocity_x = 11.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(false, 110.0, true);
        }
        if (AT_SEQUENCE_START(2))
            face_opponent_and_flip_horizontal_velocity();
        return;

    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (!try_directional_high_jump(0)) {
            if (carry_dash_momentum) {
                velocity_x = velocity_x - 0.5;
                if (velocity_x < 0.0f) {
                    velocity_x = 0.0f;
                    carry_dash_momentum = 0;
                }
            }
            if (advance_frame_and_dispatch())
                set_action(FighterStand);
            if (!frame_timer && frame_index == 3) {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index != 0)
            return;
        if (!frame_timer) {
            if (frame_index == 4) {
                velocity_x = 15.0f;
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 5)
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        if (frame_index > 3) {
            velocity_x = velocity_x - 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        return;
    case FighterAttack6A:
        if ((sequence_index == 0 && (frame_index <= 3 || frame_index >= 8)) || sequence_index == 1)
            resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0) {
            if (!frame_timer && frame_index == 2 && button_held) {
                next_sequence_block();
                int direction = static_cast<unsigned char>(facing);
                float y = position_y + 140.0;
                float x = position_x - (65 * static_cast<signed char>(direction));
                emit_effect(CommonEffectShockwave, x, y, direction, 1);
                return;
            }
            if (frame_index >= 7) {
                velocity_x = velocity_x - 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (!frame_timer) {
                if (frame_index == 4) {
                    velocity_x = 10.0f;
                    carry_dash_momentum = 0;
                }
                if (!frame_timer && frame_index == 7)
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
            }
        }
        if (sequence_index == 1) {
            if (frame_index >= 3) {
                velocity_x = velocity_x - 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (!frame_timer && frame_index == 2) {
                velocity_x = 20.0f;
                carry_dash_momentum = 0;
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            }
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (!try_directional_high_jump(0)) {
            if (carry_dash_momentum > 0) {
                velocity_x = velocity_x - 0.6f;
                if (velocity_x < 0.0f) {
                    velocity_x = 0.0f;
                    carry_dash_momentum = 0;
                }
            }
            if (advance_frame_and_dispatch())
                set_action(FighterCrouch);
            if (!frame_timer && frame_index == 2)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (velocity_x > 0.0f) {
            velocity_x = velocity_x - 2.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index != 0)
            return;
        if (!frame_timer && frame_index == 3)
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        if (!frame_timer && frame_index == 4)
            velocity_x = 5.0f;
        if (frame_index >= 4) {
            velocity_x = velocity_x - 0.2f;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (!try_directional_high_jump(1)) {
            if (frame_index > 4) {
                velocity_x = velocity_x - 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (advance_frame_and_dispatch())
                set_action(FighterStand);
            if (!frame_timer && frame_index == 3)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
        return;
    case FighterAirAttackA:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 2)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
    case FighterAirAttack6A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 0 && frame_index >= 3) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 2.0f)
                velocity_x = 2.0f;
            if (frame_index <= 6 && count_0 > 0) {
                if (count_0 % 10 == 1)
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                ++count_0;
            }
            if (frame_index <= 8 && velocity_y <= -3.0f)
                velocity_y = -3.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0 && !frame_timer && frame_index == 3) {
            float payload[4] = {0.0f, 150.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y, facing,
                                           1, payload, 4);
            payload[0] = 120.0f;
            spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y, facing,
                                           1, payload, 4);
            payload[0] = 240.0f;
            spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y, facing,
                                           1, payload, 4);
            velocity_x = 15.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.5f;
            count_0 = 1;
        }
        return;
    case FighterAirAttack2A:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_a)
            button_held = 0;
        if (sequence_index == 1 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            next_sequence_block();
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            publish_battle_layout_scalar(5.0f);
            float payload[3] = {0.0f, 20.0f, 1.0f};
            for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                payload[0] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + n * 45.0;
                if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                    spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y,
                                                   facing, 1, payload, 3);
                else
                    spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y,
                                                   facing, -1, payload, 3);
            }
            dispatch_character_wave_handle(2);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 0.0f;
            velocity_y = -25.0f;
        }
        return;
    case FighterAirAttack8A:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (sequence_index == 0 && !frame_timer && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            velocity_y = 8.5f;
            acceleration_y = 0.5f;
        }
        return;
    case FighterAirDiveAttack:
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (sequence_index == 1 && !frame_timer && !frame_index &&
            attack_state.remaining_hits > 0) {
            attack_state.collision_result = 0;
            dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
        return;

    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if (!try_directional_high_jump(0)) {
            if (frame_index >= 2) {
                velocity_x = velocity_x - 3.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (advance_frame_and_dispatch())
                set_action(FighterStand);
            if (!frame_timer) {
                if (frame_index == 1)
                    dispatch_indexed_event_member(SystemSoundSwingMedium);
                if (!frame_timer && frame_index == 2) {
                    velocity_x = 15.0f;
                    carry_dash_momentum = 0;
                }
            }
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (!try_directional_high_jump(1)) {
            if (frame_index >= 3) {
                velocity_x = velocity_x - 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (advance_frame_and_dispatch())
                set_action(FighterStand);
            if (!frame_timer) {
                if (frame_index == 3) {
                    velocity_x = 15.0f;
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    carry_dash_momentum = 0;
                }
                if (!frame_timer && frame_index == 5)
                    velocity_x = 0.0f;
            }
        }
        return;
    case FighterShotB:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            aim(-20.0f, 20.0f);
            flag_0 = 1;
            float packet[3] = {angle_2, 17.5f, 4.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 110.0;
            float x = 50 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectShotB, x, y, direction, 1, packet, 3);
            charge_card_gauge(30);
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(0);
            consume_spirit(200, 45);
        }
        return;
    case FighterShot6B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            aim(-20.0f, 20.0f);
            flag_0 = 1;
            float packet[3] = {angle_2, 17.5f, 4.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 110.0;
            float x = 50 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectShotB, x, y, direction, 1, packet, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(0);
            consume_spirit(200, 45);
            charge_card_gauge(30);
        }
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 3) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            aim(-70.0f, -45.0f);
            flag_0 = 1;
            float packet[3] = {angle_2, 17.5f, 4.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 50.0;
            float x = 70 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectShotB, x, y, direction, 1, packet, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(0);
            consume_spirit(200, 45);
            charge_card_gauge(30);
        }
        return;
    case FighterAirShotB: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0 && !frame_timer) {
            if (frame_index == 6) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                aim(-10.0f, 10.0f);
                float packet[3] = {angle_2, 17.5f, 4.0f};
                int direction = static_cast<unsigned char>(facing);
                float y = position_y + 115.0;
                float x =
                    70 * static_cast<signed char>(direction) + static_cast<double>(position_x);
                spawn_owned_object_via_manager(TenshiObjectShotB, x, y, direction, 1, packet, 3);
                dispatch_character_wave_handle(0);
                consume_spirit(200, 45);
                charge_card_gauge(30);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.5f;
        }

        return;
    }
    case FighterAirShot6B: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0 && !frame_timer) {
            if (frame_index == 6) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                aim(-20.0f, 20.0f);
                float packet[3] = {angle_2, 17.5f, 4.0f};
                int direction = static_cast<unsigned char>(facing);
                float y = position_y + 115.0;
                float x =
                    70 * static_cast<signed char>(direction) + static_cast<double>(position_x);
                spawn_owned_object_via_manager(TenshiObjectShotB, x, y, direction, 1, packet, 3);
                dispatch_character_wave_handle(0);
                consume_spirit(200, 45);
                charge_card_gauge(30);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.5f;
        }

        return;
    }
    case FighterAirShot2B: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0 && !frame_timer) {
            if (frame_index == 6) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                aim(25.0f, 45.0f);
                float packet[3] = {angle_2, 17.5f, 4.0f};
                int direction = static_cast<unsigned char>(facing);
                float y = position_y + 115.0;
                float x =
                    70 * static_cast<signed char>(direction) + static_cast<double>(position_x);
                spawn_owned_object_via_manager(TenshiObjectShotB, x, y, direction, 1, packet, 3);
                dispatch_character_wave_handle(0);
                consume_spirit(200, 45);
                charge_card_gauge(30);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.5f;
        }

        return;
    }
    case FighterDashShotB:
        resolve_stage_surface_landing_transition();
        if (sequence_index == 3)
            velocity_x = velocity_x - 0.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (sequence_index == 1 || sequence_index == 2) {
            if (sequence_time % 14 == 0)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
            ++count_0;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((sequence_index == 1 || sequence_index == 2) &&
            (frame_index == 0 || frame_index == 4) && !frame_timer)
            attack_state.collision_result = 0;
        return;
    case FighterAirShot4B:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        return;
    case FighterShotC:
        resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 && sequence_time >= 16) ||
            (sequence_index == 2 && sequence_time >= 20)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {-10.0f, 20.0f, 4.0f};
            int direction = facing;
            float y = position_y + 115.0;
            float x = 70 * facing + position_x;
            spawn_owned_object_via_manager(TenshiObjectShotC, x, y, direction, 1, packet, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        return;
    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 && sequence_time >= 16) ||
            (sequence_index == 2 && sequence_time >= 20)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {-10.0f, 20.0f, 4.0f};
            int direction = facing;
            float y = position_y + 115.0;
            float x = 70 * facing + position_x;
            spawn_owned_object_via_manager(TenshiObjectShotC, x, y, direction, 1, packet, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        return;
    case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (!sequence_index && !frame_timer && frame_index == 6) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            spawn_object_ring(100.0);
            attack_state.owner_fighter->dispatch_character_wave_handle(1);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        return;
    case FighterAirShotC: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 && sequence_time >= 16) ||
            (sequence_index == 2 && sequence_time >= 20)) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(4)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 8) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {-10.0f, 20.0f, 4.0f};
            int direction = facing;
            float y = position_y + 115.0;
            float x = 70 * facing + position_x;
            spawn_owned_object_via_manager(TenshiObjectShotC, x, y, direction, 1, packet, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 2)
            acceleration_y = 0.5f;

        return;
    }
    case FighterAirShot6C: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 && sequence_time >= 16) ||
            (sequence_index == 2 && sequence_time >= 20)) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(4)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 8) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {-10.0f, 20.0f, 4.0f};
            int direction = facing;
            float y = position_y + 115.0;
            float x = 70 * facing + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectShotC, x, y, direction, 1, packet, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 2)
            acceleration_y = 0.5f;

        return;
    }
    case FighterAirShot2C:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (sequence_index < 1 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(1);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 6) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                spawn_object_ring(120.0);
                attack_state.owner_fighter->dispatch_character_wave_handle(1);
                consume_spirit(200, 60);
                charge_card_gauge(50);
            }
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
    case FighterDashShotC:
        resolve_stage_surface_landing_transition();
        if (frame_index >= 5)
            velocity_x = velocity_x - 0.4f;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 4) {
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            carry_dash_momentum = 0;
        }
        return;
    case TenshiSkillKongiNoKen: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index || frame_timer || frame_index != 10)
            return;
        float packet[3] = {0.0f, 15.0f, 0.0f};
        spawn_owned_object_via_manager(TenshiObjectKongiNoKen, position_x, position_y, facing, 1,
                                       packet, 3);
        spawn_owned_object_via_manager(TenshiObjectKongiNoKen, position_x, position_y, -facing, 1,
                                       packet, 3);
        emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        emit_effect(CommonEffectSmokeB, position_x, position_y, -facing, -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        publish_battle_layout_scalar(10.0f);
        return;
    }
    case TenshiSkillKongiNoKen + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index || frame_timer || frame_index != 10)
            return;
        float packet[3] = {0.0f, 30.0f, 0.0f};
        spawn_owned_object_via_manager(TenshiObjectKongiNoKen, position_x, position_y, facing, 1,
                                       packet, 3);
        spawn_owned_object_via_manager(TenshiObjectKongiNoKen, position_x, position_y, -facing, 1,
                                       packet, 3);
        emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        emit_effect(CommonEffectSmokeB, position_x, position_y, -facing, -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        publish_battle_layout_scalar(10.0f);
        return;
    }

    case TenshiSkillSixQuakes:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index || frame_timer || frame_index != 10)
            return;
        {
            float packet[3];
            double peer_y = attack_state.opponent->position_y;
            if (stage_surface_height_at_x(attack_state.opponent) >= peer_y) {
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 6.0f;
                spawn_owned_object_via_manager(
                    TenshiObjectSixQuakes, attack_state.opponent->position_x,
                    attack_state.opponent->position_y, facing, 1, packet, 3);
            }
            for (float n = 0.0f; n < 22.0f; n = n + 1.0) {
                packet[0] = static_cast<unsigned>(selector_random_roll(360));
                packet[1] = 20.0f;
                packet[2] = 5.0f;
                spawn_owned_object_via_manager(
                    TenshiObjectSixQuakes,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + n * 60.0,
                    20.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(40))),
                    facing, 1, packet, 3);
            }
            for (float n = 0.0f; n < 14.0f; n = n + 1.0) {
                packet[0] =
                    -static_cast<float>(static_cast<unsigned>(selector_random_roll(90))) - 45.0;
                packet[1] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) + 5.0;
                packet[2] = 2.0f;
                spawn_owned_object_via_manager(
                    TenshiObjectSixQuakes,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) + n * 90.0,
                    20.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(40))),
                    facing, 1, packet, 3);
            }
            for (float n = 0.0f; n < 10.0f; n = n + 1.0) {
                packet[0] =
                    -static_cast<float>(static_cast<unsigned>(selector_random_roll(90))) - 45.0;
                packet[1] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 4.0;
                packet[2] = 3.0f;
                spawn_owned_object_via_manager(
                    TenshiObjectSixQuakes,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) +
                        n * 120.0,
                    20.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(40))),
                    facing, 1, packet, 3);
            }
            for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                packet[0] =
                    -static_cast<float>(static_cast<unsigned>(selector_random_roll(90))) - 45.0;
                packet[1] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(6))) + 3.0;
                packet[2] = 4.0f;
                spawn_owned_object_via_manager(
                    TenshiObjectSixQuakes,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(120))) +
                        n * 160.0,
                    20.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(40))),
                    facing, 1, packet, 3);
            }
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            emit_effect(CommonEffectSmokeB, position_x, position_y, -facing, -1);
            consume_spirit(200, 120);
            dispatch_character_wave_handle(18);
            charge_card_gauge(50);
            publish_battle_layout_scalar(10.0f);
        }
        return;
    case TenshiSkillPunishmentPillar:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 6) {
            float packet[3] = {90.0f, 30.0f, 0.0f};
            spawn_owned_object_via_manager(TenshiObjectPunishmentPillar,
                                           position_x - (150 * facing), 1000.0f, facing, 1, packet,
                                           3);
            if (skill_levels[TenshiLevelPunishmentPillar] >= 4) {
                int direction = static_cast<unsigned char>(facing);
                float x =
                    150 * static_cast<signed char>(direction) + static_cast<double>(position_x);
                spawn_owned_object_via_manager(TenshiObjectPunishmentPillar, x, 1000.0f, direction,
                                               1, packet, 3);
            }
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(11);
        }
        return;
    case TenshiSkillPunishmentPillar + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 6) {
            float packet[3] = {90.0f, 30.0f, 0.0f};
            spawn_owned_object_via_manager(TenshiObjectPunishmentPillar,
                                           (150 * facing) + position_x, 1000.0f, facing, 1, packet,
                                           3);
            if (skill_levels[TenshiLevelPunishmentPillar] >= 4) {
                int direction = static_cast<unsigned char>(facing);
                float x = position_x - (150 * static_cast<signed char>(direction));
                spawn_owned_object_via_manager(TenshiObjectPunishmentPillar, x, 1000.0f, direction,
                                               1, packet, 3);
            }
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(11);
        }
        return;
    case SUMMON_SKILL_ORBITERS:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index != 0)
            return;
        if (!frame_timer && frame_index == 6) {
            float packet[3];
            for (float n = 0.0f; n < 4.0f; n = n + 1.0) {
                packet[0] = -n * 90.0;
                packet[1] = 100.0f;
                packet[2] = ORBITER_ATTACHED;
                spawn_owned_object_via_manager(
                    SKILL_ORBITER,
                    lookup_orientation_cosine_quantized_abs(-packet[0]) * packet[1] * facing +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-packet[0]) * (packet[1] * 0.25) +
                        position_y,
                    facing, 1, packet, 3);
                ++held_orbiter_count;
            }
            orbiter_window_ticks = 60 * (skill_levels[TenshiLevelGuardianKeystone] + 2);
            consume_spirit(200, 45);
            charge_card_gauge(50);
            dispatch_character_wave_handle(16);
        }
        if (frame_index >= 6)
            orbiter_window_ticks = 60 * (skill_levels[TenshiLevelGuardianKeystone] + 2);
        return;
    case RELEASE_ONE_ORBITER:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 6) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            orbiter_release_command = ORBITER_RELEASE_AIMED;
            consume_spirit(200, 45);
            charge_card_gauge(25);
            dispatch_character_wave_handle(11);
        }
        return;
    case RELEASE_ALL_ORBITERS:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 6) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            orbiter_release_command = ORBITER_RELEASE_GROUP;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            dispatch_character_wave_handle(11);
        }
        return;
    case TenshiSkillHisouNoIkou:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            float packet[3] = {-10.0f, 20.0f, 3.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 115.0;
            float x = 70 * static_cast<signed char>(direction) + position_x;
            spawn_owned_object_via_manager(TenshiObjectHisouNoIkou, x, y, direction, 1, packet, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 1 && sequence_time >= 30)
            next_sequence_block();
        else if (sequence_index == 2 && sequence_time >= 30)
            next_sequence_block();
        return;

    case TenshiSkillHisouNoIkou + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            float packet[3] = {-10.0f, 20.0f, 3.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 115.0;
            float x = 70 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectHisouNoIkou, x, y, direction, 1, packet, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 1 && sequence_time >= 30)
            next_sequence_block();
        else if (sequence_index == 2 && sequence_time >= 30)
            next_sequence_block();
        return;
    case TenshiSkillHisouNoIkou + SkillAirborne:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index <= 1 && !input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            dispatch_character_wave_handle(7);
            velocity_x = -4.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.5f;
            attack_state.collision_result = th105::CollisionHitConfirm;
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 62.0;
            float x = 30 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(SKILL_ORBITER, x, y, direction, 1, 0, 0);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case TenshiSkillHeavenEarthPress:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8)
            spawn_vertical_pair();
        if (sequence_index == 1 && sequence_time >= 12 && (sequence_time >= 40 || !button_held)) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            next_sequence_block();
        }
        return;
    case TenshiSkillHeavenEarthPress + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8)
            spawn_vertical_pair();
        if (sequence_index == 1 && sequence_time >= 20 && (sequence_time >= 120 || !button_held)) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            next_sequence_block();
        }
        return;
    case TenshiSkillHeavenEarthPress + SkillAirborne: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (!input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (sequence_index == 3 && frame_index >= 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(4))
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 8)
            spawn_vertical_pair();
        if (sequence_index == 1 && sequence_time >= 12 && (sequence_time >= 40 || !button_held)) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            next_sequence_block();
            return;
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 2)
            acceleration_y = 0.5f;

        return;
    }
    case TenshiSkillHeavenEarthPress + SkillAirborneStrong: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (!input_c)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (sequence_index == 3 && frame_index >= 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(4))
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 8)
            spawn_vertical_pair();
        if (sequence_index == 1 && sequence_time >= 20 && (sequence_time >= 120 || !button_held)) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            next_sequence_block();
            return;
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 2)
            acceleration_y = 0.5f;

        return;
    }
    case TenshiSkillHisouNoKen:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (!input_c)
            button_held = 0;
        if (sequence_index == 2) {
            velocity_x = velocity_x - 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 3) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(3)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 10.0f;
            if (skill_levels[TenshiLevelHisouNoKen] >= 2)
                velocity_x = 11.5f;
            if (skill_levels[TenshiLevelHisouNoKen] >= 4)
                velocity_x = 13.0f;
            dispatch_character_wave_handle(19);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        }
        if (sequence_index == 1) {
            if (skill_levels[TenshiLevelHisouNoKen] >= 4)
                dash_hisou_no_ken_a();
            float delta = position_x - attack_state.opponent->position_x;
            float distance = fabs(static_cast<double>(delta));
            if (distance <= 200.0f) {
                next_sequence_block();
                velocity_x = 25.0f;
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                return;
            }
            if (sequence_time >= 20) {
                select_sequence(3);
                return;
            }
        }
        if (sequence_index == 2 && !frame_timer) {
            if (frame_index == 1)
                dispatch_character_wave_handle(14);
            if (!frame_timer && frame_index == 2 && skill_levels[TenshiLevelHisouNoKen] >= 4) {
                float packet[3];
                packet[1] = 20.0f;
                packet[2] = 3.0f;
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    packet[0] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) +
                        n * 45.0;
                    if (packet[0] >= 0.0f && packet[0] <= 180.0f) {
                        int direction = static_cast<unsigned char>(facing);
                        float y = position_y;
                        float x = 150 * static_cast<signed char>(direction) +
                                  static_cast<double>(position_x);
                        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, x, y, direction, 1,
                                                       packet, 3);
                    } else {
                        int direction = static_cast<unsigned char>(facing);
                        float y = position_y;
                        float x = 150 * static_cast<signed char>(direction) +
                                  static_cast<double>(position_x);
                        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, x, y, direction, -1,
                                                       packet, 3);
                    }
                }
            }
        }
        return;
    case TenshiSkillHisouNoKen + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (!input_c)
            button_held = 0;
        if (sequence_index == 2) {
            velocity_x = velocity_x - 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 3) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(3)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 15.0f;
            if (skill_levels[TenshiLevelHisouNoKen] >= 2)
                velocity_x = 17.0f;
            if (skill_levels[TenshiLevelHisouNoKen] >= 4)
                velocity_x = 19.0f;
            dispatch_character_wave_handle(19);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        }
        if (sequence_index == 1) {
            if (skill_levels[TenshiLevelHisouNoKen] >= 4)
                dash_hisou_no_ken_a();
            float delta = position_x - attack_state.opponent->position_x;
            float distance = fabs(static_cast<double>(delta));
            if (distance <= 200.0f) {
                next_sequence_block();
                velocity_x = 25.0f;
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                return;
            }
            if (sequence_time >= 40) {
                select_sequence(3);
                return;
            }
        }
        if (sequence_index == 2 && !frame_timer) {
            if (frame_index == 1)
                dispatch_character_wave_handle(14);
            if (!frame_timer && frame_index == 2 && skill_levels[TenshiLevelHisouNoKen] >= 4) {
                float packet[3];
                packet[1] = 20.0f;
                packet[2] = 3.0f;
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    packet[0] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) +
                        n * 45.0;
                    if (packet[0] >= 0.0f && packet[0] <= 180.0f) {
                        int direction = static_cast<unsigned char>(facing);
                        float y = position_y;
                        float x = 150 * static_cast<signed char>(direction) +
                                  static_cast<double>(position_x);
                        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, x, y, direction, 1,
                                                       packet, 3);
                    } else {
                        int direction = static_cast<unsigned char>(facing);
                        float y = position_y;
                        float x = 150 * static_cast<signed char>(direction) +
                                  static_cast<double>(position_x);
                        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, x, y, direction, -1,
                                                       packet, 3);
                    }
                }
            }
        }
        return;
    case TenshiSkillScarletThoughtSword:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2) {
                consume_spirit(200, 120);
                charge_card_gauge(50);
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (!frame_timer && frame_index == 7) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                burst_hisou_no_ken_b(100, 3.0f);
                dispatch_character_wave_handle(17);
            }
        }
        return;
    case TenshiSkillScarletThoughtSword + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if (!sequence_index && frame_index >= 8 && frame_index <= 11) {
            velocity_x = velocity_x - 4.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2) {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (!frame_timer) {
                if (frame_index == 7) {
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    velocity_x = 20.0f;
                }
                if (!frame_timer && frame_index == 12) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    burst_hisou_no_ken_b(100, 3.0f);
                    dispatch_character_wave_handle(17);
                }
            }
        }
        return;
    case TenshiSkillScarletThoughtSword + SkillAirborne:
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        velocity_y -= acceleration_y;
        {
            double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f &&
                sequence_index < 5) {
                select_sequence(5);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        if (sequence_index == 2 && frame_index == 2 && !frame_timer) {
            float dx = (attack_state.opponent->position_x - position_x) * facing;
            tilt_2 = -(static_cast<int>(
                atan2_degrees(attack_state.opponent->position_y - position_y, dx)));
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            dispatch_character_wave_handle(29);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            if (flag_4 == 1)
                spawn_owned_object_via_manager(TenshiObjectScarletThoughtSword,
                                               48 * facing + position_x, position_y + 104.0, facing,
                                               1, packet, 3);
            else
                spawn_owned_object_via_manager(TenshiObjectScarletThoughtSword,
                                               position_x + 48 * facing, position_y + 104.0, facing,
                                               1, packet, 3);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet[3] = {0.0f, 0.0f, 4.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 104.0;
            float x = position_x - (48 * static_cast<signed char>(direction));
            spawn_owned_object_via_manager(TenshiObjectScarletThoughtSword, x, y, direction, 1,
                                           packet, 3);
        }
        if (AT_SEQUENCE_START(5)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1 && sequence_time > 10 && (!button_held || sequence_time > 25))
            next_sequence_block();
        if (sequence_index == 3 && sequence_time > 40)
            next_sequence_block();
        if (sequence_index == 4 && !frame_timer && frame_index == 5)
            acceleration_y = 0.6f;
        return;

    case FighterSkillActionLast:
        if (count_0 > 0 && frame_index < 7 && count_0 < 12) {
            random_2 = mt19937_next_u32() % 35u;
            float packet[3];
            packet[0] = -20 - random_2;
            packet[1] = static_cast<short>(mt19937_next_u32() % 5u + 10u);
            packet[2] = 0.0f;
            int direction = static_cast<unsigned char>(facing);
            float x = 20 * static_cast<signed char>(direction) * (count_0 + 1) + position_x;
            spawn_owned_object_via_manager(TenshiObjectUnlistedSkill, x, position_y, direction, 1,
                                           packet, 3);
            packet[0] = mt19937_next_u32() % 360u;
            packet[1] = 0.0f;
            packet[2] = 1.0f;
            direction = static_cast<unsigned char>(facing);
            x = 20 * static_cast<signed char>(direction) * (count_0 + 1) +
                static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectShotC, x, position_y, direction, 1, packet,
                                           3);
            if (count_0 == 1) {
                dispatch_character_wave_handle(0);
                consume_spirit(200, 120);
            }
            ++count_0;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            count_0 = 1;
        return;
    case TenshiSpellFujouDojouNoKen:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 8)
                spell_flash(0, 190.0, 2);
            if (!frame_timer && frame_index == 10) {
                float packet[3] = {0.0f, 10.0f, 0.0f};
                spawn_owned_object_via_manager(TenshiObjectFujouDojouNoKen, position_x, position_y,
                                               facing, 1, packet, 3);
                spawn_owned_object_via_manager(TenshiObjectFujouDojouNoKen, position_x, position_y,
                                               -facing, 1, packet, 3);
                smoke_b_pair();
                publish_battle_layout_scalar(10.0f);
            }
        }
        return;
    case TenshiSpellHisouHiHisouNoKen:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (!sequence_index && attack_state.collision_result == th105::CollisionHitConfirm) {
            attack_state.opponent->set_action(FighterHeldDoubledOver);
            attack_state.opponent->zero_velocity_acceleration();
            next_sequence_block();
            float packet[3] = {0.0f, 4.0f, 0.0f};
            float y = attack_state.opponent->position_y + 100.0;
            spawn_owned_object_via_manager(TenshiObjectHisouHiHisouNoKen,
                                           attack_state.opponent->position_x, y, 1, 1, packet, 3);
            dispatch_character_wave_handle(51);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3)
                spell_flash(50, 110.0, 2);
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 20.0f, 3.0f};
                burst_payload(packet, 12.0f, 30.0, 110, 0.0, false, TenshiObjectHisouNoKenB);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            forward_hit_quantity(1750, 800, 1, 1);
            attack_state.opponent->attack_state.hit_velocity_x = 24.0f;
            attack_state.opponent->attack_state.hit_velocity_y = 15.0f;
            attack_state.opponent->set_action(FighterAirHitLaunchedWallBounce);
            dispatch_character_wave_handle(52);
            publish_battle_layout_scalar(10.0f);
            attack_state.opponent->weather_seal_time = 900;
        }
        return;
    case TenshiSpellTendouZehiNoKen:
        publish_texture_state(2, 2);
        if ((!sequence_index && frame_index <= 3) || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            float packet[3];
            packet[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) + 80.0;
            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) + 5.0;
            packet[2] = 2.0f;
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 166.0;
            float x = 45 * static_cast<signed char>(direction) + position_x;
            spawn_owned_object_via_manager(TenshiObjectTendouZehiNoKen, x, y, direction, 1, packet,
                                           3);
            if (sequence_time % 2 == 0) {
                packet[1] = 0.5f;
                packet[2] = 3.0f;
                direction = static_cast<unsigned char>(facing);
                y = position_y + 166.0;
                x = 45 * static_cast<signed char>(direction) + static_cast<double>(position_x);
                spawn_owned_object_via_manager(TenshiObjectTendouZehiNoKen, x, y, direction, 1,
                                               packet, 3);
            }
            if (sequence_time >= 20) {
                next_sequence_block();
                velocity_y = velocity_y * 0.25;
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            velocity_x = velocity_x - 0.25;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1))
            sequence_time = 0;
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(-25, 160.0, 3);
            if (!frame_timer && frame_index == 9) {
                float packet[3] = {0.0f, 25.0f, 3.0f};
                burst_payload(packet, 18.0f, 20.0, 100, 0.0, false, TenshiObjectHisouNoKenB);
                velocity_x = 15.0f;
                velocity_y = 35.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(50);
                packet[2] = 4.0f;
                spawn_owned_object_via_manager(TenshiObjectTendouZehiNoKen, position_x, position_y,
                                               facing, -1, packet, 3);
            }
        }
        return;
    case TenshiSpellSenyuuKourakuNoKen:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 8)
                spell_flash(0, 190.0, 5);
            if (!frame_timer && frame_index == 11) {
                float packet[3] = {0.0f, 10.0f, 0.0f};
                spawn_owned_object_via_manager(TenshiObjectSenyuuKourakuNoKen, position_x,
                                               position_y, facing, 1, packet, 3);
                smoke_b_pair();
                publish_battle_layout_scalar(3.0f);
                dispatch_character_wave_handle(10);
                packet[1] = 20.0f;
                packet[2] = 1.0f;
                burst_payload(packet, 8.0f, 45.0, 0, 0.0, false, TenshiObjectHisouNoKenB);
            }
        }
        return;
    case TenshiSpellTenkeiKishouNoKen:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (flag_0 == 1) {
            roll_0 = static_cast<unsigned>(selector_random_roll(360));
            float packet[3] = {roll_0 + 180.0, 300.0f, 3.0f};
            spawn_owned_object_via_manager(TenshiObjectTenkeiKishouNoKen, position_x,
                                           position_y + 100.0, facing, 1, packet, 3);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1))
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                spell_flash(50, 110.0, 4);
                flag_0 = 1;
            }
            if (!frame_timer) {
                if (frame_index == 4)
                    flag_0 = 0;
                if (!frame_timer && frame_index == 6) {
                    if (g_weather == WEATHER_NONE) {
                        float packet[3] = {0.0f, 40.0f, 0.0f};
                        int direction = static_cast<unsigned char>(facing);
                        float y = position_y + 90.0;
                        float x = 120 * static_cast<signed char>(direction) +
                                  static_cast<double>(position_x);
                        spawn_owned_object_via_manager(TenshiObjectTenkeiKishouNoKen, x, y,
                                                       direction, 1, packet, 3);
                    } else {
                        float packet[3];
                        packet[0] = 0.0f;
                        g_weather_timer = 0;
                        packet[1] = 60.0f;
                        packet[2] = 6.0f;
                        int direction = static_cast<unsigned char>(facing);
                        float y = position_y + 90.0;
                        float x = 120 * static_cast<signed char>(direction) + position_x;
                        spawn_owned_object_via_manager(TenshiObjectTenkeiKishouNoKen, x, y,
                                                       direction, 1, packet, 3);
                        for (int n = 0; n < 4; ++n) {
                            packet[0] = static_cast<unsigned>(selector_random_roll(360));
                            packet[1] =
                                static_cast<float>(static_cast<unsigned>(selector_random_roll(5))) +
                                5.0;
                            packet[2] = 7.0f;
                            direction = static_cast<unsigned char>(facing);
                            y = position_y + 90.0;
                            x = 120 * static_cast<signed char>(direction) +
                                static_cast<double>(position_x);
                            spawn_owned_object_via_manager(TenshiObjectTenkeiKishouNoKen, x, y,
                                                           direction, 1, packet, 3);
                        }
                    }
                    // Mode 1 writes only slot 2; slots 0 and 1 are not initialized.
                    float packet[3];
                    packet[2] = 1.0f;
                    int direction = static_cast<unsigned char>(facing);
                    float y = position_y + 90.0;
                    float x =
                        120 * static_cast<signed char>(direction) + static_cast<double>(position_x);
                    spawn_owned_object_via_manager(TenshiObjectTenkeiKishouNoKen, x, y, direction,
                                                   1, packet, 3);
                    packet[1] = 20.0f;
                    packet[2] = 5.0f;
                    burst_payload(packet, 12.0f, 30.0, 120, 90.0, false,
                                  TenshiObjectTenkeiKishouNoKen);
                    dispatch_character_wave_handle(55);
                }
            }
        }
        return;
    case TenshiSpellKanameishiPress:
        if ((!sequence_index && frame_index <= 3) || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if ((sequence_index == 0 || sequence_index == 1) && attack_state.collision_result) {
            if (++count_0 >= 6) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if (sequence_index == 1 && sequence_time >= 20) {
            next_sequence_block();
            velocity_y = 0.0f;
            acceleration_y = 1.0f;
            return;
        }
        if (sequence_index == 2 && sequence_time >= 30) {
            next_sequence_block();
            velocity_y = -50.0f;
            attack_state.remaining_hits = 1;
            dispatch_character_wave_handle(53);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(TenshiObjectKanameishiPress, position_x, position_y,
                                           facing, -1, packet, 3);
            return;
        }
        if (sequence_index == 3) {
            velocity_y -= acceleration_y;
            double y = position_y;
            if (stage_surface_height_at_x(this) + 150.0 >= y) {
                zero_velocity_acceleration();
                publish_battle_layout_scalar(20.0f);
                select_sequence(4);
                position_y = stage_surface_height_at_x(this) + 150.0;
                float packet[3] = {0.0f, 25.0f, 1.0f};
                for (float n = 0.0f; n < 18.0f; n = n + 1.0) {
                    packet[0] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) +
                        n * 20.0;
                    if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                        spawn_owned_object_via_manager(
                            TenshiObjectHisouNoKenB, 100 * facing + position_x,
                            stage_surface_height_at_x(this), facing, 1, packet, 3);
                    else
                        spawn_owned_object_via_manager(
                            TenshiObjectHisouNoKenB, 100 * facing + static_cast<double>(position_x),
                            stage_surface_height_at_x(this), facing, -1, packet, 3);
                }
                dispatch_character_wave_handle(54);
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(6);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1))
            sequence_time = 0;
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(-25, 160.0, 3);
            if (!frame_timer && frame_index == 9) {
                float packet[3] = {0.0f, 25.0f, 3.0f};
                burst_payload(packet, 18.0f, 20.0, 100, 0.0, false, TenshiObjectHisouNoKenB);
                velocity_x = 7.0f;
                velocity_y = 35.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(50);
            }
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 5) {
            velocity_x = -5.0f;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
        }
        return;
    case TenshiSpellMunenMusou:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1 && sequence_time >= 36) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            publish_battle_layout_scalar(10.0f);
            dispatch_character_wave_handle(57);
            float packet[3];
            for (float n = 0.0f; n < 12.0f; n = n + 1.0) {
                packet[0] = n * 30.0;
                packet[1] = 30.0f;
                packet[2] = 1.0f;
                if (std::sin(packet[0]) > 0.0)
                    spawn_owned_object_via_manager(TenshiObjectMunenMusou, position_x, position_y,
                                                   facing, -1, packet, 3);
                else
                    spawn_owned_object_via_manager(TenshiObjectMunenMusou, position_x, position_y,
                                                   facing, 1, packet, 3);
            }
            packet[0] = 0.0f;
            packet[1] = 0.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(TenshiObjectMunenMusou, position_x, position_y, facing,
                                           1, packet, 3);
            packet[2] = 2.0f;
            spawn_owned_object_via_manager(TenshiObjectMunenMusou, position_x, position_y + 100.0,
                                           facing, -1, packet, 3);
            packet[2] = 3.0f;
            spawn_owned_object_via_manager(TenshiObjectMunenMusou, position_x, position_y + 100.0,
                                           facing, 1, packet, 3);
        }
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(-72, 178.0, 4);
        if (sequence_index >= 1)
            armor_buff_frames = 900;
        return;
    case TenshiSpellScarletWeatherRhapsody:
        publish_texture_state(2, 2);
        if (sequence_index == 1) {
            if (g_weather_timer >= 5)
                g_weather_timer -= 5;
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            publish_battle_layout_scalar(10.0f);
            dispatch_character_wave_handle(56);
            float packet[3] = {15.0f, 0.0f, 3.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 130.0;
            float x = 90 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectScarletWeatherRhapsody, x, y, direction, 1,
                                           packet, 3);
        }
        if (!sequence_index && !frame_timer && frame_index == 8)
            spell_flash(-55, 220.0, 5);
        return;
    case TenshiSpellScarletWeatherRhapsody + SpellAirborne:
        publish_texture_state(2, 2);
        if (sequence_index == 1) {
            if (g_weather_timer >= 5)
                g_weather_timer -= 5;
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            publish_battle_layout_scalar(10.0f);
            dispatch_character_wave_handle(56);
            float packet[3] = {15.0f, 0.0f, 3.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 130.0;
            float x = 90 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiObjectScarletWeatherRhapsody, x, y, direction, 1,
                                           packet, 3);
        }
        if (!sequence_index && !frame_timer && frame_index == 8)
            spell_flash(-55, 220.0, 5);
        if (sequence_index == 3 && !frame_timer && frame_index == 1)
            acceleration_y = 0.2f;
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 6) {
            dispatch_indexed_event_member(SystemSoundSpiritualStrike);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeAura, position_x, position_y + 100.0, facing,
                        -1);
            emit_effect(CommonEffectSpiritualStrikeBanner, position_x, position_y, facing, -1);
        }
        return;
    case FIGHTER_USE_GUARD_REVERSAL_CARD:
        resolve_stage_surface_landing_transition();
        if (frame_index > 5) {
            velocity_x = velocity_x - 3.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 5) {
                velocity_x = 15.0f;
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 7)
                velocity_x = 0.0f;
        }
        return;
    case TenshiSkyStonePattern:
        if (sequence_index == 1 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (AT_SEQUENCE_START(1)) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 115.0;
            float x = 80 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiStoryObjectSkyStone, x, y, direction, 1, packet,
                                           3);
        }
        return;
    case TenshiMotherEarthPattern:
        switch (sequence_index) {
        case 1:
            velocity_y -= acceleration_y;
            if (sequence_time >= 30) {
                float distance = position_x - attack_state.opponent->position_x;
                if (square_float_value(distance) <= 400.0f) {
                    zero_velocity_acceleration();
                    next_sequence_block();
                }
            }
            break;
        case 3:
            velocity_y = -40.0f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                count_1 = 1;
                segment_2 = position_x / 160.0;
                if (!terrain_targets_active) {
                    terrain_targets_active = 1;
                    float packet[3] = {0.0f, 0.0f, 0.0f};
                    for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                        packet[2] = n;
                        spawn_owned_object_via_manager(QUAKE_TERRAIN_SEGMENT, n * 160.0 + 80.0,
                                                       0.0f, 1, -1, packet, 3);
                    }
                }
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                publish_battle_layout_scalar(5.0f);
                float packet[3] = {0.0f, 20.0f, 1.0f};
                burst_payload(packet, 8.0f, 45.0, 0, 0.0, false, TenshiObjectHisouNoKenB);
                next_sequence_block();
            }
            break;
        case 4:
            position_y = stage_surface_height_at_x(this);
            break;
        }
        if (count_1 >= 1) {
            // The difficulty switch has no default.
            int budget, spread;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                budget = 500;
                spread = 7;
                break;
            case DifficultyHard:
                budget = 375;
                spread = 7;
                break;
            case DifficultyNormal:
                budget = 250;
                spread = 6;
                break;
            case DifficultyEasy:
                budget = 150;
                spread = 2;
                break;
            }
            if (count_1 % 10 == 1 && count_3 <= spread) {
                dispatch_character_wave_handle(10);
                publish_battle_layout_scalar(4.0f);
                if (count_3 == 0)
                    terrain_segment_heights[segment_2] = 0.0f;
                else {
                    if (segment_2 + count_3 <= 7)
                        terrain_segment_heights[segment_2 + count_3] =
                            static_cast<unsigned>(selector_random_roll(budget));
                    if (segment_2 - count_3 >= 0)
                        terrain_segment_heights[segment_2 - count_3] =
                            static_cast<unsigned>(selector_random_roll(budget));
                }
                ++count_3;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch()) {
            face_opponent_and_flip_horizontal_velocity();
            if (selector_random_roll(100) > 50u ||
                attack_state.opponent->attack_state.health <= 0) {
                set_action(FighterStoryJump);
                policy_x =
                    -5.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(15)));
                policy_y = 10.0f;
                policy_scale = 0.6f;
            } else {
                set_action(TenshiMotherEarthPattern);
                return;
            }
        }
        if (!sequence_time) {
            if (AT_SEQUENCE_START(1)) {
                face_opponent_and_flip_horizontal_velocity();
                velocity_x = policy_x;
                velocity_y = policy_y;
                acceleration_y = policy_scale;
                sequence_time = 0;
            }
            if (AT_SEQUENCE_START(2))
                zero_velocity_acceleration();
        }
        return;
    case TenshiEarthCalmingStoneAlternatePattern:
        if (sequence_index == 1) {
            if (count_0 % 5 == 0 && counter_0 <= 5.0f) {
                float packet[3] = {counter_0, 0.0f, 0.0f};
                spawn_owned_object_via_manager(
                    TenshiStoryObjectEarthCalmingStone,
                    (static_cast<double>(
                         static_cast<float>(static_cast<unsigned>(selector_random_roll(100)))) +
                     200.0 + 200.0 * counter_0) *
                            facing +
                        position_x,
                    -100.0f, facing, 1, packet, 3);
                packet[0] = counter_0 + 6.0;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(
                    TenshiStoryObjectEarthCalmingStone,
                    position_x - (static_cast<double>(static_cast<float>(
                                      static_cast<unsigned>(selector_random_roll(100)))) +
                                  200.0 + 200.0 * counter_0) *
                                     facing,
                    -100.0f, facing, 1, packet, 3);
                counter_0 = counter_0 + 1.0;
            }
            if (count_0 >= 120) {
                next_sequence_block();
                return;
            }
            ++count_0;
        }
        if (advance_frame_and_dispatch())
            set_action(TenshiEarthCalmingStonePattern);
        return;
    case TenshiEarthCalmingStonePattern:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(FighterStoryJump);
            if (facing == 1) {
                if (position_x >= 480.0f)
                    policy_x =
                        -5.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(15)));
                else
                    policy_x =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) + 10.0;
            } else {
                if (position_x <= 800.0f)
                    policy_x =
                        -5.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(15)));
                else
                    policy_x =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) + 10.0;
            }
            policy_y = 15.0f;
            policy_scale = 0.6f;
        }
        if (!sequence_index && !frame_timer && frame_index == 8) {
            float packet[3] = {-10.0f, 20.0f, 8.0f};
            int direction = static_cast<unsigned char>(facing);
            float y = position_y + 115.0;
            float x = 70 * static_cast<signed char>(direction) + static_cast<double>(position_x);
            spawn_owned_object_via_manager(TenshiStoryObjectEarthCalmingStone, x, y, direction, 1,
                                           packet, 3);
        }
        if ((sequence_index == 1 && sequence_time >= 180) ||
            (sequence_index == 2 && sequence_time >= 120))
            next_sequence_block();
        return;
    case TenshiWorldOverlookPattern:
        position_y = stage_surface_height_at_x(this);
        if (advance_frame_and_dispatch()) {
            if (g_battle_difficulty != DifficultyEasy)
                set_action(TenshiWorldOverlookFollowUp);
            else
                set_action(FighterStoryIdle);
        }
        if (!sequence_index && !frame_timer && frame_index == 10) {
            dispatch_character_wave_handle(10);
            if (!terrain_targets_active) {
                terrain_targets_active = 1;
                float packet[3] = {0.0f, 0.0f, 0.0f};
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    packet[2] = n;
                    spawn_owned_object_via_manager(BACKDROP_TERRAIN_SEGMENT, n * 160.0 + 80.0, 0.0f,
                                                   1, -1, packet, 3);
                }
            }
            int start_index = position_x / 160.0;
            int budget;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                budget = 350;
                break;
            case DifficultyHard:
                budget = 350;
                break;
            case DifficultyNormal:
                budget = 350;
                break;
            case DifficultyEasy:
                budget = 250;
                break;
            }
            int index = start_index;
            float *height = &terrain_segment_heights[0];
            for (int count = 8; count; --count) {
                *height = static_cast<unsigned>(selector_random_roll(150));
                height_0 = budget - 125 * abs(index);
                *height = height_0 + *height;
                if (*height < 0.0f)
                    *height = 0.0f;
                ++height;
                --index;
            }
            if (g_battle_stage != 5 || hand_count != 2)
                return;
            speed_1 = 15.0f;
        }
        if (g_battle_stage == 5 && hand_count == 2) {
            terrain_backdrop_shift += speed_1;
            speed_1 = speed_1 - 1.0;
            if (speed_1 < 0.0f)
                speed_1 = 0.0f;
            if (terrain_backdrop_shift >= 800.0f)
                terrain_backdrop_shift = 800.0f;
            set_background_offset(0.0f, terrain_backdrop_shift);
        }
        return;
    case TenshiWorldOverlookFollowUp:
        position_y = stage_surface_height_at_x(this);
        if (sequence_index == 1) {
            int interval, duration;
            float speed;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                interval = 4;
                speed = 4.5f;
                duration = 120;
                break;
            case DifficultyHard:
                interval = 5;
                speed = 4.0f;
                duration = 90;
                break;
            case DifficultyNormal:
                interval = 7;
                speed = 3.0f;
                duration = 60;
                break;
            case DifficultyEasy:
                interval = 15;
                speed = 2.0f;
                duration = 60;
                break;
            }
            if (sequence_time % interval == 0) {
                dispatch_character_wave_handle(1);
                angle_0 = angle_0 + 20.0;
                float packet[3];
                packet[0] = angle_0;
                packet[1] = (static_cast<unsigned>(selector_random_roll(4))) + speed;
                packet[2] = 0.0f;
                int direction = static_cast<unsigned char>(facing);
                float y = position_y + 290.0;
                float x = 40 * static_cast<signed char>(direction) + position_x;
                spawn_owned_object_via_manager(TenshiStoryObjectWorldOverlook, x, y, direction, 1,
                                               packet, 3);
                packet[0] = angle_0 + 180.0;
                packet[1] = (static_cast<unsigned>(selector_random_roll(4))) + speed;
                direction = static_cast<unsigned char>(facing);
                y = position_y + 290.0;
                x = 40 * static_cast<signed char>(direction) + position_x;
                spawn_owned_object_via_manager(TenshiStoryObjectWorldOverlook, x, y, direction, 1,
                                               packet, 3);
            }
            if (sequence_time >= duration) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && sequence_time >= 30) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (AT_SEQUENCE_START(1) && !flag_0) {
            flag_0 = 1;
            sequence_time = 0;
        }
        return;
    case TenshiScarletWeatherRhapsodyTerrainStage:
        if (state_4 == 5 && sequence_time % 5 == 0)
            publish_battle_layout_scalar(5.0f);
        if (!sequence_index) {
            if (!sequence_time && !frame_timer && !frame_index) {
                float *height = &terrain_segment_heights[0];
                for (int count = 8; count; --count) {
                    *height = 200.0f;
                    attack_state.opponent->position_y = 200.0f;
                    attack_state.opponent->velocity_y = 0.0f;
                    attack_state.opponent->set_action(FighterStand);
                    ++height;
                    terrain_backdrop_shift = 200.0f;
                }
            }
            position_y = stage_surface_height_at_x(this) + 200.0;
            position_x = 800.0f;
            if (++count_0 >= 120) {
                terrain_segment_heights[0] = terrain_segment_heights[0] - 1.0;
                terrain_segment_heights[1] = terrain_segment_heights[1] - 1.0;
                terrain_segment_heights[2] = terrain_segment_heights[2] - 1.0;
                terrain_segment_heights[3] = terrain_segment_heights[3] - 1.0;
                terrain_segment_heights[4] = terrain_segment_heights[4] - 1.0;
                terrain_segment_heights[5] = terrain_segment_heights[5] - 1.0;
                terrain_segment_heights[6] = terrain_segment_heights[6] - 1.0;
                terrain_segment_heights[7] = terrain_segment_heights[7] - 1.0;
                terrain_backdrop_shift = terrain_segment_heights[0];
                if (terrain_backdrop_shift < 0.0f)
                    terrain_backdrop_shift = 0.0f;
                set_background_offset(0.0f, -terrain_backdrop_shift);
                if (terrain_segment_heights[0] <= 0.0f) {
                    terrain_segment_heights[0] = 0.0f;
                    terrain_segment_heights[1] = 0.0f;
                    terrain_segment_heights[2] = 0.0f;
                    terrain_segment_heights[3] = 0.0f;
                    terrain_segment_heights[4] = 0.0f;
                    terrain_segment_heights[5] = 0.0f;
                    terrain_segment_heights[6] = 0.0f;
                    terrain_segment_heights[7] = 0.0f;
                    next_sequence_block();
                    terrain_backdrop_shift = 0.0f;
                    set_background_offset(0.0f, -0.0f);
                    count_0 = 0;
                    return;
                }
            }
            if (count_0 == 120) {
                start_scene_fade_out(0xffffffffu, 90);
                play_bgm("data/bgm/st06.ogg");
                g_info_manager->show_bgm_banner(480.0f);
            }
        }
        if (sequence_index == 1) {
            if (remaining_4 > 0.0f)
                remaining_4 = remaining_4 - 1.0;
            if (!sequence_time) {
                set_story_card_banner(-1);
                story_spell_result_eligible = 1;
                set_weather(WEATHER_TENSHI_FINALE, 1);
                restore_health_to_max();
                control_phase = 1;
                control_step = 0;
                control_count = 0;
                defeat_state = FighterDefeatNone;
                phase_ready = 1;
                cpu_input_plan = CPU_PLAN_UNSELECTED;
                control_delay = 120;
                cpu_combo_roll = 0;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                flag_3 = 1;
            }
            position_y = stage_surface_height_at_x(this) + 200.0;
            position_x = 800.0f;
        }
        if (sequence_index == 2) {
            control_delay = 240;
            control_phase = 0;
            state_4 = 0;
            position_y = stage_surface_height_at_x(this) + 200.0;
            position_x = 800.0f;
            if (color_alpha <= 252)
                color_alpha += 3;
            else {
                color_alpha = 255;
                select_sequence(1);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;
    case FighterStorySpellDeclare:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_index || frame_timer || frame_index != 7)
            return;
        story_spell_result_eligible = 1;
        set_story_card_banner(-1);
        if (g_battle_stage == 5)
            announce_weather(WEATHER_RANDOM);
        else
            publish_texture_state(2, -1);
        restore_health_to_max();
        control_step = 0;
        control_phase = 1;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
        dispatch_indexed_event_member(SystemSoundSpellDeclare);
        return;
    case TenshiScarletWeatherRhapsodyPattern:
        if (sequence_index == 1) {
            if (color_alpha >= 3)
                color_alpha -= 3;
            else {
                color_alpha = 0;
                set_action(TenshiScarletWeatherRhapsodyTerrainStage);
                select_sequence(2);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (AT_SEQUENCE_START(1)) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            if (g_battle_stage == 5)
                announce_weather(WEATHER_RANDOM);
            restore_health_to_max();
            control_step = 0;
            control_phase = 1;
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            control_delay = 0;
            cpu_combo_roll = 0;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
        }
        return;
    case TenshiStoryCrashLanding:
        if (!sequence_index) {
            velocity_y = -5.0f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                publish_battle_layout_scalar(5.0f);
                float packet[3] = {0.0f, 20.0f, 1.0f};
                dispatch_character_wave_handle(2);
                burst_payload(packet, 8.0f, 45.0, 0, 0.0, false, TenshiObjectHisouNoKenB);
                next_sequence_block();
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
            if (!frame_timer && frame_index == 5)
                dispatch_character_wave_handle(50);
        }
        if (sequence_index == 2 && sequence_time >= 20) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;
    case TenshiStoryQuakeStrike:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 11) {
            smoke_b_pair();
            publish_battle_layout_scalar(10.0f);
            dispatch_character_wave_handle(10);
        }
        return;
    case TenshiStoryHeldQuakeStrike:
        if (sequence_index == 1 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 9) {
            smoke_b_pair();
            publish_battle_layout_scalar(10.0f);
            dispatch_character_wave_handle(12);
        }
        return;
    case TenshiStoryCameraRise:
        force_camera_center_x(1, 640.0f);
        force_camera_center_y(1, camera_y_0);
        camera_y_0 += 4;
        if (camera_y_0 >= 480) {
            camera_y_0 = 480;
            story_effect_phase_done = 1;
        }
        return;
    case FighterStoryEntranceLeap: {
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                publish_battle_layout_scalar(5.0f);
                float packet[3] = {0.0f, 20.0f, 1.0f};
                burst_payload(packet, 8.0f, 45.0, 0, 0.0, false, TenshiObjectHisouNoKenB);
                dispatch_character_wave_handle(2);
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                dispatch_indexed_event_member(SystemSoundLand);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (AT_SEQUENCE_START(2)) {
            velocity_y = 6.0f;
            acceleration_y = 0.5f;
        }
        return;
    }
    case FighterStoryEntrance: {
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                publish_battle_layout_scalar(5.0f);
                float packet[3] = {0.0f, 20.0f, 1.0f};
                burst_payload(packet, 8.0f, 45.0, 0, 0.0, false, TenshiObjectHisouNoKenB);
                dispatch_character_wave_handle(2);
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                dispatch_indexed_event_member(SystemSoundLand);
                position_x = 480.0f;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (AT_SEQUENCE_START(2)) {
            velocity_y = 6.0f;
            acceleration_y = 0.5f;
        }
        return;
    }
    case FighterStoryAltEntrance: {
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                publish_battle_layout_scalar(5.0f);
                float packet[3] = {0.0f, 20.0f, 1.0f};
                burst_payload(packet, 8.0f, 45.0, 0, 0.0, false, TenshiObjectHisouNoKenB);
                dispatch_character_wave_handle(2);
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                dispatch_indexed_event_member(SystemSoundLand);
                position_x = 800.0f;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (AT_SEQUENCE_START(2)) {
            velocity_y = 6.0f;
            acceleration_y = 0.5f;
        }
        return;
    }

    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}

namespace th105 {
#undef B
#undef C
#undef S
#undef U
#undef I
#undef F
}
