#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "ReimuActionStateStaging.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/reimu/ReimuActions.hpp"

using namespace th105;

namespace th105 {
// Natural C++ reconstruction of the Reimu Character +0x28 action-state root (0x00478FA0).
// Exact canonical VC8 SP1 replay over the 81,550-byte callable and 82,924-byte switch envelope.
} // namespace th105

__forceinline void Reimu::emit_fighter_effect_byte_direction(
        int code, float x, float y, unsigned char direction, int trailing)
{
        emit_effect(code, x, y, static_cast<int>(direction), trailing);
    }

void Reimu::update_action()
{
// Shared source fragment; include only within the matching staging context.
    register short reimu_center_height;
    default_center_x = 0;
    reimu_center_height = 85;
    default_center_y = static_cast<short>(reimu_center_height);
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 && !work_flag_1) {
        work_flag_1 = 1;
        // Each call can change owner state. Preserve the three later action
        // reads and the unsigned direction argument independently of signed X.
        if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                static_cast<float>(static_cast<signed char>(direction) * 57) + position_x,
                static_cast<float>(position_y + 94.0), direction, 1, 0, 0);
        }
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                static_cast<float>(static_cast<signed char>(direction) * 57) + position_x,
                static_cast<float>(position_y + 60.0), direction, 1, 0, 0);
        }
        if (current_action == FighterAirGuard) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                static_cast<float>(static_cast<signed char>(direction) * 57) + position_x,
                static_cast<float>(position_y + 100.0), direction, 1, 0, 0);
        }
    }
    if (orb_charge_ticks > 0) {
        if (attack_state.health <= 0 || attack_state.opponent->attack_state.health <= 0)
            orb_charge_ticks = 0;
        if (orb_charge_locked == 0 &&
            (attack_state.collision_result == th105::CollisionHitConfirm ||
             attack_state.collision_result == th105::CollisionHitBelowReactionThreshold)) {
            orb_charges = static_cast<short>(orb_charges + 1);
            orb_charge_locked = 1;
        }
        if (orb_charges >= 7 && current_action <= FighterLand) {
            set_action(RELEASE_SEVEN_ORB_SPELL);
            return;
        }
        // Clearing the timer above does not bypass this decrement or the
        // action-669 test: the cleared timer can finish this phase at -1.
        orb_charge_ticks = static_cast<short>(orb_charge_ticks - 1);
    }
    if (attack_state.hit_stop != 0 || attack_state.opponent->time_stop != 0)
        return;

    register int frame_threshold;
    register short frame_one;
    register int landing_sequence;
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
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    carry_dash_momentum = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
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
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    carry_dash_momentum = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) {
                    zero_velocity_acceleration();
                    carry_dash_momentum = 0;
                }
            }
        }
        const unsigned char completed = advance_frame_and_dispatch();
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
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    carry_dash_momentum = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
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
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    carry_dash_momentum = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) {
                    zero_velocity_acceleration();
                    carry_dash_momentum = 0;
                }
            }
        }
        const unsigned char completed = advance_frame_and_dispatch();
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = -4.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.55f;
            carry_dash_momentum = 0;
        }
        return;
        case FighterFall:
        if (!acceleration_y)
            acceleration_y = 0.6f;
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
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

        // Tumble and wall-bounce reactions save the truncated incoming
        // velocities, scaled by 100 in the fighter's two work shorts.
        case FighterAirHitLaunched: {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (sequence_index == 1 && velocity_y < 2.0f) {
                next_sequence_block();
                return;
            }
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y > 0.0f)
                velocity_y = static_cast<float>(velocity_y - acceleration_y);

            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                publish_battle_layout_scalar(2.0f);
                dispatch_indexed_event_member(SystemSoundImpact);
                return;
            }
            if (work_short_0 > 0)
                --work_short_0;
            if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 1.0);
                if (velocity_x > 0.0f)
                    velocity_x = 0.0f;
                if (contact_was_nonprojectile)
                    outgoing_push_x = static_cast<float>(work_short_0 * -2.0);
            }
            advance_frame_and_dispatch();
            return;
        }

        case FighterAirHitHeavyFall: {
            if (sequence_index == 1 && velocity_y < 2.0f) {
                next_sequence_block();
                return;
            }
            velocity_y = static_cast<float>(velocity_y - acceleration_y);

            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                publish_battle_layout_scalar(2.0f);
                dispatch_indexed_event_member(SystemSoundImpact);
                return;
            }
            if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 1.0);
                if (velocity_x > 0.0f)
                    velocity_x = 0.0f;
                if (contact_was_nonprojectile)
                    outgoing_push_x = velocity_x;
            }
            advance_frame_and_dispatch();
            return;
        }

        case FighterAirHitBlownBack: {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                publish_battle_layout_scalar(5.0f);
                dispatch_indexed_event_member(SystemSoundImpact);
                return;
            }
            advance_frame_and_dispatch();
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                if (knockdown_effect_spawned == 0) {
                    knockdown_effect_spawned = 1;
                    spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                        static_cast<unsigned char>(facing), 1, 0, 0);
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
            work_short_0 = static_cast<short>(work_short_0 - 1);
            if (work_short_0 < 0)
                work_short_0 = 0;
            if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 2.5);
                if (velocity_x > 0.0f)
                    velocity_x = 0.0f;
                if (contact_was_nonprojectile)
                    outgoing_push_x = static_cast<float>(work_short_0 * -2.0);
            }
            return;
        }

        case FighterAirHitLaunchedWallBounce: {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);

            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                publish_battle_layout_scalar(2.0f);
                dispatch_indexed_event_member(SystemSoundImpact);
                return;
            }
            advance_frame_and_dispatch();
            return;
        }

        case FighterAirHitBlownBackWallBounce: {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                publish_battle_layout_scalar(5.0f);
                dispatch_indexed_event_member(SystemSoundImpact);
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
            advance_frame_and_dispatch();
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                if (knockdown_effect_spawned == 0) {
                    knockdown_effect_spawned = 1;
                    spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                        static_cast<unsigned char>(facing), 1, 0, 0);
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
                rotation_z = static_cast<float>(rotation_z - 30.0);
            velocity_y = static_cast<float>(velocity_y - acceleration_y);

            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                dispatch_indexed_event_member(SystemSoundImpact);
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                rotation_z = 0.0f;
                publish_battle_layout_scalar(4.0f);
                reset_transform();
                return;
            }
            advance_frame_and_dispatch();
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                facing = static_cast<signed char>(-facing);
                velocity_x = -3.0f;
                velocity_y = 10.0f;
                acceleration_y = 0.5f;
                if (knockdown_effect_spawned == 0) {
                    knockdown_effect_spawned = 1;
                    spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                        static_cast<unsigned char>(facing), 1, 0, 0);
                }
            }
            return;
        }

        case FighterAirHitSpinning: {
            rotation_z = static_cast<float>(rotation_z - 30.0);
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                dispatch_indexed_event_member(SystemSoundImpact);
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                rotation_z = 0.0f;
                publish_battle_layout_scalar(2.0f);
                reset_transform();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            advance_frame_and_dispatch();
            return;
        }

        case FighterWallBounce: {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);

            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                dispatch_indexed_event_member(SystemSoundImpact);
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                publish_battle_layout_scalar(2.0f);
                return;
            }
            advance_frame_and_dispatch();
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                facing = static_cast<signed char>(-facing);
                velocity_x = -5.0f;
                velocity_y = 3.0f;
                acceleration_y = 0.5f;
                if (knockdown_effect_spawned == 0) {
                    knockdown_effect_spawned = 1;
                    spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                        static_cast<unsigned char>(facing), 1, 0, 0);
                }
            }
            return;
        }

        case FighterAirHitBlownBackGroundBounce:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
            work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundBounce);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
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
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 2.5);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (contact_was_nonprojectile)
                outgoing_push_x = static_cast<float>(work_short_0 * -2.0);
        }
        return;
        case FighterGroundBounce:
        if (sequence_index > 0) {
            rotation_z = static_cast<float>(rotation_z - 40.0);
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterGroundImpact);
                rotation_z = 0.0f;
                publish_battle_layout_scalar(2.0f);
                reset_transform();
                dispatch_indexed_event_member(SystemSoundImpact);
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = static_cast<float>(work_short_0 * static_cast<double>(0.0025f));
            velocity_y = static_cast<float>(static_cast<float>(-static_cast<int>(work_short_1)) * static_cast<double>(0.0025f));
            acceleration_y = 0.25f;
            default_center_x = 0;
            default_center_y = static_cast<short>(reimu_center_height);
            center_x = static_cast<float>(default_center_x);
            center_y = static_cast<float>(default_center_y);
        }
        return;
        case FighterAirGuardCrush:
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
            work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterGroundImpact);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            return;
        }
        if (work_short_0 > 0)
            --work_short_0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 1.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (contact_was_nonprojectile)
                outgoing_push_x = static_cast<float>(work_short_0 * -2.0);
        }
        advance_frame_and_dispatch();
        return;
        case FighterGetUpForward:
        landing_sequence = 2;
        if ((sequence_index == 0 && frame_index <= 2)
                || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(landing_sequence);
            return;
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
        if (sequence_index == 2 && frame_index == 4
                && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0
                && frame_index == 3 && frame_timer == 0) {
            velocity_y = 4.5f;
            velocity_x = 12.5f;
            acceleration_y = 0.35f;
        }
        return;
        case FighterGetUpBack:
        landing_sequence = 2;
        if ((sequence_index == 0 && frame_index <= 2)
                || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(landing_sequence);
            return;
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
        if (sequence_index == 2 && frame_index == 4
                && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0
                && frame_index == 3 && frame_timer == 0) {
            velocity_y = 4.5f;
            velocity_x = -12.5f;
            acceleration_y = 0.35f;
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
        if (sequence_index == 2 && frame_index == 2
                && frame_timer == 0) {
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
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 8.0f)
                velocity_x = 8.0f;
        }
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                const double x_base = static_cast<double>(position_x) + 50.0;
                emit_effect(CommonEffectDashLineAlternate,
                    static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                    static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                    static_cast<unsigned char>(facing), 1);
            }
            if (input_vertical < 0) {
                if (static_cast<int>(static_cast<unsigned int>(facing)
                        * static_cast<unsigned int>(input_horizontal)) > 0) {
                    set_action(FighterDashHighJumpForward);
                    return;
                }
                set_action(FighterDashHighJump);
                return;
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if ((static_cast<int>(static_cast<unsigned int>(facing)
                    * static_cast<unsigned int>(input_horizontal)) <= 0 && work_short_0 > 5)
                    || work_short_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 15.5f;
            const float effect_y = static_cast<float>(position_y + 80.0);
            const float effect_x = static_cast<float>(facing * 80 + position_x);
            emit_effect(CommonEffectDashRing, effect_x, effect_y, static_cast<unsigned char>(facing), 1);
            emit_effect(CommonEffectDashBurst, position_x, static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
        case FighterGroundDashBack:
        landing_sequence = 3;
        if (sequence_index == 0 || sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y = static_cast<float>(velocity_y - 0.5);
        if (sequence_index == 3) {
            velocity_x = static_cast<float>(velocity_x + 3.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < landing_sequence) {
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            position_y = stage_surface_height_at_x(this);
            select_sequence(landing_sequence);
            return;
        }
        else {
            if (advance_frame_and_dispatch()) {
                set_action(FighterStand);
                velocity_x = 0.0f;
                return;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                velocity_x = -14.0f;
                velocity_y = 4.0f;
                const float effect_y = static_cast<float>(position_y + 80.0);
                emit_fighter_effect_byte_direction(125, position_x, effect_y,
                    static_cast<unsigned char>(-facing), 1);
                emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 80.0),
                    static_cast<unsigned char>(-facing), 1);
                dispatch_indexed_event_member(SystemSoundDash);
            }
            return;
        }
        case FighterAirDashForward:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        advance_frame_and_dispatch();
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            work_short_0 = 0;
            velocity_x = 10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = static_cast<float>(position_y + 110.0);
            const float effect_x = static_cast<float>(facing * 80 + position_x);
            emit_fighter_effect_byte_direction(125, effect_x, effect_y,
                static_cast<unsigned char>(facing), 1);
            emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 110.0),
                static_cast<unsigned char>(facing), 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
        case FighterAirDashBack:
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 0) {
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = static_cast<float>(position_y + 120.0);
            emit_fighter_effect_byte_direction(125, position_x, effect_y, static_cast<unsigned char>(-facing), 1);
            emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing), 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
        case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x = static_cast<float>(velocity_x - 0.75);
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;

// Shared source fragment; include only within the matching staging context.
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLine,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 20.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = -8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLine,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 3.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }

        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 9.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case FighterFlight: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
            if (sequence_index == 1)
                dispatch_indexed_event_member(SystemSoundDash);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            set_action(FighterFall);
            return;
        }
        if (input_vertical > 0) {
            if (input_horizontal * facing > 0)
                work_short_1 = -45;
            else if (input_horizontal * facing < 0)
                work_short_1 = -135;
            else
                work_short_1 = -90;
        } else if (input_vertical < 0) {
            if (input_horizontal * facing > 0)
                work_short_1 = 45;
            else if (input_horizontal * facing < 0)
                work_short_1 = 135;
            else
                work_short_1 = 90;
        } else {
            if (input_horizontal * facing > 0)
                work_short_1 = 0;
            else if (input_horizontal * facing < 0)
                work_short_1 = 180;
        }
        if (sequence_index == 5 || sequence_index == 6)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (sequence_index > 0 && sequence_index < 5) {
            work_short_3 = static_cast<short>(work_short_3 + 1);
            work_short_2 = static_cast<short>(work_short_1 - static_cast<short>(static_cast<int>(work_float_1)));
            if (work_short_2 > 180)
                work_short_2 = static_cast<short>(work_short_2 - 360);
            if (work_short_2 < -180)
                work_short_2 = static_cast<short>(work_short_2 + 360);
            if (work_short_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    work_float_1 = static_cast<float>(work_float_1 + 3.0);
                else
                    work_float_1 = static_cast<float>(work_float_1 + 1.0);
            }
            if (work_short_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    work_float_1 = static_cast<float>(work_float_1 - 3.0);
                else
                    work_float_1 = static_cast<float>(work_float_1 - 1.0);
            }
            velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(work_float_1) * work_float_0);
            velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(work_float_1) * work_float_0);
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            work_float_0 = static_cast<float>(work_float_0 + static_cast<double>(0.3f));
            if (work_float_0 > 10.0f)
                work_float_0 = 10.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(5, 1);
            else
                consume_spirit(10, 1);
            rotation_z = -work_float_1;
            if (velocity_x < 0.0f)
                rotation_z = static_cast<float>(180.0 - work_float_1);
            if (velocity_x < 0.0f && sequence_index == 1)
                select_sequence(3);
            if (velocity_x >= 0.0f && sequence_index == 3)
                select_sequence(1);
            if (velocity_x < 0.0f && sequence_index == 2)
                select_sequence(4);
            if (velocity_x >= 0.0f && sequence_index == 4)
                select_sequence(2);
            if (sequence_time % 5 == 1) {
                emit_effect(CommonEffectDashRing,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(work_float_1) * 100.0 * facing + position_x),
                    static_cast<float>((lookup_orientation_sine_quantized_abs(work_float_1) * 100.0 + position_y) + 100.0),
                    static_cast<unsigned char>(facing), 1);
            }
            if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                reset_transform();
                if (sequence_index == 1 || sequence_index == 2) {
                    if (facing == 1) {
                        if (position_x > attack_state.opponent->position_x) {
                            facing = static_cast<signed char>(-facing);
                            velocity_x = -velocity_x;
                            select_sequence(6);
                        } else {
                            select_sequence(5);
                        }
                    } else {
                        if (position_x < attack_state.opponent->position_x) {
                            facing = static_cast<signed char>(-facing);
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
                            facing = static_cast<signed char>(-facing);
                            velocity_x = -velocity_x;
                            select_sequence(5);
                        } else {
                            select_sequence(6);
                        }
                    } else {
                        if (position_x < attack_state.opponent->position_x) {
                            facing = static_cast<signed char>(-facing);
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
            velocity_x = static_cast<float>(velocity_x - 0.75);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 0.75);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLine,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 20.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLine,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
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
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLine,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = -8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                const double x_base = static_cast<double>(position_x) + 50.0;
                emit_effect(CommonEffectDashLineAlternate,
                    static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                    static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                    static_cast<unsigned char>(facing), 1);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
            const int directed_input = static_cast<int>(static_cast<unsigned int>(facing)
                * static_cast<unsigned int>(input_horizontal));
            if ((directed_input <= 0 && work_short_0 > 12) || work_short_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 7.5f;
            work_short_0 = static_cast<short>(work_short_0 + 1);
            const float effect_y = static_cast<float>(position_y + 80.0);
            const float effect_x = static_cast<float>(facing * 80 + position_x);
            emit_effect(CommonEffectDashRing, effect_x, effect_y, static_cast<unsigned char>(facing), 1);
            emit_effect(CommonEffectDashBurst, position_x, static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
        case FighterGroundBorderEscapeBack:
        landing_sequence = 3;
        if (sequence_index == 0 || sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y = static_cast<float>(velocity_y - 0.5);
        if (sequence_index == 3) {
            velocity_x = static_cast<float>(velocity_x + 2.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < landing_sequence) {
            velocity_y = 0.0f;
            position_y = stage_surface_height_at_x(this);
                select_sequence(landing_sequence);
                return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1 && work_short_0 == 0) {
            work_short_0 = 1;
            velocity_x = -14.0f;
            velocity_y = 4.0f;
            const float effect_y = static_cast<float>(position_y + 80.0);
            emit_fighter_effect_byte_direction(125, position_x, effect_y, static_cast<unsigned char>(-facing), 1);
            emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(-facing), 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
        case FighterAirBorderEscapeBack:
        if (sequence_index >= 1)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 2 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(CommonEffectDashLineAlternate,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = static_cast<float>(position_y + 120.0);
            const float effect_x = position_x;
            emit_fighter_effect_byte_direction(125, effect_x, effect_y,
                static_cast<unsigned char>(-facing), 1);
            emit_fighter_effect_byte_direction(126, position_x,
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing), 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
        case FighterAirBorderEscapeForward:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (!static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index == 2 && sequence_time % 5 == 0) {
                const double x_base = static_cast<double>(position_x) + 50.0;
                emit_effect(CommonEffectDashLineAlternate,
                    static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                    static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                    static_cast<unsigned char>(facing), 1);
            }
            if (advance_frame_and_dispatch())
                set_action(FighterFall);
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                work_short_0 = 0;
                velocity_x = 10.0f;
                velocity_y = 4.0f;
                acceleration_y = 0.45f;
                const float effect_y = static_cast<float>(position_y + 110.0);
                const float effect_x = static_cast<float>(facing * 80 + position_x);
                emit_fighter_effect_byte_direction(125, effect_x, effect_y,
                    static_cast<unsigned char>(facing), 1);
                emit_fighter_effect_byte_direction(126, position_x,
                    static_cast<float>(position_y + 110.0),
                    static_cast<unsigned char>(facing), 1);
                dispatch_indexed_event_member(SystemSoundDash);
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
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            if (frame_timer == 0 && frame_index == 3) {
                dispatch_indexed_event_member(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }
            return;
        }
    }
reimu_action_300_320_event_gate:
    if (frame_timer == 0 && frame_index == 3) {
        dispatch_indexed_event_member(SystemSoundSwingLight);
        carry_dash_momentum = 0;
    }
    return;

// Shared source fragment for the first middle-table group; no function boundary.
        case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum != 0) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (frame_index > 4) {
            velocity_x = static_cast<float>(velocity_x - 1.5);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 4) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            velocity_x = 5.0f;
            carry_dash_momentum = 0;
        }
        return;
        case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index < 4 && input_a == 0)
            work_flag_0 = 0;
        if (velocity_x > 0.0f)
            velocity_x = static_cast<float>(velocity_x - 1.5);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1)
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3) {
                if (work_flag_0 == 1) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave,
                        static_cast<float>(static_cast<float>(facing * 40) + position_x),
                        static_cast<float>(position_y + 70.0),
                        static_cast<unsigned char>(facing), 1);
                    return;
                }
                velocity_x = 20.0f;
            }
            if (frame_timer == 0 && frame_index == 4) {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                const float parameters[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(ReimuObjectMelee,
                    static_cast<float>(static_cast<float>(facing * 130) + position_x),
                    static_cast<float>(position_y + 80.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
            }
        }
        if (sequence_index == 1 && frame_timer == 0) {
            if (frame_index == 1)
                velocity_x = 20.0f;
            if (frame_timer == 0 && frame_index == 1) {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                const float parameters[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(ReimuObjectMelee,
                    static_cast<float>(static_cast<float>(facing * 130) + position_x),
                    static_cast<float>(position_y + 80.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
            }
        }
        return;
        case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (static_cast<signed char>(carry_dash_momentum) > 0) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.6f));
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (frame_timer == 0 && frame_index < 12)
            attack_state.collision_result = 0;
        if (frame_timer == 0 && frame_index == 3)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        if (frame_timer == 0 && frame_index == 5)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        if (frame_timer == 0 && frame_index == 7)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        if (frame_timer == 0 && frame_index == 9)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
        case FighterAttack3A:
        if (sequence_index == 0 || sequence_index == 2
                || sequence_index == 5 || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (input_a == 0)
            work_flag_0 = 0;
        if (sequence_index == 1) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
            }
        }
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 1.5);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 4) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            }
        }
        if (sequence_index == 5 && sequence_time >= 12) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 6) {
            velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (velocity_x > 14.0f)
            velocity_x = static_cast<float>(velocity_x - 0.5);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (work_flag_0 == 1) {
                select_sequence(3);
                emit_effect(CommonEffectShockwave, static_cast<float>(position_x + 0.0),
                    static_cast<float>(position_y + 50.0),
                    static_cast<unsigned char>(facing), 1);
                return;
            }
            carry_dash_momentum = 0;
            dispatch_indexed_event_member(SystemSoundSwingMedium);
            velocity_x = 10.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.75f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 3) {
            set_action(FighterStand);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4) {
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
            velocity_x = static_cast<float>(velocity_x - 1.0);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 3)
            velocity_x = 10.0f;
        if (frame_timer == 0 && frame_index == 4)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
        case FighterAirAttackA:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (sequence_index == 0
                && frame_index == 1 && frame_timer == 0) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            const float parameters[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(ReimuObjectMelee,
                static_cast<float>(static_cast<float>(facing * 150) + position_x),
                static_cast<float>(position_y + 65.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
        }

        return;
        case FighterAirAttack6A:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (frame_index > 2) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            velocity_x = 15.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.35f;
        }

        return;
        case FighterAirAttack2A:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }

        if (advance_frame_and_dispatch())
            set_action(FighterFall);

        {
            if (frame_timer == 0 && frame_index == 4) {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                const float parameters[3] = {0.0f, 0.0f, 5.0f};
                spawn_owned_object_via_manager(ReimuObjectMelee, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, parameters, 3);
            }
            if (sequence_index == 1 && sequence_time > 10)
                next_sequence_block();
        }
        return;
        case FighterAirAttack8A:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }

        if (advance_frame_and_dispatch())
            set_action(FighterFall);

        if (frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            velocity_x = 5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.9f;
        }
        return;
        case FighterAirDiveAttack:
        if (attack_state.collision_result != 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_short_0 > 5) {
                attack_state.collision_result = 0;
                work_short_0 = 0;
            }
        }
        if (sequence_index == 1) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y * 0.5);
            rotation_z = static_cast<float>(rotation_z + 40.0);
            if (sequence_time % 15 == 0)
                dispatch_indexed_event_member(SystemSoundSwingLight);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                rotation_z = 0.0f;
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
        case FighterAttackAA: {
        resolve_stage_surface_landing_transition();
        reimu_directional_result = try_directional_high_jump(0);
        if (reimu_directional_result)
            return;
        if (carry_dash_momentum == reimu_directional_result)
            goto reimu_action_320_advance;
        velocity_x = static_cast<float>(velocity_x - 0.5);
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
reimu_action_320_advance:
        if (advance_frame_and_dispatch())
            set_action(FighterStand);

        goto reimu_action_300_320_event_gate;
    }
        case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 1) {
            velocity_x = static_cast<float>(velocity_x - 2.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingMedium);
            carry_dash_momentum = 0;
        }
        return;
        case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (velocity_x > 0.0f)
            velocity_x = static_cast<float>(velocity_x - 0.75);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1)
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3)
                velocity_x = 17.5f;
            if (frame_timer == 0 && frame_index == 5)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
        return;

