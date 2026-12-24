#include "battle/effects/EffectIds.hpp"
#include "audio/SystemSounds.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/remilia/RemiliaActions.hpp"

using namespace th105;

// 0x00545090: per-frame behaviour of Remilia's current action.
__forceinline bool Remilia::entry(short seq)
{
    return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
}

__forceinline void Remilia::dash_dust(bool reverse)
{
    double base = position_x + 50.0;
    if (reverse) {
        emit_effect(CommonEffectDashLineAlternate,
                    base - static_cast<float>(mt19937_next_u32() % 100u),
                    (mt19937_next_u32() % 200u) + position_y, -facing, 1);
    } else {
        emit_effect(CommonEffectDashLineAlternate,
                    base - static_cast<float>(mt19937_next_u32() % 100u),
                    (mt19937_next_u32() % 200u) + position_y, facing, 1);
    }
}

__forceinline void Remilia::dash_effects(bool reverse, double height, bool ahead)
{
    if (reverse) {
        emit_effect(CommonEffectDashRing,
                    ahead ? static_cast<float>(80 * static_cast<signed char>(-facing) + position_x)
                          : position_x,
                    position_y + height, -facing, 1);
        emit_effect(CommonEffectDashBurst, position_x, position_y + height, -facing, 1);
    } else {
        emit_effect(CommonEffectDashRing,
                    ahead ? static_cast<float>(80 * facing + position_x) : position_x,
                    position_y + height, facing, 1);
        emit_effect(CommonEffectDashBurst, position_x, position_y + height, facing, 1);
    }
    play_shared_sound(SystemSoundDash);
}

__forceinline void Remilia::idle_motion()
{
    if (!carry_dash_momentum) {
        zero_velocity_acceleration();
        return;
    }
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

__forceinline void Remilia::ground_face()
{
    if (position_x > attack_state.opponent->position_x)
        facing = -1;
    if (position_x < attack_state.opponent->position_x)
        facing = 1;
}

__forceinline void Remilia::normal_jump(float vx, float vy)
{
    if (!sequence_index) {
        resolve_stage_surface_landing_transition();
        if (!sequence_index && !carry_dash_momentum)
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
    advance_animation();
    if (entry(1)) {
        velocity_x = vx;
        velocity_y = vy;
        acceleration_y = 0.95f;
        carry_dash_momentum = 0;
    }
}

__forceinline void Remilia::spawn_offset(int object, int xoff, double height, float *params,
                                         int count)
{
    spawn_owned_object_via_manager(
        object, xoff == 0 ? position_x : static_cast<float>(xoff * facing + position_x),
        position_y + height, facing, 1, params, count);
}

__forceinline void Remilia::recovery_jump(float vx, float vy)
{
    if (!sequence_index || sequence_index == 3)
        resolve_stage_surface_landing_transition();
    else {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(3);
            return;
        }
    }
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
    if (sequence_index == 3 && frame_index == 2 && !frame_timer)
        ground_face();
    if (entry(1)) {
        velocity_y = vy;
        velocity_x = vx;
        acceleration_y = 0.75f;
    }
}

__forceinline void Remilia::decelerate(double amount, bool clear)
{
    velocity_x -= amount;
    if (velocity_x < 0.0f) {
        velocity_x = 0.0f;
        if (clear)
            carry_dash_momentum = 0;
    }
}

__forceinline void Remilia::spawn_melee(float variant)
{
    float params[3] = {0.0f, 0.0f, variant};
    spawn_owned_object_via_manager(RemiliaObjectMelee, position_x, position_y, facing, 1, params,
                                   3);
}

__forceinline void Remilia::rearm_hit_periodically()
{
    if (attack_state.collision_result && ++count_0 > 5) {
        attack_state.collision_result = 0;
        count_0 = 0;
    }
}

__forceinline void Remilia::aim_shot_b(float low, float high)
{
    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y,
                             (attack_state.opponent->position_x - position_x) * facing);
    if (angle_2 < low)
        angle_2 = low;
    if (angle_2 > high)
        angle_2 = high;
}

__forceinline void Remilia::charge(int xoff, double y)
{
    emit_effect(CommonEffectShockwave,
                xoff == 0  ? position_x
                : xoff < 0 ? static_cast<float>(position_x - (-xoff) * facing)
                           : static_cast<float>(xoff * facing + position_x),
                position_y + y, facing, 1);
    next_sequence_block();
}

__forceinline void Remilia::fan_shot_b(int count, int random_range, double bias, double speed,
                                       int x, double y)
{
    float params[3];
    for (int n = 0; n < count; ++n) {
        params[SpawnParamHeading] =
            (static_cast<float>(static_cast<unsigned>(selector_random_roll(random_range)))) +
            (angle_2 - bias);
        params[SpawnParamSpeed] = n + speed;
        params[SpawnParamVariant] = 0.0f;
        spawn_offset(RemiliaObjectShotB, x, y, params, 3);
    }
}

__forceinline void Remilia::fire_shot_b(float low, float high, int count, int range, double bias,
                                        double speed, int x, double y, bool air)
{
    attack_state.collision_result = th105::CollisionHitConfirm;
    aim_shot_b(low, high);
    consume_spirit(200, 45);
    if (air) {
        velocity_x = -4.0f;
        velocity_y = 9.0f;
        acceleration_y = 0.65f;
    }
    charge_card_gauge(30);
    play_character_sound(0);
    fan_shot_b(count, range, bias, speed, x, y);
}

__forceinline void Remilia::air_shot_b(float low, float high, int x, double y)
{
    if (sequence_index == 2)
        resolve_stage_surface_landing_transition();
    if (!input_b)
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
    if (advance_animation())
        set_action(FighterStand);
    if (entry(1) || entry(2)) {
        set_action(FighterFall);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 3 && button_held == 1) {
            charge(-22, 96.0);
            return;
        }
        if (!frame_timer && frame_index == 4)
            fire_shot_b(low, high, 6, 20, 10.0, 15.0, x, y, true);
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 2)
        fire_shot_b(low, high, 10, 30, 15.0, 10.0, x, y, true);
}

__forceinline void Remilia::spawn_shot_c(float angle, float speed, int x, double y)
{
    float params[3] = {angle, speed, 0.0f};
    spawn_offset(RemiliaObjectShotC, x, y, params, 3);
    play_character_sound(1);
}

__forceinline void Remilia::start_shot_c(int x, double y, float angle)
{
    attack_state.collision_result = th105::CollisionHitConfirm;
    consume_spirit(200, 60);
    charge_card_gauge(50);
    spawn_shot_c(angle, 12.0f, x, y);
}

__forceinline void Remilia::ring_demon_lord_walk_a()
{
    float params[3];
    params[SpawnParamVariant] = 0.0f;
    params[SpawnParamSpeed] = 30.0f;
    for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
        params[SpawnParamHeading] =
            (static_cast<float>(static_cast<unsigned>(selector_random_roll(25)))) + n * 45.0;
        signed char layer =
            2 * (lookup_orientation_sine_quantized_abs(params[SpawnParamHeading]) >= 0.0) - 1;
        spawn_owned_object_via_manager(RemiliaObjectDemonLordWalkA, position_x, position_y, facing,
                                       layer, params, 3);
    }
}

__forceinline void Remilia::spawn_vampire_claw(float variant)
{
    float params[3] = {0.0f, 0.0f, variant};
    spawn_owned_object_via_manager(RemiliaObjectVampireClaw, position_x, position_y, facing, 1,
                                   params, 3);
}

__forceinline void Remilia::ring_servant_flier(float speed, bool charged)
{
    play_character_sound(11);
    attack_state.collision_result = th105::CollisionHitConfirm;
    consume_spirit(200, 120);
    charge_card_gauge(50);
    switch (skill_levels[RemiliaLevelServantFlier]) {
    case 0:
        shot_count_1 = charged ? 5.0f : 3.0f;
        break;
    case 1:
    case 2:
    case 3:
        shot_count_1 = charged ? 6.0f : 4.0f;
        break;
    case 4:
        shot_count_1 = charged ? 7.0f : 5.0f;
        break;
    }
    float params[4];
    for (float n = 0.0f; n < shot_count_1; n = n + 1.0) {
        params[SpawnParamHeading] = 360.0 * n / shot_count_1;
        params[SpawnParamSpeed] = speed;
        params[SpawnParamVariant] = 0.0f;
        params[SpawnParamDuration3] = n * 5.0 + 60.0;
        spawn_offset(RemiliaObjectServantFlier, 40, 102.0, params, 4);
    }
    params[SpawnParamVariant] = 2.0f;
    spawn_offset(RemiliaObjectServantFlier, 40, 102.0, params, 3);
    params[SpawnParamVariant] = 3.0f;
    spawn_offset(RemiliaObjectServantFlier, 40, 102.0, params, 3);
}

__forceinline void Remilia::ground_servant_flier(unsigned &control, float speed)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 1;
    if (!control)
        button_held = 0;
    if (advance_animation())
        set_action(FighterStand);
    if (entry(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 3 && button_held) {
            charge(0, 107.0);
            return;
        }
        if (!frame_timer && frame_index == 5)
            ring_servant_flier(speed, false);
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 3)
        ring_servant_flier(speed, true);
}

