#include "battle/effects/EffectIds.hpp"
#include "audio/SystemSounds.hpp"
#include "characters/FighterCommandBits.hpp"
#include <math.h>
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliPlus.hpp"

using namespace th105;

__forceinline void Patchouli::idle_motion()
{
    if (!carry_dash_momentum)
        zero_velocity_acceleration();
    else {
        if (velocity_x > 0.0f) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
        if (velocity_x < 0.0f) {
            velocity_x += 0.5;
            if (velocity_x > 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
    }
}

__forceinline void Patchouli::ground_face()
{
    if (position_x > attack_state.opponent->position_x)
        facing = -1;
    if (position_x < attack_state.opponent->position_x)
        facing = 1;
}

__forceinline void Patchouli::dash_dust(bool reverse)
{
    double base = position_x + 50.0;
    emit_effect(CommonEffectDashLineAlternate, base - static_cast<float>(mt19937_next_u32() % 100u),
                (mt19937_next_u32() % 200u) + position_y,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
}

__forceinline void Patchouli::dash_effects(bool reverse, double height, bool ahead)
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
    play_shared_sound(SystemSoundDash);
}

__forceinline void Patchouli::release_flight(int sequence)
{
    if (facing == 1) {
        if (position_x > attack_state.opponent->position_x) {
            facing = -1;
            velocity_x = -velocity_x;
            select_sequence(sequence);
        } else
            select_sequence(sequence);
    } else {
        if (position_x < attack_state.opponent->position_x) {
            facing = -facing;
            velocity_x = -velocity_x;
            select_sequence(sequence);
        } else
            select_sequence(sequence);
    }
}

__forceinline void Patchouli::spawn_offset(int object, int xoff, double yoff, float *params,
                                           int count)
{
    int direction = static_cast<unsigned char>(facing);
    float y = yoff == 0.0 ? position_y
                          : (yoff < 0.0 ? static_cast<float>(position_y - (-yoff))
                                        : static_cast<float>(position_y + yoff));
    float x =
        xoff == 0
            ? position_x
            : (xoff < 0
                   ? static_cast<float>(position_x - (-xoff * static_cast<signed char>(direction)))
                   : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x));
    spawn_owned_object_via_manager(object, x, y, direction, 1, params, count);
}

__forceinline void Patchouli::ring_spring_wind_ground(float *params, int xoff)
{
    for (int angle = 0; angle < 360; angle += 45) {
        params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(30)) + angle;
        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] < 180.0f)
            side_0 = 1;
        else
            side_0 = -1;
        spawn_owned_object_via_manager(
            PatchouliObjectSpringWind,
            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                position_x + static_cast<float>(xoff * facing),
            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 * 0.25 +
                position_y,
            facing, side_0, params, 3);
    }
}

__forceinline void Patchouli::aim(float low, float high)
{
    float dx = (attack_state.opponent->position_x - position_x) * facing;
    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx);
    if (angle_2 < low)
        angle_2 = low;
    if (angle_2 > high)
        angle_2 = high;
}

__forceinline void Patchouli::charge_effect(int xoff, double height)
{
    int direction = static_cast<unsigned char>(facing);
    float y = position_y + height;
    float x = xoff < 0
                  ? static_cast<float>(position_x - (-xoff * static_cast<signed char>(direction)))
                  : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x);
    emit_effect(CommonEffectShockwave, x, y, direction, 1);
    next_sequence_block();
}

__forceinline void Patchouli::fan_shot_4b_emit(int xoff, double height, double spread)
{
    attack_state.collision_result = CollisionHitConfirm;
    charge_card_gauge(10);
    float params[3] = {-15 * shots_1 + angle_2 + spread, 12.0f, 0.0f};
    spawn_offset(PatchouliObjectShot4B, xoff, height, params, 3);
    play_character_sound(0);
    ++shots_1;
}

__forceinline void Patchouli::ground_fan_tick(int xoff, double height)
{
    if (count_0 > 0) {
        ++count_0;
        if (!sequence_index) {
            if (count_0 % 3 == 1 && shots_1 < 3)
                fan_shot_4b_emit(xoff, height, 15.0);
        } else if (count_0 % 3 == 1 && shots_1 < 5)
            fan_shot_4b_emit(xoff, height, 30.0);
    }
}

__forceinline void Patchouli::air_fan_tick(int xoff, double height)
{
    if (count_0 > 0) {
        ++count_0;
        if (!sequence_index && count_0 % 3 == 1 && shots_1 < 3)
            fan_shot_4b_emit(xoff, height, 15.0);
        if (sequence_index == 1 && count_0 % 3 == 1 && shots_1 < 5)
            fan_shot_4b_emit(xoff, height, 30.0);
    }
}

__forceinline void Patchouli::air_fan_motion()
{
    if (sequence_index == 2)
        resolve_stage_surface_landing_transition();
    if (!input_b)
        button_held = 0;
    if (sequence_index <= 1) {
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
        }
    }
}

__forceinline void Patchouli::burst_back_shot_b(int xoff, double height)
{
    if (flag_0 > 0) {
        flag_0 = 0;
        if (!sequence_index) {
            float params[3];
            float n = 0.0f;
            attack_state.collision_result = CollisionHitConfirm;
            for (; n < 4.0f; n = n + 1.0) {
                params[SpawnParamHeading] = n * 40.0 - 60.0;
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(PatchouliObjectShot4B, xoff, height, params, 3);
            }
        } else {
            float params[3];
            float n = 0.0f;
            attack_state.collision_result = CollisionHitConfirm;
            for (; n < 7.0f; n = n + 1.0) {
                params[SpawnParamHeading] = n * 25.0 - 75.0;
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(PatchouliObjectShot4B, xoff, height, params, 3);
            }
        }
    }
}

__forceinline void Patchouli::pair_shot_c_emit(int bound, double center, int xoff, double height)
{
    attack_state.collision_result = CollisionHitConfirm;
    charge_card_gauge(5);
    float params[3] = {static_cast<float>(static_cast<unsigned>(selector_random_roll(bound))) -
                           center,
                       25.0f, 6.0f};
    spawn_offset(PatchouliObjectShotC, xoff, height, params, 3);
    params[SpawnParamVariant] = 7.0f;
    spawn_offset(PatchouliObjectShotC, xoff, height, params, 3);
    play_character_sound(2);
    ++shots_1;
}

__forceinline void Patchouli::pair_shot_c_tick(int xoff, double height)
{
    if (count_0 > 0) {
        ++count_0;
        if (!sequence_index) {
            if (count_0 % 2 == 1 && shots_1 < 5)
                pair_shot_c_emit(16, 8.0, xoff, height);
        } else if (sequence_index == 1 && count_0 % 2 == 1 && shots_1 < 10)
            pair_shot_c_emit(30, 15.0, xoff, height);
    }
}

__forceinline void Patchouli::circle_shot_c()
{
    float params[3];
    params[SpawnParamSpeed] = 5.0f;
    params[SpawnParamVariant] = 0.0f;
    for (int angle = 0; angle < 315; angle += 45) {
        params[SpawnParamHeading] = angle;
        spawn_offset(PatchouliObjectShotC, 100, 140.0, params, 3);
    }
    params[SpawnParamVariant] = 2.0f;
    spawn_offset(PatchouliObjectShotC, 100, 140.0, params, 3);
}

namespace th105 {

// A chained Summer Red is three fireballs.
static void cast_fireball(Patchouli &caster, int xoff, double yoff, float heading, float speed,
                          float variant)
{
    float params[3] = {heading, speed, variant};
    caster.spawn_offset(PatchouliObjectSummerRed, xoff, yoff, params, 3);
    if (!g_element_chains[caster.player_index].boosts(caster.current_action))
        return;
    params[SpawnParamVariant] = 0.0f;
    params[SpawnParamHeading] = heading - 14.0f;
    caster.spawn_offset(PatchouliObjectSummerRed, xoff, yoff, params, 3);
    params[SpawnParamHeading] = heading + 14.0f;
    caster.spawn_offset(PatchouliObjectSummerRed, xoff, yoff, params, 3);
}

// A chained Winter Element is a row of columns.
static void cast_outer_columns(Patchouli &caster)
{
    if (!g_element_chains[caster.player_index].boosts(caster.current_action))
        return;
    float params[3] = {0.0f, 40.0f, 4.0f};
    for (int offset = -200; offset <= 200; offset += 400)
        caster.spawn_owned_object_via_manager(
            PatchouliObjectWinterElement, caster.attack_state.opponent->position_x + offset,
            stage_surface_height_at_x(caster.attack_state.opponent), caster.facing, 1, params, 3);
}

// Every chained skill also throws homing shots of its element and returns
// some spirit.
static void cast_chain_volley(Patchouli &caster, ElementChain const &chain)
{
    int const shots = 2 * chain.links;
    float params[3] = {0.0f, 0.25f, static_cast<float>(ElementRingVariant + chain.element)};
    caster.spawn_offset(Patchouli::ELEMENT_ORB, 0, 100.0, params, 3);
    params[SpawnParamVariant] = ElementShotVariant + chain.element;
    for (int shot = 0; shot < shots; ++shot) {
        params[SpawnParamHeading] = 360.0f * shot / shots;
        params[SpawnParamSpeed] = 35.0f;
        caster.spawn_offset(Patchouli::ELEMENT_ORB, 0, 100.0, params, 3);
    }
    caster.play_character_sound(60);
    caster.spirit += 100;
    if (caster.spirit > caster.max_spirit)
        caster.spirit = caster.max_spirit;
}

} // namespace th105