// Shared middle-table statements; not an original callable boundary.
        case FighterShotB: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 114;
                    const double y_offset = 96.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    charge_card_gauge(10);
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 114;
                    const double y_offset = 96.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    charge_card_gauge(10);
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(ReimuObjectShotB,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave,
                static_cast<float>(static_cast<float>(facing * 65) + position_x),
                static_cast<float>(position_y + (55.0)),
                static_cast<unsigned char>(facing), 1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = -30;
            const short upper = 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = -30;
            const short upper = 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (20)) {
            next_sequence_block();
        }
        return;
    }
        case FighterShot6B: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    charge_card_gauge(10);
                    const int x_offset = 90;
                    const double y_offset = 158.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    charge_card_gauge(10);
                    const int x_offset = 90;
                    const double y_offset = 158.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(ReimuObjectShotB,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave,
                static_cast<float>(static_cast<float>(facing * 65) + position_x),
                static_cast<float>(position_y + (55.0)),
                static_cast<unsigned char>(facing), 1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = -60;
            const short upper = -40;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = -60;
            const short upper = -40;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (20)) {
            next_sequence_block();
        }
        return;
    }
        case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_short_4 != 0 && work_short_0 % 3 == 1 && work_short_1 < 5)
                work_short_1 = static_cast<short>(work_short_1 + 1);
        }
        if (sequence_index == 2 && sequence_time > 10) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
            float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShot2B,
                static_cast<float>(static_cast<float>(facing * 94) + position_x),
                position_y, static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[2] = 1.0f;
            spawn_owned_object_via_manager(ReimuObjectShot2B,
                static_cast<float>(static_cast<float>(facing * 94) + position_x),
                position_y, static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(1);
            consume_spirit(200, 45);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(FighterCrouch);
        return;
        case FighterAirShotB: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                    && sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 83;
                    const double y_offset = 117.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 83;
                    const double y_offset = 117.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(ReimuObjectShotB,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave,
                static_cast<float>(position_x - static_cast<float>(facing * 35)),
                static_cast<float>(position_y + (135.0)),
                static_cast<unsigned char>(facing), 1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = -30;
            const short upper = 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(FighterFall);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = -30;
            const short upper = 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (28)) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        return;
    }
        case FighterAirShot2B: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                    && sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 67;
                    const double y_offset = 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectShotB,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    const int x_offset = 67;
                    const double y_offset = 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(ReimuObjectShotB,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            emit_effect(CommonEffectShockwave,
                static_cast<float>(position_x - static_cast<float>(facing * 35)),
                static_cast<float>(position_y + (135.0)),
                static_cast<unsigned char>(facing), 1);
            select_sequence(4);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 40;
            const short upper = 60;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(FighterFall);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 40;
            const short upper = 60;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (28)) {
            next_sequence_block();
            acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        return;
    }
        case FighterDashShotB:
        if (sequence_index == 1 || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index == 2) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                acceleration_y = 0.0f;
                velocity_y = 0.0f;
                next_sequence_block();
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            }
        }
        if (sequence_index == 1 && sequence_time > 10)
            next_sequence_block();
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            velocity_y = 3.5f;
            acceleration_y = 0.75f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1)
            dispatch_indexed_event_member(SystemSoundSwingMedium);
        return;

