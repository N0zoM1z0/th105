#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include <deque>
#include "battle/spell/Spell.hpp"
#include "battle/BattleState.hpp"
#include "engine/AbsoluteScalarFloat.hpp"
#include "engine/SqrtFloat.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yukari/YukariActions.hpp"

using namespace th105;

// 0x0057B030: per-frame behaviour of Yukari's current action.
__forceinline bool Yukari::entry(short seq)
{
    return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
}

__forceinline void Yukari::dash_dust(bool reverse)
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

__forceinline void Yukari::dash_effects(bool reverse, double height, bool ahead)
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
    dispatch_indexed_event_member(SystemSoundDash);
}

__forceinline void Yukari::idle_motion()
{
    if (!carry_dash_momentum) {
        zero_velocity_acceleration();
        return;
    }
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

__forceinline void Yukari::ground_face()
{
    if (position_x > attack_state.opponent->position_x)
        facing = -1;
    if (position_x < attack_state.opponent->position_x)
        facing = 1;
}

__forceinline void Yukari::normal_jump(float vx)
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
    advance_frame_and_dispatch();
    if (entry(1)) {
        velocity_x = vx;
        velocity_y = 12.5f;
        acceleration_y = 0.55f;
        carry_dash_momentum = 0;
    }
}

__forceinline void Yukari::spawn_offset(int object, int xoff, double height, float *packet,
                                        int count)
{
    spawn_owned_object_via_manager(
        object,
        xoff == 0 ? position_x
                  : static_cast<float>(xoff * facing + static_cast<double>(position_x)),
        position_y + height, facing, 1, packet, count);
}

__forceinline void Yukari::ensure_recovery_object()
{
    if (!recovery_effect_spawned) {
        recovery_effect_spawned = 1;
        spawn_owned_object_via_manager(RECOVERY_EFFECT, position_x, position_y, facing, -1, 0, 0);
    }
}

__forceinline void Yukari::recovery_land(short action)
{
    momentum_x_0 = 100 * static_cast<int>(velocity_x);
    momentum_y_1 = 100 * static_cast<int>(velocity_y);
    zero_velocity_acceleration();
    position_y = stage_surface_height_at_x(this);
    set_action(action);
}

__forceinline void Yukari::recovery_slide(double step, bool counter_velocity)
{
    if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
        velocity_x = velocity_x + step;
        if (velocity_x > 0.0f)
            velocity_x = 0.0f;
        if (contact_was_nonprojectile)
            outgoing_push_x = counter_velocity ? static_cast<float>(recoil_0 * -2.0) : velocity_x;
    }
}

__forceinline bool Yukari::recovery_entry_sequence()
{
    if (entry(1)) {
        ensure_recovery_object();
        if (velocity_y != 0.0f) {
            if (velocity_x == 0.0f)
                select_sequence(3);
            else
                select_sequence(2);
            return true;
        }
    }
    return false;
}

__forceinline void Yukari::packet_recovery(float mode)
{
    float packet[3] = {0.0f, 0.0f, mode};
    spawn_owned_object_via_manager(YukariObjectRecovery, position_x, position_y, facing, -1, packet,
                                   3);
}

__forceinline void Yukari::packet_recovery_pair()
{
    float packet[3] = {0.0f, 0.0f, 0.0f};
    spawn_owned_object_via_manager(YukariObjectRecovery, position_x, position_y, facing, -1, packet,
                                   3);
    packet[2] = 6.0f;
    spawn_owned_object_via_manager(YukariObjectRecovery, position_x, position_y, facing, -1, packet,
                                   3);
}

__forceinline bool Yukari::recover_action()
{
    if (!advance_frame_and_dispatch())
        return false;
    if (fighter_category == FighterCategoryStoryOpponent) {
        set_action(FighterStoryIdle);
        melee_invulnerable_time = 3;
        bullet_invulnerable_time = 3;
        return true;
    }
    set_action(FighterStand);
    if (input_vertical > 0)
        set_action(FighterCrouchDown);
    return false;
}

__forceinline void Yukari::decelerate(double amount, bool clear)
{
    velocity_x = velocity_x - amount;
    if (velocity_x < 0.0f) {
        velocity_x = 0.0f;
        if (clear)
            carry_dash_momentum = 0;
    }
}

__forceinline void Yukari::packet_melee(float mode, int layer)
{
    float packet[3] = {0.0f, 0.0f, mode};
    spawn_owned_object_via_manager(YukariObjectMelee, position_x, position_y, facing, layer, packet,
                                   3);
}

__forceinline void Yukari::aim_shot_b(float cap)
{
    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y,
                             (attack_state.opponent->position_x - position_x) * facing);
    if (angle_2 < -cap)
        angle_2 = -cap;
    if (angle_2 > cap)
        angle_2 = cap;
}

__forceinline void Yukari::charge_shot_b()
{
    next_sequence_block();
    emit_effect(CommonEffectShockwave, 30 * facing + position_x, position_y + 190.0, facing, 1);
}

__forceinline void Yukari::fan_shot_b(double height, bool air)
{
    if (flag_0 != 1)
        return;
    if (!sequence_index) {
        if (count_1 % 3 == 0 && count_2 < 5) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            if (air && !count_2)
                consume_spirit(200, 45);
            float packet[3];
            for (int n = 0; n < 45; n += 15) {
                packet[0] = (angle_2 - 20.0) + 10 * count_2 + n - 15.0;
                packet[1] = 10.0f;
                packet[2] = 0.0f;
                spawn_offset(YukariObjectShotB, 82, height, packet, 3);
            }
            charge_card_gauge(10);
            dispatch_character_wave_handle(2);
            ++count_2;
        }
    } else {
        if (count_1 % 3 == (air ? 1 : 0) && count_2 < 5) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            if (air && !count_2)
                consume_spirit(200, 45);
            float packet[3];
            for (int n = 0; n < 75; n += 15) {
                packet[0] = (angle_2 - 20.0) + 10 * count_2 + n - 30.0;
                packet[1] = 10.0f;
                packet[2] = 0.0f;
                spawn_offset(YukariObjectShotB, 82, height, packet, 3);
            }
            charge_card_gauge(10);
            dispatch_character_wave_handle(2);
            ++count_2;
        }
    }
    ++count_1;
}

__forceinline void Yukari::ground_shot_b()
{
    resolve_stage_surface_landing_transition();
    if (!input_b)
        button_held = 0;
    fan_shot_b(135.0, false);
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (entry(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 2 && button_held) {
            charge_shot_b();
            return;
        }
        if (!frame_timer && frame_index == 3) {
            flag_0 = 1;
            angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y,
                                     (attack_state.opponent->position_x - position_x) * facing);
            consume_spirit(200, 45);
            if (angle_2 < -30.0f)
                angle_2 = -30.0f;
            if (angle_2 > 30.0f)
                angle_2 = 30.0f;
        }
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 2) {
        flag_0 = 1;
        consume_spirit(200, 45);
        aim_shot_b(30.0f);
    }
}

__forceinline void Yukari::fan_shot_c(int x, double y, float angle)
{
    float packet[4];
    for (float n = 0.0f; n < 2.0f; n = n + 1.0) {
        packet[0] = angle;
        packet[1] = 10.0f;
        packet[2] = 0.0f;
        packet[3] = 5.0 + n * 5.0;
        spawn_offset(YukariObjectShotC, x, y, packet, 4);
    }
    for (float n = 0.0f; n < 2.0f; n = n + 1.0) {
        packet[0] = angle;
        packet[1] = -10.0f;
        packet[2] = 0.0f;
        packet[3] = n * 5.0 + 5.0;
        spawn_offset(YukariObjectShotC, x, y, packet, 4);
    }
    packet[0] = angle;
    packet[1] = 0.0f;
    packet[2] = 0.0f;
    packet[3] = 0.0f;
    spawn_offset(YukariObjectShotC, x, y, packet, 4);
}

__forceinline void Yukari::split_shot_c(int x, double y)
{
    float packet[4];
    for (float n = 0.0f; n < 3.0f; n = n + 1.0) {
        packet[0] = -90.0f;
        packet[1] = 10.0f;
        packet[2] = 5.0f;
        packet[3] = n * 5.0 + 10.0;
        spawn_offset(YukariObjectShotC, x, y, packet, 4);
    }
    for (float n = 0.0f; n < 3.0f; n = n + 1.0) {
        packet[0] = 90.0f;
        packet[1] = 10.0f;
        packet[2] = 6.0f;
        packet[3] = n * 5.0 + 10.0;
        spawn_offset(YukariObjectShotC, x, y, packet, 4);
    }
}

__forceinline void Yukari::ground_tamatebako(unsigned &control, int frame, int x)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 0;
    if (!control)
        button_held = 0;
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (entry(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index && !frame_timer && frame_index == frame) {
        attack_state.collision_result = th105::CollisionHitConfirm;
        consume_spirit(200, 120);
        charge_card_gauge(50);
        float packet[3] = {0.0f, 0.0f, 0.0f};
        spawn_owned_object_via_manager(YukariObjectTamatebako, x * facing + position_x, 0.0f,
                                       facing, 1, packet, 3);
        dispatch_character_wave_handle(10);
    }
}

