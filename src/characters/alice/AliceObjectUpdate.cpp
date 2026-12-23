#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AbsoluteScalarFloat.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/AngleRatio.hpp"
#include "engine/SqrtFloat.hpp"
#include "engine/StrictFpMathPrimitives.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"
#include "characters/ScriptRandom.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

#define TURN_TO_OWNER()                                      \
    do {                                                     \
        draw_layer = -1;                                     \
        if (position_x - owner_character->position_x > 0.0f) \
            facing = -1;                                     \
        if (position_x - owner_character->position_x < 0.0f) \
            facing = 1;                                      \
        work_float_0 = 0.0f;                                 \
    } while (0)
#define FINISH()                          \
    do {                                  \
        if (advance_frame_and_dispatch()) \
            --active;                     \
        return;                           \
    } while (0)

} // namespace th105

__forceinline bool AliceObject::retire_on_collision5()
{
    if (attack_state.collision_result == th105::CollisionClashOverpowered) {
        --active;
        return true;
    }
    return false;
}

__forceinline bool AliceObject::emit_or_retire(int mode, int big_orb_count, int small_orb_count)
{
    if (emit_repeated_effects_for_owner_state(mode, big_orb_count, small_orb_count)) {
        --active;
        return true;
    }
    return false;
}

__forceinline bool AliceObject::is_oob() const
{
    return position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
           position_y < -160.0;
}

__forceinline bool AliceObject::is_vx_over5() const
{
    return velocity_x > 5.0f;
}