// Middle shot/movement source, included directly in the staged root method.
        case FighterShotC: {
        resolve_stage_surface_landing_transition();
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index != 0)
            goto reimu_action410_after_frame_gates;
        register unsigned short frame_timer_value = frame_timer;
        switch (frame_timer_value) {
        case 0:
            break;
        default:
            goto reimu_action410_frame3_done;
        }
        if (frame_index != (6))
            goto reimu_action410_frame3_done;
        if (work_flag_0 != static_cast<unsigned char>(frame_timer_value)) {
            register int frame3_direction =
                static_cast<unsigned char>(facing);
            emit_effect(CommonEffectShockwave,
                static_cast<float>(static_cast<float>(
                    static_cast<signed char>(frame3_direction) * 67) + position_x),
                static_cast<float>(position_y + 57.0), frame3_direction, 1);
            typedef unsigned char (__thiscall *Action410EffectNextSequenceSlot)(Character *);
            register void **action_vtable = *reinterpret_cast<void ***>(this);
            register Action410EffectNextSequenceSlot action_slot =
                reinterpret_cast<Action410EffectNextSequenceSlot>(action_vtable[5]);
            action_slot(this);
            return;
        }
reimu_action410_frame3_done:
        if (frame_timer_value == 0 && frame_index == (8)) {
                const float delta_x = static_cast<float>(
                    (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
                const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
                work_short_2 = static_cast<short>(-angle);
                if (work_short_2 < -10)
                    work_short_2 = -10;
                if (work_short_2 > 10)
                    work_short_2 = 10;
                dispatch_character_wave_handle(2);
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 0.0f};
                charge_card_gauge(50);
                spawn_owned_object_via_manager(ReimuObjectShotC,
                    static_cast<float>(static_cast<float>(facing * (48)) + position_x),
                    static_cast<float>(position_y + (100.0)),
                    static_cast<unsigned char>(facing), 1, parameters, 4);
        }
reimu_action410_after_frame_gates:
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (2)) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            if (work_short_2 < -10)
                work_short_2 = -10;
            if (work_short_2 > 10)
                work_short_2 = 10;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 1.0f};
            charge_card_gauge(50);
            spawn_owned_object_via_manager(ReimuObjectShotC,
                static_cast<float>(static_cast<float>(facing * (48)) + position_x),
                static_cast<float>(position_y + (100.0)),
                static_cast<unsigned char>(facing), 1, parameters, 4);
        }
        return;
    }
        case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 3) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0 && frame_index == 5 && frame_timer == 0) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShot2C, position_x, position_y,
                static_cast<unsigned char>(facing), -1, parameters, 3);
            parameters[2] = 1.0f;
            spawn_owned_object_via_manager(ReimuObjectShot2C, position_x, position_y,
                static_cast<unsigned char>(facing), -1, parameters, 3);
        }
        if (sequence_index == 1 && sequence_time > 20)
            next_sequence_block();
        return;
        case FighterAirShotC: {
        frame_threshold = 4;
        landing_sequence = 3;
        if (sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (((sequence_index == 0 && frame_index >= 8)
                || (sequence_index == 2 && frame_index >= frame_threshold))) {
            acceleration_y = 0.6f;
            velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(landing_sequence);
                return;
            }
        }
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1)
            goto reimu_action414_set_action9_exit;
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 3) {
reimu_action414_set_action9_exit:
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == (frame_threshold) && work_flag_0 != 0) {
                register int frame3_direction =
                    static_cast<unsigned char>(facing);
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(
                        static_cast<signed char>(frame3_direction) * 62) + position_x),
                    static_cast<float>(position_y + 108.0), frame3_direction, 1);
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == (5)) {
                charge_card_gauge(50);
                const float delta_x = static_cast<float>(
                    (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
                const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
                work_short_2 = static_cast<short>(-angle);
                if (work_short_2 < -10)
                    work_short_2 = -10;
                if (work_short_2 > 10)
                    work_short_2 = 10;
                dispatch_character_wave_handle(2);
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectShotC,
                    static_cast<float>(static_cast<float>(facing * (62)) + position_x),
                    static_cast<float>(position_y + (108.0)),
                    static_cast<unsigned char>(facing), 1, parameters, frame_threshold);
            }
        }
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (1)) {
            charge_card_gauge(50);
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            if (work_short_2 < -10)
                work_short_2 = -10;
            if (work_short_2 > 10)
                work_short_2 = 10;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShotC,
                static_cast<float>(static_cast<float>(facing * (62)) + position_x),
                static_cast<float>(position_y + (108.0)),
                static_cast<unsigned char>(facing), 1, parameters, frame_threshold);
        }
        return;
    }
        case FighterAirShot2C: {
        frame_threshold = 4;
        landing_sequence = 3;
        if (sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index >= frame_threshold)
            goto reimu_action416_gravity_frame_threshold;
        if (sequence_index == 2 && frame_index >= 1)
            goto reimu_action416_gravity;
reimu_action416_common:
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1)
            goto reimu_shot_action9_exit;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 3)
            goto reimu_shot_action9_exit;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 3 && work_flag_0 != 0) {
                register int frame3_direction =
                    static_cast<unsigned char>(facing);
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(
                        static_cast<signed char>(frame3_direction) * 14) + position_x),
                    static_cast<float>(position_y + 197.0), frame3_direction, 1);
                next_sequence_block();
                return;
            }
            goto reimu_action416_frame_threshold_check;
        }
        goto reimu_action416_after_frame_threshold;
