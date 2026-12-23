// JP1.06a UdongeObject primary-vtable +0x28 action-state update (0x005D46C0).
#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "characters/udonge/UdongeObjectUpdate.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/udonge/UdongeActions.hpp"

using namespace th105;

namespace th105 {

#define RANDOM_BELOW(n) static_cast<unsigned>(selector_random_roll(n))
#define RANDOM_FLOAT(n) static_cast<float>(RANDOM_BELOW(n))

} // namespace th105

void UdongeObject::update_action()
{
    int count;
    switch (current_action) {
    case UdongeObjectShotB:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                        retire();
                        return;
                    }
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 3.0f) spawn_params[SpawnParamSpeed] = 3.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    count_recoverable_clash(2);
                    if (sequence_time > 120 || attack_state.collision_result != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                UdongeObjectShotB, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 1:
                scale_x -= 0.1f;
                scale_y -= 0.1f;
                break;
            case 2:
                {
                    scale_x -= 0.01f;
                    scale_y -= 0.01f;
                    if (scale_x < 0.5 || sequence_time > 10) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x <= 0.0 || color_alpha <= 0) {
                        retire();
                        return;
                    }
                                        spawn_params[SpawnParamSpeed] -= 1.25;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 3:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    facing = parent_object->facing;
                    position_x =
                        static_cast<float>(parent_object->facing * parent_object->velocity_x +
                                           parent_object->position_x);
                    position_y = parent_object->velocity_y+parent_object->position_y;
                    rotation_z = parent_object->rotation_z;
                    color_alpha = parent_object->color_alpha;
                    break;
                }
            case 4:
                {
                    if (owner_character->illusion_shot_ticks > 0) {
                        attack_state.remaining_hits = 1;
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                            retire();
                            return;
                        }
                        if (color_alpha < 245) color_alpha += 10;
                        else color_alpha = 255;
                    } else {
                        attack_state.remaining_hits = 0;
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                            retire();
                            return;
                        }
                        if (color_alpha > 138) color_alpha -= 10;
                        else color_alpha = 128;
                    }
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 3.0f) spawn_params[SpawnParamSpeed] = 3.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    if (sequence_time > 120 || attack_state.collision_result != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                UdongeObjectShotB, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0) {
                if (frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            }
            return;
        }
    case UdongeObjectShotC:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) replace_secondary_animation(991, 15.0f, 10, 1, 2);
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                spawn_params[SpawnParamSpeed] += 0.5;
                turn_heading_toward_related(0.0f, 0.2f, 100.0f);
                                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time%4 == 0) {
                    float trail[3] = {
                        rotation_z, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, trail, 3);
                }
                position_x = velocity_x*facing+position_x;
                position_y = velocity_y+position_y;
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 || sequence_time >= 180) {
                    owner_character->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 1) {
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 4;
                            flag_1 = 1;
                        }
                    }
                    if (flag_1 == 1) {
                        float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0) {
                        if (++count_0 > 5) {
                            count_0 = 0;
                            attack_state.collision_result = 0;
                        }
                    }
                    if (attack_state.remaining_hits == 0 && scale_x >= 1.0f) {
                        frame_index = 1;
                        frame_timer = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 2) {
                scale_x += rate_0;
                rate_0 *= 0.85f;
                if (rate_0 <= 0.02f) rate_0 = 0.02f;
                scale_y = scale_x;
                if (sequence_time >= 10) {
                    if (color_alpha >= 8) {
                        color_alpha -= 8;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 3) {
                scale_x += 0.04f;
                scale_y += 0.04f;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 4) {
                scale_x += 0.01f;
                scale_y += 0.01f;
                if (color_alpha >= 40) {
                    color_alpha -= 40;
                    color_blue -= 40;
                    color_green -= 40;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 5) {
                rotation_z = rate_0+rotation_z;
                rate_0 *= 0.9f;
                scale_x += growth_1;
                scale_y = scale_x;
                growth_1 *= 0.95f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 6) {
                rotation_z -= rate_0;
                rate_0 = 0.95f*rate_0;
                scale_x += growth_1;
                scale_y = scale_x;
                growth_1 = 0.85f*growth_1;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 7) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                spawn_params[SpawnParamSpeed] += 0.25;
                turn_heading_toward_related(0.0f, 1.0f, 100.0f);
                                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time%4 == 0) {
                    float trail[3] = {
                        rotation_z, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, trail, 3);
                }
                position_x = velocity_x*facing+position_x;
                position_y = velocity_y+position_y;
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 || sequence_time >= 180) {
                    owner_character->dispatch_character_wave_handle(2);
                    float packet[3] = {
                        0.0f, 0.0f, 12.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 11.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 8) {
                if (owner_character->illusion_shot_ticks > 0) {
                    attack_state.remaining_hits = 1;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 4)) {
                        retire();
                        return;
                    }
                    if (color_alpha < 245) color_alpha += 10;
                    else color_alpha = 255;
                    if (sequence_time%4 == 0) {
                        float trail[3] = {
                            rotation_z, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1,
                                                        trail,
                                                        3);
                    }
                } else {
                    attack_state.remaining_hits = 0;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                        retire();
                        return;
                    }
                    if (color_alpha > 138) color_alpha -= 10;
                    else color_alpha = 128;
                }
                spawn_params[SpawnParamSpeed] += 0.5;
                turn_heading_toward_related(0.0f, 0.2f, 100.0f);
                                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                position_x = velocity_x*facing+position_x;
                position_y = velocity_y+position_y;
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 || sequence_time >= 180) {
                    owner_character->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 10.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 9) {
                if (owner_character->illusion_shot_ticks > 0) {
                    attack_state.remaining_hits = 1;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 4)) {
                        retire();
                        return;
                    }
                    if (color_alpha < 245) color_alpha += 10;
                    else color_alpha = 255;
                    if (sequence_time%4 == 0) {
                        float trail[3] = {
                            rotation_z, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1,
                                                        trail,
                                                        3);
                    }
                } else {
                    attack_state.remaining_hits = 0;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                        retire();
                        return;
                    }
                    if (color_alpha > 138) color_alpha -= 10;
                    else color_alpha = 128;
                }
                spawn_params[SpawnParamSpeed] += 0.25;
                turn_heading_toward_related(0.0f, 1.0f, 100.0f);
                                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                position_x = velocity_x*facing+position_x;
                position_y = velocity_y+position_y;
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 || sequence_time >= 180) {
                    owner_character->dispatch_character_wave_handle(2);
                    float packet[3] = {
                        0.0f, 0.0f, 12.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 11.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 10) {
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 4;
                            flag_1 = 1;
                        }
                    }
                    if (flag_1 == 1) {
                        float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0) {
                        if (++count_0 > 5) {
                            count_0 = 0;
                            attack_state.collision_result = 0;
                        }
                    }
                    if (attack_state.remaining_hits == 0 && scale_x >= 1.0f) {
                        frame_index = 1;
                        frame_timer = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 11) {
                if (sequence_time == 5 || sequence_time == 10) {
                    float packet[3] = {
                        0.0f, 0.0f, 12.0f
                    }
                    ;
                    spawn_unparented_related_object(
                        UdongeObjectShotC, static_cast<float>((position_x + 80.0) - RANDOM_FLOAT(160)),
                        static_cast<float>((position_y + 80.0) - RANDOM_FLOAT(160)), facing, 1,
                        packet, 3);
                }
                if (sequence_time == 10) {
                    retire();
                    return;
                }
            }
            if (sequence_index == 12) {
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 3;
                            flag_1 = 1;
                        }
                    }
                    if (flag_1 == 1) {
                        float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0) {
                        if (++count_0 > 5) {
                            count_0 = 0;
                            attack_state.collision_result = 0;
                        }
                    }
                    if (attack_state.remaining_hits == 0 && scale_x >= 1.0f) {
                        frame_index = 1;
                        frame_timer = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case UdongeObjectShot2C:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index <= 1) {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    for (int offset = 80; offset < 305; offset += 15)
                        emit_effect(CommonEffectSmallOrb,
                                    static_cast<float>(RANDOM_FLOAT(15) + (offset * facing +
                                                                 static_cast<double>(position_x))),
                                    static_cast<float>(RANDOM_FLOAT(60) + position_y), facing, 1);
                    {
                        retire();
                        return;
                    }
                }
                if (owner_character->current_action == FighterShot2C) {
                    position_x = owner_character->position_x;
                    position_y = owner_character->position_y;
                    count_projectile_graze(0);
                    if (sequence_index == 1 && sequence_time >= 15) {
                        next_sequence_block();
                        return;
                    }
                } else {
                    _ReadWriteBarrier(); // TRANSITIONAL: the barrier becomes this successor's only head-merge DAG head, so case 802 keeps both receiver moves (docs/UDONGE_OBJECT_UPDATE_2026_10_28.md).
                    select_sequence(2);
                    return;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) retire();
            return;
        }
    case UdongeObjectMindExplosion:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                        retire();
                        return;
                    }
                    turn_heading_toward_related(0.0f, 0.4f, 100.0f);
                                        rotation_z = spawn_params[SpawnParamHeading];
                    if (sequence_time == 0 || sequence_time == 5 || sequence_time == 10) {
                        float packet[3] = {
                            spawn_params[SpawnParamHeading], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RANDOM_FLOAT(14)+(spawn_params[SpawnParamHeading]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented_related_object(
                            UdongeObjectMindExplosion,
                            static_cast<float>(position_x - lookup_orientation_cosine_quantized_abs(
                                                                -spawn_params[SpawnParamHeading]) *
                                                                static_cast<float>(35 * facing)),
                            static_cast<float>(
                                position_y -
                                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 35.0),
                            facing, 1, packet, 3);
                    }
                    spawn_params[SpawnParamSpeed] += 0.5;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    position_x = velocity_x*facing+position_x;
                    position_y = velocity_y+position_y;
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 || sequence_time >= 179) {
                        owner_character->dispatch_character_wave_handle(6);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 8; ++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented_related_object(
                                UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        spawn_unparented_related_object(UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        spawn_unparented_related_object(UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        spawn_unparented_related_object(UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 4;
                            flag_1 = 1;
                        }
                    }
                    if (flag_1 == 1) {
                        float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0) {
                        if (attack_state.collision_result == th105::CollisionClashInterrupted ||
                            attack_state.collision_result == th105::CollisionClashResisted)
                            count_0 = 5;
                        if (attack_state.remaining_hits > 0 && ++count_0 > 5) {
                            count_0 = 0;
                            attack_state.collision_result = 0;
                        }
                    }
                    if (attack_state.remaining_hits == 0 && scale_x >= 1.0f) {
                        frame_index = 1;
                        frame_timer = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time >= 15) {
                        scale_x *= 0.95f;
                        scale_y = scale_x;
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 3:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    // Both writes are present at5D68A2/5D68AE; do not silently repair the target's overwrite.
                    scale_x += 0.05f;
                    scale_x = scale_y;
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                        color_blue -= 10;
                        color_green -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_z += 10.0;
                scale_x += 0.25;
                scale_y = scale_x;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x *= 0.5;
                scale_y = scale_x;
                if (sequence_time >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                rotation_z = rate_0+rotation_z;
                rate_0 *= 0.9f;
                scale_x += growth_1;
                scale_y = scale_x;
                growth_1 *= 0.95f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                rotation_z -= rate_0;
                rate_0 *= 0.95f;
                scale_x += growth_1;
                scale_y = scale_x;
                growth_1 *= 0.85f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0) {
                if (frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            }
            return;
        }
    case UdongeObjectMindBending:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                        retire();
                        return;
                    }
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 2.0f) spawn_params[SpawnParamSpeed] = 2.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    position_x = velocity_x*facing+position_x;
                    position_y = velocity_y+position_y;
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0) {
                        owner_character->dispatch_character_wave_handle(16);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectMindBending, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 2.0f;
                        spawn_unparented_related_object(UdongeObjectMindBending, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        {
                            retire();
                            return;
                        }
                    }
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RANDOM_FLOAT(14)+(spawn_params[SpawnParamHeading]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 5.0f;
                        spawn_unparented_related_object(
                            UdongeObjectMindBending,
                            static_cast<float>(position_x - lookup_orientation_cosine_quantized_abs(
                                                                -spawn_params[SpawnParamHeading]) *
                                                                static_cast<float>(35 * facing)),
                            static_cast<float>(
                                position_y -
                                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 35.0),
                            facing, 1, packet, 3);
                    }
                    if (sequence_time >= 30) {
                        float packet[4];
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        packet[2] = 2.0f;
                        spawn_unparented_related_object(UdongeObjectMindBending, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(UdongeObjectMindBending, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        float base_angle = RANDOM_FLOAT(360);
                        float index = 0.0f;
                        do {
                            packet[0] = static_cast<float>(RANDOM_FLOAT(40)+static_cast<double>(base_angle)+index*45.0);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(150)*static_cast<double>(0.1f)+20.0);
                            packet[3] = static_cast<float>(index+index+10.0);
                            spawn_unparented_related_object(
                                UdongeObjectMindBending, position_x, position_y, facing, 1,
                                packet, 4);
                            index += 1.0;
                        } while (index < 8.0f);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
            case 6:
                scale_x *= 0.99f;
                scale_y = scale_x;
                if (frame_index >= 1) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                scale_x += 0.3f;
                scale_y += 0.3f;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                rotation_z += 10.0;
                scale_x += 0.25;
                scale_y = scale_x;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                scale_x *= 0.5;
                scale_y = scale_x;
                if (sequence_time >= 4) {
                    retire();
                    return;
                }
                break;
            case 5:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    scale_x += 0.05f;
                    scale_x = scale_y;
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                        color_blue -= 10;
                        color_green -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 7:
                {
                                        spawn_params[SpawnParamSpeed] *= 0.9f;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    position_x = velocity_x*facing+position_x;
                    position_y = velocity_y+position_y;
                    spawn_params[SpawnParamDelay3] -= 1.0;
                    if (spawn_params[SpawnParamDelay3] <= 0.0f) {
                        owner_character->dispatch_character_wave_handle(16);
                        float packet[3];
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        if (owner_character->skill_levels[UdongeLevelMindBending] <= 1) packet[2] = 8.0f;
                        else if (owner_character->skill_levels[UdongeLevelMindBending] <= 3) packet[2] = 10.0f;
                        else packet[2] = 11.0f;
                        spawn_unparented_related_object(UdongeObjectMindBending, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 9.0f;
                        for (count = 0; count < 4; ++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(10)+10.0);
                            spawn_unparented_related_object(
                                UdongeObjectMindBending, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 8:
            case 10:
            case 11:
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 1;
                            flag_1 = 1;
                        }
                    }
                    if (flag_1 == 1) {
                        float variation = 0.1f*(sequence_time%2);
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    count_projectile_graze(0);
                    if (attack_state.remaining_hits == 0 && scale_x >= 1.0f) {
                        next_sequence_frame();
                        return;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 9:
                {
                                        spawn_params[SpawnParamSpeed] -= 1.0;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time >= 5) {
                        scale_x *= 0.95f;
                        scale_y = scale_x;
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case UdongeObjectMindDropping:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 8)) {
                        retire();
                        return;
                    }
                    if (sequence_time == 0 || sequence_time == 5 || sequence_time == 10) {
                        float packet[3] = {
                            spawn_params[SpawnParamHeading], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectMindExplosion, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RANDOM_FLOAT(14)+(rotation_z+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 7.0f;
                        spawn_unparented_related_object(
                            UdongeObjectMindDropping,
                            static_cast<float>(position_x - lookup_orientation_cosine_quantized_abs(
                                                                -spawn_params[SpawnParamHeading]) *
                                                                static_cast<float>(35 * facing)),
                            static_cast<float>(
                                position_y -
                                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 35.0),
                            facing, 1, packet, 3);
                    }
                    rotation_z = -atan2_degrees(velocity_y, velocity_x);
                                        spawn_params[SpawnParamSpeed] *= 0.95f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time < 45 && attack_state.collision_result == 0) {
                        position_x = facing*velocity_x+position_x;
                        position_y = position_y+velocity_y;
                        if (attack_state.collision_result == th105::CollisionGrazed) {
                            attack_state.collision_result = 0;
                            ++attack_state.remaining_hits;
                        }
                    } else {
                        owner_character->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectMindDropping, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(UdongeObjectMindDropping, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 1.0f;
                        float count = static_cast<float>(owner_character->skill_levels[UdongeLevelMindDropping]+8.0);
                        for (float index = 0.0f; index < count; index += 1.0f) {
                            packet[0] = static_cast<float>(RANDOM_FLOAT(40)+index*360.0/count);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(20)*static_cast<double>(0.1f)+8.0);
                            spawn_unparented_related_object(
                                UdongeObjectMindDropping, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                        retire();
                        return;
                    }
                    velocity_y -= 0.5;
                    rotation_z = -atan2_degrees(velocity_y, velocity_x);
                                        double next_y = static_cast<double>(position_y)+velocity_y;
                    if (!(stage_surface_height_at_x(this) >= next_y) && attack_state.collision_result == 0) {
                        position_x = facing*velocity_x+position_x;
                        position_y = position_y+velocity_y;
                    } else {
                        owner_character->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectMindDropping, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(UdongeObjectMindDropping, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 2:
                if (frame_index == 0) {
                    float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                    scale_x = static_cast<float>(variation+1.0);
                    scale_y = scale_x;
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 && ++count_0 > 5) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                if (frame_index == 0) {
                    float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                    scale_x = static_cast<float>(variation+1.0);
                    scale_y = scale_x;
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 && ++count_0 > 5) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 4:
                rotation_z += 10.0;
                scale_x += 0.25;
                scale_y = scale_x;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x *= 0.5;
                scale_y = scale_x;
                if (sequence_time >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                scale_x += 0.2f;
                scale_y += 0.2f;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    scale_x += 0.05f;
                    scale_x = scale_y;
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                        color_blue -= 10;
                        color_green -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case UdongeObjectIllusionaryBlast:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index <= 3) {
                                if (owner_character->current_action == UdongeSkillIllusionaryBlast) {
                    position_x = static_cast<float>(60*facing+owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y+108.0);
                }
                if (owner_character->current_action == UdongeSkillIllusionaryBlast + SkillStrong) {
                    position_x = static_cast<float>(20*facing+owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y+145.0);
                }
            }
            if (sequence_index <= 1) {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    for (count = 0; count < 40; ++count)
                        emit_effect(
                            CommonEffectSmallOrb,
                            static_cast<float>(
                                RANDOM_FLOAT(15) + (static_cast<double>(30 * count * facing) + position_x)),
                            position_y, facing, 1);
                    {
                        retire();
                        return;
                    }
                }
                rotation_z = spawn_params[SpawnParamSpin1]+rotation_z;
                if (owner_character->current_action != UdongeSkillIllusionaryBlast &&
                    owner_character->current_action != UdongeSkillIllusionaryBlast + SkillStrong) {
                    select_sequence(2);
                    return;
                }
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result != 0 && ++count_0 > 3) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
                if (sequence_time >= 30 || attack_state.remaining_hits <= 0) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 3) {
                if (parent_object) {
                    if (parent_object->sequence_index == 2) {
                        retire();
                        return;
                    }
                } else {
                    retire();
                    return;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) retire();
            return;
        }
    case UdongeObjectEyesightCleaning:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (frame_index == 0) {
                        if ((owner_character->current_action == UdongeSkillEyesightCleaning ||
                             owner_character->current_action == UdongeSkillEyesightCleaning + SkillStrong) &&
                            owner_character->sequence_index <= 1) {
                            position_x = static_cast<float>(50*facing+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+110.0);
                        } else if ((owner_character->current_action == UdongeSkillEyesightCleaning + SkillAirborne ||
                                    owner_character->current_action == UdongeSkillEyesightCleaning + SkillAirborneStrong) &&
                                   owner_character->sequence_index <= 1) {
                            position_x = static_cast<float>(50*facing+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+140.0);
                        } else {
                            next_sequence_frame();
                            return;
                        }
                        if (spawn_params[SpawnParamSpread1] == 0.0f) rotation_z = owner_character->cone_half_angle;
                        else rotation_z = -owner_character->cone_half_angle;
                        if (owner_character->current_action == UdongeSkillEyesightCleaning ||
                            owner_character->current_action ==
                                UdongeSkillEyesightCleaning + SkillStrong) {
                            position_x = static_cast<float>(50*facing+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+110.0);
                        }
                        if (owner_character->current_action ==
                                UdongeSkillEyesightCleaning + SkillAirborne ||
                            owner_character->current_action ==
                                UdongeSkillEyesightCleaning + SkillAirborneStrong) {
                            position_x = static_cast<float>(50*facing+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+140.0);
                        }
                        scale_y = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                         static_cast<float>(10 * sequence_time)) *
                                                         0.5 +
                                                     static_cast<double>(0.6f));
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_blue -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    if (attack_state.collision_result != 0 && ++count_0 >= 3) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                    if (sequence_time%5 == 0) {
                        float packet[3] = { RANDOM_FLOAT(360), 0.0f, 2.0f };
                        spawn_unparented_related_object(UdongeObjectEyesightCleaning, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (attack_state.remaining_hits <= 0 || sequence_time >= 30 ||
                        owner_character->current_action < UdongeSkillEyesightCleaning ||
                        owner_character->current_action > UdongeSkillEyesightCleaning + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                rotation_z += 20.0;
                scale_x += 0.1f;
                scale_y += 0.1f;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_blue -= 20;
                    break;
                }
                retire();
                return;
            case 3:
                {
                if ((owner_character->current_action == UdongeSkillEyesightCleaning ||
                     owner_character->current_action == UdongeSkillEyesightCleaning + SkillStrong) &&
                    owner_character->sequence_index == 2) {
                    position_x = static_cast<float>(50 * facing + owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y + 110.0);
                    break;
                }
                if ((owner_character->current_action != UdongeSkillEyesightCleaning + SkillAirborne &&
                     owner_character->current_action != UdongeSkillEyesightCleaning + SkillAirborneStrong) ||
                    owner_character->sequence_index != 2) {
                    retire();
                    return;
                }
                    position_x = static_cast<float>(50*facing+owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y+140.0);
                    break;
                }
            case 4:
                {
                if ((owner_character->current_action == UdongeSkillEyesightCleaning ||
                     owner_character->current_action == UdongeSkillEyesightCleaning + SkillStrong) &&
                    owner_character->sequence_index <= 1) {
                    position_x = static_cast<float>(50 * facing + owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y + 110.0);
                }
                if ((owner_character->current_action == UdongeSkillEyesightCleaning + SkillAirborne ||
                     owner_character->current_action == UdongeSkillEyesightCleaning + SkillAirborneStrong) &&
                    owner_character->sequence_index <= 1) {
                    position_x = static_cast<float>(50 * facing + owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y + 140.0);
                }
                rotation_z = static_cast<float>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(3 * sequence_time)) *
                    (spawn_params[SpawnParamSpread1] * owner_character->cone_half_angle));
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_blue -= 10;
                    break;
                }
                    retire();
                    return;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            return;
        }
    case UdongeObjectRippleVision:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                rotation_z += 6.0;
                if (frame_index == 0) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 8)) {
                        retire();
                        return;
                    }
                    publish_bounds_descriptor(-20, static_cast<int>(scale_x * 50.0), 20,
                                              static_cast<int>(scale_x * -50.0),
                                              static_cast<short>(static_cast<int>(spawn_params[SpawnParamHeading])),
                                              0, 0);
                    scale_x += 0.03f;
                    scale_y = scale_x;
                    if (sequence_time%10 == 0) {
                        float packet[4] = {
                            spawn_params[SpawnParamHeading], 1.0f, 2.0f, scale_x
                        }
                        ;
                        if (owner_character->skill_levels[UdongeLevelRippleVision] >= 4) packet[2] = 3.0f;
                        spawn_unparented_related_object(UdongeObjectRippleVision, position_x, position_y, facing, 1,
                                                        packet,
                                                        4);
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(3);
                    if (attack_state.collision_result != 0) next_sequence_frame();
                }
                if (frame_index == 1) {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                    retire();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (sequence_index == 1) {
                rotation_z += 6.0;
                if (frame_index == 0) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 8)) {
                        retire();
                        return;
                    }
                    publish_bounds_descriptor(
                        static_cast<int>(scale_x * -20.0), static_cast<int>(scale_x * 50.0),
                        static_cast<int>(scale_x * 20.0), static_cast<int>(scale_x * -50.0),
                        static_cast<short>(static_cast<int>(spawn_params[SpawnParamHeading])), 0, 0);
                    scale_x += 0.05f;
                    scale_y = scale_x;
                    if (sequence_time%5 == 0) {
                        float packet[4] = {
                            spawn_params[SpawnParamHeading], 1.0f, 2.0f, scale_x
                        }
                        ;
                        if (owner_character->skill_levels[UdongeLevelRippleVision] >= 4) packet[2] = 3.0f;
                        spawn_unparented_related_object(UdongeObjectRippleVision, position_x, position_y, facing, 1,
                                                        packet,
                                                        4);
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0) {
                        if (attack_state.remaining_hits <= 0) {
                            next_sequence_frame();
                        } else {
                            if (++count_0 > 6) {
                                count_0 = 0;
                                attack_state.collision_result = 0;
                            }
                        }
                    }
                }
                if (frame_index == 1) {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (position_x > 1580.0f || position_x < -300.0 || position_y > 1060.0f || position_y < -100.0) {
                    retire();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (sequence_index == 2) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                scale_x += 0.1f;
                scale_y += 0.1f;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 3) {
                rotation_z += 6.0;
                if (frame_index == 0) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                        retire();
                        return;
                    }
                    publish_bounds_descriptor(-20, static_cast<int>(scale_x * 50.0), 20,
                                              static_cast<int>(scale_x * -50.0),
                                              static_cast<short>(static_cast<int>(spawn_params[SpawnParamHeading])),
                                              0, 0);
                    scale_x += 0.03f;
                    scale_y = scale_x;
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 || sequence_time >= 30) {
                        next_sequence_frame();
                        attack_state.remaining_hits = 0;
                    }
                }
                if (frame_index == 1) {
                                        scale_x += 0.03f;
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                    retire();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            {
                position_x = facing*velocity_x+position_x;
                position_y = velocity_y+position_y;
            }
                    if (advance_frame_and_dispatch()) retire();
            return;
        }
    case UdongeObjectFieldUltraRed:
        {
            {
                if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 1) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index == 0) {
                    angle_0 += 5.0;
                    if (angle_0 > 90.0f) angle_0 = 90.0f;
                    scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(angle_0)*spawn_params[SpawnParamScale0]);
                    scale_y = scale_x;
                    if (angle_0 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index == 1) {
                    double y_squared = square_float_value(static_cast<float>(position_y-(attack_state.opponent->position_y+100.0)));
                    double distance_squared = square_float_value(position_x-attack_state.opponent->position_x)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x*100.0)) > distance_squared) {
                        owner_character->bullet_shroud_ticks = static_cast<short>(
                            5 * ((owner_character->skill_levels[UdongeLevelFieldUltraRed] >= 1) +
                                 (owner_character->skill_levels[UdongeLevelFieldUltraRed] >= 3) +
                                 2 * (owner_character->skill_levels[UdongeLevelFieldUltraRed] >= 4) + 1));
                    }
                    if (sequence_time%15 == 0) {
                        float packet[3] = {
                            spawn_params[SpawnParamScale0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectFieldUltraRed, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (color_alpha >= 10) color_alpha -= 10;
                    else color_alpha = 0;
                    if (sequence_time >= spawn_params[SpawnParamDuration1]) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index == 2) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index == 3) {
                    scale_x += 0.02f;
                    scale_y = scale_x;
                    color_alpha = static_cast<unsigned char>(
                        static_cast<int>(lookup_orientation_sine_quantized_abs(
                                             static_cast<float>(6 * sequence_time)) *
                                         255.0));
                    if (6*sequence_time >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame_and_dispatch()) retire(); return; }
            }
        }
    case UdongeObjectFieldUltraViolet:
        {
            {
                if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst &&
                    sequence_index <= 1) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index == 0) {
                    angle_0 += 5.0;
                    if (angle_0 > 90.0f) angle_0 = 90.0f;
                    scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(angle_0)*spawn_params[SpawnParamScale0]);
                    scale_y = scale_x;
                    if (angle_0 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index == 1) {
                    double y_squared = square_float_value(static_cast<float>(position_y-(attack_state.opponent->position_y+100.0)));
                    double distance_squared = square_float_value(position_x-attack_state.opponent->position_x)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x*100.0)) > distance_squared) {
                        owner_character->illusion_shot_ticks =
                            static_cast<short>(20 * (owner_character->skill_levels[UdongeLevelFieldUltraViolet] >= 4) +
                                               30 * (owner_character->skill_levels[UdongeLevelFieldUltraViolet] >= 2) + 15);
                    }
                    if (sequence_time%15 == 0) {
                        float packet[3] = {
                            spawn_params[SpawnParamScale0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectFieldUltraViolet, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (color_alpha >= 10) color_alpha -= 10;
                    else color_alpha = 0;
                    if (sequence_time >= spawn_params[SpawnParamDuration1]) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index == 2) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index == 3) {
                    scale_x += 0.02f;
                    scale_y = scale_x;
                    color_alpha = static_cast<unsigned char>(
                        static_cast<int>(lookup_orientation_sine_quantized_abs(
                                             static_cast<float>(6 * sequence_time)) *
                                         255.0));
                    if (6*sequence_time >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame_and_dispatch()) retire(); return; }
            }
        }
    case UdongeObjectUnderSenseBreak:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if ((owner_character->current_action != UdongeSkillUnderSenseBreak &&
                     owner_character->current_action != UdongeSkillUnderSenseBreak + SkillStrong) ||
                    owner_character->sequence_index > 1) {
                    retire();
                    return;
                }
                position_relative_to_owner_offsets(0, 120);
                if (sequence_time%5 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectUnderSenseBreak, position_x, position_y, facing, 1, packet, 3);
                }
                if (sequence_time%8 == 0) {
                    float packet[3] = {
                        RANDOM_FLOAT(360), 0.0f, 3.0f
                    }
                    ;
                    spawn_parented_related_object(
                        UdongeObjectUnderSenseBreak, position_x, position_y,
                        static_cast<unsigned char>(
                            1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50u)),
                        1, packet, 3);
                }
                if (attack_state.collision_result != 0 && ++count_0 >= 4) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (sequence_index == 1) {
                rotation_z += 10.0;
                scale_x += 0.2f;
                scale_y = scale_x;
                if (color_alpha >= 25) {
                    color_alpha -= 25;
                    color_green -= 25;
                    color_blue -= 25;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 2) {
                scale_x += 0.02f;
                scale_y = scale_x;
                color_alpha = static_cast<unsigned char>(static_cast<int>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(6 * sequence_time)) *
                    255.0));
                if (6*sequence_time >= 180) {
                    retire();
                    return;
                }
            }
            if (sequence_index == 3) {
                if (parent_object) {
                                        position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                }
                rotation_z += 2.0;
                scale_x += 0.1f;
                scale_y *= 0.95f;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    retire();
                    return;
                }
            }
            { if (advance_frame_and_dispatch()) retire(); return; }
        }
    case UdongeObjectDisbeliefAspect:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
            case 1:
                {
                                        if (owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                                            if (owner_character->current_action == UdongeSkillDisbeliefAspect ||
                                                owner_character->current_action == UdongeSkillDisbeliefAspect + SkillStrong)
                                                flag_0 = 1;
                    }
                    if (flag_0 == 0) {
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index == 1 && frame_index >= 18) {
                            if (color_alpha >= 10) {
                                color_alpha -= 10;
                            } else {
                                retire();
                                return;
                            }
                        }
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            return;
                        }
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
            case 3:
                {
                                        if (owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                                            if (owner_character->current_action == UdongeSkillDisbeliefAspect ||
                                                owner_character->current_action == UdongeSkillDisbeliefAspect + SkillStrong)
                                                flag_0 = 1;
                    }
                    if (flag_0 == 0) {
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index == 3 && frame_index >= 20) {
                            if (color_alpha >= 10) {
                                color_alpha -= 10;
                            } else {
                                retire();
                                return;
                            }
                        }
                        velocity_y -= acceleration_y;
                        position_x = facing*velocity_x+position_x;
                        position_y = position_y+velocity_y;
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            return;
                        }
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
            case 5:
                {
                                        if (owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                                            if (owner_character->current_action == UdongeSkillDisbeliefAspect ||
                                                owner_character->current_action == UdongeSkillDisbeliefAspect + SkillStrong)
                                                flag_0 = 1;
                    }
                    if (flag_0 == 0) {
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index == 5) {
                            if (level_4 == 3 || (level_4 >= 4 && count_1 >= 1)) flag_0 = 1;
                        }
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 6:
            case 7:
                {
                                        if (owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                                            if (owner_character->current_action == UdongeSkillDisbeliefAspect ||
                                                owner_character->current_action == UdongeSkillDisbeliefAspect + SkillStrong)
                                                flag_0 = 1;
                    }
                    if (flag_0 == 0) {
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index == 7) {
                            if (level_4 == 3 || (level_4 >= 4 && count_1 >= 1)) flag_0 = 1;
                        }
                        velocity_y -= acceleration_y;
                        position_x = facing*velocity_x+position_x;
                        position_y = position_y+velocity_y;
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 8:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                        retire();
                        return;
                    }
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 3.0f) spawn_params[SpawnParamSpeed] = 3.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    if (sequence_time > 120 || attack_state.collision_result != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3] = {
                                RANDOM_FLOAT(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10)), 2.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                UdongeObjectShotB, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 9:
                {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                    sequence_index == 0)
                    replace_secondary_animation(991, 15.0f, 10, 1, 2);
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                    spawn_params[SpawnParamSpeed] += 0.25;
                    turn_heading_toward_related(0.0f, 0.2f, 100.0f);
                                        rotation_z = spawn_params[SpawnParamHeading];
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time%4 == 0) {
                        float packet[3] = {
                            rotation_z, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    position_x = velocity_x*facing+position_x;
                    position_y = velocity_y+position_y;
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 || sequence_time >= 180) {
                        owner_character->dispatch_character_wave_handle(4);
                        float packet[3] = {
                            0.0f, 0.0f, 10.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectDisbeliefAspect, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 5.0f;
                        spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        spawn_unparented_related_object(UdongeObjectShotC, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 10:
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 4;
                            count_1 = 1;
                        }
                    }
                    if (count_1 == 1) {
                        float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 && ++count_0 > 5) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                    if (attack_state.remaining_hits == 0 && scale_x >= 1.0f) {
                        frame_index = 1;
                        frame_timer = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1 && level_4 >= 3) {
                select_sequence(4);
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
                velocity_x *= 0.2f;
                velocity_y = 0.2f*velocity_y;
                acceleration_y = 0.05f;
                if (level_4 >= 3) {
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index == 1 && frame_timer == 0) {
                if (frame_index == 2 || frame_index == 5 || frame_index == 8 || frame_index == 11 ||
                    frame_index == 14 || frame_index == 17) {
                    angle_2 = 0.0f;
                    angle_2 = static_cast<float>(RANDOM_FLOAT(9)-4.0+angle_2);
                    float packet[3] = {
                        angle_2, 25.0f, 8.0f
                    }
                    ;
                    spawn_unparented_related_object(
                        UdongeObjectDisbeliefAspect, static_cast<float>(56 * facing + position_x),
                        static_cast<float>(position_y + 106.0), facing, 1,
                        packet, 3);
                    packet[2] = 1.0f;
                    spawn_unparented_related_object(
                        UdongeObjectShotB, static_cast<float>(56 * facing + position_x),
                        static_cast<float>(position_y + 106.0), facing, 1,
                        packet, 3);
                }
                if (level_4 == 0 && frame_timer == 0 && frame_index == 12) {
                    set_sequence_frame(18);
                    return;
                }
                if (level_4 == 1 && frame_timer == 0 && frame_index == 15) {
                    set_sequence_frame(18);
                    return;
                }
            }
            if (sequence_index == 3 && frame_timer == 0) {
                if (frame_index == 4 || frame_index == 7 || frame_index == 10 ||
                    frame_index == 13 || frame_index == 16 || frame_index == 19) {
                    angle_2 = 30.0f;
                    angle_2 = static_cast<float>(RANDOM_FLOAT(9)-4.0+angle_2);
                    float packet[3] = {
                        angle_2, 25.0f, 8.0f
                    }
                    ;
                    spawn_unparented_related_object(
                        UdongeObjectDisbeliefAspect, static_cast<float>(56 * facing + position_x),
                        static_cast<float>(position_y + 100.0), facing, 1,
                        packet, 3);
                    packet[2] = 1.0f;
                    spawn_unparented_related_object(
                        UdongeObjectShotB, static_cast<float>(56 * facing + position_x),
                        static_cast<float>(position_y + 100.0), facing, 1,
                        packet, 3);
                }
                if ((level_4 == 0 && frame_timer == 0 && frame_index == 14) ||
                    (level_4 == 1 && frame_timer == 0 && frame_index == 17)) {
                    set_sequence_frame(20);
                    return;
                }
            }
            if (sequence_index == 4 && frame_timer == 0 && frame_index == 4) {
                angle_2 = -atan2_degrees(
                    attack_state.opponent->position_y - position_y,
                    static_cast<float>((attack_state.opponent->position_x - position_x) * facing));
                if (angle_2 < -10.0) angle_2 = -10.0f;
                if (angle_2 > 10.0) angle_2 = 10.0f;
                float packet[3] = {
                    angle_2, 5.0f, 9.0f
                }
                ;
                spawn_unparented_related_object(UdongeObjectDisbeliefAspect, static_cast<float>(72 * facing + position_x),
                                                static_cast<float>(position_y + 95.0), facing, 1,
                                                packet, 3);
                packet[2] = 4.0f;
                spawn_unparented_related_object(UdongeObjectShotC, static_cast<float>(72 * facing + position_x),
                                                static_cast<float>(position_y + 95.0), facing, 1,
                                                packet, 3);
                owner_character->dispatch_character_wave_handle(3);
            }
            if (sequence_index == 5 && level_4 >= 4 && sequence_time >= 4 && count_1 == 0) {
                select_sequence(4);
                ++count_1;
                return;
            }
            if (sequence_index == 6 && frame_timer == 0 && frame_index == 4) {
                angle_2 = -atan2_degrees(
                    attack_state.opponent->position_y - position_y,
                    static_cast<float>((attack_state.opponent->position_x - position_x) * facing));
                if (angle_2 < 20.0) angle_2 = 20.0f;
                if (angle_2 > 50.0) angle_2 = 50.0f;
                float packet[3] = {
                    angle_2, 5.0f, 9.0f
                }
                ;
                spawn_unparented_related_object(UdongeObjectDisbeliefAspect, static_cast<float>(64 * facing + position_x),
                                                static_cast<float>(position_y + 105.0), facing, 1,
                                                packet, 3);
                packet[2] = 4.0f;
                spawn_unparented_related_object(UdongeObjectShotC, static_cast<float>(64 * facing + position_x),
                                                static_cast<float>(position_y + 105.0), facing, 1,
                                                packet, 3);
                owner_character->dispatch_character_wave_handle(3);
            }
            if (sequence_index == 7 && level_4 >= 4 && sequence_time >= 4 && count_1 == 0) {
                select_sequence(6);
                ++count_1;
            }
            return;
        }
    case UdongeObjectDisorderEye:
        {
            {
                if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (sequence_index <= 3) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 2)) {
                        retire();
                        return;
                    }
                    position_x = static_cast<float>(
                        owner_character->position_x +
                        lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                            (owner_character->distance_0 * static_cast<double>(facing)));
                    position_y = static_cast<float>(
                        owner_character->position_y +
                        lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                            (owner_character->distance_0 * static_cast<double>(facing)));
                    if (sequence_index == 1 && owner_character->count_0 == 1) next_sequence_block();
                    if (sequence_index == 2 && owner_character->count_0 >= 20) next_sequence_block();
                                        if (sequence_index == 3 && owner_character->distance_0 == 0.0f) {
                        retire();
                        return;
                    }
                    if (owner_character->current_action < UdongeSkillDisorderEye ||
                        owner_character->current_action >
                            UdongeSkillDisorderEye + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                }
                if (sequence_index == 5) {
                    growth_0 -= 0.1f;
                    if (growth_0 < 0.01f) growth_0 = 0.01f;
                    scale_x += growth_0;
                    scale_y = scale_x;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                { if (advance_frame_and_dispatch()) retire(); return; }
            }
        }
    case UdongeObjectMeleeA:
        {
            if (sequence_index <= 2) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                if (color_alpha > 15) color_alpha -= 15;
                else retire();
            }
            if (sequence_index == 3) {
                velocity_y -= 0.3f;
                if (color_alpha > 15) color_alpha -= 15;
                else retire();
                position_x = facing*velocity_x+position_x;
                position_y = position_y+velocity_y;
            }
            if (sequence_index == 4) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                if (color_alpha > 15) color_alpha -= 15;
                else retire();
            }
            if (sequence_index == 5 || sequence_index == 6) {
                velocity_y -= 0.5;
                                double next_y = static_cast<double>(velocity_y)+position_y;
                if (stage_surface_height_at_x(this) >= next_y) {
                    velocity_y = 0.0f;
                    velocity_x = 0.0f;
                    position_y = stage_surface_height_at_x(this);
                    select_sequence(7);
                    return;
                }
                position_x = facing*velocity_x+position_x;
                position_y = position_y+velocity_y;
            }
            if (sequence_index >= 5 && sequence_index <= 7) {
                if (color_alpha > 10) color_alpha -= 10;
                else retire();
                advance_frame_and_dispatch();
            }
            if (sequence_index >= 9 && sequence_index <= 10) {
                if (sequence_index == 10) {
                    if (color_alpha > 10) color_alpha -= 10;
                    else retire();
                }
                velocity_x = spawn_params[SpawnParamVelocityX1];
                position_x = velocity_x*facing+position_x;
                position_y = velocity_y+position_y;
                advance_frame_and_dispatch();
            }
            return;
        }
    case UdongeObjectMeleeB:
        {
            switch (sequence_index) {
            case 1:
            case 2:
                if (owner_character->current_action != FighterAttackFarA && owner_character->current_action != FighterAttackAAA) {
                    retire();
                    return;
                }
                position_relative_to_owner_offsets(0, 0);
                if (sequence_index == 2 && color_alpha >= 12) {
                    color_alpha -= 12;
                    color_green -= 12;
                    color_blue -= 12;
                }
                if (advance_frame_and_dispatch()) retire();
                return;
            case 3:
            case 4:
                if (owner_character->current_action != FighterAirAttack6A) {
                    retire();
                    return;
                }
                position_relative_to_owner_offsets(0, 0);
                if (sequence_index == 4 && color_alpha >= 12) {
                    color_alpha -= 12;
                    color_green -= 12;
                    color_blue -= 12;
                }
                if (advance_frame_and_dispatch()) retire();
                return;
            case 5:
            case 6:
                if (owner_character->current_action != FighterDashAttackA && owner_character->current_action != FighterAttackAAAA) {
                    retire();
                    return;
                }
                position_relative_to_owner_offsets(0, 0);
                if (sequence_index == 6) {
                    if (color_alpha >= 12) {
                        color_alpha -= 12;
                        color_green -= 12;
                        color_blue -= 12;
                    }
                    scale_x *= 0.98f;
                    scale_y = scale_x;
                }
                if (advance_frame_and_dispatch()) retire();
                return;
            case 7:
                if (owner_character->current_action != FighterAirAttack8A) {
                    retire();
                    return;
                }
                position_relative_to_owner_offsets(0, 0);
                if (sequence_index >= 2) {
                    if (color_alpha >= 12) {
                        color_alpha -= 12;
                        color_green -= 12;
                        color_blue -= 12;
                    }
                    scale_x *= 0.98f;
                    scale_y = scale_x;
                }
            default:
                if (advance_frame_and_dispatch()) retire();
                return;
            }
        }
    case UdongeObjectCorollaVision:
        {
            switch (sequence_index) {
            case 0:
                {
                    if (frame_index == 0) {
                        publish_bounds_descriptor(
                            static_cast<int>(scale_x * -35.0), static_cast<int>(scale_x * 75.0),
                            static_cast<int>(scale_x * 35.0), static_cast<int>(scale_x * -75.0),
                            static_cast<short>(static_cast<int>(spawn_params[SpawnParamHeading])), 0, 0);
                        scale_x += 0.03f;
                        scale_y = scale_x;
                        count_projectile_graze(0);
                        if (attack_state.collision_result != 0) {
                            if (attack_state.remaining_hits > 0) {
                                if (attack_state.collision_result ==
                                        th105::CollisionClashInterrupted ||
                                    attack_state.collision_result == th105::CollisionClashResisted)
                                    count_0 = 4;
                                if (++count_0 >= 4) {
                                    count_0 = 0;
                                    attack_state.collision_result = 0;
                                }
                            } else {
                                next_sequence_frame();
                                return;
                            }
                        }
                    }
                    if (frame_index == 1) {
                                                spawn_params[SpawnParamSpeed] -= 0.5;
                        if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_blue -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                }
                break;
            case 1:
                {
                    rotation_z += 6.0;
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    position_x = static_cast<float>(
                        parent_object->position_x +
                        lookup_orientation_cosine_quantized_abs(
                            static_cast<float>(6 * sequence_time + spawn_params[SpawnParamHeading])) *
                            static_cast<float>(2 * sequence_time) * static_cast<double>(0.3f) *
                            facing);
                    position_y =
                        static_cast<float>(parent_object->position_y +
                                           lookup_orientation_sine_quantized_abs(static_cast<float>(
                                               6 * sequence_time + spawn_params[SpawnParamHeading])) *
                                               static_cast<float>(2 * sequence_time));
                    scale_x = parent_object->scale_x;
                    scale_y = scale_x;
                    if (parent_object->frame_index == 1) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_blue -= 10;
                        } else {
                            retire();
                            return;
                        }
                    } else if (sequence_time%10 == 0) {
                        float packet[4] = {
                            spawn_params[SpawnParamHeading], 1.0f, 2.0f, scale_x
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectCorollaVision, position_x, position_y, facing, 1,
                                                        packet,
                                                        4);
                    }
                }
                break;
            case 2:
                {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    scale_x += 0.1f;
                    scale_y += 0.1f;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            {
                position_x = facing*velocity_x+position_x;
                position_y = velocity_y+position_y;
            }
            { if (advance_frame_and_dispatch()) retire(); return; }
        }
    case UdongeObjectMindStarmine:
        {
            switch (sequence_index) {
            case 0:
                {
                    rotation_z = spawn_params[SpawnParamHeading];
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RANDOM_FLOAT(14)+(spawn_params[SpawnParamHeading]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented_related_object(
                            UdongeObjectMindStarmine,
                            static_cast<float>(position_x - lookup_orientation_cosine_quantized_abs(
                                                                -spawn_params[SpawnParamHeading]) *
                                                                static_cast<float>(35 * facing)),
                            static_cast<float>(
                                position_y -
                                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 35.0),
                            facing, 1, packet, 3);
                    }
                                        spawn_params[SpawnParamSpeed] *= 0.95f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    position_x = velocity_x*facing+position_x;
                    position_y = velocity_y+position_y;
                    count_projectile_graze(0);
                    if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                        owner_character->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectMindStarmine, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 4; ++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented_related_object(
                                UdongeObjectMindStarmine, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 1;
                            flag_1 = 1;
                        }
                    }
                    if (flag_1 == 1) {
                        float variation = 0.1f*(sequence_time%2);
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(3);
                    if (sequence_time >= 120) {
                        next_sequence_frame();
                        return;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time >= 15) {
                        scale_x *= 0.95f;
                        scale_y = scale_x;
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 3:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    scale_x += 0.05f;
                    scale_x = scale_y;
                    if (color_alpha > 20) {
                        color_alpha -= 20;
                        color_blue -= 20;
                        color_green -= 20;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_z += 10.0;
                scale_x += 0.25;
                scale_y = scale_x;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x *= 0.5;
                scale_y = scale_x;
                if (sequence_time >= 2) {
                    retire();
                    return;
                }
                break;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case UdongeObjectCrownVision:
        {
            switch (sequence_index) {
            case 0:
                {
                    if (frame_index == 0) {
                        publish_bounds_descriptor(
                            static_cast<int>(scale_x * -35.0), static_cast<int>(scale_x * 75.0),
                            static_cast<int>(scale_x * 35.0), static_cast<int>(scale_x * -75.0),
                            static_cast<short>(static_cast<int>(spawn_params[SpawnParamHeading])), 0, 0);
                        scale_x += 0.2f;
                        if (scale_x >= 4.0f) scale_x = 4.0f;
                        scale_y = scale_x;
                        count_projectile_graze(0);
                        if (attack_state.collision_result != 0) {
                            if (attack_state.remaining_hits <= 0) {
                                next_sequence_frame();
                                return;
                            }
                            if (attack_state.collision_result == th105::CollisionClashInterrupted ||
                                attack_state.collision_result == th105::CollisionClashResisted)
                                count_0 = 4;
                            if (++count_0 >= 4) {
                                count_0 = 0;
                                attack_state.collision_result = 0;
                            }
                        }
                    }
                    if (frame_index == 1) {
                                                spawn_params[SpawnParamSpeed] -= 0.5;
                        if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_blue -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                }
                break;
            case 1:
                {
                    rotation_z += 12.0;
                    if (!parent_object) {
                        retire();
                        return;
                    }
                                        position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    scale_x = parent_object->scale_x;
                    scale_y = scale_x;
                    if (parent_object->frame_index == 1) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_blue -= 10;
                        } else {
                            retire();
                            return;
                        }
                    } else if (sequence_time%5 == 0) {
                        float packet[4] = {
                            spawn_params[SpawnParamHeading], 1.0f, 2.0f, scale_x
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectCrownVision, position_x, position_y, facing, 1,
                                                        packet,
                                                        4);
                    }
                }
                break;
            case 2:
                {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    scale_x += 0.02f;
                    scale_y += 0.02f;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            {
                position_x = facing*velocity_x+position_x;
                position_y = velocity_y+position_y;
            }
            { if (advance_frame_and_dispatch()) retire(); return; }
        }
    case UdongeObjectLunaticRedEyes:
        {
            if (sequence_index <= 1) {
                scale_x += 0.8f;
                scale_y = scale_x;
                if (frame_index >= 2) {
                    if (color_alpha >= 30) {
                        color_alpha -= 30;
                        color_green -= 30;
                        color_blue -= 30;
                    } else {
                        retire();
                        return;
                    }
                }
                                if (owner_character->current_action == UdongeSpellLunaticRedEyes && sequence_index <= 1) {
                    position_x = owner_character->position_x;
                    position_y = static_cast<float>(owner_character->position_y+130.0);
                }
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result == th105::CollisionClashInterrupted && count_0 < 2) {
                    ++count_0;
                    ++attack_state.remaining_hits;
                    attack_state.collision_result = 0;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case UdongeObjectDemotivation:
        {
            switch (sequence_index) {
            case 0:
                if (sequence_time%2 == 0) rotation_z = RANDOM_FLOAT(360);
                count_projectile_graze(0);
                break;
            case 1:
                rotation_z = RANDOM_FLOAT(360);
                scale_x *= 0.85f;
                scale_y = scale_x;
                if (sequence_time >= 10) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                scale_x += rate_0;
                scale_y = scale_x;
                rate_0 *= 0.85f;
                if (rate_0 <= 0.01f) rate_0 = 0.01f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_green -= 5;
                    color_blue -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                rotation_z = rate_0+rotation_z;
                rate_0 *= 0.97f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_green -= 5;
                    color_blue -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_x += 0.25;
                velocity_y *= 0.98f;
                position_x = facing*velocity_x+position_x;
                position_y = position_y+velocity_y;
                break;
            case 7:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= 0.95f;
                if (color_alpha >= 8) {
                    color_alpha -= 8;
                    color_green -= 8;
                    color_blue -= 8;
                } else {
                    retire();
                    return;
                }
                {
                    position_x = facing*velocity_x+position_x;
                    position_y = velocity_y+position_y;
                }
                break;
            case 8:
                {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    position_x = facing*velocity_x+position_x;
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                    rotation_z = angle_1+rotation_z;
                    scale_x += 0.02f;
                    scale_y = scale_x;
                    if (sequence_time >= 0) {
                        if (color_alpha > 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                float packet[3];
                for (count = 0; count < 10; ++count) {
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f)+4.0);
                    packet[2] = static_cast<float>(RANDOM_FLOAT(4)+3.0);
                    spawn_unparented_related_object(
                        UdongeObjectDemotivation,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) * facing +
                                           position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) +
                                           position_y),
                        facing, 1, packet, 3);
                }
                packet[2] = 7.0f;
                for (count = 0; count < 10; ++count) {
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(100)*static_cast<double>(0.1f)+6.0);
                    packet[2] = 7.0f;
                    spawn_unparented_related_object(UdongeObjectDemotivation, position_x, position_y, facing, 1, packet, 3);
                }
                if ((attack_state.collision_result == th105::CollisionHitConfirm ||
                     attack_state.collision_result == th105::CollisionHitBelowReactionThreshold) &&
                    attack_state.opponent->fighter_category != FighterCategoryStoryOpponent)
                    attack_state.opponent->reduce_card_gauge(500);
            }
            return;
        }
    case UdongeObjectDiscarder:
        {
            switch (sequence_index) {
            case 0:
                if (sequence_time%2 == 0) rotation_z = RANDOM_FLOAT(360);
                count_projectile_graze(0);
                break;
            case 1:
                rotation_z = RANDOM_FLOAT(360);
                scale_x *= 0.85f;
                scale_y = scale_x;
                if (sequence_time >= 10) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                scale_x += rate_0;
                scale_y = scale_x;
                rate_0 *= 0.85f;
                if (rate_0 <= 0.01f) rate_0 = 0.01f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_green -= 5;
                    color_blue -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                rotation_z = rate_0+rotation_z;
                rate_0 *= 0.97f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_green -= 5;
                    color_blue -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_x += 0.35f;
                velocity_y *= 0.98f;
                position_x = facing*velocity_x+position_x;
                position_y = position_y+velocity_y;
                break;
            case 7:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= 0.95f;
                if (color_alpha >= 8) {
                    color_alpha -= 8;
                    color_green -= 8;
                    color_blue -= 8;
                } else {
                    retire();
                    return;
                }
                {
                    position_x = facing*velocity_x+position_x;
                    position_y = velocity_y+position_y;
                }
                break;
            case 8:
                {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    position_x = facing*velocity_x+position_x;
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                    rotation_z = angle_1+rotation_z;
                    scale_x += 0.02f;
                    scale_y = scale_x;
                    if (sequence_time >= 0) {
                        if (color_alpha > 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 9:
                {
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                    sequence_index == 9)
                    replace_secondary_animation(991, 15.0f, 5, 1, 2);
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] += 2.5;
                if (spawn_params[SpawnParamSpeed] >= 40.0f)
                    spawn_params[SpawnParamSpeed] = 40.0f;
                float packet[3] = {static_cast<float>(sequence_time * 10.0), 0.0f, 10.0f};
                spawn_unparented_related_object(UdongeObjectDiscarder, static_cast<float>(20 * facing + position_x),
                                                position_y, facing, 1,
                                                packet, 3);
                count_projectile_graze(0);
                count_recoverable_clash(3);
                if (attack_state.collision_result != 0) {
                    float explosion[3] = {0.0f, 0.0f, 0.0f};
                    spawn_unparented_related_object(UdongeObjectDiscarder, position_x, position_y, facing, 1,
                                                    explosion,
                                                    3);
                    owner_character->dispatch_character_wave_handle(55);
                    {
                        retire();
                        return;
                    }
                    }
                    if (position_x < -100.0 || position_x > 1380.0f || position_y < -200.0 || position_y > 1280.0) {
                        retire();
                        return;
                    }
                    position_x = velocity_x*facing+position_x;
                    position_y = velocity_y+position_y;
                    break;
                }
            case 10:
                scale_x += 0.1f;
                scale_y = scale_x;
                rotation_z += 1.0;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 11:
                scale_x *= 0.5;
                scale_y = scale_x;
                if (sequence_time >= 3) {
                    retire();
                    return;
                }
                break;
            case 12:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= 0.95f;
                {
                    position_x = facing*velocity_x+position_x;
                    position_y = velocity_y+position_y;
                }
                scale_x += 0.01f;
                scale_y = 0.95f*scale_y;
                if (sequence_time >= 0) {
                    if (color_alpha > 5) {
                        color_alpha -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                float packet[3];
                for (count = 0; count < 15; ++count) {
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f)+4.0);
                    packet[2] = static_cast<float>(RANDOM_FLOAT(5)+4.0);
                    spawn_unparented_related_object(
                        UdongeObjectDemotivation,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) * facing +
                                           position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) +
                                           position_y),
                        facing, 1, packet, 3);
                }
                packet[2] = 7.0f;
                for (count = 0; count < 10; ++count) {
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(100)*static_cast<double>(0.1f)+6.0);
                    packet[2] = 7.0f;
                    spawn_unparented_related_object(UdongeObjectDemotivation, position_x, position_y, facing, 1, packet, 3);
                }
                if ((attack_state.collision_result == th105::CollisionHitConfirm ||
                     attack_state.collision_result == th105::CollisionHitBelowReactionThreshold) &&
                    attack_state.opponent->fighter_category != FighterCategoryStoryOpponent) {
                    attack_state.opponent->reduce_card_gauge(500);
                    attack_state.opponent->reduce_card_gauge(500);
                }
            }
            return;
        }
    case UdongeObjectGasWeaveBall:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                                        double next_y = static_cast<double>(position_y)+velocity_y;
                    if (stage_surface_height_at_x(this) >= next_y) {
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeObjectGasWeaveBall, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 3.0f;
                        spawn_unparented_related_object(UdongeObjectGasWeaveBall, 640.0f, -200.0f, facing, 1, packet, 3);
                        owner_character->dispatch_character_wave_handle(52);
                        {
                            retire();
                            return;
                        }
                    }
                    position_x = facing*velocity_x+position_x;
                    position_y = position_y+velocity_y;
                    break;
                }
            case 1:
                if (sequence_time%3 == 0) {
                    float packet[3];
                    packet[0] = static_cast<float>(-70.0-RANDOM_FLOAT(40));
                    packet[1] = static_cast<float>(RANDOM_FLOAT(5)+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(UdongeObjectGasWeaveBall, position_x, position_y, facing, 1, packet, 3);
                }
                if (sequence_time%30 == 0) owner_character->dispatch_character_wave_handle(53);
                if (attack_state.opponent->attack_state.health <= 0 || sequence_time >= 600) {
                    retire();
                    return;
                }
                break;
            case 2:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                scale_x += 0.1f;
                scale_y = scale_x;
                rotation_z = angle_0+rotation_z;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                {
                    position_x = facing*velocity_x+position_x;
                    position_y = velocity_y+position_y;
                }
                break;
            case 3:
                if (flag_0 == 0) {
                    if (color_alpha <= 250) color_alpha += 5;
                    else color_alpha = 255;
                                        if (attack_state.opponent->position_y <= 200.0) {
                        if (attack_state.opponent->attack_state.health >= 3) attack_state.opponent->attack_state.health -= 2;
                    }
                    if (attack_state.opponent->attack_state.health <= 0 || sequence_time >= 600) flag_0 = 1;
                }
                if (flag_0 == 1) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                scale_y =
                    static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(
                                           static_cast<double>(sequence_time) + sequence_time)) *
                                           0.1f +
                                       3.0);
                break;
            }
            { if (advance_frame_and_dispatch()) retire(); return; }
        }
    case UdongeObjectKokushiMusouPill:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                if (sequence_time == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectKokushiMusouPill, position_x, position_y, facing, 1, packet, 3);
                }
                if (sequence_time == 0 || sequence_time == 10 || sequence_time == 20) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented_related_object(UdongeObjectKokushiMusouPill, position_x, position_y, facing, 1, packet, 3);
                }
                if (sequence_time%5 == 0 && sequence_time >= 15) {
                    float packet[3] = {
                        0.0f, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented_related_object(
                        UdongeObjectKokushiMusouPill, static_cast<float>(RANDOM_FLOAT(200) + (owner_character->position_x - 100.0)),
                        static_cast<float>(RANDOM_FLOAT(200) + (owner_character->position_y + 50.0)), facing,
                        1, packet, 3);
                }
                scale_x *= 0.9f;
                scale_y = scale_x;
                if (color_alpha >= 30) color_alpha -= 30;
                else color_alpha = 0;
                if (sequence_time >= 50) {
                    retire();
                    return;
                }
                break;
            case 1:
                rotation_z += 5.0;
                scale_x += 0.05f;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                scale_x += 0.2f;
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                scale_x *= 0.9f;
                scale_y = scale_x;
                if (color_alpha >= 30) {
                    color_alpha -= 30;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                position_relative_to_owner_offsets(0, static_cast<int>(angle_0));
                angle_0 += 8.0;
                if (color_alpha >= 6) {
                    color_alpha -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_y += 0.05f;
                scale_x *= 0.995f;
                if (color_alpha >= 6) {
                    color_alpha -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 6:
                if (sequence_time >= 2) attack_state.remaining_hits = 0;
                scale_x *= 0.98f;
                scale_y = scale_x;
                if (color_alpha >= 6) {
                    color_blue -= 6;
                    color_red -= 6;
                    color_alpha -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
            case 8:
                scale_x += 0.2f;
                scale_y = scale_x;
                if (color_alpha >= 6) {
                    color_blue -= 6;
                    color_red -= 6;
                    color_alpha -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 10:
                {
                                        spawn_params[SpawnParamSpeed] *= 0.95f;
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= 0.99f;
                    scale_x += 0.01f;
                    scale_y = scale_x;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (color_alpha >= 6) {
                        color_blue -= 6;
                        color_red -= 6;
                        color_alpha -= 6;
                    } else {
                        retire();
                        return;
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            }
            { if (advance_frame_and_dispatch()) retire(); return; }
        }
    case UdongeStoryObjectObsessioner:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (owner_character->attack_state.health <= 0) {
                        retire();
                        return;
                    }
                    if (sequence_time == 0) {
                        float packet[3] = {
                            spawn_params[SpawnParamHeading], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeStoryObjectObsessioner, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (sequence_time%4 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RANDOM_FLOAT(14)+(spawn_params[SpawnParamHeading]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented_related_object(
                            UdongeStoryObjectObsessioner,
                            static_cast<float>(position_x - lookup_orientation_cosine_quantized_abs(
                                                                -spawn_params[SpawnParamHeading]) *
                                                                static_cast<float>(35 * facing)),
                            static_cast<float>(
                                position_y -
                                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 35.0),
                            facing, 1, packet, 3);
                    }
                                        spawn_params[SpawnParamSpeed] -= 1.0;
                    if (spawn_params[SpawnParamSpeed] <= 4.0f) spawn_params[SpawnParamSpeed] = 4.0f;
                    turn_heading_toward_related(0.0f, 1.0f, 100.0f);
                    rotation_z = spawn_params[SpawnParamHeading];
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    position_x = velocity_x*facing+position_x;
                    position_y = velocity_y+position_y;
                    count_projectile_graze(0);
                    count_recoverable_clash(4);
                    if (attack_state.health <= -600) {
                        float packet[3] = { 0.0f, 0.0f, 6.0f };
                        spawn_unparented_related_object(UdongeStoryObjectObsessioner, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        spawn_unparented_related_object(UdongeStoryObjectObsessioner, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        retire();
                        return;
                    } else {
                        if (attack_state.collision_result == 0 && sequence_time < 300) break;
                        owner_character->dispatch_character_wave_handle(6);
                        float packet[3] = { 0.0f, 0.0f, 1.0f };
                        spawn_unparented_related_object(UdongeStoryObjectObsessioner, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 3; ++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented_related_object(
                                UdongeStoryObjectObsessioner, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(UdongeStoryObjectObsessioner, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        spawn_unparented_related_object(UdongeStoryObjectObsessioner, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                        retire();
                        return;
                    }
                }
            case 1:
                if (frame_index == 0) {
                    if (scale_x < 1.0f) {
                        scale_x += 0.2f;
                        scale_y += 0.2f;
                        if (scale_x >= 1.0f) {
                            scale_x = 1.0f;
                            scale_y = 1.0f;
                            attack_state.remaining_hits = 4;
                            flag_1 = 1;
                        }
                    }
                    if (flag_1 == 1) {
                        float variation = static_cast<float>((sequence_time%2)*static_cast<double>(0.1f));
                        scale_x = static_cast<float>(variation+1.0);
                        scale_y = scale_x;
                    }
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0) {
                        if (attack_state.collision_result == th105::CollisionClashInterrupted ||
                            attack_state.collision_result == th105::CollisionClashResisted)
                            count_0 = 5;
                        if (attack_state.remaining_hits > 0 && ++count_0 > 5) {
                            count_0 = 0;
                            attack_state.collision_result = 0;
                        }
                    }
                    if (attack_state.remaining_hits == 0 && scale_x >= 1.0f) {
                        frame_index = 1;
                        frame_timer = 0;
                    }
                }
                if (frame_index == 1) {
                    scale_x -= 0.1f;
                    scale_y -= 0.1f;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time >= 15) {
                        scale_x *= 0.95f;
                        scale_y = scale_x;
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 3:
                {
                                        spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    // Both writes are present at5D68A2/5D68AE; do not silently repair the target's overwrite.
                    scale_x += 0.05f;
                    scale_x = scale_y;
                    if (color_alpha > 15) {
                        color_alpha -= 15;
                        color_blue -= 15;
                        color_green -= 15;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_z += 10.0;
                scale_x += 0.25;
                scale_y = scale_x;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x *= 0.5;
                scale_y = scale_x;
                if (sequence_time >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                rotation_z = rate_0+rotation_z;
                rate_0 *= 0.9f;
                scale_x += growth_1;
                scale_y = scale_x;
                growth_1 *= 0.95f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                rotation_z -= rate_0;
                rate_0 *= 0.95f;
                scale_x += growth_1;
                scale_y = scale_x;
                growth_1 *= 0.85f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 8:
                {
                                        spawn_params[SpawnParamSpeed] *= 0.95f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (color_alpha >= 4) {
                        color_alpha -= 4;
                    } else {
                        retire();
                        return;
                    }
                    rotation_z = rate_0+rotation_z;
                    rate_0 *= 0.9f;
                    scale_x += 0.005f;
                    scale_y = scale_x;
                    position_x = facing*velocity_x+position_x;
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                    break;
                }
            }
            { if (advance_frame_and_dispatch()) retire(); return; }
        }
    case UdongeStoryObjectBluffBarrage:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 1:
                scale_x -= 0.1f;
                scale_y -= 0.1f;
                break;
            case 2:
                {
                    scale_x -= 0.01f;
                    scale_y -= 0.01f;
                    if (scale_x < 0.5 || sequence_time > 10) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x <= 0.0 || color_alpha <= 0) {
                        retire();
                        return;
                    }
                                        spawn_params[SpawnParamSpeed] -= 1.25;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 3:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    facing = parent_object->facing;
                    position_x =
                        static_cast<float>(parent_object->facing * parent_object->velocity_x +
                                           parent_object->position_x);
                    position_y = parent_object->velocity_y+parent_object->position_y;
                    rotation_z = parent_object->rotation_z;
                    color_alpha = parent_object->color_alpha;
                    break;
                }
            case 4:
                {
                    if (owner_character->attack_state.health <= 0) {
                        retire();
                        return;
                    }
                    if (owner_character->illusion_shot_ticks > 0) {
                        attack_state.remaining_hits = 1;
                        if (color_alpha < 245) color_alpha += 10;
                        else color_alpha = 255;
                    } else {
                        attack_state.remaining_hits = 0;
                        if (color_alpha > 68) color_alpha -= 10;
                        else color_alpha = 64;
                    }
                                        spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 4.0f) spawn_params[SpawnParamSpeed] = 4.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    if (sequence_time > 420 || attack_state.collision_result != 0) {
                        for (count = 0; count < 3; ++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                UdongeStoryObjectBluffBarrage, position_x, position_y, facing, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0) {
                if (frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            }
            return;
        }
    case UdongeStoryObjectBluffBarrageA:
        {
            {
                if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (owner_character->attack_state.health <= 0 && sequence_index != 2) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index == 0) {
                    angle_0 += 5.0;
                    if (angle_0 > 90.0f) angle_0 = 90.0f;
                    scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(angle_0)*spawn_params[SpawnParamScale0]);
                    scale_y = scale_x;
                    if (angle_0 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index == 1) {
                    double y_squared = square_float_value(static_cast<float>(position_y-(attack_state.opponent->position_y+100.0)));
                    double distance_squared = square_float_value(position_x-attack_state.opponent->position_x)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x*100.0)) > distance_squared) {
                        owner_character->illusion_shot_ticks = 3;
                    }
                    if (sequence_time%15 == 0) {
                        float packet[3] = {
                            spawn_params[SpawnParamScale0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeStoryObjectBluffBarrageA, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (color_alpha >= 10) color_alpha -= 10;
                    else color_alpha = 0;
                    if (sequence_time >= spawn_params[SpawnParamDuration1]) {
                        next_sequence_block();
                        return;
                    }
                    if (g_battle_difficulty != DifficultyEasy) {
                        set_velocity_polar(angle_1, 3.0f);
                        {
                            position_x = facing*velocity_x+position_x;
                            position_y = velocity_y+position_y;
                        }
                    }
                }
                if (sequence_index == 2) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index == 3) {
                    scale_x += 0.02f;
                    scale_y = scale_x;
                    color_alpha = static_cast<unsigned char>(
                        static_cast<int>(lookup_orientation_sine_quantized_abs(
                                             static_cast<float>(6 * sequence_time)) *
                                         255.0));
                    if (6*sequence_time >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame_and_dispatch()) retire(); return; }
            }
        }
    case UdongeStoryObjectBluffBarrageB:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (frame_index == 0) {
                        if (owner_character->current_action == UdongeBluffBarragePatternB && owner_character->sequence_index <= 1) {
                            position_x = static_cast<float>(50*facing+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+110.0);
                            if (spawn_params[SpawnParamSpread1] == 0.0f) rotation_z = owner_character->cone_half_angle;
                            else rotation_z = -owner_character->cone_half_angle;
                            scale_y =
                                static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(10 * sequence_time)) *
                                                       0.5 +
                                                   static_cast<double>(0.6f));
                        } else {
                            next_sequence_frame();
                            return;
                        }
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_blue -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    if (attack_state.collision_result != 0 && ++count_0 >= 3) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                    if (sequence_time%5 == 0) {
                        float packet[3] = { RANDOM_FLOAT(360), 0.0f, 2.0f };
                        spawn_unparented_related_object(UdongeObjectEyesightCleaning, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    if (attack_state.remaining_hits <= 0 || sequence_time >= 30 ||
                        owner_character->current_action < UdongeSkillEyesightCleaning ||
                        owner_character->current_action > UdongeSkillEyesightCleaning + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                rotation_z += 20.0;
                scale_x += 0.1f;
                scale_y += 0.1f;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_blue -= 20;
                    break;
                }
                retire();
                return;
            case 3:
                {
                if ((owner_character->current_action == UdongeSkillEyesightCleaning ||
                     owner_character->current_action == UdongeSkillEyesightCleaning + SkillStrong) &&
                    owner_character->sequence_index == 2) {
                    position_x = static_cast<float>(50 * facing + owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y + 110.0);
                    break;
                }
                if ((owner_character->current_action != UdongeSkillEyesightCleaning + SkillAirborne &&
                     owner_character->current_action != UdongeSkillEyesightCleaning + SkillAirborneStrong) ||
                    owner_character->sequence_index != 2) {
                    retire();
                    return;
                }
                    position_x = static_cast<float>(50*facing+owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y+140.0);
                    break;
                }
            case 4:
                {
                    if (owner_character->current_action == UdongeBluffBarragePatternB && owner_character->sequence_index <= 1) {
                        position_x = static_cast<float>(50*facing+owner_character->position_x);
                        position_y = static_cast<float>(owner_character->position_y+110.0);
                    }
                    rotation_z =
                        static_cast<float>(lookup_orientation_sine_quantized_abs(
                                               static_cast<float>(3 * sequence_time)) *
                                           (spawn_params[SpawnParamSpread1] * owner_character->cone_half_angle));
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                        break;
                    }
                    retire();
                    return;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            return;
        }
    case UdongeStoryObjectParallelCross:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 1:
                if (flag_0 == 0) {
                    velocity_x -= 0.25;
                    if (velocity_x < 1.0f) velocity_x = 1.0f;
                    velocity_y -= 0.4f;
                    if (velocity_y < -3.0f) {
                        select_sequence(3);
                        return;
                    }
                    if (owner_character->attack_state.health <= 0) flag_0 = 1;
                } else {
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (position_x > 1220.0f && facing*static_cast<double>(velocity_x) > 0.0) velocity_x = 0.0f;
                if (position_x < 60.0 && facing*static_cast<double>(velocity_x) < 0.0) velocity_x = 0.0f;
                {
                    position_x = facing*velocity_x+position_x;
                    position_y = velocity_y+position_y;
                }
                break;
            case 3:
            case 4:
                if (owner_character->attack_state.health <= 0) flag_0 = 1;
                if (flag_0 == 1) {
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (position_x > 1220.0f && facing*static_cast<double>(velocity_x) > 0.0) velocity_x = 0.0f;
                if (position_x < 60.0 && facing*static_cast<double>(velocity_x) < 0.0) velocity_x = 0.0f;
                {
                    position_x = facing*velocity_x+position_x;
                    position_y = velocity_y+position_y;
                }
                break;
            case 11:
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 12:
            case 13:
                {
                    if (flag_0 == 0) {
                        if (owner_character->attack_state.health <= 0) flag_0 = 1;
                        if (sequence_index == 13) {
                            if (sequence_time%5 == 0) {
                                float packet[3] = {
                                    aim_1+roll_0, 15.0f, 14.0f
                                }
                                ;
                                spawn_unparented_related_object(
                                    UdongeStoryObjectParallelCross, static_cast<float>(58 * facing + position_x),
                                    static_cast<float>(position_y + 110.0), facing, 1,
                                    packet, 3);
                            }
                            aim_1 *= 0.95f;
                        }
                    } else {
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (position_x > 1220.0f && facing*static_cast<double>(velocity_x) > 0.0) velocity_x = 0.0f;
                    if (position_x < 60.0 && facing*static_cast<double>(velocity_x) < 0.0) velocity_x = 0.0f;
                    position_x = facing*velocity_x+position_x;
                    position_y = position_y+velocity_y;
                                        double next_y = static_cast<double>(position_y)+velocity_y;
                    if (stage_surface_height_at_x(this) >= next_y) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        position_y = stage_surface_height_at_x(this);
                        select_sequence(10);
                        return;
                    }
                    break;
                }
            case 14:
                if (owner_character->attack_state.health <= 0) {
                    retire();
                    return;
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                    retire();
                    return;
                }
                if (g_battle_difficulty == DifficultyLunatic) count_projectile_graze(0);
                if (attack_state.collision_result != 0) {
                    for (count = 0; count < 2; ++count) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10)), 16.0f
                        }
                        ;
                        spawn_unparented_related_object(UdongeStoryObjectParallelCross, position_x, position_y, facing, 1,
                                                        packet,
                                                        3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                {
                    position_x = facing*velocity_x+position_x;
                    position_y = velocity_y+position_y;
                }
                break;
            case 15:
                scale_x -= 0.1f;
                scale_y -= 0.1f;
                break;
            case 16:
                {
                    scale_x -= 0.01f;
                    scale_y -= 0.01f;
                    if (scale_x < 0.5 || sequence_time > 10) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x <= 0.0 || color_alpha <= 0) {
                        retire();
                        return;
                    }
                                        spawn_params[SpawnParamSpeed] -= 1.25;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f || position_y < -100.0) {
                        retire();
                        return;
                    }
                    {
                        position_x = facing*velocity_x+position_x;
                        position_y = velocity_y+position_y;
                    }
                    break;
                }
            case 17:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    facing = parent_object->facing;
                                        position_x = parent_object->facing*parent_object->velocity_x+parent_object->position_x;
                    position_y = parent_object->velocity_y+parent_object->position_y;
                    rotation_z = parent_object->rotation_z;
                    color_alpha = parent_object->color_alpha;
                    break;
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                select_sequence(12);
                if (facing == 1 && position_x > attack_state.opponent->position_x) {
                    facing = -1;
                    velocity_x = -velocity_x;
                }
                if (facing == -1 && position_x < attack_state.opponent->position_x) {
                    facing = 1;
                    velocity_x = -velocity_x;
                }
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 11 && spawn_params[SpawnParamSelector3] == 1.0f) {
                owner_character->position_x = position_x;
                owner_character->position_y = position_y;
                owner_character->set_action(FighterStoryIdle);
                owner_character->control_delay = 60;
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 13) {
                roll_0 = static_cast<float>(50.0-RANDOM_FLOAT(50));
                if (g_battle_difficulty == DifficultyHard || g_battle_difficulty == DifficultyLunatic) aim_1 = -30.0f;
                else aim_1 = 0.0f;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 16) retire();
            return;
        }
    case FighterObjectParticle:
        {
            update_ping_pong_motion_and_periodic_spawn();
            { if (advance_frame_and_dispatch()) retire(); return; }
        }
    case FighterObjectGuardBarrier:
        {
            {
                if (owner_character->current_action > FighterCrouchingGuardFirst - 1 &&
                    owner_character->current_action < FighterAirGuard) {
                    if (spawn_params[SpawnParamSelector1] == 0.0f) position_relative_to_owner_offsets(30, 80);
                    else position_relative_to_owner_offsets(70, 80);
                }
                if (owner_character->current_action > FighterHitReactionLast &&
                    owner_character->current_action < FighterCrouchingGuardFirst) {
                    if (spawn_params[SpawnParamSelector1] == 0.0f) position_relative_to_owner_offsets(20, 130);
                    else position_relative_to_owner_offsets(60, 130);
                }
                if (owner_character->current_action == FighterAirGuard) {
                    if (spawn_params[SpawnParamSelector1] == 0.0f) position_relative_to_owner_offsets(30, 150);
                    else position_relative_to_owner_offsets(70, 150);
                }
                scale_x += 0.4f;
                if (scale_x > 4.0f) scale_x = 1.0f;
                scale_y = scale_x;
                if (flag_0 == 0) {
                    if (owner_character->current_action < FighterStandingGuardFirst ||
                        owner_character->current_action > FighterAirGuard) {
                        flag_0 = 1;
                        if (spawn_params[SpawnParamSelector1] == 0.0f) owner_character->guard_barrier_spawned = 0;
                    }
                }
                if (flag_0 == 1) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                { if (advance_frame_and_dispatch()) retire(); return; }
            }
        }
    default:
        advance_frame_and_dispatch();
        return;
    }
}

namespace th105 {
}