__forceinline void Patchouli::ground_summer_red_emit(float speed, float variant)
{
    cast_fireball(*this, 60, 114.0, 0.0f, speed, variant);
    int direction = static_cast<unsigned char>(facing);
    emit_effect(CommonEffectSmokeA, 200 * static_cast<signed char>(direction) + position_x,
                position_y, direction, -1);
}

__forceinline void Patchouli::ring_spring_wind_surface(float *params)
{
    for (int angle = 0; angle < 360; angle += 45) {
        params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(30)) + angle;
        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] < 180.0f)
            side_0 = 1;
        else
            side_0 = -1;
        double wave =
            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 75.0 * 0.25;
        spawn_owned_object_via_manager(
            PatchouliObjectSpringWind,
            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 75.0 + position_x,
            stage_surface_height_at_x(this) + wave, facing, side_0, params, 3);
    }
}

__forceinline void Patchouli::orbit_autumn_edge(float *params)
{
    spawn_owned_object_via_manager(
        PatchouliObjectAutumnEdge,
        (lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 200.0 - 100.0) *
                facing +
            position_x,
        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 200.0 + position_y +
            100.0,
        facing, 1, params, 3);
}

__forceinline void Patchouli::spell_flash(int xoff, double height, int outcome)
{
    pending_time_stop = 40;
    play_shared_sound(SystemSoundSpellDeclare);
    int direction = static_cast<unsigned char>(facing);
    float y = position_y + height;
    float x = xoff < 0
                  ? static_cast<float>(position_x - (-xoff * static_cast<signed char>(direction)))
                  : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x);
    emit_effect(CommonEffectSpellCall, x, y, direction, 1);
    use_hand_card(0, outcome, 60);
    advance_weather_forecast();
}

__forceinline void Patchouli::orbit_elemental_harvester(float *params, double radius)
{
    spawn_owned_object_via_manager(
        PatchouliObjectElementalHarvester,
        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * radius * facing +
            position_x,
        lookup_orientation_sine_quantized_abs(params[SpawnParamHeading]) * radius +
            (position_y + 100.0),
        facing, 1, params, 3);
}

__forceinline bool Patchouli::at_sequence_start(short seq)
{
    return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
}

__forceinline void Patchouli::orbit_story_akiba_summer(float *params, float &angle)
{
    spawn_owned_object_via_manager(
        PatchouliStoryObjectAkibaSummer,
        lookup_orientation_cosine_quantized_abs(-angle) * 150.0 * facing + position_x,
        lookup_orientation_sine_quantized_abs(-angle) * 150.0 + (position_y + 100.0), facing, 1,
        params, 3);
}