__forceinline void Remilia::ground_chain_gang(unsigned &control)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 5;
    if (!control)
        button_held = 0;
    if (sequence_index == 2 &&
        (sequence_time >= 10 * (skill_levels[RemiliaLevelChainGang] + 1) || !button_held)) {
        next_sequence_block();
        return;
    }
    if (advance_animation())
        set_action(FighterStand);
    if (entry(1)) {
        float params[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        spawn_offset(RemiliaObjectChainGang, 20, 100.0, params, 4);
        params[SpawnParamVariant] = 1.0f;
        spawn_offset(RemiliaObjectChainGang, 20, 100.0, params, 4);
        play_character_sound(16);
        consume_spirit(200, 120);
        charge_card_gauge(50);
    }
}

__forceinline void Remilia::fan_demons_dinner_fork(double offset, bool charged)
{
    attack_state.collision_result = th105::CollisionHitConfirm;
    consume_spirit(200, 120);
    play_character_sound(20);
    charge_card_gauge(50);
    aim_shot_b(-15.0f, 0.0f);
    float params[3];
    if (charged) {
        for (float n = 0.0f; n < 6.0f; n = n + 1.0) {
            params[SpawnParamHeading] =
                offset == 0.0 ? (angle_2 - n * 6.0) : (angle_2 - n * 6.0 - offset);
            params[SpawnParamSpeed] = 35.0f;
            params[SpawnParamVariant] = 0.0f;
            spawn_owned_object_via_manager(
                RemiliaObjectDemonsDinnerFork,
                (lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 200.0 -
                 120.0) *
                        facing +
                    position_x,
                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 200.0 +
                    position_y + 100.0,
                facing, 1, params, 4);
        }
    } else {
        for (float n = 0.0f; n < skill_levels[RemiliaLevelDemonsDinnerFork] + 1; n = n + 1.0) {
            params[SpawnParamHeading] =
                offset == 0.0 ? (angle_2 - n * 6.0) : (angle_2 - n * 6.0 - offset);
            params[SpawnParamSpeed] = 35.0f;
            params[SpawnParamVariant] = 0.0f;
            spawn_owned_object_via_manager(
                RemiliaObjectDemonsDinnerFork,
                (lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 200.0 -
                 120.0) *
                        facing +
                    position_x,
                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 200.0 +
                    position_y + 100.0,
                facing, 1, params, 4);
        }
    }
}

__forceinline void Remilia::ground_demons_dinner_fork(unsigned &control, double offset)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 9;
    if (!control)
        button_held = 0;
    if (advance_animation())
        set_action(FighterStand);
    if (entry(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 10 && button_held) {
            charge(-140, 160.0);
            return;
        }
        if (!frame_timer && frame_index == 12)
            fan_demons_dinner_fork(offset, false);
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 3)
        fan_demons_dinner_fork(offset, true);
}

__forceinline void Remilia::ground_demon_lord_walk_b(float angle)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 6;
    if (advance_animation())
        set_action(FighterStand);
    if (!sequence_index && !frame_timer && frame_index == 2) {
        charge_card_gauge(50);
        consume_spirit(200, 120);
        attack_state.collision_result = th105::CollisionHitConfirm;
        float params[3] = {angle, 20.0f, 4.0f};
        if (skill_levels[RemiliaLevelRocketKickUp] <= 3)
            params[SpawnParamVariant] = 3.0f;
        if (skill_levels[RemiliaLevelRocketKickUp] <= 1)
            params[SpawnParamVariant] = 0.0f;
        spawn_offset(RemiliaObjectDemonLordWalkB, 110, 227.0, params, 3);
        params[SpawnParamHeading] = 0.0f;
        params[SpawnParamGrowth1] = 0.5f;
        params[SpawnParamVariant] = 2.0f;
        spawn_owned_object_via_manager(RemiliaObjectDemonLordWalkB, 80 * facing + position_x,
                                       position_y, facing, -1, params, 3);
        play_character_sound(23);
    }
}

__forceinline void Remilia::diving_sealing_fear(float vx)
{
    if (sequence_index == 6)
        resolve_stage_surface_landing_transition();
    if (sequence_index == 3) {
        if (!(sequence_time % 2)) {
            float params[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(RemiliaObjectSealingFear, position_x, position_y + 100.0,
                                           facing, -1, params, 3);
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            next_sequence_block();
            shake_camera(8.0f);
            play_character_sound(18);
            position_y = stage_surface_height_at_x(this);
            velocity_x = -15.0f;
            velocity_y = 12.5f;
            acceleration_y = 0.5f;
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectSealingFear, position_x, position_y, facing,
                                           -1, params, 3);
            params[SpawnParamSpeed] = 15.0f;
            params[SpawnParamVariant] = 1.0f;
            for (float n = 0.0f; n < 6.0f; n = n + 1.0) {
                params[SpawnParamHeading] =
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(30)))) +
                    (n * 60.0 + 30.0);
                if (params[SpawnParamHeading] >= 0.0f && params[SpawnParamHeading] <= 180.0f)
                    spawn_owned_object_via_manager(RemiliaObjectSealingFear, position_x, position_y,
                                                   facing, 1, params, 3);
                else
                    spawn_owned_object_via_manager(RemiliaObjectSealingFear, position_x, position_y,
                                                   facing, -1, params, 3);
            }
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 50.0f;
            params[SpawnParamVariant] = 6.0f;
            if (skill_levels[RemiliaLevelSealingFear] <= 3) {
                params[SpawnParamSpeed] = 42.5f;
                params[SpawnParamVariant] = 4.0f;
            }
            if (skill_levels[RemiliaLevelSealingFear] <= 1) {
                params[SpawnParamSpeed] = 35.0f;
                params[SpawnParamVariant] = 4.0f;
            }
            spawn_owned_object_via_manager(RemiliaObjectSealingFear, 50 * facing + position_x,
                                           position_y, facing, 1, params, 3);
            spawn_owned_object_via_manager(RemiliaObjectSealingFear, 50 * facing + position_x,
                                           position_y, -facing, 1, params, 3);
        }
    }
    if (sequence_index == 4 || sequence_index == 5) {
        velocity_x += 0.5;
        if (velocity_x > 0.0f)
            velocity_x = 0.0f;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(6);
            return;
        }
    }
    attack_state.skill_index = 7;
    if (advance_animation())
        set_action(FighterStand);
    if (entry(1)) {
        consume_spirit(200, 120);
        play_character_sound(13);
        velocity_x = vx;
        velocity_y = (700.0 - position_y) * 0.05f;
    }
    if (entry(2))
        zero_velocity_acceleration();
    if (entry(3)) {
        float params[3] = {0.0f, 0.0f, 2.0f};
        spawn_owned_object_via_manager(RemiliaObjectSealingFear, position_x, position_y, facing, 1,
                                       params, 3);
        velocity_y = -50.0f;
        charge_card_gauge(50);
    }
}

__forceinline void Remilia::spell_flash(int xoff, double height, int outcome)
{
    pending_time_stop = 40;
    play_shared_sound(SystemSoundSpellDeclare);
    emit_effect(CommonEffectSpellCall,
                xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                : xoff   ? static_cast<float>(xoff * facing + position_x)
                         : position_x,
                position_y + height, facing, 1);
    use_hand_card(0, outcome, 60);
    advance_weather_forecast();
}

__forceinline void Remilia::hover(double height)
{
    position_y = stage_surface_height_at_x(this) + height - offset_0;
    if (offset_0 != 0.0f)
        offset_0 *= 0.95f;
    if (offset_0 <= 1.0f)
        offset_0 = 0.0f;
}

__forceinline void Remilia::contact_interval()
{
    if (attack_state.collision_result && attack_state.remaining_hits > 0 && ++count_1 >= 3) {
        count_1 = 0;
        attack_state.collision_result = 0;
    }
}

__forceinline void Remilia::aim_unbounded()
{
    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y,
                             (attack_state.opponent->position_x - position_x) * facing);
}

__forceinline void Remilia::random_story_vampire_swoop(int range)
{
    play_character_sound(58);
    float params[3];
    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
    params[SpawnParamSpeed] =
        (static_cast<float>(static_cast<unsigned>(selector_random_roll(range)))) * 0.1f + 4.0;
    params[SpawnParamVariant] = 0.0f;
    spawn_offset(RemiliaStoryObjectVampireSwoop, 30, 90.0, params, 3);
}

__forceinline void Remilia::ring_story_vampire_swoop(float *params, int count)
{
    for (float n = 0.0f; n < count; n = n + 1.0) {
        params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
        params[SpawnParamSpeed] =
            (static_cast<float>(static_cast<unsigned>(selector_random_roll(12)))) + 18.0;
        params[SpawnParamVariant] = 1.0f;
        spawn_owned_object_via_manager(
            RemiliaStoryObjectVampireSwoop,
            lookup_orientation_cosine_quantized_abs(180.0 - params[SpawnParamHeading]) *
                    (params[SpawnParamSpeed] * 60.0) * facing +
                position_x,
            lookup_orientation_sine_quantized_abs(180.0 - params[SpawnParamHeading]) *
                    (params[SpawnParamSpeed] * 60.0) +
                (position_y + 100.0),
            facing, 1, params, 3);
    }
}

