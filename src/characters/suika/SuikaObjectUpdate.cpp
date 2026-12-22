// Complete JP1.06a SuikaObject update candidate, 005b0460.
#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/suika/SuikaObjectUpdate.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"

using namespace th105;

namespace th105 {

#define RANDOM_BELOW(n) static_cast<unsigned>(selector_random_roll(n))
#define RANDOM_FLOAT(n) static_cast<float>(RANDOM_BELOW(n))
#define MOVE() do { position_x = facing * velocity_x + position_x; position_y = velocity_y + position_y; } while (0)

} // namespace th105

void SuikaObject::update_action()
{
    int &ownerMode = owner_character->weather;
    switch (current_action) {
    case SuikaObjectShotB:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                    retire();
                    return;
                }
                rotation_z += 5.0;
                velocity_y -= 1.5;
                double nextY = static_cast<double>(velocity_y)+position_y;
                if (stage_surface_height_at_x(this) >= nextY && velocity_y < 0.0f) {
                    velocity_y = -velocity_y;
                    if (velocity_y > 30.0f) velocity_y = 30.0f;
                }
                count_recoverable_clash(3);
                count_projectile_graze(0);
                if (attack_state.collision_result != 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectShotB, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(SuikaObjectShotB, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 1) {
                scale_x -= static_cast<double>(0.01f);
                scale_y = scale_x;
                if (color_alpha <= 8) {
                    retire();
                    return;
                }
                color_alpha -= 8;
                color_red -= 8;
                color_green -= 8;
            }
            if (sequence_index == 2) {
                scale_x += static_cast<double>(0.06f);
                scale_y = scale_x;
                if (color_alpha <= 12) {
                    retire();
                    return;
                }
                color_alpha -= 12;
                color_red -= 12;
                color_green -= 12;
            }
            if (sequence_index == 3) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 3)) {
                    retire();
                    return;
                }
                if (attack_state.collision_result != 0) {
                    owner_character->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 4.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectShotB, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[2] = 5.0f;
                    for (int count = 6;count != 0;--count) {
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+5.0);
                        spawn_unparented_related_object(
                            SuikaObjectShotB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    packet[2] = 6.0f;
                    spawn_unparented_related_object(SuikaObjectShotB, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 4) {
                scale_x *= static_cast<double>(0.95f);
                scale_y = scale_x;
                if (color_alpha <= 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
                color_blue -= 15;
                color_green -= 15;
            }
            if (sequence_index == 5) {
                scale_x += static_cast<double>(0.01f);
                scale_y = scale_x;
                rotation_z = angle_0+rotation_z;
                spawn_params[SpawnParamSpeed] -= 0.5;
                if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (color_alpha <= 8) {
                    retire();
                    return;
                }
                color_alpha -= 8;
                color_blue -= 8;
                color_green -= 8;
            }
            if (sequence_index == 6) {
                scale_x += static_cast<double>(0.15f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
            }
            if (sequence_index == 7) {
                scale_x += static_cast<double>(0.15f);
                scale_y = scale_x;
                if (color_alpha <= 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
                color_blue -= 15;
                color_green -= 15;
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
            return;
        }
    case SuikaObjectShotC:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerAirHit, 3, 5)) {
                    retire();
                    return;
                }
                if (velocity_x > 2.5f) velocity_x -= 1.0;
                else velocity_x = 2.5f;
                velocity_y -= static_cast<double>(0.6f);
                float packet[3] = {
                    RANDOM_FLOAT(360), 10.0f, 4.0f
                }
                ;
                spawn_unparented_related_object(SuikaObjectShotC, position_x, position_y,
                                                static_cast<unsigned char>(facing), 1,
                                                packet, 3);
                if (sequence_time >= 30) {
                    owner_character->dispatch_character_wave_handle(5);
                    float burst[3];
                    int angle = 0;
                    do {
                        burst[0] = static_cast<float>(angle);
                        burst[1] = 17.0f;
                        burst[2] = 1.0f;
                        spawn_unparented_related_object(
                            SuikaObjectShotC, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            burst, 3);
                        angle += 20;
                    } while (angle < 360);
                    burst[2] = 3.0f;
                    spawn_unparented_related_object(SuikaObjectShotC, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    burst, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 1) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 0)) {
                    retire();
                    return;
                }
                if (spawn_params[SpawnParamSpeed] > 2.0f) spawn_params[SpawnParamSpeed] -= 1.0;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (attack_state.remaining_hits <= 0 || sequence_time >= 60) {
                    attack_state.remaining_hits = 0;
                    scale_x *= static_cast<double>(0.85f);
                    scale_y = scale_x;
                    if (scale_x <= 0.01f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 3) {
                scale_x += static_cast<double>(0.3f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
            }
            if (sequence_index == 4) {
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) retire();
            return;
        }
    case SuikaObjectYoukiMitsu:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerAirHit, 3, 5)) {
                    retire();
                    return;
                }
                if (sequence_time%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 1.0f, 0.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectYoukiMitsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(SuikaObjectYoukiMitsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                }
                if (sequence_time >= spawn_params[3]) {
                    retire();
                    return;
                }
            }
            if (sequence_index == 1) {
                scale_x -= static_cast<double>(0.05f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
            }
            if (sequence_index == 2) {
                scale_x += static_cast<double>(0.4f);
                scale_y = scale_x;
                if (color_alpha <= 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
                color_blue -= 15;
                color_green -= 15;
            }
            if (sequence_index == 3) {
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                angle_0 *= static_cast<double>(0.995f);
                rotation_z = angle_0+rotation_z;
                scale_x += static_cast<double>(0.01f);
                scale_y = scale_x;
                if (color_alpha <= 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_blue -= 10;
                color_green -= 10;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (sequence_index == 4) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerAirHit, 3, 5)) {
                    retire();
                    return;
                }
                if (sequence_time%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 5.0f, 0.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectYoukiMitsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(SuikaObjectYoukiMitsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                }
                if (sequence_time >= spawn_params[3]) {
                    retire();
                    return;
                }
            }
            if (sequence_index == 5) {
                scale_x -= static_cast<double>(0.05f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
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
            return;
        }
    case SuikaObjectJireiMitsu:
        {
            {
                int collision = attack_state.collision_result;
                if (collision == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (sequence_index == 0) {
                    if (collision == th105::CollisionGrazed) {
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (attack_state.collision_result == th105::CollisionClashInterrupted && count_0 < 5) {
                        ++count_0;
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (sequence_time == 6 && owner_character->skill_levels[SuikaLevelJireiMitsu] >= 4) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectJireiMitsu, static_cast<float>(static_cast<double>(100 * facing) + position_x),
                            position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                }
                if (sequence_index == 1) {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (color_alpha < 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                }
                if (sequence_index == 2) {
                    scale_x += static_cast<double>(0.4f);
                    scale_y = scale_x;
                    if (color_alpha <= 30) {
                        retire();
                        return;
                    }
                    color_alpha -= 30;
                    color_blue -= 30;
                    color_green -= 30;
                }
                if (sequence_index == 3) {
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (attack_state.collision_result == th105::CollisionClashInterrupted && count_0 < 5) {
                        ++count_0;
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (sequence_time == 6 && owner_character->skill_levels[SuikaLevelJireiMitsu] >= 4) {
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectJireiMitsu, static_cast<float>(static_cast<double>(100 * facing) + position_x),
                            position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                }
                if (sequence_index == 4) {
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                    if (attack_state.collision_result == th105::CollisionClashInterrupted && count_0 < 5) {
                        ++count_0;
                        attack_state.collision_result = 0;
                        ++attack_state.remaining_hits;
                    }
                }
                if (advance_frame_and_dispatch()) retire();
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                    retire();
                    return;
                }
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
                    retire();
                    return;
                }
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
                    retire();
                    return;
                }
                return;
            }
        }
    case SuikaObjectYoukiSo:
        {
            {
                int collision = attack_state.collision_result;
                if (collision == th105::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (sequence_index == 0 || sequence_index == 1) {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 0)) {
                        retire();
                        return;
                    }
                    if (velocity_y > 3.0f) work_float_0 = -0.1f;
                    if (velocity_y < -3.0f) work_float_0 = 0.1f;
                    velocity_y = work_float_0+velocity_y;
                    if (attack_state.health < 0 || (collision = attack_state.collision_result) != 0) {
                        select_sequence(4);
                        velocity_x = -4.0f;
                        velocity_y = 10.0f;
                        acceleration_y = 0.3f;
                        attack_state.remaining_hits = 0;
                        return;
                    }
                }
                unsigned short phase = static_cast<unsigned short>(sequence_index);
                if (phase == 2 || phase == 3) {
                    if (owner_character->current_action > FighterLastBeforeHitReaction &&
                        owner_character->current_action < FighterStandingGuardFirst) {
                        for (int count = 2; count != 0; --count)
                            emit_effect(CommonEffectSmallOrb, position_x, position_y,
                                        static_cast<unsigned char>(facing), 1);
                        retire();
                        return;
                    }
                    if (attack_state.health < 0 || collision != 0) {
                        select_sequence(4);
                        velocity_x = -4.0f;
                        velocity_y = 10.0f;
                        acceleration_y = 0.3f;
                        attack_state.remaining_hits = 0;
                        return;
                    }
                    if (phase == 2) {
                        velocity_y -= static_cast<double>(0.3f);
                        double nextY = static_cast<double>(velocity_y)+position_y;
                        if (stage_surface_height_at_x(this) >= nextY) {
                            position_y = stage_surface_height_at_x(this);
                            next_sequence_block();
                            velocity_y = 0.0f;
                            velocity_x = static_cast<float>(static_cast<double>(RANDOM_FLOAT(4))+6.0);
                            return;
                        }
                    }
                    if (sequence_index == 3) {
                        double currentY = position_y;
                        if (stage_surface_height_at_x(this) > currentY || attack_state.health < 0 || attack_state.collision_result != 0) {
                            select_sequence(4);
                            velocity_x = -4.0f;
                            velocity_y = 10.0f;
                            acceleration_y = 0.3f;
                            attack_state.remaining_hits = 0;
                            return;
                        }
                        currentY = position_y;
                        if (stage_surface_height_at_x(this) < currentY) {
                            select_sequence(2);
                            return;
                        }
                    }
                }
                phase = static_cast<unsigned short>(sequence_index);
                if (phase == 4 || phase == 5) {
                    velocity_y -= 0.5;
                    if (velocity_y < 0.0f) {
                        double nextY = static_cast<double>(velocity_y)+position_y;
                        if (stage_surface_height_at_x(this) >= nextY) {
                            position_y = stage_surface_height_at_x(this);
                            velocity_x = 0.0f;
                            velocity_y = 0.0f;
                            select_sequence(6);
                            return;
                        }
                    }
                }
                if (sequence_index == 7) {
                    if (color_alpha <= 30) {
                        retire();
                        return;
                    }
                    color_alpha -= 30;
                    color_blue -= 30;
                    color_green -= 30;
                }
                MOVE();
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                    retire();
                    return;
                }
                if (advance_frame_and_dispatch()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case SuikaObjectSuikiB:
        {
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 3)) {
                    retire();
                    return;
                }
                short action = owner_character->current_action;
                if ((action == SuikaSkillSuiki || action == SuikaSkillSuiki + SkillStrong) &&
                    owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                    retire();
                    return;
                }
                velocity_x -= static_cast<double>(0.1f);
                if (velocity_x < 3.0f) velocity_x = 3.0f;
                rotation_z += 40.0;
                velocity_y -= static_cast<double>(0.3f);
                if (sequence_time >= 40) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    work_short_1 = static_cast<short>(20*(owner_character->skill_levels[SuikaLevelSuiki]+3));
                    next_sequence_block();
                    owner_character->dispatch_character_wave_handle(15);
                    scale_x = 0.0f;
                    scale_y = 0.0f;
                }
            }
            if (sequence_index == 1) {
                short action = owner_character->current_action;
                if ((action == SuikaSkillSuiki || action == SuikaSkillSuiki + SkillStrong) &&
                    owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                    sequence_time = work_short_1+1;
                    return;
                }
                rotation_z += 40.0;
                if (sequence_time <= work_short_1) {
                    if (scale_x < 1.0f) {
                        scale_x += static_cast<double>(0.1f);
                        scale_y = scale_x;
                    }
                    if (sequence_time%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectSuikiB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    work_float_0 += 0.25;
                    if (work_float_0 > 7.0f) work_float_0 = 7.0f;
                    if (position_x > attack_state.opponent->position_x)
                        owner_character->outgoing_push_x = static_cast<float>(
                            static_cast<double>(attack_state.opponent->facing) * work_float_0 +
                            owner_character->outgoing_push_x);
                    else
                        owner_character->outgoing_push_x = static_cast<float>(
                            owner_character->outgoing_push_x -
                            static_cast<double>(attack_state.opponent->facing) * work_float_0);
                } else {
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 2) {
                rotation_z += 40.0;
                scale_x -= static_cast<double>(0.1f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
            }
            if (sequence_index == 3) {
                velocity_x -= static_cast<double>(0.1f);
                if (velocity_x < 3.0f) velocity_x = 3.0f;
                rotation_z += 40.0;
                velocity_y -= static_cast<double>(0.3f);
                if (sequence_time >= 40) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    next_sequence_block();
                    owner_character->dispatch_character_wave_handle(15);
                    scale_x = 0.0f;
                    scale_y = 0.0f;
                }
            }
            if (sequence_index == 4) {
                rotation_z += 40.0;
                if (sequence_time > 120 || attack_state.remaining_hits <= 0) {
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                } else {
                    if (scale_x < 1.0f) {
                        scale_x += static_cast<double>(0.1f);
                        scale_y = scale_x;
                    }
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        if (++count_0 > 4) {
                            attack_state.collision_result = 0;
                            ++attack_state.remaining_hits;
                            count_0 = 0;
                        } else if (attack_state.remaining_hits > 0) {
                            attack_state.collision_result = 0;
                        }
                    }
                    if (attack_state.collision_result == th105::CollisionClashInterrupted) attack_state.collision_result = 0;
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 && ++count_0 >= 10) {
                        attack_state.collision_result = 0;
                        count_0 = 0;
                    }
                    if (sequence_time%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectSuikiB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    work_float_0 += 0.25;
                    if (work_float_0 > 7.0f) work_float_0 = 7.0f;
                    if (position_x > attack_state.opponent->position_x)
                        owner_character->outgoing_push_x = static_cast<float>(
                            static_cast<double>(attack_state.opponent->facing) * work_float_0 +
                            owner_character->outgoing_push_x);
                    else
                        owner_character->outgoing_push_x = static_cast<float>(
                            owner_character->outgoing_push_x -
                            static_cast<double>(attack_state.opponent->facing) * work_float_0);
                }
            }
            if (sequence_index == 5) {
                rotation_z += 40.0;
                scale_x -= static_cast<double>(0.1f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectGanKiDama:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    rotation_z += 40.0;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerAirHit, 2, 2)) {
                        retire();
                        return;
                    }
                    if (sequence_time%3 == 0) {
                        float packet[4] = {
                            0.0f, 0.0f, 5.0f, 1.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama,
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_x - 50.0),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_y - 50.0),
                            static_cast<unsigned char>(facing), 1,
                            packet, 4);
                    }
                    count_projectile_graze(5);
                    if (attack_state.collision_result == 0) {
                        double currentY = position_y;
                        if (!(stage_surface_height_at_x(this) >= currentY)) break;
                    }
                    owner_character->publish_battle_layout_scalar(4.0f);
                    owner_character->dispatch_character_wave_handle(12);
                    float packet[4] = {
                        0.0f, 0.0f, 3.0f, 1.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectGanKiDama, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                    packet[2] = 4.0f;
                    for (float index = 0.0f;index < 6.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+(index*60.0-20.0));
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+10.0);
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 4);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                {
                    rotation_z += 40.0;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerAirHit, 2, 5)) {
                        retire();
                        return;
                    }
                    count_projectile_graze(10);
                    count_recoverable_clash(3);
                    if (sequence_time%3 == 0) {
                        float packet[4] = {
                            0.0f, 0.0f, 5.0f, 1.5f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama,
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(150)) + position_x - 75.0),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(150)) + position_y - 75.0),
                            static_cast<unsigned char>(facing), 1,
                            packet, 4);
                    }
                    if (attack_state.collision_result == 0) {
                        double currentY = position_y;
                        if (!(stage_surface_height_at_x(this) >= currentY)) break;
                    }
                    owner_character->publish_battle_layout_scalar(4.0f);
                    owner_character->dispatch_character_wave_handle(12);
                    float packet[4] = {
                        0.0f, 0.0f, 3.0f, 1.5f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectGanKiDama, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                    packet[2] = 4.0f;
                    for (float index = 0.0f;index < 8.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+(index*45.0-20.0));
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(25))+10.0);
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 4);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 2:
                {
                    rotation_z += 40.0;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerAirHit, 3, 5)) {
                        retire();
                        return;
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(10);
                    if (sequence_time%3 == 0) {
                        float packet[4] = {
                            0.0f, 0.0f, 5.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama,
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_x - 100.0),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_y - 100.0),
                            static_cast<unsigned char>(facing), 1,
                            packet, 4);
                    }
                    if (attack_state.collision_result == 0) {
                        double currentY = position_y;
                        if (!(stage_surface_height_at_x(this) >= currentY)) break;
                    }
                    owner_character->publish_battle_layout_scalar(4.0f);
                    owner_character->dispatch_character_wave_handle(12);
                    float packet[4] = {
                        0.0f, 0.0f, 3.0f, 2.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectGanKiDama, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                    packet[2] = 4.0f;
                    for (float index = 0.0f;index < 10.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+(index*36.0-20.0));
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(30))+10.0);
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 4);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 3:
                scale_x += static_cast<double>(0.4f);
                scale_y = scale_x;
                if (color_alpha <= 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
                color_blue -= 15;
                color_green -= 15;
                break;
            case 4:
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.85f);
                work_float_0 *= static_cast<double>(0.995f);
                rotation_z = work_float_0+rotation_z;
                scale_x += static_cast<double>(0.01f);
                scale_y = scale_x;
                if (color_alpha <= 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_blue -= 10;
                color_green -= 10;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                break;
            case 5:
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.85f);
                work_float_0 *= static_cast<double>(0.995f);
                rotation_z = work_float_0+rotation_z;
                scale_x += static_cast<double>(0.01f);
                scale_y = scale_x;
                if (color_alpha <= 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_blue -= 10;
                color_green -= 10;
                velocity_y -= static_cast<double>(0.1f);
                break;
            case 6:
                {
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] <= 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (spawn_params[SpawnParamSpeed] <= 6.0f) {
                        if (color_green >= 15) {
                            color_green -= 15;
                            color_blue -= 15;
                        } else {
                            color_green = 0;
                            color_blue = 0;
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
            case 7:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                        retire();
                        return;
                    }
                    short action = owner_character->current_action;
                    if (action != SuikaSkillGanKiDama &&
                        action != SuikaSkillGanKiDama + SkillStrong &&
                        action != SuikaSkillGanKiDama + SkillAirborne &&
                        action != SuikaSkillGanKiDama + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                    position_x = owner_character->position_x-10*owner_character->facing;
                    position_y = static_cast<float>(owner_character->position_y+250.0);
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(200))+50.0);
                        packet[2] = 10.0f;
                        spawn_parented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time%8 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 15.0f, 11.0f
                        }
                        ;
                        spawn_parented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time >= 15*(3-(owner_character->skill_levels[SuikaLevelGanKiDama] >= 4))) {
                        float packet[3] = {
                            0.0f, 0.0f, 12.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[2] = 13.0f;
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        next_sequence_block();
                        return;
                    }
                    if (owner_character->work_short_1 != 1) break;
                    float packet[3];
                    packet[1] = 30.0f;
                    packet[2] = 0.0f;
                    float dx = static_cast<float>((attack_state.opponent->position_x-static_cast<double>(position_x))*facing);
                    packet[0] = -atan2_degrees(static_cast<float>(attack_state.opponent->position_y+100.0-position_y), dx);
                    if (packet[0] < 0.0f) packet[0] = 0.0f;
                    if (packet[0] > 60.0f) packet[0] = 60.0f;
                    spawn_unparented_related_object(SuikaObjectGanKiDama, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    owner_character->dispatch_character_wave_handle(17);
                    {
                        retire();
                        return;
                    }
                }
            case 8:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                        retire();
                        return;
                    }
                    short action = owner_character->current_action;
                    if (action != SuikaSkillGanKiDama &&
                        action != SuikaSkillGanKiDama + SkillStrong &&
                        action != SuikaSkillGanKiDama + SkillAirborne &&
                        action != SuikaSkillGanKiDama + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                    position_x = owner_character->position_x-10*owner_character->facing;
                    position_y = static_cast<float>(owner_character->position_y+250.0);
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(200))+75.0);
                        packet[2] = 10.0f;
                        spawn_parented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time%4 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 17.0f, 11.0f
                        }
                        ;
                        spawn_parented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time >= 20*(3-(owner_character->skill_levels[SuikaLevelGanKiDama] >= 4))) {
                        float packet[3] = {
                            0.0f, 0.0f, 12.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[2] = 13.0f;
                        spawn_unparented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        next_sequence_block();
                        return;
                    }
                    if (owner_character->work_short_1 != 1) break;
                    float packet[3];
                    packet[1] = 30.0f;
                    packet[2] = 1.0f;
                    float dx = static_cast<float>((attack_state.opponent->position_x-static_cast<double>(position_x))*facing);
                    packet[0] = -atan2_degrees(static_cast<float>(attack_state.opponent->position_y+100.0-position_y), dx);
                    if (packet[0] < 0.0f) packet[0] = 0.0f;
                    if (packet[0] > 60.0f) packet[0] = 60.0f;
                    spawn_unparented_related_object(SuikaObjectGanKiDama, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    owner_character->dispatch_character_wave_handle(17);
                    {
                        retire();
                        return;
                    }
                }
            case 9:
                {
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                        retire();
                        return;
                    }
                    short action = owner_character->current_action;
                    if (action != SuikaSkillGanKiDama &&
                        action != SuikaSkillGanKiDama + SkillStrong &&
                        action != SuikaSkillGanKiDama + SkillAirborne &&
                        action != SuikaSkillGanKiDama + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                    position_x = owner_character->position_x-10*owner_character->facing;
                    position_y = static_cast<float>(owner_character->position_y+250.0);
                    if (sequence_time%2 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(200))+100.0);
                        packet[2] = 10.0f;
                        double centerY = position_y+200.0;
                        double centerX = position_x+200.0;
                        spawn_parented_related_object(
                            SuikaObjectGanKiDama, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(400))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(400))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (sequence_time%2 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 19.0f, 11.0f
                        }
                        ;
                        spawn_parented_related_object(
                            SuikaObjectGanKiDama, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    if (owner_character->work_short_1 != 1) break;
                    float packet[3];
                    packet[1] = 30.0f;
                    packet[2] = 2.0f;
                    float dx = static_cast<float>((attack_state.opponent->position_x-static_cast<double>(position_x))*facing);
                    packet[0] = -atan2_degrees(static_cast<float>(attack_state.opponent->position_y+100.0-position_y), dx);
                    if (packet[0] < 0.0f) packet[0] = 0.0f;
                    if (packet[0] > 60.0f) packet[0] = 60.0f;
                    spawn_unparented_related_object(SuikaObjectGanKiDama, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    owner_character->dispatch_character_wave_handle(17);
                    {
                        retire();
                        return;
                    }
                }
            case 10:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    double x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]);
                    spawn_params = spawn_params;
                    position_x = static_cast<float>(x*spawn_params[SpawnParamSpeed]+parent_object->position_x);
                    position_y = static_cast<float>(
                        lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] +
                        parent_object->position_y);
                    if (color_green >= 20) {
                        color_green -= 20;
                        color_blue -= 20;
                    } else {
                        if (color_alpha >= 20) {
                            color_alpha -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 11:
                {
                    if (!parent_object) {
                        retire();
                        return;
                    }
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    work_float_0 = static_cast<float>(static_cast<double>(facing)*velocity_x+work_float_0);
                    offset_1 += velocity_y;
                    position_x = parent_object->position_x+work_float_0;
                    position_y = parent_object->position_y+offset_1;
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    scale_x += static_cast<double>(0.1f);
                    if (color_green >= 30) {
                        color_green -= 30;
                        color_blue -= 30;
                    } else {
                        if (color_alpha >= 20) {
                            color_alpha -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 12:
                scale_x -= static_cast<double>(0.05f);
                scale_y = scale_x;
                if (color_green >= 128) {
                    color_green += 128;
                    color_blue += 128;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 80) {
                        color_alpha -= 80;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 13:
                scale_x += 0.5;
                scale_y = scale_x;
                if (color_green >= 30) {
                    color_green -= 30;
                    color_blue -= 30;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 30) {
                        color_alpha -= 30;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1460.0 || position_y < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectJireiSo:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                    retire();
                    return;
                }
                count_projectile_graze(5);
                count_recoverable_clash(3);
                if (flag_0 == 0) {
                    if (attack_state.collision_result != 0) {
                        flag_0 = 1;
                        scale_x = 3.0f;
                        scale_y = 3.0f;
                        return;
                    }
                    if (sequence_time%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectJireiSo,
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(50)) - 25.0 + position_x),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(50)) - 25.0 + position_y),
                            static_cast<unsigned char>(facing), -1,
                            packet, 3);
                    }
                    if (sequence_time >= 90) {
                        flag_0 = 1;
                        scale_x = 3.0f;
                        scale_y = 3.0f;
                        return;
                    }
                }
                if (flag_0 == 1) {
                    scale_x *= static_cast<double>(0.9f);
                    scale_y = scale_x;
                    if (color_alpha < 15) {
                        retire();
                        return;
                    }
                    color_alpha -= 15;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.96f);
                if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
                MOVE();
            }
            if (sequence_index == 1) {
                if (color_alpha < 13) {
                    retire();
                    return;
                }
                color_alpha -= 13;
                scale_x *= static_cast<double>(0.94f);
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.1f);
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
            }
            if (sequence_index == 2) {
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (color_alpha < 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y = static_cast<float>(velocity_y*0.25+position_y);
            }
            if (sequence_index == 3) {
                scale_x += static_cast<double>(0.4f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectEnmu:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                position_x =
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                                           owner_character->work_float_0 +
                                       owner_character->position_x);
                position_y =
                    static_cast<float>(lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                                           owner_character->work_float_0 +
                                       owner_character->position_y + 100.0);
                if (sequence_time % 8 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5)) + 5.0);
                    packet[2] = 1.0f;
                    spawn_unparented_related_object(SuikaObjectEnmu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                }
                    if (owner_character->work_float_0 <= 0.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 1:
            case 2:
                {
                    rotation_z += spin_0;
                    work_float_1 += static_cast<double>(0.1f);
                    spin_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 2) {
                        if (color_alpha < 10) {
                            retire();
                            return;
                        }
                        color_alpha -= 10;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                    break;
                }
            case 3:
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                    retire();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                {
                    spawn_params[SpawnParamSpeed] -= 0.5;
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                }
                if (sequence_time >= 60 || attack_state.remaining_hits <= 0) {
                    retire();
                    return;
                }
                if (sequence_time%2 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+2.0);
                    packet[2] = 4.0f;
                    spawn_unparented_related_object(SuikaObjectEnmu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                }
                MOVE();
                break;
            case 4:
                {
                    rotation_z += spin_0;
                    spin_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time >= 0) {
                        if (color_alpha < 8) {
                            retire();
                            return;
                        }
                        color_alpha -= 8;
                    }
                    MOVE();
                    break;
                }
            case 5:
                {
                    rotation_z += spin_0;
                    spin_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (sequence_time <= 10) {
                        if (color_alpha <= 220) color_alpha += 30;
                        else color_alpha = 255;
                    } else {
                        if (color_alpha < 5) {
                            retire();
                            return;
                        }
                        color_alpha -= 5;
                    }
                    MOVE();
                    break;
                }
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectSoki:
        {
            if (sequence_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 3)) {
                    retire();
                    return;
                }
                short action = owner_character->current_action;
                if ((action == SuikaSkillSoki || action == SuikaSkillSoki + SkillStrong) &&
                    owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                    retire();
                    return;
                }
                velocity_x -= static_cast<double>(0.1f);
                if (velocity_x < 3.0f) velocity_x = 3.0f;
                rotation_z += 40.0;
                velocity_y -= static_cast<double>(0.3f);
                if (sequence_time >= 40) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    next_sequence_block();
                    work_short_1 = 60;
                    owner_character->dispatch_character_wave_handle(25);
                    scale_x = 0.0f;
                    scale_y = 0.0f;
                }
            }
            if (sequence_index == 1) {
                rotation_z += 40.0;
                int duration = work_short_1;
                if (sequence_time <= duration) {
                    short action = owner_character->current_action;
                    if ((action == SuikaSkillSoki || action == SuikaSkillSoki + SkillStrong) &&
                        owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                        sequence_time = duration+1;
                        return;
                    }
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 3)) {
                        retire();
                        return;
                    }
                    if (scale_x < 1.0f) {
                        scale_x += static_cast<double>(0.1f);
                        scale_y = scale_x;
                    }
                    if (sequence_time%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectSoki, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    signed char level = owner_character->skill_levels[SuikaLevelSoki];
                    if (level <= 2) {
                        if (sequence_time%5 == 0) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(owner_character->skill_levels[SuikaLevelSoki]*1.5+13.0);
                            packet[2] = 7.0f;
                            spawn_unparented_related_object(
                                SuikaObjectSoki, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                    } else if (level <= 3) {
                        if (sequence_time%4 == 0) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(owner_character->skill_levels[SuikaLevelSoki]*1.5+13.0);
                            packet[2] = 7.0f;
                            spawn_unparented_related_object(
                                SuikaObjectSoki, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                    } else if (sequence_time%3 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(owner_character->skill_levels[SuikaLevelSoki]*1.5+13.0);
                        packet[2] = 7.0f;
                        spawn_unparented_related_object(
                            SuikaObjectSoki, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                } else {
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index == 2) {
                rotation_z -= 40.0;
                scale_x += static_cast<double>(0.1f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
            }
            if (sequence_index == 3) {
                velocity_x -= static_cast<double>(0.1f);
                if (velocity_x < 3.0f) velocity_x = 3.0f;
                rotation_z += 40.0;
                velocity_y -= static_cast<double>(0.3f);
                if (sequence_time >= 40) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    next_sequence_block();
                    owner_character->dispatch_character_wave_handle(15);
                    scale_x = 0.0f;
                    scale_y = 0.0f;
                }
            }
            if (sequence_index == 4) {
                rotation_z += 40.0;
                if (sequence_time > 120 || attack_state.remaining_hits <= 0) {
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (scale_x <= 0.0f) {
                        retire();
                        return;
                    }
                } else {
                    if (scale_x < 1.0f) {
                        scale_x += static_cast<double>(0.1f);
                        scale_y = scale_x;
                    }
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        if (++count_0 > 4) {
                            attack_state.collision_result = 0;
                            ++attack_state.remaining_hits;
                            count_0 = 0;
                        } else if (attack_state.remaining_hits > 0) {
                            attack_state.collision_result = 0;
                        }
                    }
                    if (attack_state.collision_result == th105::CollisionClashInterrupted) attack_state.collision_result = 0;
                    if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 && ++count_0 >= 10) {
                        attack_state.collision_result = 0;
                        count_0 = 0;
                    }
                    if (sequence_time%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented_related_object(
                            SuikaObjectSoki, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    work_float_0 += 0.25;
                    if (work_float_0 > 7.0f) work_float_0 = 7.0f;
                    if (position_x > attack_state.opponent->position_x)
                        owner_character->outgoing_push_x = static_cast<float>(
                            static_cast<double>(attack_state.opponent->facing) * work_float_0 +
                            owner_character->outgoing_push_x);
                    else
                        owner_character->outgoing_push_x = static_cast<float>(
                            owner_character->outgoing_push_x -
                            static_cast<double>(attack_state.opponent->facing) * work_float_0);
                }
            }
            if (sequence_index == 5) {
                rotation_z += 40.0;
                scale_x -= static_cast<double>(0.1f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
            }
            if (sequence_index == 7) {
                if (attack_state.remaining_hits <= 0 || sequence_time >= 15) {
                    next_sequence_block();
                    return;
                }
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                    retire();
                    return;
                }
            }
            if (sequence_index == 8) {
                scale_x *= static_cast<double>(0.9f);
                scale_y = scale_x;
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                attack_state.remaining_hits = 0;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            }
            MOVE();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectHiOni:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    rotation_z -= 2.0;
                    if (emit_repeated_effects_for_owner_state(ScatterOnOwnerAirHit, 4, 4)) {
                        retire();
                        return;
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(1);
                    if (sequence_time%5 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = position_y+100.0;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaObjectHiOni, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    velocity_y -= static_cast<double>(0.8f);
                    double nextY = static_cast<double>(velocity_y)+position_y;
                    if (!(stage_surface_height_at_x(this) >= nextY) || sequence_time < 2) {
                        position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                        position_y += velocity_y;
                        break;
                    }
                    owner_character->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 7;
                    do {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaObjectHiOni, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                            spawn_unparented_related_object(
                                SuikaObjectHiOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        else
                            spawn_unparented_related_object(
                                SuikaObjectHiOni, position_x, position_y, static_cast<unsigned char>(facing), -1,
                                packet, 3);
                        count += 60;
                    } while (count < 360);
                    packet[0] = -RANDOM_FLOAT(180);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = position_x+100.0;
                    spawn_unparented_related_object(
                        SuikaObjectHiOni, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))), position_y,
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(SuikaObjectHiOni, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -50.0f;
                    packet[1] = 12.0f;
                    packet[2] = 6.0f;
                    spawn_unparented_related_object(SuikaObjectHiOni, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -70.0f;
                    packet[1] = 13.0f;
                    spawn_unparented_related_object(SuikaObjectHiOni, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -110.0f;
                    packet[1] = 13.0f;
                    spawn_unparented_related_object(SuikaObjectHiOni, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -130.0f;
                    packet[1] = 12.0f;
                    spawn_unparented_related_object(SuikaObjectHiOni, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    if (owner_character->skill_levels[SuikaLevelHiOni] >= 4) {
                        packet[0] = -150.0f;
                        packet[1] = 11.0f;
                        spawn_unparented_related_object(
                            SuikaObjectHiOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[0] = -30.0f;
                        packet[1] = 11.0f;
                        spawn_unparented_related_object(
                            SuikaObjectHiOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                scale_x += static_cast<double>(0.2f);
                scale_y = scale_x;
                if (sequence_time >= 3) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
            case 7:
                scale_x += work_float_0;
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.1f);
                work_float_0 -= static_cast<double>(0.3f);
                if (work_float_0 < 0.05f) work_float_0 = 0.05f;
                if (sequence_time >= 30) {
                    if (color_alpha < 15) {
                        retire();
                        return;
                    }
                    color_alpha -= 15;
                }
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
                break;
            case 3:
                scale_x += work_float_0;
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.2f);
                work_float_0 -= static_cast<double>(0.3f);
                if (work_float_0 < 0.05f) work_float_0 = 0.05f;
                if (sequence_time >= 30) {
                    if (color_alpha < 15) {
                        retire();
                        return;
                    }
                    color_alpha -= 15;
                }
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
                break;
            case 4:
                {
                    rotation_z += work_float_0;
                    work_float_1 += static_cast<double>(0.05f);
                    work_float_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 0) {
                        if (color_alpha < 8) {
                            retire();
                            return;
                        }
                        color_alpha -= 8;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*static_cast<double>(0.2f)+position_y);
                    break;
                }
            case 5:
            case 8:
                scale_x += work_float_0;
                work_float_0 -= static_cast<double>(0.2f);
                if (work_float_0 <= 0.05f) work_float_0 = 0.05f;
                scale_y = work_float_1+scale_y;
                work_float_1 -= static_cast<double>(0.1f);
                if (work_float_1 <= -0.025f) work_float_1 = -0.025f;
                if (sequence_time >= 10) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                    retire();
                    return;
                }
                count_projectile_graze(3);
                count_recoverable_clash(1);
                if (attack_state.remaining_hits <= 0) {
                    float packet[3];
                    for (int count = 4;count != 0;--count) {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = position_y+10.0;
                        double centerX = position_x+10.0;
                        spawn_unparented_related_object(
                            SuikaObjectHiOni, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    retire();
                    return;
                }
                if (sequence_time%10 == 0) {
                    float packet[3] = {
                        RANDOM_FLOAT(360), 0.0f, 7.0f
                    }
                    ;
                    double centerY = position_y+20.0;
                    double centerX = position_x+20.0;
                    spawn_unparented_related_object(
                        SuikaObjectHiOni, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(40))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(40))),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                velocity_y -= 0.5;
                double nextY = static_cast<double>(velocity_y)+position_y;
                if (!(stage_surface_height_at_x(this) >= nextY) || sequence_time < 2) {
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                    break;
                }
                owner_character->dispatch_character_wave_handle(24);
                float packet[3] = {
                    0.0f, 0.0f, 8.0f
                }
                ;
                spawn_unparented_related_object(SuikaObjectHiOni, position_x, position_y,
                                                static_cast<unsigned char>(facing), 1,
                                                packet, 3);
                for (int count = 4;count != 0;--count) {
                    packet[0] = -RANDOM_FLOAT(180);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+5.0);
                    packet[2] = 3.0f;
                    double centerY = position_y+10.0;
                    double centerX = position_x+10.0;
                    spawn_unparented_related_object(
                        SuikaObjectHiOni, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(20))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(20))),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                retire();
                return;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectMelee:
        {
            switch (sequence_index) {
            case 0:
                {
                    if (frame_index <= 15) position_relative_to_owner_offsets(0, 0);
                    if ((owner_character->current_action == FighterAttack6A &&
                         owner_character->sequence_index == 0 &&
                         owner_character->frame_index < 8) ||
                        frame_index >= 16)
                        break;
                    set_sequence_frame(16);
                    return;
                }
            case 1:
                scale_x *= static_cast<double>(0.95f);
                scale_y = scale_x;
                if (sequence_time >= 12) {
                    if (color_alpha >= 12) {
                        color_alpha -= 12;
                        color_green -= 12;
                        color_blue -= 12;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                scale_x += static_cast<double>(0.1f);
                scale_y = scale_x;
                if (sequence_time >= 12) {
                    if (color_alpha >= 12) {
                        color_alpha -= 12;
                        color_green -= 12;
                        color_blue -= 12;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                {
                    if (frame_index <= 15) position_relative_to_owner_offsets(0, 0);
                    if ((owner_character->current_action == FighterAttack6A &&
                         owner_character->sequence_index == 1) ||
                        frame_index >= 16)
                        break;
                    set_sequence_frame(16);
                    return;
                }
            case 4:
                scale_x *= static_cast<double>(0.9f);
                scale_y = scale_x;
                if (sequence_time >= 0) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                        color_green -= 15;
                        color_blue -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                position_relative_to_owner_offsets(0, 0);
                {
                    short action = owner_character->current_action;
                    if (action != FighterAttackAAA && action != FighterAttackAAAA) {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                position_relative_to_owner_offsets(0, 0);
                {
                    short action = owner_character->current_action;
                    if (action != FighterAttack3A && action != FighterDashShotC) {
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
            if (frame_index == 0 && frame_timer == 0 && sequence_time == 0) retire();
            return;
        }
    case SuikaObjectTogakushiyamaNage:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (state_0 == 0) {
                        if (owner_character->current_action == SuikaSpellTogakushiyamaNage) {
                            if (owner_character->sequence_index == 2) {
                                if (owner_character->frame_index == 0) {
                                    position_x = static_cast<float>(static_cast<double>(44*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+127.0);
                                }
                                if (owner_character->frame_index == 1) {
                                    position_x = static_cast<float>(static_cast<double>(47*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+99.0);
                                }
                                if (owner_character->frame_index == 2) {
                                    position_x = static_cast<float>(static_cast<double>(20*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+60.0);
                                }
                                if (owner_character->frame_index == 3) {
                                    position_x = owner_character->position_x-28*facing;
                                    position_y = static_cast<float>(owner_character->position_y+56.0);
                                }
                                if (owner_character->frame_index == 4) {
                                    position_x = owner_character->position_x-54*facing;
                                    position_y = static_cast<float>(owner_character->position_y+100.0);
                                }
                                if (owner_character->frame_index == 5) {
                                    position_x = owner_character->position_x-43*facing;
                                    position_y = static_cast<float>(owner_character->position_y+141.0);
                                }
                                if (owner_character->frame_index == 6) {
                                    position_x = owner_character->position_x-7*facing;
                                    position_y = static_cast<float>(owner_character->position_y+155.0);
                                }
                                if (sequence_time%3 == 0 && owner_character->work_short_0 <= 50) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+80.0);
                                    packet[2] = 1.0f;
                                    spawn_parented_related_object(
                                        SuikaObjectTogakushiyamaNage,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                960.0 * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                960.0 +
                                            position_y),
                                        static_cast<unsigned char>(facing), -1,
                                        packet, 3);
                                }
                            }
                            if (owner_character->sequence_index == 3) {
                                if (owner_character->frame_index == 0) {
                                    position_x = static_cast<float>(static_cast<double>(41*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+127.0);
                                }
                                if (owner_character->frame_index == 1) {
                                    position_x = static_cast<float>(static_cast<double>(80*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+89.0);
                                }
                                if (owner_character->frame_index == 2) {
                                    ignores_time_stop = 0;
                                    state_0 = 1;
                                    owner_character->dispatch_character_wave_handle(51);
                                    float dx =
                                        static_cast<float>((attack_state.opponent->position_x -
                                                            static_cast<double>(position_x)) *
                                                           facing);
                                    float angle = -atan2_degrees(
                                        static_cast<float>(attack_state.opponent->position_y -
                                                           static_cast<double>(position_y) + 100.0),
                                        dx);
                                    spawn_params[SpawnParamHeading] = angle;
                                    if (angle >= 85.0f) spawn_params[SpawnParamHeading] = 85.0f;
                                    if (spawn_params[SpawnParamHeading] <= -35.0f) spawn_params[SpawnParamHeading] = -35.0f;
                                    spawn_params[SpawnParamSpeed] = 50.0f;
                                    set_sequence_frame(1);
                                }
                            }
                        } else state_0 = 2;
                    }
                    if (state_0 == 1) {
                        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                        MOVE();
                        double currentY = position_y;
                        if (stage_surface_height_at_x(this) >= currentY || attack_state.remaining_hits <= 0) {
                            owner_character->publish_battle_layout_scalar(10.0f);
                            owner_character->dispatch_character_wave_handle(52);
                            {
                                retire();
                                return;
                            }
                        }
                    }
                    if (state_0 == 2) {
                        retire();
                        return;
                    }
                    if (advance_frame_and_dispatch()) {
                        retire();
                        return;
                    }
                    return;
                }
                break;
            case 1:
                {
                    if (parent_object) {
                        if (state_0 == 0) {
                            double dySquared = square_float_value(position_y-parent_object->position_y);
                            if (square_float_value(position_x-parent_object->position_x)+dySquared <= 5625.0) {
                                offset_0 = position_x-parent_object->position_x;
                                offset_1 = position_y-parent_object->position_y;
                                state_0 = 1;
                            }
                            if (sequence_time >= 60) {
                                if (color_alpha < 10) {
                                    retire();
                                    return;
                                }
                                color_alpha -= 10;
                            }
                            MOVE();
                        }
                        if (state_0 == 1) {
                            position_x = parent_object->position_x+offset_0;
                            position_y = parent_object->position_y+offset_1;
                        }
                    } else {
                        ignores_time_stop = 0;
                        if (flag_1 == 0) {
                            flag_1 = 1;
                            float speed = static_cast<float>(RANDOM_FLOAT(200)*static_cast<double>(0.1f));
                            velocity_x = static_cast<float>(speed-10.0);
                            velocity_y = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f)+4.0);
                        }
                        velocity_y -= static_cast<double>(0.2f);
                        if (color_alpha < 5) {
                            retire();
                            return;
                        }
                        color_alpha -= 5;
                        position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                        position_y += velocity_y;
                    }
                }
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectKibakuNoJutsu:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                if (owner_character->current_action != SuikaSpellKibakuNoJutsu ||
                    owner_character->sequence_index != 3 || owner_character->frame_index != 2) {
                    retire();
                    return;
                }
                if (color_alpha <= 245) {
                    color_alpha += 10;
                    color_green += 10;
                    color_red += 10;
                } else {
                    color_alpha = 255;
                    color_green = 255;
                    color_red = 255;
                }
                position_relative_to_owner_offsets(0, 0);
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectMissingPower:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                scale_x += static_cast<double>(0.4f);
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectTajikaraNage:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (state_0 == 0) {
                        attack_state.opponent->melee_invulnerable_time = 2;
                        attack_state.opponent->bullet_invulnerable_time = 2;
                        if (owner_character->current_action == SuikaSpellTajikaraNage) {
                            if (owner_character->sequence_index == 4) {
                                if (owner_character->frame_index == 0) {
                                    position_x = static_cast<float>(static_cast<double>(95*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+175.0);
                                }
                                if (owner_character->frame_index == 1) {
                                    position_x = static_cast<float>(static_cast<double>(110*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+75.0);
                                }
                                if (owner_character->frame_index == 2) {
                                    position_x = static_cast<float>(static_cast<double>(60*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+10.0);
                                }
                                if (owner_character->frame_index == 3) {
                                    position_x = owner_character->position_x-10*facing;
                                    position_y = static_cast<float>(owner_character->position_y-30.0);
                                }
                                if (owner_character->frame_index == 4) {
                                    position_x = owner_character->position_x-115*facing;
                                    position_y = static_cast<float>(owner_character->position_y+80.0);
                                }
                                if (owner_character->frame_index == 5) {
                                    position_x = owner_character->position_x-90*facing;
                                    position_y = static_cast<float>(owner_character->position_y+165.0);
                                }
                                if (owner_character->frame_index == 6) {
                                    position_x = owner_character->position_x-15*facing;
                                    position_y = static_cast<float>(owner_character->position_y+210.0);
                                }
                                if (sequence_time%3 == 0 && owner_character->work_short_0 <= 100) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+80.0);
                                    packet[2] = 1.0f;
                                    spawn_parented_related_object(
                                        SuikaObjectTajikaraNage,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                960.0 * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                960.0 +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                            }
                            if (owner_character->sequence_index == 5) {
                                if (owner_character->frame_index == 0) {
                                    position_x = static_cast<float>(static_cast<double>(41*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+127.0);
                                }
                                if (owner_character->frame_index == 1) {
                                    position_x = static_cast<float>(static_cast<double>(80*facing)+owner_character->position_x);
                                    position_y = static_cast<float>(owner_character->position_y+89.0);
                                }
                                if (owner_character->frame_index == 2) {
                                    state_0 = 1;
                                    owner_character->dispatch_character_wave_handle(51);
                                }
                            }
                        } else state_0 = 2;
                    }
                    if (state_0 == 1) {
                        attack_state.opponent->melee_invulnerable_time = 2;
                        attack_state.opponent->bullet_invulnerable_time = 2;
                        position_x = attack_state.opponent->position_x;
                        position_y = static_cast<float>(attack_state.opponent->position_y+100.0);
                        if (attack_state.opponent->current_action != FighterAirHitBlownBackGroundBounce) {
                            if (ownerMode == WEATHER_DRIZZLE && owner_character->weather_seal_time == 0)
                                forward_hit_quantity(6250, 700, 1, 1);
                            else
                                forward_hit_quantity(5000, 700, 1, 1);
                            owner_character->publish_battle_layout_scalar(10.0f);
                            owner_character->dispatch_character_wave_handle(52);
                            {
                                retire();
                                return;
                            }
                        }
                    }
                    if (state_0 == 2) {
                        retire();
                        return;
                    }
                    if (advance_frame_and_dispatch()) {
                        retire();
                        return;
                    }
                    return;
                }
                break;
            case 1:
                {
                    if (parent_object) {
                        if (state_0 == 0) {
                            double dySquared = square_float_value(position_y-parent_object->position_y);
                            if (square_float_value(position_x-parent_object->position_x)+dySquared <= 10000.0) {
                                offset_0 = position_x-parent_object->position_x;
                                offset_1 = position_y-parent_object->position_y;
                                state_0 = 1;
                            }
                            if (sequence_time >= 60) {
                                if (color_alpha < 10) {
                                    retire();
                                    return;
                                }
                                color_alpha -= 10;
                            }
                            MOVE();
                        }
                        if (state_0 == 1) {
                            position_x = parent_object->position_x+offset_0;
                            position_y = parent_object->position_y+offset_1;
                        }
                    } else {
                        ignores_time_stop = 0;
                        if (flag_1 == 0) {
                            flag_1 = 1;
                            float speed = static_cast<float>(RANDOM_FLOAT(200)*static_cast<double>(0.1f));
                            velocity_x = static_cast<float>(speed-10.0);
                            velocity_y = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f)+4.0);
                        }
                        velocity_y -= static_cast<double>(0.2f);
                        if (color_alpha < 5) {
                            retire();
                            return;
                        }
                        color_alpha -= 5;
                        position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                        position_y += velocity_y;
                    }
                }
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectSpiritDrainGrab:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    if (owner_character->current_action != Suika::SPIRIT_DRAIN_GRAB ||
                        owner_character->sequence_index != 3 || owner_character->frame_index != 2) {
                        retire();
                        return;
                    }
                    if (color_alpha <= 245) color_alpha += 10;
                    else color_alpha = 255;
                    position_relative_to_owner_offsets(0, 0);
                }
                break;
            case 1:
                {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                    } else {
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
            return;
        }
    case SuikaStoryObjectMissingPurplePowerA:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                scale_x += static_cast<double>(0.6f);
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 1:
                velocity_y -= 0.5;
                rotation_z = work_float_0+rotation_z;
                if (velocity_y < 0.0f) {
                    double nextY = static_cast<double>(position_y)+velocity_y;
                    if (stage_surface_height_at_x(this) >= nextY) velocity_y *= -0.75;
                }
                if (sequence_time >= delay_0) {
                    if (color_alpha < 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                }
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
                break;
            case 2:
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (color_alpha < 4) {
                        retire();
                        return;
                    }
                    color_alpha -= 4;
                    rotation_z += work_float_0;
                    work_float_0 *= static_cast<double>(0.9f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                    break;
                }
            case 3:
                if (frame_timer == 0) {
                    if (attack_state.remaining_hits <= 0) {
                        attack_state.collision_result = 0;
                        attack_state.remaining_hits = 1;
                    }
                    float packet[3] = {
                        0.0f, 0.0f, 4.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaStoryObjectMissingPurplePowerA, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    for (float index = 0.0f;index < 6.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+(index*60.0-30.0));
                        packet[1] = 30.0f;
                        packet[2] = 2.0f;
                        if (packet[0] < 0.0f || packet[0] > 180.0f) delay_0 = -1; else delay_0 = 1;
                        spawn_unparented_related_object(
                            SuikaStoryObjectMissingPurplePowerA, position_x, position_y, static_cast<unsigned char>(facing),
                            static_cast<signed char>(delay_0),
                            packet, 3);
                    }
                    for (float index = 0.0f;index < 6.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))-120.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+10.0);
                        packet[2] = 1.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectMissingPurplePowerA,
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(300)) +
                                               (static_cast<double>(position_x) - 150.0)),
                            position_y, static_cast<unsigned char>(facing),
                            static_cast<signed char>(delay_0),
                            packet, 3);
                    }
                }
                if (position_x > 1480.0f || position_x < -200.0) {
                    retire();
                    return;
                }
                {
                    double currentY = position_y;
                    if (stage_surface_height_at_x(this) != currentY) {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 4:
                scale_x += static_cast<double>(0.025f);
                scale_y *= static_cast<double>(0.99f);
                if (color_alpha < 6) {
                    retire();
                    return;
                }
                color_alpha -= 6;
                break;
            case 5:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (owner_character->attack_state.health <= 0) {
                    retire();
                    return;
                }
                if (sequence_time%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 6.0f, 0.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaStoryObjectMissingPurplePowerA, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                    packet[2] = 7.0f;
                    spawn_unparented_related_object(SuikaStoryObjectMissingPurplePowerA, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                }
                if (sequence_time >= spawn_params[3]) {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 6:
                scale_x -= static_cast<double>(0.05f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
                break;
            case 7:
                scale_x += static_cast<double>(0.4f);
                scale_y = scale_x;
                if (color_alpha <= 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
                color_blue -= 15;
                color_green -= 15;
                break;
            case 8:
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                work_float_0 *= static_cast<double>(0.995f);
                rotation_z = work_float_0+rotation_z;
                scale_x += static_cast<double>(0.01f);
                scale_y = scale_x;
                if (color_alpha <= 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_blue -= 10;
                color_green -= 10;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectUnshuuMusan:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                count_projectile_graze(0);
                scale_x += static_cast<double>(0.3f);
                scale_y = scale_x;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 1:
                count_recoverable_clash(0);
                turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time >= 300) {
                    retire();
                    return;
                }
                if (sequence_time%2 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    float speed = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f));
                    packet[1] = static_cast<float>(speed+0.5);
                    packet[2] = 2.0f;
                    work_float_0 = static_cast<float>(static_cast<double>(RANDOM_FLOAT(50))+25.0);
                    spawn_unparented_related_object(
                        SuikaObjectUnshuuMusan,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               work_float_0 * static_cast<double>(facing) +
                                           position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                               work_float_0 +
                                           position_y),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                MOVE();
                break;
            case 2:
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                {
                    spawn_params[SpawnParamSpeed] -= static_cast<double>(0.1f);
                    if (spawn_params[SpawnParamSpeed] <= 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                }
                if (flag_0 == 0) {
                    if (color_alpha <= 126) color_alpha += 2;
                    else {
                        color_alpha = 128;
                        flag_0 = 1;
                    }
                }
                if (flag_0 == 1) {
                    if (color_alpha < 5) {
                        retire();
                        return;
                    }
                    color_alpha -= 5;
                }
                MOVE();
                break;
            case 3:
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (color_alpha < 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x*0.25+position_x);
                    position_y = velocity_y+position_y;
                    break;
                }
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectRinkaJutsu:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    rotation_z -= 2.0;
                    count_projectile_graze(0);
                    count_recoverable_clash(5);
                    if (sequence_time%5 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = position_y+100.0;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    velocity_y -= static_cast<double>(0.8f);
                    double nextY = static_cast<double>(velocity_y)+position_y;
                    if (!(stage_surface_height_at_x(this) >= nextY) || sequence_time < 2) {
                        position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                        position_y += velocity_y;
                        break;
                    }
                    owner_character->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 7;
                    do {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                            spawn_unparented_related_object(
                                SuikaObjectRinkaJutsu, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        else
                            spawn_unparented_related_object(
                                SuikaObjectRinkaJutsu, position_x, position_y, static_cast<unsigned char>(facing), -1,
                                packet, 3);
                        count += 60;
                    } while (count < 360);
                    packet[0] = -RANDOM_FLOAT(180);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = position_x+100.0;
                    spawn_unparented_related_object(
                        SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))), position_y,
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[2] = 9.0f;
                    packet[0] = -80.0f;
                    packet[1] = 22.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -100.0f;
                    packet[1] = 22.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -60.0f;
                    packet[1] = 22.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -120.0f;
                    packet[1] = 22.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                scale_x += static_cast<double>(0.2f);
                scale_y = scale_x;
                if (sequence_time >= 3) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
            case 7:
                scale_x += work_float_0;
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.1f);
                work_float_0 -= static_cast<double>(0.3f);
                if (work_float_0 < 0.05f) work_float_0 = 0.05f;
                if (sequence_time >= 30) {
                    if (color_alpha < 15) {
                        retire();
                        return;
                    }
                    color_alpha -= 15;
                }
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
                break;
            case 3:
                scale_x += work_float_0;
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.2f);
                work_float_0 -= static_cast<double>(0.3f);
                if (work_float_0 < 0.05f) work_float_0 = 0.05f;
                if (sequence_time >= 30) {
                    if (color_alpha < 15) {
                        retire();
                        return;
                    }
                    color_alpha -= 15;
                }
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
                break;
            case 4:
                {
                    rotation_z += work_float_0;
                    work_float_1 += static_cast<double>(0.05f);
                    work_float_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 0) {
                        if (color_alpha < 8) {
                            retire();
                            return;
                        }
                        color_alpha -= 8;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*static_cast<double>(0.2f)+position_y);
                    break;
                }
            case 5:
            case 8:
            case 10:
                scale_x += work_float_0;
                work_float_0 -= static_cast<double>(0.2f);
                if (work_float_0 <= 0.05f) work_float_0 = 0.05f;
                scale_y = work_float_1+scale_y;
                work_float_1 -= static_cast<double>(0.1f);
                if (work_float_1 <= -0.025f) work_float_1 = -0.025f;
                if (sequence_time >= 10) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                {
                count_projectile_graze(3);
                count_recoverable_clash(1);
                if (attack_state.remaining_hits <= 0) {
                    float packet[3];
                    for (int count = 4;count != 0;--count) {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = position_y+10.0;
                        double centerX = position_x+10.0;
                        spawn_unparented_related_object(
                            SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    retire();
                    return;
                }
                if (sequence_time%10 == 0) {
                    float packet[3] = {
                        RANDOM_FLOAT(360), 0.0f, 7.0f
                    }
                    ;
                    double centerY = position_y+20.0;
                    double centerX = position_x+20.0;
                    spawn_unparented_related_object(
                        SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(40))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(40))),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                velocity_y -= 0.25;
                double nextY = static_cast<double>(velocity_y)+position_y;
                if (!(stage_surface_height_at_x(this) >= nextY) || sequence_time < 2) {
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                    break;
                }
                owner_character->dispatch_character_wave_handle(24);
                float packet[3] = {
                    0.0f, 0.0f, 8.0f
                }
                ;
                spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                static_cast<unsigned char>(facing), 1,
                                                packet, 3);
                for (int count = 4;count != 0;--count) {
                    packet[0] = -RANDOM_FLOAT(180);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+5.0);
                    packet[2] = 3.0f;
                    double centerY = position_y+10.0;
                    double centerX = position_x+10.0;
                    spawn_unparented_related_object(
                        SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(20))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(20))),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                retire();
                return;
                }
            case 9:
                {
                    rotation_z -= 2.0;
                    count_projectile_graze(0);
                    count_recoverable_clash(5);
                    if (sequence_time%5 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = position_y+100.0;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    velocity_y -= 0.5;
                    double nextY = static_cast<double>(velocity_y)+position_y;
                    if (!(stage_surface_height_at_x(this) >= nextY) || sequence_time < 2) {
                        position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                        position_y += velocity_y;
                        break;
                    }
                    owner_character->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 7;
                    do {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                            spawn_unparented_related_object(
                                SuikaObjectRinkaJutsu, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        else
                            spawn_unparented_related_object(
                                SuikaObjectRinkaJutsu, position_x, position_y, static_cast<unsigned char>(facing), -1,
                                packet, 3);
                        count += 60;
                    } while (count < 360);
                    packet[0] = -RANDOM_FLOAT(180);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = position_x+100.0;
                    spawn_unparented_related_object(
                        SuikaObjectRinkaJutsu, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))), position_y,
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 10.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -70.0f;
                    packet[1] = 10.0f;
                    packet[2] = 6.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -80.0f;
                    packet[1] = 11.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -100.0f;
                    packet[1] = 11.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    packet[0] = -110.0f;
                    packet[1] = 10.0f;
                    spawn_unparented_related_object(SuikaObjectRinkaJutsu, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaObjectOoeyamaMinagoroshi:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    rotation_z += spin_0;
                    spin_0 *= static_cast<double>(0.98f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (color_alpha < 5) {
                        retire();
                        return;
                    }
                    color_alpha -= 5;
                    color_green -= 5;
                    color_blue -= 5;
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                    break;
                }
            case 1:
                scale_x *= static_cast<double>(0.85f);
                scale_y = scale_x;
                if (scale_x < 0.5f) {
                    if (color_alpha < 50) {
                        retire();
                        return;
                    }
                    color_alpha -= 50;
                    color_green -= 50;
                    color_blue -= 50;
                }
                break;
            case 2:
                scale_x += static_cast<double>(0.4f);
                scale_y = scale_x;
                if (scale_x > 2.0f) {
                    if (color_alpha < 20) {
                        retire();
                        return;
                    }
                    color_alpha -= 20;
                    color_green -= 20;
                    color_blue -= 20;
                }
                break;
            case 3:
                if (sequence_time%3 == 0) {
                    float packet[3] = {
                        RANDOM_FLOAT(360), RANDOM_FLOAT(5), 0.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaObjectOoeyamaMinagoroshi, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                }
                if (sequence_time >= 36) {
                    retire();
                    return;
                }
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                }
                MOVE();
                break;
            case 4:
                if (color_alpha < 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_green -= 20;
                color_blue -= 20;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                MOVE();
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaStoryObjectOniDeepBreathA:
        {
            {
                unsigned short entryPhase = static_cast<unsigned short>(sequence_index);
                switch (static_cast<short>(entryPhase)) {
                case 0:
                    rotation_z += 40.0;
                    if (owner_character->attack_state.health <= 0 ||
                        owner_character->current_action != SuikaOniDeepBreathPatternA ||
                        owner_character->sequence_index >= 2)
                        flag_0 = 1;
                    if (flag_0 == 0) {
                        position_x = owner_character->position_x;
                        position_y = static_cast<float>(owner_character->position_y+100.0);
                        if (scale_x < 1.0f) {
                            scale_x += static_cast<double>(0.1f);
                            scale_y = scale_x;
                            if (scale_x >= 1.0f) {
                                scale_x = 1.0f;
                                scale_y = 1.0f;
                                attack_state.remaining_hits = 1;
                            }
                        } else {
                            switch (g_battle_difficulty) {
                            case DifficultyLunatic:
                                if (sequence_time%2 == 0) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathA,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            case DifficultyHard:
                                if (sequence_time%4 == 0) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathA,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            case DifficultyNormal:
                                if (sequence_time%10 == 0) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathA,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            case DifficultyEasy:
                                if (sequence_time%20 == 0) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathA,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            }
                        }
                        count_projectile_graze(0);
                        if (attack_state.collision_result != 0 && ++count_1 >= 15) {
                            count_1 = 0;
                            attack_state.remaining_hits = 1;
                            attack_state.collision_result = 0;
                        }
                        if (sequence_time%10 == 0) {
                            float packet[3] = {
                                0.0f, 0.0f, 1.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                SuikaStoryObjectOniDeepBreathA, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        work_float_0 += static_cast<double>(0.05f);
                        if (work_float_0 > 8.0f) work_float_0 = 8.0f;
                        if (position_x > attack_state.opponent->position_x)
                            owner_character->outgoing_push_x = static_cast<float>(
                                static_cast<double>(attack_state.opponent->facing) * work_float_0 +
                                owner_character->outgoing_push_x);
                        else
                            owner_character->outgoing_push_x = static_cast<float>(
                                owner_character->outgoing_push_x -
                                static_cast<double>(attack_state.opponent->facing) * work_float_0);
                    } else {
                        scale_x -= static_cast<double>(0.1f);
                        scale_y = scale_x;
                        if (scale_x <= 0.0f) {
                            retire();
                            return;
                        }
                    }
                    break;
                case 1:
                    position_x = owner_character->position_x;
                    position_y = static_cast<float>(owner_character->position_y+100.0);
                    rotation_z += 40.0;
                    scale_x -= static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (color_alpha <= 20) {
                        retire();
                        return;
                    }
                    color_alpha -= 20;
                    break;
                case 2:
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                        entryPhase == 0)
                        replace_secondary_animation(990, 15.0f, 5, 1, 2);
                    if (sequence_time >= 60 || attack_state.collision_result != 0 || owner_character->attack_state.health <= 0) {
                        next_sequence_block();
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        return;
                    }
                    {
                        if (owner_character->current_action == SuikaOniDeepBreathPatternA &&
                            owner_character->sequence_index >= 2)
                            flag_0 = 1;
                    }
                    if (flag_0 == 1) {
                        spawn_params[SpawnParamSpeed] *= static_cast<double>(0.98f);
                        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                        if (spawn_params[SpawnParamSpeed] <= 0.1f) {
                            next_sequence_block();
                            velocity_x = 0.0f;
                            velocity_y = 0.0f;
                            return;
                        }
                    }
                    break;
                case 3:
                    scale_x *= static_cast<double>(0.95f);
                    scale_y = scale_x;
                    if (color_alpha < 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                    break;
                }
                MOVE();
                if (advance_frame_and_dispatch()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case SuikaStoryObjectOniDeepBreathB:
        {
            {
                unsigned short entryPhase = static_cast<unsigned short>(sequence_index);
                switch (static_cast<short>(entryPhase)) {
                case 0:
                    rotation_z -= 40.0;
                    if (owner_character->attack_state.health <= 0 ||
                        owner_character->current_action != SuikaOniDeepBreathPatternB ||
                        owner_character->sequence_index >= 2)
                        flag_0 = 1;
                    if (flag_0 == 0) {
                        position_x = owner_character->position_x;
                        position_y = static_cast<float>(owner_character->position_y+100.0);
                        if (scale_x < 1.0f) {
                            scale_x += static_cast<double>(0.1f);
                            scale_y = scale_x;
                            if (scale_x >= 1.0f) {
                                scale_x = 1.0f;
                                scale_y = 1.0f;
                                attack_state.remaining_hits = 1;
                            }
                        } else {
                            switch (g_battle_difficulty) {
                            case DifficultyLunatic:
                                {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathB, position_x, position_y,
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            case DifficultyHard:
                                if (sequence_time%3 == 0) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathB, position_x, position_y,
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            case DifficultyNormal:
                                if (sequence_time%7 == 0) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathB, position_x, position_y,
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            case DifficultyEasy:
                                if (sequence_time%12 == 0) {
                                    float packet[3];
                                    packet[0] = RANDOM_FLOAT(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented_related_object(
                                        SuikaStoryObjectOniDeepBreathB, position_x, position_y,
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                break;
                            }
                        }
                        count_projectile_graze(0);
                        if (attack_state.collision_result != 0 && ++count_1 >= 15) {
                            count_1 = 0;
                            attack_state.remaining_hits = 1;
                            attack_state.collision_result = 0;
                        }
                        if (sequence_time%10 == 0) {
                            float packet[3] = {
                                0.0f, 0.0f, 1.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                SuikaStoryObjectOniDeepBreathB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        work_float_0 += 0.25;
                        if (work_float_0 > 5.0f) work_float_0 = 5.0f;
                        if (position_x > attack_state.opponent->position_x)
                            owner_character->outgoing_push_x = static_cast<float>(
                                owner_character->outgoing_push_x -
                                static_cast<double>(attack_state.opponent->facing) * work_float_0);
                        else
                            owner_character->outgoing_push_x = static_cast<float>(
                                static_cast<double>(attack_state.opponent->facing) * work_float_0 +
                                owner_character->outgoing_push_x);
                    } else {
                        scale_x -= static_cast<double>(0.1f);
                        scale_y = scale_x;
                        if (scale_x <= 0.0f) {
                            retire();
                            return;
                        }
                    }
                    break;
                case 1:
                    position_x = owner_character->position_x;
                    position_y = static_cast<float>(owner_character->position_y+100.0);
                    rotation_z -= 40.0;
                    scale_x += static_cast<double>(0.1f);
                    scale_y = scale_x;
                    if (color_alpha <= 20) {
                        retire();
                        return;
                    }
                    color_alpha -= 20;
                    break;
                case 2:
                    if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                        entryPhase == 0)
                        replace_secondary_animation(990, 15.0f, 5, 1, 2);
                    if (attack_state.collision_result != 0 || owner_character->attack_state.health <= 0) {
                        next_sequence_block();
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        return;
                    }
                    if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 || position_y < -100.0) {
                        retire();
                        return;
                    }
                    break;
                case 3:
                    scale_x *= static_cast<double>(0.95f);
                    scale_y = scale_x;
                    if (color_alpha < 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                    break;
                }
                MOVE();
                if (advance_frame_and_dispatch()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case SuikaStoryObjectActiveJirei:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    rotation_z -= 2.0;
                    if (owner_character->attack_state.health <= 0) {
                        float packet[3];
                        for (int count = 5;count != 0;--count) {
                            packet[0] = -RANDOM_FLOAT(180);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                            packet[2] = 3.0f;
                            double centerX = position_x+100.0;
                            spawn_unparented_related_object(
                                SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                                position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    count_projectile_graze(0);
                    count_recoverable_clash(0);
                    if (sequence_time%10 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = position_y+100.0;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    velocity_y -= static_cast<double>(0.8f);
                    double nextY = static_cast<double>(velocity_y)+position_y;
                    if (!(stage_surface_height_at_x(this) >= nextY) || sequence_time < 2) {
                        position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                        position_y += velocity_y;
                        break;
                    }
                    owner_character->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 4;
                    do {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = position_x+100.0;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                            spawn_unparented_related_object(
                                SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        else
                            spawn_unparented_related_object(
                                SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), -1,
                                packet, 3);
                        count += 60;
                    } while (count < 180);
                    packet[0] = -RANDOM_FLOAT(180);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = position_x+100.0;
                    spawn_unparented_related_object(
                        SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))), position_y,
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 5.0f;
                    spawn_unparented_related_object(SuikaStoryObjectActiveJirei, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 3);
                    if (g_battle_difficulty == DifficultyNormal ||
                        g_battle_difficulty == DifficultyHard ||
                        g_battle_difficulty == DifficultyLunatic) {
                        packet[0] = -50.0f;
                        packet[1] = 12.0f;
                        packet[2] = 6.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[0] = -70.0f;
                        packet[1] = 13.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[0] = -110.0f;
                        packet[1] = 13.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        packet[0] = -130.0f;
                        packet[1] = 12.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                scale_x += static_cast<double>(0.2f);
                scale_y = scale_x;
                if (sequence_time >= 3) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
            case 7:
                scale_x += work_float_0;
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.1f);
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
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
                break;
            case 3:
                scale_x += work_float_0;
                scale_y = scale_x;
                velocity_y -= static_cast<double>(0.2f);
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
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                position_y += velocity_y;
                break;
            case 4:
                {
                    rotation_z += work_float_0;
                    work_float_1 += static_cast<double>(0.05f);
                    work_float_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] -= 0.25;
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 0) {
                        if (color_alpha < 8) {
                            retire();
                            return;
                        }
                        color_alpha -= 8;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*static_cast<double>(0.2f)+position_y);
                    break;
                }
            case 5:
            case 8:
                scale_x += work_float_0;
                work_float_0 -= static_cast<double>(0.2f);
                if (work_float_0 <= 0.05f) work_float_0 = 0.05f;
                scale_y = work_float_1+scale_y;
                work_float_1 -= static_cast<double>(0.1f);
                if (work_float_1 <= -0.025f) work_float_1 = -0.025f;
                if (sequence_time >= 10) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                {
                if (owner_character->attack_state.health <= 0) {
                    float packet[3];
                    for (int count = 3;count != 0;--count) {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = position_y+10.0;
                        double centerX = position_x+10.0;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    retire();
                    return;
                }
                count_projectile_graze(5);
                count_recoverable_clash(1);
                if (attack_state.remaining_hits <= 0) {
                    float packet[3];
                    for (int count = 3;count != 0;--count) {
                        packet[0] = -RANDOM_FLOAT(180);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = position_y+10.0;
                        double centerX = position_x+10.0;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(20))),
                            static_cast<unsigned char>(facing), 1,
                            packet, 3);
                    }
                    retire();
                    return;
                }
                if (sequence_time%10 == 0) {
                    float packet[3] = {
                        RANDOM_FLOAT(360), 0.0f, 7.0f
                    }
                    ;
                    double centerY = position_y+20.0;
                    double centerX = position_x+20.0;
                    spawn_unparented_related_object(
                        SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(40))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(40))),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                velocity_y -= 0.5;
                double nextY = static_cast<double>(velocity_y)+position_y;
                if (!(stage_surface_height_at_x(this) >= nextY) || sequence_time < 2) {
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                    break;
                }
                owner_character->dispatch_character_wave_handle(24);
                float packet[3] = {
                    0.0f, 0.0f, 8.0f
                }
                ;
                spawn_unparented_related_object(SuikaStoryObjectActiveJirei, position_x, position_y,
                                                static_cast<unsigned char>(facing), 1,
                                                packet, 3);
                for (int count = 3;count != 0;--count) {
                    packet[0] = -RANDOM_FLOAT(180);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(3))+5.0);
                    packet[2] = 3.0f;
                    double centerY = position_y+10.0;
                    double centerX = position_x+10.0;
                    spawn_unparented_related_object(
                        SuikaStoryObjectActiveJirei, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(20))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(20))),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                retire();
                return;
                }
            case 9:
                if (owner_character->attack_state.health <= 0 || position_x < -100.0 || position_x > 1380.0f) {
                    retire();
                    return;
                }
                set_velocity_polar(0.0f, spawn_params[SpawnParamSpeed]);
                if (sequence_time%20 == 0) {
                    float packet[3];
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))-95.0);
                        packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+25.0);
                        packet[2] = 0.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        break;
                    case DifficultyHard:
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))-95.0);
                        packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+20.0);
                        packet[2] = 0.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        break;
                    case DifficultyNormal:
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(6))-93.0);
                        packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+15.0);
                        packet[2] = 0.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        break;
                    case DifficultyEasy:
                        packet[0] = -90.0f;
                        packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+10.0);
                        packet[2] = 0.0f;
                        spawn_unparented_related_object(
                            SuikaStoryObjectActiveJirei, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        break;
                    }
                    owner_character->dispatch_character_wave_handle(23);
                    publish_battle_layout_scalar(3.0f);
                }
                position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaStoryObjectMissingPurplePowerB:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    scale_x += static_cast<double>(0.6f);
                    scale_y = scale_x;
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (color_alpha < 4) {
                        retire();
                        return;
                    }
                    color_alpha -= 4;
                    rotation_z += spin_0;
                    spin_0 *= static_cast<double>(0.9f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y = static_cast<float>(velocity_y*0.25+position_y);
                }
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaStoryObjectMissingPurplePowerC:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index == 0) {
                switch (g_battle_difficulty) {
                case DifficultyNormal:
                    turn_heading_toward_related(0.0f, 0.3f, 100.0f);
                    break;
                case DifficultyHard:
                    turn_heading_toward_related(0.0f, 0.6f, 100.0f);
                    break;
                case DifficultyLunatic:
                    turn_heading_toward_related(0.0f, 1.0f, 100.0f);
                    break;
                }
                if (owner_character->attack_state.health <= 0) {
                    retire();
                    return;
                }
                if (sequence_time%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 1.0f, 0.0f
                    }
                    ;
                    spawn_unparented_related_object(SuikaStoryObjectMissingPurplePowerC, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(SuikaStoryObjectMissingPurplePowerC, position_x, position_y,
                                                    static_cast<unsigned char>(facing), 1,
                                                    packet, 4);
                }
                if (sequence_time >= spawn_params[3]) {
                    retire();
                    return;
                }
            }
            if (sequence_index == 1) {
                scale_x -= static_cast<double>(0.05f);
                scale_y = scale_x;
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
                color_blue -= 20;
                color_green -= 20;
            }
            if (sequence_index == 2) {
                scale_x += static_cast<double>(0.4f);
                scale_y = scale_x;
                if (color_alpha <= 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
                color_blue -= 15;
                color_green -= 15;
            }
            if (sequence_index == 3) {
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.95f);
                angle_0 *= static_cast<double>(0.995f);
                rotation_z = angle_0+rotation_z;
                scale_x += static_cast<double>(0.01f);
                scale_y = scale_x;
                if (color_alpha <= 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_blue -= 10;
                color_green -= 10;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (sequence_index == 4) {
                count_projectile_graze(5);
                if (attack_state.collision_result != 0) {
                    next_sequence_block();
                    velocity_x = 0.0f;
                    velocity_y = 1.0f;
                }
            }
            if (sequence_index == 5) {
                scale_x *= static_cast<double>(0.92f);
                scale_y = scale_x;
                if (color_alpha <= 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_blue -= 10;
                color_green -= 10;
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
            return;
        }
    case SuikaStoryObjectMouMouMeiMu:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    rotation_z += spin_0;
                    work_float_1 += static_cast<double>(0.1f);
                    spin_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] = static_cast<float>(static_cast<double>(0.95f)*spawn_params[SpawnParamSpeed]);
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 5) {
                        if (color_alpha < 3) {
                            retire();
                            return;
                        }
                        color_alpha -= 3;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                    break;
                }
            case 1:
                if (work_short_0 == 0) {
                    if (color_alpha <= 220) color_alpha += 35;
                    else {
                        color_alpha = 255;
                        work_short_0 = 1;
                    }
                }
                if (work_short_0 >= 1) {
                    if (color_alpha < 4) {
                        retire();
                        return;
                    }
                    color_alpha -= 4;
                }
                scale_x -= static_cast<double>(0.005f);
                scale_y = scale_x;
                rotation_z += spin_0;
                spin_0 *= static_cast<double>(0.98f);
                scale_x += static_cast<double>(0.005f);
                scale_y = scale_x;
                break;
            case 2:
                {
                    rotation_z += spin_0;
                    work_float_1 += static_cast<double>(0.1f);
                    spin_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] = static_cast<float>(static_cast<double>(0.95f)*spawn_params[SpawnParamSpeed]);
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 5) {
                        if (color_alpha < 3) {
                            retire();
                            return;
                        }
                        color_alpha -= 3;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                    break;
                }
            case 3:
                if (sequence_time%3 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(7))+3.0);
                    packet[2] = 2.0f;
                    spawn_unparented_related_object(
                        SuikaStoryObjectMouMouMeiMu,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               (packet[1] * 5.0) +
                                           position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                               (packet[1] * 5.0) +
                                           position_y),
                        static_cast<unsigned char>(facing), 1,
                        packet, 3);
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] *= static_cast<double>(0.96f);
                if (sequence_time >= 45) {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 4:
                if (work_short_0 <= 1 && owner_character->attack_state.health <= 0) {
                    scale_x *= 2.0;
                    scale_y = static_cast<float>(2.0*scale_y);
                    work_short_0 = 2;
                    color_alpha = 255;
                    attack_state.remaining_hits = 0;
                }
                if (work_short_0 == 0) {
                    scale_x -= static_cast<double>(0.02f);
                    scale_y = scale_x;
                    if (color_alpha >= 252) {
                        color_alpha = 255;
                        work_short_0 = 1;
                        attack_state.remaining_hits = 1;
                    } else color_alpha += 3;
                }
                if (work_short_0 == 1) {
                    spawn_params[SpawnParamSpeed] = 0.1f;
                    turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    if (attack_state.collision_result != 0) {
                        scale_x *= 2.0;
                        scale_y *= 2.0;
                        work_short_0 = 2;
                        attack_state.remaining_hits = 0;
                    }
                    ++count_1;
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        if (count_1 >= 300) {
                            work_short_0 = 2;
                            scale_x *= 2.0;
                            scale_y = static_cast<float>(2.0*scale_y);
                            attack_state.remaining_hits = 0;
                        }
                        break;
                    case DifficultyHard:
                        if (count_1 >= 240) {
                            work_short_0 = 2;
                            scale_x *= 2.0;
                            scale_y = static_cast<float>(2.0*scale_y);
                            attack_state.remaining_hits = 0;
                        }
                        break;
                    case DifficultyNormal:
                        if (count_1 >= 180) {
                            work_short_0 = 2;
                            scale_x *= 2.0;
                            scale_y = static_cast<float>(2.0*scale_y);
                            attack_state.remaining_hits = 0;
                        }
                        break;
                    case DifficultyEasy:
                        if (count_1 >= 120) {
                            work_short_0 = 2;
                            scale_x *= 2.0;
                            scale_y = static_cast<float>(2.0*scale_y);
                            attack_state.remaining_hits = 0;
                        }
                        break;
                    }
                }
                if (work_short_0 == 2) {
                    scale_x *= static_cast<double>(0.9f);
                    scale_y = scale_x;
                    if (color_alpha < 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                }
                MOVE();
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case SuikaStoryObjectMillionOni:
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
                        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1460.0 || position_y < -100.0) {
                            retire();
                            return;
                        }
                        rotation_z += 40.0;
                        if (state_0 == 0) {
                            if (owner_character->attack_state.health <= 0) {
                                state_0 = 1;
                                return;
                            }
                            if (sequence_time%4 == 0) {
                                float packet[4] = {
                                    0.0f, 0.0f, 5.0f, 1.0f
                                }
                                ;
                                spawn_unparented_related_object(
                                    SuikaStoryObjectMillionOni,
                                    static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_x -
                                                       50.0),
                                    static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + position_y -
                                                       50.0),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 4);
                            }
                            count_projectile_graze(0);
                            count_recoverable_clash(0);
                            if (attack_state.collision_result != 0 && ++count_1 >= 10) {
                                count_1 = 0;
                                attack_state.remaining_hits = 1;
                                attack_state.collision_result = 0;
                            }
                            double currentY = position_y;
                            if (!(stage_surface_height_at_x(this) >= currentY || position_x < 0.0f || position_x > 1280.0f)) break;
                            owner_character->publish_battle_layout_scalar(4.0f);
                            owner_character->dispatch_character_wave_handle(12);
                            float packet[4] = {
                                0.0f, 0.0f, 14.0f, 90.0f
                            }
                            ;
                            if (g_battle_difficulty == DifficultyNormal) packet[3] = 150.0f;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 15.0f;
                            packet[3] = 1.0f;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 16.0f;
                            packet[3] = 1.0f;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 4.0f;
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+(index*60.0-20.0));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+10.0);
                                spawn_unparented_related_object(
                                    SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing),
                                    1, packet, 4);
                            }
                            {
                                retire();
                                return;
                            }
                        } else {
                            attack_state.remaining_hits = 0;
                            if (color_alpha >= 6) {
                                scale_x *= static_cast<double>(0.99f);
                                scale_y = scale_x;
                                color_alpha -= 6;
                                color_green -= 5;
                                color_blue -= 5;
                            } else {
                                retire();
                                return;
                            }
                            break;
                        }
                    }
                case 1:
                    {
                        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1460.0 || position_y < -100.0) {
                            retire();
                            return;
                        }
                        rotation_z += 40.0;
                        if (state_0 == 0) {
                            if (owner_character->attack_state.health <= 0) {
                                state_0 = 1;
                                return;
                            }
                            if (sequence_time%4 == 0) {
                                float packet[4] = {
                                    0.0f, 0.0f, 5.0f, 1.0f
                                }
                                ;
                                spawn_unparented_related_object(
                                    SuikaStoryObjectMillionOni,
                                    static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_x -
                                                       100.0),
                                    static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + position_y -
                                                       100.0),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 4);
                            }
                            count_projectile_graze(0);
                            count_recoverable_clash(0);
                            if (attack_state.collision_result != 0 && ++count_1 >= 10) {
                                count_1 = 0;
                                attack_state.remaining_hits = 1;
                                attack_state.collision_result = 0;
                            }
                            double currentY = position_y;
                            if (!(stage_surface_height_at_x(this) >= currentY || position_x < 0.0f || position_x > 1280.0f)) break;
                            owner_character->publish_battle_layout_scalar(4.0f);
                            owner_character->dispatch_character_wave_handle(12);
                            float packet[4] = {
                                0.0f, 0.0f, 14.0f, 180.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 15.0f;
                            packet[3] = 1.0f;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 16.0f;
                            packet[3] = 1.0f;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 4.0f;
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+(index*60.0-20.0));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+10.0);
                                spawn_unparented_related_object(
                                    SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing),
                                    1, packet, 4);
                            }
                            {
                                retire();
                                return;
                            }
                        } else {
                            attack_state.remaining_hits = 0;
                            if (color_alpha >= 6) {
                                scale_x *= static_cast<double>(0.99f);
                                scale_y = scale_x;
                                color_alpha -= 6;
                                color_green -= 5;
                                color_blue -= 5;
                            } else {
                                retire();
                                return;
                            }
                            break;
                        }
                    }
                case 2:
                    {
                        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1460.0 || position_y < -100.0) {
                            retire();
                            return;
                        }
                        rotation_z += 40.0;
                        if (state_0 == 0) {
                            if (owner_character->attack_state.health <= 0) {
                                state_0 = 1;
                                return;
                            }
                            if (sequence_time%4 == 0) {
                                float packet[4] = {
                                    0.0f, 0.0f, 5.0f, 1.0f
                                }
                                ;
                                spawn_unparented_related_object(
                                    SuikaStoryObjectMillionOni,
                                    static_cast<float>(static_cast<double>(RANDOM_FLOAT(300)) + position_x -
                                                       150.0),
                                    static_cast<float>(static_cast<double>(RANDOM_FLOAT(300)) + position_y -
                                                       150.0),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 4);
                            }
                            count_projectile_graze(0);
                            count_recoverable_clash(0);
                            if (attack_state.collision_result != 0 && ++count_1 >= 10) {
                                count_1 = 0;
                                attack_state.remaining_hits = 1;
                                attack_state.collision_result = 0;
                            }
                            double currentY = position_y;
                            if (!(stage_surface_height_at_x(this) >= currentY || position_x < 0.0f || position_x > 1280.0f)) break;
                            owner_character->publish_battle_layout_scalar(4.0f);
                            owner_character->dispatch_character_wave_handle(12);
                            float packet[4] = {
                                0.0f, 0.0f, 14.0f, 210.0f
                            }
                            ;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 15.0f;
                            packet[3] = 1.0f;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 16.0f;
                            packet[3] = 1.0f;
                            spawn_unparented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 4);
                            packet[2] = 4.0f;
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+(index*60.0-20.0));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+10.0);
                                spawn_unparented_related_object(
                                    SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing),
                                    1, packet, 4);
                            }
                            {
                                retire();
                                return;
                            }
                        } else {
                            attack_state.remaining_hits = 0;
                            if (color_alpha >= 6) {
                                scale_x *= static_cast<double>(0.99f);
                                scale_y = scale_x;
                                color_alpha -= 6;
                                color_green -= 5;
                                color_blue -= 5;
                            } else {
                                retire();
                                return;
                            }
                            break;
                        }
                    }
                case 3:
                    scale_x += static_cast<double>(0.4f);
                    scale_y = scale_x;
                    if (color_alpha <= 15) {
                        retire();
                        return;
                    }
                    color_alpha -= 15;
                    color_blue -= 15;
                    color_green -= 15;
                    break;
                case 4:
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.85f);
                    work_float_0 *= static_cast<double>(0.995f);
                    rotation_z = work_float_0+rotation_z;
                    scale_x += static_cast<double>(0.01f);
                    scale_y = scale_x;
                    if (color_alpha <= 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    break;
                case 5:
                    spawn_params[SpawnParamSpeed] *= static_cast<double>(0.85f);
                    work_float_0 *= static_cast<double>(0.995f);
                    rotation_z = work_float_0+rotation_z;
                    scale_x += static_cast<double>(0.01f);
                    scale_y = scale_x;
                    if (color_alpha <= 10) {
                        retire();
                        return;
                    }
                    color_alpha -= 10;
                    color_blue -= 10;
                    color_green -= 10;
                    velocity_y -= static_cast<double>(0.1f);
                    break;
                case 6:
                    {
                        spawn_params[SpawnParamSpeed] -= 0.25;
                        if (spawn_params[SpawnParamSpeed] <= 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                        if (spawn_params[SpawnParamSpeed] <= 6.0f) {
                            if (color_green >= 15) {
                                color_green -= 15;
                                color_blue -= 15;
                            } else {
                                color_green = 0;
                                color_blue = 0;
                                if (color_alpha < 15) {
                                    retire();
                                    return;
                                }
                                color_alpha -= 15;
                            }
                        }
                        break;
                    }
                case 7:
                    {
                        if (owner_character->attack_state.health <= 0 || owner_character->current_action != SuikaMillionOniFollowUp) {
                            retire();
                            return;
                        }
                        scale_x += static_cast<double>(0.005f);
                        scale_y = scale_x;
                        position_x = owner_character->position_x-10*owner_character->facing;
                        position_y = static_cast<float>(owner_character->position_y+250.0);
                        if (sequence_time%2 == 0) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(200))+50.0);
                            packet[2] = 10.0f;
                            spawn_parented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case DifficultyEasy:
                            if (sequence_time%4 == 0) {
                                float packet[3];
                                for (float index = 0.0f;index < 3.0f;index += 1.0) {
                                    packet[0] = static_cast<float>(index*120.0+work_float_0);
                                    packet[1] = 30.0f;
                                    packet[2] = 17.0f;
                                    spawn_parented_related_object(
                                        SuikaStoryObjectMillionOni,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                work_float_0 += 3.0;
                            }
                            break;
                        case DifficultyNormal:
                            if (sequence_time%4 == 0) {
                                float packet[3];
                                for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                    packet[0] = static_cast<float>(index*90.0+work_float_0);
                                    packet[1] = 30.0f;
                                    packet[2] = 17.0f;
                                    spawn_parented_related_object(
                                        SuikaStoryObjectMillionOni,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) * static_cast<double>(facing) +
                                            position_x),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(
                                                static_cast<float>(180.0 - packet[0])) *
                                                (packet[1] * 60.0) +
                                            position_y),
                                        static_cast<unsigned char>(facing), 1,
                                        packet, 3);
                                }
                                work_float_0 += 3.0;
                            }
                            break;
                        }
                        if (sequence_time%8 == 0) {
                            float packet[3] = {
                                RANDOM_FLOAT(360), 15.0f, 11.0f
                            }
                            ;
                            spawn_parented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        if (owner_character->sequence_index != 2 || owner_character->frame_index < 1) break;
                        float packet[3];
                        packet[1] = 7.0f;
                        packet[2] = 0.0f;
                        float dx = static_cast<float>((attack_state.opponent->position_x-static_cast<double>(position_x))*facing);
                        packet[0] = -atan2_degrees(static_cast<float>(attack_state.opponent->position_y+100.0-position_y), dx);
                        spawn_unparented_related_object(
                            SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        owner_character->dispatch_character_wave_handle(17);
                        {
                            retire();
                            return;
                        }
                    }
                case 8:
                    {
                        if (owner_character->attack_state.health <= 0 || owner_character->current_action != SuikaMillionOniFollowUp) {
                            retire();
                            return;
                        }
                        scale_x += static_cast<double>(0.005f);
                        scale_y = scale_x;
                        position_x = owner_character->position_x-10*owner_character->facing;
                        position_y = static_cast<float>(owner_character->position_y+250.0);
                        if (sequence_time%2 == 0) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(300))+200.0);
                            packet[2] = 10.0f;
                            spawn_parented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        if (sequence_time%4 == 0) {
                            float packet[3];
                            for (float index = 0.0f;index < 5.0f;index += 1.0) {
                                packet[0] = static_cast<float>(index*72.0+work_float_0);
                                packet[1] = 30.0f;
                                packet[2] = 17.0f;
                                spawn_parented_related_object(
                                    SuikaStoryObjectMillionOni,
                                    static_cast<float>(lookup_orientation_cosine_quantized_abs(
                                                           static_cast<float>(180.0 - packet[0])) *
                                                           (packet[1] * 60.0) *
                                                           static_cast<double>(facing) +
                                                       position_x),
                                    static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                           static_cast<float>(180.0 - packet[0])) *
                                                           (packet[1] * 60.0) +
                                                       position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            work_float_0 += 3.0;
                        }
                        if (sequence_time%8 == 0) {
                            float packet[3] = {
                                RANDOM_FLOAT(360), 15.0f, 11.0f
                            }
                            ;
                            spawn_parented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        if (owner_character->sequence_index != 2 || owner_character->frame_index < 1) break;
                        float packet[3];
                        packet[1] = 8.5f;
                        packet[2] = 1.0f;
                        float dx = static_cast<float>((attack_state.opponent->position_x-static_cast<double>(position_x))*facing);
                        packet[0] = -atan2_degrees(static_cast<float>(attack_state.opponent->position_y+100.0-position_y), dx);
                        spawn_unparented_related_object(
                            SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        owner_character->dispatch_character_wave_handle(17);
                        {
                            retire();
                            return;
                        }
                    }
                case 9:
                    {
                        if (owner_character->attack_state.health <= 0 || owner_character->current_action != SuikaMillionOniFollowUp) {
                            retire();
                            return;
                        }
                        scale_x += static_cast<double>(0.005f);
                        scale_y = scale_x;
                        position_x = owner_character->position_x-10*owner_character->facing;
                        position_y = static_cast<float>(owner_character->position_y+250.0);
                        if (sequence_time%2 == 0) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(200))+50.0);
                            packet[2] = 10.0f;
                            spawn_parented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        if (sequence_time%4 == 0) {
                            float packet[3];
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(index*60.0+work_float_0);
                                packet[1] = 30.0f;
                                packet[2] = 17.0f;
                                spawn_parented_related_object(
                                    SuikaStoryObjectMillionOni,
                                    static_cast<float>(lookup_orientation_cosine_quantized_abs(
                                                           static_cast<float>(180.0 - packet[0])) *
                                                           (packet[1] * 60.0) *
                                                           static_cast<double>(facing) +
                                                       position_x),
                                    static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                           static_cast<float>(180.0 - packet[0])) *
                                                           (packet[1] * 60.0) +
                                                       position_y),
                                    static_cast<unsigned char>(facing), 1,
                                    packet, 3);
                            }
                            work_float_0 += 3.0;
                        }
                        if (sequence_time%8 == 0) {
                            float packet[3] = {
                                RANDOM_FLOAT(360), 15.0f, 11.0f
                            }
                            ;
                            spawn_parented_related_object(
                                SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                                packet, 3);
                        }
                        if (owner_character->sequence_index != 2 || owner_character->frame_index < 1) break;
                        float packet[3];
                        packet[1] = 10.0f;
                        packet[2] = 2.0f;
                        float dx = static_cast<float>((attack_state.opponent->position_x-static_cast<double>(position_x))*facing);
                        packet[0] = -atan2_degrees(static_cast<float>(attack_state.opponent->position_y+100.0-position_y), dx);
                        spawn_unparented_related_object(
                            SuikaStoryObjectMillionOni, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            packet, 3);
                        owner_character->dispatch_character_wave_handle(17);
                        {
                            retire();
                            return;
                        }
                    }
                case 10:
                    {
                        if (!parent_object) {
                            retire();
                            return;
                        }
                        spawn_params[SpawnParamSpeed] *= static_cast<double>(0.9f);
                        double x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]);
                        spawn_params = spawn_params;
                        position_x = static_cast<float>(x*spawn_params[SpawnParamSpeed]+parent_object->position_x);
                        position_y = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                                spawn_params[SpawnParamSpeed] +
                            parent_object->position_y);
                        if (color_green >= 20) {
                            color_green -= 20;
                            color_blue -= 20;
                        } else {
                            if (color_alpha >= 20) {
                                color_alpha -= 20;
                            } else {
                                retire();
                                return;
                            }
                        }
                        break;
                    }
                case 11:
                    {
                        if (!parent_object) {
                            retire();
                            return;
                        }
                        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                        work_float_0 = static_cast<float>(static_cast<double>(facing)*velocity_x+work_float_0);
                        offset_1 += velocity_y;
                        position_x = parent_object->position_x+work_float_0;
                        position_y = parent_object->position_y+offset_1;
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        scale_x += static_cast<double>(0.1f);
                        if (color_green >= 30) {
                            color_green -= 30;
                            color_blue -= 30;
                        } else {
                            if (color_alpha >= 20) {
                                color_alpha -= 20;
                            } else {
                                retire();
                                return;
                            }
                        }
                        break;
                    }
                case 12:
                    scale_x -= static_cast<double>(0.05f);
                    scale_y = scale_x;
                    if (color_green >= 128) {
                        color_green += 128;
                        color_blue += 128;
                    } else {
                        color_green = 0;
                        color_blue = 0;
                        if (color_alpha < 80) {
                            retire();
                            return;
                        }
                        color_alpha -= 80;
                    }
                    break;
                case 13:
                    scale_x += 0.5;
                    scale_y = scale_x;
                    if (color_green >= 30) {
                        color_green -= 30;
                        color_blue -= 30;
                    } else {
                        color_green = 0;
                        color_blue = 0;
                        if (color_alpha < 30) {
                            retire();
                            return;
                        }
                        color_alpha -= 30;
                    }
                    break;
                case 14:
                    if (owner_character->attack_state.health <= 0) state_0 = 1;
                    if (state_0 == 0) {
                        if (velocity_y > 0.0f) velocity_y = 0.0f;
                        scale_x = static_cast<float>(work_float_0+static_cast<double>(0.005f)+scale_x);
                        scale_y = scale_x;
                        work_float_0 *= static_cast<double>(0.85f);
                        publish_bounds_descriptor(static_cast<int>(-130.0 * scale_x),
                                                  static_cast<int>(130.0 * scale_y),
                                                  static_cast<int>(scale_x * 130.0),
                                                  static_cast<int>(scale_y * -130.0), 0, 0, 0);
                        count_projectile_graze(0);
                        count_recoverable_clash(0);
                        if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                            count_1 = 0;
                            attack_state.collision_result = 0;
                            attack_state.remaining_hits = 1;
                        }
                        if (sequence_time >= spawn_params[3]) state_0 = 1;
                    } else {
                        attack_state.remaining_hits = 0;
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
                case 15:
                    scale_x += 0.75;
                    scale_y = scale_x;
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_green -= 10;
                        color_blue -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                case 16:
                    if (state_0 == 0) {
                        scale_x += work_float_0;
                        scale_y = scale_x;
                        work_float_0 *= static_cast<double>(0.9f);
                        if (color_alpha >= 245) color_alpha += 10;
                        else {
                            color_alpha = 255;
                            state_0 = 1;
                        }
                    } else {
                        scale_x += static_cast<double>(0.005f);
                        scale_y = scale_x;
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 17:
                    if (state_0 == 0) {
                        if (collision != 0 || owner_character->attack_state.health <= 0 || !parent_object || sequence_time >= 55) {
                            state_0 = 1;
                            scale_x += scale_x;
                            scale_y = scale_x;
                            velocity_x = 0.0f;
                            velocity_y = 0.0f;
                            attack_state.remaining_hits = 0;
                        }
                    } else {
                        scale_x *= static_cast<double>(0.9f);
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
                    break;
                case 18:
                    rotation_z -= 20.0;
                    if (state_0 == 0) {
                        if (owner_character->attack_state.health <= 0 ||
                            owner_character->current_action != SuikaMillionOniFollowUp)
                            state_0 = 2;
                        scale_x += static_cast<double>(0.1f);
                        if (scale_x >= 1.0f) scale_x = 1.0f;
                        scale_y = scale_x;
                        position_x = owner_character->position_x-10*owner_character->facing;
                        position_y = static_cast<float>(owner_character->position_y+250.0);
                        if (owner_character->sequence_index == 2 && owner_character->frame_index >= 1) state_0 = 1;
                    }
                    if (state_0 == 1) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (state_0 == 2) {
                        scale_x += static_cast<double>(0.1f);
                        scale_y = scale_x;
                        if (color_alpha >= 5) {
                            color_alpha -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
                MOVE();
                if (advance_frame_and_dispatch()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case FighterObjectParticle:
        {
            update_ping_pong_motion_and_periodic_spawn();
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case FighterObjectGuardBarrier:
        {
            rotation_z += 5.0;
            if (sequence_index == 0) {
                if (owner_character->current_action > FighterCrouchingGuardFirst - 1 && owner_character->current_action < FighterAirGuard) {
                    position_x = static_cast<float>(static_cast<double>(57*facing)+owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y+60.0);
                }
                if (owner_character->current_action > FighterHitReactionLast &&
                    owner_character->current_action < FighterCrouchingGuardFirst) {
                    position_x = static_cast<float>(static_cast<double>(57*facing)+owner_character->position_x);
                    position_y = static_cast<float>(owner_character->position_y+94.0);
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
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    case FighterObjectStoryCarrier:
        {
            if (attack_state.collision_result == th105::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0:
                {
                    rotation_z += spin_0;
                    work_float_1 += static_cast<double>(0.1f);
                    spin_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] = static_cast<float>(static_cast<double>(0.95f)*spawn_params[SpawnParamSpeed]);
                    if (spawn_params[SpawnParamSpeed] < 1.0f) spawn_params[SpawnParamSpeed] = 1.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 5) {
                        if (color_alpha < 3) {
                            retire();
                            return;
                        }
                        color_alpha -= 3;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                }
                break;
            case 1:
                {
                    rotation_z += spin_0;
                    work_float_1 += static_cast<double>(0.1f);
                    spin_0 *= static_cast<double>(0.95f);
                    scale_x += static_cast<double>(0.005f);
                    scale_y = scale_x;
                    spawn_params[SpawnParamSpeed] = static_cast<float>(static_cast<double>(0.95f)*spawn_params[SpawnParamSpeed]);
                    if (spawn_params[SpawnParamSpeed] < 0.0f) spawn_params[SpawnParamSpeed] = 0.0f;
                    set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                    velocity_y = work_float_1+velocity_y;
                    if (sequence_time >= 2) {
                        if (color_alpha < 12) {
                            retire();
                            return;
                        }
                        color_alpha -= 12;
                    }
                    position_x = static_cast<float>(static_cast<double>(facing)*velocity_x+position_x);
                    position_y += velocity_y;
                }
                break;
            }
            if (advance_frame_and_dispatch()) {
                retire();
                return;
            }
            return;
        }
    default:
        advance_frame_and_dispatch();
        return;
    }
}

namespace th105 {
}