// 0x0050F200: per-frame behaviour of Patchouli's current action.
void Patchouli::update_action()
{
    default_center_x = 0;
    default_center_y = 103;
    ElementChain &chain = g_element_chains[player_index];
    if (current_action != PatchouliSpellRoyalFlare)
        chain.flare_running = false;
    if (is_in_hit_reaction(this) || attack_state.health <= 0 ||
        attack_state.opponent->attack_state.health <= 0)
        chain.reset();
    if (element_orb_ticks > 0) {
        --element_orb_ticks;
        if (current_action >= FighterSpellActionFirst && current_action <= FighterSpellActionLast &&
            (current_action != CAST_ELEMENT_ORBS || sequence_index < 1) && !chain.flare_running)
            element_orb_ticks = 0;
        if (attack_state.owner_fighter->attack_state.health <= 0 ||
            attack_state.opponent->attack_state.health <= 0)
            element_orb_ticks = 0;
    }
    if (skill_pushback_speed > 0.0f) {
        skill_pushback_speed -= 0.4f - skill_levels[PatchouliLevelSpringWind] * 0.05f;
        if (skill_pushback_speed < 0.0f)
            skill_pushback_speed = 0.0f;
        outgoing_push_x = -skill_pushback_speed;
        if ((attack_state.opponent->position_x > position_x &&
             attack_state.opponent->facing == 1) ||
            (attack_state.opponent->position_x < position_x && attack_state.opponent->facing == -1))
            outgoing_push_x = skill_pushback_speed;
    }
    if (linked_shot_redirect_ticks > 0)
        --linked_shot_redirect_ticks;
    if (current_action > FighterHitReactionLast &&
        current_action < FighterStandingWrongStanceGuardFirst && !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 94.0, facing, 1, 0, 0);
        if (current_action > FighterStandingGuardLast && current_action < FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 60.0, facing, 1, 0, 0);
        if (current_action == FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           57 * facing + static_cast<double>(position_x),
                                           static_cast<float>(position_y + 100.0),
                                           static_cast<unsigned char>(facing), 1, 0, 0);
    }
    if (current_action == PatchouliAkibaSummerPattern && sequence_index == 1) {
        ++count_2;
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            speed_1 += 0.05f;
            if (speed_1 >= 5.0f)
                speed_1 = 5.0f;
            angle_0 = speed_1 + angle_0;
            angle_2 -= speed_1;
            break;
        case DifficultyHard:
            speed_1 += 0.04f;
            if (speed_1 >= 4.0f)
                speed_1 = 4.0f;
            angle_0 = speed_1 + angle_0;
            angle_2 -= speed_1;
            break;
        case DifficultyNormal:
            speed_1 += 0.03f;
            if (speed_1 >= 4.0f)
                speed_1 = 4.0f;
            angle_0 = speed_1 + angle_0;
            angle_2 -= speed_1;
            break;
        case DifficultyEasy:
            speed_1 += 0.02f;
            if (speed_1 >= 2.0f)
                speed_1 = 2.0f;
            angle_0 = speed_1 + angle_0;
            angle_2 -= speed_1;
            break;
        }
        if (count_2 % 2 == 0 && (velocity_y > 0.0f || (velocity_y < 0.0f && position_y >= 100.0))) {
            float params[3] = {(static_cast<unsigned>(selector_random_roll(10))) + angle_0 - 5.0,
                               25.0f, 0.0f};
            orbit_story_akiba_summer(params, angle_0);
            for (int n = 2; n; --n) {
                params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
                params[SpawnParamSpeed] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                params[SpawnParamVariant] = 4.0f;
                orbit_story_akiba_summer(params, angle_0);
            }
            if (g_battle_difficulty == DifficultyLunatic || g_battle_difficulty == DifficultyHard) {
                float second_params[3] = {
                    (static_cast<unsigned>(selector_random_roll(10))) + angle_2 - 5.0, 25.0f, 2.0f};
                orbit_story_akiba_summer(second_params, angle_2);
                for (int n = 2; n; --n) {
                    second_params[SpawnParamHeading] =
                        static_cast<unsigned>(selector_random_roll(360));
                    second_params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    second_params[SpawnParamVariant] = 5.0f;
                    orbit_story_akiba_summer(second_params, angle_2);
                }
            }
        }
    }
    if (attack_state.hit_stop || attack_state.opponent->time_stop)
        return;
    if (chain.ticks > 0 && --chain.ticks == 0)
        chain.reset();
    ++chain.age;
    if (chain.flare_ready && is_y_at_or_below_stage_surface(this) &&
        (current_action < FighterHitReactionFirst || skill_element(current_action) >= 0)) {
        chain.reset();
        chain.flare_running = true;
        reset_transform();
        set_action(PatchouliSpellRoyalFlare);
    }
    if (chain.boosts(current_action)) {
        // Level 4 of the form in use; each form is five indices on.
        skill_levels[chain.element + (current_action - FighterSkillActionFirst) % 20 / 5 * 5] = 4;
        if (chain.age == 1)
            cast_chain_volley(*this, chain);
    }
    switch (current_action) {
    case FighterStand:
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f)
            carry_dash_momentum = 0;
        idle_motion();
        break;
    case FighterCrouchDown:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_animation() && !frame_index)
            set_action(FighterCrouch);
        return;
    case FighterCrouch:
        resolve_stage_surface_landing_transition();
        idle_motion();
        break;
    case FighterStandUp:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_animation() && !frame_index)
            set_action(FighterStand);
        return;
    case FighterWalkForward:
        resolve_stage_surface_landing_transition();
        velocity_x = 4.0f;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.0f;
        break;
    case FighterNeutralJump: {
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            next_sequence_block();
        advance_animation();
        if (at_sequence_start(1)) {
            velocity_x = 0.0f;
            velocity_y = 13.0f;
            acceleration_y = 0.4f;
            carry_dash_momentum = 0;
        }
        return;
    }
    case FighterForwardJump: {
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            next_sequence_block();
        advance_animation();
        if (at_sequence_start(1)) {
            velocity_x = 3.0f;
            velocity_y = 13.0f;
            acceleration_y = 0.4f;
            carry_dash_momentum = 0;
        }
        return;
    }
    case FighterBackwardJump: {
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            next_sequence_block();
        advance_animation();
        if (at_sequence_start(1)) {
            velocity_x = -4.0f;
            velocity_y = 13.0f;
            acceleration_y = 0.4f;
            carry_dash_momentum = 0;
        }
        return;
    }
    case FighterFall:
        if (acceleration_y == 0.0f)
            acceleration_y = 0.6f;
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        break;
    case FighterLand:
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_animation()) {
            if (!input_vertical)
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;
    case FighterGetUpForward:
        resolve_stage_surface_landing_transition();
        if (advance_animation()) {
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
        if (!frame_timer && frame_index == 6)
            ground_face();
        if (!frame_timer && frame_index == 6)
            velocity_x = 0.0f;
        return;
    case FighterGetUpBack:
        resolve_stage_surface_landing_transition();
        if (advance_animation()) {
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
        if (!frame_timer && frame_index == 6)
            ground_face();
        if (!frame_timer && frame_index == 6)
            velocity_x = 0.0f;
        return;
    case FighterGetUp:
        resolve_stage_surface_landing_transition();
        if (advance_animation()) {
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
        if (!frame_timer && frame_index == 5)
            ground_face();
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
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
            if ((input_horizontal * facing <= 0 && count_0 >= 5) || count_0 >= 60) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (at_sequence_start(1)) {
            velocity_x = 8.5f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundDashBack:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2) {
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!is_y_at_or_below_stage_surface(this) && sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && frame_index == 1 && !frame_timer) {
            velocity_x = -10.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.3f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirDashForward:
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0)
            dash_dust(false);
        advance_animation();
        if (!sequence_index && !frame_timer && frame_index == 2) {
            velocity_x = 8.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.4f;
            dash_effects(false, 110.0, true);
        }
        if (at_sequence_start(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterAirDashBack:
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index < 3 && sequence_time % 5 == 0)
            dash_dust(true);
        advance_animation();
        if (!sequence_index && !frame_timer && frame_index == 1) {
            velocity_x = -8.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.4f;
            dash_effects(true, 120.0, false);
        }
        if (at_sequence_start(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.5;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_animation()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    case FighterHighJumpNeutral: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 0.0f;
        velocity_y = 19.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterHighJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 8.5f;
        velocity_y = 15.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterHighJumpBack: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = -8.5f;
        velocity_y = 15.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterDashHighJump: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 2.0f;
        velocity_y = 19.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterDashHighJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 8.5f;
        velocity_y = 15.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterFlight: {
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(1)) {
            play_shared_sound(SystemSoundDash);
            if (angle_1 >= 135.0f || angle_1 <= -135.0f) {
                select_sequence(6);
                return;
            }
            if (angle_1 > 45.0f || angle_1 < -45.0f) {
                select_sequence(4);
                return;
            }
        }
        if (at_sequence_start(9))
            select_sequence(5);
        if (at_sequence_start(10)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(11)) {
            set_action(FighterFall);
            return;
        }
        if (input_vertical > 0) {
            if (input_horizontal * facing > 0)
                heading_1 = -45;
            else if (input_horizontal * facing < 0)
                heading_1 = -135;
            else
                heading_1 = -90;
        } else if (input_vertical < 0) {
            if (input_horizontal * facing > 0)
                heading_1 = 45;
            else if (input_horizontal * facing < 0)
                heading_1 = 135;
            else
                heading_1 = 90;
        } else {
            if (input_horizontal * facing > 0)
                heading_1 = 0;
            else if (input_horizontal * facing < 0)
                heading_1 = 180;
        }
        if (sequence_index == 9 || sequence_index == 10 || sequence_index == 11)
            velocity_y -= acceleration_y;
        if (sequence_index > 0 && sequence_index < 9) {
            ++count_3;
            turn_2 = heading_1 - static_cast<int>(angle_1);
            if (turn_2 > 180)
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            if (angle_1 > 180.0f)
                angle_1 -= 360.0;
            if (angle_1 < -180.0f)
                angle_1 += 360.0;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 += 5.0;
                else
                    angle_1 = angle_1 + 4.0;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 -= 5.0;
                else
                    angle_1 = angle_1 - 4.0;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(4, 1);
            else
                consume_spirit(8, 1);
            if ((sequence_index == 1 || sequence_index == 2) &&
                (angle_1 > 60.0f || angle_1 < -60.0f)) {
                select_sequence(3);
                return;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                if (angle_1 <= 45.0f && angle_1 >= -45.0f) {
                    select_sequence(1);
                    return;
                }
                if (angle_1 >= 135.0f || angle_1 <= -135.0f) {
                    select_sequence(6);
                    return;
                }
            }
            if ((sequence_index == 6 || sequence_index == 7) && angle_1 < 120.0f &&
                angle_1 > -120.0f) {
                select_sequence(8);
                return;
            }
            if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                    if (sequence_index == 1 || sequence_index == 2)
                        release_flight(9);
                    if (sequence_index == 3) {
                        frame_0 = frame_index;
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            } else {
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            }
                        } else {
                            if (position_x < attack_state.opponent->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            } else {
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            }
                        }
                    }
                    if (sequence_index == 4 || sequence_index == 5)
                        release_flight(10);
                    if (sequence_index == 6 || sequence_index == 7)
                        release_flight(11);
                    if (sequence_index == 8) {
                        frame_0 = frame_index;
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(11);
                                set_sequence_frame(frame_0);
                                return;
                            }
                            select_sequence(11);
                            set_sequence_frame(frame_0);
                            return;
                        }
                        if (position_x < attack_state.opponent->position_x) {
                            facing = -facing;
                            velocity_x = -velocity_x;
                            select_sequence(11);
                            set_sequence_frame(frame_0);
                            return;
                        }
                        select_sequence(11);
                        set_sequence_frame(frame_0);
                        return;
                    }
                    return;
                }
            }
        }
        if (has_crossed_stage_surface_while_descending()) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            if (sequence_index < 9) {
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
            velocity_x -= 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x += 0.5;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterBorderEscapeJump: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 0.0f;
        velocity_y = 19.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterBorderEscapeJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 8.5f;
        velocity_y = 15.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterBorderEscapeJumpBack: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = -8.5f;
        velocity_y = 15.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 >= 15) || count_0 >= 60) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (at_sequence_start(1)) {
            velocity_x = 6.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundBorderEscapeBack:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2) {
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!is_y_at_or_below_stage_surface(this) && sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && frame_index == 1 && !frame_timer) {
            velocity_x = -10.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.3f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirBorderEscapeBack:
        if (sequence_index >= 1) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterLand);
                return;
            }
        }
        if (sequence_index >= 2 && sequence_time % 5 == 0)
            dash_dust(true);
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(1)) {
            velocity_x = -11.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 120.0, false);
        }
        return;
    case FighterAirBorderEscapeForward:
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0)
            dash_dust(false);
        advance_animation();
        if (!sequence_time) {
            if (at_sequence_start(1)) {
                work_short_0 = 0;
                velocity_x = 8.0f;
                velocity_y = 3.0f;
                acceleration_y = 0.4f;
                dash_effects(false, 110.0, true);
            }
            if (at_sequence_start(2))
                face_opponent_and_flip_horizontal_velocity();
        }
        return;

    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpBeforeContact))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            play_shared_sound(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpBeforeContact))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (!input_a)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                if (button_held == 1) {
                    next_sequence_block();
                    int direction = static_cast<unsigned char>(facing);
                    emit_effect(CommonEffectShockwave,
                                position_x - (15 * static_cast<signed char>(direction)),
                                position_y + 130.0, direction, 1);
                    return;
                }
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(PatchouliObjectMelee, 0, 0.0, params, 3);
            }
            if (!frame_timer && frame_index == 5) {
                play_shared_sound(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 1) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(PatchouliObjectMelee, 0, 0.0, params, 3);
            }
            if (!frame_timer && frame_index == 2) {
                play_shared_sound(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        if (!input_a)
            button_held = 0;
        velocity_x -= 0.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4) {
                if (button_held == 1) {
                    next_sequence_block();
                    int direction = static_cast<unsigned char>(facing);
                    emit_effect(CommonEffectShockwave,
                                position_x - (65 * static_cast<signed char>(direction)),
                                position_y + 165.0, direction, 1);
                    return;
                }
                velocity_x = 10.0f;
            }
            if (!frame_timer && frame_index == 6)
                play_shared_sound(SystemSoundSwingHeavy);
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 1)
                velocity_x = 13.0f;
            if (!frame_timer && frame_index == 3) {
                play_shared_sound(SystemSoundSwingHeavy);
                float params[3];
                params[SpawnParamVariant] = 0.0f;
                params[SpawnParamSpeed] = 12.0f;
                ring_spring_wind_ground(params, 77);
            }
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpBeforeContact))
            return;
        if (carry_dash_momentum > 0) {
            velocity_x -= 0.6f;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 3)
            play_shared_sound(SystemSoundSwingLight);
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        if (!input_a)
            button_held = 0;
        if (advance_animation())
            set_action(FighterCrouch);
        if (at_sequence_start(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (velocity_x > 0.0f) {
                velocity_x -= 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (!frame_timer && frame_index == 3) {
                if (button_held == 1) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, position_x, position_y + 50.0, facing, 1);
                    return;
                }
                velocity_x = 12.0f;
                play_shared_sound(SystemSoundSwingHeavy);
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer) {
                if (frame_index == 2) {
                    velocity_x = 15.0f;
                    play_shared_sound(SystemSoundSwingHeavy);
                }
                if (!frame_timer && frame_index == 4)
                    velocity_x = 0.0f;
            }
            if (frame_index >= 2 && frame_index <= 7) {
                velocity_x -= 0.5;
                if (velocity_x < 10.0f)
                    velocity_x = 10.0f;
                if (sequence_time % 10 == 0) {
                    float params[3];
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamSpeed] = 10.0f;
                    ring_spring_wind_ground(params, 77);
                }
            }
            if (frame_index >= 8) {
                velocity_x -= 0.3f;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        if (frame_index >= 5) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            play_shared_sound(SystemSoundSwingHeavy);
        return;
    case FighterAirAttackA:
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (attack_state.collision_result) {
            if (++count_0 >= 2 && attack_state.remaining_hits > 0) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer) {
            if (frame_index == 1)
                play_shared_sound(SystemSoundSwingLight);
            if (!frame_timer && frame_index == 2) {
                float params[3] = {0.0f, 0.0f, 6.0f};
                spawn_offset(PatchouliObjectMelee, 63, 53.0, params, 3);
            }
        }
        return;
    case FighterAirAttack6A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            if (frame_index >= 12) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            velocity_y = 0.0f;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index || frame_timer)
            return;
        if (frame_index == 5) {
            play_character_sound(18);
            float params[3] = {-10.0f, 20.0f, 5.0f};
            spawn_offset(PatchouliObjectMelee, 96, 127.0, params, 3);
        }
        if (!frame_timer && frame_index == 12)
            acceleration_y = 0.6f;
        return;
    case FighterAirAttack2A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                next_sequence_block();
                int direction = static_cast<unsigned char>(facing);
                emit_effect(CommonEffectShockwave,
                            20 * static_cast<signed char>(direction) + position_x,
                            position_y + 105.0, direction, 1);
                return;
            }
            if (!frame_timer && frame_index == 3) {
                play_shared_sound(SystemSoundSwingMedium);
                velocity_x = -4.0f;
                velocity_y = 8.0f;
                acceleration_y = 0.5f;
                float params[3] = {0.0f, 0.0f, 7.0f};
                spawn_offset(PatchouliObjectMelee, 40, 47.0, params, 3);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1) {
            play_shared_sound(SystemSoundSwingMedium);
            velocity_x = -4.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.5f;
            float params[3] = {0.0f, 1.0f, 7.0f};
            spawn_offset(PatchouliObjectMelee, 40, 47.0, params, 3);
        }
        return;
    case FighterAirAttack8A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            play_character_sound(18);
            velocity_x *= 0.5;
            velocity_y = 3.0f;
            acceleration_y = 0.0f;
            float params[3] = {-85.0f, 20.0f, 12.0f};
            spawn_offset(PatchouliObjectMelee, 34, 122.0, params, 3);
        }
        if (sequence_index == 1 && sequence_time >= 30) {
            next_sequence_block();
            acceleration_y = 0.5f;
        }
        return;
    case FighterAirDiveAttack:
        if (attack_state.collision_result) {
            if (++count_0 > 5) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (sequence_index == 1) {
            if (!sequence_time)
                velocity_x = 15.0f;
            if (sequence_time % 8 == 0)
                play_shared_sound(SystemSoundSwingLight);
            if (attack_state.collision_result) {
                if (++count_0 > 5) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (sequence_time > 30) {
                next_sequence_block();
                velocity_y = 6.0f;
                velocity_x *= 0.5;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                set_action(FighterFall);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterFall);
        return;
    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpBeforeContact))
            return;
        velocity_x -= 0.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (attack_state.collision_result) {
            if (++count_0 >= 5 && attack_state.remaining_hits > 0) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 4) {
                play_shared_sound(SystemSoundSwingMedium);
                velocity_x = 12.5f;
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 5) {
                float params[3] = {0.0f, 0.0f, 9.0f};
                spawn_offset(PatchouliObjectMelee, 122, 133.0, params, 3);
            }
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        if (frame_index <= 6) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        } else {
            velocity_x += 0.5;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 6) {
                play_shared_sound(SystemSoundSwingHeavy);
                float params[3] = {0.0f, 0.0f, 10.0f};
                spawn_offset(PatchouliObjectMelee, 101, 111.0, params, 3);
                params[SpawnParamVariant] = 0.0f;
                params[SpawnParamSpeed] = 12.0f;
                ring_spring_wind_ground(params, 101);
            }
            if (!frame_timer && frame_index == 7) {
                velocity_x -= 10.0;
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        if (frame_index > 5) {
            velocity_x -= 3.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 4) {
                velocity_x = 15.0f;
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(PatchouliObjectAttackAAAA, 0, 0.0, params, 3);
            }
            if (!frame_timer && frame_index == 5) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterShotB:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        ground_fan_tick(63, 117.0);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            if (button_held == 1) {
                charge_effect(-12, 100.0);
                return;
            }
            aim(-10.0f, 10.0f);
            count_0 = 1;
            consume_spirit(200, 40);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1) {
            aim(-10.0f, 10.0f);
            count_0 = 1;
            consume_spirit(200, 40);
        }
        return;
    case FighterShot6B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        ground_fan_tick(100, 136.0);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && button_held == 1) {
                charge_effect(-24, 102.0);
                return;
            }
            if (!frame_timer && frame_index == 5) {
                aim(-50.0f, -30.0f);
                count_0 = 1;
                consume_spirit(200, 40);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            aim(-50.0f, -30.0f);
            count_0 = 1;
            consume_spirit(200, 40);
        }
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        ground_fan_tick(103, 63.0);
        if (advance_animation())
            set_action(FighterCrouch);
        if (at_sequence_start(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            if (button_held == 1) {
                charge_effect(55, 132.0);
                return;
            }
            aim(-10.0f, 10.0f);
            count_0 = 1;
            consume_spirit(200, 40);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1) {
            aim(-10.0f, 10.0f);
            count_0 = 1;
            consume_spirit(200, 40);
        }
        return;
    case FighterAirShotB:
        air_fan_motion();
        air_fan_tick(70, 115.0);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4) {
                if (button_held == 1) {
                    charge_effect(40, 190.0);
                    return;
                }
                aim(-10.0f, 10.0f);
                count_0 = 1;
                consume_spirit(200, 40);
            }
            if (!frame_timer && frame_index == 13)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 1) {
                aim(-10.0f, 10.0f);
                count_0 = 1;
                consume_spirit(200, 40);
            }
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.6f;
        }
        return;
    case FighterAirShot2B:
        air_fan_motion();
        air_fan_tick(50, 70.0);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && button_held == 1) {
                charge_effect(40, 190.0);
                return;
            }
            if (!frame_timer && frame_index == 5) {
                aim(40.0f, 60.0f);
                count_0 = 1;
                consume_spirit(200, 40);
            }
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 2) {
                aim(40.0f, 60.0f);
                count_0 = 1;
                consume_spirit(200, 40);
            }
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.6f;
        }
        return;
    case FighterShot4B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (flag_0 > 0) {
            flag_0 = 0;
            if (!sequence_index) {
                float params[3];
                float n = 0.0f;
                attack_state.collision_result = CollisionHitConfirm;
                for (; n < 4.0f; n = n + 1.0) {
                    params[SpawnParamHeading] = n * 40.0 - 60.0;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_offset(PatchouliObjectShot4B, 63, 117.0, params, 3);
                }
            } else {
                float params[3];
                float n = 0.0f;
                attack_state.collision_result = CollisionHitConfirm;
                for (; n < 7.0f; n = n + 1.0) {
                    params[SpawnParamHeading] = n * 25.0 - 75.0;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_offset(PatchouliObjectShot4B, 63, 117.0, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            if (button_held == 1) {
                charge_effect(-12, 100.0);
                return;
            }
            aim(-10.0f, 10.0f);
            flag_0 = 1;
            play_character_sound(0);
            consume_spirit(200, 40);
            charge_card_gauge(30);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1) {
            aim(-10.0f, 10.0f);
            flag_0 = 1;
            play_character_sound(0);
            consume_spirit(200, 40);
            charge_card_gauge(30);
        }
        return;
    case FighterDashShotB:
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        resolve_stage_surface_landing_transition();
        if (frame_index >= 7) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (attack_state.collision_result) {
            if (++count_0 >= 5 && attack_state.remaining_hits > 0) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 4) {
            play_shared_sound(SystemSoundSwingMedium);
            float params[3] = {-30.0f, 20.0f, 8.0f};
            spawn_offset(PatchouliObjectMelee, 96, 127.0, params, 3);
        }
        return;
    case FighterAirShot4B:
        air_fan_motion();
        burst_back_shot_b(70, 115.0);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4) {
                if (button_held == 1) {
                    charge_effect(40, 190.0);
                    return;
                }
                aim(-10.0f, 10.0f);
                flag_0 = 1;
                consume_spirit(200, 40);
                play_character_sound(0);
            }
            if (!frame_timer && frame_index == 13)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 1) {
                aim(-10.0f, 10.0f);
                flag_0 = 1;
                consume_spirit(200, 40);
                play_character_sound(0);
            }
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.6f;
        }
        return;
    case FighterShotC:
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5) {
            attack_state.collision_result = CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(1);
            // The packets are initialized before consume_spirit.
            float params[3];
            params[SpawnParamSpeed] = 5.0f;
            params[SpawnParamVariant] = 0.0f;
            consume_spirit(200, 48);
            for (int angle = 0; angle < 315; angle += 45) {
                params[SpawnParamHeading] = angle;
                spawn_offset(PatchouliObjectShotC, 100, 140.0, params, 3);
            }
            params[SpawnParamVariant] = 2.0f;
            spawn_offset(PatchouliObjectShotC, 100, 140.0, params, 3);
        }
        return;
    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        pair_shot_c_tick(63, 117.0);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            if (button_held == 1) {
                charge_effect(-12, 100.0);
                return;
            }
            count_0 = 1;
            consume_spirit(200, 48);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1) {
            count_0 = 1;
            consume_spirit(200, 48);
        }
        return;
    case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterCrouch);
        if (!sequence_index && frame_index == 5 && !frame_timer) {
            play_character_sound(7);
            float params[3] = {10.0f, 15.0f, 9.0f};
            attack_state.collision_result = CollisionHitConfirm;
            consume_spirit(200, 48);
            charge_card_gauge(50);
            spawn_offset(PatchouliObjectShotC, 100, 56.0, params, 3);
        }
        return;
    case FighterAirShotC:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending() && sequence_index < 1) {
            select_sequence(1);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (frame_timer)
            return;
        if (frame_index == 5) {
            attack_state.collision_result = CollisionHitConfirm;
            consume_spirit(200, 48);
            charge_card_gauge(50);
            play_character_sound(1);
            circle_shot_c();
        }
        if (!frame_timer && frame_index == 15)
            acceleration_y = 0.6f;
        return;
    case FighterAirShot6C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending() && sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (!input_c)
            button_held = 0;
        pair_shot_c_tick(70, 115.0);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4) {
                if (button_held == 1) {
                    charge_effect(-12, 100.0);
                    return;
                }
                count_0 = 1;
                consume_spirit(200, 48);
            }
            if (!frame_timer && frame_index == 13)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 1) {
                count_0 = 1;
                consume_spirit(200, 48);
            }
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.6f;
        }
        return;
    case FighterAirShot2C:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                select_sequence(1);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            play_character_sound(1);
            velocity_x = -4.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.5f;
            attack_state.collision_result = CollisionHitConfirm;
            consume_spirit(200, 48);
            charge_card_gauge(50);
            float params[3];
            params[SpawnParamSpeed] = 20.0f;
            params[SpawnParamVariant] = 5.0f;
            for (int angle = 30; angle < 105; angle += 15) {
                params[SpawnParamHeading] = angle;
                spawn_offset(PatchouliObjectShotC, 40, 45.0, params, 3);
            }
            params[SpawnParamVariant] = 2.0f;
            spawn_offset(PatchouliObjectShotC, 40, 45.0, params, 3);
        }
        return;
    case FighterDashShotC:
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 4) {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(PatchouliObjectMelee, 0, 0.0, params, 3);
            }
            if (!frame_timer && frame_index == 5) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
        }
        return;
    case PatchouliSkillSummerRed: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSummerRed;
        if (!input_b)
            button_held = 0;
        if (velocity_x < 0.0f) {
            velocity_x += 0.75;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 7) {
            if (skill_levels[PatchouliLevelSummerRed] >= 3)
                ground_summer_red_emit(15.0f, 6.0f);
            else
                ground_summer_red_emit(15.0f, 0.0f);
            charge_card_gauge(50);
            consume_spirit(200, 60);
            play_character_sound(3);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            cast_fireball(*this, 60, 114.0, 0.0f, 15.0f, 1.0f);
            int direction = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSmokeA, 200 * static_cast<signed char>(direction) + position_x,
                        position_y, direction, -1);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            velocity_x = -10.0f;
            play_character_sound(3);
        }
        return;
    }
    case PatchouliSkillSummerRed + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSummerRed;
        if (!input_c)
            button_held = 0;
        if (velocity_x < 0.0f) {
            velocity_x += 0.75;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 7) {
            if (skill_levels[PatchouliLevelSummerRed] >= 3)
                ground_summer_red_emit(25.0f, 6.0f);
            else
                ground_summer_red_emit(25.0f, 0.0f);
            charge_card_gauge(50);
            consume_spirit(200, 60);
            play_character_sound(3);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            cast_fireball(*this, 60, 114.0, 0.0f, 25.0f, 1.0f);
            int direction = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSmokeA, 200 * static_cast<signed char>(direction) + position_x,
                        position_y, direction, -1);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            velocity_x = -10.0f;
            play_character_sound(3);
        }
        return;
    }
    case PatchouliSkillSummerRed + SkillAirborne: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSummerRed;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            if (skill_levels[PatchouliLevelSummerRed] >= 3) {
                cast_fireball(*this, 40, 45.0, 60.0f, 15.0f, 6.0f);
            } else {
                cast_fireball(*this, 40, 45.0, 60.0f, 15.0f, 0.0f);
            }
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(3);
            velocity_x = -6.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1) {
            cast_fireball(*this, 40, 45.0, 60.0f, 15.0f, 0.0f);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(3);
            velocity_x = -6.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.45f;
        }

        return;
    }
    case PatchouliSkillSummerRed + SkillAirborneStrong: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSummerRed;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            if (skill_levels[PatchouliLevelSummerRed] >= 3) {
                cast_fireball(*this, 40, 45.0, 45.0f, 15.0f, 6.0f);
            } else {
                cast_fireball(*this, 40, 45.0, 45.0f, 15.0f, 0.0f);
            }
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(3);
            velocity_x = -6.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1) {
            cast_fireball(*this, 40, 45.0, 45.0f, 15.0f, 0.0f);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(3);
            velocity_x = -6.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.45f;
        }

        return;
    }
    case PatchouliSkillSummerFlame:
        attack_state.skill_index = PatchouliLevelSummerFlame;
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (sequence_index == 1) {
            if (sequence_time % 3 == 0) {
                float params[3] = {
                    lookup_orientation_sine_quantized_abs(10 * sequence_time) * 20.0 + 10.0, 18.0f,
                    0.0f};
                spawn_offset(PatchouliObjectSummerFlame, 66, 117.0, params, 3);
            }
            if (sequence_time >= 10 * (skill_levels[PatchouliLevelSummerFlame] + 4) ||
                (sequence_time >= 20 && !button_held)) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            consume_spirit(200, 60);
            charge_card_gauge(50);
            attack_state.collision_result = CollisionHitConfirm;
            play_character_sound(11);
        }
        return;
    case PatchouliSkillSummerFlame + SkillStrong:
        attack_state.skill_index = PatchouliLevelSummerFlame;
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (sequence_index == 1) {
            if (sequence_time % 3 == 0) {
                float params[3] = {
                    lookup_orientation_sine_quantized_abs(10 * sequence_time) * 20.0 - 45.0, 20.0f,
                    0.0f};
                spawn_offset(PatchouliObjectSummerFlame, 66, 117.0, params, 3);
            }
            if (sequence_time >= 10 * (skill_levels[PatchouliLevelSummerFlame] + 4) ||
                (sequence_time >= 20 && !button_held)) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            consume_spirit(200, 60);
            charge_card_gauge(50);
            attack_state.collision_result = CollisionHitConfirm;
            play_character_sound(11);
        }
        return;
    case PatchouliSkillWinterElement:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelWinterElement;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index || frame_timer || frame_index != 5)
            return;
        {
            float params[3] = {0.0f, 30.0f, 4.0f};
            spawn_owned_object_via_manager(
                PatchouliObjectWinterElement, attack_state.opponent->position_x,
                stage_surface_height_at_x(attack_state.opponent), facing, 1, params, 3);
            if (skill_levels[PatchouliLevelWinterElement] >= 3) {
                params[SpawnParamSpeed] = 40.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(
                    PatchouliObjectWinterElement, attack_state.opponent->position_x - 100.0,
                    stage_surface_height_at_x(attack_state.opponent), facing, 1, params, 3);
            }
            if (skill_levels[PatchouliLevelWinterElement] >= 4) {
                params[SpawnParamSpeed] = 40.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(
                    PatchouliObjectWinterElement, attack_state.opponent->position_x + 100.0,
                    stage_surface_height_at_x(attack_state.opponent), facing, 1, params, 3);
            }
            cast_outer_columns(*this);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        return;
    case PatchouliSkillWinterElement + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelWinterElement;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index || frame_timer || frame_index != 5)
            return;
        {
            float params[3] = {0.0f, 30.0f, 4.0f};
            spawn_owned_object_via_manager(
                PatchouliObjectWinterElement, attack_state.opponent->position_x,
                stage_surface_height_at_x(attack_state.opponent), facing, 1, params, 3);
            if (skill_levels[PatchouliLevelWinterElement] >= 3) {
                params[SpawnParamSpeed] = 40.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(
                    PatchouliObjectWinterElement, attack_state.opponent->position_x + 100.0,
                    stage_surface_height_at_x(attack_state.opponent), facing, 1, params, 3);
            }
            if (skill_levels[PatchouliLevelWinterElement] >= 4) {
                params[SpawnParamSpeed] = 40.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(
                    PatchouliObjectWinterElement, attack_state.opponent->position_x - 100.0,
                    stage_surface_height_at_x(attack_state.opponent), facing, 1, params, 3);
            }
            cast_outer_columns(*this);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        return;
    case PatchouliSkillCondensedBubble:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelCondensedBubble;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            float params[3] = {-10.0f, 5.0f, 0.0f};
            if (skill_levels[PatchouliLevelCondensedBubble] >= 4)
                params[SpawnParamVariant] = 3.0f;
            spawn_offset(PatchouliObjectCondensedBubble, 62, 118.0, params, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(12);
            attack_state.collision_result = CollisionHitConfirm;
        }
        return;
    case PatchouliSkillCondensedBubble + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelCondensedBubble;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            float params[3] = {-30.0f, 5.0f, 0.0f};
            if (skill_levels[PatchouliLevelCondensedBubble] >= 4)
                params[SpawnParamVariant] = 3.0f;
            spawn_offset(PatchouliObjectCondensedBubble, 62, 118.0, params, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(12);
            attack_state.collision_result = CollisionHitConfirm;
        }
        return;
    case PatchouliSkillSpringWind: {
        if (!sequence_index || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSpringWind;
        if (!input_b)
            button_held = 0;
        if (sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                zero_velocity_acceleration();
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(PatchouliObjectSpringWind, 0, 100.0, params, 3);
            }
            if (sequence_time % 10 == 0) {
                double y = position_y;
                if (y - stage_surface_height_at_x(this) < 200.0) {
                    float params[3];
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamSpeed] = 12.0f;
                    ring_spring_wind_surface(params);
                }
            }
            if (sequence_time >= 34) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            play_character_sound(6);
            charge_card_gauge(50);
            consume_spirit(200, 60);
            velocity_y = 7.0f;
            acceleration_y = 0.4f;
            skill_pushback_speed = 14.5f;
        }
        return;
    }
    case PatchouliSkillSpringWind + SkillStrong: {
        if (!sequence_index || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSpringWind;
        if (!input_c)
            button_held = 0;
        if (sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                zero_velocity_acceleration();
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(PatchouliObjectSpringWind, 0, 100.0, params, 3);
            }
            if (sequence_time % 10 == 0) {
                double y = position_y;
                if (y - stage_surface_height_at_x(this) < 500.0) {
                    float params[3];
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamSpeed] = 12.0f;
                    ring_spring_wind_surface(params);
                }
            }
            if (sequence_time >= 34) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            play_character_sound(6);
            charge_card_gauge(50);
            consume_spirit(200, 60);
            velocity_y = 12.5f;
            acceleration_y = 0.4f;
            skill_pushback_speed = 18.5f;
        }
        return;
    }
    case PatchouliSkillFlashOfSpring:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelFlashOfSpring;
        if (!input_b)
            button_held = 0;
        if (sequence_index == 1) {
            if (button_held && (input_a > 0 || input_c > 0)) {
                select_sequence(3);
                return;
            }
            if (sequence_time >= 120 || !button_held) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(3)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(PatchouliObjectFlashOfSpring, 100, 110.0, params, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(14);
            attack_state.collision_result = CollisionHitConfirm;
        }
        return;
    case PatchouliSkillFlashOfSpring + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelFlashOfSpring;
        if (!input_c)
            button_held = 0;
        if (sequence_index == 1) {
            if (button_held && (input_a > 0 || input_b > 0)) {
                select_sequence(3);
                return;
            }
            if (sequence_time >= 120 || !button_held) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(3)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(PatchouliObjectFlashOfSpring, 100, 110.0, params, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            play_character_sound(14);
            attack_state.collision_result = CollisionHitConfirm;
        }
        return;
    case PatchouliSkillAutumnEdge:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelAutumnEdge;
        if (!input_b)
            button_held = 0;
        if (sequence_index <= 1) {
            if (state_0 == 1) {
                float limit;
                if (skill_levels[PatchouliLevelAutumnEdge] <= 3)
                    limit = 4.0f;
                if (skill_levels[PatchouliLevelAutumnEdge] <= 2)
                    limit = 3.0f;
                if (skill_levels[PatchouliLevelAutumnEdge] <= 0)
                    limit = 2.0f;
                if (skill_levels[PatchouliLevelAutumnEdge] >= 4)
                    limit = 5.0f;
                if (count_1 % 7 == 0 && counter_2 <= limit) {
                    play_character_sound(count_1 % 7);
                    if (counter_2 == 0.0f) {
                        float params[3] = {0.0f, 40.0f, 0.0f};
                        orbit_autumn_edge(params);
                    } else {
                        float params[3] = {counter_2 * 7.0, 40.0f, 0.0f};
                        orbit_autumn_edge(params);
                        params[SpawnParamHeading] = counter_2 * -7.0;
                        orbit_autumn_edge(params);
                    }
                    counter_2 += 1.0;
                }
            }
            ++count_1;
            if ((!button_held && sequence_time >= 10) || sequence_time >= 90) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            charge_card_gauge(50);
            consume_spirit(200, 60);
            attack_state.collision_result = CollisionHitConfirm;
            state_0 = 1;
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 1) {
            state_0 = 2;
            play_character_sound(8);
        }
        return;

    case PatchouliSkillAutumnEdge + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelAutumnEdge;
        if (!input_c)
            button_held = 0;
        if (sequence_index <= 1) {
            if (state_0 == 1) {
                float limit;
                if (skill_levels[PatchouliLevelAutumnEdge] <= 3)
                    limit = 4.0f;
                if (skill_levels[PatchouliLevelAutumnEdge] <= 2)
                    limit = 3.0f;
                if (skill_levels[PatchouliLevelAutumnEdge] <= 0)
                    limit = 2.0f;
                if (skill_levels[PatchouliLevelAutumnEdge] >= 4)
                    limit = 5.0f;
                if (count_1 % 7 == 0 && counter_2 <= limit) {
                    play_character_sound(count_1 % 7);
                    if (counter_2 == 0.0f) {
                        float params[3] = {0.0f, 40.0f, 0.0f};
                        orbit_autumn_edge(params);
                    } else {
                        float params[3] = {counter_2 * 7.0, 40.0f, 0.0f};
                        orbit_autumn_edge(params);
                        params[SpawnParamHeading] = counter_2 * -7.0;
                        orbit_autumn_edge(params);
                    }
                    counter_2 += 1.0;
                }
            }
            ++count_1;
            if ((!button_held && sequence_time >= 10) || sequence_time >= 90) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            charge_card_gauge(50);
            consume_spirit(200, 60);
            attack_state.collision_result = CollisionHitConfirm;
            state_0 = 1;
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 1) {
            state_0 = 2;
            play_character_sound(8);
        }
        return;
    case PatchouliSkillAutumnBlade:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelAutumnBlade;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 5) {
            play_character_sound(16);
            aim(-45.0f, 45.0f);
            float params[3] = {angle_2, 15.0f, 0.0f};
            spawn_offset(PatchouliObjectAutumnBlade, 70, 110.0, params, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            attack_state.collision_result = CollisionHitConfirm;
        }
        return;
    case PatchouliSkillAutumnBlade + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelAutumnBlade;
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 5) {
            play_character_sound(16);
            aim(-45.0f, 45.0f);
            float params[3] = {angle_2 + 45.0, 15.0f, 0.0f};
            spawn_offset(PatchouliObjectAutumnBlade, 70, 110.0, params, 3);
            params[SpawnParamHeading] = angle_2 - 45.0;
            params[SpawnParamSpeed] = 15.0f;
            params[SpawnParamVariant] = 0.0f;
            spawn_offset(PatchouliObjectAutumnBlade, 70, 110.0, params, 3);
            consume_spirit(200, 60);
            charge_card_gauge(50);
            attack_state.collision_result = CollisionHitConfirm;
        }
        return;
    case PatchouliSkillAutumnBlade + SkillAirborne:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelAutumnBlade;
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending() && sequence_index < 1) {
            select_sequence(1);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 5) {
                play_character_sound(16);
                aim(-45.0f, 45.0f);
                float params[3] = {angle_2, 15.0f, 0.0f};
                spawn_offset(PatchouliObjectAutumnBlade, 60, 110.0, params, 3);
                consume_spirit(200, 60);
                charge_card_gauge(50);
                attack_state.collision_result = CollisionHitConfirm;
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        return;
    case PatchouliSkillAutumnBlade + SkillAirborneStrong:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelAutumnBlade;
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending() && sequence_index < 1) {
            select_sequence(1);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 5) {
                play_character_sound(16);
                aim(-45.0f, 45.0f);
                float params[3] = {angle_2 + 45.0, 15.0f, 0.0f};
                spawn_offset(PatchouliObjectAutumnBlade, 60, 110.0, params, 3);
                params[SpawnParamHeading] = angle_2 - 45.0;
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = 0.0f;
                spawn_offset(PatchouliObjectAutumnBlade, 60, 110.0, params, 3);
                consume_spirit(200, 60);
                charge_card_gauge(50);
                attack_state.collision_result = CollisionHitConfirm;
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        return;
    case PatchouliSkillSlot3Form2:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSlot3Form2;
        if (!input_b)
            button_held = 0;
        if (!sequence_index && count_0 > 0) {
            if (count_0 % 4 == 1 && count_0 < 35) {
                float params[3];
                params[SpawnParamSpeed] = 40.0f;
                params[SpawnParamVariant] = 0.0f;
                params[SpawnParamHeading] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + 15.0;
                spawn_owned_object_via_manager(
                    PatchouliObjectUnlistedSkillSlot4,
                    (static_cast<unsigned>(selector_random_roll(300))) + position_x - 150.0,
                    (static_cast<unsigned>(selector_random_roll(75))) + position_y + 150.0, facing,
                    1, params, 3);
            }
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 5) {
            charge_card_gauge(50);
            consume_spirit(200, 60);
            attack_state.collision_result = CollisionHitConfirm;
            count_0 = 1;
            play_character_sound(8);
        }
        return;
    case PatchouliSkillSlot3Form2 + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelSlot3Form2;
        if (!input_c)
            button_held = 0;
        if (!sequence_index && count_0 > 0) {
            if (count_0 % 4 == 1 && count_0 < 35) {
                float params[3];
                params[SpawnParamSpeed] = 40.0f;
                params[SpawnParamVariant] = 0.0f;
                params[SpawnParamHeading] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + 15.0;
                spawn_owned_object_via_manager(
                    PatchouliObjectUnlistedSkillSlot4,
                    (static_cast<unsigned>(selector_random_roll(300))) + position_x - 150.0,
                    (static_cast<unsigned>(selector_random_roll(75))) + position_y + 150.0, facing,
                    1, params, 3);
            }
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 5) {
            charge_card_gauge(50);
            consume_spirit(200, 60);
            attack_state.collision_result = CollisionHitConfirm;
            count_0 = 1;
            play_character_sound(8);
        }
        return;
    case PatchouliSkillDoyouSpear:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelDoyouSpear;
        if (flag_0 == 1) {
            float limit = 4.0f;
            if (skill_levels[PatchouliLevelDoyouSpear] == 4)
                limit = 7.0f;
            if (skill_levels[PatchouliLevelDoyouSpear] <= 3)
                limit = 6.0f;
            if (skill_levels[PatchouliLevelDoyouSpear] <= 2)
                limit = 5.0f;
            if (skill_levels[PatchouliLevelDoyouSpear] <= 0)
                limit = 4.0f;
            if (reset_only_short_1 % 5 == 0 && counter_2 <= limit) {
                float params[4] = {0.0f, 0.0f, 0.0f, counter_2 * 4.0};
                spawn_owned_object_via_manager(
                    PatchouliObjectDoyouSpear,
                    (lookup_orientation_cosine_quantized_abs(-counter_2 * 140.0) * 100.0 + 200.0) *
                            facing +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-counter_2 * 140.0) * 25.0, facing, 1,
                    params, 4);
                counter_2 += 1.0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            charge_card_gauge(50);
            consume_spirit(200, 60);
            attack_state.collision_result = CollisionHitConfirm;
            flag_0 = 1;
            play_character_sound(9);
        }
        return;
    case PatchouliSkillDoyouSpear + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelDoyouSpear;
        if (flag_0 == 1) {
            // The scratch cap is undefined for skill levels above 4.
            float limit;
            if (skill_levels[PatchouliLevelDoyouSpear] == 4)
                limit = 7.0f;
            if (skill_levels[PatchouliLevelDoyouSpear] <= 3)
                limit = 6.0f;
            if (skill_levels[PatchouliLevelDoyouSpear] <= 2)
                limit = 5.0f;
            if (skill_levels[PatchouliLevelDoyouSpear] <= 0)
                limit = 4.0f;
            if (reset_only_short_1 % 5 == 0 && counter_2 <= limit) {
                float params[4] = {0.0f, 0.0f, 0.0f, counter_2 * 4.0};
                spawn_owned_object_via_manager(
                    PatchouliObjectDoyouSpear,
                    (lookup_orientation_cosine_quantized_abs(-counter_2 * 140.0) * 100.0 + 450.0) *
                            facing +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-counter_2 * 140.0) * 25.0, facing, 1,
                    params, 4);
                counter_2 += 1.0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            charge_card_gauge(50);
            consume_spirit(200, 60);
            attack_state.collision_result = CollisionHitConfirm;
            flag_0 = 1;
            play_character_sound(9);
        }
        return;
    case PatchouliSkillEmeraldCity:
    case PatchouliSkillEmeraldCity + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = PatchouliLevelEmeraldCity;
        if (!input_b)
            button_held = 0;
        if (sequence_index == 1 && sequence_time >= 40) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            shake_camera(5.0f);
            play_character_sound(17);
            float params[3];
            params[SpawnParamHeading] = -95.0f;
            params[SpawnParamSpeed] = 100.0f;
            if (skill_levels[PatchouliLevelEmeraldCity] >= 4) {
                params[SpawnParamVariant] = 3.0f;
                spawn_offset(PatchouliObjectEmeraldCity, -110, -480.0, params, 3);
                int direction = -facing;
                float y = position_y - 480.0;
                float x = 110 * facing + position_x;
                spawn_owned_object_via_manager(PatchouliObjectEmeraldCity, x, y, direction, 1,
                                               params, 3);
            } else {
                params[SpawnParamVariant] = 0.0f;
                spawn_offset(PatchouliObjectEmeraldCity, -100, -320.0, params, 3);
                int direction = -facing;
                float y = position_y - 320.0;
                float x = 100 * facing + position_x;
                spawn_owned_object_via_manager(PatchouliObjectEmeraldCity, x, y, direction, 1,
                                               params, 3);
            }
            consume_spirit(200, 60);
            charge_card_gauge(50);
            attack_state.collision_result = CollisionHitConfirm;
        }
        return;
    case PatchouliStonesShort:
    case PatchouliStonesLong: {
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            bool const longer = current_action == PatchouliStonesLong;
            element_orb_ticks = longer ? StonesLongTicks : StonesShortTicks;
            attack_state.collision_result = CollisionHitConfirm;
            charge_card_gauge(50);
            consume_spirit(longer ? StonesLongSpirit : StonesShortSpirit, 0);
            play_character_sound(59);
            float params[3];
            for (float n = 0.0f; n < 5.0f; n = n + 1.0) {
                params[SpawnParamHeading] = 72.0 * n;
                params[SpawnParamRadius1] = 0.0f;
                params[SpawnParamVariant] = n;
                spawn_offset(ELEMENT_ORB, 0, 100.0, params, 3);
            }
        }
        return;
    }
    case FighterSkillActionLast:
        if (count_0 > 0 && frame_index < 7 && count_0 < 12) {
            random_2 = mt19937_next_u32() % 35u;
            float params[3];
            params[SpawnParamHeading] = -20 - random_2;
            params[SpawnParamSpeed] = static_cast<short>(mt19937_next_u32() % 5u + 10);
            params[SpawnParamVariant] = 0.0f;
            int direction = static_cast<unsigned char>(facing);
            float x = 20 * static_cast<signed char>(direction) * (count_0 + 1) + position_x;
            spawn_owned_object_via_manager(PatchouliObjectUnlistedSkill, x, position_y, direction,
                                           1, params, 3);
            params[SpawnParamHeading] = mt19937_next_u32() % 360u;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            direction = static_cast<unsigned char>(facing);
            x = 20 * static_cast<signed char>(direction) * (count_0 + 1) + position_x;
            spawn_owned_object_via_manager(PatchouliObjectShotC, x, position_y, direction, 1,
                                           params, 3);
            if (count_0 == 1) {
                play_character_sound(0);
                consume_spirit(200, 60);
            }
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            count_0 = 1;
        return;
    case PatchouliSpellStElmoPillar:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3)
                spell_flash(-33, 170.0, 3);
            if (!frame_timer) {
                if (frame_index == 4) {
                    float params[3] = {0.0f, 0.0f, 0.0f};
                    spawn_offset(PatchouliObjectStElmoPillarB, 66, 67.0, params, 3);
                }
                if (!frame_timer && frame_index == 5) {
                    float params[3] = {0.0f, 0.0f, 0.0f};
                    spawn_offset(PatchouliObjectStElmoPillarA, -55, 230.0, params, 3);
                    play_character_sound(50);
                }
            }
        }
        return;
    case PatchouliSpellNoachianDeluge:
        resolve_stage_surface_landing_transition();
        if (count_0 > 0) {
            ++count_0;
            spread_0 += 0.5;
            if (count_0 % 2 == 1 && count_1 < 20) {
                float params[3] = {lookup_orientation_sine_quantized_abs(10 * count_0) * spread_0,
                                   25.0f, 1.0f};
                spawn_offset(PatchouliObjectNoachianDeluge, 63, 117.0, params, 3);
                params[SpawnParamHeading] =
                    lookup_orientation_sine_quantized_abs(10 * count_0) * -spread_0;
                params[SpawnParamSpeed] = 25.0f;
                params[SpawnParamVariant] = 1.0f;
                spawn_offset(PatchouliObjectNoachianDeluge, 63, 117.0, params, 3);
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(PatchouliObjectNoachianDeluge, 63, 117.0, params, 3);
                play_character_sound(2);
                ++count_1;
            }
        }
        if (sequence_index == 1 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            sequence_time = 0;
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3)
                spell_flash(33, 188.0, 2);
            if (!frame_timer && frame_index == 4)
                count_0 = 1;
        }
        return;
    case PatchouliSpellElementalHarvester:
        if (!sequence_index || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (at_sequence_start(0))
            spell_flash(30, 95.0, 2);
        if (sequence_index == 1) {
            if (attack_state.collision_result) {
                if (++count_0 >= 8) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (!frame_index && !frame_timer)
                play_character_sound(52);
            velocity_y -= acceleration_y;
            if (sequence_time >= 180) {
                set_action(FighterFall);
                acceleration_y = 0.5f;
                return;
            }
            if (sequence_time % 5 == 0) {
                float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_offset(PatchouliObjectElementalHarvester, 0, 100.0, params, 3);
            }
            if (has_crossed_stage_surface_while_descending()) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            sequence_time = 0;
            velocity_x = 2.0f;
            velocity_y = 3.5f;
            acceleration_y = 0.05f;
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(PatchouliObjectElementalHarvester, position_x,
                                           position_y + 100.0, facing, -1, params, 3);
            params[SpawnParamHeading] = 30.0f;
            params[SpawnParamRadius1] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            orbit_elemental_harvester(params, 150.0);
            params[SpawnParamHeading] = -90.0f;
            params[SpawnParamRadius1] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            orbit_elemental_harvester(params, 150.0);
            params[SpawnParamHeading] = 150.0f;
            params[SpawnParamRadius1] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            orbit_elemental_harvester(params, 150.0);
            for (float n = 0.0f; n < 4.0f; n = n + 1.0) {
                params[SpawnParamHeading] = n * 90.0 + 45.0;
                params[SpawnParamRadius1] = 100.0f;
                params[SpawnParamVariant] = 2.0f;
                orbit_elemental_harvester(params, 100.0);
            }
        }
        return;
    case PatchouliSpellRoyalFlare:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if ((sequence_index == 1 && sequence_time > 120) ||
            (sequence_index == 2 && sequence_time > 60)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            sequence_time = 0;
        if (!sequence_index && frame_index == 6 && !frame_timer) {
            pending_time_stop = 40;
            play_shared_sound(SystemSoundSpellDeclare);
            int direction = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        20 * static_cast<signed char>(direction) + position_x, position_y + 240.0,
                        direction, 1);
            float params[3] = {0.0f, 0.0f, 0.0f};
            // Adds 20 in world X, not 20 * facing.
            spawn_owned_object_via_manager(PatchouliObjectRoyalFlare, position_x + 20.0,
                                           position_y + 240.0, facing, 1, params, 3);
            if (chain.flare_running) {
                cut_in.start();
            } else {
                use_hand_card(0, 5, 60);
                advance_weather_forecast();
            }
            play_character_sound(53);
        }
        return;
    case PatchouliSpellSilentSelene:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if ((sequence_index == 1 && sequence_time >= 90) ||
            (sequence_index == 2 && sequence_time >= 90)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 2)
            spell_flash(-10, 85.0, 4);
        if (at_sequence_start(1)) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(PatchouliObjectSilentSelene, position_x, position_y,
                                           facing, -1, params, 3);
            params[SpawnParamGrowth1] = 0.3f;
            params[SpawnParamVariant] = 8.0f;
            spawn_owned_object_via_manager(PatchouliObjectSilentSelene, position_x, position_y,
                                           facing, -1, params, 3);
            play_character_sound(55);
            sequence_time = 0;
        }
        return;
    case CAST_ELEMENT_ORBS:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index == 1 && sequence_time > 40) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            element_orb_ticks = 1200;
            play_character_sound(59);
            float params[3];
            for (float n = 0.0f; n < 5.0f; n = n + 1.0) {
                params[SpawnParamHeading] = 72.0 * n;
                params[SpawnParamRadius1] = 0.0f;
                params[SpawnParamVariant] = n;
                spawn_offset(ELEMENT_ORB, 0, 100.0, params, 3);
            }
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            spell_flash(-51, 75.0, 5);
        return;
    case PatchouliSpellJellyfishPrincess:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index == 1 && sequence_time >= 32) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4)
            spell_flash(30, 95.0, 3);
        if (at_sequence_start(1)) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(PatchouliObjectJellyfishPrincess, 0, 210.0, params, 3);
            play_character_sound(12);
        }
        return;
    case PatchouliSpellSatelliteHimawari:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4)
                spell_flash(30, 100.0, 3);
            if (!frame_timer && frame_index == 9) {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(PatchouliObjectSatelliteHimawari, position_x,
                                               position_y + 210.0, facing, -1, params, 3);
                params[SpawnParamHeading] = 180.0f;
                params[SpawnParamVariant] = 1.0f;
                spawn_owned_object_via_manager(PatchouliObjectSatelliteHimawari, position_x,
                                               position_y + 210.0, facing, -1, params, 3);
                play_character_sound(57);
            }
        }
        return;
    case PatchouliSpellPhotosynthesis:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index == 1 && sequence_time >= 48) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(PatchouliObjectPhotosynthesis, position_x, 0.0f, facing,
                                           -1, params, 3);
            play_character_sound(58);
        }
        if (!sequence_index && !frame_timer && frame_index == 2)
            spell_flash(13, 86.0, 3);
        return;
    case PatchouliSpellNoachianDeluge + SpellAirborne:
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        else {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (count_0 > 0) {
            ++count_0;
            spread_0 += 0.5;
            if (count_0 % 2 == 1 && count_1 < 20) {
                float params[3] = {lookup_orientation_sine_quantized_abs(10 * count_0) * spread_0,
                                   25.0f, 1.0f};
                spawn_offset(PatchouliObjectNoachianDeluge, 71, 115.0, params, 3);
                params[SpawnParamHeading] =
                    lookup_orientation_sine_quantized_abs(10 * count_0) * -spread_0;
                params[SpawnParamSpeed] = 25.0f;
                params[SpawnParamVariant] = 1.0f;
                spawn_offset(PatchouliObjectNoachianDeluge, 71, 115.0, params, 3);
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(PatchouliObjectNoachianDeluge, 71, 115.0, params, 3);
                play_character_sound(2);
                ++count_1;
            }
        }
        if (sequence_index == 1 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_time) {
            if (at_sequence_start(1))
                sequence_time = 0;
            if (at_sequence_start(3)) {
                set_action(FighterFall);
                return;
            }
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3)
                spell_flash(41, 192.0, 2);
            if (!frame_timer && frame_index == 4)
                count_0 = 1;
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 2)
            acceleration_y = 0.5f;
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 7) {
            play_shared_sound(SystemSoundSpiritualStrike);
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
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(PatchouliObjectMelee, 0, 0.0, params, 3);
            }
            if (!frame_timer && frame_index == 5) {
                play_shared_sound(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
        }
        return;
    case PatchouliAkibaSummerPattern:
        if (!sequence_index || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (at_sequence_start(1)) {
            play_character_sound(11);
            angle_0 = -90.0f;
            float dx = (attack_state.opponent->position_x - position_x) * facing;
            angle_0 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx) - 90.0;
            angle_2 = angle_0 + 180.0;
            velocity_x = 3.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(6)));
            velocity_y =
                static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) * 0.1f + 5.5;
            acceleration_y = 0.05f;
        }
        return;
    case PatchouliJellyfishPrincessPatternA:
        if (sequence_index == 1 || sequence_index == 2) {
            if (sequence_index == 1 && velocity_y < 4.0f) {
                next_sequence_block();
                return;
            }
            velocity_y -= acceleration_y;
        }
        if (sequence_index == 3) {
            velocity_x *= 0.98f;
            velocity_y = 0.98f * velocity_y;
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (at_sequence_start(1)) {
            velocity_x = 3.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(6)));
            velocity_y =
                static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) * 0.1f + 5.5;
            acceleration_y = 0.1f;
        }
        return;
    case PatchouliJellyfishPrincessPatternB:
        if (sequence_index <= 1) {
            if (at_sequence_start(0)) {
                if (position_x < 640.0f)
                    target_x_4 =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(360))) +
                        700.0;
                else
                    target_x_4 = 580.0 - static_cast<float>(
                                             static_cast<unsigned>(selector_random_roll(360)));
                target_y_3 =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(260))) + 60.0;
                if (position_x > target_x_4)
                    facing = -1;
                else
                    facing = 1;
            }
            velocity_x = (target_x_4 - position_x) * 0.02f * facing;
            velocity_y = 0.02f * (target_y_3 - position_y);
            if (velocity_x > 6.0f)
                velocity_x = 6.0f;
            if (velocity_y > 6.0f)
                velocity_y = 6.0f;
            float dy = target_y_3 - position_y;
            double vertical_square = square_float_value(dy);
            float dx = target_x_4 - position_x;
            if (square_float_value(dx) + vertical_square <= 900.0) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x *= 0.98f;
            velocity_y = 0.98f * velocity_y;
        }
        if (advance_animation()) {
            set_action(PatchouliJellyfishPrincessPatternA);
            select_sequence(3);
        }
        return;
    case PatchouliSunshineReflectorPattern:
        if (sequence_index == 1 || sequence_index == 2) {
            if (sequence_index == 1 && sequence_time >= 32) {
                next_sequence_block();
                return;
            }
            velocity_y -= acceleration_y;
            if (velocity_y < 0.0f)
                velocity_y = 0.0f;
            velocity_x = (640.0 - position_x) * (-0.1f);
            if (velocity_x > 10.0f)
                velocity_x = 10.0f;
            if (velocity_x < -10.0f)
                velocity_x = -10.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            facing = -1;
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
        }
        return;
    case FighterStorySpellDeclare:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 7) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            show_spell_background(2, -1);
            restore_health_to_max();
            control_step = 0;
            control_phase = 1;
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            control_delay = 0;
            cpu_combo_roll = 0;
            play_shared_sound(SystemSoundSpellDeclare);
        }
        return;
    case FighterStoryEntranceLeap:
        if (!sequence_index) {
            velocity_y -= 0.3f;
            if (has_crossed_stage_surface_while_descending()) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                play_shared_sound(SystemSoundLand);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (position_y <= 150.0f) {
                play_character_sound(6);
                select_sequence(1);
                zero_velocity_acceleration();
                acceleration_y = 0.2f;
                velocity_y = 4.0f;
                float params[3];
                params[SpawnParamVariant] = 0.0f;
                params[SpawnParamSpeed] = 12.0f;
                ring_spring_wind_surface(params);
                return;
            }
        }
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                select_sequence(3);
                position_x = 480.0f;
                position_y = stage_surface_height_at_x(this);
                play_shared_sound(SystemSoundLand);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (position_y <= 150.0f) {
                play_character_sound(6);
                select_sequence(1);
                zero_velocity_acceleration();
                acceleration_y = 0.2f;
                velocity_y = 4.0f;
                float params[3];
                params[SpawnParamVariant] = 0.0f;
                params[SpawnParamSpeed] = 12.0f;
                ring_spring_wind_surface(params);
                return;
            }
        }
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                play_shared_sound(SystemSoundLand);
                select_sequence(3);
                position_x = 800.0f;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        return;

    default:
        update_common_action_state();
        return;
    }
    advance_animation();
}