__forceinline void Yukari::air_tamatebako(unsigned &control, int x)
{
    if (sequence_index == 2)
        resolve_stage_surface_landing_transition();
    attack_state.skill_index = 0;
    if (!control)
        button_held = 0;
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (entry(1) || entry(2)) {
        set_action(FighterFall);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(YukariObjectTamatebako, x * facing + position_x, 640.0f,
                                           facing, 1, packet, 3);
            dispatch_character_wave_handle(10);
        }
        if (!frame_timer && frame_index == 7)
            acceleration_y = 0.5f;
    }
}

__forceinline void Yukari::ground_itarutokoro_seizan(unsigned &control)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 4;
    if (!control)
        button_held = 0;
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (entry(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index && !frame_timer && frame_index == 5) {
        consume_spirit(200, 120);
        charge_card_gauge(50);
        float packet[3] = {0.0f, 0.0f, 0.0f};
        spawn_offset(YukariObjectItarutokoroSeizan, 100, 145.0, packet, 3);
        dispatch_character_wave_handle(17);
    }
}

__forceinline void Yukari::ground_miwaku_no_esa(unsigned &control, int x, double y)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 8;
    if (!control)
        button_held = 0;
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (entry(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 4 && button_held) {
            next_sequence_block();
            emit_effect(CommonEffectShockwave, position_x - 40 * facing, position_y + 158.0, facing,
                        1);
            return;
        }
        if (!frame_timer && frame_index == 5) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(YukariObjectMiwakuNoEsa, x, y, packet, 3);
            dispatch_character_wave_handle(21);
        }
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 2) {
        consume_spirit(200, 120);
        charge_card_gauge(50);
        float packet[3] = {0.0f, 0.0f, 4.0f};
        spawn_offset(YukariObjectMiwakuNoEsa, x, y, packet, 3);
        dispatch_character_wave_handle(21);
    }
}

__forceinline void Yukari::air_zenji_youchou_a(float speed, float first_x, float first_square,
                                               float second_x, float second_square)
{
    if (sequence_index == 5)
        resolve_stage_surface_landing_transition();
    attack_state.skill_index = 1;
    if (sequence_index < 5) {
        if (sequence_index == 4) {
            acceleration_y = 0.6f;
            velocity_y = velocity_y - 0.6f;
        }
        double y = position_y + velocity_y;
        if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(5);
            return;
        }
    }
    if (sequence_index == 3 && !sequence_time) {
        consume_spirit(200, 120);
        attack_state.collision_result = th105::CollisionHitConfirm;
        charge_card_gauge(50);
        float packet[3] = {0.0f, speed, 0.0f};
        spawn_offset(YukariObjectZenjiYouchouA, 43, 107.0, packet, 3);
        packet[0] = atan2_degrees(135.0f, first_x);
        float first_speed = sqrt_float_value(first_square) / 15.0;
        packet[1] = first_speed;
        packet[2] = 2.0f;
        spawn_offset(YukariObjectZenjiYouchouA, 43, 107.0, packet, 3);
        packet[0] = atan2_degrees(-135.0f, first_x);
        packet[1] = first_speed;
        spawn_offset(YukariObjectZenjiYouchouA, 43, 107.0, packet, 3);
        packet[0] = atan2_degrees(-115.0f, second_x);
        float second_speed = sqrt_float_value(second_square) / 15.0;
        packet[1] = second_speed;
        spawn_offset(YukariObjectZenjiYouchouA, 43, 107.0, packet, 3);
        packet[0] = atan2_degrees(115.0f, second_x);
        packet[1] = second_speed;
        spawn_offset(YukariObjectZenjiYouchouA, 43, 107.0, packet, 3);
    }
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (entry(5)) {
        set_action(FighterFall);
        return;
    }
    if (sequence_index == 1 && sequence_time > 0)
        next_sequence_block();
}

__forceinline void Yukari::hold_gensou_manji_gasa(unsigned &control, float angle)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 5;
    if (!control)
        button_held = 0;
    if (sequence_index == 1) {
        rotation_z = rotation_z - 40.0;
        if ((count_0 >= 15 && !button_held) || count_0 >= 120) {
            next_sequence_block();
            rotation_z = 0.0f;
            return;
        }
        ++count_0;
    }
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (entry(1) && !count_0) {
        consume_spirit(200, 120);
        charge_card_gauge(50);
        float packet[3] = {angle, 15.0f, 0.0f};
        if (skill_levels[YukariLevelGensouManjiGasa] >= 4)
            packet[2] = 2.0f;
        spawn_offset(YukariObjectGensouManjiGasa, 0, 135.0, packet, 3);
        center_x = 0.0f;
        center_y = 135.0f;
        dispatch_character_wave_handle(12);
    }
    if (sequence_index == 2 && !frame_timer && frame_index == 8) {
        dispatch_character_wave_handle(18);
        attack_state.collision_result = th105::CollisionHitConfirm;
    }
}

__forceinline void Yukari::open_shot_stockpile_gap(bool air, StockpileGapSequence sequence,
                                                   int wave)
{
    if (!air || sequence_index == 1)
        resolve_stage_surface_landing_transition();
    attack_state.skill_index = 2;
    if (air && !sequence_index) {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            next_sequence_block();
            zero_velocity_acceleration();
            return;
        }
    }
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (air && entry(1)) {
        set_action(FighterFall);
        return;
    }
    if (!air || !sequence_index) {
        if (!frame_timer && frame_index == 7) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(25);
            float payload[3] = {0.0f, 0.0f, sequence};
            spawn_offset(SHOT_STOCKPILE_GAP, 65, 100.0, payload, 3);
            dispatch_character_wave_handle(wave);
        }
        if (air && !frame_timer && frame_index == 14)
            acceleration_y = 0.5f;
    }
}

__forceinline void Yukari::cast_paired_orb(bool air)
{
    if (!air || sequence_index == 1)
        resolve_stage_surface_landing_transition();
    attack_state.skill_index = 6;
    if (air && !sequence_index) {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            next_sequence_block();
            zero_velocity_acceleration();
            return;
        }
    }
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (air && entry(1)) {
        set_action(FighterFall);
        return;
    }
    if (!air || !sequence_index) {
        if (!frame_timer && frame_index == 7) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            ++paired_orb_count;
            float payload[3] = {0.0f, paired_orb_count, 0.0f};
            spawn_offset(PAIRED_ORB, 65, 100.0, payload, 3);
            dispatch_character_wave_handle(19);
        }
        if (air && !frame_timer && frame_index == 14)
            acceleration_y = 0.5f;
    }
}

__forceinline void Yukari::vanish_gensou_kyousou_ana()
{
    center_x = 0.0f;
    center_y = 100.0f;
    scale_x = scale_x * 0.8f;
}

__forceinline void Yukari::opening_gensou_kyousou_ana()
{
    dispatch_character_wave_handle(15);
    float packet[3] = {0.0f, 0.0f, 0.0f};
    spawn_owned_object_via_manager(YukariObjectGensouKyousouAna, position_x, position_y + 100.0,
                                   facing, -1, packet, 3);
}

__forceinline void Yukari::ground_gensou_kyousou_ana()
{
    if (sequence_index > 0)
        resolve_stage_surface_landing_transition();
    attack_state.skill_index = 3;
    if (!sequence_index) {
        if (frame_index >= 5)
            vanish_gensou_kyousou_ana();
    } else
        decelerate(0.3f, false);
    if (sequence_index == 1 && sequence_time >= 36)
        next_sequence_block();
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (!sequence_index) {
        if (!frame_timer && frame_index == 2)
            opening_gensou_kyousou_ana();
        {
            if (!frame_timer && frame_index == 5) {
                consume_spirit(200, 120);
                charge_card_gauge(50);
            }
            if (!frame_timer && frame_index == 7) {
                if (facing * input_horizontal > 0)
                    position_x = 450 * facing + position_x;
                if (facing * input_horizontal < 0)
                    position_x = position_x - 300 * facing;
                if (!input_horizontal)
                    position_x = 250 * facing + position_x;
                if (position_x > 980.0f && facing == 1)
                    position_x = 980.0f;
                if (position_x < 200.0f && facing == -1)
                    position_x = 200.0f;
                position_y = stage_surface_height_at_x(this);
            }
        }
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 3 && count_0 == 1) {
        attack_state.remaining_hits = 1;
        ++count_0;
    }
    if (entry(1)) {
        if (!count_0) {
            dispatch_character_wave_handle(16);
            float packet[3] = {0.0f, 0.0f, 1.0f};
            spawn_owned_object_via_manager(YukariObjectGensouKyousouAna, 70 * facing + position_x,
                                           position_y + 100.0, facing, -1, packet, 3);
            sequence_time = 0;
            scale_x = 1.0f;
            velocity_x = 20.0f;
            melee_invulnerable_time = 6;
            bullet_invulnerable_time = 6;
        }
        ++count_0;
    }
}

