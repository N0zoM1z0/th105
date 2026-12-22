// JP1.06a 0x00520890; see exact-first-patchouli-object-update.
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/patchouli/PatchouliObjectUpdate.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliActions.hpp"

using namespace th105;

namespace th105 {

#define RANDOM_BELOW(n) static_cast<unsigned>(selector_random_roll(n))
#define RANDOM_FLOAT(n) static_cast<float>(RANDOM_BELOW(n))
#define MOVE() do { position_x = facing * velocity_x + position_x; position_y = velocity_y + position_y; } while (0)
#define STEP() do { if (advance_frame_and_dispatch()) { retire(); return; } } while (0)

} // namespace th105

void PatchouliObject::update_action()
{
    switch (current_action) {
    case PatchouliObjectShot4B:
        {
            if (position_x > 1380.0f) {
                retire();
                return;
            }
            if (position_x < -100.0 || position_y > 1240.0 || position_y < -240.0 ||
                attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0)
                replace_secondary_animation(991, 10.0f, 10, 1, 2);
            switch (sequence_index) {
            case 0:
                if (frame_index <= 1) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                        retire();
                        return;
                    }
                    turn_heading_toward_related(0.0f, 0.5f, 100.0f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], static_cast<float>(work_short_0*static_cast<double>(0.1f)+spawn_params[SpawnParamSpeed]));
                    scale_x = static_cast<float>((selector_random_range(0, 4)-2)*0.05+1.0);
                    scale_y = scale_x;
                    count_projectile_graze(3);
                    count_recoverable_clash(3);
                    if (attack_state.collision_result != 0 && frame_index == 1) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        set_sequence_frame(2);
                        release_secondary_animation_renderer();
                        for (int count = 0;count < 6;++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<float>(RANDOM_FLOAT(70)*static_cast<double>(0.1f))+8.0);
                            packet[2] = 1.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectShot4B, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        return;
                    }
                }
                if (frame_index == 2) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    scale_x *= 0.99f;
                    scale_y = 0.99f*scale_y;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        color_alpha = 0;
                        retire();
                        return;
                    }
                }
                work_short_0 += 2;
                MOVE();
                break;
            case 1:
                {
                    scale_x *= 0.95f;
                    scale_y = 0.95f*scale_y;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    if (color_alpha >= 20) {
                        color_alpha -= 20;
                    } else {
                        color_alpha = 0;
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 2:
                {
                    rotation_z += 12.5;
                    if (count_projectile_graze(5)) attack_state.remaining_hits = 0;
                    spawn_params[SpawnParamSpeed] -= 0.75;
                    if (spawn_params[SpawnParamSpeed] <= 2.0f) spawn_params[SpawnParamSpeed] = 2.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (attack_state.collision_result != 0 && ++work_short_0 >= 5) {
                        work_short_0 = 0;
                        attack_state.collision_result = 0;
                    }
                    if (attack_state.remaining_hits <= 0) {
                        scale_x *= 0.9f;
                        scale_y = scale_x;
                        if (color_alpha >= 20) {
                            color_alpha -= 20;
                        } else {
                            color_alpha = 0;
                            retire();
                            return;
                        }
                    } else {
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_time >= 60) attack_state.remaining_hits = 0;
                        if (sequence_time%10 == 0) {
                            float packet[3] = {
                                rotation_z, 0.2f, 3.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                PatchouliObjectShot4B, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                    }
                    MOVE();
                    break;
                }
            case 3:
                scale_x += 0.1f;
                scale_y = scale_x;
                rotation_z += 12.5;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    color_alpha = 0;
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case PatchouliObjectShotC:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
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
                    work_float_0 += static_cast<double>(0.3f);
                    turn_heading_toward_related(0.0f, 2.0f, 100.0f);
                    rotation_z = spawn_params[SpawnParamHeading];
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]+work_float_0);
                    count_projectile_graze(0);
                    count_recoverable_clash(2);
                    if (frame_timer >= 180 || attack_state.collision_result != 0) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        select_sequence(3);
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectShotC, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    break;
                }
            case 2:
                scale_x = work_float_0+scale_x;
                scale_y = scale_x;
                work_float_0 *= static_cast<double>(0.8f);
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_blue -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                scale_x -= static_cast<double>(0.02f);
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_blue -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                scale_x += static_cast<double>(0.2f);
                scale_y = scale_x;
                if (color_alpha >= 25) {
                    color_alpha -= 25;
                    color_green -= 25;
                    color_blue -= 25;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                {
                    rotation_z = spawn_params[SpawnParamHeading];
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]+work_float_0);
                    double nextY;
                    if (attack_state.collision_result != 0 ||
                        (nextY = static_cast<double>(velocity_y) + position_y,
                         stage_surface_height_at_x(this) >= nextY)) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        select_sequence(3);
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectShotC, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    break;
                }
            case 6:
                if (frame_index == 0) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                        retire();
                        return;
                    }
                    count_projectile_graze(3);
                    if (attack_state.collision_result != 0) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        set_sequence_frame(1);
                        scale_x = 2.0f;
                        scale_y = 2.0f;
                        float packet[3];
                        packet[2] = 8.0f;
                        for (int count = 0;count < 3;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            float speed = static_cast<float>(RANDOM_FLOAT(20)*static_cast<double>(0.1f));
                            packet[1] = static_cast<float>(speed+4.0);
                            spawn_unparented_related_object(
                                PatchouliObjectShotC, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        return;
                    }
                }
                if (frame_index == 1) {
                    scale_x *= 0.99f;
                    scale_y = 0.99f*scale_y;
                    if (color_alpha >= 30) {
                        color_alpha -= 30;
                    } else {
                        color_alpha = 0;
                        retire();
                        return;
                    }
                }
                break;
            case 7:
                scale_x += static_cast<double>(0.01f);
                scale_y = scale_x;
                if (color_alpha >= 30) {
                    color_alpha -= 30;
                    color_green -= 30;
                    color_red -= 30;
                } else {
                    retire();
                    return;
                }
                break;
            case 8:
                scale_x = work_float_0+scale_x;
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.3f);
                work_float_0 -= static_cast<double>(0.3f);
                if (work_float_0 < 0.05f) work_float_0 = 0.05f;
                if (sequence_time >= 30) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 9:
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                count_projectile_graze(0);
                velocity_x -= 0.25;
                if (velocity_x < 1.0f) velocity_x = 1.0f;
                velocity_y += static_cast<double>(0.2f);
                if (velocity_y > 2.0f) velocity_y = 2.0f;
                if (sequence_time >= 60 || attack_state.remaining_hits <= 0) {
                    retire();
                    return;
                }
                if (attack_state.collision_result != 0 && ++count_0 >= 5) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
                if (sequence_time%2 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+5.0);
                    packet[2] = 10.0f;
                    spawn_unparented_related_object(PatchouliObjectShotC, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                }
                break;
            case 10:
                {
                    rotation_z = work_float_0+rotation_z;
                    velocity_1 += static_cast<double>(0.1f);
                    work_float_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y += velocity_1;
                    if (sequence_time >= 10) {
                        if (color_alpha >= 8) {
                            color_alpha -= 8;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            }
            MOVE();
            STEP();
            return;
        }
    case PatchouliObjectSummerRed:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                if (sequence_time%6 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f));
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectSummerRed, static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_x - 50.0),
                        static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_y - 50.0),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                count_projectile_graze(0);
                count_recoverable_clash(10);
                double currentY;
                if (attack_state.collision_result != 0 || (currentY = position_y, stage_surface_height_at_x(this) >= currentY)) {
                    owner_character->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 1) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                count_projectile_graze(0);
                count_recoverable_clash(3);
                double currentY;
                if (attack_state.collision_result != 0 || (currentY = position_y, stage_surface_height_at_x(this) >= currentY)) {
                    owner_character->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 2) {
                scale_x -= static_cast<double>(0.01f);
                scale_y -= static_cast<double>(0.01f);
                if (sequence_time > 10) {
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                    if (color_blue > 20) {
                        color_blue -= 20;
                        color_green -= 20;
                    }
                }
            }
            if (sequence_index == 3) {
                scale_x = static_cast<float>(lookup_orientation_cosine(3*sequence_time)*static_cast<double>(0.1f)+scale_x);
                scale_y = scale_x;
                if (color_green > 10) {
                    color_blue -= 10;
                    color_green -= 10;
                }
                if (sequence_time > 10) {
                    if (color_alpha > 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 5) {
                rotation_z = angle_0+rotation_z;
                angle_0 *= static_cast<double>(0.92f);
                scale_x += static_cast<double>(0.05f);
                scale_y = scale_x;
                if (color_alpha >= 8) {
                    color_alpha -= 8;
                    color_green -= 8;
                    color_blue -= 8;
                } else {
                    retire();
                    return;
                }
                velocity_y += static_cast<double>(0.1f);
            }
            if (sequence_index == 6) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                if (owner_character->skill_levels[PatchouliLevelSummerRed] <= 3) {
                    if (sequence_time%6 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f));
                        packet[2] = 5.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectSummerRed,
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_x - 50.0),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_y - 50.0),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                } else if (sequence_time%5 == 0) {
                    float packet[3];
                    packet[0] = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(sequence_time * 6.0)) *
                                                       70.0 -
                                                   rotation_z);
                    packet[1] = 15.0f;
                    packet[2] = 7.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectSummerRed, position_x,
                        static_cast<float>(lookup_orientation_sine_quantized_abs(
                                               static_cast<float>(sequence_time * 6.0)) *
                                               50.0 +
                                           position_y),
                        static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1,
                        packet, 3);
                    packet[0] = -packet[0]-rotation_z;
                    packet[1] = 15.0f;
                    packet[2] = 7.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectSummerRed, position_x,
                        static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(-static_cast<float>(sequence_time)) * 6.0f) *
                                50.0 +
                            position_y),
                        static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1,
                        packet, 3);
                }
                count_projectile_graze(0);
                count_recoverable_clash(10);
                double currentY;
                if (attack_state.collision_result != 0 || (currentY = position_y, stage_surface_height_at_x(this) >= currentY)) {
                    owner_character->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 7) {
                scale_x += static_cast<double>(0.005f);
                scale_y = scale_x;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                if (sequence_time >= 15) {
                    attack_state.remaining_hits = 0;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) retire();
            return;
        }
    case PatchouliObjectSummerFlame:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                int lower = static_cast<int>(scale_x*-20.0);
                publish_bounds_descriptor(lower, static_cast<int>(scale_x*20.0), static_cast<int>(scale_x*20.0), lower, 0, 0, 0);
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 2)) {
                    retire();
                    return;
                }
                velocity_x -= 0.25;
                if (velocity_x < 1.0f) velocity_x = 1.0f;
                velocity_y += static_cast<double>(0.2f);
                if (velocity_y > 4.0f) velocity_y = 4.0f;
                rotation_z = angle_0+rotation_z;
                angle_0 *= static_cast<double>(0.95f);
                if (sequence_time < 45 && attack_state.remaining_hits > 0) {
                    scale_x += static_cast<double>(0.05f);
                    scale_y = scale_x;
                } else {
                    attack_state.remaining_hits = 0;
                    if (color_green >= 10) {
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        if (color_alpha < 10) {
                            retire();
                            return;
                        }
                        color_alpha -= 10;
                    }
                }
                MOVE();
            }
            STEP();
            return;
        }
    case PatchouliObjectWinterElement:
        {
            if (sequence_index == 0) {
                if (velocity_y > 0.0f) {
                    velocity_y -= 2.0;
                    if (velocity_y < 0.0f) velocity_y = 0.0f;
                }
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                    next_sequence_block();
                    attack_state.remaining_hits = 0;
                }
                if (sequence_time%15 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                    stage_surface_height_at_x(this),
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                    stage_surface_height_at_x(this),
                                                    static_cast<unsigned char>(facing), -1,
                                                    packet, 3);
                }
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 && ++count_1 > 15) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                }
                if (sequence_time > 10 * (owner_character->skill_levels[PatchouliLevelWinterElement] + 5) ||
                    ((owner_character->current_action == PatchouliSkillWinterElement ||
                      owner_character->current_action == PatchouliSkillWinterElement + SkillStrong) &&
                     owner_character->sequence_index == 0 && owner_character->frame_index == 0)) {
                    next_sequence_block();
                    attack_state.remaining_hits = 0;
                }
            }
            if (sequence_index == 1) {
                scale_x *= static_cast<double>(0.95f);
                velocity_y = -2.0f;
                if (color_alpha < 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
            }
            if (sequence_index == 2) {
                scale_x += static_cast<double>(0.05f);
                if (work_float_0 > 0.0f) work_float_0 -= static_cast<double>(0.1f);
                if (work_float_0 <= 0.0f) {
                    work_float_0 = 0.0f;
                    if (color_alpha >= 5) {
                        color_alpha -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                double scale = scale_y;
                float rounded = static_cast<float>(scale+work_float_0);
                scale_y = static_cast<float>(rounded*static_cast<double>(0.98f));
            }
            if (sequence_index == 3) {
                scale_x += static_cast<double>(0.025f);
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 4) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                    retire();
                    return;
                }
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                if (sequence_time%10 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                    stage_surface_height_at_x(this),
                                                    static_cast<unsigned char>(facing), -1,
                                                    packet, 3);
                }
                if (sequence_time > spawn_params[SpawnParamSpeed]) {
                    owner_character->dispatch_character_wave_handle(5);
                    float packet[3] = {
                        0.0f, 0.0f, 0.0f
                    }
                    ;
                    spawn_unparented_related_object(
                        PatchouliObjectWinterElement, position_x,
                        static_cast<float>(stage_surface_height_at_x(this) - 800.0),
                        static_cast<unsigned char>(facing), -1,
                        packet, 3);
                    for (int count = 0;count < 6;++count) {
                        packet[0] = static_cast<float>(-60.0-static_cast<double>(RANDOM_FLOAT(60)));
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectWinterElement, position_x, stage_surface_height_at_x(this),
                            static_cast<unsigned char>(facing), -1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 5) {
                velocity_x *= static_cast<double>(0.95f);
                velocity_y -= static_cast<double>(0.35f);
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_red -= 5;
                    color_green -= 5;
                } else {
                    retire();
                    return;
                }
            }
            MOVE();
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            return;
        }
    case PatchouliObjectCondensedBubble:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    velocity_x = velocity_0;
                    velocity_y = static_cast<float>(lookup_orientation_sine(2*sequence_time)*2.0+work_float_1);
                    velocity_0 *= static_cast<double>(0.98f);
                    work_float_1 = static_cast<float>(static_cast<double>(0.98f)*work_float_1);
                    if (frame_index == 0) {
                        scale_x += static_cast<double>(0.1f);
                        if (scale_x > 1.0f) scale_x = 1.0f;
                        scale_y = scale_x;
                    }
                    if (frame_index == 1 && ++count_4 >= 180) {
                        owner_character->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        if (owner_character->skill_levels[PatchouliLevelCondensedBubble] >= 2) {
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+index*60.0);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                                packet[2] = 5.0f;
                                spawn_unparented_related_object(
                                    PatchouliObjectCondensedBubble,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing) +
                                        position_x),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                        }
                        retire();
                        return;
                    }
                    if (attack_state.health < 0) {
                        owner_character->dispatch_character_wave_handle(13);
                        next_sequence_block();
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        return;
                    }
                    break;
                }
            case 1:
            case 4:
                scale_x += static_cast<double>(0.2f);
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                if (sequence_time >= 20) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y -= 0.25;
                velocity_x *= static_cast<double>(0.98f);
                break;
            case 3:
                {
                    velocity_x = velocity_0;
                    velocity_y = static_cast<float>(lookup_orientation_sine(2*sequence_time)*2.0+work_float_1);
                    velocity_0 *= static_cast<double>(0.98f);
                    work_float_1 = static_cast<float>(static_cast<double>(0.98f)*work_float_1);
                    if (frame_index == 0) {
                        scale_x += static_cast<double>(0.1f);
                        if (scale_x > 1.0f) scale_x = 1.0f;
                        scale_y = scale_x;
                    }
                    if (frame_index == 1 && ++count_4 >= 180) {
                        owner_character->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+index*45.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                            packet[2] = 6.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    if (attack_state.health < 0) {
                        owner_character->dispatch_character_wave_handle(13);
                        next_sequence_block();
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        return;
                    }
                    break;
                }
            case 5:
                {
                    if (frame_index == 0) {
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                            retire();
                            return;
                        }
                        if (owner_character->attack_state.health <= 0 || attack_state.collision_result != 0) {
                            next_sequence_frame();
                            return;
                        }
                    }
                    if (frame_index == 1) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        scale_x += static_cast<double>(0.2f);
                        scale_y = scale_x;
                        if (color_alpha >= 20) {
                            color_alpha -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (spawn_params[SpawnParamSpeed] < 3.0f) spawn_params[SpawnParamSpeed] = 3.0f;
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 || position_y < -200.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 6:
                {
                    if (frame_index == 0) {
                        if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                            retire();
                            return;
                        }
                        if (owner_character->attack_state.health <= 0 || attack_state.collision_result != 0) {
                            next_sequence_frame();
                            return;
                        }
                    }
                    if (frame_index == 1) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        scale_x += static_cast<double>(0.2f);
                        scale_y = scale_x;
                        if (color_alpha >= 20) {
                            color_alpha -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (spawn_params[SpawnParamSpeed] < 6.0f) spawn_params[SpawnParamSpeed] = 6.0f;
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 || position_y < -200.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            }
            position_x = static_cast<float>(velocity_x*static_cast<double>(facing)+position_x);
            position_y = velocity_y+position_y;
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                owner_character->dispatch_character_wave_handle(13);
                float packet[3];
                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                    packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectCondensedBubble,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               60.0 +
                                           position_x),
                        static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 + position_y),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                {
                    retire();
                    return;
                }
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
                owner_character->dispatch_character_wave_handle(13);
                float packet[3];
                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                    packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectCondensedBubble,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               60.0 +
                                           position_x),
                        static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 + position_y),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                retire();
            }
            return;
        }
    case PatchouliObjectSpringWind:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                scale_x += static_cast<double>(0.01f);
                scale_y += static_cast<double>(0.01f);
                if (color_alpha > 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                velocity_y *= 0.25;
            }
            if (sequence_index == 1) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                if (angle_0 < 0.5f) angle_0 = 0.5f;
                rotation_z = angle_0+rotation_z;
                scale_x += static_cast<double>(0.03f);
                scale_y = scale_x;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 2) {
                count_projectile_graze(6);
                if (attack_state.remaining_hits <= 0 || sequence_time >= 60) {
                    attack_state.remaining_hits = 0;
                    next_sequence_block();
                    spawn_params[SpawnParamSpeed] = 2.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], 2.0f);
                    return;
                }
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                if (spawn_params[SpawnParamSpeed] <= 2.0f) spawn_params[SpawnParamSpeed] = 2.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) retire();
            return;
        }
    case PatchouliObjectFlashOfSpring:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    position_relative_to_owner_offsets(100, 110);
                    rotation_z += 5.0;
                    if (sequence_time%5 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 15.0f, 2.0f
                        }
                        ;
                        spawn_parented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time%20 == 0) {
                        float packet[3] = {
                            static_cast<float>(sequence_time), 0.0f, 1.0f
                        }
                        ;
                        spawn_parented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    short action = owner_character->current_action;
                    if (action == PatchouliSkillFlashOfSpring || action == PatchouliSkillFlashOfSpring + SkillStrong) {
                        if (owner_character->sequence_index == 3) {
                            float packet[3] = {
                                0.2f, 0.0f, 4.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                            {
                                retire();
                                return;
                            }
                        }
                    } else {
                        float packet[3] = {
                            0.2f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        {
                            retire();
                            return;
                        }
                    }
                    if (owner_character->sequence_index == 2) {
                        float packet[3] = {
                            0.2f, 5.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[0] = 0.4f;
                        packet[1] = 7.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[0] = 0.6f;
                        packet[1] = 9.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[0] = 0.0f;
                        packet[1] = 100.0f;
                        packet[2] = 3.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        owner_character->dispatch_character_wave_handle(15);
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*45.0);
                            packet[1] = 15.0f;
                            packet[2] = 7.0f;
                            if (packet[0] <= 180.0f)
                                spawn_unparented_related_object(
                                    PatchouliObjectFlashOfSpring, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            else
                                spawn_unparented_related_object(
                                    PatchouliObjectFlashOfSpring, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), -1,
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
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    rotation_z -= 5.0;
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (color_alpha <= 245) color_alpha += 10;
                    if (scale_x < 0.1f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 3:
                {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 7)) {
                        retire();
                        return;
                    }
                    float packet[3] = {
                        RANDOM_FLOAT(360), 2.0f, 5.0f
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = 1.0f;
                    spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x - 50 * facing, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    if (owner_character->skill_levels[PatchouliLevelFlashOfSpring] >= 3 &&
                        (attack_state.collision_result == th105::CollisionClashInterrupted ||
                         attack_state.collision_result == th105::CollisionClashResisted)) {
                        float burst[3] = {
                            0.0f, 0.5f, 6.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            burst, 3);
                        burst[0] = 40.0f;
                        burst[1] = 15.0f;
                        if (owner_character->skill_levels[PatchouliLevelFlashOfSpring] >= 4) burst[1] = 30.0f;
                        burst[2] = 8.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            burst, 3);
                        for (float index = 0.0f;index < 3.0f;index += 1.0) {
                            burst[1] = 3.0f;
                            burst[2] = 9.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                burst, 3);
                        }
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            burst[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*45.0);
                            burst[1] = 15.0f;
                            burst[2] = 7.0f;
                            if (burst[0] <= 180.0f)
                                spawn_unparented_related_object(
                                    PatchouliObjectFlashOfSpring, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), 1,
                                    burst, 3);
                            else
                                spawn_unparented_related_object(
                                    PatchouliObjectFlashOfSpring, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), -1,
                                    burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    if (attack_state.collision_result != 0) {
                        float burst[3] = {
                            0.0f, 0.5f, 6.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            burst, 3);
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            burst[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*45.0);
                            burst[1] = 15.0f;
                            burst[2] = 7.0f;
                            if (burst[0] <= 180.0f)
                                spawn_unparented_related_object(
                                    PatchouliObjectFlashOfSpring, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), 1,
                                    burst, 3);
                            else
                                spawn_unparented_related_object(
                                    PatchouliObjectFlashOfSpring, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), -1,
                                    burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    position_x = static_cast<float>(velocity_x*static_cast<double>(facing)+position_x);
                    position_y = velocity_y+position_y;
                    break;
                }
            case 4:
                {
                    set_velocity_polar(0.0f, spawn_params[SpawnParamSpeed]);
                    scale_x = spawn_params[SpawnParamHeading]+scale_x;
                    scale_y = scale_x;
                    spawn_params[SpawnParamHeading] *= static_cast<double>(0.9f);
                    spawn_params[SpawnParamSpeed] = static_cast<float>(static_cast<double>(0.9f)*spawn_params[SpawnParamSpeed]);
                    if (color_alpha >= 5) {
                        color_alpha -= 5;
                    } else {
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 5:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.98f);
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 6:
                {
                    rotation_z += 20.0;
                    scale_x = spawn_params[SpawnParamSpeed]+scale_x;
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 7:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                scale_x += static_cast<double>(0.005f);
                scale_y = scale_x;
                if (sequence_time >= 10) {
                    if (color_alpha >= 5) {
                        color_alpha -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y = static_cast<float>(velocity_y*static_cast<double>(0.2f)+position_y);
                break;
            case 8:
                {
                    float dir = facing;
                    position_x = dir*spawn_params[SpawnParamSpeed]+position_x;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.85f);
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    if (frame_index >= 1) {
                        retire();
                        return;
                    }
                    if (sequence_time >= spawn_params[SpawnParamHeading]) {
                        next_sequence_frame();
                        return;
                    }
                    if (sequence_time%15 == 0) {
                        float packet[3] = {
                            0.0f, 3.0f, 9.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectFlashOfSpring, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(0);
                    break;
                }
            case 9:
                {
                    scale_x = static_cast<float>(4.0-spawn_params[SpawnParamSpeed]);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    rotation_z -= 27.0;
                    if (sequence_time >= 5) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case PatchouliObjectAutumnEdge:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) work_short_0 = 2;
                    short action = owner_character->current_action;
                    if ((action != PatchouliSkillAutumnEdge &&
                         action != PatchouliSkillAutumnEdge + SkillStrong) ||
                        owner_character->work_short_0 == 2)
                        work_short_0 = 2;
                    if (work_short_0 <= 1) {
                        position_x = owner_character->position_x+offset_0;
                        position_y = owner_character->position_y+work_float_1;
                    }
                    if (work_short_0 == 0) {
                        if (color_alpha <= 235) color_alpha += 20;
                        else {
                            color_alpha = 255;
                            work_short_0 = 1;
                        }
                    }
                    if (work_short_0 == 1) {
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (work_short_0 == 2) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                scale_x += static_cast<double>(0.15f);
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 2)) {
                        retire();
                        return;
                    }
                    short action = owner_character->current_action;
                    if (action == PatchouliSkillAutumnEdge || action == PatchouliSkillAutumnEdge + SkillStrong) {
                        if (owner_character->work_short_0 == 2) {
                            float packet[3] = {
                                spawn_params[SpawnParamHeading], 0.0f, 1.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                PatchouliObjectAutumnEdge, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                            next_sequence_block();
                            color_alpha = 255;
                            return;
                        }
                    } else work_short_0 = 2;
                    if (work_short_0 <= 1) {
                        position_x = owner_character->position_x+offset_0;
                        position_y = owner_character->position_y+work_float_1;
                    }
                    if (work_short_0 == 0) {
                        if (color_alpha <= 235) color_alpha += 20;
                        else color_alpha = 255;
                    }
                    if (work_short_0 == 1) {
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (work_short_0 == 2) {
                        if (color_alpha >= 20) {
                            color_alpha -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 3:
                {
                    count_projectile_graze(0);
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 2)) {
                        retire();
                        return;
                    }
                    if (attack_state.remaining_hits <= 0) {
                        scale_y *= static_cast<double>(0.9f);
                        scale_x += static_cast<double>(0.1f);
                        if (color_alpha >= 15) {
                            color_alpha -= 15;
                        } else {
                            retire();
                            return;
                        }
                        spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    } else {
                        float packet[3] = {
                            spawn_params[SpawnParamHeading], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectAutumnEdge, position_x, position_y, static_cast<unsigned char>(facing), -1,
                            packet, 3);
                    }
                    set_velocity_polar(
                        spawn_params[SpawnParamHeading],
                        static_cast<float>(
                            (lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) * 0.5 + 0.5) *
                            spawn_params[SpawnParamSpeed]));
                    if (work_short_0 == 0) {
                        if (attack_state.collision_result == th105::CollisionHitConfirm ||
                            attack_state.collision_result ==
                                th105::CollisionHitBelowReactionThreshold ||
                            attack_state.collision_result == th105::CollisionGuardContact) {
                            if (owner_character->skill_levels[PatchouliLevelAutumnEdge] >= 4) {
                                owner_character->linked_shot_redirect_ticks = 2;
                                work_short_0 = 1;
                            }
                        }
                        if (work_short_0 == 0 && owner_character->linked_shot_redirect_ticks != 0) {
                            select_sequence(5);
                            attack_state.remaining_hits = 0;
                            attack_state.collision_result = 0;
                            velocity_x = 0.0f;
                            velocity_y = 0.0f;
                            return;
                        }
                    }
                    MOVE();
                    break;
                }
            case 4:
                scale_x += static_cast<double>(0.05f);
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                if (frame_index == 0) rotation_z += 35.0;
                else {
                    set_velocity_polar(angle_2, work_float_1);
                    work_float_1 += 2.0;
                    float packet[3] = {
                        angle_2, 0.0f, 4.0f
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectAutumnEdge, position_x, position_y,
                                                    static_cast<unsigned char>(facing), -1,
                                                    packet, 3);
                }
                MOVE();
                break;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_index == 5 && frame_timer == 0 && frame_index == 1) {
                float dx = static_cast<float>((attack_state.opponent->position_x-static_cast<double>(position_x))*facing);
                angle_2 = -atan2_degrees(static_cast<float>(attack_state.opponent->position_y+100.0-position_y), dx);
                rotation_z = angle_2;
                work_float_1 = 20.0f;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            return;
        }
    case PatchouliObjectAutumnBlade:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    rotation_z += 60.0;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 5)) {
                        retire();
                        return;
                    }
                    if (sequence_time%5 == 0) {
                        float packet[3] = {
                            rotation_z, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectAutumnBlade, position_x, position_y, static_cast<unsigned char>(facing), -1,
                            packet, 3);
                    }
                    if (position_y <= 0.0f && velocity_y < 0.0f) velocity_y = -velocity_y;
                    count_projectile_graze(0);
                    if (attack_state.remaining_hits <= 0) {
                        retire();
                        return;
                    }
                    if (attack_state.collision_result != 0) attack_state.collision_result = 0;
                    MOVE();
                }
                break;
            case 1:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    rotation_z = parent_object->rotation_z;
                }
                break;
            case 2:
                {
                    rotation_z += 60.0;
                    scale_x += static_cast<double>(0.05f);
                    scale_y = scale_x;
                    if (color_red >= 25) {
                        color_red -= 25;
                        color_green -= 25;
                    } else {
                        if (color_alpha >= 25) {
                            color_alpha -= 25;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                break;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case PatchouliObjectUnlistedSkillSlot4:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                velocity_y -= static_cast<double>(0.1f);
                if (velocity_y <= 0.0f) velocity_y = 0.0f;
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                    retire();
                    return;
                }
                angle_0 += 3.0;
                if (angle_0 > 90.0f) angle_0 = 90.0f;
                rotation_z = static_cast<float>(lookup_orientation_cosine_quantized_abs(angle_0)*360.0+spawn_params[SpawnParamHeading]);
                if (sequence_time >= 60) {
                    velocity_y = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 1) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                aux_sprite->position_x = position_x;
                aux_sprite->position_y = stage_surface_height_at_x(this);
                count_projectile_graze(0);
                double currentY = position_y;
                if (stage_surface_height_at_x(this) >= currentY) {
                    velocity_y = 0.0f;
                    velocity_x = 0.0f;
                    next_sequence_block();
                    return;
                }
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                    retire();
                    return;
                }
                spawn_params[SpawnParamSpeed] += 1.0;
                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (attack_state.collision_result != 0 && attack_state.collision_result == th105::CollisionGrazed) {
                    ++attack_state.remaining_hits;
                    attack_state.collision_result = 0;
                }
            }
            if (sequence_index == 2) {
                aux_sprite->position_x = position_x;
                aux_sprite->position_y = stage_surface_height_at_x(this);
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index == 3) {
                if (!parent_object) {
                    retire();
                    return;
                }
                position_x = static_cast<float>(static_cast<double>(parent_object->facing) *
                                                    parent_object->velocity_x +
                                                parent_object->position_x);
                position_y = parent_object->velocity_y+parent_object->position_y;
                rotation_z = parent_object->rotation_z;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                retire();
                return;
            }
            MOVE();
            STEP();
            return;
        }
    case PatchouliObjectDoyouSpear:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 5)) {
                    retire();
                    return;
                }
                if (position_y >= 1300.0f) {
                    if (spawn_params[3] <= 0.0f) {
                        next_sequence_block();
                        position_y = 1300.0f;
                        rotation_z = 0.0f;
                        velocity_y = -20.0f;
                        release_auxiliary_renderer();
                        return;
                    }
                    spawn_params[3] -= 1.0;
                }
            }
            if (sequence_index == 1) {
                velocity_y -= 0.75;
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 5)) {
                    retire();
                    return;
                }
                count_projectile_graze(0);
                double nextY = static_cast<double>(velocity_y)+position_y;
                if (stage_surface_height_at_x(this)+50.0 >= nextY || attack_state.collision_result != 0) {
                    owner_character->dispatch_character_wave_handle(10);
                    for (float index = 0.0f;index < 4.0f;index += 1.0) {
                        float packet[3];
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))-(index*40.0+20.0)-5.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectDoyouSpear, position_x, static_cast<float>(position_y - 50.0),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (static_cast<unsigned>(selector_random_roll(100)) <= 5) {
                    float packet[3];
                    packet[0] = 0.0f;
                    packet[1] = static_cast<float>(3.0-RANDOM_FLOAT(60)*static_cast<double>(0.1f));
                    packet[2] = 4.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectDoyouSpear, static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_x - 50.0),
                        static_cast<float>(static_cast<double>(RANDOM_FLOAT(150)) + position_y),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
            }
            if (sequence_index == 2) {
                velocity_y -= static_cast<double>(0.85f);
                rotation_z = angle_0+rotation_z;
                velocity_x *= static_cast<double>(0.95f);
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) || attack_state.remaining_hits <= 0) {
                    for (float index = 0.0f;index < 4.0f;index += 1.0) {
                        float packet[3];
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))-(index*40.0+20.0)-5.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectDoyouSpear, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 3) {
                scale_x += static_cast<double>(0.01f);
                scale_y += static_cast<double>(0.01f);
                if (color_alpha > 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                velocity_y *= 0.25;
            }
            if (sequence_index == 4) {
                rotation_z = spawn_params[SpawnParamSpeed]+rotation_z;
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.98f);
                scale_x -= static_cast<double>(0.005f);
                scale_y -= static_cast<double>(0.005f);
                if (color_alpha > 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_y -= static_cast<double>(0.05f);
            }
            if (sequence_index == 5) {
                velocity_x = static_cast<float>(static_cast<double>(0.98f)*velocity_x);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                velocity_y -= 0.5;
                rotation_z = angle_0+rotation_z;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    retire();
                    return;
                }
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) retire();
            return;
        }
    case PatchouliObjectEmeraldCity:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (position_y >= aux_sprite->position_y-200.0) spawn_params[SpawnParamSpeed] *= 0.5;
                    if (position_y >= aux_sprite->position_y) spawn_params[SpawnParamSpeed] = 0.0f;
                    if (spawn_params[SpawnParamSpeed] <= 10.0f) attack_state.remaining_hits = 0;
                    else {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 1.0f, 2.0f
                        }
                        ;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            PatchouliObjectEmeraldCity, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) +
                                               (static_cast<double>(position_y) + 150.0)),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(0);
                    if (sequence_time >= 50) {
                        rotation_z -= work_float_0;
                        work_float_0 += static_cast<double>(0.01f);
                        velocity_y -= static_cast<double>(0.05f);
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    } else set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    MOVE();
                    break;
                }
            case 1:
                {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                    rotation_z = work_float_0+rotation_z;
                    scale_x += static_cast<double>(0.02f);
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
            case 2:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.995f);
                MOVE();
                rotation_z = work_float_0+rotation_z;
                scale_x += static_cast<double>(0.001f);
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
            case 3:
                {
                    if (position_y >= aux_sprite->position_y-150.0) spawn_params[SpawnParamSpeed] *= 0.5;
                    if (position_y >= aux_sprite->position_y) spawn_params[SpawnParamSpeed] = 0.0f;
                    if (spawn_params[SpawnParamSpeed] <= 10.0f) attack_state.remaining_hits = 0;
                    else {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 1.0f, 2.0f
                        }
                        ;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            PatchouliObjectEmeraldCity, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) +
                                               (static_cast<double>(position_y) + 150.0)),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(0);
                    if (sequence_time >= 50) {
                        rotation_z -= work_float_0;
                        work_float_0 += static_cast<double>(0.01f);
                        velocity_y -= static_cast<double>(0.05f);
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    } else set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    MOVE();
                    break;
                }
            }
            STEP();
            return;
        }
    case PatchouliObjectMelee:
        {
            {
                int collision = attack_state.collision_result;
                if (collision == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                switch (sequence_index) {
                case 0:
                    {
                        short action = owner_character->current_action;
                        if ((action != FighterAttackFarA && action != FIGHTER_USE_GUARD_REVERSAL_CARD &&
                             action != FighterDashShotC) ||
                            owner_character->sequence_index != 0 ||
                            owner_character->frame_index < 1) {
                            retire();
                            return;
                        }
                        position_x = owner_character->position_x;
                        position_y = owner_character->position_y;
                        break;
                    }
                case 1:
                    {
                    if (owner_character->current_action != FighterAttackFarA ||
                        owner_character->sequence_index != 1 || owner_character->frame_index < 1) {
                        retire();
                        return;
                    }
                        position_x = owner_character->position_x;
                        position_y = owner_character->position_y;
                        break;
                    }
                case 5:
                    {
                    if (owner_character->current_action != FighterAirAttack6A ||
                        owner_character->frame_index < 5 || owner_character->frame_index > 12) {
                        retire();
                        return;
                    }
                        owner_character->attack_state.collision_result = collision;
                        if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 && ++count_1 >= 8) {
                            count_1 = 0;
                            attack_state.collision_result = 0;
                        }
                        scale_x += static_cast<double>(0.1f);
                        if (scale_x > 1.0f) scale_x = 1.0f;
                        scale_y = scale_x;
                        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                        spawn_params[SpawnParamSpeed] -= 3.0;
                        if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                        work_float_0 = static_cast<float>(static_cast<double>(facing)*velocity_x+work_float_0);
                        offset_1 = velocity_y+offset_1;
                        position_x = owner_character->position_x+work_float_0;
                        position_y = owner_character->position_y+offset_1;
                        break;
                    }
                case 6:
                    {
                        flag_0 = 1;
                        short action = owner_character->current_action;
                        if (action == FighterDashAttackA && owner_character->frame_index >= 5 && owner_character->frame_index <= 12) {
                            facing = owner_character->facing;
                            position_x = static_cast<float>(static_cast<double>(110*facing)+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+86.0);
                        } else if (action == FighterAirAttackA && owner_character->frame_index >= 2 && owner_character->frame_index <= 8) {
                            facing = owner_character->facing;
                            position_x = static_cast<float>(static_cast<double>(63*facing)+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+53.0);
                        } else {
                            retire();
                            return;
                        }
                        break;
                    }
                case 7:
                    {
                        if (owner_character->current_action != FighterAirAttack2A) {
                            retire();
                            return;
                        }
                        if (owner_character->sequence_index == 0 &&
                            owner_character->frame_index >= 3 &&
                            owner_character->frame_index <= 5) {
                            facing = owner_character->facing;
                            position_x = static_cast<float>(static_cast<double>(40*facing)+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+47.0);
                        } else if (owner_character->sequence_index == 1 &&
                                   owner_character->frame_index >= 1 &&
                                   owner_character->frame_index <= 3) {
                            facing = owner_character->facing;
                            position_x = static_cast<float>(static_cast<double>(40*facing)+owner_character->position_x);
                            position_y = static_cast<float>(owner_character->position_y+47.0);
                        } else {
                            retire();
                            return;
                        }
                        break;
                    }
                case 8:
                    {
                    if (owner_character->current_action != FighterDashShotB ||
                        owner_character->frame_index < 4 || owner_character->frame_index > 12) {
                        retire();
                        return;
                    }
                        scale_x += static_cast<double>(0.1f);
                        if (scale_x > 1.0f) scale_x = 1.0f;
                        scale_y = scale_x;
                        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                        spawn_params[SpawnParamSpeed] -= 3.0;
                        if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                        work_float_0 = static_cast<float>(static_cast<double>(facing)*velocity_x+work_float_0);
                        offset_1 = velocity_y+offset_1;
                        position_x = owner_character->position_x+work_float_0;
                        position_y = owner_character->position_y+offset_1;
                        if (owner_character->attack_state.hit_stop > 0) return;
                        break;
                    }
                case 9:
                    {
                    if (owner_character->current_action != FighterAttackAA ||
                        owner_character->frame_index > 11 || owner_character->frame_index < 1) {
                        retire();
                        return;
                    }
                        position_relative_to_owner_offsets(122, 133);
                        if (owner_character->attack_state.hit_stop > 0) return;
                        break;
                    }
                case 10:
                    rotation_z += 10.0;
                    scale_x *= static_cast<double>(0.99f);
                    scale_y = scale_x;
                    if (sequence_time >= 10) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 11:
                    rotation_z -= 10.0;
                    scale_x += static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                    break;
                case 12:
                    {
                        if (owner_character->current_action != FighterAirAttack8A) {
                            retire();
                            return;
                        }
                        if (owner_character->sequence_index >= 2) {
                            attack_state.remaining_hits = 0;
                            spawn_params[SpawnParamHeading] = 90.0f;
                            spawn_params[SpawnParamSpeed] = 15.0f;
                            if (owner_character->frame_timer >= 1) {
                                retire();
                                return;
                            }
                        } else {
                            owner_character->attack_state.collision_result = collision;
                            if (sequence_time >= 3) {
                                if (sequence_time == 3) attack_state.remaining_hits = 1;
                                if (sequence_time%5 == 0) {
                                    float packet[3] = {
                                        0.0f, 0.0f, 13.0f
                                    }
                                    ;
                                    spawn_unparented_related_object(
                                        PatchouliObjectMelee, position_x, static_cast<float>(position_y + 90.0),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                            }
                        }
                        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                        work_float_0 = static_cast<float>(static_cast<double>(facing)*velocity_x+work_float_0);
                        offset_1 = velocity_y+offset_1;
                        spawn_params[SpawnParamSpeed] *= static_cast<double>(0.6f);
                        position_relative_to_owner_offsets(static_cast<int>(work_float_0)+34, static_cast<int>(offset_1)+122);
                        break;
                    }
                case 13:
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    if (work_float_0 < 0.5f) work_float_0 = 0.5f;
                    rotation_z = work_float_0+rotation_z;
                    scale_x += static_cast<double>(0.03f);
                    scale_y = scale_x;
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
                if (advance_frame_and_dispatch()) {
                    retire();
                    return;
                }
                if (frame_index == 0 && frame_timer == 0 && flag_0 == 0) retire();
                return;
            }
        }
    case PatchouliObjectStElmoPillarA:
        {
            switch (sequence_index) {
            case 0:
                scale_x += static_cast<double>(0.1f);
                scale_y += static_cast<double>(0.1f);
                if (scale_x > 2.0f) scale_x = 2.0f;
                if (scale_y > 2.0f) scale_y = 2.0f;
                if (owner_character->current_action != PatchouliSpellStElmoPillar) {
                    retire();
                    return;
                }
                position_relative_to_owner_offsets(-55, 230);
                if (owner_character->frame_index == 8) {
                    next_sequence_block();
                    float groundX =
                        static_cast<float>(attack_state.opponent->position_x -
                                           lookup_orientation_ratio_quantized_abs(-20) *
                                               attack_state.opponent->position_y * (-facing));
                    float dx = static_cast<float>((groundX-static_cast<double>(position_x))*facing);
                    float angle = -atan2_degrees(-position_y, dx);
                    spawn_params[SpawnParamHeading] = angle;
                    if (angle >= 60.0f) spawn_params[SpawnParamHeading] = 60.0f;
                    if (spawn_params[SpawnParamHeading] <= 10.0f) spawn_params[SpawnParamHeading] = 10.0f;
                }
                break;
            case 1:
                {
                    set_velocity_polar(spawn_params[SpawnParamHeading], 40.0f);
                    float packet[3] = {
                        0.0f, 0.0f, 6.0f
                    }
                    ;
                    double centerY = position_y+40.0;
                    double centerX = position_x+40.0;
                    spawn_unparented_related_object(
                        PatchouliObjectStElmoPillarA, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(80))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(80))),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                    double currentY = position_y;
                    if (stage_surface_height_at_x(this) >= currentY) {
                        owner_character->dispatch_character_wave_handle(51);
                        publish_battle_layout_scalar(10.0f);
                        float burst[3] = {
                            15.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectStElmoPillarA, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            burst, 3);
                        burst[0] = 0.0f;
                        burst[1] = 0.0f;
                        burst[2] = 3.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectStElmoPillarA, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            burst, 3);
                        for (int count = 0;count < 16;++count) {
                            burst[0] = RANDOM_FLOAT(360);
                            burst[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(25))+5.0);
                            burst[2] = 4.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectStElmoPillarA, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                burst, 3);
                        }
                        for (int angle = 0;angle < 360;angle += 45) {
                            burst[0] = static_cast<float>(static_cast<unsigned>(angle+selector_random_roll(40)));
                            burst[1] = 22.0f;
                            burst[2] = 5.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectStElmoPillarA, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    position_x = static_cast<float>(velocity_x*static_cast<double>(facing)+position_x);
                    position_y = velocity_y+position_y;
                    break;
                }
            case 2:
                count_projectile_graze(0);
                count_recoverable_clash(5);
                break;
            case 3:
                scale_x = work_float_0+scale_x;
                scale_y = scale_x;
                work_float_0 *= static_cast<double>(0.9f);
                if (color_alpha >= 8) {
                    color_alpha -= 8;
                    color_green -= 8;
                    color_blue -= 8;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                if (sequence_time >= delay_0) {
                    if (color_alpha >= 8) {
                        color_alpha -= 8;
                        color_green -= 8;
                        color_blue -= 8;
                    } else {
                        retire();
                        return;
                    }
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                MOVE();
                break;
            case 5:
                if (color_alpha >= 8) {
                    color_alpha -= 8;
                    color_green -= 8;
                    color_blue -= 8;
                } else {
                    retire();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                rotation_z = work_float_0+rotation_z;
                work_float_0 *= static_cast<double>(0.97f);
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y = static_cast<float>(velocity_y*static_cast<double>(0.2f)+position_y);
                break;
            case 6:
                if (color_alpha >= 8) {
                    color_alpha -= 8;
                    color_green -= 8;
                    color_blue -= 8;
                } else {
                    retire();
                    return;
                }
                scale_x += static_cast<double>(0.02f);
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.3f);
                position_y = velocity_y+position_y;
                break;
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) retire();
            return;
        }
    case PatchouliObjectNoachianDeluge:
        {
            {
                int collision = attack_state.collision_result;
                if (collision == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                    retire();
                    return;
                }
                switch (sequence_index) {
                case 1:
                    {
                        if (frame_index == 0 && collision != 0) {
                            count_projectile_graze(0);
                            if (static_cast<unsigned char>(attack_state.remaining_hits) == 0 || attack_state.collision_result != 0) {
                                velocity_x = 0.0f;
                                velocity_y = 0.0f;
                                set_sequence_frame(1);
                                scale_x = 2.0f;
                                scale_y = 2.0f;
                                float packet[3];
                                packet[2] = 3.0f;
                                for (int count = 0;count < 2;++count) {
                                    packet[0] = RANDOM_FLOAT(360);
                                    float speed = static_cast<float>(RANDOM_FLOAT(20)*static_cast<double>(0.1f));
                                    packet[1] = static_cast<float>(speed+4.0);
                                    spawn_unparented_related_object(
                                        PatchouliObjectNoachianDeluge, position_x, position_y,
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                return;
                            }
                        }
                        if (frame_index == 1) {
                            scale_x *= 0.99f;
                            scale_y = 0.99f*scale_y;
                            if (color_alpha >= 30) {
                                color_alpha -= 30;
                            } else {
                                color_alpha = 0;
                                retire();
                                return;
                            }
                        }
                    }
                    break;
                case 2:
                    {
                        scale_x += static_cast<double>(0.01f);
                        scale_y = scale_x;
                        if (color_alpha >= 30) {
                            color_alpha -= 30;
                            color_green -= 30;
                            color_red -= 30;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 3:
                    {
                        scale_x = work_float_0+scale_x;
                        scale_y = scale_x;
                        velocity_y -= static_cast<double>(0.3f);
                        work_float_0 -= static_cast<double>(0.3f);
                        if (work_float_0 < 0.05f) work_float_0 = 0.05f;
                        if (sequence_time >= 10) {
                            if (color_alpha >= 15) {
                                color_alpha -= 15;
                            } else {
                                retire();
                                return;
                            }
                        }
                    }
                    break;
                }
                MOVE();
                STEP();
                return;
            }
        }
    case PatchouliObjectElementalHarvester:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                rotation_z -= 15.0;
                if (flag_0 == 0) {
                    scale_x += static_cast<double>(0.1f);
                    if (scale_x >= 1.0f) scale_x = 1.0f;
                    scale_y = scale_x;
                    if (owner_character->current_action == PatchouliSpellElementalHarvester && owner_character->sequence_index == 1) {
                        position_x = owner_character->position_x;
                        position_y = static_cast<float>(owner_character->position_y+100.0);
                    } else flag_0 = 1;
                }
                if (flag_0 == 1) {
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                rotation_z += 15.0;
                if (flag_0 == 0) {
                    scale_x += static_cast<double>(0.1f);
                    if (scale_x >= 1.0f) scale_x = 1.0f;
                    scale_y = scale_x;
                    if (owner_character->current_action == PatchouliSpellElementalHarvester && owner_character->sequence_index == 1) {
                        position_x = static_cast<float>(
                            lookup_orientation_cosine_quantized_abs(
                                static_cast<float>(sequence_time * 6.0 - spawn_params[SpawnParamHeading])) *
                                150.0 * static_cast<double>(facing) +
                            owner_character->position_x);
                        position_y = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(sequence_time * 6.0 - spawn_params[SpawnParamHeading])) *
                                150.0 +
                            (owner_character->position_y + 100.0));
                    } else flag_0 = 1;
                }
                if (flag_0 == 1) {
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                rotation_z -= 20.0;
                if (flag_0 == 0) {
                    scale_x += static_cast<double>(0.1f);
                    if (scale_x >= 1.0f) scale_x = 1.0f;
                    scale_y = scale_x;
                    if (owner_character->current_action == PatchouliSpellElementalHarvester && owner_character->sequence_index == 1) {
                        position_x = static_cast<float>(
                            lookup_orientation_cosine_quantized_abs(
                                static_cast<float>(-spawn_params[SpawnParamHeading] - sequence_time * 9.0)) *
                                spawn_params[1] * static_cast<double>(facing) +
                            owner_character->position_x);
                        position_y = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(-spawn_params[SpawnParamHeading] - sequence_time * 9.0)) *
                                spawn_params[1] +
                            (owner_character->position_y + 100.0));
                    } else flag_0 = 1;
                }
                if (flag_0 == 1) {
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                rotation_z -= spin_0;
                spin_0 *= static_cast<double>(0.98f);
                scale_x += static_cast<double>(0.005f);
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectRoyalFlare:
        {
            switch (sequence_index) {
            case 0:
                {
                    position_x = static_cast<float>(static_cast<double>(20*owner_character->facing)+owner_character->position_x);
                    if (sequence_time%5 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 12.0f, 5.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectRoyalFlare, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time%3 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(200))+60.0);
                        packet[2] = 6.0f;
                        spawn_parented_related_object(
                            PatchouliObjectRoyalFlare,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                   packet[1] * static_cast<double>(facing) +
                                               position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                   packet[1] +
                                               position_y),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    position_y += 0.5;
                    if (owner_character->current_action != PatchouliSpellRoyalFlare) {
                        retire();
                        return;
                    }
                    if (owner_character->sequence_index == 1) {
                        owner_character->dispatch_character_wave_handle(54);
                        next_sequence_block();
                        attack_state.remaining_hits = 99;
                        attack_state.collision_result = 0;
                        float packet[3];
                        for (float index = 0.0f;index < 3.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+index*120.0);
                            packet[1] = 0.0f;
                            packet[2] = 4.0f;
                            spawn_parented_related_object(
                                PatchouliObjectRoyalFlare, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(45))+index*90.0+160.0);
                            packet[1] = 1.0f;
                            packet[2] = 4.0f;
                            spawn_parented_related_object(
                                PatchouliObjectRoyalFlare, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                    }
                    break;
                }
            case 1:
                if (flag_0 == 0) {
                    scale_x = static_cast<float>((1.0-work_float_0)*25.0+1.0);
                    scale_y = scale_x;
                    work_float_0 *= static_cast<double>(0.95f);
                    int lower = static_cast<int>(scale_x*-70.0);
                    publish_bounds_descriptor(lower, static_cast<int>(scale_x*70.0), static_cast<int>(scale_x*70.0), lower, 0, 0, 0);
                    count_projectile_graze(0);
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+20.0);
                        packet[2] = 2.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectRoyalFlare, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                        packet[2] = 7.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectRoyalFlare, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time%15 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectRoyalFlare, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (attack_state.collision_result != 0 && ++count_1 >= 3) {
                        count_1 = 0;
                        attack_state.collision_result = 0;
                    }
                    if (color_alpha >= 196) {
                        color_alpha -= 8;
                        color_green -= 8;
                        color_blue -= 8;
                    } else {
                        color_alpha = 196;
                        color_green = 196;
                        color_blue = 196;
                    }
                    if (owner_character->current_action == PatchouliSpellRoyalFlare &&
                        owner_character->sequence_index == 1)
                        position_x =
                            static_cast<float>(static_cast<double>(20 * owner_character->facing) +
                                               owner_character->position_x);
                    else flag_0 = 1;
                }
                if (flag_0 == 1) {
                    attack_state.remaining_hits = 0;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_blue -= 10;
                        color_green -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                scale_x += static_cast<double>(0.1f);
                scale_y *= static_cast<double>(0.99f);
                if (sequence_time >= 15) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 3:
                scale_x += 1.0;
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                rotation_z = angle_2+rotation_z;
                if (flag_0 == 0) {
                    scale_y = static_cast<float>((1.0-work_float_1)*work_float_0);
                    work_float_1 *= static_cast<double>(0.9f);
                    if (!parent_object) flag_0 = 1;
                    else {
                        position_x = parent_object->position_x;
                        position_y = parent_object->position_y;
                        if (parent_object->work_short_0 == 1) flag_0 = 1;
                    }
                }
                if (flag_0 == 1) {
                    angle_2 *= static_cast<double>(0.98f);
                    scale_y *= static_cast<double>(0.85f);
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
            case 5:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time >= 15) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 6:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    position_x = static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                            spawn_params[SpawnParamSpeed] * static_cast<double>(facing) +
                        parent_object->position_x);
                    position_y = static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] +
                        parent_object->position_y);
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    if (flag_0 == 0) {
                        if (color_alpha <= 235) {
                            color_alpha += 20;
                            color_green += 20;
                            color_blue += 20;
                        } else {
                            color_alpha = 255;
                            color_green = 255;
                            color_blue = 255;
                        }
                        if (sequence_time >= 30) flag_0 = 1;
                    }
                    if (flag_0 == 1) {
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                            color_green -= 5;
                            color_blue -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 7:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                if (sequence_time >= 15) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectSilentSelene:
        {
            switch (sequence_index) {
            case 0:
                rotation_z -= 1.0;
                if (count_0 == 0) {
                    if (owner_character->current_action != PatchouliSpellSilentSelene || owner_character->sequence_index >= 3) {
                        count_0 = 2;
                        return;
                    }
                    scale_x = static_cast<float>((1.0-angle_0)*2.0);
                    scale_y = scale_x;
                    angle_0 *= static_cast<double>(0.97f);
                    if (angle_0 <= 0.01f) angle_0 = 0.0f;
                    position_relative_to_owner_offsets(0, 0);
                    short phase = owner_character->sequence_index;
                    if (phase == 1 || phase == 2) {
                        if (sequence_time%10 == 0) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(250))+50.0);
                            packet[2] = 4.0f;
                            if (count_1%2 == 0) {
                                if (packet[0] <= 180.0f)
                                    spawn_parented_related_object(
                                        PatchouliObjectSilentSelene, position_x, position_y, 1, 1,
                                        packet, 3);
                                else
                                    spawn_parented_related_object(
                                        PatchouliObjectSilentSelene, position_x, position_y, 1, -1,
                                        packet, 3);
                            } else {
                                if (packet[0] <= 180.0f)
                                    spawn_parented_related_object(
                                        PatchouliObjectSilentSelene, position_x, position_y, -1, 1,
                                        packet, 3);
                                else
                                    spawn_parented_related_object(
                                        PatchouliObjectSilentSelene, position_x, position_y, -1, -1,
                                        packet, 3);
                            }
                            owner_character->dispatch_character_wave_handle(56);
                            ++count_1;
                        }
                        if (sequence_time%20 == 0) {
                            float packet[3] = {
                                RANDOM_FLOAT(360), 0.0f, 3.0f
                            }
                            ;
                            if (count_2 % 2 == 0)
                                spawn_parented_related_object(
                                    PatchouliObjectSilentSelene, position_x, position_y, static_cast<unsigned char>(facing),
                                    1, packet, 3);
                            else
                                spawn_parented_related_object(
                                    PatchouliObjectSilentSelene, position_x, position_y,
                                    static_cast<unsigned char>(-static_cast<unsigned char>(facing)),
                                    1, packet, 3);
                            ++count_2;
                        }
                    }
                }
                if (count_0 == 2) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_red -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    rotation_z = parent_object->rotation_z;
                    if (parent_object->work_short_0 == 0) {
                        scale_x = parent_object->scale_x;
                        scale_y = scale_x;
                        position_relative_to_owner_offsets(0, 0);
                        color_alpha = static_cast<unsigned char>(
                            static_cast<int>(127.0 - lookup_orientation_cosine_quantized_abs(
                                                         static_cast<float>(4 * sequence_time)) *
                                                         127.0));
                    }
                    if (parent_object->work_short_0 == 2) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_red -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 2:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    rotation_z = -parent_object->rotation_z;
                    if (parent_object->work_short_0 == 0) {
                        scale_x = parent_object->scale_x;
                        scale_y = scale_x;
                        position_relative_to_owner_offsets(0, 0);
                    }
                    if (parent_object->work_short_0 == 2) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_red -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 3:
                if (parent_object) {
                    scale_x = parent_object->scale_x;
                    scale_y = scale_x;
                    rotation_z = angle_0+rotation_z;
                    if (count_0 == 0) {
                        if (color_alpha <= 235) {
                            color_alpha += 20;
                            color_green += 20;
                            color_red += 20;
                        } else {
                            color_alpha = 255;
                            color_green = 255;
                            color_red = 255;
                            sequence_time = 0;
                            count_0 = 1;
                            return;
                        }
                    }
                    if (count_0 == 1 && sequence_time >= 40) count_0 = 2;
                    if (count_0 == 2) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_red -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                } else {
                    rotation_z = angle_0+rotation_z;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_red -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 4:
                if (parent_object) {
                    scale_y += 2.0;
                    if (scale_y >= 40.0f) scale_y = 40.0f;
                    scale_x += static_cast<double>(0.05f);
                    if (scale_x >= 0.75f) scale_x = 0.75f;
                    publish_bounds_descriptor(static_cast<int>(scale_x * -30.0),
                                              static_cast<int>(scale_y * -32.0),
                                              static_cast<int>(scale_x * 30.0), 0, 0, 0, 0);
                    spawn_params[SpawnParamHeading] += 3.0;
                    position_x = static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                            spawn_params[SpawnParamSpeed] * static_cast<double>(facing) +
                        parent_object->position_x);
                    double orbitY = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]);
                    position_y = static_cast<float>(orbitY*spawn_params[SpawnParamSpeed]*static_cast<double>(0.2f)+parent_object->position_y);
                    draw_layer = (static_cast<int>(spawn_params[SpawnParamHeading])%360 <= 180) ? 1 : -1;
                    count_projectile_graze(0);
                    count_recoverable_clash(0);
                    if (attack_state.collision_result != 0 && ++count_0 >= 6) {
                        count_0 = 0;
                        attack_state.remaining_hits = 1;
                        attack_state.collision_result = 0;
                    }
                    if (sequence_time >= 60) {
                        attack_state.remaining_hits = 0;
                        scale_x *= static_cast<double>(0.9f);
                        if (color_alpha >= 6) {
                            color_alpha -= 6;
                            color_green -= 6;
                            color_red -= 6;
                        } else {
                            retire();
                            return;
                        }
                    }
                } else {
                    attack_state.remaining_hits = 0;
                    scale_x *= static_cast<double>(0.8f);
                    if (scale_x < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (parent_object) {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    scale_x = parent_object->scale_x;
                    scale_y = scale_x;
                    draw_layer = parent_object->draw_layer;
                } else {
                    attack_state.remaining_hits = 0;
                    scale_x *= static_cast<double>(0.8f);
                    scale_y = scale_x;
                    if (scale_x < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                if (parent_object) {
                    if (sequence_time%2 == 0 && position_y <= 960.0f) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        float speed = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+2.0);
                        packet[2] = 7.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectSilentSelene, position_x, position_y, static_cast<unsigned char>(facing),
                            draw_layer, packet, 3);
                    }
                    position_x = parent_object->position_x;
                    position_y = static_cast<float>(parent_object->scale_y*32.0+parent_object->position_y);
                    scale_x = parent_object->scale_x;
                    scale_y = scale_x;
                    draw_layer = parent_object->draw_layer;
                } else {
                    attack_state.remaining_hits = 0;
                    scale_x *= static_cast<double>(0.8f);
                    scale_y = scale_x;
                    if (scale_x < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 7:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                MOVE();
                if (sequence_time >= 20) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_red -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 8:
                {
                    position_relative_to_owner_offsets(0, 0);
                    scale_x = spawn_params[SpawnParamSpeed]+scale_x;
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.96f);
                    if (spawn_params[SpawnParamSpeed] <= 0.05f) spawn_params[SpawnParamSpeed] = 0.05f;
                    rotation_z += 2.0;
                    if (sequence_time%8 == 0) {
                        float packet[4] = {
                            rotation_z, static_cast<float>(color_alpha), 9.0f, scale_x
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliObjectSilentSelene, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 4);
                    }
                    if (sequence_time >= 20) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_green -= 10;
                            color_red -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 9:
                rotation_z -= 2.0;
                if (color_alpha >= 7) {
                    color_alpha -= 7;
                    color_green -= 7;
                    color_red -= 7;
                } else {
                    retire();
                    return;
                }
                position_y += 12.0;
                break;
            }
            STEP();
            return;
        }
    case Patchouli::ELEMENT_ORB:
        {
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                {
                    spawn_params[SpawnParamHeading] += 2.0;
                    if (work_short_0 == Patchouli::ORB_APPEARING) {
                        if (owner_character->element_orb_ticks <= 0) {
                            work_short_0 = Patchouli::ORB_EXPIRING;
                            return;
                        }
                        if (color_alpha < 245) color_alpha += 10;
                        else {
                            color_alpha = 255;
                            work_short_0 = Patchouli::ORB_ARMED;
                        }
                        if (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) >= 0.0) draw_layer = -1;
                        else draw_layer = 1;
                        spawn_params[SpawnParamSpeed] = static_cast<float>(150.0-work_float_2*150.0);
                        work_float_2 *= static_cast<double>(0.98f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
                        position_x = static_cast<float>(orbitX*spawn_params[SpawnParamSpeed]*static_cast<double>(facing)+owner_character->position_x);
                        position_y = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                spawn_params[SpawnParamSpeed] * static_cast<double>(0.2f) +
                            (owner_character->position_y + 100.0));
                    }
                    if (work_short_0 == Patchouli::ORB_ARMED) {
                        if (owner_character->element_orb_ticks <= 0) {
                            work_short_0 = Patchouli::ORB_EXPIRING;
                            return;
                        }
                        if (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) >= 0.0) draw_layer = -1;
                        else draw_layer = 1;
                        spawn_params[SpawnParamSpeed] = static_cast<float>(150.0-work_float_2*150.0);
                        work_float_2 *= static_cast<double>(0.95f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
                        position_x = static_cast<float>(orbitX*spawn_params[SpawnParamSpeed]*static_cast<double>(facing)+owner_character->position_x);
                        position_y = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                spawn_params[SpawnParamSpeed] * static_cast<double>(0.2f) +
                            (owner_character->position_y + 100.0));
                        if ((sequence_index == 0 &&
                             owner_character->current_action >= FighterSkillActionFirst &&
                             owner_character->current_action <= FighterSkillSlot2First - 1) ||
                            (sequence_index == 1 &&
                             owner_character->current_action >= PatchouliSkillWinterElement &&
                             owner_character->current_action <= FighterSkillSlot3First - 1) ||
                            (sequence_index == 2 &&
                             owner_character->current_action >= PatchouliSkillSpringWind &&
                             owner_character->current_action <= FighterSkillSlot4First - 1) ||
                            (sequence_index == 3 &&
                             owner_character->current_action >= PatchouliSkillAutumnEdge &&
                             owner_character->current_action <= FighterSkillSlot5First - 1) ||
                            (sequence_index == 4 &&
                             owner_character->current_action >= PatchouliSkillDoyouSpear &&
                             owner_character->current_action <= FighterSkillActionLast)) {
                            float packet[3];
                            for (int count = 0;count < 8;++count) {
                                packet[0] = RANDOM_FLOAT(360);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                                packet[2] = static_cast<float>(sequence_index+5.0);
                                spawn_unparented_related_object(
                                    Patchouli::ELEMENT_ORB, position_x, position_y,
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            packet[0] = 0.0f;
                            packet[1] = 0.25f;
                            packet[2] = static_cast<float>(sequence_index+10.0);
                            for (float index = 0.0f;index < 8.0f;index += 1.0) {
                                packet[0] = static_cast<float>(index*45.0);
                                packet[1] = 35.0f;
                                packet[2] = static_cast<float>(sequence_index+15.0);
                                spawn_unparented_related_object(
                                    Patchouli::ELEMENT_ORB, position_x, position_y,
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            spawn_unparented_related_object(
                                Patchouli::ELEMENT_ORB, position_x, position_y,
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                            owner_character->dispatch_character_wave_handle(60);
                            color_alpha = 0;
                            count_1 = 0;
                            work_short_0 = Patchouli::ORB_RECHARGING;
                        }
                    }
                    if (work_short_0 == Patchouli::ORB_RECHARGING) {
                        if (owner_character->element_orb_ticks <= 0) {
                            work_short_0 = Patchouli::ORB_EXPIRING;
                            return;
                        }
                        if (++count_1 >= 210) {
                            count_1 = 0;
                            float packet[3];
                            for (int count = 0;count < 8;++count) {
                                packet[0] = RANDOM_FLOAT(360);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                                packet[2] = static_cast<float>(sequence_index+5.0);
                                spawn_unparented_related_object(
                                    Patchouli::ELEMENT_ORB, position_x, position_y,
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            packet[0] = 0.0f;
                            packet[1] = 0.25f;
                            packet[2] = static_cast<float>(sequence_index+10.0);
                            spawn_unparented_related_object(
                                Patchouli::ELEMENT_ORB, position_x, position_y,
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                            color_alpha = 255;
                            work_short_0 = Patchouli::ORB_ARMED;
                        }
                        if (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) >= 0.0) draw_layer = -1;
                        else draw_layer = 1;
                        spawn_params[SpawnParamSpeed] = static_cast<float>(100.0-work_float_2*100.0);
                        work_float_2 *= static_cast<double>(0.95f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
                        position_x = static_cast<float>(orbitX*spawn_params[SpawnParamSpeed]*static_cast<double>(facing)+owner_character->position_x);
                        position_y = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                spawn_params[SpawnParamSpeed] * static_cast<double>(0.2f) +
                            (owner_character->position_y + 100.0));
                    }
                    if (work_short_0 == Patchouli::ORB_EXPIRING) {
                        float packet[3];
                        for (int count = 0;count < 8;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                            packet[2] = static_cast<float>(sequence_index+5.0);
                            spawn_unparented_related_object(
                                Patchouli::ELEMENT_ORB, position_x, position_y,
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        packet[0] = 0.0f;
                        packet[1] = 0.5f;
                        packet[2] = static_cast<float>(sequence_index+10.0);
                        spawn_unparented_related_object(
                            Patchouli::ELEMENT_ORB, position_x, position_y,
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        retire();
                        return;
                    }
                    break;
                }
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                if (sequence_time >= 5) {
                    scale_x *= static_cast<double>(0.99f);
                    scale_y = scale_x;
                    if (color_alpha >= 7) {
                        color_alpha -= 7;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
                {
                    scale_x = spawn_params[SpawnParamSpeed]+scale_x;
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    if (spawn_params[SpawnParamSpeed] < 0.05f) spawn_params[SpawnParamSpeed] = 0.05f;
                    if (color_alpha >= 20) {
                        color_alpha -= 20;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
                if (owner_character->attack_state.health <= 0) work_short_0 = Patchouli::ORB_RECHARGING;
                if (work_short_0 == Patchouli::ORB_APPEARING) {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.8f);
                    turn_heading_toward_related(0.0f, 0.25f, 100.0f);
                    if (spawn_params[SpawnParamSpeed] <= 0.1f) {
                        spawn_params[SpawnParamSpeed] = 0.0f;
                        work_short_0 = Patchouli::ORB_ARMED;
                        turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                        if (sequence_index == 15) replace_secondary_animation(994, 10.0f, 15, 1, 2);
                        if (sequence_index == 16) replace_secondary_animation(991, 10.0f, 15, 1, 2);
                        if (sequence_index == 17) replace_secondary_animation(993, 10.0f, 15, 1, 2);
                        if (sequence_index == 18) replace_secondary_animation(992, 10.0f, 15, 1, 2);
                        if (sequence_index == 19) replace_secondary_animation(995, 10.0f, 15, 1, 2);
                    }
                }
                if (work_short_0 == Patchouli::ORB_ARMED) {
                    spawn_params[SpawnParamSpeed] += 0.75;
                    if (spawn_params[SpawnParamSpeed] >= 30.0f) spawn_params[SpawnParamSpeed] = 30.0f;
                    turn_heading_toward_related(0.0f, 0.5f, 100.0f);
                    if (attack_state.remaining_hits <= 0) work_short_0 = Patchouli::ORB_RECHARGING;
                    if (position_x > 1480.0f || position_x < -200.0 || position_y > 1000.0 || position_y < -300.0) {
                        retire();
                        return;
                    }
                }
                if (work_short_0 == Patchouli::ORB_RECHARGING) {
                    float packet[3];
                    for (int count = 0;count < 4;++count) {
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                        packet[2] = static_cast<float>(sequence_index+-10.0);
                        spawn_unparented_related_object(
                            Patchouli::ELEMENT_ORB, position_x, position_y,
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    packet[0] = 0.0f;
                    packet[1] = 0.25f;
                    packet[2] = static_cast<float>(sequence_index-5.0);
                    spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    retire();
                    return;
                } else {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    MOVE();
                }
                break;
            }
            return;
        }
    case PatchouliObjectJellyfishPrincess:
        {
            switch (sequence_index) {
            case 0:
                {
                    owner_character->melee_invulnerable_time = 3;
                    owner_character->bullet_invulnerable_time = 3;
                    position_x = owner_character->position_x;
                    position_y = static_cast<float>(owner_character->position_y+100.0);
                    if (owner_character->attack_state.health <= 0 ||
                        attack_state.opponent->attack_state.health <= 0 || sequence_time >= 600) {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincess,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        select_sequence(2);
                        return;
                    }
                    short action = owner_character->current_action;
                    if (action < PatchouliSpellStElmoPillar || attack_state.opponent->current_action > FighterSpellActionLast ||
                        (action == PatchouliSpellJellyfishPrincess && owner_character->sequence_index >= 1)) {
                        if (frame_index == 0) {
                            scale_x += static_cast<double>(0.1f);
                            if (scale_x > 1.0f) scale_x = 1.0f;
                            scale_y = scale_x;
                        }
                        if (frame_index == 1) {
                            scale_x =
                                static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(sequence_time * 12.0)) *
                                                       work_float_0 +
                                                   1.0);
                            scale_y = static_cast<float>(
                                lookup_orientation_sine_quantized_abs(
                                    static_cast<float>(sequence_time * 12.0 + 90.0)) *
                                    work_float_0 +
                                1.0);
                            scale_x =
                                static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(sequence_time * 3.0)) *
                                                       static_cast<double>(0.1f) +
                                                   scale_x);
                            scale_y = static_cast<float>(
                                lookup_orientation_sine_quantized_abs(
                                    static_cast<float>(sequence_time * 3.0 + 90.0)) *
                                    static_cast<double>(0.1f) +
                                scale_y);
                            if (work_float_0 > 0.0f) {
                                work_float_0 -= static_cast<double>(0.025f);
                                if (work_float_0 < 0.0f) work_float_0 = 0.0f;
                            }
                            if (work_short_1 != attack_state.health) {
                                work_short_1 = attack_state.health;
                                work_float_0 = 0.3f;
                            }
                            if (static_cast<double>(attack_state.health) < -3000.0) {
                                owner_character->dispatch_character_wave_handle(13);
                                next_sequence_block();
                                float packet[3];
                                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                                    packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        PatchouliObjectJellyfishPrincess,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                60.0 * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                60.0 +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                return;
                            }
                        }
                    } else {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincess,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        select_sequence(2);
                        return;
                    }
                    break;
                }
            case 1:
                scale_x += static_cast<double>(0.2f);
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    owner_character->story_target_respawn_ticks = 360;
                    retire();
                    return;
                }
                break;
            case 2:
            case 4:
                if (sequence_time >= 20) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y -= 0.25;
                velocity_x *= static_cast<double>(0.98f);
                break;
            case 3:
                if (flag_0 == 0) {
                    count_projectile_graze(0);
                    count_recoverable_clash(3);
                    if (scale_x < 1.0f) {
                        scale_x += 0.5;
                        if (scale_x > 1.0f) {
                            scale_x = 1.0f;
                            attack_state.remaining_hits = 1;
                        }
                        scale_y = scale_x;
                    }
                    if (owner_character->attack_state.health <= 0 || attack_state.collision_result != 0) {
                        flag_0 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                    }
                    if (position_x < 0.0f || position_x > 1280.0 || position_y < 0.0f || position_y > 900.0) {
                        flag_0 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+5.0);
                                packet[2] = 5.0f;
                                spawn_unparented_related_object(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing) +
                                        position_x),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            break;
                        case DifficultyHard:
                            for (float index = 0.0f;index < 2.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+4.0);
                                packet[2] = 5.0f;
                                spawn_unparented_related_object(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing) +
                                        position_x),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            break;
                        }
                    }
                }
                if (flag_0 == 1) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    scale_x += static_cast<double>(0.2f);
                    scale_y = scale_x;
                    if (color_alpha >= 20) {
                        color_alpha -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (flag_0 == 0 &&
                    (owner_character->attack_state.health <= 0 ||
                     attack_state.collision_result != 0 || sequence_time >= 120)) {
                    flag_0 = 1;
                    float packet[3];
                    for (float index = 0.0f;index < 3.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                        packet[2] = 4.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectJellyfishPrincessChild,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                   60.0 * static_cast<double>(facing) +
                                               position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                   60.0 +
                                               position_y),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                }
                if (flag_0 == 1) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    scale_x += static_cast<double>(0.2f);
                    scale_y = scale_x;
                    if (color_alpha >= 20) {
                        color_alpha -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (spawn_params[SpawnParamSpeed] < 2.0f) spawn_params[SpawnParamSpeed] = 2.0f;
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 || position_y < -200.0) {
                    retire();
                    return;
                }
                break;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            return;
        }
    case PatchouliObjectSatelliteHimawari:
        {
            switch (sequence_index) {
            case 0:
            case 1:
                {
                position_x =
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                           spawn_params[SpawnParamSpeed] * static_cast<double>(facing) +
                                       work_float_0);
                position_y =
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                           (spawn_params[SpawnParamSpeed] * static_cast<double>(0.15f)) +
                                       saved_y_1);
                double scale = 2.0 - lookup_orientation_cosine_quantized_abs(
                                         static_cast<float>(6 * sequence_time));
                scale_x = static_cast<float>(scale);
                scale_y = scale_x;
                spawn_params[SpawnParamHeading] -= 3.0;
                spawn_params[SpawnParamSpeed] =
                    static_cast<float>(work_float_2 + static_cast<double>(1.7f) + spawn_params[SpawnParamSpeed]);
                saved_y_1 += 2.0;
                work_float_2 *= static_cast<double>(0.95f);
                int phaseAge = sequence_time % 60;
                if (phaseAge == 30 || phaseAge == 33 || phaseAge == 36 || phaseAge == 39 ||
                    phaseAge == 42 || phaseAge == 45) {
                    float packet[3] = {
                        0.0f,
                        static_cast<float>(7.0 - (static_cast<double>(sequence_time % 60) - 30.0) *
                                                     static_cast<double>(0.2f)),
                        static_cast<float>((sequence_index == 1) + 4.0)};
                    spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    owner_character->dispatch_character_wave_handle(0);
                }
                    phaseAge = sequence_time%60;
                    if (phaseAge == 30 || phaseAge == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f+static_cast<float>(sequence_index == 1)
                        }
                        ;
                        spawn_parented_related_object(
                            PatchouliObjectSatelliteHimawari, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (attack_state.opponent->attack_state.health > 0 &&
                        owner_character->attack_state.health > 0 && sequence_time < 360)
                        break;
                    float packet[3] = {
                        0.0f, 0.0f, static_cast<float>((sequence_index == 1)+8.0)
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    for (int count = 0;count < 12;++count) {
                        packet[0] = RANDOM_FLOAT(360);
                        float speed = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+5.0);
                        packet[2] = static_cast<float>((sequence_index == 1)+10.0);
                        spawn_unparented_related_object(
                            PatchouliObjectSatelliteHimawari, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 2:
            case 3:
                if (parent_object) {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                }
                scale_x = static_cast<float>(2.0-work_float_0);
                scale_y = scale_x;
                work_float_0 *= static_cast<double>(0.98f);
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
            case 5:
                {
                    position_y -= spawn_params[SpawnParamSpeed];
                    count_projectile_graze(3);
                    if (!(position_y <= 0.0f) && attack_state.remaining_hits > 0 && sequence_time < 600) break;
                    float packet[3] = {
                        0.0f, 0.0f, static_cast<float>((sequence_index == 5)+6.0)
                    }
                    ;
                    spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    for (int count = 0;count < 4;++count) {
                        packet[0] = RANDOM_FLOAT(360);
                        float speed = static_cast<float>(RANDOM_FLOAT(40)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+3.0);
                        packet[2] = static_cast<float>((sequence_index == 5)+10.0);
                        spawn_unparented_related_object(
                            PatchouliObjectSatelliteHimawari, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 6:
            case 7:
                scale_x *= static_cast<double>(0.7f);
                scale_y = scale_x;
                if (scale_x <= 0.5f) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 8:
            case 9:
                scale_x = static_cast<float>(2.5-work_float_0*1.5);
                scale_y = scale_x;
                work_float_0 *= static_cast<double>(0.94f);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 10:
            case 11:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectPhotosynthesis:
        {
            if (sequence_index == 0) {
                if (state_0 == 0) {
                    scale_x = static_cast<float>(1.0-angle_0*0.75);
                    angle_0 *= static_cast<double>(0.92f);
                    if (color_alpha <= 250) color_alpha += 5;
                    else {
                        color_alpha = 255;
                        scale_x = 1.0f;
                        state_0 = 1;
                    }
                }
                if (state_0 == 1) {
                    work_float_1 += 1.0;
                    scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(angle_0)*static_cast<double>(0.1f)+1.0);
                    ++count_1;
                    if (attack_state.opponent->attack_state.health <= 0) {
                        state_0 = 2;
                        return;
                    }
                    ::Patchouli *owner = owner_character;
                    if (owner->attack_state.health <= 0 || count_1 >= 480 ||
                        (owner->current_action >= FighterSpellActionFirst && owner->current_action <= FighterStoryIdle - 1 &&
                         (owner->current_action != PatchouliSpellPhotosynthesis || owner->sequence_index == 0))) {
                        state_0 = 2;
                        return;
                    }
                    if (absolute_scalar_float(owner->position_x-position_x) <= 100.0f) owner->spirit += 10;
                }
                if (state_0 == 2) {
                    scale_x *= static_cast<double>(0.97f);
                    if (color_alpha >= 5) {
                        color_alpha -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            STEP();
            return;
        }
    case 861:
        {
            if (sequence_index == 0) {
                scale_x += 1.0;
                scale_y += 1.0;
                if (frame_timer > 0) {
                    if (color_alpha > 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 1) {
                scale_x += static_cast<double>(0.1f);
                scale_y += 1.0;
                rotation_z = static_cast<float>(spawn_params[1]*0.5+rotation_z);
                if (color_green > 2) {
                    color_blue -= 2;
                    color_green -= 2;
                }
                if (frame_timer > 10) {
                    if (color_alpha > 2) {
                        color_alpha -= 2;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (advance_frame_and_dispatch()) retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) retire();
            return;
        }
    case PatchouliObjectStElmoPillarB:
        {
            if (owner_character->current_action != PatchouliSpellStElmoPillar) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(66, 67);
            if (owner_character->frame_index >= 13) {
                retire();
                return;
            }
            STEP();
            return;
        }
    case PatchouliStoryObjectAkibaSummer:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                if (position_x > 1580.0f || position_x < -300.0 || position_y > 1000.0) {
                    retire();
                    return;
                }
                if (state_0 == 0) {
                    int lower = static_cast<int>(scale_x*-20.0);
                    publish_bounds_descriptor(lower, static_cast<int>(scale_x*20.0), static_cast<int>(scale_x*20.0), lower, 0, 0, 0);
                    if (owner_character->attack_state.health <= 0) {
                        state_0 = 2;
                        return;
                    }
                    velocity_1 += static_cast<double>(0.2f);
                    if (velocity_1 > 2.0f) velocity_1 = 2.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y += velocity_1;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.98f);
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= static_cast<double>(0.95f);
                    count_projectile_graze(0);
                    count_recoverable_clash(3);
                    if (sequence_time >= delay_3 || attack_state.remaining_hits <= 0) {
                        state_0 = 2;
                        return;
                    }
                    scale_x += static_cast<double>(0.05f);
                    scale_y = scale_x;
                    double currentY = position_y;
                    if (stage_surface_height_at_x(this) >= currentY) {
                        for (int count = 0;count < 3;++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(30)*static_cast<double>(0.1f)+spawn_params[SpawnParamSpeed]);
                            packet[2] = 1.0f;
                            spawn_unparented_related_object(
                                PatchouliStoryObjectAkibaSummer, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (state_0 == 2) {
                    velocity_x *= static_cast<double>(0.9f);
                    velocity_y = static_cast<float>(static_cast<double>(0.9f)*velocity_y);
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= static_cast<double>(0.95f);
                    attack_state.remaining_hits = 0;
                    if (color_green >= 10) {
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                MOVE();
                break;
            case 1:
                {
                    velocity_1 += static_cast<double>(0.2f);
                    if (velocity_1 > 2.0f) velocity_1 = 2.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y += velocity_1;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.92f);
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= static_cast<double>(0.95f);
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*static_cast<double>(0.2f)+position_y);
                    break;
                }
            case 2:
                if (position_x > 1580.0f || position_x < -300.0 || position_y > 1000.0) {
                    retire();
                    return;
                }
                if (state_0 == 0) {
                    int lower = static_cast<int>(scale_x*-20.0);
                    publish_bounds_descriptor(lower, static_cast<int>(scale_x*20.0), static_cast<int>(scale_x*20.0), lower, 0, 0, 0);
                    if (owner_character->attack_state.health <= 0) {
                        state_0 = 2;
                        return;
                    }
                    velocity_1 += static_cast<double>(0.2f);
                    if (velocity_1 > 2.0f) velocity_1 = 2.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y += velocity_1;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.98f);
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= static_cast<double>(0.95f);
                    count_projectile_graze(0);
                    count_recoverable_clash(3);
                    if (sequence_time >= 75 || attack_state.remaining_hits <= 0) {
                        state_0 = 2;
                        return;
                    }
                    scale_x += static_cast<double>(0.05f);
                    scale_y = scale_x;
                    double currentY = position_y;
                    if (stage_surface_height_at_x(this) >= currentY) {
                        for (int count = 0;count < 3;++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(30)*static_cast<double>(0.1f)+spawn_params[SpawnParamSpeed]);
                            packet[2] = 3.0f;
                            spawn_unparented_related_object(
                                PatchouliStoryObjectAkibaSummer, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (state_0 == 2) {
                    velocity_x *= static_cast<double>(0.9f);
                    velocity_y = static_cast<float>(static_cast<double>(0.9f)*velocity_y);
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= static_cast<double>(0.95f);
                    attack_state.remaining_hits = 0;
                    if (color_green >= 10) {
                        color_green -= 10;
                        color_red -= 10;
                    } else {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                MOVE();
                break;
            case 3:
                {
                    velocity_1 += static_cast<double>(0.2f);
                    if (velocity_1 > 2.0f) velocity_1 = 2.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y += velocity_1;
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.92f);
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= static_cast<double>(0.95f);
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*static_cast<double>(0.2f)+position_y);
                    break;
                }
            case 4:
            case 5:
                velocity_x *= static_cast<double>(0.95f);
                velocity_y *= static_cast<double>(0.95f);
                rotation_z = angle_0+rotation_z;
                angle_0 = static_cast<float>(static_cast<double>(0.95f)*angle_0);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectJellyfishPrincessChild:
        {
            switch (sequence_index) {
            case 0:
                {
                    owner_character->melee_invulnerable_time = 3;
                    owner_character->bullet_invulnerable_time = 3;
                    position_x = owner_character->position_x;
                    position_y = static_cast<float>(owner_character->position_y+100.0);
                    if (owner_character->attack_state.health <= 0) {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                    }
                    if (frame_index == 0) {
                        scale_x += static_cast<double>(0.1f);
                        if (scale_x > 1.0f) scale_x = 1.0f;
                        scale_y = scale_x;
                    }
                    if (frame_index == 1) {
                        scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                         static_cast<float>(sequence_time * 12.0)) *
                                                         work_float_0 +
                                                     1.0);
                        scale_y = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(sequence_time * 12.0 + 90.0)) *
                                work_float_0 +
                            1.0);
                        scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                         static_cast<float>(sequence_time * 3.0)) *
                                                         static_cast<double>(0.1f) +
                                                     scale_x);
                        scale_y =
                            static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                   static_cast<float>(sequence_time * 3.0 + 90.0)) *
                                                   static_cast<double>(0.1f) +
                                               scale_y);
                        if (work_float_0 > 0.0f) {
                            work_float_0 -= static_cast<double>(0.025f);
                            if (work_float_0 < 0.0f) work_float_0 = 0.0f;
                        }
                        if (work_short_1 != attack_state.health) {
                            work_short_1 = attack_state.health;
                            work_float_0 = 0.3f;
                        }
                        int count;
                        float threshold;
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            count = 6;
                            threshold = -4000.0f;
                            break;
                        case DifficultyHard:
                            count = 4;
                            threshold = -2750.0f;
                            break;
                        case DifficultyNormal:
                            count = 2;
                            threshold = -1200.0f;
                            break;
                        case DifficultyEasy:
                            count = 1;
                            threshold = -600.0f;
                            break;
                        }
                        if (attack_state.health < -500*count_2) {
                            ++count_2;
                            for (int i = 0;i < count;++i) {
                                float packet[3];
                                packet[0] = RANDOM_FLOAT(360);
                                packet[1] = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f)+4.0);
                                packet[2] = 3.0f;
                                spawn_unparented_related_object(
                                    PatchouliObjectJellyfishPrincessChild, position_x, position_y, static_cast<unsigned char>(facing),
                                    1, packet, 3);
                            }
                        }
                        if (attack_state.health < threshold) {
                            owner_character->dispatch_character_wave_handle(13);
                            next_sequence_block();
                            float packet[3];
                            for (float index = 0.0f;index < 12.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                                packet[2] = 2.0f;
                                spawn_unparented_related_object(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing) +
                                        position_x),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                        } else {
                            if (frame_index != 1) break;
                            ++sequence_time;
                        }
                        return;
                    }
                    break;
                }
            case 1:
                scale_x += static_cast<double>(0.2f);
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    owner_character->story_target_respawn_ticks = 360;
                    retire();
                    return;
                }
                break;
            case 2:
            case 4:
                if (sequence_time >= 20) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y -= 0.25;
                velocity_x *= static_cast<double>(0.98f);
                break;
            case 3:
                if (flag_0 == 0) {
                    count_projectile_graze(0);
                    count_recoverable_clash(3);
                    if (scale_x < 1.0f) {
                        scale_x += 0.5;
                        if (scale_x > 1.0f) {
                            scale_x = 1.0f;
                            attack_state.remaining_hits = 1;
                        }
                        scale_y = scale_x;
                    }
                    if (owner_character->attack_state.health <= 0 || attack_state.collision_result != 0) {
                        flag_0 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                    }
                    if (position_x < 0.0f || position_x > 1280.0 || position_y < 0.0f || position_y > 900.0) {
                        flag_0 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing) +
                                    position_x),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    position_y),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+5.0);
                                packet[2] = 5.0f;
                                spawn_unparented_related_object(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing) +
                                        position_x),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            break;
                        case DifficultyHard:
                            for (float index = 0.0f;index < 2.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+4.0);
                                packet[2] = 5.0f;
                                spawn_unparented_related_object(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing) +
                                        position_x),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            break;
                        }
                    }
                }
                if (flag_0 == 1) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    scale_x += static_cast<double>(0.2f);
                    scale_y = scale_x;
                    if (color_alpha >= 20) {
                        color_alpha -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (flag_0 == 0 &&
                    (owner_character->attack_state.health <= 0 ||
                     attack_state.collision_result != 0 || sequence_time >= 120)) {
                    flag_0 = 1;
                    float packet[3];
                    for (float index = 0.0f;index < 3.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                        packet[2] = 4.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectJellyfishPrincessChild,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                   60.0 * static_cast<double>(facing) +
                                               position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                   60.0 +
                                               position_y),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                }
                if (flag_0 == 1) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    scale_x += static_cast<double>(0.2f);
                    scale_y = scale_x;
                    if (color_alpha >= 20) {
                        color_alpha -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (spawn_params[SpawnParamSpeed] < 2.0f) spawn_params[SpawnParamSpeed] = 2.0f;
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 || position_y < -200.0) {
                    retire();
                    return;
                }
                break;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            return;
        }
    case PatchouliStoryObjectSunshineReflector:
        {
            switch (sequence_index) {
            case 0:
                if (work_short_0 == 0) {
                    rotation_y *= static_cast<double>(0.8f);
                    if (rotation_y <= 1.0f) {
                        rotation_y = 0.0f;
                        work_short_0 = 1;
                        float packet[3];
                        if (spawn_params[3] == 0.0f) {
                            packet[0] = 0.0f;
                            packet[1] = 0.0f;
                            packet[2] = 1.0f;
                            spawn_unparented_related_object(
                                PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), -1,
                                packet, 3);
                        } else {
                            packet[0] = 0.0f;
                            packet[1] = 0.0f;
                            packet[2] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), -1,
                                packet, 3);
                        }
                    }
                    if (owner_character->attack_state.health <= 0) {
                        work_short_0 = 1;
                        return;
                    }
                }
                if (work_short_0 == 1) {
                    draw_layer = 1;
                    scale_x += static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (color_alpha >= 20) {
                        color_alpha -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                if (work_short_0 == 0) {
                    if (sequence_time >= 90 || owner_character->attack_state.health <= 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[2] = 9.0f;
                        for (int count = 0;count < 6;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(10)*static_cast<double>(0.1f)+10.0);
                            spawn_unparented_related_object(
                                PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        owner_character->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                    if (attack_state.health < 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        float count, speed;
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            count = 4.0f;
                            speed = 15.0f;
                            break;
                        case DifficultyHard:
                            count = 4.0f;
                            speed = 12.0f;
                            break;
                        case DifficultyNormal:
                            count = 4.0f;
                            speed = 9.0f;
                            break;
                        case DifficultyEasy:
                            count = 4.0f;
                            speed = 6.0f;
                            break;
                        }
                        packet[2] = 7.0f;
                        double limit = count;
                        for (int index = 0;index < limit;++index) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+speed);
                            spawn_unparented_related_object(
                                PatchouliStoryObjectSunshineReflector,
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_x -
                                                   100.0),
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_y -
                                                   100.0),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        owner_character->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                }
                break;
            case 2:
                if (work_short_0 == 0) {
                    if (sequence_time >= 90) {
                        float packet[3] = {
                            0.0f, 0.0f, 5.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        float count, speed;
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            count = 4.0f;
                            speed = 15.0f;
                            break;
                        case DifficultyHard:
                            count = 4.0f;
                            speed = 12.0f;
                            break;
                        case DifficultyNormal:
                            count = 4.0f;
                            speed = 9.0f;
                            break;
                        case DifficultyEasy:
                            count = 4.0f;
                            speed = 6.0f;
                            break;
                        }
                        packet[2] = 8.0f;
                        double limit = count;
                        for (int index = 0;index < limit;++index) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+speed);
                            spawn_unparented_related_object(
                                PatchouliStoryObjectSunshineReflector,
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_x -
                                                   100.0),
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_y -
                                                   100.0),
                                static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        owner_character->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                    if (attack_state.health < 0 || owner_character->attack_state.health <= 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 5.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[2] = 10.0f;
                        for (int count = 0;count < 6;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+10.0);
                            spawn_unparented_related_object(
                                PatchouliStoryObjectSunshineReflector, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        owner_character->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                }
                break;
            case 3:
            case 5:
                scale_x += static_cast<double>(0.1f);
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
            case 6:
                scale_x += static_cast<double>(0.3f);
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
            case 8:
                if (work_short_0 <= 2) {
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (owner_character->attack_state.health <= 0) {
                        attack_state.remaining_hits = 0;
                        scale_x *= 3.0;
                        scale_y = static_cast<float>(3.0*scale_y);
                        work_short_0 = 3;
                        return;
                    }
                }
                if (work_short_0 == 0) {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (spawn_params[SpawnParamSpeed] <= 0.1f) {
                        spawn_params[SpawnParamSpeed] = 0.0f;
                        work_short_0 = 1;
                        return;
                    }
                }
                if (work_short_0 == 1 && ++count_1 >= 10) {
                    work_short_0 = 2;
                    attack_state.remaining_hits = 1;
                    turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                    spawn_params[SpawnParamHeading] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(30))-15.0+spawn_params[SpawnParamHeading]);
                    rotation_z = spawn_params[SpawnParamHeading];
                    work_float_2 = 0.3f;
                    return;
                }
                if (work_short_0 == 2) {
                    spawn_params[SpawnParamSpeed] += 0.75;
                    scale_x = work_float_2 + scale_x;
                    work_float_2 = static_cast<float>(static_cast<double>(0.9f)*work_float_2);
                    scale_y *= static_cast<double>(0.95f);
                    if (scale_y < 0.25f) scale_y = 0.25f;
                    count_projectile_graze(1);
                    if (attack_state.collision_result != 0) {
                        attack_state.remaining_hits = 0;
                        scale_x *= 3.0;
                        scale_y = static_cast<float>(3.0*scale_y);
                        work_short_0 = 3;
                        return;
                    }
                }
                if (work_short_0 == 3) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    scale_x = static_cast<float>(static_cast<double>(0.9f)*scale_x);
                    scale_y = scale_x;
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 960.0 || position_y < -200.0f) {
                    retire();
                    return;
                }
                break;
            case 9:
            case 10:
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    rotation_z = angle_0+rotation_z;
                    angle_0 *= static_cast<double>(0.9f);
                    scale_x *= static_cast<double>(0.99f);
                    scale_y = scale_x;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            }
            MOVE();
            STEP();
            return;
        }
    case FighterObjectParticle:
        {
            update_ping_pong_motion_and_periodic_spawn();
            STEP();
            return;
        }
    case FighterObjectGuardBarrier:
        {
            rotation_z += 1.0;
            if (sequence_index == 0) {
                if (owner_character->current_action > FighterCrouchingGuardFirst - 1) {
                    if (owner_character->current_action < FighterAirGuard) {
                        position_x = static_cast<float>(static_cast<double>(57*facing)+owner_character->position_x);
                        position_y = static_cast<float>(owner_character->position_y+60.0);
                    }
                }
                if (owner_character->current_action > FighterHitReactionLast) {
                    if (owner_character->current_action < FighterCrouchingGuardFirst) {
                        position_x = static_cast<float>(static_cast<double>(57*facing)+owner_character->position_x);
                        position_y = static_cast<float>(owner_character->position_y+94.0);
                    }
                }
                if (owner_character->current_action == FighterAirGuard) {
                    position_x = static_cast<float>(static_cast<double>(57*facing)+owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y+100.0);
                }
                if (owner_character->current_action < FighterStandingGuardFirst || owner_character->current_action > FighterAirGuard) {
                    next_sequence_block();
                    owner_character->work_flag_1 = 0;
                }
            }
            if (sequence_index == 1) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            return;
        }
    default:
        advance_frame_and_dispatch();
        return;
    }
}

namespace th105 {
}