__forceinline void Remilia::burst_story_vampire_swoop(float *params, int count, double bias)
{
    for (float n = 0.0f; n < count; n = n + 1.0) {
        params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
        params[SpawnParamSpeed] =
            (static_cast<float>(static_cast<unsigned>(selector_random_roll(10)))) + bias;
        params[SpawnParamVariant] = 5.0f;
        spawn_offset(RemiliaStoryObjectVampireSwoop, 0, 100.0, params, 3);
    }
}

__forceinline void Remilia::teleport_story_vampire_swoop(float vx, float vy)
{
    if (sequence_index == 1 || sequence_index == 2) {
        if (sequence_time <= 60) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                if (!(sequence_time % 3))
                    random_story_vampire_swoop(100);
                break;
            case DifficultyHard:
                if (!(sequence_time % 4))
                    random_story_vampire_swoop(80);
                break;
            case DifficultyNormal:
                if (!(sequence_time % 6))
                    random_story_vampire_swoop(60);
            case DifficultyEasy:
                if (!(sequence_time % 10))
                    random_story_vampire_swoop(40);
                break;
            }
        }
        if (sequence_time >= 50) {
            if (color_alpha >= 10)
                color_alpha -= 10;
            else {
                select_sequence(3);
                color_alpha = 255;
                zero_velocity_acceleration();
                return;
            }
        }
    }
    if (sequence_index == 3) {
        if (sequence_time == 45) {
            position_x = attack_state.opponent->position_x;
            position_y = attack_state.opponent->position_y;
            play_character_sound(59);
            float params[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                ring_story_vampire_swoop(params, 20);
                break;
            case DifficultyHard:
                ring_story_vampire_swoop(params, 15);
                break;
            case DifficultyNormal:
                ring_story_vampire_swoop(params, 10);
                break;
            case DifficultyEasy:
                ring_story_vampire_swoop(params, 10);
                break;
            }
        }
        if (sequence_time == 85) {
            play_character_sound(60);
            float params[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                burst_story_vampire_swoop(params, 25, 1.0);
                break;
            case DifficultyHard:
                burst_story_vampire_swoop(params, 18, 2.0);
                break;
            case DifficultyNormal:
                burst_story_vampire_swoop(params, 12, 2.0);
                break;
            }
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 2.0f;
            spawn_offset(RemiliaStoryObjectVampireSwoop, 0, 100.0, params, 3);
            spawn_offset(RemiliaStoryObjectVampireSwoop, 0, 100.0, params, 3);
            spawn_offset(RemiliaStoryObjectVampireSwoop, 0, 100.0, params, 3);
            params[SpawnParamVariant] = 4.0f;
            spawn_offset(RemiliaStoryObjectVampireSwoop, 0, 100.0, params, 3);
            params[SpawnParamVariant] = 3.0f;
            for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
                params[SpawnParamSpeed] =
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(22)))) + 8.0;
                spawn_offset(RemiliaStoryObjectVampireSwoop, 0, 100.0, params, 3);
            }
            select_sequence(4);
            return;
        }
    }
    if (advance_animation()) {
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()))
            set_action(FighterStoryIdle);
        else {
            set_action(FighterStoryFall);
            acceleration_y = 0.3f;
        }
    }
    if (entry(1)) {
        velocity_x = vx;
        velocity_y = vy;
    }
}

__forceinline void Remilia::spell_finish()
{
    show_spell_background(2, -1);
    restore_health_to_max();
    control_step = 0;
    control_phase = 1;
    cpu_input_plan = CPU_PLAN_UNSELECTED;
    control_delay = 0;
    cpu_combo_roll = 0;
    play_shared_sound(SystemSoundSpellDeclare);
}

__forceinline void Remilia::ring_story_remilia_stalker(float *params, int count, double step)
{
    float angle = static_cast<unsigned>(selector_random_roll(360));
    for (float n = 0.0f; n < count; n = n + 1.0) {
        params[SpawnParamHeading] = n * step + angle;
        params[SpawnParamSpeed] = 0.0f;
        params[SpawnParamVariant] = 0.0f;
        spawn_offset(RemiliaStoryObjectRemiliaStalker, 0, 230.0, params, 3);
    }
}

__forceinline void Remilia::burst_story_remilia_stalker(float *params, int count, double bias)
{
    for (float n = 0.0f; n < count; n = n + 1.0) {
        params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
        params[SpawnParamSpeed] =
            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) * 0.1f + bias;
        params[SpawnParamVariant] = 3.0f;
        spawn_offset(RemiliaStoryObjectRemiliaStalker, 0, 230.0, params, 3);
    }
}