reimu_action416_frame_threshold_check:
        if (frame_timer == 0 && frame_index == frame_threshold) {
            velocity_x = -5.0f;
            velocity_y = 6.5f;
            acceleration_y = 0.6f;
            work_float_2 = 45.0f;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const float parameters[4] = {work_float_2, 10.0f, 1.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShotC,
                static_cast<float>(static_cast<float>(facing * 55) + position_x),
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1, parameters, frame_threshold);
        }
reimu_action416_after_frame_threshold:
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            velocity_x = -5.0f;
            velocity_y = 6.5f;
            acceleration_y = 0.6f;
            work_float_2 = 45.0f;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const float parameters[4] = {work_float_2, 10.0f, 1.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShotC,
                static_cast<float>(static_cast<float>(facing * 55) + position_x),
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1, parameters, frame_threshold);
        }
        return;
reimu_action416_gravity_frame_threshold:
reimu_action416_gravity:
        acceleration_y = 0.6f;
        velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        goto reimu_action416_common;
    }
        case FighterDashShotC:
        if ((sequence_index == 0 && frame_index <= 2) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < 2) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(2);
        }
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 2.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_y = 10.0f;
            acceleration_y = 0.85f;
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        return;

// Twelve physical500-family bodies and their shared charge/landing exits.
        case ReimuSkillHakureiAmulet: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && (input_b) == 0)
            work_flag_0 = 0;
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillHakureiAmulet + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && (input_c) == 0)
            work_flag_0 = 0;
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillHakureiAmulet + SkillAirborne: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && (input_b) == 0)
            work_flag_0 = 0;
        if (sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (1)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(position_x - static_cast<float>(facing * 35)),
                    static_cast<float>(position_y + (135.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillHakureiAmulet + SkillAirborneStrong: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index <= 1 && (input_c) == 0)
            work_flag_0 = 0;
        if (sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (1)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(ReimuObjectHakureiAmulet,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(position_x - static_cast<float>(facing * 35)),
                    static_cast<float>(position_y + (135.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillYoukaiBuster: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index <= 1 && (input_b) == 0)
            work_flag_0 = 0;
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillYoukaiBuster + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index <= 1 && (input_c) == 0)
            work_flag_0 = 0;
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillYoukaiBuster + SkillAirborne: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        frame_one = 1;
        if (sequence_index <= frame_one && (input_b) == 0)
            work_flag_0 = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (frame_one)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(position_x - static_cast<float>(facing * 35)),
                    static_cast<float>(position_y + (135.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillYoukaiBuster + SkillAirborneStrong: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        frame_one = 1;
        if (sequence_index <= frame_one && (input_c) == 0)
            work_flag_0 = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (frame_one)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(4);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(position_x - static_cast<float>(facing * 35)),
                    static_cast<float>(position_y + (135.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillSpreadAmulet: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (sequence_index <= 1 && (input_b) == 0)
            work_flag_0 = 0;
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(20);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillSpreadAmulet + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (sequence_index <= 1 && (input_c) == 0)
            work_flag_0 = 0;
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(20);
            const int x_offset = 114;
            const double y_offset = 96.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillSpreadAmulet + SkillAirborne: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        frame_one = 1;
        if (sequence_index <= frame_one && (input_b) == 0)
            work_flag_0 = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (frame_one)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(20);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(position_x - static_cast<float>(facing * 35)),
                    static_cast<float>(position_y + (135.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillSpreadAmulet + SkillAirborneStrong: {
        frame_threshold = 5;
        if (sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        frame_one = 1;
        if (sequence_index <= frame_one && (input_c) == 0)
            work_flag_0 = 0;
        if (sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (frame_one)) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(20);
            const int x_offset = 50;
            const double y_offset = 108.0;
            {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectSpreadAmulet,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(CommonEffectShockwave,
                    static_cast<float>(position_x - static_cast<float>(facing * 35)),
                    static_cast<float>(position_y + (135.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case ReimuSkillKeiseijin: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            const int x_offset = 114;
            const double y_offset = 96.0;
            float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(135.0f, 135.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(37825.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-135.0f, 135.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-115.0f, 225.0f);
            shot_speed = static_cast<float>(sqrt_float_value(65025.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(115.0f, 225.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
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
            float parameters[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(135.0f, 330.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(128500.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-135.0f, 330.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-115.0f, 420.0f);
            shot_speed = static_cast<float>(sqrt_float_value(190800.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(115.0f, 420.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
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
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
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
            float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(135.0f, 135.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(37825.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-135.0f, 135.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-115.0f, 225.0f);
            shot_speed = static_cast<float>(sqrt_float_value(65025.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(115.0f, 225.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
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
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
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
            float parameters[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(135.0f, 330.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(128500.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-135.0f, 330.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(-115.0f, 420.0f);
            shot_speed = static_cast<float>(sqrt_float_value(190800.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            parameters[0] = atan2_degrees(115.0f, 420.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(ReimuObjectKeiseijin,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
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
        if ((sequence_index == 1 && sequence_time > 10)
                || (sequence_index == 2 && sequence_time > 50)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float parameters[3];
            {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 0.0f;
                spawn_owned_object_via_manager(ReimuObjectKeibakujin,
                    static_cast<float>(attack_state.opponent->position_x - static_cast<float>(facing * 50)),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                spawn_owned_object_via_manager(ReimuObjectKeibakujin,
                    static_cast<float>(static_cast<float>(facing * 50) + attack_state.opponent->position_x),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(-facing), 1, parameters, 3);
            }
            if (skill_levels[5] >= 4) {
                parameters[0] = 90.0f;
                parameters[1] = 30.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 50.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                parameters[0] = -90.0f;
                spawn_owned_object_via_manager(ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 150.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
            }
            dispatch_character_wave_handle(5);
        }
        return;
        case ReimuSkillKeibakujin + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ((sequence_index == 1 && sequence_time > 10)
                || (sequence_index == 2 && sequence_time > 50)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float parameters[3];
            {
                parameters[0] = 90.0f;
                parameters[1] = 30.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 50.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                parameters[0] = -90.0f;
                spawn_owned_object_via_manager(ReimuObjectKeibakujin, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 150.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
            }
            if (skill_levels[5] >= 4) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 0.0f;
                spawn_owned_object_via_manager(ReimuObjectKeibakujin,
                    static_cast<float>(attack_state.opponent->position_x - static_cast<float>(facing * 50)),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                spawn_owned_object_via_manager(ReimuObjectKeibakujin,
                    static_cast<float>(static_cast<float>(facing * 50) + attack_state.opponent->position_x),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(-facing), 1, parameters, 3);
            }
            dispatch_character_wave_handle(5);
        }
        return;
        case ReimuSkillJoochijin:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 1 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float parameters[3] = {0.0f, 0.0f,
                0.0f};
            spawn_owned_object_via_manager(ReimuObjectJoochijin,
                static_cast<float>(static_cast<float>(facing * (10)) + position_x),
                static_cast<float>(position_y - 10.0),
                static_cast<unsigned char>(facing), -1, parameters, 3);
            dispatch_character_wave_handle(15);
        }
        return;

// Mid-table disappearance, movement and fan trajectories; no callable boundary.
        case ReimuSkillJoochijin + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 1 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            const float parameters[3] = {0.0f, 20.0f,
                9.0f};
            spawn_owned_object_via_manager(ReimuObjectJoochijin,
                static_cast<float>(static_cast<float>(facing * (50)) + position_x),
                static_cast<float>(position_y - 10.0),
                static_cast<unsigned char>(facing), -1, parameters, 3);
            dispatch_character_wave_handle(15);
        }
        return;

// Mid-table disappearance, movement and fan trajectories; no callable boundary.
        case ReimuSkillAkuuketsu: {
        if ((sequence_index == 4))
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
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            if (frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (frame_index < 7)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.7f));
        }
        if (sequence_index == 3
                && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            next_sequence_block();
            return;
        }

        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(attack_state.opponent->position_x - facing * 180);
                position_y = 200.0f;
                velocity_x = 6.0f;
                velocity_y = 8.0f;
                dispatch_character_wave_handle(6);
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
        if (((sequence_index == 3 || sequence_index == 4 || sequence_index == 5)))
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
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            velocity_y = static_cast<float>(velocity_y - 1.0);
            {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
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
                    work_short_2 = static_cast<short>(work_short_2 + 1);
                    if (work_short_2 > 5) {
                        attack_state.collision_result = 0;
                        work_short_2 = 0;
                    }
                }
                if (sequence_time > 15) {
                    next_sequence_block();
                    attack_state.remaining_hits = 1;
                }
            }
            if (sequence_index == 4 && attack_state.collision_result != 0) {
                work_short_2 = static_cast<short>(work_short_2 + 1);
                if (work_short_2 > 5) {
                    attack_state.collision_result = 0;
                    work_short_2 = 0;
                }
            }
            if (sequence_index > 3) {
                velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.8f));
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(facing * 100 + position_x);
                position_y = 50.0f;
                velocity_x = 15.0f;
                velocity_y = 6.0f;
                dispatch_character_wave_handle(6);
                charge_card_gauge(50);
            }
        }
        return;
    }

// Shared550/551 body and direct560, ending before the high-table selector.
        case ReimuSkillFuumaAkuuketsu: {
        if ((sequence_index == 6))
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
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            if (frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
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
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_y = static_cast<float>(position_y + 100.0);
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = 5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(6);
                const float parameters[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), -1, parameters, 3);
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(14);
                charge_card_gauge(50);
                float parameters[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[6] >= 4 && i <= 4) {
                        parameters[0] = static_cast<float>(i * 9.0 + 34.5);
                        parameters[1] = 22.0f;
                        parameters[2] = 0.0f;
                        spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * static_cast<float>(facing * 50) + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 50.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    parameters[0] = static_cast<float>(i * 9.0 + 30.0);
                    parameters[1] = 25.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                            * static_cast<float>(facing * 50) + position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                            * 50.0 + position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 5) {
                set_action(FighterFall);
            }
        }
        return;
    }

// Shared550/551 body and direct560, ending before the high-table selector.
        case ReimuSkillFuumaAkuuketsu + SkillStrong: {
        if ((sequence_index == 6))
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
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            if (frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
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
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(position_x - facing * 320);
                position_y = static_cast<float>(position_y + 100.0);
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = -5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(6);
                const float parameters[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), -1, parameters, 3);
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(14);
                charge_card_gauge(50);
                float parameters[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[6] >= 4 && i <= 4) {
                        parameters[0] = static_cast<float>(35.5 - i * 9.0);
                        parameters[1] = 22.0f;
                        parameters[2] = 0.0f;
                        spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * static_cast<float>(facing * 50) + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 50.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    parameters[0] = static_cast<float>(40.0 - i * 9.0);
                    parameters[1] = 25.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                            * static_cast<float>(facing * 50) + position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                            * 50.0 + position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(ReimuObjectFuumaAkuuketsu, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 5) {
                goto reimu_shot_action9_exit;
                set_action(FighterFall);
            }
        }
        return;
    }

// Shared550/551 body and direct560, ending before the high-table selector.
    reimu_shot_action9_exit:
    set_action(FighterFall);
    return;
    case ReimuSkillSetsunaAkuuketsu: case ReimuSkillSetsunaAkuuketsu + SkillStrong:
        attack_state.skill_index = 10;
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2)
            velocity_x = -2.0f;
        switch (sequence_index) {
        case 0:
            resolve_stage_surface_landing_transition();
            if (attack_state.collision_result == th105::CollisionReversalContact) {
                attack_state.collision_result = 0;
                next_sequence_block();
                dispatch_character_wave_handle(18);
                return;
            }
            break;
        case 1:
            if (frame_timer % 3 == 0) {
                if (frame_timer <= 9) {
                    float parameters[4];
                    parameters[1] = 0.0f;
                    parameters[2] = 4.0f;
                    parameters[3] = 0.0f;
                    for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                        const unsigned int random = static_cast<unsigned int>(selector_random_roll(45));
                        parameters[0] = static_cast<float>(static_cast<double>(static_cast<float>(random)) + i * 45.0);
                        spawn_owned_object_via_manager(ReimuObjectSetsunaAkuuketsu,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(parameters[0])
                                * static_cast<float>(frame_timer * 20) * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(parameters[0])
                                * static_cast<float>(frame_timer * 20) + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 4);
                    }
                }
                if (frame_timer == 0) {
                    float parameters[4];
                    parameters[2] = 0.0f;
                    for (float sector = 0.0f; sector < 5.0f; sector += 1.0f) {
                        for (float layer = 0.0f; layer < 5.0f; layer += 1.0f) {
                            parameters[0] = static_cast<float>(sector * 72.0 - 90.0 + 162.0);
                            parameters[1] = static_cast<float>(layer * 18.0 + 8.0);
                            parameters[3] = static_cast<float>(layer + 30.0);
                            spawn_owned_object_via_manager(ReimuObjectSetsunaAkuuketsu,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(90.0 - sector * 72.0))
                                    * 250.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(90.0 - sector * 72.0))
                                    * 250.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 4);
                        }
                    }
                }
            }
            break;
        case 2: case 3:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                color_alpha = 255;
                return;
            }
            if (color_alpha < 245)
                color_alpha = static_cast<unsigned char>(color_alpha + 10);
            else
                color_alpha = 255;
            break;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            set_action(FighterStand);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            velocity_x = -200.0f;
            position_y = static_cast<float>(position_y + 100.0);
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
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < 3) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 3 && sequence_index == 0) {
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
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
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < 3) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 3 && sequence_index == 0) {
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 4.5f;
            velocity_y = 22.5f;
            acceleration_y = 0.75f;
        }
        return;
        case ReimuSkillShouchiShoutenkyaku: {
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 1
                || sequence_index == 2 || sequence_index == 3 || sequence_index == 6 || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if ((input_b) == 0)
            work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index < 1) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(1);
        }
        const double next_y = static_cast<double>(velocity_y) + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f
                && (sequence_index == 4 || sequence_index == 5 || sequence_index == 7)) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(6);
        }
        if (sequence_index == 1) {
            if (sequence_time >= 10 && work_flag_0 != 0) {
                next_sequence_block();
                return;
            }
            if (sequence_time > 25) {
                select_sequence(8);
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x = static_cast<float>(velocity_x - 0.25);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 7) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 8) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.4f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8) {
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
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 4
                && work_flag_0 != 0 && skill_levels[7] >= 4) {
            select_sequence(7);
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 7 && frame_timer == 0 && frame_index == 1) {
            const float parameters[3] = {-75.0f, 12.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku,
                static_cast<float>(static_cast<float>(facing * 85) + position_x),
                static_cast<float>(position_y + 117.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(10);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7)
            set_action(FighterStand);
        return;
    }
        case ReimuSkillShouchiShoutenkyaku + SkillStrong: {
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 1
                || sequence_index == 2 || sequence_index == 3 || sequence_index == 6 || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if ((input_c) == 0)
            work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index < 1) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(1);
        }
        const double next_y = static_cast<double>(velocity_y) + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f
                && (sequence_index == 4 || sequence_index == 5 || sequence_index == 7)) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(6);
        }
        if (sequence_index == 1) {
            if (sequence_time >= 10 && work_flag_0 != 0) {
                next_sequence_block();
                return;
            }
            if (sequence_time > 25) {
                select_sequence(8);
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x = static_cast<float>(velocity_x - 0.25);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 7) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 8) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.4f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8) {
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
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 4
                && work_flag_0 != 0 && skill_levels[7] >= 4) {
            select_sequence(7);
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 7 && frame_timer == 0 && frame_index == 1) {
            const float parameters[3] = {-75.0f, 12.0f, 1.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku,
                static_cast<float>(static_cast<float>(facing * 85) + position_x),
                static_cast<float>(position_y + 117.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(10);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7)
            set_action(FighterStand);
        return;
    }
        case ReimuSpellMusouMyouju: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int limit = 30;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 5;
        if (sequence_index == 1 && work_short_0 < count_limit && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float angle;
            angle = static_cast<float>((work_short_0 - 2) * 45);
            float parameters[3] = {angle, 0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(ReimuObjectMusouMyouju,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(6, static_cast<short>(30));
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 2, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case ReimuSpellMusouFuuin: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int limit = 60;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 10;
        if (sequence_index == 1 && work_short_0 < count_limit && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float angle;
            angle = static_cast<float>(work_short_0 * -36.0);
            float parameters[3] = {angle, 0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(ReimuObjectMusouFuuinA,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                spawn_owned_object_via_manager(ReimuObjectMusouFuuinB,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(6, static_cast<short>(60));
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 5, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case FighterSpellActionFirst + 2: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int limit = 45;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 14;
        if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1 && work_short_0 < count_limit) {
            dispatch_character_wave_handle(8);
            float angle;
            angle = static_cast<float>(static_cast<double>(static_cast<float>(mt19937_next_u32() % 70U)) - 35.0);
            float parameters[3] = {angle, 0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(ReimuObjectUnlistedSpell202,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 2, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case FighterSpellActionFirst + 4:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && sequence_time > (30))
                || (sequence_index == 2 && sequence_time > (30))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(
                CommonEffectSpellCall,
                static_cast<float>(
                    static_cast<float>(static_cast<signed char>(direction_bits) * 7) + position_x),
                static_cast<float>(position_y + 226.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 2, 60);
            advance_secondary_event_effect_cycle();
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float parameters[1] = {0.0f};
            {
                spawn_owned_object_via_manager(ReimuObjectUnlistedSpell204, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, parameters, 1);
            }
            dispatch_character_wave_handle(9);
        }
        return;

// Middle high-table families; no separate callable boundary.
        case FighterSpellActionFirst + 5:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && sequence_time > (30))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(
                CommonEffectSpellCall,
                static_cast<float>(
                    static_cast<float>(static_cast<signed char>(direction_bits) * 7) + position_x),
                static_cast<float>(position_y + 226.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 3, 60);
            advance_secondary_event_effect_cycle();
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float parameters[1] = {0.0f};
            {
                spawn_owned_object_via_manager(ReimuObjectUnlistedSpell205,
                    static_cast<float>(static_cast<float>(facing * 75) + position_x), position_y,
                    static_cast<unsigned char>(facing), 1, parameters, 1);
                spawn_owned_object_via_manager(ReimuObjectUnlistedSpell205,
                    static_cast<float>(position_x - static_cast<float>(facing * 75)), position_y,
                    static_cast<unsigned char>(-facing), 1, parameters, 1);
            }
            dispatch_character_wave_handle(9);
        }
        return;

// Middle high-table families; no separate callable boundary.
        case ReimuSpellHappouKibakujin:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && sequence_time > (90))
                || (sequence_index == 2 && sequence_time > (70))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(
                CommonEffectSpellCall,
                static_cast<float>(
                    static_cast<float>(static_cast<signed char>(direction_bits) * 7) + position_x),
                static_cast<float>(position_y + 226.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 4, 60);
            advance_secondary_event_effect_cycle();
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float parameters[1] = {0.0f};
            {
                spawn_owned_object_via_manager(ReimuObjectHappouKibakujin, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, parameters, 1);
            }
            dispatch_character_wave_handle(9);
        }
        return;

// Middle high-table families; no separate callable boundary.
        case ReimuSpellMeijuAntou:
        landing_sequence = 3;
        if ((sequence_index == 0 && frame_index <= 3) || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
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
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(6, 60);
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                dispatch_indexed_sequence_window(0, 1, 60);
                advance_secondary_event_effect_cycle();
                request_time_stop(40);
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                const int direction_bits = static_cast<unsigned char>(facing);
                emit_effect(CommonEffectSpellCall,
                            static_cast<float>(
                                static_cast<float>(static_cast<signed char>(direction_bits) * 24) +
                                position_x),
                            static_cast<float>(position_y + 144.0), direction_bits, 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                velocity_x = -2.0f;
                velocity_y = 7.5f;
                acceleration_y = 0.3f;
            }
            if (frame_timer == 0 && frame_index == 10)
                work_short_0 = 1;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            set_action(FighterFall);
        if (work_short_0 > 0) {
            work_short_1 = static_cast<short>(work_short_1 - 1);
            if (work_short_1 <= 0 && work_short_2 < 3) {
                float parameters[3] = {static_cast<float>(work_short_2 * 10.0 - 80.0), 0.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 2.0f;
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                dispatch_character_wave_handle(11);
                work_short_1 = 6;
                work_short_2 = static_cast<short>(work_short_2 + 1);
            }
        }
        return;
        case ReimuSpellOnmyouHougyoku:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && (sequence_time > 40 || work_short_4 == 1))
                || (sequence_index == 2 && sequence_time > 24)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 5) {
            const float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectOnmyouHougyoku,
                static_cast<float>(static_cast<float>(facing * 228) + position_x),
                static_cast<float>(position_y + 93.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(12);
        }
        return;
        case ReimuSpellOnmyouKishinGyoku:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time > 60) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(6, 120);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            spawn_owned_object_via_manager(ReimuObjectOnmyouKishinGyoku,
                static_cast<float>(static_cast<float>(facing * 280) + position_x),
                static_cast<float>(position_y + 93.0),
                static_cast<unsigned char>(facing), 1, 0, 0);
            dispatch_character_wave_handle(13);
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
                dispatch_character_wave_handle(2);
            }
            if (frame_index > 0) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
                else
                    color_alpha = 0;
            }
        }
        if (sequence_index == 2) {
            if (frame_index == 0) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (frame_index < 3)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.7f));
        }
        if (sequence_index == 3) {
            if (attack_state.collision_result != 0 && static_cast<signed char>(attack_state.remaining_hits) > 0)
                attack_state.collision_result = 0;
            const double next_y = static_cast<double>(velocity_y) + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            dispatch_indexed_sequence_window(0, 2, 60);
            advance_secondary_event_effect_cycle();
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            position_x = static_cast<float>(attack_state.opponent->position_x - facing * 180);
            position_y = 150.0f;
            velocity_x = 6.0f;
            velocity_y = 8.0f;
            dispatch_character_wave_handle(6);
        }
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 7.5f;
            velocity_y = -24.0f;
        }
        return;
    }
        case ReimuSpellTenhaFuujinkyaku:
        if (sequence_index == 0 || sequence_index == 3 || sequence_index == 4 || sequence_index == 7)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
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
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 1) {
                dispatch_indexed_sequence_window(0, 3, 60);
                advance_secondary_event_effect_cycle();
                request_time_stop(40);
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, static_cast<float>(static_cast<float>(facing * 24) + position_x),
                    static_cast<float>(position_y + 144.0), static_cast<unsigned char>(facing), 1);
            }
            if (frame_timer == 0 && frame_index == 3) {
                const float parameters[3] = {0.0f, 12.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                dispatch_character_wave_handle(7);
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_x = 6.0f;
            velocity_y = 10.0f;
            acceleration_y = 1.25f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 4 && work_short_0 < 2) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            select_sequence(0);
            frame_timer = 0;
            frame_index = 3;
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 2) {
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectShoutenkyaku, position_x, position_y,
                static_cast<unsigned char>(facing), 1, parameters, 3);
            dispatch_character_wave_handle(7);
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
                const float parameters[3] = {-75.0f, 12.0f, 1.0f};
                spawn_owned_object_via_manager(ReimuObjectShoutenkyaku,
                    static_cast<float>(static_cast<float>(facing * 85) + position_x),
                    static_cast<float>(position_y + 117.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                dispatch_character_wave_handle(10);
            }
            if (frame_timer == 0 && frame_index == 6) {
                acceleration_y = 0.1f;
                velocity_x = static_cast<float>(velocity_x * 0.5);
                velocity_y = static_cast<float>(velocity_y * 0.5);
            }
            if (frame_timer == 0 && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
        case FighterSpellActionFirst + 16: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int sequence_five_frame = 5;
        const int sequence_five_limit = sequence_five_frame + 115;
        // The target indexes this seven-entry table with sequence - 1 and
        // uses an unsigned upper-bound guard; retain that signed-load/unsigned
        // range behavior for zero and negative sequence values.
        switch (static_cast<unsigned int>(static_cast<int>(sequence_index) - 1)) {
        case 0: case 1: {
            velocity_y -= acceleration_y;
            const double next_y = static_cast<double>(velocity_y) + position_y;
            if (stage_surface_height_at_x(this) + 300.0 >= next_y && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                select_sequence(3);
                position_y = static_cast<float>(stage_surface_height_at_x(this) + 280.0);
                float parameters[3];
                parameters[2] = 2.0f;
                for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                    parameters[0] = static_cast<float>(i * 45.0);
                    parameters[1] = 30.0f;
                    spawn_owned_object_via_manager(ReimuObjectUnlistedSpell216, position_x, stage_surface_height_at_x(this),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                return;
            }
            break;
        }
        case 2:
            position_y = static_cast<float>(stage_surface_height_at_x(this) + 280.0 + work_float_0);
            work_float_0 = static_cast<float>(work_float_0 + 2.0);
            if (work_float_0 > 20.0f)
                work_float_0 = 20.0f;
            break;
        case 3: case 4: {
            velocity_x = static_cast<float>(velocity_x + static_cast<double>(0.2f));
            if (velocity_x > 8.0f)
                velocity_x = 8.0f;
            const double current_y = position_y;
            if (stage_surface_height_at_x(this) + 300.0 < current_y) {
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.2f));
                const double next_y = static_cast<double>(velocity_y) + position_y;
                if (stage_surface_height_at_x(this) + 300.0 >= next_y) {
                    position_y = static_cast<float>(stage_surface_height_at_x(this) + 300.0);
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
        case 5: case 6:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(8);
            }
            break;
        default:
            // The target's unsigned range branch falls through to this shared post-switch continuation.
            break;
        }
        if (advance_frame_and_dispatch()) {
            goto reimu_finish_grounded;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 25.0f;
            acceleration_y = 0.7f;
            const float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(ReimuObjectUnlistedSpell216, position_x,
                static_cast<float>(stage_surface_height_at_x(this) + 150.0),
                static_cast<unsigned char>(facing), -1, parameters, 3);
            dispatch_indexed_sequence_window(0, 3, 60);
            advance_secondary_event_effect_cycle();
            request_time_stop(120);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const unsigned int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall,
                static_cast<float>(static_cast<float>(static_cast<signed char>(direction_bits) * 24) + position_x),
                static_cast<float>(position_y + 144.0), direction_bits, 1);
        }
        if (sequence_index == 3 && frame_timer == 0 && frame_index == sequence_five_frame)
            request_time_stop(1);
        return;
        }

        case BEGIN_SEVEN_ORB_SPELL:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time >= 20) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
reimu_finish_grounded:
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3) {
                dispatch_indexed_sequence_window(0, 5, 60);
                advance_secondary_event_effect_cycle();
                request_time_stop(40);
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, position_x, static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                dispatch_character_wave_handle(22);
                for (float i = 0.0f; i < 7.0f; i += 1.0f) {
                    const float parameters[4] = {
                        static_cast<float>(static_cast<double>(51.4f) * i), 0.0f, 0.0f, i};
                    if (lookup_orientation_sine_quantized_abs(parameters[0]) > 0.0f) {
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x,
                            static_cast<float>(stage_surface_height_at_x(this) + 150.0),
                            static_cast<unsigned char>(facing), -1, parameters, 4);
                    } else {
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x,
                            static_cast<float>(stage_surface_height_at_x(this) + 150.0),
                            static_cast<unsigned char>(facing), 1, parameters, 4);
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
        publish_texture_state(6, 2);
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
        if (sequence_index == 1 && work_short_0 < (5)
                && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float parameters[3] = {
                static_cast<float>((work_short_0 - 2) * 30),
                0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(ReimuObjectMusouMyouju,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall, static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 2, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case ReimuSpellMusouFuuin + SpellAirborne: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time > (60)) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 1 && work_short_0 < (10)
                && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float parameters[3] = {
                static_cast<float>(work_short_0 * -45.0),
                0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(ReimuObjectMusouFuuinA,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, parameters, 3);
            {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                spawn_owned_object_via_manager(ReimuObjectMusouFuuinB,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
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
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectSpellCall, static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 5, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case ReimuSpellMeijuAntou + SpellAirborne:
        landing_sequence = 3;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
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
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                dispatch_indexed_sequence_window(0, 1, 60);
                advance_secondary_event_effect_cycle();
                request_time_stop(40);
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                const int direction_bits = static_cast<unsigned char>(facing);
                emit_effect(CommonEffectSpellCall,
                            static_cast<float>(
                                static_cast<float>(static_cast<signed char>(direction_bits) * 24) +
                                position_x),
                            static_cast<float>(position_y + 144.0), direction_bits, 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                velocity_x = -2.0f;
                velocity_y = 7.5f;
                acceleration_y = 0.3f;
            }
            if (frame_timer == 0 && frame_index == 10)
                work_short_0 = 1;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            set_action(FighterFall);
        if (work_short_0 > 0) {
            work_short_1 = static_cast<short>(work_short_1 - 1);
            if (work_short_1 <= 0 && work_short_2 < 3) {
                float parameters[3] = {static_cast<float>(work_short_2 * 10.0 - 80.0), 0.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 2.0f;
                spawn_owned_object_via_manager(ReimuObjectMeijuAntou,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                dispatch_character_wave_handle(11);
                work_short_1 = 6;
                work_short_2 = static_cast<short>(work_short_2 + 1);
            }
        }
        return;
        case RELEASE_SEVEN_ORB_SPELL:
        publish_texture_state(6, 2);
        if (sequence_index == 1) {
            if (sequence_time >= 240) {
                next_sequence_block();
                acceleration_y = 0.2f;
                return;
            }
            if (sequence_time <= 180) {
                if (sequence_time % 2 == 0) {
                    float parameters[3];
                    for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 120.0 + work_float_0);
                        parameters[1] = 30.0f;
                        parameters[2] = 3.0f;
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 80.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 80.0 + (static_cast<double>(position_y) + 100.0)),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 90.0 - work_float_0);
                        parameters[1] = 30.0f;
                        parameters[2] = 3.0f;
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 80.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 80.0 + (static_cast<double>(position_y) + 100.0)),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    work_float_0 = static_cast<float>(work_float_0 + 4.0);
                }
                if (sequence_time % 8 == 0) {
                    const float parameters[3] = {0.0f, 0.0f, 4.0f};
                    spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x, static_cast<float>(position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
                }
                if (sequence_time % 10 == 0) {
                    const float parameters[3] = {
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(360))), 0.0f, 5.0f};
                    spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x, static_cast<float>(position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, parameters, 3);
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
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            dispatch_character_wave_handle(24);
            publish_battle_layout_scalar(8.0f);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            advance_secondary_event_effect_cycle();
            request_time_stop(40);
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x, static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1);
            orb_charge_ticks = 0;
            orb_charges = 0;
            orb_charge_locked = 0;
        }
        return;
        case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 6) {
            dispatch_indexed_event_member(SystemSoundSpiritualStrike);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), 1);
            emit_effect(CommonEffectSpiritualStrikeAura, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), -1);
            emit_effect(CommonEffectSpiritualStrikeBanner, position_x, position_y, static_cast<unsigned char>(facing), -1);
        }
        return;
        case FIGHTER_USE_GUARD_REVERSAL_CARD:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f)
            velocity_x = static_cast<float>(velocity_x - 1.5);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3)
                velocity_x = 20.0f;
            if (frame_timer == 0 && frame_index == 4)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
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
                dispatch_indexed_event_member(SystemSoundLand);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = policy_x;
            velocity_y = policy_y;
            acceleration_y = policy_scale;
        }
        if (sequence_index == 3 && sequence_time >= 20) {
            next_sequence_block();
            velocity_x = static_cast<float>(velocity_x * 0.25);
            velocity_y = static_cast<float>(velocity_y * 0.25);
            acceleration_y = 0.1f;
            return;
        }
        if (sequence_index == 4 && frame_timer == 0) {
            if (frame_index == 1) {
                dispatch_character_wave_handle(4);
                const unsigned int difficulty = static_cast<unsigned int>(g_battle_difficulty);
                float parameters[3];
                {
                    switch (difficulty) {
                    case DifficultyLunatic:
                        for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 45.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
                        }
                        break;
                    case DifficultyHard:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
                        }
                        break;
                    case DifficultyNormal:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 90.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
                        }
                        break;
                    case DifficultyEasy:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 120.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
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
                dispatch_indexed_event_member(SystemSoundLand);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = policy_x;
            velocity_y = policy_y;
            acceleration_y = policy_scale;
        }
        if (sequence_index == 3 && sequence_time >= 20) {
            next_sequence_block();
            velocity_x = static_cast<float>(velocity_x * 0.25);
            velocity_y = static_cast<float>(velocity_y * 0.25);
            acceleration_y = 0.0f;
            return;
        }
        if (sequence_index == 4 && frame_timer == 0) {
            if (frame_index == 1) {
                dispatch_character_wave_handle(4);
                const unsigned int difficulty = static_cast<unsigned int>(g_battle_difficulty);
                float parameters[3];
                {
                    switch (difficulty) {
                    case DifficultyLunatic:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 36.0 +
                                (-static_cast<double>(atan2_degrees(
                                     static_cast<float>(
                                         static_cast<double>(attack_state.opponent->position_y) -
                                         position_y),
                                     static_cast<float>(
                                         (static_cast<double>(attack_state.opponent->position_x) -
                                          position_x) *
                                         facing))) -
                                 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
                        }
                        break;
                    case DifficultyHard:
                        for (float i = 0.0f; i < 5.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 45.0 +
                                (-static_cast<double>(atan2_degrees(
                                     static_cast<float>(
                                         static_cast<double>(attack_state.opponent->position_y) -
                                         position_y),
                                     static_cast<float>(
                                         (static_cast<double>(attack_state.opponent->position_x) -
                                          position_x) *
                                         facing))) -
                                 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
                        }
                        break;
                    case DifficultyNormal:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 +
                                (-static_cast<double>(atan2_degrees(
                                     static_cast<float>(
                                         static_cast<double>(attack_state.opponent->position_y) -
                                         position_y),
                                     static_cast<float>(
                                         (static_cast<double>(attack_state.opponent->position_x) -
                                          position_x) *
                                         facing))) -
                                 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
                        }
                        break;
                    case DifficultyEasy:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 +
                                (-static_cast<double>(atan2_degrees(
                                     static_cast<float>(
                                         static_cast<double>(attack_state.opponent->position_y) -
                                         position_y),
                                     static_cast<float>(
                                         (static_cast<double>(attack_state.opponent->position_x) -
                                          position_x) *
                                         facing))) -
                                 60.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(ReimuStoryObjectYakuyokeKigan,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, parameters, 3);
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
                scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
            }
            if (color_alpha > 25)
                color_alpha = static_cast<unsigned char>(color_alpha - 25);
        }
        if (sequence_index == 1) {
            scale_x = 1.0f;
            scale_y = 1.0f;
            color_alpha = 0;
        }
        if (sequence_index == 2) {
            if (color_alpha <= 235)
                color_alpha = static_cast<unsigned char>(color_alpha + 20);
            else
                color_alpha = 255;
        }
        if (sequence_index == 3) {
            if (sequence_time == 90) {
                work_short_0 = 1;
                dispatch_character_wave_handle(8);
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
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            position_x = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(800))) + 240.0);
            position_y = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(250))) + 100.0);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(13);
                const unsigned int difficulty = static_cast<unsigned int>(g_battle_difficulty);
                float parameters[4];
                float base;
                switch (difficulty) {
                default:
                    return;
                case DifficultyLunatic: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 45.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 3.0f;
                        spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 4);
                    }
                    break;
                }
                case DifficultyHard: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 60.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 2.0f;
                        spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 4);
                    }
                    break;
                }
                case DifficultyNormal: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 90.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 2.0f;
                        spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 4);
                    }
                    break;
                }
                case DifficultyEasy: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 120.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 1.0f;
                        spawn_owned_object_via_manager(ReimuStoryObjectOdoruOnmyouDama, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 4);
                    }
                    break;
                }
                }
        }
        return;
        case CAST_STORY_BOUNDARY_PATTERN:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = static_cast<float>((640.0 - position_x) / 60.0 * facing);
            velocity_y = 17.5f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            position_x = 640.0f;
            dispatch_character_wave_handle(9);
            zero_velocity_acceleration();
            {
                float parameters[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, parameters, 3);
                if (g_battle_difficulty == DifficultyHard || g_battle_difficulty == DifficultyLunatic) {
                    parameters[0] = 0.0f;
                    parameters[1] = 0.0f;
                    parameters[2] = 1.0f;
                    spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x, static_cast<float>(position_y + 100.0),
                        -1, 1, parameters, 3);
                }
            }
        }
        if (sequence_index == 4 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        {
            if (sequence_index == 5) {
                const unsigned int difficulty = static_cast<unsigned int>(g_battle_difficulty);
                if (difficulty > DifficultyLunatic)
                    return;
                float parameters[3];
                switch (difficulty) {
                case DifficultyEasy:
                    if (sequence_time % 8 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = 4.0f;
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time % 6 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = 4.0f;
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 5 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = static_cast<float>(4.0
                            - static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) * static_cast<double>(0.1f));
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    break;
                case DifficultyLunatic:
                    if (sequence_time % 4 == 0) {
                        const double angle = static_cast<double>(work_float_0) + 7.0;
                        parameters[0] = static_cast<float>(angle - static_cast<float>(static_cast<unsigned int>(selector_random_roll(14))));
                        parameters[1] = static_cast<float>(4.0
                            - static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * static_cast<double>(0.1f));
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, parameters, 3);
                    }
                    break;
                }
                work_float_0 = static_cast<float>(work_float_0 + 2.0);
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
            if (sequence_time % cadence == 0 && limit > work_short_0) {
                dispatch_character_wave_handle(8);
                float parameters[3];
                parameters[0] = static_cast<float>(10.0 - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200))));
                parameters[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) + 15.0);
                parameters[2] = static_cast<float>(work_short_0 % 3);
                spawn_owned_object_via_manager(ReimuStoryObjectShinreiHouju,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, parameters, 3);
                work_short_0 = static_cast<short>(work_short_0 + 1);
            }
            if (sequence_time > duration) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 6) {
            int cutoff;
            switch (g_battle_difficulty) {
            case DifficultyLunatic: cutoff = 30; break;
            case DifficultyHard: cutoff = 50; break;
            case DifficultyNormal: case DifficultyEasy: cutoff = 60; break;
            }
            if (sequence_time >= cutoff) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6)
            dispatch_character_wave_handle(2);
        return;
    }
        case ReimuKyoukaiMikoPattern:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = static_cast<float>((640.0 - position_x) / 60.0 * facing);
            velocity_y = 17.5f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            position_x = 640.0f;
            dispatch_character_wave_handle(9);
            zero_velocity_acceleration();
            {
                float parameters[3] = {0.0f, 1.0f, 0.0f};
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoA, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, parameters, 3);
                parameters[0] = 0.0f; parameters[1] = -1.5f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoB, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, parameters, 3);
                parameters[0] = 0.0f; parameters[1] = 2.0f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoC, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, parameters, 3);
                parameters[0] = 0.0f; parameters[1] = -2.5f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(ReimuStoryObjectKyoukaiMikoD, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, parameters, 3);
            }
        }
        if (sequence_index == 4 && sequence_time >= 60) {
            work_short_3 = 0;
            next_sequence_block();
            return;
        }
        if (sequence_index == 5) {
            if (work_short_3 > 0) {
                work_short_3 = static_cast<short>(work_short_3 - 1);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
            }
            if (work_short_4 == 0 && attack_state.health <= 7500) {
                work_short_4 = 1;
                work_short_3 = 120;
            }
            if (work_short_4 == 1 && attack_state.health <= 5000) {
                work_short_4 = 2;
                work_short_3 = 120;
            }
            if (work_short_4 == 2 && attack_state.health <= 2500) {
                work_short_4 = 3;
                work_short_3 = 120;
            }
        } else {
            work_short_3 = 3;
        }
        return;
        case FighterStorySpellDeclare:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            publish_texture_state(6, -1);
            restore_health_to_max();
            control_step = 0;
            control_phase = 1;
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            control_delay = 0;
            cpu_combo_roll = 0;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
        }
        return;
        case FighterStoryEntranceLeap:
        if (sequence_index == 0) {
            velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.3f));
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;

        case FighterStoryEntrance:
        if (sequence_index == 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                {
                    dispatch_indexed_event_member(SystemSoundLand);
                    position_x = 480.0f;
                }
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;

        case FighterStoryAltEntrance:
        if (sequence_index == 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                {
                    dispatch_indexed_event_member(SystemSoundLand);
                    position_x = 800.0f;
                }
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;

        default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();

}
