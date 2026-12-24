#include "battle/effects/EffectIds.hpp"
#include "audio/SystemSounds.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/Mt19937.hpp"
#include "engine/SqrtFloat.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/reimu/ReimuActions.hpp"

using namespace th105;

__forceinline void Reimu::emit_fighter_effect_byte_direction(int code, float x, float y,
                                                             unsigned char direction, int trailing)
{
    emit_effect(code, x, y, direction, trailing);
}

// 0x00478FA0: per-frame behaviour of Reimu's current action.
void Reimu::update_action()
{
    default_center_x = 0;
    default_center_y = 85;
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        // Each call can change owner state. Preserve the three later action
        // reads and the unsigned direction argument independently of signed X.
        if (current_action > FighterHitReactionLast &&
            current_action < FighterCrouchingGuardFirst) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           (static_cast<signed char>(direction) * 57) + position_x,
                                           position_y + 94.0, direction, 1, 0, 0);
        }
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           (static_cast<signed char>(direction) * 57) + position_x,
                                           position_y + 60.0, direction, 1, 0, 0);
        }
        if (current_action == FighterAirGuard) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           (static_cast<signed char>(direction) * 57) + position_x,
                                           position_y + 100.0, direction, 1, 0, 0);
        }
    }
    if (orb_charge_ticks > 0) {
        if (attack_state.health <= 0 || attack_state.opponent->attack_state.health <= 0)
            orb_charge_ticks = 0;
        if (orb_charge_locked == 0 &&
            (attack_state.collision_result == th105::CollisionHitConfirm ||
             attack_state.collision_result == th105::CollisionHitBelowReactionThreshold)) {
            ++orb_charges;
            orb_charge_locked = 1;
        }
        if (orb_charges >= 7 && current_action <= FighterLand) {
            set_action(RELEASE_SEVEN_ORB_SPELL);
            return;
        }
        // Clearing the timer above does not bypass this decrement or the
        // action-669 test: the cleared timer can finish this phase at -1.
        --orb_charge_ticks;
    }
    if (attack_state.hit_stop != 0 || attack_state.opponent->time_stop != 0)
        return;

    int frame_threshold;
    int landing_sequence;
    unsigned char reimu_directional_result;
    const int selected_action = current_action;
    switch (selected_action) {
    case FighterStand: {
        resolve_stage_surface_landing_transition();
        if (!velocity_x)
            carry_dash_momentum = 0;
        if (!carry_dash_momentum) {
            zero_velocity_acceleration();
        } else {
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
        break;
    }
    case FighterCrouchDown: {
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) {
            zero_velocity_acceleration();
        } else {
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
        const unsigned char completed = advance_animation();
        if (completed && frame_index == 0)
            set_action(FighterCrouch);
        return;
    }
    case FighterCrouch: {
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) {
            zero_velocity_acceleration();
        } else {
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
        break;
    }
    case FighterStandUp: {
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) {
            zero_velocity_acceleration();
        } else {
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
        const unsigned char completed = advance_animation();
        if (completed && frame_index == 0)
            set_action(FighterStand);
        return;
    }
    case FighterWalkForward:
        resolve_stage_surface_landing_transition();
        velocity_x = 4.5f;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.5f;
        break;
    case FighterNeutralJump:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && !carry_dash_momentum)
            zero_velocity_acceleration();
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
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.55f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterForwardJump:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && !carry_dash_momentum)
            zero_velocity_acceleration();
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
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 4.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.55f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterBackwardJump:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && !carry_dash_momentum)
            zero_velocity_acceleration();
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
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -4.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.55f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterFall:
        if (!acceleration_y)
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
            if (input_vertical == 0)
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;

    // Tumble and wall-bounce reactions save the truncated incoming
    // velocities, scaled by 100 in the fighter's two work shorts.
    case FighterAirHitLaunched: {
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1, 0,
                                           0);
        }
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        velocity_y -= acceleration_y;
        if (velocity_y > 0.0f)
            velocity_y -= acceleration_y;

        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            shake_camera(2.0f);
            play_shared_sound(SystemSoundImpact);
            return;
        }
        if (recoil_0 > 0)
            --recoil_0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x += 1.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (contact_was_nonprojectile)
                outgoing_push_x = recoil_0 * -2.0;
        }
        advance_animation();
        return;
    }

    case FighterAirHitHeavyFall: {
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        velocity_y -= acceleration_y;

        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            shake_camera(2.0f);
            play_shared_sound(SystemSoundImpact);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x += 1.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (contact_was_nonprojectile)
                outgoing_push_x = velocity_x;
        }
        advance_animation();
        return;
    }

    case FighterAirHitBlownBack: {
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            shake_camera(5.0f);
            play_shared_sound(SystemSoundImpact);
            return;
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1,
                                               0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        --momentum_x_0;
        if (momentum_x_0 < 0)
            momentum_x_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x += 2.5;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (contact_was_nonprojectile)
                outgoing_push_x = momentum_x_0 * -2.0;
        }
        return;
    }

    case FighterAirHitLaunchedWallBounce: {
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1, 0,
                                           0);
        }
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(FighterWallSlam);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(FighterWallBounce);
            return;
        }
        velocity_y -= acceleration_y;

        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            shake_camera(2.0f);
            play_shared_sound(SystemSoundImpact);
            return;
        }
        advance_animation();
        return;
    }

    case FighterAirHitBlownBackWallBounce: {
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            shake_camera(5.0f);
            play_shared_sound(SystemSoundImpact);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(FighterWallSlam);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(FighterWallBounce);
            return;
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1,
                                               0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        return;
    }

    case FighterWallSlam: {
        if (sequence_index > 0)
            rotation_z -= 30.0;
        velocity_y -= acceleration_y;

        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            play_shared_sound(SystemSoundImpact);
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            rotation_z = 0.0f;
            shake_camera(4.0f);
            reset_transform();
            return;
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            facing = -facing;
            velocity_x = -3.0f;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1,
                                               0, 0);
            }
        }
        return;
    }

    case FighterAirHitSpinning: {
        rotation_z -= 30.0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            play_shared_sound(SystemSoundImpact);
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            rotation_z = 0.0f;
            shake_camera(2.0f);
            reset_transform();
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1, 0,
                                           0);
        }
        advance_animation();
        return;
    }

    case FighterWallBounce: {
        velocity_y -= acceleration_y;

        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            play_shared_sound(SystemSoundImpact);
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            shake_camera(2.0f);
            return;
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            facing = -facing;
            velocity_x = -5.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1,
                                               0, 0);
            }
        }
        return;
    }

    case FighterAirHitBlownBackGroundBounce:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundBounce);
            shake_camera(5.0f);
            play_shared_sound(SystemSoundImpact);
            return;
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1,
                                               0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        --momentum_x_0;
        if (momentum_x_0 < 0)
            momentum_x_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x += 2.5;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (contact_was_nonprojectile)
                outgoing_push_x = momentum_x_0 * -2.0;
        }
        return;
    case FighterGroundBounce:
        if (sequence_index > 0) {
            rotation_z -= 40.0;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
                momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                rotation_z = 0.0f;
                shake_camera(2.0f);
                reset_transform();
                play_shared_sound(SystemSoundImpact);
                return;
            }
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = momentum_x_0 * 0.0025f;
            velocity_y = static_cast<float>(-momentum_y_1) * 0.0025f;
            acceleration_y = 0.25f;
            default_center_x = 0;
            default_center_y = 85;
            center_x = default_center_x;
            center_y = default_center_y;
        }
        return;
    case FighterAirGuardCrush:
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y, facing, 1, 0,
                                           0);
        }
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        velocity_y -= acceleration_y;
        if (velocity_y > 0.0f)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
            momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            shake_camera(2.0f);
            play_shared_sound(SystemSoundImpact);
            return;
        }
        if (recoil_0 > 0)
            --recoil_0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x += 1.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (contact_was_nonprojectile)
                outgoing_push_x = recoil_0 * -2.0;
        }
        advance_animation();
        return;
    case FighterGetUpForward:
        landing_sequence = 2;
        if ((sequence_index == 0 && frame_index <= 2) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(landing_sequence);
            return;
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
        if (sequence_index == 2 && frame_index == 4 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_y = 4.5f;
            velocity_x = 12.5f;
            acceleration_y = 0.35f;
        }
        return;
    case FighterGetUpBack:
        landing_sequence = 2;
        if ((sequence_index == 0 && frame_index <= 2) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(landing_sequence);
            return;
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
        if (sequence_index == 2 && frame_index == 4 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_y = 4.5f;
            velocity_x = -12.5f;
            acceleration_y = 0.35f;
        }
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
        if (sequence_index == 2 && frame_index == 2 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (velocity_x > 8.0f) {
            velocity_x -= 0.5;
            if (velocity_x < 8.0f)
                velocity_x = 8.0f;
        }
        advance_animation();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                const double x_base = position_x + 50.0;
                emit_effect(CommonEffectDashLineAlternate,
                            x_base - static_cast<float>(mt19937_next_u32() % 100),
                            (mt19937_next_u32() % 200) + position_y, facing, 1);
            }
            if (input_vertical < 0) {
                if (static_cast<int>(facing * input_horizontal) > 0) {
                    set_action(FighterDashHighJumpForward);
                    return;
                }
                set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if (((facing * input_horizontal) <= 0 && count_0 > 5) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 15.5f;
            const float effect_y = position_y + 80.0;
            const float effect_x = facing * 80 + position_x;
            emit_effect(CommonEffectDashRing, effect_x, effect_y, facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    case FighterGroundDashBack:
        landing_sequence = 3;
        if (sequence_index == 0 || sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= 0.5;
        if (sequence_index == 3) {
            velocity_x += 3.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                        x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, -facing, 1);
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < landing_sequence) {
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            position_y = stage_surface_height_at_x(this);
            select_sequence(landing_sequence);
            return;
        } else {
            if (advance_animation()) {
                set_action(FighterStand);
                velocity_x = 0.0f;
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                velocity_x = -14.0f;
                velocity_y = 4.0f;
                const float effect_y = position_y + 80.0;
                emit_fighter_effect_byte_direction(CommonEffectDashRing, position_x, effect_y,
                                                   -facing, 1);
                emit_fighter_effect_byte_direction(CommonEffectDashBurst, position_x,
                                                   position_y + 80.0, -facing, 1);
                play_shared_sound(SystemSoundDash);
            }
            return;
        }
    case FighterAirDashForward:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                        x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, facing, 1);
        }
        advance_animation();
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            work_short_0 = 0;
            velocity_x = 10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = position_y + 110.0;
            const float effect_x = facing * 80 + position_x;
            emit_fighter_effect_byte_direction(CommonEffectDashRing, effect_x, effect_y, facing, 1);
            emit_fighter_effect_byte_direction(CommonEffectDashBurst, position_x,
                                               position_y + 110.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterAirDashBack:
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = position_y + 120.0;
            emit_fighter_effect_byte_direction(CommonEffectDashRing, position_x, effect_y, -facing,
                                               1);
            emit_fighter_effect_byte_direction(CommonEffectDashBurst, position_x,
                                               position_y + 120.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                        x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, -facing, 1);
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.75;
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
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLine, x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, facing, 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 20.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterHighJumpForward:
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
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterHighJumpBack:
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
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterDashHighJump:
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
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLine, x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, facing, 1);
        }
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 3.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterDashHighJumpForward:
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

        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 9.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterFlight: {
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
            if (sequence_index == 1)
                play_shared_sound(SystemSoundDash);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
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
            turn_2 = heading_1 - (static_cast<int>(angle_1));
            if (turn_2 > 180)
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 += 3.0;
                else
                    angle_1 = angle_1 + 1.0;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 -= 3.0;
                else
                    angle_1 = angle_1 - 1.0;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            speed_0 += 0.3f;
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
                    (lookup_orientation_sine_quantized_abs(angle_1) * 100.0 + position_y) + 100.0,
                    facing, 1);
            }
            if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                    reset_transform();
                    if (sequence_index == 1 || sequence_index == 2) {
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(6);
                            } else {
                                select_sequence(5);
                            }
                        } else {
                            if (position_x < attack_state.opponent->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(6);
                            } else {
                                select_sequence(5);
                            }
                        }
                    }
                    if (sequence_index == 3 || sequence_index == 4) {
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(5);
                            } else {
                                select_sequence(6);
                            }
                        } else {
                            if (position_x < attack_state.opponent->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(5);
                            } else {
                                select_sequence(6);
                            }
                        }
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
            velocity_x -= 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x += 0.75;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterBorderEscapeJump:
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
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLine, x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, facing, 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 20.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterBorderEscapeJumpForward:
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
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLine, x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, facing, 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterBorderEscapeJumpBack:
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
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLine, x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, facing, 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                const double x_base = position_x + 50.0;
                emit_effect(CommonEffectDashLineAlternate,
                            x_base - static_cast<float>(mt19937_next_u32() % 100),
                            (mt19937_next_u32() % 200) + position_y, facing, 1);
            }
            ++count_0;
            const int directed_input = facing * input_horizontal;
            if ((directed_input <= 0 && count_0 > 12) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 7.5f;
            ++count_0;
            const float effect_y = position_y + 80.0;
            const float effect_x = facing * 80 + position_x;
            emit_effect(CommonEffectDashRing, effect_x, effect_y, facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    case FighterGroundBorderEscapeBack:
        landing_sequence = 3;
        if (sequence_index == 0 || sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= 0.5;
        if (sequence_index == 3) {
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                        x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, -facing, 1);
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < landing_sequence) {
            velocity_y = 0.0f;
            position_y = stage_surface_height_at_x(this);
            select_sequence(landing_sequence);
            return;
        }
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            flag_0 == 0) {
            flag_0 = 1;
            velocity_x = -14.0f;
            velocity_y = 4.0f;
            const float effect_y = position_y + 80.0;
            emit_fighter_effect_byte_direction(CommonEffectDashRing, position_x, effect_y, -facing,
                                               1);
            emit_fighter_effect_byte_direction(CommonEffectDashBurst, position_x, position_y + 80.0,
                                               -facing, 1);
            play_shared_sound(SystemSoundDash);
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
        if (sequence_index == 2 && sequence_time % 5 == 0) {
            const double x_base = position_x + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                        x_base - static_cast<float>(mt19937_next_u32() % 100),
                        (mt19937_next_u32() % 200) + position_y, -facing, 1);
        }
        if (advance_animation())
            set_action(FighterFall);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = position_y + 120.0;
            const float effect_x = position_x;
            emit_fighter_effect_byte_direction(CommonEffectDashRing, effect_x, effect_y, -facing,
                                               1);
            emit_fighter_effect_byte_direction(CommonEffectDashBurst, position_x,
                                               position_y + 120.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    case FighterAirBorderEscapeForward:
        velocity_y -= acceleration_y;
        if (!static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index == 2 && sequence_time % 5 == 0) {
                const double x_base = position_x + 50.0;
                emit_effect(CommonEffectDashLineAlternate,
                            x_base - static_cast<float>(mt19937_next_u32() % 100),
                            (mt19937_next_u32() % 200) + position_y, facing, 1);
            }
            if (advance_animation())
                set_action(FighterFall);
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                work_short_0 = 0;
                velocity_x = 10.0f;
                velocity_y = 4.0f;
                acceleration_y = 0.45f;
                const float effect_y = position_y + 110.0;
                const float effect_x = facing * 80 + position_x;
                emit_fighter_effect_byte_direction(CommonEffectDashRing, effect_x, effect_y, facing,
                                                   1);
                emit_fighter_effect_byte_direction(CommonEffectDashBurst, position_x,
                                                   position_y + 110.0, facing, 1);
                play_shared_sound(SystemSoundDash);
            }
            if (sequence_time != 0 || frame_timer != 0 || frame_index != 0)
                return;
            if (sequence_index == 3)
                face_opponent_and_flip_horizontal_velocity();
            return;
        }
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(FighterLand);
        return;
    case FighterAttackA: {
        resolve_stage_surface_landing_transition();
        reimu_directional_result = try_directional_high_jump(0);
        if (reimu_directional_result)
            return;
        if (carry_dash_momentum != reimu_directional_result) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            if (frame_timer == 0 && frame_index == 3) {
                play_shared_sound(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
            return;
        }
    }
    reimu_attack_a_event_gate:
        if (frame_timer == 0 && frame_index == 3) {
            play_shared_sound(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;

    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum != 0) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (frame_index > 4) {
            velocity_x -= 1.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 4) {
            play_shared_sound(SystemSoundSwingLight);
            velocity_x = 5.0f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index < 4 && input_a == 0)
            button_held = 0;
        if (velocity_x > 0.0f)
            velocity_x -= 1.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3) {
                if (button_held == 1) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, (facing * 40) + position_x,
                                position_y + 70.0, facing, 1);
                    return;
                }
                velocity_x = 20.0f;
            }
            if (frame_timer == 0 && frame_index == 4) {
                play_shared_sound(SystemSoundSwingMedium);
                const float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(ReimuObjectMelee, (facing * 130) + position_x,
                                               position_y + 80.0, facing, 1, params, 3);
            }
        }
        if (sequence_index == 1 && frame_timer == 0) {
            if (frame_index == 1)
                velocity_x = 20.0f;
            if (frame_timer == 0 && frame_index == 1) {
                play_shared_sound(SystemSoundSwingMedium);
                const float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(ReimuObjectMelee, (facing * 130) + position_x,
                                               position_y + 80.0, facing, 1, params, 3);
            }
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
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
        if (frame_timer == 0 && frame_index < 12)
            attack_state.collision_result = 0;
        if (frame_timer == 0 && frame_index == 3)
            play_shared_sound(SystemSoundSwingLight);
        if (frame_timer == 0 && frame_index == 5)
            play_shared_sound(SystemSoundSwingLight);
        if (frame_timer == 0 && frame_index == 7)
            play_shared_sound(SystemSoundSwingLight);
        if (frame_timer == 0 && frame_index == 9)
            play_shared_sound(SystemSoundSwingLight);
        return;
    case FighterAttack3A:
        if (sequence_index == 0 || sequence_index == 2 || sequence_index == 5 ||
            sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (input_a == 0)
            button_held = 0;
        if (sequence_index == 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
            }
        }
        if (sequence_index == 2) {
            velocity_x -= 1.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                play_shared_sound(SystemSoundSwingHeavy);
            }
        }
        if (sequence_index == 5 && sequence_time >= 12) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 6) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (velocity_x > 14.0f)
            velocity_x -= 0.5;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            if (button_held == 1) {
                select_sequence(3);
                emit_effect(CommonEffectShockwave, position_x + 0.0, position_y + 50.0, facing, 1);
                return;
            }
            carry_dash_momentum = 0;
            play_shared_sound(SystemSoundSwingMedium);
            velocity_x = 10.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.75f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            set_action(FighterStand);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            velocity_x = 18.0f;
            velocity_y = 5.0f;
            acceleration_y = 1.0f;
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index > 4 && velocity_x > 0.0f)
            velocity_x -= 1.0;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 3)
            velocity_x = 10.0f;
        if (frame_timer == 0 && frame_index == 4)
            play_shared_sound(SystemSoundSwingLight);
        return;
    case FighterAirAttackA:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (advance_animation())
            set_action(FighterFall);
        if (sequence_index == 0 && frame_index == 1 && frame_timer == 0) {
            play_shared_sound(SystemSoundSwingLight);
            const float params[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(ReimuObjectMelee, (facing * 150) + position_x,
                                           position_y + 65.0, facing, 1, params, 3);
        }

        return;
    case FighterAirAttack6A:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (frame_index > 2) {
            velocity_x -= 0.5;
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (frame_timer == 0 && frame_index == 2) {
            play_shared_sound(SystemSoundSwingHeavy);
            velocity_x = 15.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.35f;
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

        {
            if (frame_timer == 0 && frame_index == 4) {
                play_shared_sound(SystemSoundSwingHeavy);
                const float params[3] = {0.0f, 0.0f, 5.0f};
                spawn_owned_object_via_manager(ReimuObjectMelee, position_x, position_y, facing, 1,
                                               params, 3);
            }
            if (sequence_index == 1 && sequence_time > 10)
                next_sequence_block();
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

        if (frame_timer == 0 && frame_index == 2) {
            play_shared_sound(SystemSoundSwingHeavy);
            velocity_x = 5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.9f;
        }
        return;
    case FighterAirDiveAttack:
        if (attack_state.collision_result != 0) {
            ++count_0;
            if (count_0 > 5) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (sequence_index == 1) {
            velocity_y -= acceleration_y * 0.5;
            rotation_z += 40.0;
            if (sequence_time % 15 == 0)
                play_shared_sound(SystemSoundSwingLight);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                rotation_z = 0.0f;
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterAttackAA: {
        resolve_stage_surface_landing_transition();
        reimu_directional_result = try_directional_high_jump(0);
        if (reimu_directional_result)
            return;
        if (carry_dash_momentum == reimu_directional_result)
            goto reimu_attack_aa_advance;
        velocity_x -= 0.5;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
    reimu_attack_aa_advance:
        if (advance_animation())
            set_action(FighterStand);

        goto reimu_attack_a_event_gate;
    }
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 1) {
            velocity_x -= 2.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 2) {
            play_shared_sound(SystemSoundSwingMedium);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (velocity_x > 0.0f)
            velocity_x -= 0.75;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3)
                velocity_x = 17.5f;
            if (frame_timer == 0 && frame_index == 5)
                play_shared_sound(SystemSoundSwingMedium);
        }
        return;

    case FighterShotB: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && input_b == 0)
            button_held = 0;
        if (timer_0 > 0) {
            ++timer_0;
            if (button_held == 0) {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 114;
                    const double y_offset = 96.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    charge_card_gauge(10);
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    play_character_sound(0);
                    ++count_1;
                }
            } else {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 114;
                    const double y_offset = 96.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    charge_card_gauge(10);
                    {
                        int count = 0;
                        do {
                            params[SpawnParamHeading] =
                                AnimationObjectBase::selector_random_range(0, 30) + tilt_2 - 15;
                            params[SpawnParamSpeed] =
                                15 - AnimationObjectBase::selector_random_range(0, 5);
                            spawn_owned_object_via_manager(
                                ReimuObjectShotB, (facing * x_offset) + position_x,
                                position_y + y_offset, facing, 1, params, 3);
                        } while (++count < 2);
                    }
                    play_character_sound(0);
                    ++count_1;
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            button_held == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                        facing, 1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = -30;
            const short upper = 30;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = -30;
            const short upper = 30;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (20)) {
            next_sequence_block();
        }
        return;
    }
    case FighterShot6B: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && input_b == 0)
            button_held = 0;
        if (timer_0 > 0) {
            ++timer_0;
            if (button_held == 0) {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    charge_card_gauge(10);
                    const int x_offset = 90;
                    const double y_offset = 158.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    play_character_sound(0);
                    ++count_1;
                }
            } else {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    charge_card_gauge(10);
                    const int x_offset = 90;
                    const double y_offset = 158.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    {
                        int count = 0;
                        do {
                            params[SpawnParamHeading] =
                                AnimationObjectBase::selector_random_range(0, 30) + tilt_2 - 15;
                            params[SpawnParamSpeed] =
                                15 - AnimationObjectBase::selector_random_range(0, 5);
                            spawn_owned_object_via_manager(
                                ReimuObjectShotB, (facing * x_offset) + position_x,
                                position_y + y_offset, facing, 1, params, 3);
                        } while (++count < 2);
                    }
                    play_character_sound(0);
                    ++count_1;
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            button_held == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                        facing, 1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = -60;
            const short upper = -40;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = -60;
            const short upper = -40;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (20)) {
            next_sequence_block();
        }
        return;
    }
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (count_0 > 0) {
            ++count_0;
            if (flag_4 != 0 && count_0 % 3 == 1 && count_1 < 5)
                ++count_1;
        }
        if (sequence_index == 2 && sequence_time > 10) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterCrouch);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShot2B, (facing * 94) + position_x,
                                           position_y, facing, 1, params, 3);
            params[SpawnParamVariant] = 1.0f;
            spawn_owned_object_via_manager(ReimuObjectShot2B, (facing * 94) + position_x,
                                           position_y, facing, 1, params, 3);
            play_character_sound(1);
            consume_spirit(200, 45);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterCrouch);
        return;
    case FighterAirShotB: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
                sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                timer_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            button_held = 0;
        if (timer_0 > 0) {
            ++timer_0;
            if (button_held == 0) {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 83;
                    const double y_offset = 117.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    play_character_sound(0);
                    ++count_1;
                }
            } else {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 83;
                    const double y_offset = 117.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    {
                        int count = 0;
                        do {
                            params[SpawnParamHeading] =
                                AnimationObjectBase::selector_random_range(0, 30) + tilt_2 - 15;
                            params[SpawnParamSpeed] =
                                15 - AnimationObjectBase::selector_random_range(0, 5);
                            spawn_owned_object_via_manager(
                                ReimuObjectShotB, (facing * x_offset) + position_x,
                                position_y + y_offset, facing, 1, params, 3);
                        } while (++count < 2);
                    }
                    play_character_sound(0);
                    ++count_1;
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            button_held == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                        facing, 1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = -30;
            const short upper = 30;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterFall);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = -30;
            const short upper = 30;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (28)) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        return;
    }
    case FighterAirShot2B: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
                sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                timer_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            button_held = 0;
        if (timer_0 > 0) {
            ++timer_0;
            if (button_held == 0) {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 67;
                    const double y_offset = 75.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    play_character_sound(0);
                    ++count_1;
                }
            } else {
                if (timer_0 % 3 == 1 && count_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (count_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 67;
                    const double y_offset = 75.0;
                    float params[3] = {(count_1 - 2) * 5 + tilt_2, 15.0f, 0.0f};
                    {
                        int count = 0;
                        do {
                            params[SpawnParamHeading] =
                                AnimationObjectBase::selector_random_range(0, 30) + tilt_2 - 15;
                            params[SpawnParamSpeed] =
                                15 - AnimationObjectBase::selector_random_range(0, 5);
                            spawn_owned_object_via_manager(
                                ReimuObjectShotB, (facing * x_offset) + position_x,
                                position_y + y_offset, facing, 1, params, 3);
                        } while (++count < 2);
                    }
                    play_character_sound(0);
                    ++count_1;
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            button_held == 1) {
            emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                        facing, 1);
            select_sequence(4);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = 40;
            const short upper = 60;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterFall);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            const short lower = 40;
            const short upper = 60;
            if (tilt_2 < lower)
                tilt_2 = lower;
            if (tilt_2 > upper)
                tilt_2 = upper;
            timer_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (28)) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        return;
    }
    case FighterDashShotB:
        if (sequence_index == 1 || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                acceleration_y = 0.0f;
                velocity_y = 0.0f;
                next_sequence_block();
                play_shared_sound(SystemSoundSwingHeavy);
            }
        }
        if (sequence_index == 1 && sequence_time > 10)
            next_sequence_block();
        if (sequence_index == 2) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            velocity_y = 3.5f;
            acceleration_y = 0.75f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            play_shared_sound(SystemSoundSwingMedium);
        return;

        // Middle shot/movement source, included directly in the staged root method.
    case FighterShotC: {
        resolve_stage_surface_landing_transition();
        if (input_c == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index != 0)
            goto reimu_shot_c_after_frame_gates;
        if (frame_timer == 0 && frame_index == 6 && button_held != 0) {
            int direction = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectShockwave,
                        (static_cast<signed char>(direction) * 67) + position_x, position_y + 57.0,
                        direction, 1);
            next_sequence_block();
            return;
        }
        if (frame_timer == 0 && frame_index == 8) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            play_character_sound(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float params[4] = {tilt_2, 10.0f, 1.0f, 0.0f};
            charge_card_gauge(50);
            spawn_owned_object_via_manager(ReimuObjectShotC, (facing * 48) + position_x,
                                           position_y + 100.0, facing, 1, params, 4);
        }
    reimu_shot_c_after_frame_gates:
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            play_character_sound(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float params[4] = {tilt_2, 10.0f, 1.0f, 1.0f};
            charge_card_gauge(50);
            spawn_owned_object_via_manager(ReimuObjectShotC, (facing * 48) + position_x,
                                           position_y + 100.0, facing, 1, params, 4);
        }
        return;
    }
    case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if (input_c == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0 && frame_index == 5 && frame_timer == 0) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(3);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShot2C, position_x, position_y, facing, -1,
                                           params, 3);
            params[SpawnParamVariant] = 1.0f;
            spawn_owned_object_via_manager(ReimuObjectShot2C, position_x, position_y, facing, -1,
                                           params, 3);
        }
        if (sequence_index == 1 && sequence_time > 20)
            next_sequence_block();
        return;
    case FighterAirShotC: {
        frame_threshold = 4;
        landing_sequence = 3;
        if (sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 0 && frame_index >= 8) ||
            (sequence_index == 2 && frame_index >= frame_threshold)) {
            acceleration_y = 0.6f;
            velocity_y -= 0.6f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(landing_sequence);
                return;
            }
        }
        if (input_c == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            goto reimu_air_shot_c_fall_exit;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
        reimu_air_shot_c_fall_exit:
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == frame_threshold && button_held != 0) {
                int direction = static_cast<unsigned char>(facing);
                emit_effect(CommonEffectShockwave,
                            (static_cast<signed char>(direction) * 62) + position_x,
                            position_y + 108.0, direction, 1);
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == 5) {
                charge_card_gauge(50);
                const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
                const short angle =
                    atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
                tilt_2 = -angle;
                if (tilt_2 < -10)
                    tilt_2 = -10;
                if (tilt_2 > 10)
                    tilt_2 = 10;
                play_character_sound(2);
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                const float params[4] = {tilt_2, 10.0f, 1.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectShotC, (facing * 62) + position_x,
                                               position_y + 108.0, facing, 1, params,
                                               frame_threshold);
            }
        }
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            charge_card_gauge(50);
            const float delta_x = (attack_state.opponent->position_x - position_x) * facing;
            const short angle =
                atan2_degrees(attack_state.opponent->position_y - position_y, delta_x);
            tilt_2 = -angle;
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            play_character_sound(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float params[4] = {tilt_2, 10.0f, 1.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShotC, (facing * 62) + position_x,
                                           position_y + 108.0, facing, 1, params, frame_threshold);
        }
        return;
    }
    case FighterAirShot2C: {
        frame_threshold = 4;
        landing_sequence = 3;
        if (sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index >= frame_threshold)
            goto reimu_air_shot_2c_gravity_frame_threshold;
        if (sequence_index == 2 && frame_index >= 1)
            goto reimu_air_shot_2c_gravity;
    reimu_air_shot_2c_common:
        if (input_c == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            goto reimu_shot_fall_exit;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            goto reimu_shot_fall_exit;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 3 && button_held != 0) {
                int direction = static_cast<unsigned char>(facing);
                emit_effect(CommonEffectShockwave,
                            (static_cast<signed char>(direction) * 14) + position_x,
                            position_y + 197.0, direction, 1);
                next_sequence_block();
                return;
            }
            goto reimu_air_shot_2c_frame_threshold_check;
        }
        goto reimu_air_shot_2c_after_frame_threshold;
    reimu_air_shot_2c_frame_threshold_check:
        if (frame_timer == 0 && frame_index == frame_threshold) {
            velocity_x = -5.0f;
            velocity_y = 6.5f;
            acceleration_y = 0.6f;
            aim_2 = 45.0f;
            play_character_sound(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const float params[4] = {aim_2, 10.0f, 1.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShotC, (facing * 55) + position_x,
                                           position_y + 80.0, facing, 1, params, frame_threshold);
        }
    reimu_air_shot_2c_after_frame_threshold:
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            velocity_x = -5.0f;
            velocity_y = 6.5f;
            acceleration_y = 0.6f;
            aim_2 = 45.0f;
            play_character_sound(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const float params[4] = {aim_2, 10.0f, 1.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShotC, (facing * 55) + position_x,
                                           position_y + 80.0, facing, 1, params, frame_threshold);
        }
        return;
    reimu_air_shot_2c_gravity_frame_threshold:
    reimu_air_shot_2c_gravity:
        acceleration_y = 0.6f;
        velocity_y -= 0.6f;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        goto reimu_air_shot_2c_common;
    }
    case FighterDashShotC:
        if ((sequence_index == 0 && frame_index <= 2) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(2);
        }
        if (sequence_index == 2) {
            velocity_x -= 2.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_y = 10.0f;
            acceleration_y = 0.85f;
            play_shared_sound(SystemSoundSwingHeavy);
        }
        return;

        // Twelve physical500-family bodies and their shared charge/landing exits.
    case ReimuSkillHakureiAmulet: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && input_b == 0)
            button_held = 0;
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (state_3 == 0) {
                    float params[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
                if (state_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillHakureiAmulet + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && input_c == 0)
            button_held = 0;
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (state_3 == 0) {
                    float params[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
                if (state_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillHakureiAmulet + SkillAirborne: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && input_b == 0)
            button_held = 0;
        if (sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (state_3 == 0) {
                    float params[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
                if (state_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillHakureiAmulet + SkillAirborneStrong: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && input_c == 0)
            button_held = 0;
        if (sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (state_3 == 0) {
                    float params[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
                if (state_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float params[3] = {angle, 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                                                       (facing * x_offset) + position_x,
                                                       position_y + y_offset, facing, 1, params, 3);
                    }
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillYoukaiBuster: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index <= 1 && input_b == 0)
            button_held = 0;
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (state_3 == 0) {
                    float params[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 23.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 29.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 26.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillYoukaiBuster + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index <= 1 && input_c == 0)
            button_held = 0;
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (state_3 == 0) {
                    float params[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 23.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 29.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 26.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillYoukaiBuster + SkillAirborne: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index <= 1 && input_b == 0)
            button_held = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (state_3 == 0) {
                    float params[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 23.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 29.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 26.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillYoukaiBuster + SkillAirborneStrong: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index <= 1 && input_c == 0)
            button_held = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (state_3 == 0) {
                    float params[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 23.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -5.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 29.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -10.0f;
                    params[SpawnParamSpeed] = 27.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -20.0f;
                    params[SpawnParamSpeed] = 26.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillSpreadAmulet: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (sequence_index <= 1 && input_b == 0)
            button_held = 0;
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(20);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (state_3 == 0) {
                    float params[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -45.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -60.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillSpreadAmulet + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (sequence_index <= 1 && input_c == 0)
            button_held = 0;
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(20);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (state_3 == 0) {
                    float params[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -45.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -60.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, (facing * 65) + position_x, position_y + 55.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillSpreadAmulet + SkillAirborne: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (sequence_index <= 1 && input_b == 0)
            button_held = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(20);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (state_3 == 0) {
                    float params[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -45.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -60.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillSpreadAmulet + SkillAirborneStrong: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (sequence_index <= 1 && input_c == 0)
            button_held = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            play_character_sound(20);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (state_3 == 0) {
                    float params[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 1) {
                    float params[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -15.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -45.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
                if (state_3 == 2) {
                    float params[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -30.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                    params[SpawnParamHeading] = -60.0f;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                                                   (facing * x_offset) + position_x,
                                                   position_y + y_offset, facing, 1, params, 3);
                }
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && state_3 == 0) {
                state_3 = 1;
                emit_effect(CommonEffectShockwave, position_x - (facing * 35), position_y + 135.0,
                            facing, 1);
            }
            if (sequence_time > 60) {
                state_3 = 2;
                button_held = 0;
            }
            if (button_held == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (state_3 + 1) * 10)
            next_sequence_block();
        return;
    }

    case ReimuSkillKeiseijin: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const int x_offset = 114;
            const double y_offset = 96.0;
            float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(135.0f, 135.0f);
            float shot_speed = sqrt_float_value(37825.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            params[SpawnParamVariant] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-135.0f, 135.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-115.0f, 225.0f);
            shot_speed = sqrt_float_value(65025.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(115.0f, 225.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            play_character_sound(21);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
    case ReimuSkillKeiseijin + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const int x_offset = 114;
            const double y_offset = 96.0;
            float params[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(135.0f, 330.0f);
            float shot_speed = sqrt_float_value(128500.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            params[SpawnParamVariant] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-135.0f, 330.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-115.0f, 420.0f);
            shot_speed = sqrt_float_value(190800.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(115.0f, 420.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            play_character_sound(21);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
    case ReimuSkillKeiseijin + SkillAirborne: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const int x_offset = 43;
            const double y_offset = 107.0;
            float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(135.0f, 135.0f);
            float shot_speed = sqrt_float_value(37825.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            params[SpawnParamVariant] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-135.0f, 135.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-115.0f, 225.0f);
            shot_speed = sqrt_float_value(65025.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(115.0f, 225.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            play_character_sound(21);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
    case ReimuSkillKeiseijin + SkillAirborneStrong: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y -= 0.6f;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const int x_offset = 43;
            const double y_offset = 107.0;
            float params[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(135.0f, 330.0f);
            float shot_speed = sqrt_float_value(128500.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            params[SpawnParamVariant] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-135.0f, 330.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(-115.0f, 420.0f);
            shot_speed = sqrt_float_value(190800.0f) / 15.0;
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            params[SpawnParamHeading] = atan2_degrees(115.0f, 420.0f);
            params[SpawnParamSpeed] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin, (facing * x_offset) + position_x,
                                           position_y + y_offset, facing, 1, params, 3);
            play_character_sound(21);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
    case ReimuSkillKeibakujin:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ((sequence_index == 1 && sequence_time > 10) ||
            (sequence_index == 2 && sequence_time > 50)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float params[3];
            {
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 0.0f;
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, attack_state.opponent->position_x - (facing * 50),
                    attack_state.opponent->position_y + 125.0, facing, 1, params, 3);
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, (facing * 50) + attack_state.opponent->position_x,
                    attack_state.opponent->position_y + 125.0, -facing, 1, params, 3);
            }
            if (skill_levels[ReimuLevelKeibakujin] >= 4) {
                params[SpawnParamHeading] = 90.0f;
                params[SpawnParamSpeed] = 30.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    attack_state.opponent->position_y + 50.0, facing, 1, params, 3);
                params[SpawnParamHeading] = -90.0f;
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    attack_state.opponent->position_y + 150.0, facing, 1, params, 3);
            }
            play_character_sound(5);
        }
        return;
    case ReimuSkillKeibakujin + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ((sequence_index == 1 && sequence_time > 10) ||
            (sequence_index == 2 && sequence_time > 50)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float params[3];
            {
                params[SpawnParamHeading] = 90.0f;
                params[SpawnParamSpeed] = 30.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    attack_state.opponent->position_y + 50.0, facing, 1, params, 3);
                params[SpawnParamHeading] = -90.0f;
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    attack_state.opponent->position_y + 150.0, facing, 1, params, 3);
            }
            if (skill_levels[ReimuLevelKeibakujin] >= 4) {
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 0.0f;
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, attack_state.opponent->position_x - (facing * 50),
                    attack_state.opponent->position_y + 125.0, facing, 1, params, 3);
                spawn_owned_object_via_manager(
                    ReimuObjectKeibakujin, (facing * 50) + attack_state.opponent->position_x,
                    attack_state.opponent->position_y + 125.0, -facing, 1, params, 3);
            }
            play_character_sound(5);
        }
        return;
    case ReimuSkillJoochijin:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 1 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectJoochijin, (facing * 10) + position_x,
                                           position_y - 10.0, facing, -1, params, 3);
            play_character_sound(15);
        }
        return;

    case ReimuSkillJoochijin + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 1 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterCrouch);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float params[3] = {0.0f, 20.0f, 9.0f};
            spawn_owned_object_via_manager(ReimuObjectJoochijin, (facing * 50) + position_x,
                                           position_y - 10.0, facing, -1, params, 3);
            play_character_sound(15);
        }
        return;

    case ReimuSkillAkuuketsu: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                play_character_sound(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x -= 0.1f;
                    scale_y += 0.2f;
                }
                if (color_alpha > 25)
                    color_alpha -= 25;
            }
        }
        if (sequence_index == 2) {
            if (frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x += 0.1f;
                    scale_y -= 0.2f;
                    color_alpha += 25;
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (frame_index < 7)
                velocity_y -= 0.7f;
        }
        if (sequence_index == 3 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            next_sequence_block();
            return;
        }

        if (advance_animation())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x = attack_state.opponent->position_x - facing * 180;
                position_y = 200.0f;
                velocity_x = 6.0f;
                velocity_y = 8.0f;
                play_character_sound(6);
            }
            if (sequence_index == 2 && frame_index == 7 && frame_timer == 0) {
                velocity_x = 7.5f;
                velocity_y = -24.0f;
                charge_card_gauge(50);
            }
        }
        return;
    }

        // Shared550/551 body and direct560, ending before the high-table selector.
    case ReimuSkillAkuuketsu + SkillStrong: {
        if (sequence_index == 3 || sequence_index == 4 || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                play_character_sound(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x -= 0.1f;
                    scale_y += 0.2f;
                }
                if (color_alpha > 25)
                    color_alpha -= 25;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= 1.0;
            {
                if (scale_x < 1.0f) {
                    scale_x += 0.1f;
                    scale_y -= 0.2f;
                    color_alpha += 25;
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                select_sequence(3);
            }
        }
        {
            if (sequence_index == 3) {
                if (attack_state.collision_result != 0) {
                    ++timer_2;
                    if (timer_2 > 5) {
                        attack_state.collision_result = 0;
                        timer_2 = 0;
                    }
                }
                if (sequence_time > 15) {
                    next_sequence_block();
                    attack_state.remaining_hits = 1;
                }
            }
            if (sequence_index == 4 && attack_state.collision_result != 0) {
                ++timer_2;
                if (timer_2 > 5) {
                    attack_state.collision_result = 0;
                    timer_2 = 0;
                }
            }
            if (sequence_index > 3) {
                velocity_x -= 0.8f;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                consume_spirit(200, 120);
                position_x = facing * 100 + position_x;
                position_y = 50.0f;
                velocity_x = 15.0f;
                velocity_y = 6.0f;
                play_character_sound(6);
                charge_card_gauge(50);
            }
        }
        return;
    }

        // Shared550/551 body and direct560, ending before the high-table selector.
    case ReimuSkillFuumaAkuuketsu: {
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                play_character_sound(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x -= 0.1f;
                    scale_y += 0.2f;
                }
                if (color_alpha > 25)
                    color_alpha -= 25;
            }
        }
        if (sequence_index == 2) {
            if (frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x += 0.1f;
                    scale_y -= 0.2f;
                    color_alpha += 25;
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
        }

        {
            if (sequence_index >= 2 && sequence_index <= 5) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index == 3 && sequence_time >= 8) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_y += 100.0;
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = 5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                play_character_sound(6);
                const float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x,
                                               position_y + 100.0, facing, -1, params, 3);
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
                play_character_sound(14);
                charge_card_gauge(50);
                float params[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] >= 4 && i <= 4) {
                        params[SpawnParamHeading] = i * 9.0 + 34.5;
                        params[SpawnParamSpeed] = 22.0f;
                        params[SpawnParamVariant] = 0.0f;
                        spawn_owned_object_via_manager(
                            ReimuObjectFuumaAkuuketsu,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    (facing * 50) +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    50.0 +
                                position_y + 100.0,
                            facing, 1, params, 3);
                    }
                    params[SpawnParamHeading] = i * 9.0 + 30.0;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(
                        ReimuObjectFuumaAkuuketsu,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                (facing * 50) +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                            position_y + 100.0,
                        facing, 1, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x,
                                               position_y + 100.0, facing, 1, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                set_action(FighterFall);
            }
        }
        return;
    }

        // Shared550/551 body and direct560, ending before the high-table selector.
    case ReimuSkillFuumaAkuuketsu + SkillStrong: {
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                play_character_sound(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x -= 0.1f;
                    scale_y += 0.2f;
                }
                if (color_alpha > 25)
                    color_alpha -= 25;
            }
        }
        if (sequence_index == 2) {
            if (frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x += 0.1f;
                    scale_y -= 0.2f;
                    color_alpha += 25;
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
        }

        {
            if (sequence_index >= 2 && sequence_index <= 5) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index == 3 && sequence_time >= 8) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x -= facing * 320;
                position_y += 100.0;
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = -5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                play_character_sound(6);
                const float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x,
                                               position_y + 100.0, facing, -1, params, 3);
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
                play_character_sound(14);
                charge_card_gauge(50);
                float params[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] >= 4 && i <= 4) {
                        params[SpawnParamHeading] = 35.5 - i * 9.0;
                        params[SpawnParamSpeed] = 22.0f;
                        params[SpawnParamVariant] = 0.0f;
                        spawn_owned_object_via_manager(
                            ReimuObjectFuumaAkuuketsu,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    (facing * 50) +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    50.0 +
                                position_y + 100.0,
                            facing, 1, params, 3);
                    }
                    params[SpawnParamHeading] = 40.0 - i * 9.0;
                    params[SpawnParamSpeed] = 25.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(
                        ReimuObjectFuumaAkuuketsu,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                (facing * 50) +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                            position_y + 100.0,
                        facing, 1, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x,
                                               position_y + 100.0, facing, 1, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                goto reimu_shot_fall_exit;
                set_action(FighterFall);
            }
        }
        return;
    }

        // Shared550/551 body and direct560, ending before the high-table selector.
    reimu_shot_fall_exit:
        set_action(FighterFall);
        return;
    case ReimuSkillSetsunaAkuuketsu:
    case ReimuSkillSetsunaAkuuketsu + SkillStrong:
        attack_state.skill_index = 10;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            velocity_x = -2.0f;
        switch (sequence_index) {
        case 0:
            resolve_stage_surface_landing_transition();
            if (attack_state.collision_result == th105::CollisionReversalContact) {
                attack_state.collision_result = 0;
                next_sequence_block();
                play_character_sound(18);
                return;
            }
            break;
        case 1:
            if (frame_timer % 3 == 0) {
                if (frame_timer <= 9) {
                    float params[4];
                    params[SpawnParamSpeed] = 0.0f;
                    params[SpawnParamVariant] = 4.0f;
                    params[SpawnParamDuration3] = 0.0f;
                    for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                        const unsigned int random = selector_random_roll(45);
                        params[SpawnParamHeading] = (static_cast<float>(random)) + i * 45.0;
                        spawn_owned_object_via_manager(
                            ReimuObjectSetsunaAkuuketsu,
                            lookup_orientation_cosine_quantized_abs(params[SpawnParamHeading]) *
                                    (frame_timer * 20) * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(params[SpawnParamHeading]) *
                                    (frame_timer * 20) +
                                position_y + 100.0,
                            facing, 1, params, 4);
                    }
                }
                if (frame_timer == 0) {
                    float params[4];
                    params[SpawnParamVariant] = 0.0f;
                    for (float sector = 0.0f; sector < 5.0f; sector += 1.0f) {
                        for (float layer = 0.0f; layer < 5.0f; layer += 1.0f) {
                            params[SpawnParamHeading] = sector * 72.0 - 90.0 + 162.0;
                            params[SpawnParamSpeed] = layer * 18.0 + 8.0;
                            params[SpawnParamDuration3] = layer + 30.0;
                            spawn_owned_object_via_manager(
                                ReimuObjectSetsunaAkuuketsu,
                                lookup_orientation_cosine_quantized_abs(90.0 - sector * 72.0) *
                                        250.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(90.0 - sector * 72.0) *
                                        250.0 +
                                    position_y + 100.0,
                                facing, 1, params, 4);
                        }
                    }
                }
            }
            break;
        case 2:
        case 3:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                color_alpha = 255;
                return;
            }
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            break;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            set_action(FighterStand);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            velocity_x = -200.0f;
            position_y += 100.0;
            velocity_y = 2.0f;
            color_alpha = 0;
            acceleration_y = 0.5f;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case ReimuSkillShoutenkyaku:
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 3) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 3 && sequence_index == 0) {
            const float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y, facing,
                                           1, params, 3);
            play_character_sound(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 4.5f;
            velocity_y = 14.0f;
            acceleration_y = 0.75f;
        }
        return;

        // First high-table families; continuation of the same action dispatcher.
    case ReimuSkillShoutenkyaku + SkillStrong:
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 3) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 3 && sequence_index == 0) {
            const float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y, facing,
                                           1, params, 3);
            play_character_sound(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 4.5f;
            velocity_y = 22.5f;
            acceleration_y = 0.75f;
        }
        return;
    case ReimuSkillShouchiShoutenkyaku: {
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 1 ||
            sequence_index == 2 || sequence_index == 3 || sequence_index == 6 ||
            sequence_index == 8)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if (input_b == 0)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 1) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(1);
        }
        const double next_y = velocity_y + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f &&
            (sequence_index == 4 || sequence_index == 5 || sequence_index == 7)) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(6);
        }
        if (sequence_index == 1) {
            if (sequence_time >= 10 && button_held != 0) {
                next_sequence_block();
                return;
            }
            if (sequence_time > 25) {
                select_sequence(8);
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x -= 0.25;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 7) {
            velocity_x -= 0.1f;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 8) {
            velocity_x -= 0.4f;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8) {
            select_sequence(5);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            velocity_x = 12.5f;
            velocity_y = 4.0f;
            acceleration_y = 0.9f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 4 && button_held != 0 &&
            skill_levels[ReimuLevelShouchiShoutenkyaku] >= 4) {
            select_sequence(7);
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 7 && frame_timer == 0 && frame_index == 1) {
            const float params[3] = {-75.0f, 12.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, (facing * 85) + position_x,
                                           position_y + 117.0, facing, 1, params, 3);
            play_character_sound(10);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            const float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y, facing,
                                           1, params, 3);
            play_character_sound(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7)
            set_action(FighterStand);
        return;
    }
    case ReimuSkillShouchiShoutenkyaku + SkillStrong: {
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 1 ||
            sequence_index == 2 || sequence_index == 3 || sequence_index == 6 ||
            sequence_index == 8)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if (input_c == 0)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 1) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(1);
        }
        const double next_y = velocity_y + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f &&
            (sequence_index == 4 || sequence_index == 5 || sequence_index == 7)) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(6);
        }
        if (sequence_index == 1) {
            if (sequence_time >= 10 && button_held != 0) {
                next_sequence_block();
                return;
            }
            if (sequence_time > 25) {
                select_sequence(8);
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x -= 0.25;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 7) {
            velocity_x -= 0.1f;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 8) {
            velocity_x -= 0.4f;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8) {
            select_sequence(5);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            velocity_x = 12.5f;
            velocity_y = 4.0f;
            acceleration_y = 0.9f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 4 && button_held != 0 &&
            skill_levels[ReimuLevelShouchiShoutenkyaku] >= 4) {
            select_sequence(7);
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 7 && frame_timer == 0 && frame_index == 1) {
            const float params[3] = {-75.0f, 12.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, (facing * 85) + position_x,
                                           position_y + 117.0, facing, 1, params, 3);
            play_character_sound(10);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            const float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y, facing,
                                           1, params, 3);
            play_character_sound(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7)
            set_action(FighterStand);
        return;
    }
    case ReimuSpellMusouMyouju: {
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        const int limit = 30;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 5;
        if (sequence_index == 1 && count_0 < count_limit && sequence_time % 5 == 0) {
            play_character_sound(8);
            float angle;
            angle = (count_0 - 2) * 45;
            float params[3] = {angle, 0.0f, count_0 % 3};
            spawn_owned_object_via_manager(ReimuObjectMusouMyouju, (facing * 18) + position_x,
                                           position_y + 120.0, facing, 1, params, 3);
            ++count_0;
        }
        if (advance_animation()) {
            set_action(FighterStand);
            show_spell_background(6, 30);
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        position_x - static_cast<signed char>(direction_bits) * 2,
                        position_y + 120.0, direction_bits, 1);
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
        }
        return;
    }
    case ReimuSpellMusouFuuin: {
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        const int limit = 60;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 10;
        if (sequence_index == 1 && count_0 < count_limit && sequence_time % 5 == 0) {
            play_character_sound(8);
            float angle;
            angle = count_0 * -36.0;
            float params[3] = {angle, 0.0f, count_0 % 3};
            spawn_owned_object_via_manager(ReimuObjectMusouFuuinA, (facing * 18) + position_x,
                                           position_y + 120.0, facing, 1, params, 3);
            {
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                spawn_owned_object_via_manager(ReimuObjectMusouFuuinB, (facing * 18) + position_x,
                                               position_y + 120.0, facing, 1, params, 3);
            }
            ++count_0;
        }
        if (advance_animation()) {
            set_action(FighterStand);
            show_spell_background(6, 60);
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        position_x - static_cast<signed char>(direction_bits) * 2,
                        position_y + 120.0, direction_bits, 1);
            use_hand_card(0, 5, 60);
            advance_weather_forecast();
        }
        return;
    }
    case FighterSpellActionFirst + 2: {
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        const int limit = 45;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 14;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 &&
            count_0 < count_limit) {
            play_character_sound(8);
            float angle;
            angle = (static_cast<float>(mt19937_next_u32() % 70U)) - 35.0;
            float params[3] = {angle, 0.0f, count_0 % 3};
            spawn_owned_object_via_manager(ReimuObjectUnlistedSpell202, (facing * 18) + position_x,
                                           position_y + 120.0, facing, 1, params, 3);
            ++count_0;
        }
        if (advance_animation()) {
            set_action(FighterStand);
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        position_x - static_cast<signed char>(direction_bits) * 2,
                        position_y + 120.0, direction_bits, 1);
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
        }
        return;
    }
    case FighterSpellActionFirst + 4:
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if ((sequence_index == 1 && sequence_time > (30)) ||
            (sequence_index == 2 && sequence_time > (30))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        (static_cast<signed char>(direction_bits) * 7) + position_x,
                        position_y + 226.0, direction_bits, 1);
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float params[1] = {0.0f};
            {
                spawn_owned_object_via_manager(ReimuObjectUnlistedSpell204, position_x, position_y,
                                               facing, 1, params, 1);
            }
            play_character_sound(9);
        }
        return;

    case FighterSpellActionFirst + 5:
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 1 && sequence_time > (30)) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        (static_cast<signed char>(direction_bits) * 7) + position_x,
                        position_y + 226.0, direction_bits, 1);
            use_hand_card(0, 3, 60);
            advance_weather_forecast();
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float params[1] = {0.0f};
            {
                spawn_owned_object_via_manager(ReimuObjectUnlistedSpell205,
                                               (facing * 75) + position_x, position_y, facing, 1,
                                               params, 1);
                spawn_owned_object_via_manager(ReimuObjectUnlistedSpell205,
                                               position_x - (facing * 75), position_y, -facing, 1,
                                               params, 1);
            }
            play_character_sound(9);
        }
        return;

    case ReimuSpellHappouKibakujin:
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if ((sequence_index == 1 && sequence_time > (90)) ||
            (sequence_index == 2 && sequence_time > (70))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        (static_cast<signed char>(direction_bits) * 7) + position_x,
                        position_y + 226.0, direction_bits, 1);
            use_hand_card(0, 4, 60);
            advance_weather_forecast();
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float params[1] = {0.0f};
            {
                spawn_owned_object_via_manager(ReimuObjectHappouKibakujin, position_x, position_y,
                                               facing, 1, params, 1);
            }
            play_character_sound(9);
        }
        return;

    case ReimuSpellMeijuAntou:
        landing_sequence = 3;
        if ((sequence_index == 0 && frame_index <= 3) || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 1 && sequence_time > 20) {
            next_sequence_block();
            return;
        }
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(landing_sequence);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            show_spell_background(6, 60);
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                use_hand_card(0, 1, 60);
                advance_weather_forecast();
                request_time_stop(40);
                play_shared_sound(SystemSoundSpellDeclare);
                const int direction_bits = static_cast<unsigned char>(facing);
                emit_effect(CommonEffectSpellCall,
                            (static_cast<signed char>(direction_bits) * 24) + position_x,
                            position_y + 144.0, direction_bits, 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                velocity_x = -2.0f;
                velocity_y = 7.5f;
                acceleration_y = 0.3f;
            }
            if (frame_timer == 0 && frame_index == 10)
                flag_0 = 1;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            set_action(FighterFall);
        if (flag_0 > 0) {
            --delay_1;
            if (delay_1 <= 0 && count_2 < 3) {
                float params[3] = {count_2 * 10.0 - 80.0, 0.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou, (facing * 78) + position_x,
                                               position_y + 120.0, facing, 1, params, 3);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamAngle1] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou, (facing * 78) + position_x,
                                               position_y + 120.0, facing, 1, params, 3);
                play_character_sound(11);
                delay_1 = 6;
                ++count_2;
            }
        }
        return;
    case ReimuSpellOnmyouHougyoku:
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if ((sequence_index == 1 && (sequence_time > 40 || flag_4 == 1)) ||
            (sequence_index == 2 && sequence_time > 24)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 5) {
            const float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectOnmyouHougyoku, (facing * 228) + position_x,
                                           position_y + 93.0, facing, 1, params, 3);
            play_character_sound(12);
        }
        return;
    case ReimuSpellOnmyouKishinGyoku:
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 1 && sequence_time > 60) {
            next_sequence_block();
            return;
        }
        if (advance_animation()) {
            set_action(FighterStand);
            show_spell_background(6, 120);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            spawn_owned_object_via_manager(ReimuObjectOnmyouKishinGyoku,
                                           (facing * 280) + position_x, position_y + 93.0, facing,
                                           1, 0, 0);
            play_character_sound(13);
        }
        return;
    case FighterSpellActionFirst + 12: {
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 1) {
                center_x = 0.0f;
                center_y = 50.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                play_character_sound(2);
            }
            if (frame_index > 0) {
                if (scale_x > 0.0f) {
                    scale_x -= 0.1f;
                    scale_y += 0.2f;
                }
                if (color_alpha > 25)
                    color_alpha -= 25;
                else
                    color_alpha = 0;
            }
        }
        if (sequence_index == 2) {
            if (frame_index == 0) {
                if (scale_x < 1.0f) {
                    scale_x += 0.1f;
                    scale_y -= 0.2f;
                    color_alpha += 25;
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (frame_index < 3)
                velocity_y -= 0.7f;
        }
        if (sequence_index == 3) {
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0)
                attack_state.collision_result = 0;
            const double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            position_x = attack_state.opponent->position_x - facing * 180;
            position_y = 150.0f;
            velocity_x = 6.0f;
            velocity_y = 8.0f;
            play_character_sound(6);
        }
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 7.5f;
            velocity_y = -24.0f;
        }
        return;
    }
    case ReimuSpellTenhaFuujinkyaku:
        if (sequence_index == 0 || sequence_index == 3 || sequence_index == 4 ||
            sequence_index == 7)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index < 3) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
            if (sequence_index > 3 && sequence_index < 7) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(7);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 1) {
                use_hand_card(0, 3, 60);
                advance_weather_forecast();
                request_time_stop(40);
                play_shared_sound(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, (facing * 24) + position_x, position_y + 144.0,
                            facing, 1);
            }
            if (frame_timer == 0 && frame_index == 3) {
                const float params[3] = {0.0f, 12.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                                               facing, 1, params, 3);
                play_character_sound(7);
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_x = 6.0f;
            velocity_y = 10.0f;
            acceleration_y = 1.25f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4 &&
            count_0 < 2) {
            ++count_0;
            select_sequence(0);
            frame_timer = 0;
            frame_index = 3;
            const float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y, facing,
                                           1, params, 3);
            play_character_sound(7);
        }
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 2) {
            const float params[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y, facing,
                                           1, params, 3);
            play_character_sound(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_x = 6.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.5f;
        }
        if (sequence_index == 5 && frame_timer == 0) {
            if (frame_index == 5) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                const float params[3] = {-75.0f, 12.0f, 1.0f};
                spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, (facing * 85) + position_x,
                                               position_y + 117.0, facing, 1, params, 3);
                play_character_sound(10);
            }
            if (frame_timer == 0 && frame_index == 6) {
                acceleration_y = 0.1f;
                velocity_x *= 0.5;
                velocity_y *= 0.5;
            }
            if (frame_timer == 0 && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
    case FighterSpellActionFirst + 16: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        const int sequence_five_frame = 5;
        const int sequence_five_limit = sequence_five_frame + 115;
        // The seven-entry table is indexed with sequence - 1 under an unsigned bound
        // check, so zero and negative sequences fall outside it.
        switch (sequence_index - 1) {
        case 0:
        case 1: {
            velocity_y -= acceleration_y;
            const double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) + 300.0 >= next_y && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                select_sequence(3);
                position_y = stage_surface_height_at_x(this) + 280.0;
                float params[3];
                params[SpawnParamVariant] = 2.0f;
                for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                    params[SpawnParamHeading] = i * 45.0;
                    params[SpawnParamSpeed] = 30.0f;
                    spawn_owned_object_via_manager(ReimuObjectUnlistedSpell216, position_x,
                                                   stage_surface_height_at_x(this), facing, 1,
                                                   params, 3);
                }
                return;
            }
            break;
        }
        case 2:
            position_y = stage_surface_height_at_x(this) + 280.0 + offset_0;
            offset_0 += 2.0;
            if (offset_0 > 20.0f)
                offset_0 = 20.0f;
            break;
        case 3:
        case 4: {
            velocity_x += 0.2f;
            if (velocity_x > 8.0f)
                velocity_x = 8.0f;
            const double current_y = position_y;
            if (stage_surface_height_at_x(this) + 300.0 < current_y) {
                velocity_y -= 0.2f;
                const double next_y = velocity_y + position_y;
                if (stage_surface_height_at_x(this) + 300.0 >= next_y) {
                    position_y = stage_surface_height_at_x(this) + 300.0;
                    velocity_y = 0.0f;
                }
            }
            if (sequence_index == 5 && sequence_time >= sequence_five_limit) {
                next_sequence_block();
                velocity_y = 4.5f;
                velocity_x = -4.0f;
                acceleration_y = 0.5f;
            }
            break;
        }
        case 5:
        case 6:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(8);
            }
            break;
        default:
            // Out-of-range values continue after the switch.
            break;
        }
        if (advance_animation()) {
            goto reimu_finish_grounded;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 25.0f;
            acceleration_y = 0.7f;
            const float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectUnlistedSpell216, position_x,
                                           stage_surface_height_at_x(this) + 150.0, facing, -1,
                                           params, 3);
            use_hand_card(0, 3, 60);
            advance_weather_forecast();
            request_time_stop(120);
            play_shared_sound(SystemSoundSpellDeclare);
            const unsigned int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        (static_cast<signed char>(direction_bits) * 24) + position_x,
                        position_y + 144.0, direction_bits, 1);
        }
        if (sequence_index == 3 && frame_timer == 0 && frame_index == sequence_five_frame)
            request_time_stop(1);
        return;
    }

    case BEGIN_SEVEN_ORB_SPELL:
        resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 1 && sequence_time >= 20) {
            next_sequence_block();
            return;
        }
        if (advance_animation()) {
        reimu_finish_grounded:
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3) {
                use_hand_card(0, 5, 60);
                advance_weather_forecast();
                request_time_stop(40);
                play_shared_sound(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, position_x, position_y + 120.0, facing, 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                play_character_sound(22);
                for (float i = 0.0f; i < 7.0f; i += 1.0f) {
                    const float params[4] = {51.4f * i, 0.0f, 0.0f, i};
                    if (lookup_orientation_sine_quantized_abs(params[SpawnParamHeading]) > 0.0f) {
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x,
                                                       stage_surface_height_at_x(this) + 150.0,
                                                       facing, -1, params, 4);
                    } else {
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x,
                                                       stage_surface_height_at_x(this) + 150.0,
                                                       facing, 1, params, 4);
                    }
                }
                orb_charge_ticks = 900;
                orb_charges = 0;
                orb_charge_locked = 0;
            }
        }
        return;

        // Late high-table actions; continuation of the same dispatcher.
    case ReimuSpellMusouMyouju + SpellAirborne: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 1 && sequence_time > (30)) {
            next_sequence_block();
            return;
        }
        if (sequence_index > 1 && sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(4);
                return;
            }
        }
        if (sequence_index == 1 && count_0 < 5 && sequence_time % 5 == 0) {
            play_character_sound(8);
            float params[3] = {(count_0 - 2) * 30, 0.0f, count_0 % 3};
            spawn_owned_object_via_manager(ReimuObjectMusouMyouju, (facing * 18) + position_x,
                                           position_y + 120.0, facing, 1, params, 3);
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        position_x - static_cast<signed char>(direction_bits) * 2,
                        position_y + 120.0, direction_bits, 1);
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
        }
        return;
    }
    case ReimuSpellMusouFuuin + SpellAirborne: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 1 && sequence_time > (60)) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 1 && count_0 < 10 && sequence_time % 5 == 0) {
            play_character_sound(8);
            float params[3] = {count_0 * -45.0, 0.0f, count_0 % 3};
            spawn_owned_object_via_manager(ReimuObjectMusouFuuinA, (facing * 18) + position_x,
                                           position_y + 120.0, facing, 1, params, 3);
            {
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                spawn_owned_object_via_manager(ReimuObjectMusouFuuinB, (facing * 18) + position_x,
                                               position_y + 120.0, facing, 1, params, 3);
            }
            ++count_0;
        }
        if (sequence_index > 1 && sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(4);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                        position_x - static_cast<signed char>(direction_bits) * 2,
                        position_y + 120.0, direction_bits, 1);
            use_hand_card(0, 5, 60);
            advance_weather_forecast();
        }
        return;
    }
    case ReimuSpellMeijuAntou + SpellAirborne:
        landing_sequence = 3;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        show_spell_background(6, 2);
        if (sequence_index == 1 && sequence_time > 20) {
            next_sequence_block();
            return;
        }
        velocity_y -= acceleration_y;
        if (sequence_index < 3) {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(landing_sequence);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                use_hand_card(0, 1, 60);
                advance_weather_forecast();
                request_time_stop(40);
                play_shared_sound(SystemSoundSpellDeclare);
                const int direction_bits = static_cast<unsigned char>(facing);
                emit_effect(CommonEffectSpellCall,
                            (static_cast<signed char>(direction_bits) * 24) + position_x,
                            position_y + 144.0, direction_bits, 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                velocity_x = -2.0f;
                velocity_y = 7.5f;
                acceleration_y = 0.3f;
            }
            if (frame_timer == 0 && frame_index == 10)
                flag_0 = 1;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            set_action(FighterFall);
        if (flag_0 > 0) {
            --delay_1;
            if (delay_1 <= 0 && count_2 < 3) {
                float params[3] = {count_2 * 10.0 - 80.0, 0.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou, (facing * 78) + position_x,
                                               position_y + 120.0, facing, 1, params, 3);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamAngle1] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou, (facing * 78) + position_x,
                                               position_y + 120.0, facing, 1, params, 3);
                play_character_sound(11);
                delay_1 = 6;
                ++count_2;
            }
        }
        return;
    case RELEASE_SEVEN_ORB_SPELL:
        show_spell_background(6, 2);
        if (sequence_index == 1) {
            if (sequence_time >= 240) {
                next_sequence_block();
                acceleration_y = 0.2f;
                return;
            }
            if (sequence_time <= 180) {
                if (sequence_time % 2 == 0) {
                    float params[3];
                    for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                        params[SpawnParamHeading] = i * 120.0 + angle_0;
                        params[SpawnParamSpeed] = 30.0f;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_owned_object_via_manager(
                            SEVEN_ORB_OBJECT,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    80.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    80.0 +
                                (position_y + 100.0),
                            facing, 1, params, 3);
                    }
                    for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                        params[SpawnParamHeading] = i * 90.0 - angle_0;
                        params[SpawnParamSpeed] = 30.0f;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_owned_object_via_manager(
                            SEVEN_ORB_OBJECT,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    80.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    80.0 +
                                (position_y + 100.0),
                            facing, 1, params, 3);
                    }
                    angle_0 += 4.0;
                }
                if (sequence_time % 8 == 0) {
                    const float params[3] = {0.0f, 0.0f, 4.0f};
                    spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x, position_y + 100.0,
                                                   facing, 1, params, 3);
                }
                if (sequence_time % 10 == 0) {
                    const float params[3] = {static_cast<unsigned int>(selector_random_roll(360)),
                                             0.0f, 5.0f};
                    spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x, position_y + 100.0,
                                                   facing, 1, params, 3);
                }
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(24);
            shake_camera(8.0f);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            advance_weather_forecast();
            request_time_stop(40);
            play_shared_sound(SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x, position_y + 120.0, facing, 1);
            orb_charge_ticks = 0;
            orb_charges = 0;
            orb_charge_locked = 0;
        }
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 6) {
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
        if (velocity_x > 0.0f)
            velocity_x -= 1.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3)
                velocity_x = 20.0f;
            if (frame_timer == 0 && frame_index == 4)
                play_shared_sound(SystemSoundSwingMedium);
        }
        return;
    case ReimuYakuyokeKiganPatternA:
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index >= 1 && sequence_index <= 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(6);
                play_shared_sound(SystemSoundLand);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = policy_x;
            velocity_y = policy_y;
            acceleration_y = policy_scale;
        }
        if (sequence_index == 3 && sequence_time >= 20) {
            next_sequence_block();
            velocity_x *= 0.25;
            velocity_y *= 0.25;
            acceleration_y = 0.1f;
            return;
        }
        if (sequence_index == 4 && frame_timer == 0) {
            if (frame_index == 1) {
                play_character_sound(4);
                const unsigned int difficulty = g_battle_difficulty;
                float params[3];
                {
                    switch (difficulty) {
                    case DifficultyLunatic:
                        for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 45.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing));
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyHard:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 60.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing));
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyNormal:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 90.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing));
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyEasy:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 120.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing));
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
            if (frame_timer == 0 && frame_index == 3)
                acceleration_y = 0.1f;
        }
        return;

        // Final high-table families; continuation of the same staged dispatcher.
    case ReimuYakuyokeKiganPatternB:
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index >= 1 && sequence_index <= 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(6);
                play_shared_sound(SystemSoundLand);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = policy_x;
            velocity_y = policy_y;
            acceleration_y = policy_scale;
        }
        if (sequence_index == 3 && sequence_time >= 20) {
            next_sequence_block();
            velocity_x *= 0.25;
            velocity_y *= 0.25;
            acceleration_y = 0.0f;
            return;
        }
        if (sequence_index == 4 && frame_timer == 0) {
            if (frame_index == 1) {
                play_character_sound(4);
                const unsigned int difficulty = g_battle_difficulty;
                float params[3];
                {
                    switch (difficulty) {
                    case DifficultyLunatic:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 36.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing) -
                                 90.0);
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyHard:
                        for (float i = 0.0f; i < 5.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 45.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing) -
                                 90.0);
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyNormal:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 60.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing) -
                                 90.0);
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyEasy:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            params[SpawnParamHeading] =
                                i * 60.0 +
                                (-atan2_degrees(attack_state.opponent->position_y - position_y,
                                                (attack_state.opponent->position_x - position_x) *
                                                    facing) -
                                 60.0);
                            params[SpawnParamSpeed] = 4.0f;
                            params[SpawnParamVariant] = 0.0f;
                            spawn_owned_object_via_manager(
                                ReimuStoryObjectYakuyokeKigan,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        100.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        100.0 +
                                    position_y + 100.0,
                                facing, 1, params, 3);
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
            if (frame_timer == 0 && frame_index == 3)
                acceleration_y = 0.1f;
        }
        return;

        // Final high-table families; continuation of the same staged dispatcher.
    case ReimuOdoruOnmyouDamaPattern:
        if ((sequence_index == 0 && frame_index <= 3) || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index > 3) {
            if (scale_x > 0.0f) {
                scale_x -= 0.1f;
                scale_y += 0.2f;
            }
            if (color_alpha > 25)
                color_alpha -= 25;
        }
        if (sequence_index == 1) {
            scale_x = 1.0f;
            scale_y = 1.0f;
            color_alpha = 0;
        }
        if (sequence_index == 2) {
            if (color_alpha <= 235)
                color_alpha += 20;
            else
                color_alpha = 255;
        }
        if (sequence_index == 3) {
            if (sequence_time == 90) {
                flag_0 = 1;
                play_character_sound(8);
            }
            if (sequence_time == 120) {
                next_sequence_block();
                acceleration_y = 0.25f;
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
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
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            position_x =
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(800))) + 240.0;
            position_y =
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(250))) + 100.0;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            play_character_sound(13);
            const unsigned int difficulty = g_battle_difficulty;
            float params[4];
            float base;
            switch (difficulty) {
            default:
                return;
            case DifficultyLunatic: {
                base = static_cast<unsigned int>(selector_random_roll(360));
                for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                    params[SpawnParamHeading] = i * 45.0 + base;
                    params[SpawnParamRadius1] = 10.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamLimit3] = 3.0f;
                    spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                   position_y + 100.0, facing, 1, params, 4);
                }
                break;
            }
            case DifficultyHard: {
                base = static_cast<unsigned int>(selector_random_roll(360));
                for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                    params[SpawnParamHeading] = i * 60.0 + base;
                    params[SpawnParamRadius1] = 10.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamLimit3] = 2.0f;
                    spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                   position_y + 100.0, facing, 1, params, 4);
                }
                break;
            }
            case DifficultyNormal: {
                base = static_cast<unsigned int>(selector_random_roll(360));
                for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                    params[SpawnParamHeading] = i * 90.0 + base;
                    params[SpawnParamRadius1] = 10.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamLimit3] = 2.0f;
                    spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                   position_y + 100.0, facing, 1, params, 4);
                }
                break;
            }
            case DifficultyEasy: {
                base = static_cast<unsigned int>(selector_random_roll(360));
                for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                    params[SpawnParamHeading] = i * 120.0 + base;
                    params[SpawnParamRadius1] = 10.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamLimit3] = 1.0f;
                    spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x,
                                                   position_y + 100.0, facing, 1, params, 4);
                }
                break;
            }
            }
        }
        return;
    case CAST_STORY_BOUNDARY_PATTERN:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = (640.0 - position_x) / 60.0 * facing;
            velocity_y = 17.5f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            position_x = 640.0f;
            play_character_sound(9);
            zero_velocity_acceleration();
            {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x,
                                               position_y + 100.0, 1, 1, params, 3);
                if (g_battle_difficulty == DifficultyHard ||
                    g_battle_difficulty == DifficultyLunatic) {
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 0.0f;
                    params[SpawnParamVariant] = 1.0f;
                    spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x,
                                                   position_y + 100.0, -1, 1, params, 3);
                }
            }
        }
        if (sequence_index == 4 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        {
            if (sequence_index == 5) {
                const unsigned int difficulty = g_battle_difficulty;
                if (difficulty > DifficultyLunatic)
                    return;
                float params[3];
                switch (difficulty) {
                case DifficultyEasy:
                    if (sequence_time % 8 == 0) {
                        params[SpawnParamHeading] = angle_0;
                        params[SpawnParamSpeed] = 4.0f;
                        params[SpawnParamVariant] = 2.0f;
                        spawn_owned_object_via_manager(
                            STORY_BOUNDARY_PATTERN,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 +
                                position_y + 100.0,
                            facing, 1, params, 3);
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time % 6 == 0) {
                        params[SpawnParamHeading] = angle_0;
                        params[SpawnParamSpeed] = 4.0f;
                        params[SpawnParamVariant] = 2.0f;
                        spawn_owned_object_via_manager(
                            STORY_BOUNDARY_PATTERN,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 +
                                position_y + 100.0,
                            facing, 1, params, 3);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 5 == 0) {
                        params[SpawnParamHeading] = angle_0;
                        params[SpawnParamSpeed] =
                            4.0 -
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) *
                                0.1f;
                        params[SpawnParamVariant] = 2.0f;
                        spawn_owned_object_via_manager(
                            STORY_BOUNDARY_PATTERN,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 +
                                position_y + 100.0,
                            facing, 1, params, 3);
                    }
                    break;
                case DifficultyLunatic:
                    if (sequence_time % 4 == 0) {
                        const double angle = angle_0 + 7.0;
                        params[SpawnParamHeading] =
                            angle -
                            static_cast<float>(static_cast<unsigned int>(selector_random_roll(14)));
                        params[SpawnParamSpeed] =
                            4.0 - static_cast<float>(
                                      static_cast<unsigned int>(selector_random_roll(10))) *
                                      0.1f;
                        params[SpawnParamVariant] = 2.0f;
                        spawn_owned_object_via_manager(
                            STORY_BOUNDARY_PATTERN,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    100.0 +
                                position_y + 100.0,
                            facing, 1, params, 3);
                    }
                    break;
                }
                angle_0 += 2.0;
            }
        }
        return;
    case ReimuShinreiHoujuPattern: {
        if (sequence_index == 1) {
            int cadence;
            int limit;
            int duration;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                cadence = 5;
                limit = 14;
                duration = 80;
                break;
            case DifficultyHard:
                cadence = 6;
                limit = 11;
                duration = 80;
                break;
            case DifficultyNormal:
                cadence = 8;
                limit = 8;
                duration = 80;
                break;
            case DifficultyEasy:
                cadence = 10;
                limit = 6;
                duration = 80;
                break;
            }
            if (sequence_time % cadence == 0 && limit > count_0) {
                play_character_sound(8);
                float params[3];
                params[SpawnParamHeading] =
                    10.0 - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)));
                params[SpawnParamSpeed] =
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) + 15.0;
                params[SpawnParamVariant] = count_0 % 3;
                spawn_owned_object_via_manager(ReimuStoryObjectShinreiHouju,
                                               (facing * 18) + position_x, position_y + 120.0,
                                               facing, 1, params, 3);
                ++count_0;
            }
            if (sequence_time > duration) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 6) {
            int cutoff;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                cutoff = 30;
                break;
            case DifficultyHard:
                cutoff = 50;
                break;
            case DifficultyNormal:
            case DifficultyEasy:
                cutoff = 60;
                break;
            }
            if (sequence_time >= cutoff) {
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6)
            play_character_sound(2);
        return;
    }
    case ReimuKyoukaiMikoPattern:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = (640.0 - position_x) / 60.0 * facing;
            velocity_y = 17.5f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            position_x = 640.0f;
            play_character_sound(9);
            zero_velocity_acceleration();
            {
                float params[3] = {0.0f, 1.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoA, position_x,
                                               position_y + 100.0, 1, 1, params, 3);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpin1] = -1.5f;
                params[SpawnParamVariant] = 0.0f;
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoB, position_x,
                                               position_y + 100.0, 1, 1, params, 3);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpin1] = 2.0f;
                params[SpawnParamVariant] = 0.0f;
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoC, position_x,
                                               position_y + 100.0, 1, 1, params, 3);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpin1] = -2.5f;
                params[SpawnParamVariant] = 0.0f;
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoD, position_x,
                                               position_y + 100.0, 1, 1, params, 3);
            }
        }
        if (sequence_index == 4 && sequence_time >= 60) {
            delay_3 = 0;
            next_sequence_block();
            return;
        }
        if (sequence_index == 5) {
            if (delay_3 > 0) {
                --delay_3;
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
            }
            if (state_4 == 0 && attack_state.health <= 7500) {
                state_4 = 1;
                delay_3 = 120;
            }
            if (state_4 == 1 && attack_state.health <= 5000) {
                state_4 = 2;
                delay_3 = 120;
            }
            if (state_4 == 2 && attack_state.health <= 2500) {
                state_4 = 3;
                delay_3 = 120;
            }
        } else {
            delay_3 = 3;
        }
        return;
    case FighterStorySpellDeclare:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            show_spell_background(6, -1);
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
        if (sequence_index == 0) {
            velocity_y -= 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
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
        if (sequence_index == 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                {
                    play_shared_sound(SystemSoundLand);
                    position_x = 480.0f;
                }
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        return;

    case FighterStoryAltEntrance:
        if (sequence_index == 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                {
                    play_shared_sound(SystemSoundLand);
                    position_x = 800.0f;
                }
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