__forceinline void Yukari::diving_gensou_kyousou_ana()
{
    if (sequence_index == 2)
        resolve_stage_surface_landing_transition();
    attack_state.skill_index = 3;
    if (!sequence_index && frame_index >= 5)
        vanish_gensou_kyousou_ana();
    if (sequence_index == 1) {
        center_x = 0.0f;
        center_y = 100.0f;
        rotation_z = rotation_z - 35.0;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            rotation_z = 0.0f;
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            next_sequence_block();
        }
    }
    if (sequence_index == 2 && velocity_x != 0.0f) {
        velocity_x = velocity_x * 0.8f;
        if (absolute_scalar_float(velocity_x) < 0.01f)
            velocity_x = 0.0f;
    }
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (!sequence_index) {
        if (!frame_timer && frame_index == 2)
            opening_gensou_kyousou_ana();
        {
            if (!frame_timer && frame_index == 5) {
                consume_spirit(200, 120);
                charge_card_gauge(50);
            }
            if (!frame_timer && frame_index == 7) {
                int input = input_horizontal * facing;
                if (input > 0)
                    velocity_1 = 1.0f;
                else if (input < 0)
                    velocity_1 = -1.0f;
                position_y = stage_surface_height_at_x(this) + 600.0;
            }
        }
    }
    if (sequence_index == 1 && sequence_time == 6) {
        attack_state.remaining_hits = 1;
        ++count_0;
    }
    if (entry(1)) {
        if (!count_0) {
            dispatch_character_wave_handle(16);
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_owned_object_via_manager(YukariObjectGensouKyousouAna, position_x, position_y,
                                           facing, -1, packet, 3);
            sequence_time = 0;
            scale_x = 1.0f;
            velocity_x = 0.0f;
            velocity_y = -25.0f;
            velocity_x = velocity_1 * 25.0;
            melee_invulnerable_time = 6;
            bullet_invulnerable_time = 6;
        }
        ++count_0;
    }
}

__forceinline void Yukari::opening_nikutai_bunkai_ki()
{
    center_x = 0.0f;
    center_y = 135.0f;
    float packet[3] = {0.0f, 0.0f, 1.0f};
    spawn_owned_object_via_manager(YukariObjectNikutaiBunkaiKi, position_x, position_y, facing, -1,
                                   packet, 3);
    packet[1] = 0.5f;
    packet[2] = 4.0f;
    spawn_owned_object_via_manager(YukariObjectNikutaiBunkaiKi, position_x, position_y, facing, -1,
                                   packet, 3);
    packet[2] = 4.0f;
    packet[1] = 0.25f;
    spawn_owned_object_via_manager(YukariObjectNikutaiBunkaiKi, position_x, position_y, facing, -1,
                                   packet, 3);
    dispatch_character_wave_handle(1);
    consume_spirit(200, 120);
    charge_card_gauge(50);
}

__forceinline void Yukari::packet_nikutai_bunkai_ki(float mode)
{
    float packet[3] = {0.0f, 0.0f, mode};
    spawn_owned_object_via_manager(YukariObjectNikutaiBunkaiKi, position_x, position_y, facing, 1,
                                   packet, 3);
}

__forceinline void Yukari::launch_nikutai_bunkai_ki(float mode)
{
    velocity_x = 6.0f;
    float packet[3] = {0.0f, 0.5f, 4.0f};
    spawn_owned_object_via_manager(YukariObjectNikutaiBunkaiKi, position_x, position_y, facing, -1,
                                   packet, 3);
    packet[2] = 4.0f;
    packet[1] = 0.25f;
    spawn_owned_object_via_manager(YukariObjectNikutaiBunkaiKi, position_x, position_y, facing, -1,
                                   packet, 3);
    packet[2] = mode;
    spawn_owned_object_via_manager(YukariObjectNikutaiBunkaiKi, position_x, position_y - 250.0,
                                   facing, 1, packet, 3);
    dispatch_character_wave_handle(1);
}

__forceinline void Yukari::interval_clear()
{
    if (attack_state.collision_result && ++count_0 >= 6) {
        attack_state.collision_result = 0;
        count_0 = 0;
    }
}

__forceinline void Yukari::falling_nikutai_bunkai_ki()
{
    velocity_y -= acceleration_y;
    if (sequence_time % 12 == 0)
        dispatch_indexed_event_member(SystemSoundSwingHeavy);
    rotation_z = rotation_z - 40.0;
    interval_clear();
    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        reset_transform();
        position_y = stage_surface_height_at_x(this);
        zero_velocity_acceleration();
        next_sequence_block();
    }
}

__forceinline void Yukari::spell_flash(int xoff, double height, int outcome)
{
    pending_time_stop = 40;
    dispatch_indexed_event_member(SystemSoundSpellDeclare);
    emit_effect(CommonEffectSpellCall,
                xoff == 0  ? position_x
                : xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                           : static_cast<float>(xoff * facing + position_x),
                position_y + height, facing, 1);
    dispatch_indexed_sequence_window(0, outcome, 60);
    advance_secondary_event_effect_cycle();
}

__forceinline void Yukari::simple_spell(int object, int flash_frame, int flash_x, double flash_y,
                                        int window, int shot_frame, int shot_x, double shot_y,
                                        int wave)
{
    resolve_stage_surface_landing_transition();
    publish_texture_state(2, 2);
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
    if (!sequence_index) {
        if (!frame_timer && frame_index == flash_frame)
            spell_flash(flash_x, flash_y, window);
        if (!frame_timer && frame_index == shot_frame) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(object, shot_x, shot_y, packet, 3);
            dispatch_character_wave_handle(wave);
        }
    }
}

__forceinline void Yukari::shower_hikouchuu_nest()
{
    short tick = count_0;
    if (tick <= 0)
        return;
    if (tick % 2 == 0 && tick <= 60) {
        dispatch_character_wave_handle(21);
        float packet[3] = {0.0f, speed_0, 0.0f};
        double base_y = position_y + 350.0;
        spawn_owned_object_via_manager(
            YukariObjectHikouchuuNest,
            (100.0 - (static_cast<float>(static_cast<unsigned>(selector_random_roll(300))))) *
                    facing +
                position_x,
            base_y - (static_cast<float>(static_cast<unsigned>(selector_random_roll(400)))), facing,
            -1, packet, 3);
        speed_0 = speed_0 + 1.0;
    }
    ++count_0;
}

__forceinline void Yukari::difficulty_story_doppler_effect(int period, int extra_modulus)
{
    if (count_1 % period)
        return;
    dispatch_character_wave_handle(2);
    float packet[3];
    packet[1] = 0.0f;
    packet[2] = 0.0f;
    for (float n = 0.0f; n < 12.0f; n = n + 1.0) {
        packet[0] = n * 30.0;
        if (count_2 % 2 == 0)
            spawn_owned_object_via_manager(YukariStoryObjectDopplerEffect, position_x,
                                           100.0 + position_y, facing, 1, packet, 3);
        else
            spawn_owned_object_via_manager(YukariStoryObjectDopplerEffect, position_x,
                                           100.0 + position_y, -facing, 1, packet, 3);
    }
    if (extra_modulus && count_2 % extra_modulus == 0) {
        packet[2] = 1.0f;
        for (float n = 0.0f; n < 12.0f; n = n + 1.0) {
            packet[0] = n * 30.0;
            if (count_2 % 4 == 0)
                spawn_owned_object_via_manager(YukariStoryObjectDopplerEffect, position_x,
                                               position_y + 100.0, facing, 1, packet, 3);
            else
                spawn_owned_object_via_manager(YukariStoryObjectDopplerEffect, position_x,
                                               position_y + 100.0, -facing, 1, packet, 3);
        }
    }
    ++count_2;
}

__forceinline void Yukari::opening_story_split_everything()
{
    center_x = 0.0f;
    center_y = 135.0f;
    float packet[3] = {0.0f, 0.0f, 1.0f};
    spawn_owned_object_via_manager(YukariStoryObjectSplitEverything, position_x, position_y, facing,
                                   -1, packet, 3);
    packet[1] = 0.5f;
    packet[2] = 4.0f;
    spawn_owned_object_via_manager(YukariStoryObjectSplitEverything, position_x, position_y, facing,
                                   -1, packet, 3);
    packet[2] = 4.0f;
    packet[1] = 0.25f;
    spawn_owned_object_via_manager(YukariStoryObjectSplitEverything, position_x, position_y, facing,
                                   -1, packet, 3);
    dispatch_character_wave_handle(1);
}