void AliceObject::update_action()
{
    float nextY;
    switch (current_action) {
    case AliceObjectShotBChild: {
        if (retire_on_collision5())
            return;
        if (sequence_index <= 6) {
            if (frame_index == 0) {
                if (emit_or_retire(0, 0, 4))
                    return;
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    float packet[3] = {0.0f, 0.0f, sequence_index + 7};
                    spawn_unparented_related_object(AliceObjectShotBChild, position_x, position_y,
                                                    facing, 1, packet, 3);
                    return;
                }
                if (is_oob())
                    DEACTIVATE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            }
            if (frame_index == 1) {
                scale_x *= 0.85f;
                scale_y = scale_x;
                if (color_alpha <= 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
        } else {
            scale_x += 0.02f;
            scale_y = scale_x;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
        }
        FINISH();
    }
    case AliceObjectShotBA: {
        {
            if (sequence_index <= 6) {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 5)
                    select_sequence(6);

                if (owner_character->current_action <= FighterShotB - 1 ||
                    owner_character->current_action >= FighterShotC) {
                    if (sequence_index <= 4) {
                        select_sequence(5);
                        TURN_TO_OWNER();
                    }
                } else if (((owner_character->current_action == FighterAirShotB &&
                             owner_character->sequence_index == 8) ||
                            (owner_character->current_action == FighterAirShot6B &&
                             owner_character->sequence_index == 8) ||
                            (owner_character->current_action == FighterAirShot2B &&
                             owner_character->sequence_index == 8)) &&
                           sequence_index <= 4) {
                    select_sequence(5);
                    TURN_TO_OWNER();
                }
                switch (sequence_index) {
                case 0:
                    offset_0 += velocity_x;
                    offset_1 += velocity_y;
                    velocity_x *= 0.75;
                    velocity_y = 0.75 * velocity_y;
                    if (sequence_time >= 10)
                        select_sequence(2);
                    position_x =
                        (static_cast<double>(offset_0) + spawn_params[SpawnParamOffsetX0]) *
                            facing +
                        owner_character->position_x;
                    position_y =
                        spawn_params[SpawnParamOffsetY1] + offset_1 + owner_character->position_y;
                    break;
                case 2:
                    position_x =
                        (static_cast<double>(offset_0) + spawn_params[SpawnParamOffsetX0]) *
                            facing +
                        owner_character->position_x;
                    position_y =
                        spawn_params[SpawnParamOffsetY1] + offset_1 + owner_character->position_y;
                    break;
                case 3:
                    if (sequence_time % 3 == 0 && count_0 <= 6) {
                        owner_character->dispatch_character_wave_handle(0);
                        ++count_0;
                        th105::Character *target = attack_state.opponent;
                        angle_2 = -atan2_degrees(
                            target->position_y + 100.0 - position_y,
                            (target->position_x - static_cast<double>(position_x)) * facing);
                        if (spawn_params[SpawnParamVariant] == 1.0f) {
                            if (angle_2 < 20.0f)
                                angle_2 = 20.0f;
                            if (angle_2 > 60.0f)
                                angle_2 = 60.0f;
                        } else {
                            if (angle_2 < -20.0f)
                                angle_2 = -20.0f;
                            if (angle_2 > 20.0f)
                                angle_2 = 20.0f;
                        }
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(20) + angle_2 - 10.0;
                        packet[1] = 12.5f;
                        packet[2] = count_0 % 7;
                        spawn_unparented_related_object(
                            AliceObjectShotBChild, static_cast<double>(20 * facing) + position_x,
                            position_y + 5.0, facing, 1, packet, 3);
                        packet[2] = (count_0 % 7) + 7.0;
                        spawn_unparented_related_object(
                            AliceObjectShotBChild, static_cast<double>(20 * facing) + position_x,
                            position_y + 5.0, facing, 1, packet, 3);
                        owner_character->dispatch_character_wave_handle(0);
                    }
                    if (sequence_time >= 30)
                        next_sequence_block();
                    position_x =
                        (static_cast<double>(offset_0) + spawn_params[SpawnParamOffsetX0]) *
                            facing +
                        owner_character->position_x;
                    position_y =
                        spawn_params[SpawnParamOffsetY1] + offset_1 + owner_character->position_y;
                    break;
                case 5:
                    if (update_owner_tracking_and_proximity())
                        return;
                    position_x = velocity_x + position_x;
                    position_y = velocity_y + position_y;
                    break;
                case 6:
                    if (is_vx_over5())
                        velocity_x = 5.0f;
                    if (velocity_x < -5.0f)
                        velocity_x = -5.0f;
                    if (velocity_y > 5.0f)
                        velocity_y = 5.0f;
                    if (velocity_y < -5.0f)
                        velocity_y = -5.0f;
                    velocity_y -= 0.5;
                    position_x = velocity_x + position_x;
                    position_y += velocity_y;
                    rotation_z += 15.0;
                    if (color_alpha < 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                    break;
                }
            }
            if (sequence_index >= 7 && sequence_index <= 12) {
                if (((owner_character->current_action > FighterLastBeforeHitReaction &&
                      owner_character->current_action < FighterStandingGuardFirst) ||
                     attack_state.health <= -500) &&
                    sequence_index <= 9) {
                    select_sequence(6);
                    return;
                }
                if (owner_character->current_action != FighterShot2B && sequence_index <= 9) {
                    select_sequence(5);
                    TURN_TO_OWNER();
                }
                switch (sequence_index) {
                case 7:
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                        sequence_index == 7) {
                        velocity_x = 27.5f;
                        velocity_y = 0.0f;
                    }
                    if (sequence_time >= 4) {
                        next_sequence_block();
                        return;
                    }
                    position_x = static_cast<double>(facing) * velocity_x + position_x;
                    break;
                case 8:
                case 9:
                    velocity_x -= 4.0;
                    if (velocity_x < 4.0f)
                        velocity_x = 4.0f;
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                        sequence_index == 9) {
                        float packet[3] = {0.0f, 0.0f, 10.0f};
                        spawn_parented_related_object(AliceObjectShotBA,
                                                      static_cast<double>(45 * facing) + position_x,
                                                      position_y + 5.0, facing, 1, packet, 3);
                    }
                    if (sequence_index == 9 && sequence_time >= 40) {
                        select_sequence(5);
                        TURN_TO_OWNER();
                    }
                    position_x = static_cast<double>(facing) * velocity_x + position_x;
                    break;
                case 10:
                    if (!parent_object)
                        DEACTIVATE_AND_RETURN();
                    if (parent_object->sequence_index == 9) {
                        if (attack_state.collision_result != 0) {
                            if (count_0 >= 7) {
                                count_0 = 0;
                                attack_state.collision_result = 0;
                            } else
                                ++count_0;
                        }
                        position_x = static_cast<double>(45 * facing) + parent_object->position_x;
                        position_y = parent_object->position_y + 5.0;
                    } else {
                        attack_state.remaining_hits = 0;
                        scale_x *= 0.85f;
                        scale_y = scale_x;
                        if (scale_x <= 0.01f)
                            DEACTIVATE_AND_RETURN();
                    }
                    break;
                case 11: {
                    rotation_z += 15.0;
                    if (!parent_object)
                        DEACTIVATE_AND_RETURN();
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    if (parent_object->attack_state.remaining_hits <= 0) {
                        scale_y *= 0.65f;
                        if (scale_y <= 0.01f)
                            DEACTIVATE_AND_RETURN();
                    } else {
                        scale_y += 0.3f;
                        if (scale_y > 3.0f)
                            scale_y = 3.0f;
                    }
                    break;
                }
                case 12: {
                    if (!parent_object)
                        DEACTIVATE_AND_RETURN();
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    scale_y = lookup_orientation_sine(3 * sequence_time) * 6.0;
                    scale_x = scale_y;
                    if (color_alpha < 9)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 9;
                    break;
                }
                }
            }
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                TURN_TO_OWNER();
            }
            return;
        }
    }
    case AliceObjectShotBB: {
        {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst && sequence_index <= 5)
                select_sequence(6);
            if ((owner_character->current_action <= FighterShotB - 1 ||
                 owner_character->current_action >= FighterShotC) &&
                sequence_index <= 4) {
                select_sequence(5);
                TURN_TO_OWNER();
            }
            if (((owner_character->current_action == FighterAirShotB &&
                  owner_character->sequence_index == 8) ||
                 (owner_character->current_action == FighterAirShot2B &&
                  owner_character->sequence_index == 8)) &&
                sequence_index <= 4) {
                select_sequence(5);
                TURN_TO_OWNER();
            }
            switch (sequence_index) {
            case 0:
                offset_0 += velocity_x;
                offset_1 += velocity_y;
                velocity_x *= 0.75;
                velocity_y = 0.75 * velocity_y;
                if (sequence_time >= 10)
                    select_sequence(1);
                position_x =
                    (static_cast<double>(offset_0) + spawn_params[SpawnParamOffsetX0]) * facing +
                    owner_character->position_x;
                position_y =
                    spawn_params[SpawnParamOffsetY1] + offset_1 + owner_character->position_y;
                break;
            case 1:
                if (owner_character->sequence_index >= 5)
                    next_sequence_block();
                position_x =
                    (static_cast<double>(offset_0) + spawn_params[SpawnParamOffsetX0]) * facing +
                    owner_character->position_x;
                position_y =
                    spawn_params[SpawnParamOffsetY1] + offset_1 + owner_character->position_y;
                break;
            case 2:
                position_x =
                    (static_cast<double>(offset_0) + spawn_params[SpawnParamOffsetX0]) * facing +
                    owner_character->position_x;
                position_y =
                    spawn_params[SpawnParamOffsetY1] + offset_1 + owner_character->position_y;
                break;
            case 3:
                if (sequence_time % 3 == 0 && count_0 <= 12) {
                    owner_character->dispatch_character_wave_handle(sequence_time % 3);
                    ++count_0;
                    th105::Character *target = owner_character->attack_state.opponent;
                    angle_2 = -atan2_degrees(
                        target->position_y + 100.0 - position_y,
                        (target->position_x - static_cast<double>(position_x)) * facing);
                    if (angle_2 < -20.0f)
                        angle_2 = -20.0f;
                    if (angle_2 > 20.0f)
                        angle_2 = 20.0f;
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(20) + angle_2 - 10.0;
                    packet[1] = 17.5f;
                    packet[2] = count_0 % 7;
                    spawn_unparented_related_object(AliceObjectShotBChild,
                                                    static_cast<double>(20 * facing) + position_x,
                                                    position_y + 5.0, facing, 1, packet, 3);
                    packet[2] = (count_0 % 7) + 7.0;
                    spawn_unparented_related_object(AliceObjectShotBChild,
                                                    static_cast<double>(20 * facing) + position_x,
                                                    position_y + 5.0, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(0);
                }
                if (sequence_time >= 40)
                    next_sequence_block();
                position_x =
                    (static_cast<double>(offset_0) + spawn_params[SpawnParamOffsetX0]) * facing +
                    owner_character->position_x;
                position_y =
                    spawn_params[SpawnParamOffsetY1] + offset_1 + owner_character->position_y;
                break;
            case 5:
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            case 6:
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
                break;
            }
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                TURN_TO_OWNER();
            }
            return;
        }
    }
    case AliceObjectShot6B: {
        {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst && sequence_index <= 4)
                select_sequence(5);
            if ((owner_character->current_action <= FighterShotB - 1 ||
                 owner_character->current_action >= FighterShotC) &&
                sequence_index <= 3) {
                select_sequence(4);
                TURN_TO_OWNER();
            }
            switch (sequence_index) {
            case 0:
                if (sequence_time > 60 ||
                    absolute_scalar_float(attack_state.opponent->position_x - position_x) < 300.0f)
                    ++count_1;
                if (count_1 > 0) {
                    velocity_x -= 4.0;
                    if (velocity_x < 0.0f) {
                        velocity_x = 0.0f;
                        next_sequence_block();
                        return;
                    }
                }
                STEP_POSITION();
                break;
            case 2:
                if (sequence_time % 3 == 0 && count_0 <= 7) {
                    owner_character->dispatch_character_wave_handle(sequence_time % 3);
                    ++count_0;
                    if (aim_2 < -20.0f)
                        aim_2 = -20.0f;
                    if (aim_2 > 20.0f)
                        aim_2 = 20.0f;
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(60) - 30.0;
                    packet[1] = 30.0f;
                    packet[2] = count_0 % 7;
                    spawn_unparented_related_object(AliceObjectShot6BChild,
                                                    static_cast<double>(20 * facing) + position_x,
                                                    position_y + 5.0, facing, 1, packet, 3);
                    packet[2] += 7.0;
                    spawn_unparented_related_object(AliceObjectShotBChild,
                                                    static_cast<double>(20 * facing) + position_x,
                                                    position_y + 5.0, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(0);
                }
                if (sequence_time >= 30)
                    next_sequence_block();
                break;
            case 4:
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            case 5:
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
                break;
            case 6:
                if (update_from_owner_and_target(5))
                    return;
                break;
            }
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
                TURN_TO_OWNER();
            }
            return;
        }
    }
    case AliceObjectShot6BChild: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index <= 6) {
            if (frame_index == 0) {
                spawn_params[SpawnParamSpeed] -= 2.0;
                if (spawn_params[SpawnParamSpeed] < 0.5f)
                    spawn_params[SpawnParamSpeed] = 0.5f;
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3))
                    DEACTIVATE_AND_RETURN();
                if (sequence_time >= 30) {
                    next_sequence_frame();
                    return;
                }
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    spawn_params[SpawnParamSpeed] = 0.5f;
                    for (int count = 4; count != 0; --count) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = RANDOM_FLOAT(30) + 10.0;
                        packet[2] = sequence_index + 7;
                        spawn_unparented_related_object(AliceObjectShot6BChild, position_x,
                                                        position_y, facing, 1, packet, 3);
                    }
                    return;
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                    position_y < -160.0)
                    DEACTIVATE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            }
            if (frame_index == 1) {
                spawn_params[SpawnParamSpeed] -= 2.0;
                if (spawn_params[SpawnParamSpeed] < 0.5f)
                    spawn_params[SpawnParamSpeed] = 0.5f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
                scale_x *= 0.85f;
                scale_y = scale_x;
                if (color_alpha <= 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
        } else {
            spawn_params[SpawnParamSpeed] -= 2.0;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            scale_x *= 0.85f;
            scale_y = scale_x;
            if (color_alpha <= random_0)
                DEACTIVATE_AND_RETURN();
            color_alpha -= random_0;
        }
        FINISH();
    }
    case Alice::DEPLOYABLE_DOLL: {
        {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst && sequence_index <= 5)
                select_sequence(6);
            short phase = sequence_index;
            if (phase != 6 && phase != 7 &&
                (attack_state.health < -500 || owner_character->attack_state.health <= 0))
                select_sequence(6);
            switch (sequence_index) {
            case 0: {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] -= 2.0;
                if (spawn_params[SpawnParamSpeed] < 0.0f) {
                    spawn_params[SpawnParamSpeed] = 0.0f;
                    next_sequence_block();
                    return;
                }
                STEP_POSITION();
                if (position_y < stage_surface_height_at_x(this))
                    position_y = stage_surface_height_at_x(this);
                break;
            }
            case 1: {
                if (sequence_time >= 60) {
                    next_sequence_block();
                    return;
                }
                if ((owner_character->current_action == FighterShotC ||
                     owner_character->current_action == FighterShot6C ||
                     owner_character->current_action == FighterShot2C ||
                     owner_character->current_action == FighterAirShotC ||
                     owner_character->current_action == FighterAirShot6C ||
                     owner_character->current_action == FighterAirShot2C) &&
                    owner_character->sequence_index == 1) {
                    next_sequence_block();
                    flag_1 = 1;
                    return;
                }
                break;
            }
            case 3:
                if (flag_1 == 1) {
                    if (sequence_time == 0) {
                        owner_character->dispatch_character_wave_handle(1);
                        ++count_0;
                        th105::Character *target = attack_state.opponent;
                        angle_2 = -atan2_degrees(
                            target->position_y + 100.0 - position_y,
                            (target->position_x - static_cast<double>(position_x)) * facing);
                        if (angle_2 < -80.0f)
                            angle_2 = -80.0f;
                        if (angle_2 > 80.0f)
                            angle_2 = 80.0f;
                        float packet[3] = {angle_2, 0.0f, 0.0f};
                        spawn_parented_related_object(AliceObjectShot6BChildB,
                                                      static_cast<double>(20 * facing) + position_x,
                                                      position_y + 5.0, facing, 1, packet, 3);
                    }
                    if (sequence_time >= 90)
                        next_sequence_block();
                } else {
                    if (sequence_time % 3 == 0 && count_0 <= 7) {
                        owner_character->dispatch_character_wave_handle(0);
                        ++count_0;
                        th105::Character *target = attack_state.opponent;
                        angle_2 = -atan2_degrees(
                            target->position_y + 100.0 - position_y,
                            (target->position_x - static_cast<double>(position_x)) * facing);
                        if (angle_2 < -80.0f)
                            angle_2 = -80.0f;
                        if (angle_2 > 80.0f)
                            angle_2 = 80.0f;
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(20) + angle_2 - 10.0;
                        packet[1] = 12.5f;
                        packet[2] = count_0 % 7;
                        spawn_unparented_related_object(AliceObjectDeployableDollChild,
                                                        static_cast<double>(20 * facing) +
                                                            position_x,
                                                        position_y + 5.0, facing, 1, packet, 3);
                        packet[2] = (count_0 % 7) + 7.0;
                        spawn_unparented_related_object(AliceObjectDeployableDollChild,
                                                        static_cast<double>(20 * facing) +
                                                            position_x,
                                                        position_y + 5.0, facing, 1, packet, 3);
                    }
                    if (sequence_time >= 30)
                        next_sequence_block();
                }
                break;
            case 5:
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            case 6:
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
                break;
            case 7: {
                if (owner_character->current_action == Alice::SPELL_COMMAND_PLACED_DOLLS &&
                    owner_character->sequence_index == 1 && parent_object) {
                    if ((parent_object->current_action == Alice::DEPLOYABLE_DOLL &&
                         parent_object->sequence_index == 8) ||
                        parent_object->current_action == Alice::SPELL_COMMANDED_DOLL) {
                        set_action(Alice::SPELL_COMMANDED_DOLL);
                        select_sequence(4);
                        attack_state.remaining_hits = 1;
                        count_0 = 0;
                        return;
                    }
                }
                if (update_from_owner_and_target(6))
                    return;
                break;
            }
            case 8: {
                if (owner_character->attack_state.health <= 0 ||
                    attack_state.opponent->attack_state.health <= 0) {
                    --owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
                    owner_character->placed_doll_consumed[placed_doll_slot] = 0;
                    select_sequence(6);
                    return;
                }
                if (owner_character->placed_doll_consumed[placed_doll_slot] != 0) {
                    // The projectile already removed this slot from the count.
                    next_sequence_block();
                    owner_character->placed_doll_consumed[placed_doll_slot] = 0;
                    return;
                }
                owner_character->placed_doll_x[placed_doll_slot] = position_x;
                owner_character->placed_doll_y[placed_doll_slot] = position_y;
                if (owner_character->current_action == Alice::COMMAND_PLACED_DOLLS &&
                    owner_character->sequence_index == 1) {
                    --owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
                    set_action(Alice::COMMANDED_DOLL);
                    select_sequence(1);
                    sequence_time = 0;
                    return;
                }
                if (owner_character->current_action == Alice::SPELL_COMMAND_PLACED_DOLLS &&
                    owner_character->sequence_index == 1) {
                    --owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
                    set_action(Alice::SPELL_COMMANDED_DOLL);
                    select_sequence(1);
                    count_0 = 0;
                    attack_state.remaining_hits = 1;
                    sequence_time = 0;
                    return;
                }
                break;
            }
            case 10:
                if (sequence_time >= 60) {
                    select_sequence(5);
                    return;
                }
                break;
            }
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                unsigned char level = owner_character->skill_levels[AliceLevelNingyouShinki];
                short maximum = 1;
                if (level == 2 || owner_character->skill_levels[AliceLevelSeekerWire] == 2)
                    maximum = 2;
                if (level == 3 || owner_character->skill_levels[AliceLevelSeekerWire] == 3)
                    maximum = 2;
                if (level == 4 || owner_character->skill_levels[AliceLevelSeekerWire] == 4)
                    maximum = 3;
                short index = owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
                if (index <= maximum) {
                    placed_doll_slot = index;
                    ++owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
                    owner_character->placed_doll_x[placed_doll_slot] = position_x;
                    owner_character->placed_doll_y[placed_doll_slot] = position_y;
                    select_sequence(8);
                }
            }
            return;
        }
    }
    case AliceObjectDeployableDollChild: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index <= 6) {
            if (frame_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4))
                    DEACTIVATE_AND_RETURN();
                if (attack_state.collision_result != 0 || sequence_time > 60) {
                    next_sequence_frame();
                    float packet[3] = {0.0f, 0.0f, sequence_index + 7};
                    spawn_unparented_related_object(AliceObjectDeployableDollChild, position_x,
                                                    position_y, facing, 1, packet, 3);
                    return;
                }
                if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f ||
                    position_y < -160.0f)
                    DEACTIVATE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            }
            if (frame_index == 1) {
                scale_x *= 0.85f;
                scale_y = scale_x;
                if (color_alpha <= 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
        } else {
            scale_x += 0.02f;
            scale_y = scale_x;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
        }
        FINISH();
    }
    case AliceObjectShot6BChildB: {
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered)
                DEACTIVATE_AND_RETURN();
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst && frame_index <= 1) {
                for (float index = 0.0f; index < 12.0f; index += 1.0)
                    emit_effect(CommonEffectSmallOrb,
                                lookup_orientation_cosine_quantized_abs(rotation_z) *
                                        (index * 130.0) * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(rotation_z) * 130.0 +
                                    position_y,
                                facing, 1);
                DEACTIVATE_AND_RETURN();
            }
            short frame = frame_index;
            if (frame <= 1 && (!parent_object || parent_object->sequence_index == 6)) {
                set_sequence_frame(2);
                return;
            }
            if (frame == 0 && sequence_time >= 20) {
                scale_y += 0.15f;
                if (scale_y >= 2.0f) {
                    attack_state.remaining_hits = 4;
                    scale_y = 2.0f;
                    next_sequence_frame();
                }
            }
            if (frame_index == 1) {
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_0 >= 7) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (frame_index == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.9f;
                if (frame_timer >= 60)
                    DEACTIVATE_AND_RETURN();
            }
            FINISH();
        }
    }
    case AliceObjectNingyouSousou: {
        if (sequence_index <= 2 &&
            (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 3) ||
             attack_state.health <= -750))
            select_sequence(3);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamHeading] -= 2.0;
            spawn_params[SpawnParamSpeed] -= 1.0;
            if (spawn_params[SpawnParamSpeed] < 0.0f) {
                spawn_params[SpawnParamSpeed] = 0.0f;
                next_sequence_block();
                return;
            }
            STEP_POSITION();
            if (position_y < 0.0f)
                position_y = 0.0f;
        }
        if (sequence_index == 1) {
            if (sequence_time == 0) {
                float packet[3] = {0.0f, 0.0f, 5.0f};
                spawn_parented_related_object(AliceObjectNingyouSousou, position_x, position_y,
                                              facing, 1, packet, 3);
            }
            if (sequence_time % 15 == 0)
                owner_character->dispatch_character_wave_handle(4);
            count_projectile_graze(0);
            if (attack_state.round_damage > 0) {
                select_sequence(3);
                return;
            }
            if (attack_state.collision_result != 0 && ++count_0 >= 4) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time >=
                    10 * (owner_character->skill_levels[AliceLevelNingyouSousou] + 8) ||
                attack_state.remaining_hits <= 0) {
                next_sequence_block();
                draw_layer = -1;
                if (position_x - owner_character->position_x > 0.0f)
                    facing = -1;
                if (position_x - owner_character->position_x < 0.0f)
                    facing = 1;
                return;
            }
        }
        if (sequence_index == 2) {
            if (update_owner_tracking_and_proximity())
                return;
            position_x = velocity_x + position_x;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 3) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 4 && update_from_owner_and_target(3))
            return;
        if (sequence_index == 5) {
            rotation_z += 25.0;
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            if (parent_object->sequence_index != 1) {
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                scale_x += 0.1f;
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            } else {
                scale_x += 0.1f;
                if (scale_x > 3.0f)
                    scale_x = 2.5f;
                scale_y = scale_x;
                if (color_alpha <= 225)
                    color_alpha += 30;
                else
                    color_alpha = 255;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            TURN_TO_OWNER();
        }
        return;
    }
    case AliceObjectNingyouKisou: {
        if (sequence_index == 0) {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 3) ||
                attack_state.health <= -500)
                select_sequence(1);
            if (sequence_time == 0) {
                float packet[3] = {0.0f, 0.0f, 3.0f};
                spawn_parented_related_object(AliceObjectNingyouKisou, position_x, position_y,
                                              facing, 1, packet, 3);
            }
            count_projectile_graze(0);
            if (state_0 == 0) {
                spawn_params[SpawnParamSpeed] -= 0.5;
                if (spawn_params[SpawnParamSpeed] < 0.0f) {
                    spawn_params[SpawnParamSpeed] = 0.0f;
                    state_0 = 1;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            }
            if (state_0 == 1 && ++count_1 >= 30) {
                if (owner_character->skill_levels[AliceLevelNingyouKisou] >= 3) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                state_0 = 2;
            }
            if (state_0 == 2) {
                spawn_params[SpawnParamHeading] =
                    -atan2_degrees(owner_character->position_y + 100.0 - position_y,
                                   owner_character->position_x - position_x);
                spawn_params[SpawnParamSpeed] += 0.5;
                if (dx_squared_0 > 20.0f)
                    dx_squared_0 = 20.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                ::Alice *owner = owner_character;
                position_x = velocity_x + position_x;
                nextY = velocity_y + position_y;
                position_y = nextY;
                if (absolute_scalar_float(owner->position_x - position_x) < 20.0f &&
                    absolute_scalar_float(owner->position_y + 100.0 - nextY) < 20.0f)
                    DEACTIVATE_AND_RETURN();
            }
        }
        if (sequence_index == 1) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
        }
        if (sequence_index == 2 && update_from_owner_and_target(1))
            return;
        if (sequence_index == 3) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            if (parent_object->sequence_index != 0) {
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                scale_x += 0.1f;
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            } else {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                nextY = scale_x + 0.1f;
                scale_x = nextY;
                if (nextY > 2.5f)
                    scale_x = 2.0f;
                scale_y = scale_x;
                if (color_alpha <= 225)
                    color_alpha += 30;
                else
                    color_alpha = 255;
            }
            rotation_z += 25.0;
        }
        FINISH();
    }
    case AliceObjectNingyouMusou: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 4))
                DEACTIVATE_AND_RETURN();
            if (position_y + velocity_y <= stage_surface_height_at_x(this) ||
                attack_state.health < 0) {
                publish_battle_layout_scalar(5.0f);
                next_sequence_block();
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectNingyouMusou, position_x, position_y,
                                                facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(6);
                position_y = stage_surface_height_at_x(this);
                velocity_y = -velocity_y;
                velocity_x *= 0.2f;
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f ||
                position_y < -160.0f)
                DEACTIVATE_AND_RETURN();
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 1:
            rotation_z += 15.0;
            if (color_alpha <= 5)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 5;
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        case 2:
            count_projectile_graze(0);
            scale_x -= 0.01f;
            scale_y = scale_x;
            if (color_alpha > 10) {
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
            } else
                DEACTIVATE_AND_RETURN();
            break;
        case 3:
            scale_x += 0.02f;
            scale_y = scale_x;
            if (sequence_time > 0) {
                if (color_blue <= 20) {
                    color_green -= 20;
                    color_blue -= 20;
                } else {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_green = 0;
                    color_blue = 0;
                    color_alpha -= 20;
                }
            }
            break;
        case 4:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (sequence_time >= 0) {
                if (color_blue >= 30) {
                    color_green -= 30;
                    color_blue -= 30;
                } else {
                    color_green = 0;
                    color_blue = 0;
                }
                if (color_alpha < 25)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 25;
            }
            break;
        }
        FINISH();
    }
    case AliceObjectNingyouKasou: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            rotation_z += 15.0;
            if (rotation_z >= 360.0f)
                rotation_z = 360.0f;
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 4))
                DEACTIVATE_AND_RETURN();
            if (velocity_y < 0.0f) {
                double dySquared =
                    square_float_value(attack_state.opponent->position_y + 100.0 - position_y);
                if (square_float_value(attack_state.opponent->position_x - position_x) +
                        dySquared <=
                    2500.0) {
                    publish_battle_layout_scalar(5.0f);
                    next_sequence_block();
                    float packet[3] = {0.0f, 0.0f, 2.0f};
                    spawn_unparented_related_object(AliceObjectNingyouKasou, position_x, position_y,
                                                    facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(6);
                    velocity_y = -velocity_y * 0.25;
                    velocity_x *= 0.2f;
                    return;
                }
            }
            if (position_y + velocity_y <= stage_surface_height_at_x(this)) {
                position_y = stage_surface_height_at_x(this);
                publish_battle_layout_scalar(5.0f);
                next_sequence_block();
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectNingyouKasou, position_x, position_y,
                                                facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(6);
                velocity_y = -velocity_y * 0.25;
                velocity_x *= 0.2f;
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -160.0)
                DEACTIVATE_AND_RETURN();
            velocity_y -= 1.0;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 1:
            rotation_z += 15.0;
            if (color_alpha <= 5)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 5;
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        case 2:
            count_projectile_graze(0);
            scale_x -= 0.01f;
            scale_y = scale_x;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
            FINISH();
        case 3:
            scale_x += 0.02f;
            scale_y = scale_x;
            if (sequence_time > 0) {
                if (color_blue <= 20) {
                    color_green -= 20;
                    color_blue -= 20;
                } else {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_green = 0;
                    color_blue = 0;
                    color_alpha -= 20;
                }
            }
            break;
        case 4:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (sequence_time >= 0) {
                if (color_blue >= 30) {
                    color_green -= 30;
                    color_blue -= 30;
                } else {
                    color_green = 0;
                    color_blue = 0;
                }
                if (color_alpha < 25)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 25;
            }
            break;
        case 5:
            if (sequence_time % 2 == 0) {
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectNingyouKasou, position_x,
                                                50 * sequence_time + position_y, facing, 1, packet,
                                                3);
            }
            if (sequence_time == 4)
                DEACTIVATE_AND_RETURN();
            break;
        }
        FINISH();
    }
    case AliceObjectOoedoKarakuriDoll: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if ((owner_character->current_action == AliceSkillOoedoKarakuriDoll ||
                 owner_character->current_action == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
                owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                select_sequence(6);
                velocity_x = 0.0f;
                velocity_y = 7.5f;
                return;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            if (position_y + velocity_y <= stage_surface_height_at_x(this)) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -160.0)
                DEACTIVATE_AND_RETURN();
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 1: {
            if ((owner_character->current_action == AliceSkillOoedoKarakuriDoll ||
                 owner_character->current_action == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
                owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                select_sequence(6);
                velocity_x = 0.0f;
                velocity_y = 7.5f;
                return;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            velocity_x = 2.0f;
            velocity_y = 0.0f;
            if (position_y > stage_surface_height_at_x(this)) {
                select_sequence(0);
                return;
            }
            if (owner_character->skill_levels[AliceLevelOoedoKarakuriDoll] >= 2 && flag_0 == 0) {
                th105::Character *target = attack_state.opponent;
                double dx = (target->position_x - static_cast<double>(position_x)) * facing;
                if (dx <= 200.0 && dx >= 0.0 && target->position_y > position_y) {
                    flag_0 = 1;
                    select_sequence(7);
                    velocity_x = 4.0f;
                    velocity_y =
                        (owner_character->skill_levels[AliceLevelOoedoKarakuriDoll] - 2.0) * 4.0 +
                        7.0;
                    return;
                }
            }
            if ((square_float_value(position_x - attack_state.opponent->position_x) <= 2500.0 &&
                 square_float_value(position_y - attack_state.opponent->position_y) <= 10000.0) ||
                position_y < stage_surface_height_at_x(this) || attack_state.health < 0) {
                publish_battle_layout_scalar(10.0f);
                select_sequence(6);
                stage_projection_enabled = 0;
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectOoedoKarakuriDoll, position_x,
                                                position_y, facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(6);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 12.0f;
                velocity_x = -10.0f;
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -160.0)
                DEACTIVATE_AND_RETURN();
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 2:
            count_projectile_graze(0);
            scale_x -= 0.01f;
            scale_y = scale_x;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
            FINISH();
        case 3:
            scale_x += 0.02f;
            scale_y = scale_x;
            if (sequence_time > 0) {
                if (color_blue <= 20) {
                    color_green -= 20;
                    color_blue -= 20;
                } else {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_green = 0;
                    color_blue = 0;
                    color_alpha -= 20;
                }
            }
            break;
        case 4:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (sequence_time >= 0) {
                if (color_blue >= 30) {
                    color_green -= 30;
                    color_blue -= 30;
                } else {
                    color_green = 0;
                    color_blue = 0;
                }
                if (color_alpha < 25)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 25;
            }
            break;
        case 5:
            if (sequence_time % 2 == 0) {
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectOoedoKarakuriDoll, position_x,
                                                50 * sequence_time + position_y, facing, 1, packet,
                                                3);
            }
            if (sequence_time == 4)
                DEACTIVATE_AND_RETURN();
            break;
        case 6:
            rotation_z += 15.0;
            if (color_alpha <= 5)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 5;
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        case 7: {
            if ((owner_character->current_action == AliceSkillOoedoKarakuriDoll ||
                 owner_character->current_action == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
                owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                select_sequence(6);
                velocity_x = 0.0f;
                velocity_y = 7.5f;
                return;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            velocity_y -= 0.5;
            if (velocity_y + position_y <= stage_surface_height_at_x(this)) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
            if ((square_float_value(position_x - attack_state.opponent->position_x) <= 10000.0 &&
                 square_float_value(position_y - attack_state.opponent->position_y) <= 10000.0) ||
                attack_state.health < 0) {
                publish_battle_layout_scalar(10.0f);
                select_sequence(6);
                stage_projection_enabled = 0;
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectOoedoKarakuriDoll, position_x,
                                                position_y, facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(6);
                velocity_y = 12.0f;
                velocity_x = -10.0f;
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -160.0)
                DEACTIVATE_AND_RETURN();
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 8: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            velocity_y -= 0.5;
            if (velocity_y + position_y <= stage_surface_height_at_x(this) ||
                (square_float_value(position_x - attack_state.opponent->position_x) <= 2500.0 &&
                 square_float_value(position_y - attack_state.opponent->position_y) <= 10000.0) ||
                position_y < stage_surface_height_at_x(this) || attack_state.health < 0) {
                publish_battle_layout_scalar(10.0f);
                select_sequence(6);
                stage_projection_enabled = 0;
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectOoedoKarakuriDoll, position_x,
                                                position_y, facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(6);
                velocity_y = 12.0f;
                velocity_x = -10.0f;
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -160.0)
                DEACTIVATE_AND_RETURN();
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 9: {
            if ((owner_character->current_action == AliceSkillOoedoKarakuriDoll ||
                 owner_character->current_action == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
                owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                select_sequence(6);
                velocity_x = 0.0f;
                velocity_y = 7.5f;
                return;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            if (position_y + velocity_y <= stage_surface_height_at_x(this)) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -160.0)
                DEACTIVATE_AND_RETURN();
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 10: {
            if ((owner_character->current_action == AliceSkillOoedoKarakuriDoll ||
                 owner_character->current_action == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
                owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                select_sequence(6);
                velocity_x = 0.0f;
                velocity_y = 7.5f;
                return;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            velocity_x = owner_character->skill_levels[AliceLevelOoedoKarakuriDoll] + 3.0;
            velocity_y = 0.0f;
            if (position_y > stage_surface_height_at_x(this)) {
                select_sequence(0);
                return;
            }
            if (owner_character->skill_levels[AliceLevelOoedoKarakuriDoll] >= 2) {
                th105::Character *target = attack_state.opponent;
                double dx = (target->position_x - static_cast<double>(position_x)) * facing;
                if (dx <= 200.0 && dx >= 0.0 && target->position_y <= position_y) {
                    select_sequence(8);
                    emit_effect(CommonEffectHitA, position_x, position_y, facing, 1);
                    owner_character->dispatch_indexed_event_member(th105::SystemSoundHitA);
                    velocity_x += 3.0;
                    velocity_y = 4.0f;
                    return;
                }
            }
            if ((square_float_value(position_x - attack_state.opponent->position_x) <= 2500.0 &&
                 square_float_value(position_y - attack_state.opponent->position_y) <= 10000.0) ||
                position_y < stage_surface_height_at_x(this) || attack_state.health < 0) {
                publish_battle_layout_scalar(10.0f);
                select_sequence(6);
                stage_projection_enabled = 0;
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(AliceObjectOoedoKarakuriDoll, position_x,
                                                position_y, facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(6);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 12.0f;
                velocity_x = -10.0f;
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -160.0)
                DEACTIVATE_AND_RETURN();
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        }
        FINISH();
    }
    case AliceObjectNingyouOkisou: {
        attack_state.skill_index = 2;
        if (sequence_index <= 4 &&
            (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 3) ||
             attack_state.health <= -500))
            select_sequence(5);
        if (sequence_index == 0) {
            rotation_z += 20.0;
            if (sequence_time == 18) {
                velocity_y = 0.0f;
                velocity_x = 0.0f;
                rotation_z = 0.0f;
                next_sequence_block();
                draw_layer = 1;
                return;
            }
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            if (position_y < 0.0f)
                position_y = 0.0f;
        }
        if (sequence_index == 1 &&
            sequence_time >= static_cast<short>(spawn_params[SpawnParamDelay3] + 20.0)) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2) {
            rotation_z += 40.0;
            if (sequence_time >= 9) {
                rotation_z = 0.0f;
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 3) {
            if (sequence_time == 0) {
                owner_character->dispatch_character_wave_handle(7);
                spawn_params[SpawnParamHeading] = 45.0f;
                spawn_params[SpawnParamSpeed] = 55.0f;
            }
            spawn_params[SpawnParamSpeed] -= 5.0;
            if (spawn_params[SpawnParamSpeed] < -0.5f) {
                spawn_params[SpawnParamSpeed] = -0.5f;
                attack_state.remaining_hits = 0;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            count_projectile_graze(0);
            if (attack_state.round_damage > 0) {
                select_sequence(4);
                return;
            }
            if (sequence_time >= 90) {
                next_sequence_block();
                draw_layer = -1;
                if (position_x - owner_character->position_x > 0.0f)
                    facing = -1;
                if (position_x - owner_character->position_x < 0.0f)
                    facing = 1;
                return;
            }
            STEP_POSITION();
        }
        if (sequence_index == 4) {
            if (update_owner_tracking_and_proximity())
                return;
            position_x = velocity_x + position_x;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 5) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 6 && update_from_owner_and_target(5))
            return;
        FINISH();
    }
    case AliceObjectNingyouSensou: {
        {
            attack_state.skill_index = 6;
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst && sequence_index <= 1)
                select_sequence(3);
            if (sequence_index == 0) {
                STEP_POSITION();
            }
            if (sequence_index >= 1 && sequence_index <= 2) {
                velocity_x -= 2.0;
                int collision = attack_state.collision_result;
                if (collision != 0) {
                    if (owner_character->current_action >= AliceSkillNingyouSensou &&
                        owner_character->current_action <= AliceSkillNingyouSensou + 4)
                        owner_character->attack_state.collision_result = collision;
                }
                if (velocity_x < -0.5f)
                    velocity_x = -0.5f;
                if (velocity_x <= 0.0f && sequence_index == 1) {
                    attack_state.remaining_hits = 0;
                    select_sequence(2);
                }
                STEP_POSITION();
            }
            if (sequence_index == 2) {
                if (color_alpha < 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
            if (sequence_index == 3) {
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (sequence_index == 4) {
                scale_x += 0.05f;
                scale_y *= 0.8f;
                if (scale_y <= 0.01f)
                    DEACTIVATE_AND_RETURN();
                velocity_x = 10.0f;
                position_x = facing * 10.0 + position_x;
            }
            if (sequence_index == 5) {
                scale_x += 0.05f;
                scale_y = scale_x;
                if (color_alpha < 30)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 30;
            }
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                velocity_x = 25.0f;
                owner_character->dispatch_character_wave_handle(12);
                float packet[3] = {0.0f, 0.0f, 4.0f};
                spawn_unparented_related_object(AliceObjectNingyouSensou,
                                                (130 * facing) + position_x, position_y + 4.0,
                                                facing, draw_layer, packet, 3);
            }
            return;
        }
    }
    case Alice::COMMANDED_DOLL: {
        attack_state.skill_index = 3;
        if (sequence_index <= 2 &&
            (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 3) ||
             attack_state.health <= -750))
            select_sequence(3);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamHeading] -= 2.0;
            spawn_params[SpawnParamSpeed] -= 1.0;
            if (spawn_params[SpawnParamSpeed] < 0.0f) {
                spawn_params[SpawnParamSpeed] = 0.0f;
                next_sequence_block();
                return;
            }
            STEP_POSITION();
            if (position_y < 0.0f)
                position_y = 0.0f;
        }
        if (sequence_index == 1) {
            th105::Character *target = attack_state.opponent;
            angle_2 =
                -atan2_degrees(target->position_y + 100.0 - position_y,
                               (target->position_x - static_cast<double>(position_x)) * facing);
            set_velocity_polar(angle_2, 2.0f);
            if (sequence_time == 0) {
                float packet[3] = {0.0f, 0.0f, 5.0f};
                spawn_parented_related_object(Alice::COMMANDED_DOLL, position_x, position_y, facing,
                                              1, packet, 3);
            }
            if (sequence_time % 15 == 0)
                owner_character->dispatch_character_wave_handle(4);
            count_projectile_graze(0);
            if (attack_state.round_damage > 0) {
                select_sequence(3);
                return;
            }
            if (attack_state.collision_result != 0 && ++count_0 >= 4) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time >=
                    5 * (owner_character->skill_levels[AliceLevelNingyouShinki] + 18) ||
                attack_state.remaining_hits <= 0) {
                next_sequence_block();
                draw_layer = -1;
                if (position_x - owner_character->position_x > 0.0f)
                    facing = -1;
                if (position_x - owner_character->position_x < 0.0f)
                    facing = 1;
                return;
            }
            position_x = velocity_x * static_cast<double>(facing) + position_x;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 2) {
            if (update_owner_tracking_and_proximity())
                return;
            position_x = velocity_x + position_x;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 3) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 4 && update_from_owner_and_target(3))
            return;
        if (sequence_index == 5) {
            rotation_z += 25.0;
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            if (parent_object->sequence_index == 1) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                scale_x += 0.1f;
                if (scale_x > 3.0f)
                    scale_x = 2.5f;
                scale_y = scale_x;
                if (color_alpha <= 225)
                    color_alpha += 30;
                else
                    color_alpha = 255;
            } else {
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                scale_x += 0.1f;
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            TURN_TO_OWNER();
        }
        return;
    }
    case Alice::DOLL_CHAIN_PROJECTILE: {
        switch (sequence_index) {
        case 0:
        case 3: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            float trail[3] = {0.0f, 0.0f, 1.0f};
            spawn_unparented_related_object(Alice::DOLL_CHAIN_PROJECTILE, position_x, position_y,
                                            facing, 1, trail, 3);
            count_projectile_graze(0);
            short count = owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
            if (count > 0) {
                double dySquared =
                    square_float_value(position_y - owner_character->placed_doll_y[count - 1]);
                double distance =
                    square_float_value(
                        position_x -
                        owner_character->placed_doll_x
                            [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1]) +
                    dySquared;
                if (square_int_value(35) >= distance) {
                    position_x = owner_character->placed_doll_x
                                     [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1];
                    position_y = owner_character->placed_doll_y
                                     [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1];
                    owner_character->placed_doll_consumed
                        [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1] = 1;
                    if (owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] == 1) {
                        spawn_params[SpawnParamHeading] = -atan2_degrees(
                            attack_state.opponent->position_y - position_y + 100.0,
                            (attack_state.opponent->position_x - static_cast<double>(position_x)) *
                                facing);
                    } else {
                        spawn_params[SpawnParamHeading] = -atan2_degrees(
                            owner_character->placed_doll_y
                                    [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 2] -
                                position_y,
                            (owner_character->placed_doll_x
                                 [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 2] -
                             static_cast<double>(position_x)) *
                                facing);
                    }
                    --owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    float packet[3] = {0.0f, 0.0f, 2.0f};
                    spawn_unparented_related_object(Alice::DOLL_CHAIN_PROJECTILE, position_x,
                                                    position_y, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(13);
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x = velocity_x * static_cast<double>(facing) + position_x;
            position_y = velocity_y + position_y;
            if (owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] <= 0 &&
                (position_x < -100.0f || position_x > 1380.0f || position_y > 1060.0f ||
                 position_y < -260.0f))
                DEACTIVATE_AND_RETURN();
            break;
        }
        case 1:
        case 4:
            scale_x *= 0.98f;
            scale_y = scale_x;
            if (color_alpha <= 5)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            break;
        case 2:
            scale_x += growth_0;
            scale_y = scale_x;
            growth_0 -= 0.2f;
            if (growth_0 < 0.05f)
                growth_0 = 0.05f;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
            break;
        case 5:
        case 6: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5))
                DEACTIVATE_AND_RETURN();
            float trail[3] = {0.0f, 0.0f, 1.0f};
            spawn_unparented_related_object(Alice::DOLL_CHAIN_PROJECTILE, position_x, position_y,
                                            facing, 1, trail, 3);
            count_projectile_graze(0);
            short count = owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
            if (count > 0) {
                double dySquared =
                    square_float_value(position_y - owner_character->placed_doll_y[count - 1]);
                double distance =
                    square_float_value(
                        position_x -
                        owner_character->placed_doll_x
                            [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1]) +
                    dySquared;
                if (square_int_value(15) >= distance) {
                    position_x = owner_character->placed_doll_x
                                     [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1];
                    position_y = owner_character->placed_doll_y
                                     [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1];
                    owner_character->placed_doll_consumed
                        [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 1] = 1;
                    if (owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] == 1) {
                        spawn_params[SpawnParamHeading] = -atan2_degrees(
                            attack_state.opponent->position_y - position_y + 100.0,
                            (attack_state.opponent->position_x - static_cast<double>(position_x)) *
                                facing);
                    } else {
                        spawn_params[SpawnParamHeading] = -atan2_degrees(
                            owner_character->placed_doll_y
                                    [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 2] -
                                position_y,
                            (owner_character->placed_doll_x
                                 [owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] - 2] -
                             static_cast<double>(position_x)) *
                                facing);
                    }
                    --owner_character->doll_counters[Alice::PLACED_DOLL_COUNT];
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    float packet[3] = {0.0f, 0.0f, 2.0f};
                    spawn_unparented_related_object(Alice::DOLL_CHAIN_PROJECTILE, position_x,
                                                    position_y, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(13);
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x = velocity_x * static_cast<double>(facing) + position_x;
            position_y = velocity_y + position_y;
            if (owner_character->doll_counters[Alice::PLACED_DOLL_COUNT] <= 0 &&
                (position_x < -100.0f || position_x > 1380.0f || position_y > 1060.0f ||
                 position_y < -260.0f))
                DEACTIVATE_AND_RETURN();
            break;
        }
        }
        FINISH();
    }
    case AliceObjectSummonOrbitDoll: {
        if (sequence_index == 0) {
            radius_0 += speed_1;
            speed_1 -= 1.5;
            if (speed_1 < 0.0f)
                speed_1 = 0.0f;
            facing = owner_character->facing;
            position_x =
                lookup_orientation_cosine_quantized_abs((4 * owner_character->doll_orbit_phase) +
                                                        spawn_params[SpawnParamOrdinal2] * 120.0) *
                    radius_0 +
                owner_character->position_x;
            position_y =
                lookup_orientation_sine_quantized_abs((4 * owner_character->doll_orbit_phase) +
                                                      spawn_params[SpawnParamOrdinal2] * 120.0) *
                    radius_0 * 0.25 +
                (owner_character->position_y + 100.0);
            draw_layer = static_cast<int>((4 * owner_character->doll_orbit_phase) +
                                          spawn_params[SpawnParamOrdinal2] * 120.0) %
                                     360 >
                                 180
                             ? 1
                             : -1;
            if (owner_character->attack_state.health <= 0) {
                next_sequence_block();
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            if (owner_character->current_action == Alice::COMMAND_ONE_ORBIT_DOLL &&
                owner_character->orbit_doll_command_pending == 1) {
                short count = owner_character->doll_counters[Alice::ORBIT_DOLL_COUNT];
                if (static_cast<double>(count) == spawn_params[SpawnParamOrdinal2]) {
                    owner_character->doll_counters[Alice::ORBIT_DOLL_COUNT] = count - 1;
                    owner_character->orbit_doll_command_pending = 0;
                    set_action(AliceObjectOrbitDollActivation);
                    select_sequence(0);
                    sequence_time = 0;
                    return;
                }
            }
            if (owner_character->current_action == Alice::COMMAND_ALL_ORBIT_DOLLS &&
                owner_character->orbit_doll_command_pending == 1) {
                --owner_character->doll_counters[Alice::ORBIT_DOLL_COUNT];
                set_action(AliceObjectOrbitDollAllActivation);
                select_sequence(0);
                sequence_time = 0;
                return;
            }
        }
        if (sequence_index == 1) {
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        FINISH();
    }
    case AliceObjectOrbitDollActivation: {
        {
            ::Alice *owner = owner_character;
            if (owner->current_action > FighterLastBeforeHitReaction &&
                owner->current_action < FighterStandingGuardFirst && sequence_index <= 3) {
                select_sequence(4);
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            if (sequence_index == 0) {
                dx_squared_0 =
                    (static_cast<double>(50 * owner->facing) + owner->position_x - position_x) *
                    (static_cast<double>(50 * owner->facing) + owner->position_x - position_x);
                dy_squared_1 = (owner->position_y + 115.0 - position_y) *
                               (owner->position_y + 115.0 - position_y);
                separation_2 = sqrt_float_value(dy_squared_1 + dx_squared_0);
                spawn_params[SpawnParamHeading] = -atan2_degrees(
                    owner->position_y + 115.0 - position_y,
                    static_cast<double>(50 * owner->facing) + owner->position_x - position_x);
                spawn_params[SpawnParamSpeed] = separation_2 * 0.2f;
                if (spawn_params[SpawnParamSpeed] > 50.0f)
                    spawn_params[SpawnParamSpeed] = 50.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (velocity_x < 0.0f)
                    facing = -1;
                else
                    facing = 1;
                if (sequence_time >= 16) {
                    next_sequence_block();
                    facing = owner_character->facing;
                    position_x = static_cast<double>(50 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 115.0;
                    return;
                }
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 1) {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                    float packet[3] = {0.0f, 0.0f, 5.0f};
                    spawn_parented_related_object(AliceObjectOrbitDollActivation,
                                                  static_cast<double>(60 * facing) + position_x,
                                                  position_y + 5.0, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(9);
                }
                position_x = static_cast<double>(50 * facing) + owner_character->position_x;
                position_y = owner_character->position_y + 115.0;
            }
            if (sequence_index == 1) {
                if (owner_character->current_action != Alice::COMMAND_ONE_ORBIT_DOLL ||
                    owner_character->sequence_index >= 3) {
                    dx_squared_0 = 0.0f;
                    dy_squared_1 = 0.0f;
                    separation_2 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 3) {
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 4) {
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (sequence_index == 5) {
                if (state_0 == 0) {
                    if (sequence_time < 40) {
                        if (parent_object) {
                            position_x =
                                static_cast<double>(60 * facing) + parent_object->position_x;
                            position_y = parent_object->position_y + 5.0;
                        }
                        scale_x = (sequence_time & 2) * static_cast<double>(0.2f) + 1.0;
                        scale_y = scale_x;
                    } else
                        state_0 = 1;
                    if (owner_character->current_action > FighterLastBeforeHitReaction &&
                        owner_character->current_action < FighterStandingGuardFirst)
                        DEACTIVATE_AND_RETURN();
                    if (owner_character->current_action != Alice::COMMAND_ONE_ORBIT_DOLL ||
                        sequence_index == 3)
                        state_0 = 1;
                }
                if (state_0 == 1) {
                    scale_x *= 0.85f;
                    scale_y = scale_x;
                    if (scale_x < 0.02f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            if (sequence_index == 6) {
                if (owner_character->current_action <= FighterLastBeforeHitReaction ||
                    owner_character->current_action >= FighterStandingGuardFirst) {
                    if (state_0 <= 1 &&
                        owner_character->current_action != Alice::COMMAND_ONE_ORBIT_DOLL)
                        state_0 = 2;
                } else if (state_0 <= 1) {
                    for (int index = 0; index < 30; ++index) {
                        double centerY = position_y + 10.0;
                        emit_effect(CommonEffectSmallOrb,
                                    RANDOM_FLOAT(20) +
                                        (static_cast<double>(40 * index * facing) + position_x),
                                    centerY - RANDOM_FLOAT(20), facing, 1);
                    }
                    DEACTIVATE_AND_RETURN();
                }
                if (state_0 == 0) {
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                    }
                    scale_y += 0.1f;
                    if (scale_y > 0.7f) {
                        scale_y = 0.7f;
                        state_0 = 1;
                        attack_state.remaining_hits = 10;
                        return;
                    }
                }
                if (state_0 == 1) {
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                        if (parent_object->state_0 == 1)
                            state_0 = 2;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 3) {
                        count_1 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                if (state_0 == 2) {
                    attack_state.remaining_hits = 0;
                    scale_y *= 0.85f;
                    if (scale_y <= 0.01f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            FINISH();
        }
    }
    case AliceObjectOrbitDollAllActivation: {
        {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst &&
                sequence_index <= 3) {
                select_sequence(4);
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            if (sequence_index == 0) {
                float desiredX = lookup_orientation_cosine_quantized_abs(
                                     (3 * owner_character->doll_orbit_phase) +
                                     spawn_params[SpawnParamOrdinal2] * 120.0) *
                                     20.0 +
                                 (static_cast<double>(75 * owner_character->facing) +
                                  owner_character->position_x);
                float desiredY = lookup_orientation_sine_quantized_abs(
                                     (3 * owner_character->doll_orbit_phase) +
                                     spawn_params[SpawnParamOrdinal2] * 120.0) *
                                     80.0 +
                                 (owner_character->position_y + 100.0);
                double dx = desiredX - position_x;
                dx_squared_0 = dx * dx;
                double dy = desiredY - position_y;
                dy_squared_1 = dy * dy;
                separation_2 = sqrt_float_value(dy_squared_1 + dx_squared_0);
                spawn_params[SpawnParamHeading] =
                    -atan2_degrees(desiredY - position_y, desiredX - position_x);
                spawn_params[SpawnParamSpeed] = separation_2 * 0.2f;
                if (spawn_params[SpawnParamSpeed] > 50.0f)
                    spawn_params[SpawnParamSpeed] = 50.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (velocity_x < 0.0f)
                    facing = -1;
                else
                    facing = 1;
                if (sequence_time >= 16) {
                    next_sequence_block();
                    facing = owner_character->facing;
                    position_x = desiredX;
                    position_y = desiredY;
                    return;
                }
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 1) {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                    float packet[3] = {0.0f, 0.0f, 5.0f};
                    spawn_parented_related_object(AliceObjectOrbitDollAllActivation,
                                                  static_cast<double>(60 * facing) + position_x,
                                                  position_y + 5.0, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(9);
                }
                float desiredX = lookup_orientation_cosine_quantized_abs(
                                     (3 * owner_character->doll_orbit_phase) +
                                     spawn_params[SpawnParamOrdinal2] * 120.0) *
                                     20.0 +
                                 (static_cast<double>(75 * owner_character->facing) +
                                  owner_character->position_x);
                float desiredY = lookup_orientation_sine_quantized_abs(
                                     (3 * owner_character->doll_orbit_phase) +
                                     spawn_params[SpawnParamOrdinal2] * 120.0) *
                                     80.0 +
                                 (owner_character->position_y + 100.0);
                position_x = desiredX;
                position_y = desiredY;
            }
            if (sequence_index == 1) {
                if (owner_character->current_action != Alice::COMMAND_ALL_ORBIT_DOLLS ||
                    owner_character->sequence_index >= 3) {
                    dx_squared_0 = 0.0f;
                    dy_squared_1 = 0.0f;
                    separation_2 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 3) {
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 4) {
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (sequence_index == 5) {
                if (state_0 == 0) {
                    if (sequence_time < 40) {
                        if (parent_object) {
                            position_x =
                                static_cast<double>(60 * facing) + parent_object->position_x;
                            position_y = parent_object->position_y + 5.0;
                        }
                        scale_x = (sequence_time & 2) * static_cast<double>(0.2f) + 1.0;
                        scale_y = scale_x;
                    } else
                        state_0 = 1;
                    if (owner_character->current_action > FighterLastBeforeHitReaction &&
                        owner_character->current_action < FighterStandingGuardFirst)
                        DEACTIVATE_AND_RETURN();
                    if (owner_character->current_action != Alice::COMMAND_ALL_ORBIT_DOLLS ||
                        sequence_index == 3)
                        state_0 = 1;
                }
                if (state_0 == 1) {
                    scale_x *= 0.85f;
                    scale_y = scale_x;
                    if (scale_x < 0.02f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            if (sequence_index == 6) {
                if (owner_character->current_action <= FighterLastBeforeHitReaction ||
                    owner_character->current_action >= FighterStandingGuardFirst) {
                    if (state_0 <= 1 &&
                        owner_character->current_action != Alice::COMMAND_ALL_ORBIT_DOLLS)
                        state_0 = 2;
                } else if (state_0 <= 1) {
                    for (int index = 0; index < 20; ++index) {
                        double centerY = position_y + 10.0;
                        emit_effect(CommonEffectSmallOrb,
                                    RANDOM_FLOAT(30) +
                                        (static_cast<double>(60 * index * facing) + position_x),
                                    centerY - RANDOM_FLOAT(20), facing, 1);
                    }
                    DEACTIVATE_AND_RETURN();
                }
                if (state_0 == 0) {
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                    }
                    scale_y += 0.1f;
                    if (scale_y > 0.7f) {
                        scale_y = 0.7f;
                        state_0 = 1;
                        attack_state.remaining_hits = 10;
                        return;
                    }
                }
                if (state_0 == 1) {
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                        if (parent_object->state_0 == 1)
                            state_0 = 2;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 3) {
                        count_1 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                if (state_0 == 2) {
                    attack_state.remaining_hits = 0;
                    scale_y *= 0.85f;
                    if (scale_y <= 0.01f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            FINISH();
        }
    }
    case AliceObjectMelee: {
        {
            switch (sequence_index) {
            case 1:
            case 2:
            case 3: {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 3) {
                    select_sequence(4);
                    return;
                }
                if (owner_character->current_action != FighterAttackFarA && sequence_index <= 2) {
                    select_sequence(3);
                    offset_0 = 0.0f;
                    return;
                }
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                    sequence_index == 1) {
                    velocity_x = 30.0f;
                    velocity_y = 5.0f;
                }
                if (sequence_index <= 2) {
                    velocity_x -= 3.0;
                    if (velocity_x <= 1.0f)
                        velocity_x = 1.0f;
                    velocity_y -= 0.5;
                    if (velocity_y < 0.5f)
                        velocity_y = 0.5f;
                    offset_0 = facing * velocity_x + offset_0;
                    offset_1 += velocity_y;
                    position_x =
                        static_cast<double>(30 * facing) + owner_character->position_x + offset_0;
                    position_y = owner_character->position_y + 100.0 + offset_1;
                    owner_character->attack_state.collision_result = attack_state.collision_result;
                    if (sequence_index == 2 && sequence_time % 2 == 0 && frame_index >= 1) {
                        angle_2 = RANDOM_FLOAT(90) - 45.0;
                        float packet[3] = {angle_2, 0.0f, 5.0f};
                        spawn_unparented_related_object(
                            AliceObjectMelee,
                            lookup_orientation_cosine_quantized_abs(-angle_2) * 100.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-angle_2) * 100.0 + position_y,
                            facing, 1, packet, 3);
                    }
                }
                if (sequence_index == 3) {
                    if (update_owner_tracking_and_proximity())
                        return;
                    position_x = velocity_x + position_x;
                    position_y = velocity_y + position_y;
                }
                break;
            }
            case 4:
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
                break;
            case 5:
                scale_x += 0.01f;
                scale_y *= 0.8f;
                if (scale_y <= 0.05f)
                    DEACTIVATE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], 15.0f);
                STEP_POSITION();
                break;
            case 6:
            case 7:
            case 8: {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 7) {
                    select_sequence(4);
                    offset_0 = 0.0f;
                    return;
                }
                if (owner_character->current_action != FighterAttack6A && sequence_index <= 7) {
                    select_sequence(3);
                    offset_0 = 0.0f;
                    offset_1 = 0.0f;
                    return;
                }
                if (sequence_index == 6) {
                    if (parent_object) {
                        position_x =
                            static_cast<double>(facing) * offset_0 + parent_object->position_x;
                        position_y = parent_object->position_y + offset_1;
                        offset_0 = lookup_orientation_cosine_quantized_abs(
                                       spawn_params[SpawnParamHeading]) *
                                       5.0 +
                                   offset_0;
                        offset_1 =
                            lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                                15.0 +
                            offset_1;
                    } else {
                        select_sequence(3);
                        if (position_x - owner_character->position_x > 0.0f)
                            facing = -1;
                        if (position_x - owner_character->position_x < 0.0f)
                            facing = 1;
                        offset_0 = 0.0f;
                        offset_1 = 0.0f;
                        return;
                    }
                }
                if (sequence_index == 7) {
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        float packet[3] = {0.0f, 0.0f, 9.0f};
                        spawn_unparented_related_object(
                            AliceObjectMelee,
                            (lookup_orientation_cosine_quantized_abs(
                                 spawn_params[SpawnParamHeading]) *
                                 5.0 +
                             135.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                                    15.0 +
                                position_y + 3.0,
                            facing, 1, packet, 3);
                    }
                    if (parent_object) {
                        position_x =
                            offset_0 * static_cast<double>(facing) + parent_object->position_x;
                        position_y = parent_object->position_y + offset_1;
                    } else {
                        select_sequence(3);
                        if (position_x - owner_character->position_x > 0.0f)
                            facing = -1;
                        if (position_x - owner_character->position_x < 0.0f)
                            facing = 1;
                        offset_0 = 0.0f;
                        offset_1 = 0.0f;
                        return;
                    }
                }
                if (sequence_index == 8) {
                    if (((owner_character->current_action > FighterLastBeforeHitReaction &&
                          owner_character->current_action < FighterStandingGuardFirst) ||
                         owner_character->current_action != FighterAttack6A) &&
                        frame_index <= 1) {
                        set_sequence_frame(2);
                        return;
                    }
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        attack_state.remaining_hits = 1;
                        attack_state.collision_result = 0;
                        velocity_x = 30.0f;
                        velocity_y = 0.0f;
                    }
                    velocity_x -= 3.0;
                    if (velocity_x <= 0.5f)
                        velocity_x = 0.5f;
                    offset_0 = facing * velocity_x + offset_0;
                    offset_1 = velocity_y + offset_1;
                    position_x =
                        static_cast<double>(110 * facing) + owner_character->position_x + offset_0;
                    position_y = owner_character->position_y + 105.0 + offset_1;
                    owner_character->attack_state.collision_result = attack_state.collision_result;
                    if (frame_index == 2 && frame_timer == 10)
                        DEACTIVATE_AND_RETURN();
                }
                break;
            }
            case 9:
                scale_x += 0.05f;
                scale_y *= 0.85f;
                if (color_alpha < 15)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 15;
                velocity_x = 10.0f;
                position_x = facing * 10.0 + position_x;
                break;
            case 10:
                if (update_from_owner_and_target(4))
                    return;
                break;
            case 11:
            case 12: {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    select_sequence(4);
                    rotation_z = 0.0f;
                    offset_0 = 0.0f;
                    return;
                }
                if (owner_character->current_action != FighterAttack3A) {
                    select_sequence(3);
                    rotation_z = 0.0f;
                    offset_0 = 0.0f;
                    offset_1 = 0.0f;
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] -= 4.0;
                if (spawn_params[SpawnParamSpeed] <= 1.0f)
                    spawn_params[SpawnParamSpeed] = 1.0f;
                offset_0 = velocity_x * static_cast<double>(facing) + offset_0;
                offset_1 = velocity_y + offset_1;
                position_x =
                    static_cast<double>(30 * facing) + owner_character->position_x + offset_0;
                position_y = owner_character->position_y + 100.0 + offset_1;
                int collision = attack_state.collision_result;
                if (collision != 0)
                    owner_character->attack_state.collision_result = collision;
                if (sequence_index == 12) {
                    if (sequence_time >= 3)
                        attack_state.remaining_hits = 0;
                    if (sequence_time >= 10) {
                        select_sequence(3);
                        rotation_z = 0.0f;
                        offset_0 = 0.0f;
                        offset_1 = 0.0f;
                        return;
                    }
                }
                break;
            }
            case 13:
                scale_x += 0.05f;
                scale_y *= 0.85f;
                if (color_alpha < 15)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 15;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
                break;
            case 14:
            case 15:
            case 16: {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 15) {
                    select_sequence(4);
                    offset_0 = 0.0f;
                    return;
                }
                if (owner_character->current_action != FighterAirAttack6A && sequence_index <= 15) {
                    select_sequence(3);
                    offset_0 = 0.0f;
                    offset_1 = 0.0f;
                    return;
                }
                if (sequence_index == 14) {
                    if (parent_object) {
                        position_x =
                            static_cast<double>(facing) * offset_0 + parent_object->position_x;
                        position_y = parent_object->position_y + offset_1;
                        offset_0 = lookup_orientation_cosine_quantized_abs(
                                       spawn_params[SpawnParamHeading]) *
                                       5.0 +
                                   offset_0;
                        offset_1 =
                            lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                                15.0 +
                            offset_1;
                    } else {
                        select_sequence(3);
                        if (position_x - owner_character->position_x > 0.0f)
                            facing = -1;
                        if (position_x - owner_character->position_x < 0.0f)
                            facing = 1;
                        offset_0 = 0.0f;
                        offset_1 = 0.0f;
                        return;
                    }
                }
                if (sequence_index == 15) {
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        float packet[3] = {0.0f, 0.0f, 9.0f};
                        spawn_unparented_related_object(
                            AliceObjectMelee,
                            (lookup_orientation_cosine_quantized_abs(
                                 spawn_params[SpawnParamHeading]) *
                                 5.0 +
                             135.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                                    15.0 +
                                position_y + 3.0,
                            facing, 1, packet, 3);
                    }
                    if (parent_object) {
                        position_x =
                            offset_0 * static_cast<double>(facing) + parent_object->position_x;
                        position_y = parent_object->position_y + offset_1;
                    } else {
                        select_sequence(3);
                        if (position_x - owner_character->position_x > 0.0f)
                            facing = -1;
                        if (position_x - owner_character->position_x < 0.0f)
                            facing = 1;
                        offset_0 = 0.0f;
                        offset_1 = 0.0f;
                        return;
                    }
                }
                if (sequence_index == 16) {
                    if (((owner_character->current_action > FighterLastBeforeHitReaction &&
                          owner_character->current_action < FighterStandingGuardFirst) ||
                         owner_character->current_action != FighterAirAttack6A) &&
                        frame_index <= 1) {
                        set_sequence_frame(2);
                        return;
                    }
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        attack_state.remaining_hits = 1;
                        attack_state.collision_result = 0;
                        velocity_x = 30.0f;
                        velocity_y = 0.0f;
                    }
                    velocity_x -= 3.0;
                    if (velocity_x <= 0.5f)
                        velocity_x = 0.5f;
                    offset_0 = facing * velocity_x + offset_0;
                    offset_1 = velocity_y + offset_1;
                    position_x =
                        static_cast<double>(50 * facing) + owner_character->position_x + offset_0;
                    position_y = owner_character->position_y + 140.0 + offset_1;
                    owner_character->attack_state.collision_result = attack_state.collision_result;
                    if (frame_index == 2 && frame_timer == 10)
                        DEACTIVATE_AND_RETURN();
                }
                break;
            }
            case 17:
            case 18: {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 18) {
                    select_sequence(4);
                    offset_0 = 0.0f;
                    return;
                }
                if (owner_character->current_action != FighterAirAttack2A && sequence_index <= 18) {
                    select_sequence(3);
                    offset_0 = 0.0f;
                    offset_1 = 0.0f;
                    return;
                }
                if (sequence_index == 17) {
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        attack_state.remaining_hits = 0;
                        attack_state.collision_result = 0;
                    }
                    position_x = (offset_0 + 25.0) * facing + owner_character->position_x;
                    position_y = owner_character->position_y + 95.0 + offset_1;
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    offset_0 = velocity_x + offset_0;
                    offset_1 = velocity_y + offset_1;
                }
                if (sequence_index == 18) {
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        float packet[3] = {45.0f, 2.0f, 13.0f};
                        spawn_unparented_related_object(AliceObjectMelee, position_x, position_y,
                                                        facing, 1, packet, 3);
                        spawn_params[SpawnParamHeading] = 45.0f;
                        spawn_params[SpawnParamSpeed] = 30.0f;
                    }
                    position_x = (offset_0 + 25.0) * facing + owner_character->position_x;
                    position_y = owner_character->position_y + 95.0 + offset_1;
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    spawn_params[SpawnParamSpeed] -= 3.0;
                    if (spawn_params[SpawnParamSpeed] < 0.5f)
                        spawn_params[SpawnParamSpeed] = 0.5f;
                    if (sequence_time >= 8)
                        attack_state.remaining_hits = 0;
                    offset_0 = velocity_x + offset_0;
                    offset_1 = velocity_y + offset_1;
                    if (sequence_time >= 26) {
                        select_sequence(3);
                        offset_0 = 0.0f;
                        offset_1 = 0.0f;
                        return;
                    }
                }
                break;
            }
            case 19:
            case 20: {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    select_sequence(4);
                    return;
                }
                if (owner_character->current_action != FighterDashShotB && sequence_index <= 20) {
                    select_sequence(3);
                    offset_0 = 0.0f;
                    if (position_x - owner_character->position_x > 0.0f)
                        facing = -1;
                    if (position_x - owner_character->position_x < 0.0f)
                        facing = 1;
                    return;
                }
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                    sequence_index == 19) {
                    velocity_x = 30.0f;
                    velocity_y = 5.0f;
                }
                if (sequence_index <= 20) {
                    velocity_x -= 3.0;
                    if (velocity_x <= 1.0f)
                        velocity_x = 1.0f;
                    velocity_y -= 0.5;
                    if (velocity_y < 0.5f)
                        velocity_y = 0.5f;
                    offset_0 = facing * velocity_x + offset_0;
                    offset_1 += velocity_y;
                    position_x =
                        static_cast<double>(30 * facing) + owner_character->position_x + offset_0;
                    position_y = owner_character->position_y + 100.0 + offset_1;
                    owner_character->attack_state.collision_result = attack_state.collision_result;
                    if (sequence_index == 20 && sequence_time % 2 == 0 && frame_index >= 1) {
                        angle_2 = RANDOM_FLOAT(90) - 45.0;
                        float packet[3] = {angle_2, 0.0f, 5.0f};
                        spawn_unparented_related_object(
                            AliceObjectMelee,
                            lookup_orientation_cosine_quantized_abs(-angle_2) * 100.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-angle_2) * 100.0 + position_y,
                            facing, 1, packet, 3);
                    }
                }
                break;
            }
            case 21:
                if (sequence_time == 0) {
                    float packet[3] = {0.0f, 0.0f, 22.0f};
                    spawn_parented_related_object(AliceObjectMelee, position_x, position_y, facing,
                                                  1, packet, 3);
                }
                {
                    if (owner_character->current_action > FighterLastBeforeHitReaction &&
                        owner_character->current_action < FighterStandingGuardFirst) {
                        select_sequence(4);
                        return;
                    }
                    if (owner_character->current_action != FighterDashShotC) {
                        select_sequence(3);
                        if (position_x - owner_character->position_x > 0.0f)
                            facing = -1;
                        if (position_x - owner_character->position_x < 0.0f)
                            facing = 1;
                        offset_0 = 0.0f;
                        return;
                    }
                }
                position_x =
                    (lookup_orientation_cosine(10 * (18 - sequence_time)) * 150.0 + 150.0) *
                        facing +
                    owner_character->position_x;
                position_y = lookup_orientation_sine(10 * (18 - sequence_time)) * 25.0 +
                             (owner_character->position_y + 50.0);
                if (10 * sequence_time >= 180)
                    draw_layer = 1;
                if (10 * sequence_time == 170) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (10 * sequence_time == 190)
                    attack_state.remaining_hits = 0;
                if (attack_state.collision_result != 0)
                    owner_character->attack_state.collision_result = attack_state.collision_result;
                if (10 * sequence_time >= 350)
                    DEACTIVATE_AND_RETURN();
                break;
            case 22:
                if (parent_object) {
                    draw_layer = parent_object->draw_layer;
                    short phase = parent_object->sequence_index;
                    if (phase != 21 && phase != 23)
                        DEACTIVATE_AND_RETURN();
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    scale_y = scale_x;
                    if (color_alpha <= 225)
                        color_alpha += 30;
                    else
                        color_alpha = 255;
                } else {
                    if (color_alpha < 30)
                        DEACTIVATE_AND_RETURN();
                    scale_x += 0.1f;
                    color_alpha -= 30;
                    color_red -= 30;
                    color_green -= 30;
                }
                rotation_z += 25.0;
                break;
            case 23:
                if (sequence_time == 0) {
                    float packet[3] = {0.0f, 0.0f, 22.0f};
                    spawn_parented_related_object(AliceObjectMelee, position_x, position_y, facing,
                                                  1, packet, 3);
                }
                {
                    if (owner_character->current_action > FighterLastBeforeHitReaction &&
                        owner_character->current_action < FighterStandingGuardFirst) {
                        select_sequence(4);
                        return;
                    }
                    if (owner_character->current_action != FighterDashShotC) {
                        select_sequence(3);
                        if (position_x - owner_character->position_x > 0.0f)
                            facing = -1;
                        if (position_x - owner_character->position_x < 0.0f)
                            facing = 1;
                        offset_0 = 0.0f;
                        return;
                    }
                }
                position_x =
                    (lookup_orientation_cosine(10 * (sequence_time + 18)) * 150.0 + 150.0) *
                        facing +
                    owner_character->position_x;
                position_y = lookup_orientation_sine(10 * (sequence_time + 18)) * 25.0 +
                             (owner_character->position_y + 50.0);
                if (10 * sequence_time >= 180)
                    draw_layer = -1;
                if (10 * sequence_time == 170) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (10 * sequence_time == 190)
                    attack_state.remaining_hits = 0;
                if (attack_state.collision_result != 0)
                    owner_character->attack_state.collision_result = attack_state.collision_result;
                if (10 * sequence_time >= 350)
                    DEACTIVATE_AND_RETURN();
                break;
            case 24:
            case 25: {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 24) {
                    select_sequence(4);
                    offset_0 = 0.0f;
                    return;
                }
                if (owner_character->current_action != FighterAirAttack8A && sequence_index <= 24) {
                    select_sequence(3);
                    offset_0 = 0.0f;
                    offset_1 = 0.0f;
                    return;
                }
                if (sequence_index == 24) {
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        attack_state.remaining_hits = 0;
                        attack_state.collision_result = 0;
                    }
                    position_x = (offset_0 + 25.0) * facing + owner_character->position_x;
                    position_y = owner_character->position_y + 95.0 + offset_1;
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    offset_0 = velocity_x + offset_0;
                    offset_1 = velocity_y + offset_1;
                }
                if (sequence_index == 25) {
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                        float packet[3] = {-45.0f, 2.0f, 13.0f};
                        spawn_unparented_related_object(AliceObjectMelee, position_x, position_y,
                                                        facing, 1, packet, 3);
                        spawn_params[SpawnParamHeading] = -45.0f;
                        spawn_params[SpawnParamSpeed] = 30.0f;
                    }
                    position_x = (offset_0 + 30.0) * facing + owner_character->position_x;
                    position_y = owner_character->position_y + 120.0 + offset_1;
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    spawn_params[SpawnParamSpeed] -= 3.0;
                    if (spawn_params[SpawnParamSpeed] < 0.5f)
                        spawn_params[SpawnParamSpeed] = 0.5f;
                    if (sequence_time >= 8)
                        attack_state.remaining_hits = 0;
                    offset_0 = velocity_x + offset_0;
                    offset_1 = velocity_y + offset_1;
                    if (sequence_time >= 18) {
                        select_sequence(3);
                        offset_0 = 0.0f;
                        offset_1 = 0.0f;
                        return;
                    }
                }
                break;
            }
            }
            if (sequence_index < 150)
                advance_frame_and_dispatch();
            else
                advance_frame_and_dispatch(); // TRANSITIONAL: identical arms keep the 16-bit constant 150 live at this join until register allocation (docs/ALICE_OBJECT_UPDATE_2026_10_28.md).
            if (sequence_index == 2 && frame_index >= 1 && frame_timer == 0) {
                owner_character->dispatch_indexed_event_member(SystemSoundSwingLight);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (sequence_index == 20 && frame_index >= 1 && frame_timer == 0) {
                owner_character->dispatch_indexed_event_member(SystemSoundSwingLight);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (sequence_time == 0) {
                if (frame_timer == 0 && frame_index == 0 && sequence_index == 21)
                    select_sequence(3);
                if (sequence_time == 0) {
                    if (frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
                        if (position_x - owner_character->position_x > 0.0f)
                            facing = -1;
                        if (position_x - owner_character->position_x < 0.0f)
                            facing = 1;
                        offset_0 = 0.0f;
                    }
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                        sequence_index == 12) {
                        owner_character->dispatch_indexed_event_member(SystemSoundSwingLight);
                        float packet[3] = {spawn_params[SpawnParamHeading], 3.0f, 13.0f};
                        spawn_unparented_related_object(AliceObjectMelee, position_x, position_y,
                                                        facing, 1, packet, 3);
                    }
                }
            }
            return;
        }
    }
    case AliceObjectArtfulSacrifice: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index == 0) {
            rotation_z += 30.0;
            if (position_y + velocity_y <= stage_surface_height_at_x(this)) {
                publish_battle_layout_scalar(10.0f);
                next_sequence_block();
                float packet[3] = {0.0f, 0.0f, 2.0f};
                position_y = stage_surface_height_at_x(this);
                spawn_unparented_related_object(AliceObjectArtfulSacrifice, position_x, position_y,
                                                facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(21);
                velocity_y = -velocity_y * 0.5;
                velocity_x *= 0.2f;
                return;
            }
            velocity_y -= 1.0;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            rotation_z += 15.0;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
        }
        if (sequence_index == 2) {
            count_projectile_graze(0);
            scale_x -= 0.005f;
            scale_y = scale_x;
            if (color_alpha <= 5)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
        }
        if (sequence_index == 3) {
            scale_x += 0.2f;
            scale_y = scale_x;
            if (sequence_time > 0) {
                if (color_blue <= 25) {
                    color_green -= 25;
                    color_blue -= 25;
                } else {
                    if (color_alpha <= 25)
                        DEACTIVATE_AND_RETURN();
                    color_green = 0;
                    color_blue = 0;
                    color_alpha -= 25;
                }
            }
        }
        if (sequence_index == 4) {
            scale_x += 0.01f;
            scale_y = scale_x;
            if (sequence_time >= 0) {
                if (color_blue >= 25) {
                    color_green -= 25;
                    color_blue -= 25;
                } else {
                    color_green = 0;
                    color_blue = 0;
                }
                if (color_alpha < 25)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 25;
            }
        }
        if (sequence_index == 5) {
            scale_x += 0.01f;
            scale_y = scale_x;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 1.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y = velocity_y * 0.2f + position_y;
            if (color_alpha >= 5)
                color_alpha -= 5;
            else
                DEACTIVATE_AND_RETURN();
        }
        FINISH();
    }
    case AliceObjectLittleLegion: {
        if (sequence_index <= 1) {
            anchor_x_0 = facing * speed_2 + anchor_x_0;
            speed_2 -= 1.0;
            if (speed_2 < 1.0f)
                speed_2 = 1.0f;
            degrees_4 += 3;
            degrees_3 += 4 * facing;
            if (degrees_4 >= 90)
                degrees_4 = 90;
            radius_3 += 3.0;
            double orbitX = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamAngle3] +
                                                                    static_cast<double>(degrees_3));
            double elevationX = lookup_orientation_sine_quantized_abs(degrees_4);
            position_x = elevationX * radius_3 * orbitX + anchor_x_0;
            double orbitY = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamAngle3] +
                                                                  static_cast<double>(degrees_3));
            position_y =
                lookup_orientation_sine_quantized_abs(degrees_4) * radius_3 * orbitY + saved_y_1;
        }
        if (sequence_index == 0) {
            attack_state.remaining_hits = 0;
            if (speed_2 == 1.0f) {
                next_sequence_block();
                draw_layer = 1;
                attack_state.remaining_hits = 1;
                return;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time == 0) {
                float packet[4] = {0.0f, 0.0f, 5.0f, 0.0f};
                spawn_parented_related_object(AliceObjectLittleLegion, position_x, position_y,
                                              facing, 1, packet, 4);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && ++count_2 >= 30) {
                count_2 = 0;
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }
            if (sequence_time >= 120) {
                attack_state.remaining_hits = 0;
                next_sequence_block();
                draw_layer = -1;
                anchor_x_0 = 0.0f;
                if (position_x - owner_character->position_x > 0.0f)
                    facing = -1;
                if (position_x - owner_character->position_x < 0.0f)
                    facing = 1;
                return;
            }
        }
        if (sequence_index == 2) {
            if (update_owner_tracking_and_proximity())
                return;
            position_x = velocity_x + position_x;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 3) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 4 && update_from_owner_and_target(3))
            return;
        if (sequence_index == 5) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            if (parent_object->sequence_index == 1) {
                if (color_alpha <= 225)
                    color_alpha += 30;
                else
                    color_alpha = 255;
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            } else {
                if (color_alpha < 30)
                    DEACTIVATE_AND_RETURN();
                scale_x += 0.15f;
                scale_y = scale_x;
                color_alpha -= 30;
            }
            rotation_z += 25.0;
        }
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            TURN_TO_OWNER();
        }
        return;
    }
    case AliceObjectShanghaiDoll: {
        {
            ::Alice *owner = owner_character;
            if (owner->current_action > FighterLastBeforeHitReaction &&
                owner->current_action < FighterStandingGuardFirst && sequence_index <= 3) {
                select_sequence(4);
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            if (sequence_index == 0) {
                dx_squared_0 =
                    (static_cast<double>(50 * owner->facing) + owner->position_x - position_x) *
                    (static_cast<double>(50 * owner->facing) + owner->position_x - position_x);
                dy_squared_1 = (owner->position_y + 115.0 - position_y) *
                               (owner->position_y + 115.0 - position_y);
                separation_2 = sqrt_float_value(dy_squared_1 + dx_squared_0);
                spawn_params[SpawnParamHeading] = -atan2_degrees(
                    owner->position_y + 115.0 - position_y,
                    static_cast<double>(50 * owner->facing) + owner->position_x - position_x);
                spawn_params[SpawnParamSpeed] = separation_2 * 0.2f;
                if (spawn_params[SpawnParamSpeed] > 50.0f)
                    spawn_params[SpawnParamSpeed] = 50.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (velocity_x < 0.0f)
                    facing = -1;
                else
                    facing = 1;
                if (sequence_time >= 16) {
                    next_sequence_block();
                    facing = owner_character->facing;
                    position_x = static_cast<double>(50 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 115.0;
                    return;
                }
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 1) {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                    float packet[3] = {0.0f, 0.0f, 5.0f};
                    spawn_parented_related_object(AliceObjectShanghaiDoll,
                                                  static_cast<double>(60 * facing) + position_x,
                                                  position_y + 5.0, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(23);
                }
                position_x = static_cast<double>(50 * facing) + owner_character->position_x;
                position_y = owner_character->position_y + 115.0;
            }
            if (sequence_index == 1) {
                if (owner_character->current_action != AliceSpellShanghaiDoll ||
                    owner_character->sequence_index >= 3) {
                    dx_squared_0 = 0.0f;
                    dy_squared_1 = 0.0f;
                    separation_2 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 3) {
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 4) {
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (sequence_index == 5) {
                if (state_0 == 0) {
                    if (sequence_time < 60) {
                        if (parent_object) {
                            position_x =
                                static_cast<double>(60 * facing) + parent_object->position_x;
                            position_y = parent_object->position_y + 5.0;
                        }
                        scale_x = (sequence_time & 2) * static_cast<double>(0.2f) + 1.0;
                        scale_y = scale_x;
                    } else
                        state_0 = 1;
                    if (owner_character->current_action > FighterLastBeforeHitReaction &&
                        owner_character->current_action < FighterStandingGuardFirst)
                        DEACTIVATE_AND_RETURN();
                    if (owner_character->current_action != AliceSpellShanghaiDoll ||
                        sequence_index == 3)
                        state_0 = 1;
                }
                if (state_0 == 1) {
                    scale_x *= 0.85f;
                    scale_y = scale_x;
                    if (scale_x < 0.02f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            if (sequence_index == 6) {
                if (owner_character->current_action <= FighterLastBeforeHitReaction ||
                    owner_character->current_action >= FighterStandingGuardFirst) {
                    if (state_0 <= 1 && owner_character->current_action != AliceSpellShanghaiDoll)
                        state_0 = 2;
                } else if (state_0 <= 1)
                    DEACTIVATE_AND_RETURN();
                if (state_0 == 0) {
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                    }
                    scale_y += 0.15f;
                    if (scale_y > 1.0f) {
                        scale_y = 1.0f;
                        state_0 = 1;
                        attack_state.remaining_hits = 20;
                        return;
                    }
                }
                if (state_0 == 1) {
                    if (sequence_time % 2 == 0) {
                        float packet[3] = {0.0f, 0.0f, 7.0f};
                        spawn_parented_related_object(
                            AliceObjectShanghaiDoll,
                            static_cast<double>(RANDOM_FLOAT(960)) * facing + position_x,
                            position_y, facing, 1, packet, 3);
                    }
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                        if (parent_object->state_0 == 1)
                            state_0 = 2;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 3) {
                        count_1 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                if (state_0 == 2) {
                    attack_state.remaining_hits = 0;
                    scale_y *= 0.85f;
                    if (scale_y <= 0.01f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            if (sequence_index == 7) {
                scale_x += 0.05f;
                scale_y = scale_x;
                rotation_z += 30.0;
                if (parent_object)
                    position_y = parent_object->position_y;
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst)
                    DEACTIVATE_AND_RETURN();
                if (color_alpha < 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
                position_x = static_cast<double>(25 * facing) + position_x;
                if (position_x > 1380.0f || position_x < -100.0f)
                    DEACTIVATE_AND_RETURN();
            }
            FINISH();
        }
    }
    case AliceObjectReturnInanimateness: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index == 0) {
            rotation_z += 30.0;
            if (position_y + velocity_y <= stage_surface_height_at_x(this)) {
                publish_battle_layout_scalar(10.0f);
                next_sequence_block();
                float packet[3] = {0.0f, 0.0f, 2.0f};
                position_y = stage_surface_height_at_x(this);
                spawn_unparented_related_object(AliceObjectReturnInanimateness, position_x,
                                                position_y, facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(25);
                velocity_y = -velocity_y * 0.5;
                velocity_x *= 0.2f;
                return;
            }
            velocity_y -= 2.0;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            rotation_z += 15.0;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
        }
        if (sequence_index == 2) {
            count_projectile_graze(0);
            scale_x -= 0.005f;
            scale_y = scale_x;
        }
        if (sequence_index == 3) {
            scale_x += 0.3f;
            scale_y = scale_x;
            if (sequence_time > 0) {
                if (color_blue <= 25) {
                    color_green -= 25;
                    color_blue -= 25;
                } else {
                    if (color_alpha <= 25)
                        DEACTIVATE_AND_RETURN();
                    color_green = 0;
                    color_blue = 0;
                    color_alpha -= 25;
                }
            }
        }
        if (sequence_index == 4) {
            scale_x += 0.05f;
            scale_y = scale_x;
            if (sequence_time >= 0) {
                if (color_blue >= 25) {
                    color_green -= 25;
                    color_blue -= 25;
                } else {
                    color_green = 0;
                    color_blue = 0;
                }
                if (color_alpha < 25)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 25;
            }
        }
        if (sequence_index == 5) {
            scale_x += 0.01f;
            scale_y = scale_x;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 1.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) {
                spawn_params[SpawnParamSpeed] = 0.5f;
                if (color_alpha < 5)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 5;
            }
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y = velocity_y * 0.2f + position_y;
        }
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            --active;
        return;
    }
    case AliceObjectDollsWar: {
        if (sequence_index <= 1) {
            if (spawn_params[SpawnParamAngle3] <= 359.0f) {
                anchor_x_0 = facing * speed_2 + anchor_x_0;
                speed_2 -= 2.0;
                if (speed_2 < 2.0f)
                    speed_2 = 2.0f;
                degrees_4 += 3;
                degrees_3 += 4 * facing;
                if (degrees_4 >= 90)
                    degrees_4 = 90;
                double orbitX = lookup_orientation_cosine_quantized_abs(
                    spawn_params[SpawnParamAngle3] + static_cast<double>(degrees_3));
                double elevationX = lookup_orientation_sine_quantized_abs(degrees_4);
                position_x = elevationX * 100.0 * orbitX + anchor_x_0;
                position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamAngle3] +
                                                                   static_cast<double>(degrees_3)) *
                                 (lookup_orientation_sine_quantized_abs(degrees_4) * 100.0) +
                             saved_y_1;
            } else {
                anchor_x_0 = facing * speed_2 + anchor_x_0;
                speed_2 -= 2.0;
                if (speed_2 < 2.0f)
                    speed_2 = 2.0f;
                degrees_4 += 3;
                degrees_3 -= 4 * facing;
                if (degrees_4 >= 90)
                    degrees_4 = 90;
                double orbitX = lookup_orientation_cosine_quantized_abs(
                    spawn_params[SpawnParamAngle3] + static_cast<double>(degrees_3));
                double elevationX = lookup_orientation_sine_quantized_abs(degrees_4);
                position_x = elevationX * 200.0 * orbitX + anchor_x_0;
                position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamAngle3] +
                                                                   static_cast<double>(degrees_3)) *
                                 (lookup_orientation_sine_quantized_abs(degrees_4) * 200.0) +
                             saved_y_1;
            }
        }
        if (sequence_index == 0) {
            attack_state.remaining_hits = 0;
            if (speed_2 <= 2.0f) {
                next_sequence_block();
                draw_layer = 1;
                attack_state.remaining_hits = 1;
                return;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time == 0) {
                float packet[4] = {0.0f, 0.0f,
                                   spawn_params[SpawnParamAngle3] < 360.0f ? 5.0f : 6.0f, 0.0f};
                spawn_parented_related_object(AliceObjectDollsWar, position_x, position_y, facing,
                                              1, packet, 4);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && ++count_2 >= 30) {
                count_2 = 0;
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }
            if (sequence_time >= 120) {
                attack_state.remaining_hits = 0;
                next_sequence_block();
                draw_layer = -1;
                anchor_x_0 = 0.0f;
                if (position_x - owner_character->position_x > 0.0f)
                    facing = -1;
                if (position_x - owner_character->position_x < 0.0f)
                    facing = 1;
                return;
            }
        }
        if (sequence_index == 2) {
            if (update_owner_tracking_and_proximity())
                return;
            position_x = velocity_x + position_x;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 3) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 4 && update_from_owner_and_target(3))
            return;
        if (sequence_index == 5 || sequence_index == 6) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            if (parent_object->sequence_index == 1) {
                if (color_alpha <= 225)
                    color_alpha += 30;
                else
                    color_alpha = 255;
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            } else {
                if (color_alpha < 30)
                    DEACTIVATE_AND_RETURN();
                scale_x += 0.15f;
                scale_y = scale_x;
                color_alpha -= 30;
            }
            rotation_z += 25.0;
        }
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            TURN_TO_OWNER();
        }
        return;
    }
    case AliceObjectHouraiDoll: {
        {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst &&
                sequence_index <= 3) {
                select_sequence(4);
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            if (sequence_index == 0) {
                float desiredX = lookup_orientation_cosine_quantized_abs(
                                     (4 * owner_character->doll_orbit_phase) +
                                     spawn_params[SpawnParamOrdinal3] * 60.0) *
                                     (radius_4 * 0.25 + 20.0) +
                                 (static_cast<double>(75 * owner_character->facing) +
                                  owner_character->position_x);
                float desiredY =
                    lookup_orientation_sine_quantized_abs((4 * owner_character->doll_orbit_phase) +
                                                          spawn_params[SpawnParamOrdinal3] * 60.0) *
                        (radius_4 + 80.0) +
                    (owner_character->position_y + 100.0);
                double dx = desiredX - position_x;
                dx_squared_0 = dx * dx;
                double dy = desiredY - position_y;
                dy_squared_1 = dy * dy;
                separation_2 = sqrt_float_value(dy_squared_1 + dx_squared_0);
                spawn_params[SpawnParamHeading] =
                    -atan2_degrees(desiredY - position_y, desiredX - position_x);
                spawn_params[SpawnParamSpeed] = separation_2 * 0.2f;
                if (spawn_params[SpawnParamSpeed] > 50.0f)
                    spawn_params[SpawnParamSpeed] = 50.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (velocity_x < 0.0f)
                    facing = -1;
                else
                    facing = 1;
                if (sequence_time >= 16) {
                    next_sequence_block();
                    facing = owner_character->facing;
                    position_x = desiredX;
                    position_y = desiredY;
                    return;
                }
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 1) {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
                    float packet[3] = {0.0f, 0.0f, 5.0f};
                    spawn_parented_related_object(AliceObjectHouraiDoll,
                                                  static_cast<double>(60 * facing) + position_x,
                                                  position_y + 5.0, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(27);
                }
                float desiredX = lookup_orientation_cosine_quantized_abs(
                                     (4 * owner_character->doll_orbit_phase) +
                                     spawn_params[SpawnParamOrdinal3] * 60.0) *
                                     (radius_4 * 0.25 + 20.0) +
                                 (static_cast<double>(75 * owner_character->facing) +
                                  owner_character->position_x);
                float desiredY =
                    lookup_orientation_sine_quantized_abs((4 * owner_character->doll_orbit_phase) +
                                                          spawn_params[SpawnParamOrdinal3] * 60.0) *
                        (radius_4 + 80.0) +
                    (owner_character->position_y + 100.0);
                radius_4 += 2.0;
                position_x = desiredX;
                position_y = desiredY;
            }
            if (sequence_index == 1) {
                if (owner_character->current_action != AliceSpellHouraiDoll ||
                    owner_character->sequence_index >= 3) {
                    dx_squared_0 = 0.0f;
                    dy_squared_1 = 0.0f;
                    separation_2 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 3) {
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 4) {
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (sequence_index == 5) {
                if (state_0 == 0) {
                    if (sequence_time < 90) {
                        if (parent_object) {
                            position_x =
                                static_cast<double>(60 * facing) + parent_object->position_x;
                            position_y = parent_object->position_y + 5.0;
                        }
                        scale_x = (sequence_time & 2) * static_cast<double>(0.2f) + 1.0;
                        scale_y = scale_x;
                    } else
                        state_0 = 1;
                    if (owner_character->current_action > FighterLastBeforeHitReaction &&
                        owner_character->current_action < FighterStandingGuardFirst)
                        DEACTIVATE_AND_RETURN();
                    if (owner_character->current_action != AliceSpellHouraiDoll ||
                        sequence_index == 3)
                        state_0 = 1;
                }
                if (state_0 == 1) {
                    scale_x *= 0.85f;
                    scale_y = scale_x;
                    if (scale_x < 0.02f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            if (sequence_index == 6) {
                if (owner_character->current_action <= FighterLastBeforeHitReaction ||
                    owner_character->current_action >= FighterStandingGuardFirst) {
                    if (state_0 <= 1 && owner_character->current_action != AliceSpellHouraiDoll)
                        state_0 = 2;
                } else if (state_0 <= 1)
                    DEACTIVATE_AND_RETURN();
                if (state_0 == 0) {
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                    }
                    scale_y += 0.1f;
                    if (scale_y > 0.5f) {
                        scale_y = 0.5f;
                        state_0 = 1;
                        attack_state.remaining_hits = 10;
                        return;
                    }
                }
                if (state_0 == 1) {
                    if (parent_object) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                        if (parent_object->state_0 == 1)
                            state_0 = 2;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 3) {
                        count_1 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                if (state_0 == 2) {
                    attack_state.remaining_hits = 0;
                    scale_y *= 0.85f;
                    if (scale_y <= 0.01f)
                        DEACTIVATE_AND_RETURN();
                }
            }
            FINISH();
        }
    }
    case AliceObjectSeekerDolls: {
        {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst && sequence_index <= 5)
                select_sequence(6);
            if (sequence_index == 0) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] -= 1.0;
                if (spawn_params[SpawnParamSpeed] <= 0.0f) {
                    spawn_params[SpawnParamSpeed] = 0.0f;
                    next_sequence_block();
                    return;
                }
                STEP_POSITION();
            }
            if (sequence_index == 1 && sequence_time >= 10) {
                next_sequence_block();
                return;
            }
            if (sequence_index == 3) {
                if (sequence_time == 0) {
                    owner_character->dispatch_character_wave_handle(29);
                    float packet[4] = {
                        (-8 * (static_cast<int>(spawn_params[SpawnParamOrdinal3]) % 4)) + 60.0,
                        0.0f, 8.0f, spawn_params[SpawnParamOrdinal3]};
                    spawn_parented_related_object(AliceObjectSeekerDolls,
                                                  static_cast<double>(20 * facing) + position_x,
                                                  position_y + 5.0, facing, 1, packet, 4);
                }
                if (sequence_time >= 120)
                    next_sequence_block();
            }
            if (sequence_index == 5) {
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
            }
            if (sequence_index == 6) {
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (sequence_index == 7 && update_from_owner_and_target(6))
                return;
            if (sequence_index == 8) {
                {
                    double r = rotation_z;
                    rotation_z = r + spin_0;
                }
                spin_0 *= 0.9f;
                if (attack_state.collision_result == th105::CollisionClashOverpowered ||
                    !parent_object)
                    DEACTIVATE_AND_RETURN();
                short phase = parent_object->sequence_index;
                if (phase == 6 || phase == 5)
                    DEACTIVATE_AND_RETURN();
                if (phase == 4) {
                    set_sequence_frame(2);
                    return;
                }
                if (frame_index == 0 && sequence_time >= 10) {
                    scale_y += 0.15f;
                    if (scale_y >= 2.0f) {
                        attack_state.remaining_hits = 4;
                        scale_y = 2.0f;
                        next_sequence_frame();
                    }
                }
                if (frame_index == 1) {
                    scale_y = (sequence_time & 2) * static_cast<double>(0.2f) + 2.0;
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_0 >= 7) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                if (frame_index == 2) {
                    scale_y *= 0.8f;
                    if (frame_timer >= 20)
                        DEACTIVATE_AND_RETURN();
                }
            }
            if (sequence_index == 9) {
                if (!parent_object)
                    DEACTIVATE_AND_RETURN();
                if (flag_0 == 0) {
                    scale_x = (sequence_time % 2) * static_cast<double>(0.2f) + 1.0;
                    scale_y = scale_x;
                    if (parent_object->frame_index == 2)
                        flag_0 = 1;
                }
                if (flag_0 == 1) {
                    scale_y *= 0.9f;
                    if (frame_timer >= 60)
                        DEACTIVATE_AND_RETURN();
                }
            }
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                TURN_TO_OWNER();
            }
            return;
        }
    }
    case AliceObjectHollandDoll: {
        if (sequence_index == 0 || sequence_index == 1) {
            if (owner_character->attack_state.health <= 0) {
                select_sequence(5);
                return;
            }
            if (sequence_index == 0) {
                spawn_params[SpawnParamSpeed] -= 2.0;
                if (spawn_params[SpawnParamSpeed] < 0.0f) {
                    spawn_params[SpawnParamSpeed] = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 1) {
                if (sequence_time == 10) {
                    owner_character->dispatch_character_wave_handle(30);
                    th105::Character *target = attack_state.opponent;
                    angle_0 = -atan2_degrees(
                        target->position_y + 100.0 - position_y,
                        (target->position_x - static_cast<double>(position_x)) * facing);
                    float packet[3] = {0.0f, 0.0f, 3.0f};
                    spawn_parented_related_object(AliceObjectHollandDoll,
                                                  static_cast<double>(40 * facing) + position_x,
                                                  position_y + 5.0, facing, 1, packet, 3);
                    packet[0] = angle_0;
                    packet[1] = 0.0f;
                    packet[2] = 2.0f;
                    spawn_parented_related_object(AliceObjectHollandDoll,
                                                  static_cast<double>(40 * facing) + position_x,
                                                  position_y + 5.0, facing, -1, packet, 3);
                }
                if (sequence_time == 20) {
                    owner_character->dispatch_character_wave_handle(30);
                    float packet[3] = {angle_0 - 90.0, 0.0f, 2.0f};
                    spawn_parented_related_object(AliceObjectHollandDoll,
                                                  static_cast<double>(40 * facing) + position_x,
                                                  position_y + 5.0, facing, -1, packet, 3);
                }
                if (sequence_time == 30) {
                    owner_character->dispatch_character_wave_handle(30);
                    float packet[3] = {angle_0 - 180.0, 0.0f, 2.0f};
                    spawn_parented_related_object(AliceObjectHollandDoll,
                                                  static_cast<double>(40 * facing) + position_x,
                                                  position_y + 5.0, facing, -1, packet, 3);
                }
                if (sequence_time == 40) {
                    owner_character->dispatch_character_wave_handle(30);
                    float packet[3] = {angle_0 - 270.0, 0.0f, 2.0f};
                    spawn_parented_related_object(AliceObjectHollandDoll,
                                                  static_cast<double>(40 * facing) + position_x,
                                                  position_y + 5.0, facing, -1, packet, 3);
                }
                if (sequence_time >= 150) {
                    select_sequence(8);
                    angle_0 = 0.0f;
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
        }
        if (sequence_index == 2) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            if (state_0 == 0) {
                position_x = static_cast<double>(40 * facing) + parent_object->position_x;
                position_y = parent_object->position_y + 5.0;
                if (parent_object->sequence_index != 1)
                    state_0 = 2;
                if (state_0 == 0) {
                    scale_y += 0.05f;
                    if (scale_y >= 1.0f) {
                        scale_y = 1.0f;
                        attack_state.remaining_hits = 1;
                        state_0 = 1;
                    }
                    if (!parent_object || parent_object->sequence_index != 1)
                        state_0 = 2;
                }
            }
            if (state_0 == 1) {
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    count_1 = 0;
                }
                if (!parent_object || parent_object->sequence_index != 1)
                    state_0 = 2;
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.85f;
                if (color_alpha < 8)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 8;
                color_blue -= 8;
                color_green -= 8;
            }
        }
        if (sequence_index == 3) {
            if (state_0 == 0) {
                scale_x = (1.0 - ease_0) * 0.75 + 0.25;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                if (ease_0 <= 0.75f) {
                    if (attack_state.collision_result == 0)
                        attack_state.remaining_hits = 1;
                    count_projectile_graze(0);
                    count_recoverable_clash(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                        attack_state.collision_result = 0;
                        attack_state.remaining_hits = 1;
                        count_1 = 0;
                    }
                }
                if (sequence_time % 15 == 0) {
                    float packet[3] = {0.0f, 0.0f, 4.0f};
                    spawn_parented_related_object(AliceObjectHollandDoll, position_x, position_y,
                                                  facing, 1, packet, 3);
                }
                if (!parent_object)
                    state_0 = 1;
                else {
                    position_x = static_cast<double>(40 * facing) + parent_object->position_x;
                    position_y = parent_object->position_y + 5.0;
                    scale_x = (sequence_time % 2) * static_cast<double>(0.1f) + 1.0;
                    scale_y = scale_x;
                    short phase = parent_object->sequence_index;
                    if (phase == 5 || phase == 6 || phase == 8)
                        state_0 = 1;
                }
            }
            if (state_0 == 1) {
                scale_x *= 0.97f;
                scale_y = scale_x;
                if (color_alpha < 8)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 8;
                color_blue -= 8;
                color_green -= 8;
            }
        }
        if (sequence_index == 4) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha < 8)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 8;
        }
        if (sequence_index == 5) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 6) {
            if (update_owner_tracking_and_proximity())
                return;
            position_x = velocity_x + position_x;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 7 && update_from_owner_and_target(5))
            return;
        if (sequence_index == 8) {
            if (owner_character->attack_state.health <= 0) {
                select_sequence(5);
                return;
            }
            if (sequence_time >= 30) {
                select_sequence(6);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            --active;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            TURN_TO_OWNER();
        }
        return;
    }
    case AliceObjectFutureBunraku: {
        {
            if (sequence_index != 15 && sequence_index <= 19) {
                if (owner_character->current_action >= FighterHitReactionFirst &&
                    owner_character->current_action <= FighterHitReactionLast) {
                    select_sequence(15);
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    return;
                }
            }
            if (sequence_index != 15 && sequence_index != 16 && sequence_index <= 19) {
                if (owner_character->current_action != AliceSpellFutureBunraku ||
                    owner_character->sequence_index > 1) {
                    rotation_z = 0.0f;
                    select_sequence(16);
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    return;
                }
            }
            switch (sequence_index) {
            case 0:
            case 1: {
                if (owner_character->input_horizontal > 0 && facing == -1) {
                    facing = 1;
                    velocity_x = -velocity_x;
                }
                if (owner_character->input_horizontal < 0 && facing == 1) {
                    facing = -1;
                    velocity_x = -velocity_x;
                }
                if (owner_character->input_horizontal * facing > 0) {
                    velocity_x += 2.0;
                    if (velocity_x > 10.0f)
                        velocity_x = 10.0f;
                } else {
                    velocity_x -= 2.0;
                    if (velocity_x < 0.0f)
                        velocity_x = 0.0f;
                }
                if (owner_character->input_vertical < 0) {
                    velocity_y += 2.0;
                    if (velocity_y > 10.0f)
                        velocity_y = 10.0f;
                }
                if (owner_character->input_vertical > 0) {
                    velocity_y -= 2.0;
                    if (velocity_y < -10.0f)
                        velocity_y = -10.0f;
                }
                if (owner_character->input_vertical == 0) {
                    if (velocity_y > 0.0f) {
                        velocity_y -= 2.0;
                        if (velocity_y < 0.0f)
                            velocity_y = 0.0f;
                    } else {
                        velocity_y += 2.0;
                        if (velocity_y > 0.0f)
                            velocity_y = 0.0f;
                    }
                }
                if (sequence_index == 0 && velocity_x > 5.0f)
                    select_sequence(1);
                if (sequence_index == 1 && velocity_x < 5.0f)
                    select_sequence(0);
                if (owner_character->input_a > 0 && owner_character->input_a < 4) {
                    if (owner_character->input_horizontal == 0 &&
                        owner_character->input_vertical == 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        select_sequence(2);
                        return;
                    }
                    if (owner_character->input_horizontal * facing > 0 &&
                        owner_character->input_vertical == 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        select_sequence(3);
                        return;
                    }
                    if (owner_character->input_horizontal * facing > 0 &&
                        owner_character->input_vertical > 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        select_sequence(6);
                        return;
                    }
                    if (owner_character->input_horizontal * facing == 0 &&
                        owner_character->input_vertical > 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        select_sequence(6);
                        return;
                    }
                    if (owner_character->input_horizontal * facing == 0 &&
                        owner_character->input_vertical < 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 4;
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        select_sequence(9);
                        return;
                    }
                }
                if (owner_character->input_b > 0 && owner_character->input_b < 4) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(11);
                    return;
                }
                if (owner_character->input_c > 0 && owner_character->input_c < 4) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(13);
                    return;
                }
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            }
            case 2: {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                    sequence_index == 2) {
                    velocity_x = 30.0f;
                    velocity_y = 2.0f;
                }
                velocity_x -= 3.0;
                if (velocity_x <= 1.0f)
                    velocity_x = 1.0f;
                velocity_y -= 0.5;
                if (velocity_y < 0.5f)
                    velocity_y = 0.5f;
                if (frame_index >= 2 && sequence_time % 2 == 0 && frame_index >= 1) {
                    angle_2 = RANDOM_FLOAT(90) - 45.0;
                    float packet[3] = {angle_2, 0.0f, 21.0f};
                    spawn_unparented_related_object(
                        AliceObjectFutureBunraku,
                        lookup_orientation_cosine_quantized_abs(-angle_2) * 100.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-angle_2) * 100.0 + position_y,
                        facing, 1, packet, 3);
                }
                if (owner_character->input_a > 0 && owner_character->input_a < 4 &&
                    attack_state.collision_result != 0) {
                    if (owner_character->input_horizontal * facing > 0 &&
                        owner_character->input_vertical == 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        select_sequence(3);
                        return;
                    }
                    if (owner_character->input_horizontal * facing > 0 &&
                        owner_character->input_vertical > 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        select_sequence(6);
                        return;
                    }
                    if (owner_character->input_horizontal * facing == 0 &&
                        owner_character->input_vertical > 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        select_sequence(6);
                        return;
                    }
                    if (owner_character->input_horizontal * facing == 0 &&
                        owner_character->input_vertical < 0) {
                        count_0 = 0;
                        attack_state.remaining_hits = 4;
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        select_sequence(9);
                        return;
                    }
                }
                if (owner_character->input_b > 0 && owner_character->input_b < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(11);
                    return;
                }
                if (owner_character->input_c > 0 && owner_character->input_c < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(13);
                    return;
                }
                position_x = facing * velocity_x + position_x;
                position_y += velocity_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            }
            case 3:
            case 4:
            case 5: {
                if (sequence_index == 4 && sequence_time >= 16) {
                    next_sequence_block();
                    return;
                }
                if (sequence_index >= 4) {
                    velocity_x -= 3.0;
                    if (velocity_x <= 0.5f)
                        velocity_x = 0.5f;
                }
                if (owner_character->input_b > 0 && owner_character->input_b < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(11);
                    return;
                }
                if (owner_character->input_c > 0 && owner_character->input_c < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(13);
                    return;
                }
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            }
            case 6:
                rotation_z += 40.0;
                velocity_x -= 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
                if (velocity_y > 0.0f) {
                    velocity_y -= 1.0;
                    if (velocity_y < 0.0f)
                        velocity_y = 0.0f;
                } else {
                    velocity_y += 1.0;
                    if (velocity_y > 0.0f)
                        velocity_y = 0.0f;
                }
                if (sequence_time >= 9) {
                    rotation_z = 0.0f;
                    next_sequence_block();
                    owner_character->dispatch_character_wave_handle(7);
                    float packet[3] = {45.0f, 25.0f, 22.0f};
                    spawn_unparented_related_object(AliceObjectFutureBunraku,
                                                    static_cast<double>(105 * facing) + position_x,
                                                    position_y - 105.0, facing, 1, packet, 3);
                    spawn_params[SpawnParamHeading] = 45.0f;
                    spawn_params[SpawnParamSpeed] = 35.0f;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    return;
                }
                position_x = facing * velocity_x + position_x;
                position_y += velocity_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            case 7: {
                spawn_params[SpawnParamSpeed] -= 2.0;
                if (spawn_params[SpawnParamSpeed] < -0.5f) {
                    spawn_params[SpawnParamSpeed] = -0.5f;
                    attack_state.remaining_hits = 0;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time >= 20) {
                    next_sequence_block();
                    return;
                }
                if (owner_character->input_b > 0 && owner_character->input_b < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(11);
                    return;
                }
                if (owner_character->input_c > 0 && owner_character->input_c < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(13);
                    return;
                }
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            }
            case 8: {
                spawn_params[SpawnParamSpeed] -= 5.0;
                if (spawn_params[SpawnParamSpeed] < -0.5f) {
                    spawn_params[SpawnParamSpeed] = -0.5f;
                    attack_state.remaining_hits = 0;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time >= 30) {
                    select_sequence(0);
                    return;
                }
                if (owner_character->input_b > 0 && owner_character->input_b < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(11);
                    return;
                }
                if (owner_character->input_c > 0 && owner_character->input_c < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(13);
                    return;
                }
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            }
            case 9:
                velocity_x -= 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
                if (velocity_y > 0.0f) {
                    velocity_y -= 1.0;
                    if (velocity_y < 0.0f)
                        velocity_y = 0.0f;
                } else {
                    velocity_y += 1.0;
                    if (velocity_y > 0.0f)
                        velocity_y = 0.0f;
                }
                position_x = facing * velocity_x + position_x;
                position_y += velocity_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            case 10: {
                if (sequence_time == 0) {
                    float packet[3] = {0.0f, 0.0f, 23.0f};
                    spawn_parented_related_object(AliceObjectFutureBunraku, position_x, position_y,
                                                  facing, 1, packet, 3);
                }
                if (sequence_time % 15 == 0)
                    owner_character->dispatch_character_wave_handle(4);
                if (attack_state.collision_result != 0 && ++count_0 >= 4) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
                if (sequence_time >= 45) {
                    select_sequence(0);
                    if (position_x - owner_character->position_x > 0.0f)
                        facing = 1;
                    if (position_x - owner_character->position_x < 0.0f)
                        facing = -1;
                    return;
                }
                velocity_y *= 0.95f;
                if (owner_character->input_b > 0 && owner_character->input_b < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(11);
                    return;
                }
                if (owner_character->input_c > 0 && owner_character->input_c < 4 &&
                    attack_state.collision_result != 0) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(13);
                    return;
                }
                position_x = facing * velocity_x + position_x;
                position_y += velocity_y;
                if (position_y <= 0.0f)
                    position_y = 0.0f;
                if (position_x > 1260.0f)
                    position_x = 1260.0f;
                if (position_x < 20.0f)
                    position_x = 20.0f;
                break;
            }
            case 11:
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                count_0 = 0;
                break;
            case 12:
                if (sequence_time % 3 == 0 && count_0 <= 6) {
                    owner_character->dispatch_character_wave_handle(0);
                    ++count_0;
                    th105::Character *target = attack_state.opponent;
                    angle_2 = -atan2_degrees(
                        target->position_y + 100.0 - position_y,
                        (target->position_x - static_cast<double>(position_x)) * facing);
                    if (angle_2 < -30.0f)
                        angle_2 = -30.0f;
                    if (angle_2 > 30.0f)
                        angle_2 = 30.0f;
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(20) + angle_2 - 10.0;
                    packet[1] = 12.5f;
                    packet[2] = (count_0 % 7) + 26.0;
                    spawn_unparented_related_object(AliceObjectFutureBunraku,
                                                    static_cast<double>(20 * facing) + position_x,
                                                    position_y + 5.0, facing, 1, packet, 3);
                    packet[2] = (count_0 % 7) + 7.0;
                    spawn_unparented_related_object(AliceObjectShotBChild,
                                                    static_cast<double>(20 * facing) + position_x,
                                                    position_y + 5.0, facing, 1, packet, 3);
                    owner_character->dispatch_character_wave_handle(0);
                }
                if (sequence_time >= 18 && owner_character->input_c > 0 &&
                    owner_character->input_c < 4) {
                    count_0 = 0;
                    attack_state.remaining_hits = 0;
                    select_sequence(13);
                    return;
                }
                if (sequence_time >= 40)
                    select_sequence(0);
                break;
            case 13: {
                count_0 = 0;
                if (owner_character->input_horizontal * facing > 0) {
                    velocity_x += 1.0;
                    if (velocity_x > 2.0f)
                        velocity_x = 2.0f;
                } else
                    velocity_x = 0.0f;
                if (owner_character->input_vertical < 0) {
                    velocity_y += 1.0;
                    if (velocity_y > 2.0f)
                        velocity_y = 2.0f;
                }
                if (owner_character->input_vertical > 0) {
                    velocity_y -= 1.0;
                    if (velocity_y < -2.0f)
                        velocity_y = -2.0f;
                }
                if (owner_character->input_vertical == 0)
                    velocity_y = 0.0f;
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            }
            case 14: {
                if (owner_character->input_horizontal * facing > 0) {
                    velocity_x += 1.0;
                    if (velocity_x > 2.0f)
                        velocity_x = 2.0f;
                } else if (owner_character->input_horizontal * facing < 0) {
                    velocity_x -= 1.0;
                    if (velocity_x < -2.0f)
                        velocity_x = -2.0f;
                } else
                    velocity_x = 0.0f;
                if (owner_character->input_vertical < 0) {
                    velocity_y += 1.0;
                    if (velocity_y > 2.0f)
                        velocity_y = 2.0f;
                }
                if (owner_character->input_vertical > 0) {
                    velocity_y -= 1.0;
                    if (velocity_y < -2.0f)
                        velocity_y = -2.0f;
                }
                if (owner_character->input_vertical == 0)
                    velocity_y = 0.0f;
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                    sequence_index == 14) {
                    owner_character->dispatch_character_wave_handle(9);
                    float packet[3] = {0.0f, 0.0f, 33.0f};
                    spawn_parented_related_object(AliceObjectFutureBunraku,
                                                  static_cast<double>(20 * facing) + position_x,
                                                  position_y + 5.0, facing, 1, packet, 3);
                }
                if (sequence_time >= 60)
                    select_sequence(0);
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            }
            case 15:
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                rotation_z += 15.0;
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
                position_x = facing * velocity_x + position_x;
                position_y += velocity_y;
                break;
            case 16:
                if (update_owner_tracking_and_proximity())
                    return;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            case 20:
                if (update_from_owner_and_target(15))
                    return;
                break;
            case 21:
                scale_x += 0.01f;
                scale_y *= 0.8f;
                if (scale_y <= 0.05f)
                    DEACTIVATE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], 15.0f);
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            case 22:
                scale_x += 0.05f;
                scale_y *= 0.85f;
                if (scale_y <= 0.01f)
                    DEACTIVATE_AND_RETURN();
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            case 23: {
                rotation_z += 25.0;
                if (!parent_object)
                    DEACTIVATE_AND_RETURN();
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->sequence_index != 10) {
                    if (color_alpha < 20)
                        DEACTIVATE_AND_RETURN();
                    scale_x += 0.1f;
                    color_alpha -= 20;
                    color_red -= 20;
                    color_green -= 20;
                } else {
                    scale_x += 0.1f;
                    if (scale_x > 3.0f)
                        scale_x = 2.5f;
                    scale_y = scale_x;
                    if (color_alpha <= 225)
                        color_alpha += 30;
                    else
                        color_alpha = 255;
                }
                position_x = facing * velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            }
            case 24:
                if (!parent_object)
                    DEACTIVATE_AND_RETURN();
                {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    short phase = parent_object->sequence_index;
                    if (phase == 15 || phase == 16)
                        DEACTIVATE_AND_RETURN();
                }
                break;
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
                if (frame_index == 0) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4))
                        DEACTIVATE_AND_RETURN();
                    if (attack_state.collision_result != 0) {
                        next_sequence_frame();
                        float packet[3] = {0.0f, 0.0f, sequence_index + 7};
                        spawn_unparented_related_object(AliceObjectShotBChild, position_x,
                                                        position_y, facing, 1, packet, 3);
                        return;
                    }
                    if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f ||
                        position_y < -160.0f)
                        DEACTIVATE_AND_RETURN();
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    position_x = facing * velocity_x + position_x;
                    position_y = velocity_y + position_y;
                }
                if (frame_index == 1) {
                    scale_x *= 0.85f;
                    scale_y = scale_x;
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
                break;
            case 33:
                if (parent_object) {
                    if (state_0 == 0) {
                        if (parent_object->sequence_index != 14)
                            state_0 = 1;
                        if (sequence_time < 45) {
                            position_x =
                                static_cast<double>(60 * facing) + parent_object->position_x;
                            position_y = parent_object->position_y + 5.0;
                            scale_x = (sequence_time & 2) * static_cast<double>(0.2f) + 1.0;
                            scale_y = scale_x;
                        } else
                            state_0 = 1;
                        if (owner_character->current_action > FighterLastBeforeHitReaction &&
                            owner_character->current_action < FighterStandingGuardFirst)
                            DEACTIVATE_AND_RETURN();
                    }
                } else
                    state_0 = 1;
                if (state_0 == 1) {
                    scale_x *= 0.85f;
                    scale_y = scale_x;
                    if (scale_x < 0.02f)
                        DEACTIVATE_AND_RETURN();
                }
                break;
            case 34:
                if (parent_object) {
                    if (state_0 <= 1 && parent_object->state_0 == 1)
                        state_0 = 2;
                    if (state_0 == 0) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                        scale_y += 0.1f;
                        if (scale_y > 0.75f) {
                            scale_y = 0.75f;
                            state_0 = 1;
                            attack_state.remaining_hits = 10;
                            return;
                        }
                    }
                    if (state_0 == 1) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                        if (parent_object->state_0 == 1)
                            state_0 = 2;
                        count_projectile_graze(0);
                        if (attack_state.collision_result != 0 && ++count_1 >= 3) {
                            count_1 = 0;
                            attack_state.collision_result = 0;
                        }
                    }
                } else
                    state_0 = 2;
                if (state_0 == 2) {
                    attack_state.remaining_hits = 0;
                    scale_y *= 0.85f;
                    if (scale_y <= 0.01f)
                        DEACTIVATE_AND_RETURN();
                }
                break;
            }
            advance_frame_and_dispatch();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
                select_sequence(0);
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
                float packet[3] = {0.0f, 0.0f, 22.0f};
                spawn_unparented_related_object(AliceObjectFutureBunraku,
                                                (40 * facing) + position_x, position_y, facing, 1,
                                                packet, 3);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                owner_character->dispatch_character_wave_handle(29);
                velocity_x = 40.0f;
                velocity_y = 0.0f;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
                select_sequence(0);
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 9) {
                select_sequence(0);
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                sequence_index == 10) {
                velocity_y = 15.0f;
                count_0 = 0;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                sequence_index == 11) {
                select_sequence(0);
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                sequence_index == 13) {
                select_sequence(0);
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                sequence_index == 15) {
                select_sequence(0);
                return;
            }
            if (sequence_index == 2) {
                if (frame_index >= 2 && frame_index <= 6) {
                    if (frame_timer != 0)
                        return;
                    attack_state.remaining_hits = 1;
                    if (attack_state.collision_result != 0)
                        flag_0 = 1;
                    attack_state.collision_result = 0;
                }
                if (frame_timer == 0 && frame_index == 8 && flag_0 > 0)
                    attack_state.collision_result = th105::CollisionHitConfirm;
            }
            return;
        }
    }
    case Alice::SPELL_COMMANDED_DOLL: {
        {
            short entryPhase = sequence_index;
            switch (entryPhase) {
            case 1:
            case 2: {
                if (owner_character->current_action != Alice::SPELL_COMMAND_PLACED_DOLLS ||
                    owner_character->sequence_index != 1) {
                    select_sequence(3);
                    return;
                }
                if (entryPhase == 2) {
                    count_projectile_graze(0);
                    count_recoverable_clash(0);
                    if (attack_state.collision_result != 0 && ++count_0 > 4) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        attack_state.collision_result = 0;
                    }
                    if (sequence_time % 3 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = RANDOM_FLOAT(15) + 5.0;
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(Alice::SPELL_COMMANDED_DOLL, position_x,
                                                        position_y, facing, -1, packet, 3);
                    }
                }
                break;
            }
            case 3:
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
                break;
            case 4: {
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (owner_character->current_action != Alice::SPELL_COMMAND_PLACED_DOLLS ||
                    owner_character->sequence_index != 1)
                    DEACTIVATE_AND_RETURN();
                publish_bounds_descriptor(0, 10, scale_x * 256.0, -10, rotation_z, 0, 0);
                if (update_from_owner_and_target(6))
                    return;
                if (attack_state.collision_result != 0 && ++count_0 > 4) {
                    count_0 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                break;
            }
            case 5:
                if (count_0 == 0) {
                    if (parent_object && parent_object->sequence_index == 2) {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                    } else
                        count_0 = 1;
                } else {
                    scale_x *= 0.98f;
                    scale_y = scale_x;
                    if (color_alpha < 6)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 6;
                    color_blue -= 6;
                    color_green -= 6;
                }
                break;
            case 6:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= 0.95f;
                scale_x *= 0.99f;
                scale_y = scale_x;
                if (color_alpha < 6)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 6;
                color_blue -= 6;
                color_green -= 6;
                STEP_POSITION();
                break;
            }
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
                float packet[3] = {0.0f, 0.0f, 5.0f};
                spawn_parented_related_object(Alice::SPELL_COMMANDED_DOLL, position_x, position_y,
                                              facing, -1, packet, 3);
            }
            return;
        }
    }
    case AliceStoryObjectSuicideSquad: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0 || attack_state.health < -500) {
                select_sequence(2);
                return;
            }
            if (sequence_time >= 60) {
                next_sequence_block();
                owner_character->dispatch_character_wave_handle(34);
                th105::Character *target = attack_state.opponent;
                double aim =
                    atan2_degrees(target->position_y + 100.0 - position_y,
                                  (target->position_x - static_cast<double>(position_x)) * facing);
                spawn_params[SpawnParamHeading] = 15.0 - aim - RANDOM_FLOAT(30);
                spawn_params[SpawnParamSpeed] = 0.0f;
                if (spawn_params[SpawnParamHeading] > 60.0f)
                    spawn_params[SpawnParamHeading] = 60.0f;
                if (spawn_params[SpawnParamHeading] < -60.0f)
                    spawn_params[SpawnParamHeading] = -60.0f;
                return;
            }
            velocity_y *= 0.9f;
            velocity_x = 0.9f * velocity_x;
            position_x = velocity_x * static_cast<double>(facing) + position_x;
            position_y += velocity_y;
            break;
        case 1: {
            if (owner_character->attack_state.health <= 0 || attack_state.health < -500) {
                select_sequence(2);
                return;
            }
            if (sequence_time % 3 == 0) {
                float packet[3] = {0.0f, 0.0f, 6.0f};
                spawn_unparented_related_object(AliceStoryObjectSuicideSquad, position_x,
                                                position_y, facing, -1, packet, 3);
            }
            if (position_y + velocity_y <= stage_surface_height_at_x(this) ||
                attack_state.health < 0 ||
                square_float_value(attack_state.opponent->position_x - position_x) +
                        square_float_value(attack_state.opponent->position_y + 100.0 -
                                           position_y) <=
                    2500.0) {
                publish_battle_layout_scalar(5.0f);
                next_sequence_block();
                float packet[3] = {0.0f, 0.0f, 3.0f};
                spawn_unparented_related_object(AliceStoryObjectSuicideSquad, position_x,
                                                position_y, facing, 1, packet, 3);
                owner_character->dispatch_character_wave_handle(6);
                velocity_y = RANDOM_FLOAT(5) + 8.0;
                velocity_x *= 0.2f;
                return;
            }
            if (position_x > 1580.0f || position_x < -300.0f || position_y > 1000.0f)
                DEACTIVATE_AND_RETURN();
            switch (g_battle_difficulty) {
            case DifficultyLunatic: {
                turn_heading_toward_related(0.0f, 1.5f, 100.0f);
                spawn_params[SpawnParamSpeed] += 0.5;
                if (spawn_params[SpawnParamHeading] > 90.0f)
                    spawn_params[SpawnParamHeading] = 90.0f;
                if (spawn_params[SpawnParamHeading] < -90.0f)
                    spawn_params[SpawnParamHeading] = -90.0f;
                if (spawn_params[SpawnParamSpeed] >= 30.0f)
                    spawn_params[SpawnParamSpeed] = 30.0f;
                break;
            }
            case DifficultyHard: {
                turn_heading_toward_related(0.0f, 1.0f, 100.0f);
                spawn_params[SpawnParamSpeed] += 0.4f;
                if (spawn_params[SpawnParamHeading] > 90.0f)
                    spawn_params[SpawnParamHeading] = 90.0f;
                if (spawn_params[SpawnParamHeading] < -90.0f)
                    spawn_params[SpawnParamHeading] = -90.0f;
                if (spawn_params[SpawnParamSpeed] >= 25.0f)
                    spawn_params[SpawnParamSpeed] = 25.0f;
                break;
            }
            case DifficultyNormal: {
                turn_heading_toward_related(0.0f, 0.5f, 100.0f);
                spawn_params[SpawnParamSpeed] += 0.3f;
                if (spawn_params[SpawnParamHeading] > 90.0f)
                    spawn_params[SpawnParamHeading] = 90.0f;
                if (spawn_params[SpawnParamHeading] < -90.0f)
                    spawn_params[SpawnParamHeading] = -90.0f;
                if (spawn_params[SpawnParamSpeed] >= 20.0f)
                    spawn_params[SpawnParamSpeed] = 20.0f;
                break;
            }
            case DifficultyEasy: {
                turn_heading_toward_related(0.0f, 0.25f, 100.0f);
                spawn_params[SpawnParamSpeed] += 0.3f;
                if (spawn_params[SpawnParamHeading] > 90.0f)
                    spawn_params[SpawnParamHeading] = 90.0f;
                if (spawn_params[SpawnParamHeading] < -90.0f)
                    spawn_params[SpawnParamHeading] = -90.0f;
                if (spawn_params[SpawnParamSpeed] >= 15.0f)
                    spawn_params[SpawnParamSpeed] = 15.0f;
                break;
            }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 2:
            rotation_z += 15.0;
            if (color_alpha <= 5)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 5;
            velocity_y -= 0.5;
            position_x = static_cast<double>(facing) * velocity_x + position_x;
            position_y += velocity_y;
            break;
        case 3:
            count_projectile_graze(0);
            count_recoverable_clash(0);
            scale_x -= 0.01f;
            scale_y = scale_x;
            if (color_alpha <= 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
            break;
        case 4:
            scale_x += 0.02f;
            scale_y = scale_x;
            if (sequence_time > 0) {
                if (color_blue <= 20) {
                    color_green -= 20;
                    color_blue -= 20;
                } else {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_green = 0;
                    color_blue = 0;
                    color_alpha -= 20;
                }
            }
            break;
        case 5:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (sequence_time >= 0) {
                if (color_blue >= 30) {
                    color_green -= 30;
                    color_blue -= 30;
                } else {
                    color_green = 0;
                    color_blue = 0;
                }
                if (color_alpha < 25)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 25;
            }
            break;
        case 6:
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                DEACTIVATE_AND_RETURN();
            break;
        }
        FINISH();
    }
    case AliceStoryObjectSoldierOfCross: {
        if (sequence_index == 0) {
            if (attack_state.health <= -500 || owner_character->attack_state.health <= 0)
                select_sequence(1);
            if (sequence_time == 0) {
                float packet[3] = {0.0f, 0.0f,
                                   spawn_params[SpawnParamSelector3] == 0.0f ? 3.0f : 4.0f};
                spawn_parented_related_object(AliceStoryObjectSoldierOfCross, position_x,
                                              position_y, facing, 1, packet, 3);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && ++count_2 >= 3) {
                count_2 = 0;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (state_0 == 0) {
                spawn_params[SpawnParamSpeed] -= 0.1f;
                if (spawn_params[SpawnParamSpeed] < 1.0f) {
                    spawn_params[SpawnParamSpeed] = 1.0f;
                    state_0 = 1;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            }
            if (state_0 == 1) {
                if (++count_1 >= 30) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    state_0 = 2;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            }
            if (state_0 == 2) {
                spawn_params[SpawnParamHeading] =
                    -atan2_degrees(owner_character->position_y + 100.0 - position_y,
                                   owner_character->position_x - position_x);
                spawn_params[SpawnParamSpeed] += 0.25;
                if (dx_squared_0 > 6.0f)
                    dx_squared_0 = 6.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
                double dySquared =
                    square_float_value(owner_character->position_y + 100.0 - position_y);
                if (square_float_value(owner_character->position_x - position_x) + dySquared <=
                    400.0)
                    DEACTIVATE_AND_RETURN();
            }
        }
        if (sequence_index == 1) {
            if (velocity_x > 5.0f)
                velocity_x = 5.0f;
            if (velocity_x < -5.0f)
                velocity_x = -5.0f;
            if (velocity_y > 5.0f)
                velocity_y = 5.0f;
            if (velocity_y < -5.0f)
                velocity_y = -5.0f;
            velocity_y -= 0.5;
            position_x = velocity_x + position_x;
            position_y += velocity_y;
            rotation_z += 15.0;
            if (color_alpha < 10)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 10;
        }
        if (sequence_index == 2 && update_from_owner_and_target(1))
            return;
        short phase = sequence_index;
        if (phase == 3 || phase == 4) {
            if (parent_object) {
                if (parent_object->sequence_index != 0) {
                    if (color_alpha < 10)
                        DEACTIVATE_AND_RETURN();
                    scale_x += 0.1f;
                    color_alpha -= 10;
                } else {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    nextY = scale_x + 0.1f;
                    scale_x = nextY;
                    if (nextY > 2.5f)
                        scale_x = 2.0f;
                    scale_y = scale_x;
                    if (color_alpha <= 225)
                        color_alpha += 30;
                    else
                        color_alpha = 255;
                }
            } else {
                if (color_alpha < 15)
                    DEACTIVATE_AND_RETURN();
                scale_x += 0.1f;
                scale_y = scale_x;
                color_alpha -= 15;
            }
            rotation_z += 25.0;
        }
        FINISH();
    }
    case AliceStoryObjectSoullessFolkDance: {
        {
            short phase = sequence_index;
            if (phase <= 3 && owner_character->attack_state.health <= 0) {
                select_sequence(4);
                return;
            }
            switch (phase) {
            case 0:
            case 1: {
                spawn_params[SpawnParamSpeed] *= 0.9f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                rotation_z += 25.0;
                position_x = velocity_x + position_x;
                position_y = velocity_y + position_y;
                break;
            }
            case 2: {
                if (sequence_time >= 400) {
                    next_sequence_block();
                    return;
                }
                float dx = position_x - saved_x_0;
                float dy = position_y - saved_y_1;
                float radius = sqrt_float_value(dy * dy + dx * dx);
                velocity_x = (dx - dy * static_cast<double>(facing) * 3.0) / radius;
                velocity_y = (dy - dx * static_cast<double>(facing) * -3.0) / radius;
                float angle = 90.0 - atan2_degrees(velocity_y, facing * velocity_x);
                spawn_params[SpawnParamHeading] = angle;
                rotation_z = angle;
                if (sequence_time % 2 == 0) {
                    angle_2 = RANDOM_FLOAT(90) + spawn_params[SpawnParamHeading] - 45.0;
                    float packet[3] = {angle_2, 0.0f, 5.0f};
                    spawn_unparented_related_object(
                        AliceStoryObjectSoullessFolkDance,
                        lookup_orientation_cosine_quantized_abs(-angle_2) * 100.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-angle_2) * 100.0 + position_y,
                        facing, 1, packet, 3);
                }
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (sequence_time % 6 == 0) {
                        angle_2 = RANDOM_FLOAT(20) + spawn_params[SpawnParamHeading] - 10.0;
                        float packet[3];
                        packet[0] = angle_2;
                        packet[1] = RANDOM_FLOAT(60) * 0.1f + 7.0;
                        packet[2] = count_2 % 7;
                        spawn_unparented_related_object(
                            AliceStoryObjectSoullessFolkDanceChild,
                            lookup_orientation_cosine_quantized_abs(-angle_2) * 50.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-angle_2) * 50.0 + position_y,
                            facing, 1, packet, 3);
                        ++count_2;
                        owner_character->dispatch_character_wave_handle(0);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 6 == 0) {
                        angle_2 = RANDOM_FLOAT(20) + spawn_params[SpawnParamHeading] - 10.0;
                        float packet[3];
                        packet[0] = angle_2;
                        packet[1] = RANDOM_FLOAT(60) * 0.1f + 7.0;
                        packet[2] = count_2 % 7;
                        spawn_unparented_related_object(
                            AliceStoryObjectSoullessFolkDanceChild,
                            lookup_orientation_cosine_quantized_abs(-angle_2) * 50.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-angle_2) * 50.0 + position_y,
                            facing, 1, packet, 3);
                        ++count_2;
                        owner_character->dispatch_character_wave_handle(0);
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time % 6 == 0) {
                        angle_2 = RANDOM_FLOAT(20) + spawn_params[SpawnParamHeading] - 10.0;
                        float packet[3];
                        packet[0] = angle_2;
                        packet[1] = RANDOM_FLOAT(60) * 0.1f + 7.0;
                        packet[2] = count_2 % 7;
                        spawn_unparented_related_object(
                            AliceStoryObjectSoullessFolkDanceChild,
                            lookup_orientation_cosine_quantized_abs(-angle_2) * 50.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-angle_2) * 50.0 + position_y,
                            facing, 1, packet, 3);
                        ++count_2;
                        owner_character->dispatch_character_wave_handle(0);
                    }
                    break;
                case DifficultyEasy:
                    if (sequence_time % 6 == 0) {
                        angle_2 = RANDOM_FLOAT(20) + spawn_params[SpawnParamHeading] - 10.0;
                        float packet[3];
                        packet[0] = angle_2;
                        packet[1] = RANDOM_FLOAT(60) * 0.1f + 7.0;
                        packet[2] = count_2 % 7;
                        spawn_unparented_related_object(
                            AliceStoryObjectSoullessFolkDanceChild,
                            lookup_orientation_cosine_quantized_abs(-angle_2) * 50.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-angle_2) * 50.0 + position_y,
                            facing, 1, packet, 3);
                        ++count_2;
                        owner_character->dispatch_character_wave_handle(0);
                    }
                    break;
                }
                if (attack_state.collision_result != 0 && ++count_0 >= 5) {
                    count_0 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                break;
            }
            case 3: {
                float dx = position_x - saved_x_0;
                float dy = position_y - saved_y_1;
                float radius = sqrt_float_value(dy * dy + dx * dx);
                velocity_x = (dx - dy * facing * 3.0) / radius;
                velocity_y = (dy - dx * facing * -3.0) / radius;
                float angle = 90.0 - atan2_degrees(velocity_y, facing * velocity_x);
                spawn_params[SpawnParamHeading] = angle;
                rotation_z = angle;
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else
                    DEACTIVATE_AND_RETURN();
                break;
            }
            case 4:
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                if (velocity_x < -5.0f)
                    velocity_x = -5.0f;
                if (velocity_y > 5.0f)
                    velocity_y = 5.0f;
                if (velocity_y < -5.0f)
                    velocity_y = -5.0f;
                velocity_y -= 0.5;
                position_x = velocity_x + position_x;
                position_y += velocity_y;
                rotation_z += 15.0;
                if (color_alpha < 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
                break;
            case 5:
                scale_x += 0.01f;
                scale_y *= 0.8f;
                if (scale_y <= 0.05f)
                    DEACTIVATE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], 15.0f);
                STEP_POSITION();
                break;
            }
            FINISH();
        }
    }
    case AliceStoryObjectSoullessFolkDanceChild: {
        {
            int collision = attack_state.collision_result;
            if (collision == th105::CollisionClashOverpowered)
                DEACTIVATE_AND_RETURN();
            if (sequence_index <= 6) {
                if (frame_index == 0) {
                    if (collision != 0 || sequence_time >= 60) {
                        next_sequence_frame();
                        return;
                    }
                    if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f ||
                        position_y < -160.0f)
                        DEACTIVATE_AND_RETURN();
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    STEP_POSITION();
                }
                if (frame_index == 1) {
                    scale_x *= 0.85f;
                    scale_y = scale_x;
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            } else {
                scale_x *= 0.9f;
                scale_y = scale_x;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
            FINISH();
        }
    }
    case FighterObjectParticle: {
        update_ping_pong_motion_and_periodic_spawn();
        FINISH();
    }
    case FighterObjectGuardBarrier: {
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterCrouchingGuardFirst - 1 &&
                owner_character->current_action < FighterAirGuard) {
                position_x = (60 * facing) + owner_character->position_x;
                position_y = owner_character->position_y + 60.0;
            }
            if (owner_character->current_action > FighterHitReactionLast &&
                owner_character->current_action < FighterCrouchingGuardFirst) {
                position_x = (60 * facing) + owner_character->position_x;
                position_y = owner_character->position_y + 110.0;
            }
            if (owner_character->current_action == FighterAirGuard) {
                position_x = (60 * facing) + owner_character->position_x;
                position_y = owner_character->position_y + 100.0;
            }
            if (owner_character->current_action < FighterStandingGuardFirst ||
                owner_character->current_action > FighterAirGuard) {
                next_sequence_block();
                owner_character->guard_barrier_spawned = 0;
            }
        }
        if (sequence_index == 1) {
            if (color_alpha < 10)
                DEACTIVATE_AND_RETURN();
            color_green -= 10;
            color_blue -= 10;
            color_alpha -= 10;
        }
        FINISH();
    }
    case FighterObjectStoryCarrier: {
        {
            short phase = sequence_index;
            switch (phase) {
            case 0: {
                velocity_y -= 0.3f;
                if (position_y + velocity_y <= stage_surface_height_at_x(this)) {
                    owner_character->story_effect_phase_done = 1;
                    position_y = stage_surface_height_at_x(this);
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    acceleration_y = 0.0f;
                    select_sequence(1);
                    return;
                }
                break;
            }
            case 2:
                if (owner_character->story_effect_resume_requested == 1) {
                    next_sequence_block();
                    facing = 1;
                    return;
                }
                break;
            case 3:
            case 4:
                if (phase >= 4)
                    velocity_y -= acceleration_y;
                break;
            }
            position_x = facing * velocity_x + position_x;
            position_y += velocity_y;
            if (advance_frame_and_dispatch())
                --active;
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
                velocity_x = 15.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.2f;
            }
            return;
        }
    }
    default:
        advance_frame_and_dispatch();
        return;
    }
}