void Remilia::update_action()
{
    default_center_x = 0;
    default_center_y = 76;
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst)
            spawn_offset(FighterObjectGuardBarrier, 35, 95.0, 0, 0);
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard)
            spawn_offset(FighterObjectGuardBarrier, 55, 55.0, 0, 0);
        if (current_action == FighterAirGuard)
            spawn_offset(FighterObjectGuardBarrier, 85, 90.0, 0, 0);
    }
    if (attack_state.hit_stop || attack_state.opponent->time_stop)
        return;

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
        velocity_x = 6.5f;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -6.5f;
        break;
    case FighterNeutralJump:
        normal_jump(0.0f, 19.0f);
        return;
    case FighterForwardJump:
        normal_jump(7.0f, 18.0f);
        return;
    case FighterBackwardJump:
        normal_jump(-7.0f, 18.0f);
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
        if (advance_animation()) {
            if (!input_vertical) {
                set_action(FighterStand);
                return;
            }
            set_action(FighterCrouch);
        }
        return;
    case FighterGetUpForward:
        recovery_jump(15.5f, 8.0f);
        return;
    case FighterGetUpBack:
        recovery_jump(-15.5f, 8.0f);
        return;
    case FighterGetUp:
        recovery_jump(0.0f, 6.0f);
        return;
    case FighterGroundDashForward:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x -= 2.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation()) {
            velocity_x = 0.0f;
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (entry(1)) {
            carry_dash_momentum = 0;
            velocity_x = 15.0f;
            velocity_y = 25.0f;
            acceleration_y = 2.5f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundDashBack:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x += 4.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation()) {
            velocity_x = 0.0f;
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (entry(1)) {
            velocity_x = -22.0f;
            velocity_y = 40.0f;
            acceleration_y = 6.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterAirDashForward:
        if (sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (entry(1)) {
            velocity_x = 30.0f;
            velocity_y = -4.0f;
            dash_effects(false, 110.0, true);
        }
        if (entry(2))
            face_opponent_and_flip_horizontal_velocity();
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            velocity_x = 10.0f;
            velocity_y = -4.0f;
            acceleration_y = 0.5f;
        }
        return;
    case FighterAirDashBack:
        if (sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (entry(1)) {
            velocity_x = -30.0f;
            velocity_y = 2.0f;
            dash_effects(false, 110.0, true);
        }
        if (entry(2)) {
            velocity_x = -10.0f;
            velocity_y = 2.0f;
            acceleration_y = 0.5f;
            face_opponent_and_flip_horizontal_velocity();
        }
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
    case FighterHighJumpNeutral:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = 0.0f;
        velocity_y = 23.0f;
        acceleration_y = 1.0f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterHighJumpForward:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = 14.0f;
        velocity_y = 17.5f;
        acceleration_y = 0.9f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterHighJumpBack:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = -14.0f;
        velocity_y = 17.5f;
        acceleration_y = 0.9f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterDashHighJump:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = 3.0f;
        velocity_y = 23.0f;
        acceleration_y = 1.0f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterDashHighJumpForward:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = 14.0f;
        velocity_y = 17.5f;
        acceleration_y = 0.9f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterFlight:
        if (sequence_index == 1 || sequence_index == 2) {
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            if (frame_index >= 8)
                velocity_y -= acceleration_y;
        }
        if (sequence_index == 3 || sequence_index == 4)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            if (sequence_index == 1 || sequence_index == 2) {
                reset_transform();
                set_action(FighterFlightLanding);
            } else {
                set_action(FighterLand);
                zero_velocity_acceleration();
            }
            return;
        }
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        if (entry(4)) {
            set_action(FighterFall);
            return;
        }
        if (entry(1)) {
            if (weather == WEATHER_SUNNY)
                consume_spirit(100, 45);
            else
                consume_spirit(200, 45);
            play_shared_sound(SystemSoundDash);
            turn_2 = heading_1 - static_cast<int>(angle_1);
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            rotation_z = -angle_1;
            if (velocity_x < 0.0f)
                rotation_z = 180.0 - angle_1;
            if (velocity_x < 0.0f && sequence_index == 1)
                select_sequence(2);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && !frame_timer && frame_index == 7) {
            reset_transform();
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * 4.0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * 4.0;
            face_opponent_and_flip_horizontal_velocity();
        }
        if (entry(2)) {
            reset_transform();
            select_sequence(3);
        } else if (entry(3))
            reset_transform();
        return;

    case FighterFlightLanding:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            velocity_x -= 1.25;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x += 1.25;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        return;
    case FighterBorderEscapeJump:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = 0.0f;
        velocity_y = 22.5f;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterBorderEscapeJumpForward:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = 14.0f;
        velocity_y = 17.5f;
        acceleration_y = 0.9f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterBorderEscapeJumpBack:
        if (!sequence_index)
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
        advance_animation();
        if (!entry(1))
            return;
        velocity_x = -14.0f;
        velocity_y = 17.5f;
        acceleration_y = 0.9f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) && !count_0) {
            velocity_x = 8.0f;
            dash_effects(false, 80.0, true);
        }
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 15) || count_0 > 45) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        return;
    case FighterGroundBorderEscapeBack:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x += 2.0;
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
                acceleration_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            acceleration_y = 0.0f;
            return;
        }
        if (entry(1) && !flag_0) {
            flag_0 = 1;
            velocity_x = -15.0f;
            velocity_y = 4.5f;
            acceleration_y = 0.5f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirBorderEscapeBack:
        if (sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (entry(1)) {
            velocity_x = -30.0f;
            velocity_y = 2.0f;
            dash_effects(false, 110.0, true);
        }
        if (entry(2)) {
            velocity_x = -10.0f;
            velocity_y = 2.0f;
            acceleration_y = 0.5f;
            face_opponent_and_flip_horizontal_velocity();
        }
        return;
    case FighterAirBorderEscapeForward:
        if (sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (entry(1)) {
            velocity_x = 30.0f;
            velocity_y = -4.0f;
            dash_effects(false, 110.0, true);
        }
        if (entry(2)) {
            velocity_x = 10.0f;
            velocity_y = -4.0f;
            acceleration_y = 0.5f;
            face_opponent_and_flip_horizontal_velocity();
        }
        return;

    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            play_shared_sound(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (frame_index > 4)
            decelerate(4.0, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 3)
                velocity_x = 20.0f;
            if (!frame_timer && frame_index == 4) {
                velocity_x = 5.0f;
                play_shared_sound(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (!input_a)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                if (button_held == 1) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, position_x - 28 * facing, position_y + 160.0,
                                facing, 1);
                    return;
                }
                velocity_x = 15.0f;
                spawn_melee(0.0f);
            }
            if (!frame_timer && frame_index == 6) {
                velocity_x = 10.0f;
                play_shared_sound(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
            if (frame_index >= 6)
                decelerate(2.0, false);
        }
        if (sequence_index == 1) {
            if (!frame_timer) {
                if (frame_index == 1) {
                    velocity_x = 15.0f;
                    spawn_melee(0.0f);
                }
                if (!frame_timer && frame_index == 3) {
                    velocity_x = 10.0f;
                    play_shared_sound(SystemSoundSwingLight);
                    carry_dash_momentum = 0;
                }
            }
            if (frame_index >= 3)
                decelerate(2.0, false);
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (advance_animation())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 2) {
            play_shared_sound(SystemSoundSwingMedium);
            spawn_melee(3.0f);
        }
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (velocity_x > 0.0f)
            velocity_x -= 0.9f;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 4) {
            velocity_x = 25.0f;
            play_shared_sound(SystemSoundSwingHeavy);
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
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 3)
            play_shared_sound(SystemSoundSwingMedium);
        return;
    case FighterAirAttack6A:
        if (!input_a)
            button_held = 0;
        if (sequence_index >= 2 || (!sequence_index && frame_index >= 6)) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (!sequence_index) {
            if (attack_state.collision_result == th105::CollisionHitBelowReactionThreshold ||
                attack_state.collision_result == th105::CollisionGuardContact) {
                select_sequence(2);
                velocity_x = -10.0f;
                velocity_y = 10.0f;
                acceleration_y = 0.5f;
                return;
            }
            if (frame_index <= 5 &&
                static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                acceleration_y = 0.0f;
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 1) {
            resolve_stage_surface_landing_transition();
            decelerate(2.5, false);
        }
        if (advance_animation())
            set_action(FighterFall);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (entry(2)) {
            set_action(FighterStand);
            zero_velocity_acceleration();
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                velocity_x = 30.0f;
                velocity_y = -10.0f;
                acceleration_y = 0.6f;
                play_shared_sound(SystemSoundSwingHeavy);
            }
            if (!frame_timer && frame_index == 5) {
                velocity_x = 4.0f;
                velocity_y = -2.5f;
            }
        }
        return;
    case FighterAirAttack2A:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer) {
            if (frame_index == 2)
                spawn_melee(4.0f);
            if (!frame_timer && frame_index == 3)
                play_shared_sound(SystemSoundSwingHeavy);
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
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 3) {
            play_shared_sound(SystemSoundSwingHeavy);
            velocity_x = 5.0f;
            velocity_y = 20.0f;
            acceleration_y = 1.5f;
        }
        return;
    case FighterAirDiveAttack:
        rearm_hit_periodically();
        if (sequence_index == 1) {
            if (!sequence_time)
                velocity_x = 15.0f;
            if (sequence_time % 8 == 0)
                play_shared_sound(SystemSoundSwingLight);
            rearm_hit_periodically();
            if (sequence_time > 30) {
                next_sequence_block();
                velocity_y = 6.0f;
                velocity_x *= 0.5;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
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
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 1)
            decelerate(2.0, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            play_shared_sound(SystemSoundSwingMedium);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 3)
            decelerate(1.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 2)
                spawn_melee(1.0f);
            if (!frame_timer && frame_index == 3) {
                play_shared_sound(SystemSoundSwingMedium);
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 7) {
                play_shared_sound(SystemSoundSwingMedium);
                attack_state.collision_result = 0;
                velocity_x = 10.0f;
                spawn_melee(2.0f);
            }
        }
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (!input_a)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                velocity_x = 15.0f;
                spawn_melee(0.0f);
            }
            if (!frame_timer && frame_index == 6) {
                velocity_x = 10.0f;
                play_shared_sound(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
            if (frame_index >= 6)
                decelerate(2.0, false);
        }
        return;
    case RemiliaAirAttackAA:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 1)
            play_shared_sound(SystemSoundSwingHeavy);
        return;

    case FighterShotB:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2 && button_held == 1) {
                charge(-22, 96.0);
                return;
            }
            if (!frame_timer && frame_index == 5) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                aim_shot_b(-5.0f, 5.0f);
                consume_spirit(200, 45);
                charge_card_gauge(30);
                play_character_sound(0);
                float params[3];
                for (float n = 0.0f; n < 6.0f; n = n + 1.0) {
                    params[SpawnParamHeading] =
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(20)))) +
                        (angle_2 - 10.0);
                    params[SpawnParamSpeed] = n + 15.0;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_offset(RemiliaObjectShotB, 70, 108.0, params, 3);
                }
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 4)
            fire_shot_b(-5.0f, 5.0f, 10, 30, 15.0, 10.0, 70, 108.0, false);
        return;
    case FighterShot6B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2 && button_held == 1) {
                charge(-22, 96.0);
                return;
            }
            if (!frame_timer && frame_index == 5)
                fire_shot_b(-55.0f, -45.0f, 6, 20, 10.0, 15.0, 60, 162.0, false);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 4)
            fire_shot_b(-55.0f, -45.0f, 10, 30, 15.0, 10.0, 60, 162.0, false);
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 4)
            fire_shot_b(-55.0f, -45.0f, 8, 30, 15.0, 10.0, 30, 135.0, false);
        return;
    case FighterAirShotB:
        air_shot_b(-5.0f, 5.0f, 43, 112.0);
        return;
    case FighterAirShot2B:
        air_shot_b(35.0f, 45.0f, 37, 86.0);
        return;
    // Passes a count of three from one written value; the other two are stack contents.
    case FighterDashShotB:
        resolve_stage_surface_landing_transition();
        decelerate(0.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            float params = 0.0f;
            spawn_offset(RemiliaObjectDemonLordArrow, 106, 103.0, &params, 3);
        }
        return;
    case FighterAirShot4B:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        return;
    case FighterShotC:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                charge(5, 107.0);
                return;
            }
            if (!frame_timer && frame_index == 5)
                start_shot_c(36, 102.0, 0.0f);
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 3)
                start_shot_c(36, 102.0, 0.0f);
            if (!frame_timer && frame_index == 5)
                spawn_shot_c(20.0f, 12.0f, 36, 102.0);
            if (!frame_timer && frame_index == 7)
                spawn_shot_c(-20.0f, 12.0f, 36, 102.0);
        }
        return;
    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 7 && button_held)
            charge(-140, 160.0);
        return;
    case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4)
            start_shot_c(83, 180.0, -70.0f);
        return;
    case FighterAirShotC:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                charge(5, 107.0);
                return;
            }
            if (!frame_timer && frame_index == 5)
                start_shot_c(36, 102.0, 0.0f);
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 3)
                start_shot_c(36, 102.0, 0.0f);
            if (!frame_timer && frame_index == 5)
                spawn_shot_c(20.0f, 12.0f, 36, 102.0);
            if (!frame_timer && frame_index == 7)
                spawn_shot_c(-20.0f, 12.0f, 36, 102.0);
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot6C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                charge(5, 107.0);
                return;
            }
            if (!frame_timer && frame_index == 5)
                start_shot_c(36, 102.0, 0.0f);
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 3)
                start_shot_c(36, 102.0, 0.0f);
            if (!frame_timer && frame_index == 5)
                spawn_shot_c(20.0f, 12.0f, 36, 102.0);
            if (!frame_timer && frame_index == 7)
                spawn_shot_c(-20.0f, 12.0f, 36, 102.0);
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot2C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 50 * facing, position_y + 100.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 5) {
                play_character_sound(1);
                velocity_x = -4.0f;
                velocity_y = 8.0f;
                acceleration_y = 0.5f;
                float params[3] = {60.0f, 17.5f, 0.0f};
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 60);
                charge_card_gauge(50);
                spawn_offset(RemiliaObjectShotC, 30, 60.0, params, 3);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            play_character_sound(1);
            velocity_x = -4.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.5f;
            float params[3] = {60.0f, 17.5f, 0.0f};
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            spawn_offset(RemiliaObjectShotC, 30, 60.0, params, 3);
            params[SpawnParamHeading] = 70.0f;
            params[SpawnParamSpeed] = 12.5f;
            params[SpawnParamVariant] = 0.0f;
            spawn_offset(RemiliaObjectShotC, 30, 60.0, params, 3);
        }
        return;
    case FighterDashShotC:
        resolve_stage_surface_landing_transition();
        decelerate(0.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 4) {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(RemiliaObjectDashShotC, position_x, position_y,
                                               facing, 1, params, 3);
            }
            if (!frame_timer && frame_index == 5) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
        }
        return;

    case RemiliaSkillDemonLordWalk:
        if ((!sequence_index && frame_index <= 3) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_x = 20.0f;
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            select_sequence(2);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            ring_demon_lord_walk_a();
            velocity_x = 30.0f;
            velocity_y = 12.0f;
            acceleration_y = 2.0f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(10);
        }
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index == 2)
                set_action(FighterFall);
        } else if (sequence_index == 2)
            decelerate(2.0, false);
        return;
    case RemiliaSkillDemonLordWalk + SkillStrong:
        if ((!sequence_index && frame_index <= 3) || sequence_index == 2 || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            if (sequence_index <= 1)
                select_sequence(2);
            else if (sequence_index <= 4) {
                velocity_x = 20.0f;
                select_sequence(5);
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            ring_demon_lord_walk_a();
            velocity_x = 17.5f;
            velocity_y = 12.0f;
            acceleration_y = 2.0f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(10);
        }
        if (entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (entry(4)) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            ring_demon_lord_walk_a();
            velocity_x = 27.5f;
            velocity_y = 15.0f;
            acceleration_y = 2.0f;
            play_character_sound(10);
        }
        if (entry(5)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 2 || sequence_index == 5)
            decelerate(2.0, false);
        return;
    case RemiliaSkillVampireClaw:
    case RemiliaSkillVampireClaw + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if ((!sequence_index || sequence_index == 1 || sequence_index == 2) && velocity_x > 0.0f)
            decelerate(0.4f, false);
        if (sequence_index == 3 && velocity_x > 0.0f && frame_index >= 9)
            decelerate(0.7f, false);
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (entry(2)) {
            set_action(FighterStand);
            return;
        }
        if (entry(3)) {
            set_action(FighterStand);
            return;
        }
        if (entry(4)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (frame_index >= 7 && (secondary_command_flags & (COMMAND_236_B | COMMAND_236_C))) {
                reset_input_history(this);
                sequence_0 = 1;
                set_action(RemiliaSkillVampireClaw);
                return;
            }
            if (!frame_timer) {
                if (frame_index == 4) {
                    velocity_x = 30.0f;
                    emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                }
                if (!frame_timer && frame_index == 5) {
                    play_character_sound(21);
                    velocity_x = 5.0f;
                    consume_spirit(200, 120);
                    charge_card_gauge(30);
                    spawn_vampire_claw(0.0f);
                }
            }
        }
        if (sequence_index == 1) {
            if (frame_index >= 8) {
                if (secondary_command_flags & COMMAND_236_B) {
                    reset_input_history(this);
                    sequence_0 = 2;
                    set_action(RemiliaSkillVampireClaw);
                    return;
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    reset_input_history(this);
                    sequence_0 = 3;
                    set_action(RemiliaSkillVampireClaw);
                    return;
                }
            }
            if (!frame_timer) {
                if (frame_index == 5) {
                    velocity_x = 30.0f;
                    emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                    spawn_vampire_claw(1.0f);
                }
                if (!frame_timer && frame_index == 6) {
                    play_character_sound(21);
                    velocity_x = 5.0f;
                    charge_card_gauge(30);
                }
            }
        }
        if (sequence_index == 2 && !frame_timer) {
            if (frame_index == 6) {
                velocity_x = 20.0f;
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                spawn_vampire_claw(2.0f);
            }
            if (!frame_timer && frame_index == 8) {
                play_character_sound(22);
                velocity_x = 5.0f;
                charge_card_gauge(30);
            }
        }
        if (sequence_index == 3 && !frame_timer) {
            if (frame_index == 7)
                velocity_x = 20.0f;
            if (!frame_timer && frame_index == 9) {
                play_character_sound(22);
                charge_card_gauge(30);
            }
        }
        return;
    case RemiliaSkillServantFlier:
        ground_servant_flier(input_b, 7.0f);
        return;
    case RemiliaSkillServantFlier + SkillStrong:
        ground_servant_flier(input_c, 9.0f);
        return;
    case RemiliaSkillChainGang:
        ground_chain_gang(input_b);
        return;
    case RemiliaSkillChainGang + SkillStrong:
        ground_chain_gang(input_c);
        return;
    case RemiliaSkillDemonsDinnerFork:
        ground_demons_dinner_fork(input_b, 0.0);
        return;
    case RemiliaSkillDemonsDinnerFork + SkillStrong:
        ground_demons_dinner_fork(input_c, 20.0);
        return;
    case RemiliaSkillDemonLordCradle:
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_b)
            button_held = 0;
        if (sequence_index < 6) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if ((sequence_index == 2 || sequence_index == 3) && attack_state.remaining_hits > 0 &&
            attack_state.collision_result) {
            if (++count_0 >= 4) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            play_character_sound(12);
            velocity_x = 10.0f;
            velocity_y = 12.5f;
            acceleration_y = 0.4f;
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectDemonLordCradle, position_x, position_y,
                                           facing, 1, params, 3);
        }
        if (entry(4))
            velocity_x *= 0.5;
        return;
    case RemiliaSkillDemonLordCradle + SkillStrong:
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_c)
            button_held = 0;
        if (sequence_index < 6) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if ((sequence_index == 2 || sequence_index == 3) && attack_state.remaining_hits > 0 &&
            attack_state.collision_result) {
            if (++count_0 >= 4) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            play_character_sound(12);
            velocity_x = 15.0f;
            velocity_y = 11.0f;
            acceleration_y = 0.35f;
            float params[3] = {0.0f, 0.0f, 1.0f};
            spawn_owned_object_via_manager(RemiliaObjectDemonLordCradle, position_x, position_y,
                                           facing, 1, params, 3);
        }
        if (entry(4))
            velocity_x *= 0.5;
        return;
    case RemiliaSkillRocketKickUp:
        ground_demon_lord_walk_b(-70.0f);
        return;
    case RemiliaSkillRocketKickUp + SkillStrong:
        ground_demon_lord_walk_b(-50.0f);
        return;
    case RemiliaSkillRocketKickUp + SkillAirborne:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            double y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index <= 1 && !input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterFall);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 8 && button_held == 1) {
                next_sequence_block();
                return;
            }
            if (!frame_timer && frame_index == 6) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(7);
                velocity_x = -4.0f;
                velocity_y = 8.0f;
                acceleration_y = 0.5f;
                spawn_owned_object_via_manager(RemiliaObjectChainGang, 30 * facing + position_x,
                                               position_y + 62.0, facing, 1, 0, 0);
                consume_spirit(200, 120);
                charge_card_gauge(50);
            }
        }
        return;

    case RemiliaSkillDemonLordArrow:
    case RemiliaSkillDemonLordArrow + SkillStrong:
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            flag_0 = 1;
            consume_spirit(200, 120);
            velocity_x = -25.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.3f;
            play_character_sound(13);
        }
        if (entry(4)) {
            aim_shot_b(10.0f, 70.0f);
            set_velocity_polar(angle_2, 50.0f);
            charge_card_gauge(50);
            center_x = 0.0f;
            center_y = 80.0f;
            rotation_z = angle_2;
            play_character_sound(14);
            float params[3] = {rotation_z, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectDemonLordArrow, position_x, position_y,
                                           facing, -1, params, 3);
        } else {
            if (sequence_index == 1 || sequence_index == 2)
                velocity_y -= acceleration_y;
            if (sequence_index == 2) {
                if (classify_fighter_x_boundary()) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    acceleration_y = 0.0f;
                    next_sequence_block();
                    return;
                }
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    zero_velocity_acceleration();
                    select_sequence(5);
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
            if (sequence_index == 4) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    reset_transform();
                    position_y = stage_surface_height_at_x(this);
                    velocity_y = 0.0f;
                    next_sequence_block();
                }
                if (classify_fighter_x_boundary() ||
                    attack_state.collision_result == th105::CollisionGuardContact ||
                    attack_state.collision_result == th105::CollisionHitBelowReactionThreshold) {
                    reset_transform();
                    set_action(RemiliaSkillDemonLordArrow + 4);
                    velocity_x = -12.5f;
                    velocity_y = 10.0f;
                    acceleration_y = 0.5f;
                    return;
                }
                if (sequence_time >= 45) {
                    reset_transform();
                    set_action(RemiliaSkillDemonLordArrow + 4);
                    select_sequence(2);
                    return;
                }
            }
            if (sequence_index == 5)
                decelerate(5.0, false);
        }
        return;
    case RemiliaSkillDemonLordArrow + 4: {
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            velocity_y -= acceleration_y;
            velocity_x += 0.5;
            if (velocity_x > -2.0f)
                velocity_x = -2.0f;
        }
        double y = position_y + velocity_y;
        if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f) {
            select_sequence(3);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    }
    case RemiliaSkillSealingFear:
        diving_sealing_fear(20.0f);
        return;
    case RemiliaSkillSealingFear + SkillStrong:
        diving_sealing_fear(40.0f);
        return;

    case FighterSkillActionLast:
        if (count_0 > 0 && frame_index < 7 && count_0 < 12) {
            random_2 = mt19937_next_u32() % 35u;
            float params[3] = {-20 - random_2, static_cast<short>(mt19937_next_u32() % 5u + 10),
                               0.0f};
            spawn_owned_object_via_manager(RemiliaObjectUnlistedSkill,
                                           20 * facing * (count_0 + 1) + position_x, position_y,
                                           facing, 1, params, 3);
            params[SpawnParamHeading] = mt19937_next_u32() % 360u;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            spawn_owned_object_via_manager(RemiliaObjectShotC,
                                           20 * facing * (count_0 + 1) + position_x, position_y,
                                           facing, 1, params, 3);
            if (count_0 == 1) {
                play_character_sound(0);
                consume_spirit(200, 120);
            }
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            count_0 = 1;
        return;
    case RemiliaSpellRedNightlessCastle:
        if (entry(0))
            spell_flash(0, 200.0, 3);
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 3 && sequence_time > 60) {
            next_sequence_block();
            acceleration_y = 0.4f;
            return;
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3)
            hover(240.0);
        if (sequence_index >= 4 && sequence_index <= 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1))
            velocity_y = 0.0f;
        if (entry(2)) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectRedNightlessCastle, position_x,
                                           stage_surface_height_at_x(this), facing, 1, params, 3);
            play_character_sound(50);
        }
        return;
    case RemiliaSpellHeartBreak:
        if (entry(0)) {
            spell_flash(-14, 190.0, 2);
            play_character_sound(52);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectHeartBreak, position_x, position_y, facing,
                                           1, params, 3);
        }
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 12) {
            float params[3] = {0.0f, 60.0f, 2.0f};
            spawn_offset(RemiliaObjectHeartBreak, 100, 160.0, params, 3);
            params[SpawnParamVariant] = 4.0f;
            spawn_offset(RemiliaObjectHeartBreak, 100, 160.0, params, 3);
            play_character_sound(53);
        }
        return;
    case RemiliaSpellDemonKingCradle:
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index <= 3) {
            show_spell_background(6, 2);
            if (sequence_index == 3 && ++count_0 >= 30) {
                acceleration_y = 0.5f;
                next_sequence_block();
                velocity_y *= 0.5;
                velocity_x = 0.5 * velocity_x;
                return;
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            float params[3] = {0.0f, 0.0f, static_cast<unsigned>(selector_random_roll(2))};
            spawn_offset(RemiliaObjectDemonKingCradle, 75, 145.0, params, 3);
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x -= 0.2f;
            if (velocity_x < 2.0f)
                velocity_x = 2.0f;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(6);
                return;
            }
        }
        contact_interval();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(-53, 76.0, 2);
        if (entry(1)) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            play_character_sound(54);
        }
        return;
    case RemiliaSpellScarletDevil:
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 2) {
            if (!(sequence_time % 7)) {
                float params[3] = {0.0f, 0.0f, 6.0f};
                spawn_owned_object_via_manager(
                    RemiliaObjectScarletDevil,
                    (position_x + 400.0) -
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(800)))),
                    (stage_surface_height_at_x(this) + 50.0) -
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(100)))),
                    facing, 1, params, 3);
            }
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 3 && sequence_time >= 24) {
            next_sequence_block();
            acceleration_y = 0.4f;
            return;
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3)
            hover(320.0);
        if (sequence_index >= 4 && sequence_index <= 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1))
            velocity_y = 0.0f;
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(0, 200.0, 5);
        if (entry(1)) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectScarletDevil, position_x,
                                           stage_surface_height_at_x(this), facing, 1, params, 3);
            params[SpawnParamVariant] = 4.0f;
            spawn_owned_object_via_manager(RemiliaObjectScarletDevil, position_x,
                                           stage_surface_height_at_x(this), facing, 1, params, 3);
            params[SpawnParamVariant] = 5.0f;
            spawn_offset(RemiliaObjectScarletDevil, 0, 200.0, params, 3);
            play_character_sound(51);
        }
        return;
    case RemiliaSpellSpearTheGungnir:
        if (entry(0)) {
            spell_flash(-14, 190.0, 4);
            play_character_sound(52);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectSpearTheGungnir, position_x, position_y,
                                           facing, 1, params, 3);
        }
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 12) {
            float params[3] = {0.0f, 100.0f, 2.0f};
            spawn_offset(RemiliaObjectSpearTheGungnir, 100, 160.0, params, 3);
            params[SpawnParamVariant] = 4.0f;
            spawn_offset(RemiliaObjectSpearTheGungnir, 100, 160.0, params, 3);
            params[SpawnParamVariant] = 5.0f;
            spawn_offset(RemiliaObjectSpearTheGungnir, 100, 160.0, params, 3);
            play_character_sound(53);
        }
        return;
    case RemiliaSpellDraculaCradle:
        if (!sequence_index || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if (sequence_index <= 1) {
            show_spell_background(6, 2);
            if (sequence_index == 1 && ++count_0 >= 45) {
                acceleration_y = 0.5f;
                next_sequence_block();
                velocity_y *= 0.5;
                velocity_x = 0.5 * velocity_x;
                return;
            }
        }
        if (sequence_index == 1) {
            float params[3] = {0.0f, 0.0f, static_cast<unsigned>(selector_random_roll(2))};
            spawn_offset(RemiliaObjectDraculaCradle, 90, 125.0, params, 3);
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_x -= 0.2f;
            if (velocity_x < 2.0f)
                velocity_x = 2.0f;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                return;
            }
        }
        contact_interval();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(-53, 76.0, 5);
        if (entry(1)) {
            velocity_x = 27.5f;
            velocity_y = 15.0f;
            play_character_sound(55);
            float params[3] = {0.0f, 0.0f, 2.0f};
            spawn_offset(RemiliaObjectDraculaCradle, 90, 125.0, params, 3);
        }
        return;
    case RemiliaSpellBadLadyScramble:
        if (sequence_index > 3 || (sequence_index == 3 && frame_index >= 3))
            show_spell_background(6, 2);
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            flag_0 = 1;
            velocity_x = -25.0f;
            velocity_y = 25.0f;
            acceleration_y = 0.3f;
            play_character_sound(13);
        }
        if (entry(4)) {
            velocity_x = 50.0f;
            velocity_y -= 25.0;
            play_character_sound(55);
            float params[3] = {0.0f, 0.0f, 2.0f};
            spawn_offset(RemiliaObjectBadLadyScramble, 90, 25.0, params, 3);
            return;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_index == 2) {
            if (classify_fighter_x_boundary()) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                next_sequence_block();
                return;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 3)
            spell_flash(-53, 76.0, 3);
        if (sequence_index == 4) {
            float params[3] = {0.0f, 0.0f, static_cast<unsigned>(selector_random_roll(2))};
            spawn_offset(RemiliaObjectBadLadyScramble, 90, 125.0, params, 3);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                reset_transform();
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                next_sequence_block();
            }
        }
        if (sequence_index == 5)
            decelerate(5.0, false);
        return;
    case RemiliaSpellMiserableFate:
        if (sequence_index == 1) {
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
            if (!(sequence_time % 15) && counter_0 < 4.0f) {
                float params[4] = {counter_0 * 90.0 + angle_2, 0.0f, 1.0f, 0.0f};
                spawn_offset(RemiliaObjectMiserableFate, 20, 100.0, params, 4);
                if (counter_0 == 0.0f) {
                    params[SpawnParamVariant] = 0.0f;
                    spawn_offset(RemiliaObjectMiserableFate, 20, 100.0, params, 4);
                }
                attack_state.owner_fighter->play_character_sound(16);
                counter_0 += 1.0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1))
            aim_unbounded();
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(-53, 76.0, 3);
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
        decelerate(0.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 6)
                velocity_x = 15.0f;
            if (!frame_timer) {
                if (frame_index == 7)
                    play_shared_sound(SystemSoundSwingHeavy);
                if (!frame_timer && frame_index == 8)
                    velocity_x = 0.0f;
            }
        }
        return;
    case FighterStoryDashForward:
        if (velocity_x > 12.0f) {
            velocity_x -= 0.5;
            if (velocity_x < 12.0f)
                velocity_x = 12.0f;
        }
        if (advance_animation()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            velocity_x = 15.0f;
            dash_effects(false, 80.0, true);
        }
        if (sequence_index == 1) {
            if (!(sequence_time % 5))
                dash_dust(false);
            if (sequence_time > 30) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2)
            decelerate(0.5, false);
        return;
    case FighterStoryDashBack:
        if (sequence_index == 2) {
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            if (!(sequence_time % 5))
                dash_dust(true);
            velocity_y -= 0.5;
            double y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (entry(1)) {
            velocity_x = -14.0f;
            velocity_y = 4.0f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterStoryLand:
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            double y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 1) {
            velocity_x -= 0.75;
            if (velocity_x <= 0.0f) {
                velocity_x = 0.0f;
                if (++count_0 >= 2) {
                    next_sequence_block();
                    velocity_x = -5.0f;
                    velocity_y = 5.0f;
                }
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= 0.25;
            double y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        return;
    case RemiliaMiserableFatePattern: {
        float params[4];
        if (sequence_index == 1) {
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
            if (!(sequence_time % 15)) {
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (counter_0 < 4.0f) {
                        params[SpawnParamHeading] = counter_0 * 90.0 + angle_2;
                        params[SpawnParamSpeed] = 0.0f;
                        params[SpawnParamVariant] = 1.0f;
                        params[SpawnParamOrdinal3] = 0.0f;
                        spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        if (counter_0 == 0.0f) {
                            params[SpawnParamVariant] = 0.0f;
                            spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        }
                        attack_state.owner_fighter->play_character_sound(16);
                        counter_0 += 1.0;
                    }
                    break;
                case DifficultyHard:
                    if (counter_0 < 3.0f) {
                        params[SpawnParamHeading] = counter_0 * 120.0 + angle_2;
                        params[SpawnParamSpeed] = 0.0f;
                        params[SpawnParamVariant] = 1.0f;
                        params[SpawnParamOrdinal3] = 0.0f;
                        spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        params[SpawnParamHeading] = 0.0f;
                        if (counter_0 == 0.0f) {
                            params[SpawnParamVariant] = 0.0f;
                            spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        }
                        attack_state.owner_fighter->play_character_sound(16);
                        counter_0 += 1.0;
                    }
                    break;
                case DifficultyNormal:
                    if (angle_2 >= 90.0f)
                        angle_2 = 90.0f;
                    if (angle_2 <= -90.0f)
                        angle_2 = -90.0f;
                    if (counter_0 < 2.0f) {
                        double step = counter_0 * 90.0;
                        params[SpawnParamHeading] = step + (angle_2 - 45.0);
                        params[SpawnParamSpeed] = 0.0f;
                        params[SpawnParamVariant] = 1.0f;
                        params[SpawnParamOrdinal3] = 0.0f;
                        spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        params[SpawnParamHeading] = counter_0 * 90.0 + angle_2;
                        if (counter_0 == 0.0f) {
                            params[SpawnParamVariant] = 0.0f;
                            spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        }
                        attack_state.owner_fighter->play_character_sound(16);
                        counter_0 += 1.0;
                    }
                    break;
                case DifficultyEasy:
                    if (angle_2 >= 90.0f)
                        angle_2 = 90.0f;
                    if (angle_2 <= -90.0f)
                        angle_2 = -90.0f;
                    if (counter_0 == 0.0f) {
                        params[SpawnParamHeading] = angle_2;
                        params[SpawnParamSpeed] = 0.0f;
                        params[SpawnParamVariant] = 1.0f;
                        params[SpawnParamOrdinal3] = 0.0f;
                        spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        params[SpawnParamVariant] = 0.0f;
                        spawn_offset(RemiliaStoryObjectMiserableFate, 20, 100.0, params, 4);
                        attack_state.owner_fighter->play_character_sound(16);
                        counter_0 += 1.0;
                    }
                    break;
                }
            }
        }
        if (sequence_index == 2 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (entry(1))
            aim_unbounded();
        return;
    }
    case RemiliaMiserableFatePatternB:
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time > 60) {
            next_sequence_block();
            acceleration_y = 0.4f;
            return;
        }
        if (sequence_index >= 3 && sequence_index <= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (entry(1))
            velocity_y = 0.0f;
        if (entry(2)) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(RemiliaObjectRedNightlessCastle, position_x,
                                           stage_surface_height_at_x(this), facing, 1, params, 3);
            play_character_sound(50);
        }
        return;
    case RemiliaBombardNightPatternA:
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && position_y >= 1280.0f) {
            position_y = 1280.0f;
            zero_velocity_acceleration();
            next_sequence_block();
            return;
        }
        if (sequence_index == 2) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                if (sequence_time == 45) {
                    position_x = attack_state.opponent->position_x;
                    saved_x_0 = position_x;
                    float params[3] = {0.0f, 0.0f, 6.0f};
                    spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x, 0.0f,
                                                   facing, -1, params, 3);
                }
                if (sequence_time >= 120)
                    position_x = saved_x_0;
                break;
            case DifficultyHard:
                if (sequence_time == 30) {
                    position_x = attack_state.opponent->position_x;
                    saved_x_0 = position_x;
                    float params[3] = {0.0f, 0.0f, 6.0f};
                    spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x, 0.0f,
                                                   facing, -1, params, 3);
                }
                if (sequence_time >= 100)
                    position_x = saved_x_0;
                break;
            case DifficultyNormal:
                if (sequence_time == 15) {
                    position_x = attack_state.opponent->position_x;
                    saved_x_0 = position_x;
                    float params[3] = {0.0f, 0.0f, 6.0f};
                    spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x, 0.0f,
                                                   facing, -1, params, 3);
                }
                if (sequence_time >= 80)
                    position_x = saved_x_0;
                break;
            case DifficultyEasy:
                if (!sequence_time) {
                    position_x = attack_state.opponent->position_x;
                    saved_x_0 = position_x;
                    float params[3] = {0.0f, 0.0f, 6.0f};
                    spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x, 0.0f,
                                                   facing, -1, params, 3);
                }
                if (sequence_time >= 60)
                    position_x = saved_x_0;
                break;
            }
            if (sequence_time >= 60) {
                next_sequence_block();
                float params[3] = {0.0f, 0.0f, 2.0f};
                spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                               position_y, facing, 1, params, 3);
                velocity_y = -70.0f;
            }
        }
        if (sequence_index == 3) {
            position_x = saved_x_0;
            float trail[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                           position_y + 100.0, facing, -1, trail, 3);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                shake_camera(8.0f);
                play_character_sound(57);
                position_y = stage_surface_height_at_x(this);
                velocity_x = -15.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.4f;
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                               position_y, facing, -1, params, 3);
                params[SpawnParamSpeed] = 25.0f;
                params[SpawnParamVariant] = 1.0f;
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    params[SpawnParamHeading] =
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(30)))) +
                        (n * 45.0 + 30.0);
                    if (params[SpawnParamHeading] >= 0.0f && params[SpawnParamHeading] <= 180.0f)
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, 1, params, 3);
                    else
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, -1, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 35.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight,
                                               50 * facing + position_x, position_y, facing, 1,
                                               params, 3);
                spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight,
                                               50 * facing + position_x, position_y, -facing, 1,
                                               params, 3);
                switch (g_battle_difficulty) {
                case DifficultyNormal:
                    for (float n = 0.0f; n < 3.0f; n = n + 1.0) {
                        params[SpawnParamHeading] = -45.0 - n * 45.0;
                        params[SpawnParamSpeed] = 10.0f;
                        params[SpawnParamVariant] = 7.0f;
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, 1, params, 3);
                    }
                    break;
                case DifficultyHard:
                    for (float n = 0.0f; n < 5.0f; n = n + 1.0) {
                        params[SpawnParamHeading] = -30.0 - n * 30.0;
                        params[SpawnParamSpeed] = 10.0f;
                        params[SpawnParamVariant] = 7.0f;
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, 1, params, 3);
                    }
                    break;
                case DifficultyLunatic:
                    for (float n = 0.0f; n < 7.0f; n = n + 1.0) {
                        params[SpawnParamHeading] = -30.0 - n * 20.0;
                        params[SpawnParamSpeed] = 10.0f;
                        params[SpawnParamVariant] = 7.0f;
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, 1, params, 3);
                    }
                    break;
                }
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            if (g_battle_difficulty == DifficultyLunatic &&
                ((classify_fighter_x_boundary() == 1 && facing == 1) ||
                 (classify_fighter_x_boundary() == -1 && facing == -1))) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                set_action(RemiliaBombardNightPatternB);
                select_sequence(3);
                attack_state.remaining_hits = 1;
                return;
            }
            velocity_x += 0.1f;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(6);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (entry(1)) {
            play_character_sound(13);
            velocity_x = 0.0f;
            velocity_y = 40.0f;
        }
        return;
    case RemiliaBombardNightPatternB:
        if (sequence_index == 7)
            resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (entry(1)) {
            flag_0 = 1;
            velocity_x = -30.0f;
            velocity_y =
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(12)))) + 10.0;
            acceleration_y = 0.3f;
            play_character_sound(13);
        }
        if (entry(4)) {
            aim_shot_b(10.0f, 70.0f);
            angle_2 = 0.0f;
            set_velocity_polar(0.0f, 50.0f);
            center_x = 0.0f;
            center_y = 80.0f;
            rotation_z = angle_2;
            play_character_sound(14);
            float params[3] = {rotation_z, 0.0f, 9.0f};
            spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x, position_y,
                                           facing, 1, params, 3);
            return;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_index == 2) {
            if ((classify_fighter_x_boundary() == 1 && facing == 1) ||
                (classify_fighter_x_boundary() == -1 && facing == -1)) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                next_sequence_block();
                return;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(7);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 4) {
            float params[3] = {0.0f, 0.0f, 10.0f};
            spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, 50 * facing + position_x,
                                           position_y + 80.0, facing, -1, params, 3);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                reset_transform();
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                select_sequence(7);
            }
            if ((classify_fighter_x_boundary() == 1 && facing == -1) ||
                (classify_fighter_x_boundary() == -1 && facing == 1)) {
                reset_transform();
                select_sequence(5);
                velocity_x = -15.0f;
                velocity_y = 12.0f;
                acceleration_y = 0.5f;
                shake_camera(8.0f);
                play_character_sound(57);
                float impact[3];
                switch (g_battle_difficulty) {
                case DifficultyNormal:
                    for (float n = 0.0f; n < 3.0f; n = n + 1.0) {
                        impact[SpawnParamHeading] = -135.0 - n * 45.0;
                        impact[SpawnParamSpeed] = 10.0f;
                        impact[SpawnParamVariant] = 7.0f;
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, 1, impact, 3);
                    }
                    break;
                case DifficultyHard:
                    for (float n = 0.0f; n < 5.0f; n = n + 1.0) {
                        impact[SpawnParamHeading] = -120.0 - n * 30.0;
                        impact[SpawnParamSpeed] = 10.0f;
                        impact[SpawnParamVariant] = 7.0f;
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, 1, impact, 3);
                    }
                    break;
                case DifficultyLunatic:
                    for (float n = 0.0f; n < 7.0f; n = n + 1.0) {
                        impact[SpawnParamHeading] = -120.0 - n * 20.0;
                        impact[SpawnParamSpeed] = 10.0f;
                        impact[SpawnParamVariant] = 7.0f;
                        spawn_owned_object_via_manager(RemiliaStoryObjectBombardNight, position_x,
                                                       position_y, facing, 1, impact, 3);
                    }
                    break;
                }
                return;
            }
        }
        if (sequence_index == 5 || sequence_index == 6) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(7);
            } else {
                velocity_x += 0.1f;
                if (velocity_x > 0.0f)
                    velocity_x = 0.0f;
            }
        }
        return;
    case RemiliaVampireSwoopPatternA:
        teleport_story_vampire_swoop(12.0f, 18.0f);
        return;
    case RemiliaVampireSwoopPatternB:
        teleport_story_vampire_swoop(20.0f, 12.0f);
        return;

    case RemiliaRemiliaStalkerPattern:
        if (sequence_index >= 1 && sequence_index <= 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            next_sequence_block();
        if (advance_animation()) {
            set_action(RemiliaRemiliaStalkerFollowUp);
            facing = -1;
        }
        if (entry(1)) {
            velocity_x = (640.0 - position_x) / 30.0 * facing;
            velocity_y = 15.0f;
            acceleration_y = 1.0f;
            set_story_card_banner(-1);
            story_spell_result_eligible = 1;
            spell_finish();
        }
        return;
    case RemiliaRemiliaStalkerFollowUp:
        if (sequence_index >= 1 && sequence_index <= 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (velocity_y < 0.0f)
                velocity_y = 0.0f;
            velocity_x = (640.0 - position_x) / 20.0 * facing;
        }
        if (sequence_index == 2) {
            if (!state_0) {
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (count_1 >= 60) {
                        count_1 = 0;
                        state_0 = 1;
                    } else
                        ++count_1;
                    break;
                case DifficultyHard:
                    if (count_1 >= 60) {
                        count_1 = 0;
                        state_0 = 1;
                    } else
                        ++count_1;
                    break;
                case DifficultyNormal:
                    if (count_1 >= 60) {
                        count_1 = 0;
                        state_0 = 1;
                    } else
                        ++count_1;
                    break;
                case DifficultyEasy:
                    if (count_1 >= 60) {
                        count_1 = 0;
                        state_0 = 1;
                    } else
                        ++count_1;
                    break;
                }
            }
            if (state_0 == 1) {
                float params[3];
                if (!count_1) {
                    play_character_sound(61);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 0.0f;
                    params[SpawnParamVariant] = 7.0f;
                    spawn_offset(RemiliaStoryObjectRemiliaStalker, 0, 230.0, params, 3);
                }
                if (!(sequence_time % 6)) {
                    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
                    params[SpawnParamRadius1] =
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(600)))) +
                        100.0;
                    params[SpawnParamVariant] = 5.0f;
                    spawn_owned_object_via_manager(
                        RemiliaStoryObjectRemiliaStalker,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                params[SpawnParamRadius1] * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                params[SpawnParamRadius1] +
                            (position_y + 230.0),
                        facing, 1, params, 3);
                }
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (!count_1)
                        ring_story_remilia_stalker(params, 12, 30.0);
                    if (count_1 >= 90) {
                        count_1 = 0;
                        state_0 = 2;
                    } else
                        ++count_1;
                    break;
                case DifficultyHard:
                    if (!count_1)
                        ring_story_remilia_stalker(params, 10, 36.0);
                    if (count_1 >= 90) {
                        count_1 = 0;
                        state_0 = 2;
                    } else
                        ++count_1;
                    break;
                case DifficultyNormal:
                    if (!count_1)
                        ring_story_remilia_stalker(params, 8, 45.0);
                    if (count_1 >= 90) {
                        count_1 = 0;
                        state_0 = 2;
                    } else
                        ++count_1;
                    break;
                case DifficultyEasy:
                    if (!count_1)
                        ring_story_remilia_stalker(params, 6, 60.0);
                    if (count_1 >= 90) {
                        count_1 = 0;
                        state_0 = 2;
                    } else
                        ++count_1;
                    break;
                }
            }
            if (state_0 == 2) {
                if (!count_1) {
                    shake_camera(10.0f);
                    play_character_sound(62);
                    float flash[3] = {0.0f, 0.0f, 6.0f};
                    spawn_offset(RemiliaStoryObjectRemiliaStalker, 0, 230.0, flash, 3);
                    spawn_offset(RemiliaStoryObjectRemiliaStalker, 0, 230.0, flash, 3);
                    spawn_offset(RemiliaStoryObjectRemiliaStalker, 0, 230.0, flash, 3);
                    float params[3];
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        burst_story_remilia_stalker(params, 30, 2.0);
                        break;
                    case DifficultyHard:
                        burst_story_remilia_stalker(params, 20, 3.0);
                        break;
                    case DifficultyNormal:
                        burst_story_remilia_stalker(params, 12, 3.0);
                        break;
                    case DifficultyEasy:
                        burst_story_remilia_stalker(params, 8, 3.0);
                        break;
                    }
                }
                if (count_1 >= 30) {
                    count_1 = 0;
                    state_0 = 0;
                } else
                    ++count_1;
            }
        }
        if (advance_animation()) {
            set_action(RemiliaRemiliaStalkerFollowUp);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.3f;
        }
        return;
    case FighterStorySpellDeclare:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 7) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            spell_finish();
        }
        return;
    case FighterStoryEntranceLeap:
        if (!sequence_index) {
            velocity_y -= 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                play_shared_sound(SystemSoundLand);
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        if (sequence_index <= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                play_shared_sound(SystemSoundLand);
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                position_x = 480.0f;
            }
            if (position_x > 480.0f)
                position_x = 480.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        if (sequence_index <= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                play_shared_sound(SystemSoundLand);
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                position_x = 800.0f;
            }
            if (position_x < 800.0f)
                position_x = 800.0f;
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