__forceinline void Yukari::packet_story_split_everything(float mode)
{
    float packet[3] = {0.0f, 0.0f, mode};
    spawn_owned_object_via_manager(YukariStoryObjectSplitEverything, position_x, position_y, facing,
                                   1, packet, 3);
}

__forceinline void Yukari::launch_story_split_everything(float mode, float vx)
{
    velocity_x = vx;
    float packet[3] = {0.0f, 0.5f, 4.0f};
    spawn_owned_object_via_manager(YukariStoryObjectSplitEverything, position_x, position_y, facing,
                                   -1, packet, 3);
    packet[2] = 4.0f;
    packet[1] = 0.25f;
    spawn_owned_object_via_manager(YukariStoryObjectSplitEverything, position_x, position_y, facing,
                                   -1, packet, 3);
    packet[2] = mode;
    spawn_owned_object_via_manager(YukariStoryObjectSplitEverything, position_x, position_y - 250.0,
                                   facing, 1, packet, 3);
    dispatch_character_wave_handle(1);
}

__forceinline void Yukari::burst_story_split_everything(float *packet, int count, double angle,
                                                        int range, int speed_range, double speed)
{
    flag_4 = 1;
    for (int i = 0; i < count; ++i) {
        packet[0] = angle - static_cast<float>(static_cast<unsigned>(selector_random_roll(range)));
        packet[1] =
            static_cast<float>(static_cast<unsigned>(selector_random_roll(speed_range))) * 0.1f +
            speed;
        packet[2] = 12.0f;
        double base = position_x + 100.0;
        spawn_owned_object_via_manager(
            YukariStoryObjectSplitEverything,
            base - static_cast<float>(static_cast<unsigned>(selector_random_roll(200))),
            attack_state.owner_fighter->position_y, facing, 1, packet, 3);
    }
}

__forceinline void Yukari::finish_story_state()
{
    story_spell_result_eligible = 1;
    set_story_card_banner(-1);
    publish_texture_state(2, -1);
    restore_health_to_max();
    control_step = 0;
    control_phase = 1;
    cpu_input_plan = CPU_PLAN_UNSELECTED;
    control_delay = 0;
    cpu_combo_roll = 0;
    dispatch_indexed_event_member(SystemSoundSpellDeclare);
}

void Yukari::update_action()
{
    default_center_x = 0;
    default_center_y = 100;
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        float packet[1];
        if (current_action > FighterHitReactionLast &&
            current_action < FighterCrouchingGuardFirst) {
            packet[0] = 10.0f;
            spawn_offset(FighterObjectGuardBarrier, 80, 130.0, packet, 1);
            packet[0] = -10.0f;
            spawn_offset(FighterObjectGuardBarrier, 80, 130.0, packet, 1);
        }
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard) {
            packet[0] = 10.0f;
            spawn_offset(FighterObjectGuardBarrier, 60, 80.0, packet, 1);
            packet[0] = -10.0f;
            spawn_offset(FighterObjectGuardBarrier, 60, 80.0, packet, 1);
        }
        if (current_action == FighterAirGuard) {
            packet[0] = 10.0f;
            spawn_offset(FighterObjectGuardBarrier, 75, 140.0, packet, 1);
            packet[0] = -10.0f;
            spawn_offset(FighterObjectGuardBarrier, 75, 140.0, packet, 1);
        }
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
        if (advance_frame_and_dispatch() && !frame_index)
            set_action(FighterCrouch);
        return;
    case FighterCrouch:
        resolve_stage_surface_landing_transition();
        idle_motion();
        break;
    case FighterStandUp:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_frame_and_dispatch() && !frame_index)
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
        normal_jump(0.0f);
        return;
    case FighterForwardJump:
        normal_jump(4.0f);
        return;
    case FighterBackwardJump:
        normal_jump(-4.0f);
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
            if (!input_vertical) {
                set_action(FighterStand);
                return;
            }
            set_action(FighterCrouch);
        }
        return;
    case FighterAirHitLaunched:
        if (entry(1))
            ensure_recovery_object();
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        velocity_y -= acceleration_y;
        if (velocity_y > 0.0f)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            recovery_land(FighterGroundImpact);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        if (recoil_0 > 0)
            --recoil_0;
        recovery_slide(1.0, true);
        advance_frame_and_dispatch();
        return;
    case FighterAirHitHeavyFall:
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        if (entry(1))
            ensure_recovery_object();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            recovery_land(FighterGroundImpact);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        recovery_slide(1.0, false);
        advance_frame_and_dispatch();
        return;
    case FighterAirHitBlownBack:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            recovery_land(FighterGroundImpact);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        advance_frame_and_dispatch();
        if (recovery_entry_sequence())
            return;
        if (--recoil_0 < 0)
            recoil_0 = 0;
        recovery_slide(2.5, true);
        return;
    case FighterAirHitLaunchedWallBounce:
        if (entry(1))
            ensure_recovery_object();
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0f) {
            set_action(FighterWallSlam);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0f) {
            set_action(FighterWallBounce);
            return;
        }
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            recovery_land(FighterGroundImpact);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        advance_frame_and_dispatch();
        return;
    case FighterAirHitBlownBackWallBounce:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            recovery_land(FighterGroundImpact);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0f) {
            set_action(FighterWallSlam);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0f) {
            set_action(FighterWallBounce);
            return;
        }
        advance_frame_and_dispatch();
        recovery_entry_sequence();
        return;
    case FighterWallSlam:
        if (sequence_index > 0)
            rotation_z = rotation_z - 30.0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            dispatch_indexed_event_member(SystemSoundImpact);
            recovery_land(FighterGroundImpact);
            rotation_z = 0.0f;
            publish_battle_layout_scalar(4.0f);
            reset_transform();
            return;
        }
        advance_frame_and_dispatch();
        if (entry(1)) {
            facing = -facing;
            velocity_x = -3.0f;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            ensure_recovery_object();
        }
        return;
    case FighterAirHitSpinning:
        rotation_z = rotation_z - 30.0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            dispatch_indexed_event_member(SystemSoundImpact);
            recovery_land(FighterGroundImpact);
            rotation_z = 0.0f;
            publish_battle_layout_scalar(2.0f);
            reset_transform();
            return;
        }
        if (entry(1))
            ensure_recovery_object();
        advance_frame_and_dispatch();
        return;
    case FighterWallBounce:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            dispatch_indexed_event_member(SystemSoundImpact);
            recovery_land(FighterGroundImpact);
            publish_battle_layout_scalar(2.0f);
            return;
        }
        advance_frame_and_dispatch();
        if (entry(1)) {
            facing = -facing;
            velocity_x = -5.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.5f;
            ensure_recovery_object();
        }
        return;
    case FighterAirHitBlownBackGroundBounce:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            recovery_land(FighterGroundBounce);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        advance_frame_and_dispatch();
        if (recovery_entry_sequence())
            return;
        if (--recoil_0 < 0)
            recoil_0 = 0;
        recovery_slide(2.5, true);
        return;
    case FighterGroundBounce:
        if (sequence_index > 0) {
            rotation_z = rotation_z - 40.0;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                recovery_land(FighterGroundImpact);
                rotation_z = 0.0f;
                publish_battle_layout_scalar(2.0f);
                reset_transform();
                dispatch_indexed_event_member(SystemSoundImpact);
                return;
            }
        }
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = momentum_x_0 * 0.0025f;
            velocity_y = -momentum_y_1 * 0.0025f;
            acceleration_y = 0.25f;
            default_center_x = 0;
            default_center_y = 85;
            center_x = default_center_x;
            center_y = default_center_y;
        }
        return;
    case FighterAirGuardCrush:
        if (entry(1))
            ensure_recovery_object();
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        velocity_y -= acceleration_y;
        if (velocity_y > 0.0f)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            recovery_land(FighterGroundImpact);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        if (recoil_0 > 0)
            --recoil_0;
        recovery_slide(1.0, true);
        advance_frame_and_dispatch();
        return;
    case FighterGetUpForward:
        if (!frame_timer && !frame_index)
            packet_recovery_pair();
        if (!frame_index || frame_index >= 22)
            resolve_stage_surface_landing_transition();
        if (recover_action())
            return;
        if (!frame_timer && frame_index == 9)
            velocity_x = 30.0f;
        if (!frame_timer && frame_index == 10) {
            velocity_x = 0.0f;
            packet_recovery(3.0f);
        }
        if (!frame_timer && frame_index == 23)
            ground_face();
        return;
    case FighterGetUpBack:
        if (!frame_timer && !frame_index)
            packet_recovery_pair();
        if (!frame_index || frame_index >= 22)
            resolve_stage_surface_landing_transition();
        if (recover_action())
            return;
        if (!frame_timer && frame_index == 9)
            velocity_x = -30.0f;
        if (!frame_timer && frame_index == 10) {
            velocity_x = 0.0f;
            packet_recovery(3.0f);
        }
        if (!frame_timer && frame_index == 23)
            ground_face();
        return;
    case FighterGetUp:
        if (!frame_index || frame_index >= 22)
            resolve_stage_surface_landing_transition();
        if (!frame_timer && !frame_index)
            packet_recovery_pair();
        if (recover_action())
            return;
        if (!frame_timer && frame_index == 10 && hand_count > 0) {
            if (fighter_category == FighterCategoryStoryOpponent &&
                hand[0].record_id >= YukariStoryYakumoNest + DifficultyEasy &&
                hand[0].record_id <= YukariStoryYakumoNest + DifficultyLunatic) {
                color_alpha = 0;
                position_x = 640.0f;
                position_y = 200.0f;
                set_action(STORY_FINALE);
                facing = 1;
                return;
            }
            packet_recovery(3.0f);
        }
        if (!frame_timer && frame_index == 23)
            ground_face();
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (velocity_x > 8.0f) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 8.0f)
                velocity_x = 8.0f;
        }
        advance_frame_and_dispatch();
        if (!sequence_index && !frame_timer && frame_index == 3) {
            velocity_x = 11.0f;
            dash_effects(false, 80.0, true);
        }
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
            if ((input_horizontal * facing <= 0 && count_0 > 5) || count_0 > 60)
                set_action(FighterGroundDashForwardBrake);
        }
        return;
    case FighterGroundDashBack:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = velocity_x + 2.0;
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
        if (sequence_index == BACK_DASH_CROSS_STAGE && sequence_time >= 10) {
            if (facing == 1) {
                position_x = 1240.0f;
                position_y = stage_surface_height_at_x(this);
            } else {
                position_x = 40.0f;
                position_y = stage_surface_height_at_x(this);
            }
            if (sequence_time == 70) {
                float packet[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(YukariObjectFightergrounddashback,
                                               200 * facing + position_x, position_y + 70.0,
                                               -facing, -1, packet, 3);
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (entry(1)) {
            velocity_x = -10.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.6f;
            dash_effects(true, 80.0, false);
        }
        if (entry(BACK_DASH_WALL_ENTRY)) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (entry(BACK_DASH_CROSS_STAGE)) {
            if (facing == 1)
                dispatch_character_wave_handle(4);
            else
                dispatch_character_wave_handle(5);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(YukariObjectFightergrounddashback, position_x,
                                           position_y, facing, -1, packet, 3);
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
        if (!sequence_index && !frame_timer && frame_index == 3) {
            velocity_x = 9.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.45f;
            dash_effects(false, 110.0, true);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 3)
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
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1) {
                velocity_x = -9.0f;
                velocity_y = 5.0f;
                acceleration_y = 0.45f;
                dash_effects(true, 120.0, false);
            }
            if (!sequence_index && !frame_timer && frame_index == 9)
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = 0.0f;
        velocity_y = 20.0f;
        acceleration_y = 0.65f;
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = 9.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = -9.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = 1.0f;
        velocity_y = 18.5f;
        acceleration_y = 0.65f;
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = 10.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterFlight: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            return;
        }
        if (entry(1))
            dispatch_indexed_event_member(SystemSoundDash);
        if (entry(6)) {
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
        if (sequence_index == 5 || sequence_index == 6)
            velocity_y -= acceleration_y;
        if (sequence_index > 0 && sequence_index < 5) {
            ++count_3;
            turn_2 = heading_1 - static_cast<int>(angle_1);
            if (turn_2 > 180)
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 + 3.0;
                else
                    angle_1 = angle_1 + 1.0;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 - 3.0;
                else
                    angle_1 = angle_1 - 1.0;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            speed_0 = speed_0 + 0.3f;
            if (speed_0 > 10.0f)
                speed_0 = 10.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(5, 1);
            else
                consume_spirit(10, 1);
            rotation_z = -angle_1;
            if (velocity_x < 0.0f)
                rotation_z = 180.0 - angle_1;
            if (velocity_x < 0.0f && sequence_index == 1)
                select_sequence(3);
            if (velocity_x >= 0.0f && sequence_index == 3)
                select_sequence(1);
            if (velocity_x < 0.0f && sequence_index == 2)
                select_sequence(4);
            if (velocity_x >= 0.0f && sequence_index == 4)
                select_sequence(2);
            if (sequence_time % 5 == 1) {
                emit_effect(
                    CommonEffectDashRing,
                    lookup_orientation_cosine_quantized_abs(angle_1) * 100.0 * facing + position_x,
                    lookup_orientation_sine_quantized_abs(angle_1) * 100.0 + position_y + 100.0,
                    facing, 1);
            }
            // The gate is tested twice with no write or call between.
            if ((!input_d && count_3 > 10) || spirit <= 0) {
                if ((!input_d && count_3 > 10) || spirit <= 0) {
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
                                return;
                            }
                            select_sequence(6);
                            return;
                        }
                        if (position_x < attack_state.opponent->position_x) {
                            facing = -facing;
                            velocity_x = -velocity_x;
                            select_sequence(5);
                            return;
                        }
                        select_sequence(6);
                        return;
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = 0.0f;
        velocity_y = 20.0f;
        acceleration_y = 0.65f;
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = 9.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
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
        advance_frame_and_dispatch();
        if (!entry(1))
            return;
        velocity_x = -9.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if (!sequence_index && !frame_timer && frame_index == 3) {
            velocity_x = 5.5f;
            dash_effects(false, 80.0, true);
        }
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 13) || count_0 > 60)
                set_action(FighterGroundDashForwardBrake);
        }
        return;
    case FighterGroundBorderEscapeBack:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = velocity_x + 2.0;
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
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (entry(1)) {
            velocity_x = -10.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.6f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirBorderEscapeBack:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (frame_index <= 7 && sequence_time % 5 == 0)
            dash_dust(true);
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            velocity_x = -9.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.45f;
            dash_effects(true, 120.0, false);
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
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0)
            dash_dust(false);
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            velocity_x = 9.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.45f;
            dash_effects(false, 110.0, true);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 3)
            face_opponent_and_flip_horizontal_velocity();
        return;

    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (frame_index >= 5)
            decelerate(0.2f, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            velocity_x = 2.0f;
            carry_dash_momentum = 0;
            packet_melee(0.0f, 1);
        }
        if (!frame_timer && frame_index == 4) {
            dispatch_character_wave_handle(0);
            carry_dash_momentum = 0;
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
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2) {
                if (button_held) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, position_x - 92 * facing, position_y + 224.0,
                                facing, 1);
                    return;
                }
                velocity_x = 10.0f;
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 4) {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                velocity_x = 0.0f;
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 1) {
                velocity_x = 20.0f;
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 3) {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                velocity_x = 0.0f;
            }
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 3)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1)
                packet_melee(6.0f, -1);
            if (!frame_timer && frame_index == 4) {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                velocity_x = 0.0f;
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 1) {
                velocity_x = 20.0f;
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 3) {
                dispatch_character_wave_handle(0);
                velocity_x = 0.0f;
            }
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index > 4 && velocity_x > 0.0f)
            velocity_x = velocity_x - 1.0;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2)
            packet_melee(2.0f, 1);
        if (!frame_timer && frame_index == 3)
            dispatch_character_wave_handle(0);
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
            packet_melee(1.0f, 1);
        if (!frame_timer && frame_index == 5)
            dispatch_character_wave_handle(0);
        return;
    case FighterAirAttack6A:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (flag_0 == 1) {
            velocity_x = velocity_x * 0.9f;
            if (velocity_x < 2.0f)
                velocity_x = 2.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2)
                packet_melee(3.0f, 1);
            if (!frame_timer && frame_index == 4) {
                velocity_x = 15.0f;
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                dispatch_character_wave_handle(0);
                flag_0 = 1;
            }
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirAttack2A:
        if (sequence_index == 1) {
            center_x = 0.0f;
            center_y = 135.0f;
            rotation_z = rotation_z + 35.0;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                rotation_z = 0.0f;
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
            if (sequence_time % 20 == 0)
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            velocity_x = 7.5f;
            velocity_y = -7.5f;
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
        if (!frame_timer && frame_index == 2)
            packet_melee(2.0f, 1);
        if (!frame_timer && frame_index == 3)
            dispatch_character_wave_handle(0);
        return;
    case FighterAirDiveAttack:
        if (attack_state.collision_result) {
            if (++count_0 > 5) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (sequence_index == 1) {
            velocity_y = velocity_y - acceleration_y * 0.5;
            rotation_z = rotation_z + 40.0;
            velocity_y -= acceleration_y;
            if (sequence_time % 15 == 0)
                dispatch_indexed_event_member(SystemSoundSwingLight);
            double next_y = position_y + velocity_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                rotation_z = 0.0f;
                reset_transform();
                return;
            }
        }
        if (sequence_index == 2)
            decelerate(1.0, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 1)
            decelerate(2.0, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            velocity_x = 5.0f;
            carry_dash_momentum = 0;
            packet_melee(5.0f, 1);
        }
        if (!frame_timer && frame_index == 4) {
            dispatch_character_wave_handle(0);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (velocity_x > 0.0f)
            velocity_x = velocity_x - 0.75;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            velocity_x = 10.0f;
            carry_dash_momentum = 0;
        }
        if (!frame_timer && frame_index == 3)
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        if (!frame_timer && frame_index == 4)
            velocity_x = 0.0f;
        return;

    case FighterShotB:
        ground_shot_b();
        return;
    case FighterShot6B:
        ground_shot_b();
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (entry(0)) {
            float packet[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(YukariObjectShotB, position_x, position_y, facing, -1,
                                           packet, 3);
        }
        if (flag_0 == 1) {
            if (!sequence_index && count_1 % 3 == 0 && counter_1 < 5.0f) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                float packet[3];
                for (float n = 0.0f; n < 3.0f; n = n + 1.0) {
                    double sweep_angle = counter_1 * 5.0;
                    packet[0] = sweep_angle + (angle_2 - 20.0) + n * 10.0 - 10.0;
                    packet[1] = 10.0f;
                    packet[2] = 1.0f;
                    spawn_owned_object_via_manager(YukariObjectShotB,
                                                   (20.0 + counter_1 * 15.0) * facing + position_x,
                                                   position_y - 20.0, facing, 1, packet, 3);
                }
                charge_card_gauge(10);
                dispatch_character_wave_handle(2);
                counter_1 = counter_1 + 1.0;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 5) {
            flag_0 = 1;
            consume_spirit(200, 45);
            angle_2 = -60.0f;
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            flag_0 = 1;
            consume_spirit(200, 45);
            aim_shot_b(10.0f);
        }
        return;
    case FighterAirShotB:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            flag_0 = 0;
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (!input_b)
            button_held = 0;
        fan_shot_b(104.0, true);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2 && button_held) {
                charge_shot_b();
                return;
            }
            if (!frame_timer && frame_index == 3) {
                flag_0 = 1;
                aim_shot_b(30.0f);
            }
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 2) {
                flag_0 = 1;
                aim_shot_b(30.0f);
            }
            if (!frame_timer && frame_index == 7)
                acceleration_y = 0.6f;
        }
        return;
    case FighterAirShot2B:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (!sequence_index && frame_index >= 11 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            flag_0 = 0;
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (entry(0)) {
            float packet[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(YukariObjectShotB, position_x, position_y + 30.0, facing,
                                           -1, packet, 3);
        }
        if (!input_b)
            button_held = 0;
        if (flag_0 == 1) {
            if (!sequence_index && count_1 % 3 == 0 && counter_1 < 5.0f) {
                if (counter_1 == 0.0f)
                    consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                float packet[3];
                for (float n = 0.0f; n < 3.0f; n = n + 1.0) {
                    packet[0] = angle_2 - counter_1 * 10.0 + n * 10.0 - 10.0;
                    packet[1] = 10.0f;
                    packet[2] = 2.0f;
                    spawn_owned_object_via_manager(YukariObjectShotB,
                                                   (counter_1 * 15.0 + 20.0) * facing + position_x,
                                                   position_y + 40.0, facing, 1, packet, 3);
                }
                charge_card_gauge(10);
                dispatch_character_wave_handle(2);
                counter_1 = counter_1 + 1.0;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                flag_0 = 1;
                angle_2 = 80.0f;
            }
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.6f;
        }
        return;
    case FighterDashShotB:
        if (frame_index >= 10) {
            velocity_x = velocity_x - 1.0;
            resolve_stage_surface_landing_transition();
        } else
            velocity_x = velocity_x - 0.1f;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2)
            packet_melee(1.0f, 1);
        if (!frame_timer && frame_index == 5)
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        return;
    case FighterShotC:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            fan_shot_c(177, 90.0, 90.0f);
        }
        return;
    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            split_shot_c(177, 90.0);
        }
        return;
    case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(3)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && frame_index == 3 && !frame_timer) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            float packet[4];
            for (float n = 0.0f; n < 5.0f; n = n + 1.0) {
                packet[0] = 0.0f;
                packet[1] = 10.0f;
                packet[2] = packet[0];
                packet[3] = n * 5.0 + 10.0;
                spawn_offset(YukariObjectShotC, 75, 50.0, packet, 4);
            }
        }
        if (sequence_index == 1 && sequence_time > 20)
            next_sequence_block();
        return;
    case FighterAirShotC:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 1 && frame_index >= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            velocity_x = -5.0f;
            velocity_y = 7.5f;
            acceleration_y = 0.5f;
            fan_shot_c(75, 85.0, 90.0f);
        }
        return;
    case FighterAirShot6C:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 1 && frame_index >= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            velocity_x = -5.0f;
            velocity_y = 7.5f;
            acceleration_y = 0.5f;
            split_shot_c(75, 85.0);
        }
        return;
    case FighterAirShot2C:
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 1 && frame_index >= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            velocity_x = -5.0f;
            velocity_y = 7.5f;
            acceleration_y = 0.5f;
            fan_shot_c(75, 85.0, 120.0f);
        }
        return;
    case FighterDashShotC:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 0;
        decelerate(0.5, false);
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1)
                packet_melee(6.0f, -1);
            if (!frame_timer && frame_index == 3)
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 1) {
                velocity_x = 20.0f;
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 3) {
                dispatch_character_wave_handle(0);
                velocity_x = 0.0f;
            }
        }
        return;

    case YukariSkillTamatebako:
        ground_tamatebako(input_b, 3, 300);
        return;
    case YukariSkillTamatebako + SkillStrong:
        ground_tamatebako(input_c, 4, 600);
        return;
    case YukariSkillTamatebako + SkillAirborne:
        air_tamatebako(input_b, 300);
        return;
    case YukariSkillTamatebako + SkillAirborneStrong:
        air_tamatebako(input_c, 600);
        return;
    case YukariSkillItarutokoroSeizan:
        ground_itarutokoro_seizan(input_b);
        return;
    case YukariSkillItarutokoroSeizan + SkillStrong:
        ground_itarutokoro_seizan(input_c);
        return;
    case YukariSkillMiwakuNoEsa:
        ground_miwaku_no_esa(input_b, 200, 120.0);
        return;
    case YukariSkillMiwakuNoEsa + SkillStrong:
        ground_miwaku_no_esa(input_c, 400, 360.0);
        return;
    case YukariSkillZenjiYouchou:
        if (!sequence_index || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (!sequence_index && skill_levels[YukariLevelZenjiYouchou] >= 4)
            melee_invulnerable_time = 2;
        if (sequence_index >= 1 && sequence_index <= 3) {
            velocity_y -= acceleration_y;
            if (sequence_index == 1) {
                if (sequence_time % 12 == 0)
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                rotation_z = rotation_z - 40.0;
                if (velocity_y < 10.0f)
                    velocity_y = 10.0f;
                if (attack_state.collision_result) {
                    if (++count_0 >= 6) {
                        attack_state.collision_result = 0;
                        count_0 = 0;
                    }
                }
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                reset_transform();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(4);
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            center_x = 0.0f;
            center_y = 135.0f;
            if (skill_levels[YukariLevelZenjiYouchou] >= 4)
                melee_invulnerable_time = 5;
            float packet[3] = {0.0f, 0.0f, 1.0f};
            spawn_offset(YukariObjectZenjiYouchouB, 0, 135.0, packet, 3);
            velocity_y = 20.0f;
            acceleration_y = 0.75f;
            dispatch_character_wave_handle(12);
        }
        if (entry(2))
            reset_transform();
        return;
    case YukariSkillZenjiYouchou + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 1 || sequence_index == 2) {
            if (sequence_time % 12 == 0)
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            rotation_z = rotation_z - 40.0;
            if (attack_state.collision_result && sequence_index == 1 && ++count_0 >= 6) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        decelerate(0.75, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(YukariObjectZenjiYouchouB, 0, 135.0, packet, 3);
            center_x = 0.0f;
            center_y = 135.0f;
            velocity_x = 20.0f;
            dispatch_character_wave_handle(12);
        }
        if (entry(3))
            reset_transform();
        return;
    case YukariSkillZenjiYouchou + SkillAirborne:
        air_zenji_youchou_a(12.0f, 135.0f, 37825.0f, 225.0f, 65025.0f);
        return;
    case YukariSkillZenjiYouchou + SkillAirborneStrong:
        air_zenji_youchou_a(25.0f, 330.0f, 128500.0f, 420.0f, 190800.0f);
        return;
    case YukariSkillGensouManjiGasa:
        hold_gensou_manji_gasa(input_b, 0.0f);
        return;
    case YukariSkillGensouManjiGasa + SkillStrong:
        hold_gensou_manji_gasa(input_c, -45.0f);
        return;
    case OPEN_CAPTURE_GAP:
        open_shot_stockpile_gap(false, CAPTURE_GAP_OPENING, 13);
        return;
    case OPEN_RELEASE_GAP:
        open_shot_stockpile_gap(false, RELEASE_GAP, 14);
        return;
    case OPEN_AIR_CAPTURE_GAP:
        open_shot_stockpile_gap(true, CAPTURE_GAP_OPENING, 13);
        return;
    case OPEN_AIR_RELEASE_GAP:
        open_shot_stockpile_gap(true, RELEASE_GAP, 14);
        return;
    case CAST_PAIRED_ORB_B:
        cast_paired_orb(false);
        return;
    case CAST_PAIRED_ORB_C:
        cast_paired_orb(false);
        return;
    case CAST_AIR_PAIRED_ORB_B:
        cast_paired_orb(true);
        return;
    case CAST_AIR_PAIRED_ORB_C:
        cast_paired_orb(true);
        return;
    case YukariSkillGensouKyousouAna:
        ground_gensou_kyousou_ana();
        return;
    case YukariSkillGensouKyousouAna + SkillStrong:
        diving_gensou_kyousou_ana();
        return;
    case YukariSkillGensouKyousouAna + SkillAirborne:
        ground_gensou_kyousou_ana();
        return;
    case YukariSkillGensouKyousouAna + SkillAirborneStrong:
        diving_gensou_kyousou_ana();
        return;
    case YukariSkillNikutaiBunkaiKi:
        attack_state.skill_index = 7;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            velocity_x = 30.0f;
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1)
                opening_nikutai_bunkai_ki();
            if (!frame_timer && frame_index == 5) {
                packet_nikutai_bunkai_ki(5.0f);
                dispatch_character_wave_handle(5);
            }
        }
        if (sequence_index == 1) {
            if (!frame_index) {
                if (input_horizontal * facing > 0)
                    velocity_x = 6.0f;
                if (input_horizontal * facing < 0)
                    velocity_x = -6.0f;
                if (!input_horizontal)
                    velocity_x = 0.0f;
                if (sequence_time >= 15 && !button_held)
                    next_sequence_frame();
            }
            if (!frame_timer && !frame_index)
                packet_nikutai_bunkai_ki(6.0f);
            if (!frame_timer && frame_index == 1)
                launch_nikutai_bunkai_ki(9.0f);
        }
        if (sequence_index == 2)
            falling_nikutai_bunkai_ki();
        return;
    case YukariSkillNikutaiBunkaiKi + SkillStrong:
        attack_state.skill_index = 7;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1)
                opening_nikutai_bunkai_ki();
            if (!frame_timer && frame_index == 5) {
                packet_nikutai_bunkai_ki(5.0f);
                dispatch_character_wave_handle(5);
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer && !frame_index)
                packet_nikutai_bunkai_ki(6.0f);
            if (!frame_index) {
                if (frame_timer < 75) {
                    if (input_horizontal * facing > 0)
                        velocity_x = 6.0f;
                    if (input_horizontal * facing < 0)
                        velocity_x = -6.0f;
                    if (!input_horizontal)
                        velocity_x = 0.0f;
                    if (frame_timer >= 15 && !button_held)
                        frame_timer = 75;
                }
                if (frame_timer == 75)
                    launch_nikutai_bunkai_ki(10.0f);
            }
            if (frame_index == 1) {
                velocity_x = velocity_x + 0.5;
                if (velocity_x > 15.0f)
                    velocity_x = 15.0f;
                interval_clear();
            }
        }
        if (sequence_index == 2)
            falling_nikutai_bunkai_ki();
        return;

    case YukariSpellShijuuKekkai:
        simple_spell(YukariObjectShijuuKekkai, 2, -55, 122.0, 3, 5, 150, 145.0, 50);
        return;
    case YukariSpellRanYakumo:
        simple_spell(YukariObjectRanYakumo, 3, 0, 100.0, 3, 4, 75, 135.0, 51);
        return;
    case YukariSpellDimensionBoundary:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2)
                spell_flash(34, 152.0, 1);
            if (!frame_timer && frame_index == 4 && input_horizontal * facing < 0) {
                next_sequence_block();
                return;
            }
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 14.0f, 0.0f};
                spawn_owned_object_via_manager(YukariObjectDimensionBoundary, position_x, 0.0f,
                                               facing, 1, packet, 3);
                dispatch_character_wave_handle(56);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            float packet[3] = {0.0f, 14.0f, 0.0f};
            spawn_owned_object_via_manager(YukariObjectDimensionBoundary, position_x, 0.0f, -facing,
                                           1, packet, 3);
            dispatch_character_wave_handle(56);
        }
        return;
    case YukariSpellCharmingShijuuKekkai:
        simple_spell(YukariObjectCharmingShijuuKekkai, 2, -55, 122.0, 4, 5, 150, 145.0, 50);
        return;
    case YukariSpellChen:
        simple_spell(YukariObjectChen, 3, 0, 100.0, 1, 4, 75, 135.0, 51);
        return;
    case YukariSpellKyakkanKekkai:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2)
                spell_flash(34, 152.0, 3);
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 20.0f, 0.0f};
                spawn_owned_object_via_manager(YukariObjectKyakkanKekkai, 100 * facing + position_x,
                                               position_y + 115.0, 1, 1, packet, 3);
                packet[0] = 90.0f;
                spawn_owned_object_via_manager(YukariObjectKyakkanKekkai, 100 * facing + position_x,
                                               position_y + 115.0, 1, 1, packet, 3);
                packet[0] = -90.0f;
                spawn_owned_object_via_manager(YukariObjectKyakkanKekkai, 100 * facing + position_x,
                                               position_y + 115.0, 1, 1, packet, 3);
                packet[0] = 180.0f;
                spawn_owned_object_via_manager(YukariObjectKyakkanKekkai, 100 * facing + position_x,
                                               position_y + 115.0, 1, 1, packet, 3);
                dispatch_character_wave_handle(56);
            }
        }
        return;
    case YukariSpellHikouchuuNest:
        publish_texture_state(2, 2);
        if (sequence_index == 1 && sequence_time >= 40) {
            next_sequence_block();
            return;
        }
        shower_hikouchuu_nest();
        if (sequence_index == 2 && sequence_time >= 80) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            spell_flash(-114, 172.0, 3);
            count_0 = 1;
        }
        return;
    case YukariSpellHikouchuuNest + SpellAirborne:
        if (sequence_index <= 3)
            publish_texture_state(2, 2);
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 1 && sequence_time >= 40) {
            next_sequence_block();
            return;
        }
        shower_hikouchuu_nest();
        if (sequence_index == 2 && sequence_time >= 80) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            spell_flash(-114, 172.0, 3);
            count_0 = 1;
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 4)
            acceleration_y = 0.25f;
        return;
    case YukariSpellAddictiveBait:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (flag_0 == 1) {
            if (count_1 % 5 == 0) {
                if (count_2 < 4) {
                    dispatch_character_wave_handle(21);
                    float packet[3] = {0.0f, 0.0f, 0.0f};
                    if (!count_2)
                        spawn_owned_object_via_manager(
                            YukariObjectAddictiveBait, attack_state.opponent->position_x,
                            attack_state.opponent->position_y + 100.0, facing, 1, packet, 3);
                    else {
                        float x = (static_cast<unsigned>(selector_random_roll(640))) +
                                  attack_state.opponent->position_x;
                        if (x > 1200.0f)
                            x = 1200.0f;
                        else if (x < 80.0f)
                            x = 80.0f;
                        float y =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(480))) -
                            140.0;
                        if (y < -50.0f)
                            y = -50.0f;
                        else if (y > 680.0f)
                            y = 680.0f;
                        spawn_owned_object_via_manager(YukariObjectAddictiveBait, x, y, facing, 1,
                                                       packet, 3);
                    }
                }
                ++count_2;
            }
            ++count_1;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4)
                spell_flash(-8, 141.0, 2);
            if (!frame_timer && frame_index == 5)
                flag_0 = 1;
        }
        return;
    case YukariSpellAbandonedStation:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3)
                spell_flash(-43, 150.0, 5);
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(YukariObjectAbandonedStation,
                                               position_x - 150 * facing, 200.0f, facing, -2,
                                               packet, 3);
                dispatch_character_wave_handle(53);
            }
        }
        return;

    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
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
        if (frame_index > 1)
            decelerate(2.0, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            velocity_x = 5.0f;
            carry_dash_momentum = 0;
        }
        if (!frame_timer && frame_index == 4) {
            dispatch_character_wave_handle(0);
            carry_dash_momentum = 0;
        }
        return;
    case YukariDopplerEffectPattern:
        if (sequence_index >= 1 && sequence_index <= 3) {
            velocity_x = velocity_x * 0.98f;
            velocity_y -= acceleration_y;
            if (velocity_y < 0.0f && !flag_0) {
                velocity_y = 0.0f;
                flag_0 = 1;
            }
        }
        if (sequence_index == 3) {
            if (velocity_y < 0.0f)
                velocity_y = 0.0f;
            if (flag_0 == 1) {
                if (count_1 >= 390) {
                    next_sequence_block();
                    acceleration_y = 0.15f;
                    return;
                }
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    difficulty_story_doppler_effect(60, 2);
                    break;
                case DifficultyHard:
                    difficulty_story_doppler_effect(72, 2);
                    break;
                case DifficultyNormal:
                    difficulty_story_doppler_effect(72, 3);
                    break;
                case DifficultyEasy:
                    difficulty_story_doppler_effect(90, 0);
                    break;
                }
                ++count_1;
            }
        }
        if (sequence_index == 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (entry(1)) {
            velocity_x = static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) - 5.0;
            velocity_y = 10.0f;
            acceleration_y = 0.25f;
        }
        return;
    case YukariSplitEverythingPatternA:
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (entry(1))
            velocity_x = 30.0f;
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1)
                opening_story_split_everything();
            if (!frame_timer && frame_index == 5) {
                packet_story_split_everything(5.0f);
                dispatch_character_wave_handle(5);
            }
        }
        if (sequence_index == 1) {
            if (!frame_index) {
                if (!frame_timer) {
                    velocity_x = (attack_state.opponent->position_x - position_x) * facing / 60.0;
                    velocity_y = 0.0f;
                }
                if (frame_timer == 60)
                    velocity_x = 0.0f;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (sequence_time >= 60) {
                        next_sequence_frame();
                        velocity_x = 0.0f;
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time >= 70) {
                        next_sequence_frame();
                        velocity_x = 0.0f;
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time >= 70) {
                        next_sequence_frame();
                        velocity_x = 0.0f;
                    }
                    break;
                case DifficultyEasy:
                    if (sequence_time >= 90) {
                        next_sequence_frame();
                        velocity_x = 0.0f;
                    }
                    break;
                }
            }
            if (!frame_timer && !frame_index)
                packet_story_split_everything(6.0f);
            if (!frame_timer && frame_index == 1)
                launch_story_split_everything(9.0f);
        }
        if (sequence_index == 2) {
            if (!flag_4) {
                float packet[3];
                switch (g_battle_difficulty) {
                case DifficultyNormal:
                    burst_story_split_everything(packet, 13, -60.0, 60, 70, 5.0);
                    break;
                case DifficultyHard:
                    burst_story_split_everything(packet, 18, -50.0, 80, 80, 8.0);
                    break;
                case DifficultyLunatic:
                    burst_story_split_everything(packet, 23, -40.0, 100, 100, 10.0);
                    break;
                }
            }
            falling_nikutai_bunkai_ki();
        }
        return;
    case YukariSplitEverythingPatternB:
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1)
                opening_story_split_everything();
            if (!frame_timer && frame_index == 5) {
                packet_story_split_everything(5.0f);
                dispatch_character_wave_handle(5);
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer && !frame_index) {
                velocity_y = 0.0f;
                float choice = static_cast<unsigned>(selector_random_roll(3));
                if (choice == 0.0f)
                    position_y = 0.0f;
                if (choice == 1.0f)
                    position_y = 200.0f;
                if (choice == 2.0f)
                    position_y = 400.0f;
                packet_story_split_everything(6.0f);
            }
            if (!frame_index) {
                if (frame_timer < 10)
                    velocity_x = 7.0f;
                if (frame_timer == 10)
                    launch_story_split_everything(10.0f, 7.0f);
            }
            if (frame_index == 1)
                interval_clear();
        }
        if (sequence_index == 2)
            falling_nikutai_bunkai_ki();
        return;
    case CAST_STORY_AMBUSH:
        velocity_x = velocity_x * 0.98f;
        velocity_y = 0.98f * velocity_y;
        if (sequence_index == 1 && sequence_time >= 120) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryFall);
            story_ambush_recast_ticks = selector_random_roll(60) + 120;
            return;
        }
        if (entry(1)) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                story_ambush_ticks = 270;
                break;
            case DifficultyHard:
                story_ambush_ticks = 240;
                break;
            case DifficultyNormal:
                story_ambush_ticks = 210;
                break;
            case DifficultyEasy:
                story_ambush_ticks = 180;
                break;
            }
        }
        if (entry(3)) {
            double y = position_y;
            if (stage_surface_height_at_x(this) >= y) {
                zero_velocity_acceleration();
                set_action(FighterStoryIdle);
                story_ambush_recast_ticks = selector_random_roll(60) + 120;
            }
        }
        return;
    case YukariFrenziedFlyerPattern:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (flag_0 == 1) {
            if (count_1 % 5 == 0) {
                int limit;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    limit = 5;
                    break;
                case DifficultyHard:
                    limit = 4;
                    break;
                case DifficultyNormal:
                case DifficultyEasy:
                    limit = 3;
                    break;
                }
                // An invalid difficulty reads an uninitialized local (0x00588718).
                if (count_2 < static_cast<short>(limit)) {
                    dispatch_character_wave_handle(21);
                    float packet[3] = {0.0f, 0.0f, 0.0f};
                    if (!count_2)
                        spawn_owned_object_via_manager(
                            STORY_CROSSFIRE, attack_state.opponent->position_x,
                            attack_state.opponent->position_y + 100.0, facing, 1, packet, 3);
                    else {
                        float x = (static_cast<unsigned>(selector_random_roll(640))) +
                                  attack_state.opponent->position_x;
                        if (x > 1200.0f)
                            x = 1200.0f;
                        else if (x < 80.0f)
                            x = 80.0f;
                        float y =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(480))) -
                            140.0;
                        if (y < -50.0f)
                            y = -50.0f;
                        else if (y > 680.0f)
                            y = 680.0f;
                        spawn_owned_object_via_manager(STORY_CROSSFIRE, x, y, facing, 1, packet, 3);
                    }
                }
                ++count_2;
            }
            ++count_1;
        }
        if (!sequence_index && !frame_timer && frame_index == 5)
            flag_0 = 1;
        return;
    case CAST_STORY_EDGE_BARRAGE:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                story_edge_barrage_ticks = 150;
                break;
            case DifficultyHard:
                story_edge_barrage_ticks = 115;
                break;
            case DifficultyNormal:
                story_edge_barrage_ticks = 80;
                break;
            case DifficultyEasy:
                story_edge_barrage_ticks = 45;
                break;
            }
            story_edge_barrage_row = 0;
        }
        return;
    case STORY_FINALE:
        position_x = 640.0f;
        position_y = 200.0f;
        if (!flag_0) {
            if (!sequence_index)
                select_sequence(1);
            if (++count_1 == 60)
                finish_story_state();
            if (count_1 >= 60) {
                unsigned char alpha = color_alpha;
                if (alpha <= 250)
                    color_alpha = alpha + 5;
                else {
                    color_alpha = 255;
                    flag_0 = 1;
                    count_1 = 0;
                }
            }
        }
        if (flag_0 == 1)
            ++count_1;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 1 && !frame_index && !frame_timer && flag_0 == 1 && count_1 >= 60)
            next_sequence_block();
        return;
    case FighterStorySpellDeclare:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 4)
            finish_story_state();
        return;
    case YukariYakumoNestPattern:
        if (color_alpha >= 5) {
            color_alpha = color_alpha - 5;
            if (advance_frame_and_dispatch())
                set_action(FighterStoryIdle);
        } else {
            color_alpha = 0;
            position_x = 640.0f;
            position_y = 200.0f;
            facing = 1;
            set_action(STORY_FINALE);
        }
        return;
    case YukariStoryEventVolley:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4) {
                float packet[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(YukariStoryObjectEntrance, position_x, position_y,
                                               facing, -1, packet, 3);
                packet[1] = 0.5f;
                packet[2] = 4.0f;
                spawn_owned_object_via_manager(YukariStoryObjectEntrance, position_x, position_y,
                                               facing, -1, packet, 3);
                packet[2] = 4.0f;
                packet[1] = 0.25f;
                spawn_owned_object_via_manager(YukariStoryObjectEntrance, position_x, position_y,
                                               facing, -1, packet, 3);
                dispatch_character_wave_handle(1);
            }
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 0.0f, 5.0f};
                spawn_owned_object_via_manager(YukariStoryObjectEntrance, position_x, position_y,
                                               facing, 1, packet, 3);
                dispatch_character_wave_handle(5);
            }
        }
        return;
    case FighterStoryEntranceLeap:
        if (!sequence_index) {
            velocity_y = velocity_y - 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                dispatch_indexed_event_member(SystemSoundLand);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        velocity_x = 2.5f;
        if (sequence_index == 1 && position_x >= 480.0f) {
            position_x = 480.0f;
            zero_velocity_acceleration();
            set_action(FighterStand);
        } else if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        velocity_x = 2.5f;
        if (sequence_index == 1 && position_x <= 800.0f) {
            position_x = 800.0f;
            zero_velocity_acceleration();
            set_action(FighterStoryIdle);
        } else if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;

    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}
