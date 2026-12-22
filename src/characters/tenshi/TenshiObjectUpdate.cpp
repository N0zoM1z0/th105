// Canonical exact JP1.06a 0x0064CD50 TenshiObject slot +0x28 action-state update root.
// Evidence: docs/TENSHI_OBJECT_UPDATE_2026_10_25.md.

#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "TenshiObjectUpdate.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/BattleCamera.hpp"

#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/CharacterObjectManager.hpp"
#include "characters/tenshi/TenshiActions.hpp"

using namespace th105;

namespace th105 {

#define AS_DOUBLE(v) static_cast<double>(v)
#define RANDOM_FLOAT(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed])
#define STEP() do { position_x += facing * velocity_x; position_y += velocity_y; } while (0)
#define SCALE(v) scale_y = scale_x = static_cast<float>(v)
#define FADE(t, d) do { if (color_alpha >= (t)) color_alpha -= (d); else { retire(); return; } } while (0)
#define FADEGT(t, d) do { if (color_alpha > (t)) color_alpha -= (d); else { retire(); return; } } while (0)
#define ENTRY(n) (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == (n))
#define OUTSIDE(xh, xl, yh, yl) (position_x > (xh) || position_x < (xl) || position_y > (yh) || position_y < (yl))
#define PACKET(p, a, b, c) do { (p)[0] = (a); (p)[1] = (b); (p)[2] = (c); } while (0)
#define SPAWN(a, l, p)                                                       \
    spawn_unparented_related_object((a), position_x, position_y,             \
                                    static_cast<unsigned char>(facing), (l), \
                                    p, 3)

} // namespace th105

void TenshiObject::update_action()
{
    float fill_x;
    float tenkei_kishou_no_ken_params[3], tenkei_kishou_no_ken_params_2[3], senyuu_kouraku_no_ken_params[3], story_sky_stone_params[3], senyuu_kouraku_no_ken_params_2[3], story_scarlet_weather_rhapsody_params[3], hisou_hi_hisou_no_ken_params[3], scarlet_weather_rhapsody_params[3], finale_intro_effect_params[3], story_scarlet_weather_rhapsody_params_2[3], finale_intro_effect_params_2[3],
        story_earth_calming_stone_params[3], story_scarlet_weather_rhapsody_params_3[3], hisou_no_ikou_params[3], story_scarlet_weather_rhapsody_params_4[3], tenkei_kishou_no_ken_params_3[3], story_scarlet_weather_rhapsody_params_5[3], story_scarlet_weather_rhapsody_params_6[3], scarlet_weather_rhapsody_params_2[3], story_scarlet_weather_rhapsody_params_7[4], punishment_pillar_params[3],
        story_scarlet_weather_rhapsody_params_8[3], punishment_pillar_params_2[3], story_earth_calming_stone_params_2[3], punishment_pillar_params_3[3], punishment_pillar_params_4[3], punishment_pillar_params_5[3], punishment_pillar_params_6[3], punishment_pillar_params_7[3], punishment_pillar_params_8[3], story_scarlet_weather_rhapsody_params_9[5],
        skill_orbiter_params[3], skill_orbiter_params_2[3], tenkei_kishou_no_ken_params_4[3], story_sky_stone_params_2[3], skill_orbiter_params_3[3], shot_c_params[3], story_scarlet_weather_rhapsody_params_burst[3], story_earth_calming_stone_params_3[3], story_earth_calming_stone_params_4[3], story_world_overlook_params[3],
        story_scarlet_weather_rhapsody_params_orbit_end[4], heaven_earth_press_params[3], hisou_no_ikou_params_2[3], heaven_earth_press_params_2[3], kanameishi_press_params[3], shot_c_params_2[4], hisou_hi_hisou_no_ken_params_2[3], senyuu_kouraku_no_ken_params_3[3], fujou_dojou_no_ken_params[3], senyuu_kouraku_no_ken_params_4[3],
        kongi_no_ken_params[3], heaven_earth_press_params_3[3];
    switch (current_action) {
    case TenshiObjectShotB:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 4)) {
                retire();
                return;
            }
            MOVE();
            rotation_z = spawn_params[SpawnParamHeading];
            if (attack_state.collision_result != 0) {
                next_sequence_block();
                float vx = RANDOM_FLOAT(50)*AS_DOUBLE(0.1f);
                velocity_x = -vx-2.0;
                float vy = RANDOM_FLOAT(50)*AS_DOUBLE(0.1f);
                velocity_y = vy+4.0;
                return;
            }
            STEP();
            break;
        case 1:
            velocity_y -= AS_DOUBLE(0.4f);
            rotation_z += 12.0;
            FADEGT(10, 10);
            STEP();
            break;
        case 2:
            SCALE(scale_x-AS_DOUBLE(0.005f));
            if (frame_index >= 1) {
                FADEGT(20, 20);
                color_red -= 20;
                color_green -= 20;
            }
            break;
        case 3:
            angle_0 += 6.0;
            if (angle_0 > 90.0f) angle_0 = 90;
            SCALE((lookup_orientation_cosine_quantized_abs(angle_0)*AS_DOUBLE(0.2f)+AS_DOUBLE(0.01f))+scale_x);
            FADEGT(10, 10);
            color_red -= 10;
            color_green -= 10;
            break;
        case 4:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                retire();
                return;
            }
            MOVE();
            spawn_params[SpawnParamSpeed] += 2.0;
            if (spawn_params[SpawnParamSpeed] >= 17.5f) spawn_params[SpawnParamSpeed] = 17.5f;
            rotation_z = spawn_params[SpawnParamHeading];
            if (attack_state.collision_result != 0) {
                count_projectile_graze(15);
                if (attack_state.remaining_hits > 0) {
                    spawn_params[SpawnParamSpeed] = 3;
                    if (count_0 >= 5) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                        if (attack_state.remaining_hits <= 3) {
                            short frame = frame_index;
                            next_sequence_block();
                            set_sequence_frame(frame);
                            return;
                        }
                    }
                    ++count_0;
                } else {
                    if (color_alpha >= 10) {
                        spawn_params[SpawnParamSpeed] = 1;
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            STEP();
            break;
        case 5:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                retire();
                return;
            }
            MOVE();
            spawn_params[SpawnParamSpeed] += 2.0;
            if (spawn_params[SpawnParamSpeed] >= 17.5f) spawn_params[SpawnParamSpeed] = 17.5f;
            rotation_z = spawn_params[SpawnParamHeading];
            if (attack_state.collision_result != 0) {
                count_projectile_graze(15);
                if (attack_state.remaining_hits > 0) {
                    spawn_params[SpawnParamSpeed] = 3;
                    if (count_0 >= 5) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                    ++count_0;
                } else {
                    if (color_alpha >= 10) {
                        spawn_params[SpawnParamSpeed] = 1;
                        color_alpha -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            STEP();
            break;
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1260.0f || position_y < -200.0) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectShotC:
        switch (sequence_index) {
        case 0:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            count_projectile_graze(5);
            if (attack_state.remaining_hits <= 0) {
                PACKET(shot_c_params, 0, 0, 1);
                SPAWN(TenshiObjectShotC, 1, shot_c_params);
                shot_c_params[2] = 2;
                SPAWN(TenshiObjectShotC, 1, shot_c_params);
                shot_c_params[2] = 3;
                for (int count = 0; count < 6; ++count) {
                    shot_c_params[0] = RANDOM_FLOAT(360);
                    shot_c_params[1] = RANDOM_FLOAT(10)+5.0;
                    SPAWN(TenshiObjectShotC, 1, shot_c_params);
                }
                {
                    retire();
                    return;
                }
            }
            if (position_x < -100.0 || position_x > 1380.0f || position_y > 960.0 || position_y < -200.0) {
                retire();
                return;
            }
            break;
        case 1:
            SCALE(scale_x+AS_DOUBLE(0.1f));
            FADE(15, 15);
            color_green -= 15;
            color_blue -= 15;
            break;
        case 2:
            SCALE(scale_x*AS_DOUBLE(0.85f));
            FADE(15, 15);
            color_green -= 15;
            color_blue -= 15;
            break;
        case 3:
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
            MOVE();
            if (sequence_time >= 20) {
                FADE(10, 10);
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 4:
            if (state_0 == 0) {
                short owner_action = owner_character->current_action;
                if (owner_action != FighterShotC && owner_action != FighterShot6C &&
                    owner_action != FighterAirShotC && owner_action != FighterAirShot6C) {
                    state_0 = 2;
                    return;
                }
                MOVE();
                spawn_params[SpawnParamSpeed] -= 3.0;
                if (spawn_params[SpawnParamSpeed] < 0.0) {
                    spawn_params[SpawnParamSpeed] = 0;
                    state_0 = 1;
                    for (float n = 0; n < 10.0f; n += 1.0) {
                        shot_c_params_2[3] = n*36.0+18.0;
                        shot_c_params_2[0] = lookup_orientation_sine_quantized_abs(shot_c_params_2[3])*10.0;
                        double c = lookup_orientation_cosine_quantized_abs(shot_c_params_2[3]);
                        shot_c_params_2[1] = c+c+20.0;
                        shot_c_params_2[2] = 0;
                        if (!(shot_c_params_2[3] <= 90.0f) && !(shot_c_params_2[3] >= 270.0f)) {
                            spawn_unparented_related_object(
                                TenshiObjectShotC,
                                (lookup_orientation_cosine_quantized_abs(-shot_c_params_2[3]) * 20.0) *
                                        facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-shot_c_params_2[3]) * 45.0 + position_y,
                                static_cast<unsigned char>(facing), 1,
                                shot_c_params_2,
                                3);
                        } else {
                            spawn_unparented_related_object(
                                TenshiObjectShotC,
                                (lookup_orientation_cosine_quantized_abs(-shot_c_params_2[3]) * 20.0) *
                                        facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-shot_c_params_2[3]) * 45.0 + position_y,
                                static_cast<unsigned char>(facing), -1,
                                shot_c_params_2,
                                3);
                        }
                        shot_c_params_2[2] = 2;
                        if (!(shot_c_params_2[3] <= 90.0f) && !(shot_c_params_2[3] >= 270.0f)) {
                            spawn_unparented_related_object(
                                TenshiObjectShotC,
                                (lookup_orientation_cosine_quantized_abs(-shot_c_params_2[3]) * 20.0) *
                                        facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-shot_c_params_2[3]) * 45.0 + position_y,
                                static_cast<unsigned char>(facing), 1,
                                shot_c_params_2,
                                3);
                        } else {
                            spawn_unparented_related_object(
                                TenshiObjectShotC,
                                (lookup_orientation_cosine_quantized_abs(-shot_c_params_2[3]) * 20.0) *
                                        facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-shot_c_params_2[3]) * 45.0 + position_y,
                                static_cast<unsigned char>(facing), -1,
                                shot_c_params_2,
                                3);
                        }
                    }
                    owner_character->dispatch_character_wave_handle(1);
                    return;
                }
                offset_0 += facing*velocity_x;
                offset_1 += velocity_y;
                position_x = owner_character->position_x+offset_0;
                position_y = owner_character->position_y+offset_1;
            }
            if (state_0 == 1) {
                short owner_action = owner_character->current_action;
                if (owner_action != FighterShotC && owner_action != FighterShot6C &&
                    owner_action != FighterAirShotC && owner_action != FighterAirShot6C) {
                    state_0 = 2;
                    return;
                }
                position_x = owner_character->position_x+offset_0;
                position_y = owner_character->position_y+offset_1;
                velocity_y = velocity_x = 0;
                if ((owner_character->current_action == FighterShotC ||
                     owner_character->current_action == FighterShot6C ||
                     owner_character->current_action == FighterAirShotC ||
                     owner_character->current_action == FighterAirShot6C) &&
                    owner_character->sequence_index == 3)
                    state_0 = 2;
            }
            if (state_0 == 2) {
                velocity_y = velocity_x = 0;
                FADE(10, 10);
            }
            break;
        }
        STEP();
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectKongiNoKen:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            {
                MOVE();
                signed char level = owner_character->skill_levels[TenshiLevelKongiNoKen];
                int limit = 20;
                if (level >= 2) limit = 25;
                if (level >= 4) limit = 35;
                if (sequence_time >= limit) {
                    retire();
                    return;
                }
                if (sequence_time%5 == 0) {
                    PACKET(kongi_no_ken_params, RANDOM_FLOAT(20)-75.0, 20, 1);
                    double surface = stage_surface_height_at_x(this);
                    spawn_unparented_related_object(TenshiObjectKongiNoKen, RANDOM_FLOAT(40) + position_x,
                                                    (surface - RANDOM_FLOAT(50)) - 25.0,
                                                    static_cast<unsigned char>(facing), 1,
                                                    kongi_no_ken_params,
                                                    3);
                    owner_character->dispatch_character_wave_handle(10);
                    kongi_no_ken_params[2] = 6;
                    spawn_unparented_related_object(TenshiObjectKongiNoKen, position_x,
                                                    stage_surface_height_at_x(this),
                                                    static_cast<unsigned char>(facing), 1,
                                                    kongi_no_ken_params,
                                                    3);
                    kongi_no_ken_params[1] = 20;
                    kongi_no_ken_params[2] = 5;
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        kongi_no_ken_params[0] = RANDOM_FLOAT(360);
                        if (kongi_no_ken_params[0] >= 0.0 && kongi_no_ken_params[0] <= 180.0f)
                            spawn_unparented_related_object(
                                TenshiObjectKongiNoKen, position_x, stage_surface_height_at_x(this),
                                static_cast<unsigned char>(facing), 1,
                                kongi_no_ken_params,
                                3);
                        else
                            spawn_unparented_related_object(
                                TenshiObjectKongiNoKen, position_x, stage_surface_height_at_x(this),
                                static_cast<unsigned char>(facing), -1,
                                kongi_no_ken_params,
                                3);
                    }
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        PACKET(kongi_no_ken_params, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(10)+8.0, RANDOM_FLOAT(3)+2.0);
                        spawn_unparented_related_object(
                            TenshiObjectKongiNoKen, position_x, stage_surface_height_at_x(this),
                            static_cast<unsigned char>(facing), -1,
                            kongi_no_ken_params,
                            3);
                    }
                }
                STEP();
                break;
            }
        case 1:
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            velocity_y -= 3.0;
            velocity_x -= 0.5;
            if (velocity_x < 0.25f) velocity_x = 0.25f;
            if (velocity_y < -0.25f) velocity_y = -0.25f;
            if (sequence_time >= 20) {
                if (color_alpha >= 5) color_alpha -= 5;
                else retire();
            }
            STEP();
            break;
        case 2:
        case 3:
        case 4:
            rotation_z += spin_1;
            velocity_y -= 0.25;
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*0.25;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (sequence_time >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) {
            retire();
            return;
        }
        return;
    case TenshiObjectSixQuakes:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 2:
        case 3:
        case 4:
            rotation_z += spin_1;
            velocity_y -= 0.25;
            if (velocity_y < 0.0) {
                if (position_y <= stage_surface_height_at_x(this)) velocity_y *= -0.75;
            }
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*0.25;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (sequence_time >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectPunishmentPillar:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            {
                aux_sprite->position_x = position_x;
                aux_sprite->position_y = stage_surface_height_at_x(this);
                velocity_y -= 0.5;
                if (position_y <= stage_surface_height_at_x(this)) {
                    position_y = stage_surface_height_at_x(this);
                    velocity_y = velocity_x = 0;
                    select_sequence(5);
                    punishment_pillar_params_4[1] = 20;
                    punishment_pillar_params_4[2] = 4;
                    for (float n = 0; n < 8.0f; n += 1.0) {
                        punishment_pillar_params_4[0] = n*45.0+RANDOM_FLOAT(30);
                        if (punishment_pillar_params_4[0] >= 0.0 && punishment_pillar_params_4[0] <= 180.0f)
                            spawn_unparented_related_object(
                                TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                static_cast<unsigned char>(facing), 1,
                                punishment_pillar_params_4,
                                3);
                        else
                            spawn_unparented_related_object(
                                TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                static_cast<unsigned char>(facing), -1,
                                punishment_pillar_params_4,
                                3);
                    }
                    publish_battle_layout_scalar(10);
                    owner_character->dispatch_character_wave_handle(12);
                    return;
                }
                STEP();
                break;
            }
        case 1:
        case 2:
        case 3:
            rotation_z += spin_1;
            velocity_y -= 0.5;
            if (sequence_time >= 15) FADE(10, 10);
            STEP();
            break;
        case 4:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*0.25;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 5:
        case 6:
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            if (((owner_character->current_action == TenshiSkillPunishmentPillar ||
                  owner_character->current_action == TenshiSkillPunishmentPillar + SkillStrong) &&
                 owner_character->sequence_index == 0 && owner_character->frame_index == 0) ||
                sequence_time >= owner_character->skill_levels[TenshiLevelPunishmentPillar] * 20 + 90) {
                select_sequence(7);
                return;
            }
            STEP();
            break;
        case 7:
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            velocity_y = -1;
            FADE(10, 10);
            STEP();
            break;
        }
        if (position_x > 1380.0f || position_x < -100.0) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case Tenshi::SKILL_ORBITER:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case Tenshi::ORBITER_ATTACHED:
            {
            if (owner_character->orbiter_window_ticks <= 0 ||
                attack_state.opponent->attack_state.health <= 0 ||
                emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0))
                flag_0 = 1;
            spawn_params[SpawnParamHeading] -= 3.0;
            if (flag_0 == 0) {
                if (color_alpha <= 245)
                    color_alpha += 10;
                else {
                    attack_state.remaining_hits = 1;
                    color_alpha = 255;
                }
                if (attack_state.collision_result != 0)
                    attack_state.collision_result = 0;
                position_x =
                    (lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed]) *
                        facing +
                    owner_character->position_x;
                position_y = ((lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                   spawn_params[SpawnParamSpeed] * work_float_0 +
                               100.0) -
                              spin_1) +
                             owner_character->position_y;
                if (static_cast<int>(spawn_params[SpawnParamHeading]) % 360 >= -180)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                spin_1 *= AS_DOUBLE(0.95f);
                if (spin_1 <= 0.01f)
                    spin_1 = 0;
                if (owner_character->orbiter_release_command == Tenshi::ORBITER_RELEASE_AIMED) {
                    facing = static_cast<unsigned char>(owner_character->facing);
                    owner_character->orbiter_release_command = Tenshi::ORBITER_HOLD;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    select_sequence(Tenshi::ORBITER_AIMED_SHOT);
                    float direction =
                        -atan2_degrees((attack_state.opponent->position_y + 100.0) - position_y,
                                       facing * (attack_state.opponent->position_x - position_x));
                    spawn_params[SpawnParamHeading] = direction;
                    if (spawn_params[SpawnParamHeading] >= 45.0f)
                        spawn_params[SpawnParamHeading] = 45;
                    if (spawn_params[SpawnParamHeading] <= -45.0f)
                        spawn_params[SpawnParamHeading] = -45;
                    spawn_params[SpawnParamSpeed] = 15;
                    color_alpha = 255;
                    draw_layer = 1;
                    --owner_character->held_orbiter_count;
                    return;
                }
                if (owner_character->orbiter_release_command == Tenshi::ORBITER_RELEASE_GROUP) {
                    facing = static_cast<unsigned char>(owner_character->facing);
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    select_sequence(Tenshi::ORBITER_TRAVELING_ORBIT);
                    spin_1 = 1;
                    work_float_2 = owner_character->position_x;
                    work_float_3 = owner_character->position_y + 100.0;
                    color_alpha = 255;
                    draw_layer = 1;
                    --owner_character->held_orbiter_count;
                    return;
                }
                } else {
                    owner_character->held_orbiter_count = 0;
                    for (int count = 0; count < 3; ++count) {
                        PACKET(skill_orbiter_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 3);
                        SPAWN(Tenshi::SKILL_ORBITER, 1, skill_orbiter_params_3);
                    }
                    for (int count = 0; count < 4; ++count) {
                        PACKET(skill_orbiter_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 4);
                        SPAWN(Tenshi::SKILL_ORBITER, 1, skill_orbiter_params_3);
                    }
                    retire();
                    return;
                }
                break;
            }
        case Tenshi::ORBITER_AIMED_SHOT:
            {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                    retire();
                    return;
                }
                count_projectile_graze(0);
                if (attack_state.collision_result != 0) {
                    for (int count = 0; count < 3; ++count) {
                        PACKET(skill_orbiter_params, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 3);
                        SPAWN(Tenshi::SKILL_ORBITER, 1, skill_orbiter_params);
                    }
                    for (int count = 0; count < 4; ++count) {
                        PACKET(skill_orbiter_params, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 4);
                        SPAWN(Tenshi::SKILL_ORBITER, 1, skill_orbiter_params);
                    }
                    {
                        retire();
                        return;
                    }
                }
                MOVE();
                STEP();
                if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
                    retire();
                    return;
                }
                break;
            }
        case Tenshi::ORBITER_TRAVELING_ORBIT:
            {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                    retire();
                    return;
                }
                spawn_params[SpawnParamHeading] -= 10.0;
                count_projectile_graze(0);
                if (attack_state.collision_result != 0) {
                    for (int count = 0; count < 3; ++count) {
                        PACKET(skill_orbiter_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 3);
                        SPAWN(Tenshi::SKILL_ORBITER, 1, skill_orbiter_params_2);
                    }
                    for (int count = 0; count < 4; ++count) {
                        PACKET(skill_orbiter_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 4);
                        SPAWN(Tenshi::SKILL_ORBITER, 1, skill_orbiter_params_2);
                    }
                    {
                        retire();
                        return;
                    }
                }
                set_velocity_polar(0, 5);
                work_float_2 += facing*velocity_x;
                work_float_3 += velocity_y;
                spin_1 *= AS_DOUBLE(0.9f);
                work_float_0 = (1.0-spin_1)*0.75+0.25;
                position_x = (lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading])*spawn_params[SpawnParamSpeed])*facing+work_float_2;
                position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading])*spawn_params[SpawnParamSpeed]*work_float_0+work_float_3;
                if (OUTSIDE(1580.0f, -300.0f, 1200.0f, -300.0f)) {
                    retire();
                    return;
                }
                break;
            }
        case 3:
        case 4:
            rotation_z += spin_1;
            velocity_y -= 0.25;
            if (velocity_y < 0.0) {
                if (position_y <= stage_surface_height_at_x(this)) velocity_y *= -0.75;
            }
            FADE(10, 10);
            STEP();
            break;
        }
        if (advance_frame_and_dispatch()) {
            retire();
            return;
        }
        return;
    case TenshiObjectHisouNoIkou:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 4:
            if (parent_object != 0) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->frame_index >= 2) {
                    SCALE(scale_x*AS_DOUBLE(0.98f));
                    if (scale_x <= 0.5f) {
                        if (color_alpha < 15) {
                            retire();
                            return;
                        }
                        color_green -= 15;
                        color_blue -= 15;
                        color_alpha -= 15;
                    }
                } else {
                    if (sequence_time%20 == 0) {
                        PACKET(hisou_no_ikou_params, rotation_z, 0, 2);
                        spawn_parented_related_object(TenshiObjectHisouNoIkou, position_x, position_y,
                                                      static_cast<unsigned char>(facing),
                                                      static_cast<unsigned char>(draw_layer),
                                                      hisou_no_ikou_params,
                                                      3);
                    }
                }
            } else {
                SCALE(scale_x*AS_DOUBLE(0.9f));
                if (scale_x <= AS_DOUBLE(0.1f)) {
                    retire();
                    return;
                }
            }
            break;
        case 1:
        case 5:
            if (parent_object != 0) {
                position_x = parent_object->position_x+offset_0;
                position_y = parent_object->position_y+offset_1;
                if (frame_index == 0) {
                    work_float_2 += AS_DOUBLE(0.1f);
                    scale_y = work_float_2*scale_3;
                    if (work_float_2 >= 1.0) {
                        work_float_2 = 1;
                        scale_y = scale_3;
                        next_sequence_frame();
                        attack_state.remaining_hits = 1;
                        return;
                    }
                }
                if (frame_index == 1) count_projectile_graze(0);
            } else {
                if (frame_index < 2) {
                    set_sequence_frame(2);
                    attack_state.remaining_hits = 0;
                }
            }
            if (frame_index == 2) {
                if (color_green >= 15) {
                    color_green -= 15;
                    color_blue -= 15;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    FADE(20, 20);
                }
                scale_y *= AS_DOUBLE(0.95f);
                if (scale_y <= 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (parent_object != 0) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            SCALE(scale_x+AS_DOUBLE(0.1f));
            if (color_green >= 15) {
                color_green -= 15;
                color_blue -= 15;
            } else {
                color_green = 0;
                color_blue = 0;
                FADE(20, 20);
            }
            break;
        case 3:
            if (state_0 == 0) {
                if (owner_character->current_action != TenshiSkillHisouNoIkou &&
                    owner_character->current_action != TenshiSkillHisouNoIkou + SkillStrong) {
                    emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5);
                    state_0 = 2;
                    return;
                }
                MOVE();
                spawn_params[SpawnParamSpeed] -= 3.0;
                if (spawn_params[SpawnParamSpeed] < 0.0) {
                    spawn_params[SpawnParamSpeed] = 0;
                    state_0 = 1;
                    return;
                }
                offset_0 += facing*velocity_x;
                offset_1 += velocity_y;
                position_x = owner_character->position_x+offset_0;
                position_y = owner_character->position_y+offset_1;
            }
            if (state_0 == 1) {
                if (owner_character->current_action != TenshiSkillHisouNoIkou &&
                    owner_character->current_action != TenshiSkillHisouNoIkou + SkillStrong) {
                    emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5);
                    state_0 = 2;
                    return;
                }
                position_x = owner_character->position_x+offset_0;
                position_y = owner_character->position_y+offset_1;
                if (sequence_time%2 == 0 && work_float_2 < 180.0f) {
                    PACKET(hisou_no_ikou_params_2, lookup_orientation_sine_quantized_abs(work_float_2)*(-3.0), 0, 1);
                    if (owner_character->skill_levels[TenshiLevelHisouNoIkou] >= 4) hisou_no_ikou_params_2[2] = 5;
                    if (work_float_2 <= 90.0f) {
                        spawn_parented_related_object(
                            TenshiObjectHisouNoIkou,
                            (lookup_orientation_cosine_quantized_abs(work_float_2) * 20.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(work_float_2) * 60.0 + position_y,
                            static_cast<unsigned char>(facing), -1,
                            hisou_no_ikou_params_2,
                            3);
                    } else {
                        spawn_parented_related_object(
                            TenshiObjectHisouNoIkou,
                            (lookup_orientation_cosine_quantized_abs(work_float_2) * 20.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(work_float_2) * 60.0 + position_y,
                            static_cast<unsigned char>(facing), 1,
                            hisou_no_ikou_params_2,
                            3);
                    }
                    PACKET(hisou_no_ikou_params_2, lookup_orientation_sine_quantized_abs(work_float_2+180.0)*(-3.0), 0, 1);
                    if (owner_character->skill_levels[TenshiLevelHisouNoIkou] >= 4) hisou_no_ikou_params_2[2] = 5;
                    if (work_float_2 <= -90.0f || work_float_2 >= 90.0f) {
                        spawn_parented_related_object(
                            TenshiObjectHisouNoIkou,
                            (lookup_orientation_cosine_quantized_abs(work_float_2 + 180.0) * 20.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(work_float_2 + 180.0) * 60.0 +
                                position_y,
                            static_cast<unsigned char>(facing), -1,
                            hisou_no_ikou_params_2,
                            3);
                    } else {
                        spawn_parented_related_object(
                            TenshiObjectHisouNoIkou,
                            (lookup_orientation_cosine_quantized_abs(work_float_2 + 180.0) * 20.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(work_float_2 + 180.0) * 60.0 +
                                position_y,
                            static_cast<unsigned char>(facing), 1,
                            hisou_no_ikou_params_2,
                            3);
                    }
                    work_float_2 += 12.0;
                    owner_character->dispatch_character_wave_handle(13);
                }
            }
            if (state_0 == 2) FADE(10, 10);
            break;
        }
        if (advance_frame_and_dispatch()) {
            retire();
            return;
        }
        return;
    case TenshiObjectHeavenEarthPress:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 1:
            {
            if (owner_character->current_action < TenshiSkillHeavenEarthPress ||
                owner_character->current_action > TenshiSkillHeavenEarthPress + 4) {
                emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5);
                for (int count = 0; count < 4; ++count) {
                    PACKET(heaven_earth_press_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(10) + 4.0, 4);
                    SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params_2);
                }
                for (int count = 0; count < 5; ++count) {
                    PACKET(heaven_earth_press_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(10) + 4.0, 5);
                    SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params_2);
                }
                for (int count = 0; count < 6; ++count) {
                    PACKET(heaven_earth_press_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(10) + 4.0, 6);
                    SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params_2);
                }
                {
                    retire();
                    return;
                }
            }
                if (color_alpha <= 235) color_alpha += 20;
                else color_alpha = 255;
                if (owner_character->sequence_index <= 1) {
                    position_x = owner_character->position_x;
                    { double t = work_float_0; work_float_0 = static_cast<float>(t + spin_1); }
                    spin_1 *= AS_DOUBLE(0.85f);
                    if (spin_1 < 2.0f) spin_1 = 2;
                    position_y = (work_float_0+100.0)*spawn_params[SpawnParamSpeed]+(owner_character->position_y+100.0);
                }
                if (owner_character->sequence_index == 2) {
                    work_float_0 = owner_character->position_x;
                    float delta = position_y-(owner_character->position_y+100.0);
                    spin_1 = static_cast<float>(fabs(delta));
                    color_alpha = 255;
                    if (spawn_params[SpawnParamSpeed] == 1.0) {
                        select_sequence(2);
                        angle_2 = -90;
                    } else {
                        select_sequence(3);
                        angle_2 = 90;
                    }
                    return;
                }
                break;
            }
        case 2:
        case 3:
            {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                    for (int count = 0; count < 4; ++count) {
                        PACKET(heaven_earth_press_params, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 4);
                        SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params);
                    }
                    for (int count = 0; count < 5; ++count) {
                        PACKET(heaven_earth_press_params, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 5);
                        SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params);
                    }
                    for (int count = 0; count < 6; ++count) {
                        PACKET(heaven_earth_press_params, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 6);
                        SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params);
                    }
                    {
                        retire();
                        return;
                    }
                }
                position_x = (lookup_orientation_cosine_quantized_abs(-angle_2)*spin_1)*facing+owner_character->position_x;
                position_y = lookup_orientation_sine_quantized_abs(-angle_2)*spin_1+(owner_character->position_y+100.0);
                float delta = (owner_character->position_y+100.0)-position_y;
                if (fabs(delta) <= 50.0) {
                    for (int count = 0; count < 4; ++count) {
                        PACKET(heaven_earth_press_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 4);
                        SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params_3);
                    }
                    for (int count = 0; count < 5; ++count) {
                        PACKET(heaven_earth_press_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 5);
                        SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params_3);
                    }
                    for (int count = 0; count < 6; ++count) {
                        PACKET(heaven_earth_press_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 6);
                        SPAWN(TenshiObjectHeavenEarthPress, 1, heaven_earth_press_params_3);
                    }
                    if (spawn_params[SpawnParamSpeed] == 1.0) {
                        owner_character->publish_battle_layout_scalar(10);
                        owner_character->dispatch_character_wave_handle(15);
                        for (int count = 0; count < 8; ++count) {
                            PACKET(heaven_earth_press_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(10)+4.0, 8);
                            spawn_unparented_related_object(
                                TenshiObjectHeavenEarthPress, position_x, owner_character->position_y + 100.0,
                                static_cast<unsigned char>(facing), 1,
                                heaven_earth_press_params_3,
                                3);
                        }
                        heaven_earth_press_params_3[2] = 7;
                        spawn_unparented_related_object(
                            TenshiObjectHeavenEarthPress, position_x, owner_character->position_y + 100.0,
                            static_cast<unsigned char>(facing), 1,
                            heaven_earth_press_params_3,
                            3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                count_projectile_graze(0);
                angle_2 *= 0.75;
                break;
            }
        case 4:
        case 5:
        case 6:
            rotation_z += spin_1;
            velocity_y -= 0.25;
            if (velocity_y < 0.0) {
                if (position_y <= stage_surface_height_at_x(this)) velocity_y *= -0.75;
            }
            FADE(10, 10);
            STEP();
            break;
        case 7:
            SCALE(scale_x+AS_DOUBLE(0.4f));
            FADE(10, 10);
            break;
        case 8:
            MOVE();
            FADE(15, 15);
            scale_y *= AS_DOUBLE(0.9f);
            scale_x += AS_DOUBLE(0.1f);
            STEP();
            break;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectHisouNoKenA:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.98f);
            MOVE();
            SCALE(scale_x+AS_DOUBLE(0.005f));
            FADE(8, 8);
            STEP();
            return;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectHisouNoKenB:
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != FighterAirAttack6A) {
                retire();
                return;
            }
            if (owner_character->attack_state.hit_stop == 0) {
                angle_0 += 15.0;
                if (angle_0 >= 360.0f) angle_0 = 0;
            }
            if (!(angle_0 >= 0.0) || !(angle_0 <= 180.0f)) draw_layer = 1;
            else draw_layer = -1;
            if (owner_character->frame_index >= 7) {
                scale_x *= AS_DOUBLE(0.85f);
                scale_y += AS_DOUBLE(0.1f);
                if (scale_x < AS_DOUBLE(0.05f)) {
                    retire();
                    return;
                }
            } else {
                position_x = (lookup_orientation_cosine_quantized_abs(angle_0)*spawn_params[SpawnParamSpeed])*facing+owner_character->position_x;
                double y = lookup_orientation_sine_quantized_abs(angle_0)*(spawn_params[SpawnParamSpeed]*0.5)+(owner_character->position_y+100.0);
                position_y = lookup_orientation_cosine_quantized_abs(angle_0)*spawn_params[SpawnParamSpeed]*0.25+y;
            }
            break;
        case 1:
        case 3:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*AS_DOUBLE(0.15f);
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 2:
            if (flag_0 == 0) {
                if (angle_0 != 0.0) {
                    angle_0 *= AS_DOUBLE(0.85f);
                    if (angle_0 <= 0.01f) angle_0 = 0;
                }
                SCALE(1.0-angle_0);
                if (owner_character->current_action ==
                        TenshiSkillHeavenEarthPress + SkillAirborne ||
                    owner_character->current_action ==
                        TenshiSkillHeavenEarthPress + SkillAirborneStrong) {
                    position_relative_to_owner_offsets(0, 0);
                    if (owner_character->sequence_index == 3 && owner_character->frame_index >= 2) flag_0 = 1;
                } else if (owner_character->current_action == FighterAirShotC ||
                           owner_character->current_action == FighterAirShot6C) {
                    position_relative_to_owner_offsets(0, 0);
                    if (owner_character->sequence_index == 3 && owner_character->frame_index >= 2) flag_0 = 1;
                } else if (owner_character->current_action == FighterAirShotB ||
                           owner_character->current_action == FighterAirShot2B) {
                    position_relative_to_owner_offsets(0, 0);
                    if (owner_character->sequence_index == 0 && owner_character->frame_index >= 15) flag_0 = 1;
                } else
                    flag_0 = 1;
            } else {
                scale_x += AS_DOUBLE(0.1f);
                scale_y *= AS_DOUBLE(0.95f);
                FADEGT(10, 10);
            }
            break;
        }
        if (owner_character->attack_state.hit_stop != 0) return;
        if (advance_frame_and_dispatch()) retire();
        if (ENTRY(1)) retire();
        return;
    case TenshiObjectFujouDojouNoKen:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            {
                MOVE();
                if (sequence_time >= 80) {
                    retire();
                    return;
                }
                if (sequence_time%20 == 0) {
                    PACKET(fujou_dojou_no_ken_params, RANDOM_FLOAT(20)-75.0, 20, 1);
                    double surface = stage_surface_height_at_x(this);
                    spawn_unparented_related_object(TenshiObjectFujouDojouNoKen, RANDOM_FLOAT(10) + position_x,
                                                    (surface - RANDOM_FLOAT(50)) - 25.0,
                                                    static_cast<unsigned char>(facing), 1,
                                                    fujou_dojou_no_ken_params,
                                                    3);
                    owner_character->dispatch_character_wave_handle(10);
                    fujou_dojou_no_ken_params[2] = 6;
                    spawn_unparented_related_object(
                        TenshiObjectFujouDojouNoKen, static_cast<float>(facing * 100) + position_x,
                        stage_surface_height_at_x(this), static_cast<unsigned char>(facing), 1,
                        fujou_dojou_no_ken_params,
                        3);
                    fujou_dojou_no_ken_params[1] = 20;
                    fujou_dojou_no_ken_params[2] = 5;
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        fujou_dojou_no_ken_params[0] = RANDOM_FLOAT(360);
                        if (fujou_dojou_no_ken_params[0] >= 0.0 && fujou_dojou_no_ken_params[0] <= 180.0f)
                            spawn_unparented_related_object(
                                TenshiObjectFujouDojouNoKen, position_x, stage_surface_height_at_x(this),
                                static_cast<unsigned char>(facing), 1,
                                fujou_dojou_no_ken_params,
                                3);
                        else
                            spawn_unparented_related_object(
                                TenshiObjectFujouDojouNoKen, position_x, stage_surface_height_at_x(this),
                                static_cast<unsigned char>(facing), -1,
                                fujou_dojou_no_ken_params,
                                3);
                    }
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        PACKET(fujou_dojou_no_ken_params, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(10)+8.0, RANDOM_FLOAT(3)+2.0);
                        spawn_unparented_related_object(
                            TenshiObjectFujouDojouNoKen, position_x, stage_surface_height_at_x(this),
                            static_cast<unsigned char>(facing), -1,
                            fujou_dojou_no_ken_params,
                            3);
                    }
                }
                STEP();
                break;
            }
        case 1:
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            velocity_y -= 3.0;
            velocity_x -= 0.5;
            if (velocity_x < 0.25f) velocity_x = 0.25f;
            if (velocity_y < -0.25f) velocity_y = -0.25f;
            if (sequence_time >= 20) {
                if (color_alpha >= 5) color_alpha -= 5;
                else retire();
            }
            STEP();
            break;
        case 2:
        case 3:
        case 4:
            rotation_z += spin_1;
            velocity_y -= 0.25;
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*0.25;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (sequence_time >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) {
            retire();
            return;
        }
        return;
    case TenshiObjectHisouHiHisouNoKen:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            SCALE(scale_x-AS_DOUBLE(0.005f));
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.85f);
            FADE(5, 5);
            color_green -= 5;
            color_blue -= 5;
            if (spawn_params[SpawnParamSpeed] <= AS_DOUBLE(0.1f)) spawn_params[SpawnParamSpeed] = 0;
            if (sequence_time == 5) {
                if (spawn_params[SpawnParamSpeed] != 0.0) {
                    PACKET(hisou_hi_hisou_no_ken_params, 0, spawn_params[SpawnParamSpeed], 0);
                    spawn_unparented_related_object(
                        TenshiObjectHisouHiHisouNoKen, position_x, position_y, 1, 1,
                        hisou_hi_hisou_no_ken_params,
                        3);
                } else {
                    PACKET(hisou_hi_hisou_no_ken_params_2, 0, 0, 1);
                    spawn_unparented_related_object(TenshiObjectHisouHiHisouNoKen, position_x, position_y, 1, 1,
                                                    hisou_hi_hisou_no_ken_params_2,
                                                    3);
                    hisou_hi_hisou_no_ken_params_2[2] = 2;
                    spawn_unparented_related_object(TenshiObjectHisouHiHisouNoKen, position_x, position_y, 1, 1,
                                                    hisou_hi_hisou_no_ken_params_2,
                                                    3);
                    hisou_hi_hisou_no_ken_params_2[2] = 3;
                    spawn_unparented_related_object(TenshiObjectHisouHiHisouNoKen, position_x, position_y, 1, 1,
                                                    hisou_hi_hisou_no_ken_params_2,
                                                    3);
                    hisou_hi_hisou_no_ken_params_2[2] = 4;
                    spawn_unparented_related_object(TenshiObjectHisouHiHisouNoKen, position_x, position_y, 1, 1,
                                                    hisou_hi_hisou_no_ken_params_2,
                                                    3);
                    for (int count = 0; count < 12; ++count) {
                        PACKET(hisou_hi_hisou_no_ken_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(25)+10.0, 5);
                        spawn_unparented_related_object(
                            TenshiObjectHisouHiHisouNoKen, position_x, position_y, 1, 1,
                            hisou_hi_hisou_no_ken_params_2,
                            3);
                    }
                }
            }
            break;
        case 1:
            SCALE(scale_x+AS_DOUBLE(0.1f));
            FADE(10, 10);
            color_green -= 10;
            color_blue -= 10;
            break;
        case 2:
            SCALE(scale_x+AS_DOUBLE(0.005f));
            if (sequence_time >= 30) {
                FADE(10, 10);
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 3:
            SCALE(scale_x*AS_DOUBLE(0.99f));
            FADE(20, 20);
            color_green -= 20;
            color_blue -= 20;
            break;
        case 4:
            SCALE(scale_x+AS_DOUBLE(0.2f));
            FADE(10, 10);
            color_green -= 10;
            color_blue -= 10;
            break;
        case 5:
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
            MOVE();
            if (sequence_time >= 20) {
                FADE(10, 10);
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectTendouZehiNoKen:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 1:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*0.25;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 2:
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.98f);
            rotation_z += spin_0;
            spin_0 *= AS_DOUBLE(0.98f);
            SCALE(scale_x+AS_DOUBLE(0.02f));
            FADEGT(4, 4);
            STEP();
            break;
        case 3:
            SCALE(spawn_params[SpawnParamSpeed]+scale_x);
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.92f);
            if (spawn_params[SpawnParamSpeed] < AS_DOUBLE(0.05f)) spawn_params[SpawnParamSpeed] = 0.05f;
            FADEGT(6, 6);
            break;
        case 4:
            if (owner_character->current_action != TenshiSpellTendouZehiNoKen || owner_character->sequence_index > 1) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(0, 0);
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectSenyuuKourakuNoKen:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0 || attack_state.opponent->attack_state.health <= 0) {
                retire();
                return;
            }
            if (sequence_time == 120) owner_character->publish_battle_layout_scalar(3);
            if (sequence_time == 240) {
                owner_character->publish_battle_layout_scalar(7);
                owner_character->dispatch_character_wave_handle(18);
            }
            if (sequence_time == 420) {
                owner_character->publish_battle_layout_scalar(10);
                owner_character->dispatch_character_wave_handle(54);
            }
            if (sequence_time == 420 || sequence_time == 430 || sequence_time == 440 ||
                sequence_time == 450 || sequence_time == 460 || sequence_time == 470) {
                double y = attack_state.opponent->position_y;
                if (stage_surface_height_at_x(attack_state.opponent) == y) {
                    PACKET(senyuu_kouraku_no_ken_params_2, 0, 0, 6);
                    spawn_unparented_related_object(
                        TenshiObjectSenyuuKourakuNoKen, attack_state.opponent->position_x, 0,
                        static_cast<unsigned char>(facing), 1,
                        senyuu_kouraku_no_ken_params_2,
                        3);
                }
            }
            if (sequence_time == 420 || sequence_time == 440 || sequence_time == 460) {
                for (float n = 0; n < 22.0f; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_3, RANDOM_FLOAT(360), 20, 5);
                    spawn_unparented_related_object(TenshiObjectSenyuuKourakuNoKen, n * 60.0 + RANDOM_FLOAT(40), 20.0 - RANDOM_FLOAT(40),
                                                    static_cast<unsigned char>(facing), 1,
                                                    senyuu_kouraku_no_ken_params_3,
                                                    3);
                }
                for (float n = 0; n < 14.0; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_3, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(10)+5.0, 2);
                    spawn_unparented_related_object(TenshiObjectSenyuuKourakuNoKen, n * 90.0 + RANDOM_FLOAT(60), 20.0 - RANDOM_FLOAT(40),
                                                    static_cast<unsigned char>(facing), 1,
                                                    senyuu_kouraku_no_ken_params_3,
                                                    3);
                }
                for (float n = 0; n < 10.0f; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_3, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(8)+4.0, 3);
                    spawn_unparented_related_object(TenshiObjectSenyuuKourakuNoKen, n * 120.0 + RANDOM_FLOAT(100), 20.0 - RANDOM_FLOAT(40),
                                                    static_cast<unsigned char>(facing), 1,
                                                    senyuu_kouraku_no_ken_params_3,
                                                    3);
                }
                for (float n = 0; n < 8.0f; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_3, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(6)+3.0, 4);
                    spawn_unparented_related_object(TenshiObjectSenyuuKourakuNoKen, n * 160.0 + RANDOM_FLOAT(120), 20.0 - RANDOM_FLOAT(40),
                                                    static_cast<unsigned char>(facing), 1,
                                                    senyuu_kouraku_no_ken_params_3,
                                                    3);
                }
                owner_character->dispatch_character_wave_handle(18);
                owner_character->publish_battle_layout_scalar(10);
            }
            if (sequence_time == 480) {
                double y = attack_state.opponent->position_y;
                if (stage_surface_height_at_x(attack_state.opponent) == y) {
                    PACKET(senyuu_kouraku_no_ken_params, 0, 0, 7);
                    spawn_unparented_related_object(
                        TenshiObjectSenyuuKourakuNoKen, attack_state.opponent->position_x, 0,
                        static_cast<unsigned char>(facing), 1,
                        senyuu_kouraku_no_ken_params,
                        3);
                }
                for (float n = 0; n < 22.0f; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_4, RANDOM_FLOAT(360), 20, 5);
                    spawn_unparented_related_object(TenshiObjectSenyuuKourakuNoKen, n * 60.0 + RANDOM_FLOAT(40), 20.0 - RANDOM_FLOAT(40),
                                                    static_cast<unsigned char>(facing), 1,
                                                    senyuu_kouraku_no_ken_params_4,
                                                    3);
                }
                for (float n = 0; n < 14.0; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_4, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(10)+5.0, 2);
                    spawn_unparented_related_object(TenshiObjectSenyuuKourakuNoKen, n * 90.0 + RANDOM_FLOAT(60), 20.0 - RANDOM_FLOAT(40),
                                                    static_cast<unsigned char>(facing), 1,
                                                    senyuu_kouraku_no_ken_params_4,
                                                    3);
                }
                for (float n = 0; n < 10.0f; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_4, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(8)+4.0, 3);
                    spawn_unparented_related_object(TenshiObjectSenyuuKourakuNoKen, n * 120.0 + RANDOM_FLOAT(100), 20.0 - RANDOM_FLOAT(40),
                                                    static_cast<unsigned char>(facing), 1,
                                                    senyuu_kouraku_no_ken_params_4,
                                                    3);
                }
                for (float n = 0; n < 8.0f; n += 1.0) {
                    PACKET(senyuu_kouraku_no_ken_params_4, -RANDOM_FLOAT(90)-45.0, RANDOM_FLOAT(6)+3.0, 4);
                    float x = n*160.0+RANDOM_FLOAT(120);
                    float y = 20.0-RANDOM_FLOAT(40);
                    owner_character->object_manager->spawn_object(
                        0, attack_state.credited_fighter, 853, x, y,
                        static_cast<unsigned char>(facing), 1,
                        senyuu_kouraku_no_ken_params_4, 3);
                }
                owner_character->dispatch_character_wave_handle(54);
                owner_character->publish_battle_layout_scalar(20);
                {
                    retire();
                    return;
                }
            }
            break;
        case 2:
        case 3:
        case 4:
            rotation_z += spin_1;
            velocity_y -= 0.25;
            if (velocity_y < 0.0) {
                if (position_y <= stage_surface_height_at_x(this)) velocity_y *= -0.75;
            }
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*0.25;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (sequence_time >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectTenkeiKishouNoKen:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            count_projectile_graze(0);
            scale_x += AS_DOUBLE(0.1f);
            count_recoverable_clash(10);
            MOVE();
            if (sequence_time%5 == 0) {
                PACKET(tenkei_kishou_no_ken_params, spawn_params[SpawnParamHeading], 0, 2);
                SPAWN(TenshiObjectTenkeiKishouNoKen, 1, tenkei_kishou_no_ken_params);
            }
            if (attack_state.collision_result != 0) {
                growth_0 = 0.1f;
                if (++count_0 >= 5) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            } else {
                growth_0 += AS_DOUBLE(0.1f);
                if (growth_0 >= 1.0) growth_0 = 1;
            }
            if (sequence_time%3 == 0) {
                PACKET(tenkei_kishou_no_ken_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(75)*AS_DOUBLE(0.1f)+5.0, 4);
                double x = position_x+100.0;
                spawn_unparented_related_object(
                    TenshiObjectTenkeiKishouNoKen, x - RANDOM_FLOAT(200), position_y, static_cast<unsigned char>(facing), 1,
                    tenkei_kishou_no_ken_params_2, 3);
            }
            position_x += facing*velocity_x*growth_0;
            position_y += velocity_y;
            break;
        case 1:
            scale_y *= AS_DOUBLE(0.95f);
            scale_x += growth_0;
            growth_0 *= AS_DOUBLE(0.95f);
            if (sequence_time >= 10) {
                FADE(10, 10);
                color_blue -= 10;
                color_green -= 10;
            }
            break;
        case 2:
            scale_x = scale_y = scale_y+growth_0;
            growth_0 *= AS_DOUBLE(0.9f);
            if (sequence_time >= 10) {
                FADE(10, 10);
                color_blue -= 10;
                color_green -= 10;
            }
            break;
        case 3:
            {
                rotation_z += spin_1;
                spin_1 *= AS_DOUBLE(0.99f);
                position_x = (lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading])*spawn_params[SpawnParamSpeed])*facing+owner_character->position_x;
                position_y = (owner_character->position_y+100.0)+lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading])*spawn_params[SpawnParamSpeed];
                spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
                if (count_0 == 0) {
                    if (color_alpha <= 245) color_alpha += 10;
                    else {
                        color_alpha = 255;
                        count_0 = 1;
                    }
                } else if (spawn_params[SpawnParamSpeed] <= 75.0f) {
                    FADE(15, 15);
                    color_blue -= 15;
                    color_green -= 15;
                }
                break;
            }
        case 4:
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.9f);
            if (spawn_params[SpawnParamSpeed] < AS_DOUBLE(0.1f)) spawn_params[SpawnParamSpeed] = 0.1f;
            STEP();
            if (sequence_time >= 10) FADEGT(10, 10);
            break;
        case 5:
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.9f);
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x*AS_DOUBLE(0.15f);
            position_y += velocity_y;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 15) FADEGT(5, 5);
            break;
        case 6:
            count_projectile_graze(0);
            scale_x += AS_DOUBLE(0.01f);
            count_recoverable_clash(0);
            MOVE();
            if (sequence_time%2 == 0) {
                PACKET(tenkei_kishou_no_ken_params_3, spawn_params[SpawnParamHeading], 0, 2);
                SPAWN(TenshiObjectTenkeiKishouNoKen, 1, tenkei_kishou_no_ken_params_3);
            }
            if (attack_state.collision_result != 0) {
                growth_0 = 0.1f;
                if (++count_0 >= 5) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            } else {
                growth_0 += AS_DOUBLE(0.1f);
                if (growth_0 >= 1.0) growth_0 = 1;
            }
            {
                PACKET(tenkei_kishou_no_ken_params_4, RANDOM_FLOAT(360), RANDOM_FLOAT(75)*AS_DOUBLE(0.1f)+5.0, 4);
                double x = position_x+100.0;
                spawn_unparented_related_object(
                    TenshiObjectTenkeiKishouNoKen, x - RANDOM_FLOAT(200), position_y, static_cast<unsigned char>(facing), 1,
                    tenkei_kishou_no_ken_params_4,
                    3);
            }
            {
                PACKET(tenkei_kishou_no_ken_params_4, static_cast<float>(static_cast<unsigned>(selector_random_roll(90)+135)), RANDOM_FLOAT(75)*AS_DOUBLE(0.1f)+5.0, 8);
                double x = position_x+100.0;
                spawn_unparented_related_object(
                    TenshiObjectTenkeiKishouNoKen, x - RANDOM_FLOAT(200), position_y, static_cast<unsigned char>(facing), 1,
                    tenkei_kishou_no_ken_params_4,
                    3);
            }
            position_x += facing*velocity_x*growth_0;
            position_y += velocity_y;
            break;
        case 7:
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.9f);
            if (spawn_params[SpawnParamSpeed] < AS_DOUBLE(0.1f)) spawn_params[SpawnParamSpeed] = 0.1f;
            scale_x -= AS_DOUBLE(0.01f);
            STEP();
            if (sequence_time >= 2) FADEGT(10, 10);
            break;
        case 8:
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.8f);
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            STEP();
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 5) FADEGT(8, 8);
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectKanameishiPress:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != TenshiSpellKanameishiPress) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->sequence_index == 4) {
                next_sequence_block();
                return;
            }
            break;
        case 1:
            if (owner_character->current_action != TenshiSpellKanameishiPress) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->sequence_index == 4 && owner_character->frame_index >= 3) {
                owner_character->publish_battle_layout_scalar(10);
                for (int count = 0; count < 6; ++count) {
                    PACKET(kanameishi_press_params, RANDOM_FLOAT(360), RANDOM_FLOAT(12)+4.0, 2);
                    SPAWN(TenshiObjectKanameishiPress, 1, kanameishi_press_params);
                }
                for (int count = 0; count < 8; ++count) {
                    PACKET(kanameishi_press_params, RANDOM_FLOAT(360), RANDOM_FLOAT(12)+4.0, 3);
                    SPAWN(TenshiObjectKanameishiPress, 1, kanameishi_press_params);
                }
                for (int count = 0; count < 10; ++count) {
                    PACKET(kanameishi_press_params, RANDOM_FLOAT(360), RANDOM_FLOAT(12)+4.0, 4);
                    SPAWN(TenshiObjectKanameishiPress, 1, kanameishi_press_params);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 2:
        case 3:
        case 4:
            rotation_z += spin_1;
            velocity_y -= AS_DOUBLE(0.2f);
            if (sequence_time >= 30) FADE(15, 15);
            STEP();
            break;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectMunenMusou:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->armor_buff_frames <= 0) {
                retire();
                return;
            }
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            break;
        case 1:
            MOVE();
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f) spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing*velocity_x;
            position_y += velocity_y*0.25;
            rotation_z += spin_1;
            SCALE(scale_x+AS_DOUBLE(0.02f));
            if (sequence_time >= 0) FADEGT(5, 5);
            break;
        case 2:
            SCALE(scale_x*AS_DOUBLE(0.98f));
            FADE(10, 10);
            color_green -= 10;
            color_blue -= 10;
            break;
        case 3:
            SCALE(scale_x+AS_DOUBLE(0.2f));
            FADE(6, 6);
            color_green -= 6;
            color_blue -= 6;
            break;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiObjectScarletWeatherRhapsody:
        switch (sequence_index) {
        case 1:
            rotation_z += spin_1;
            spin_1 *= AS_DOUBLE(0.99f);
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.98f);
            if (sequence_time >= 15) FADE(10, 10);
            if (OUTSIDE(1380.0f, -100.0, 1080.0f, -280.0f)) {
                retire();
                return;
            }
            break;
        case 3:
        case 4:
            if (flag_0 == 0) {
                rotation_z = spawn_params[SpawnParamHeading];
                position_x = static_cast<float>(facing*90)+owner_character->position_x;
                position_y = owner_character->position_y+130.0;
                if ((owner_character->current_action != TenshiSpellScarletWeatherRhapsody &&
                     owner_character->current_action != TenshiSpellScarletWeatherRhapsody + SpellAirborne) ||
                    owner_character->sequence_index >= 2) {
                    flag_0 = 1;
                    return;
                }
                if (sequence_time%2 == 0) {
                    double heading = spawn_params[SpawnParamHeading]+30.0;
                    PACKET(scarlet_weather_rhapsody_params, heading-RANDOM_FLOAT(60), RANDOM_FLOAT(40)+30.0, 1);
                    SPAWN(TenshiObjectScarletWeatherRhapsody, 1, scarlet_weather_rhapsody_params);
                }
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 4) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
            }
            if (flag_0 == 1) {
                attack_state.remaining_hits = 0;
                scale_y *= AS_DOUBLE(0.97f);
                FADE(10, 10);
                color_blue -= 10;
                color_green -= 10;
            }
            break;
        case 5:
            if (parent_object != 0) {
                spawn_params[SpawnParamHeading] = parent_object->spawn_params[0];
                if (parent_object->work_short_0 == 0) {
                    if (sequence_time%10 == 0) {
                        PACKET(scarlet_weather_rhapsody_params_2, spawn_params[SpawnParamHeading], 0, 6);
                        SPAWN(TenshiObjectScarletWeatherRhapsody, 1, scarlet_weather_rhapsody_params_2);
                    }
                } else flag_0 = 1;
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (flag_0 == 0 && parent_object->work_short_0 == 1) {
                    flag_0 = 1;
                    return;
                }
            } else flag_0 = 1;
            if (flag_0 == 1) {
                SCALE(scale_x*AS_DOUBLE(0.98f));
                FADE(10, 10);
                color_blue -= 10;
                color_green -= 10;
            }
            break;
        case 6:
            SCALE(scale_x+AS_DOUBLE(0.4f));
            FADE(10, 10);
            color_blue -= 10;
            color_green -= 10;
            break;
        }
        STEP();
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiStoryObjectSkyStone:
        switch (sequence_index) {
        case 0:
            if (count_2 < 3 && owner_character->attack_state.health <= 0) state_0 = 3;
            if (state_0 == 0) {
                if (color_alpha > 215) color_alpha = 255;
                else color_alpha += 40;
                if (scale_x < 1.0) {
                    scale_x += AS_DOUBLE(0.1f);
                    if (scale_x > 1.0) scale_x = 1;
                }
                if (scale_y > 1.0) {
                    scale_y -= AS_DOUBLE(0.2f);
                    if (scale_y < 1.0) scale_y = 1;
                }
                if (sequence_time >= 20) {
                    SCALE(1);
                    sequence_time = 0;
                    velocity_y = 0;
                    velocity_x = RANDOM_FLOAT(25)+15.0;
                    owner_character->dispatch_character_wave_handle(11);
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                if (velocity_x > 0.0 && (position_x > 1220.0f || position_x < 60.0)) {
                    velocity_y = velocity_x;
                    velocity_x = 0;
                }
                velocity_x -= AS_DOUBLE(0.4f);
                if (velocity_x < 0.0) velocity_x = 0;
                velocity_y -= AS_DOUBLE(0.4f);
                if (velocity_y < 0.0) velocity_y = 0;
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (!(velocity_x < 3.0f) || !(velocity_y < 3.0f)) {
                    if (sequence_time%3 == 0) {
                        PACKET(story_sky_stone_params, RANDOM_FLOAT(360), RANDOM_FLOAT(40)*AS_DOUBLE(0.1f)+2.0, 3);
                        double y = position_y+20.0;
                        double x = 20.0+position_x;
                        spawn_unparented_related_object(
                            TenshiStoryObjectSkyStone, x - RANDOM_FLOAT(40), y - RANDOM_FLOAT(40), static_cast<unsigned char>(facing), -1,
                            story_sky_stone_params,
                            3);
                    }
                } else attack_state.remaining_hits = 0;
                if (velocity_x <= 0.0 && velocity_y <= 0.0 && ++count_1 >= 45) {
                    state_0 = 2;
                    count_1 = 0;
                }
                STEP();
            }
            if (state_0 == 2) {
                // Native selector-zero/default paths leave the burst controls uninitialized.
                // 653294..6532A7 reloads interval/limit from a scratch home without a source initialization.
                float burst_count;
                int interval, max_bursts, lifetime;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    burst_count = 16;
                    interval = 60;
                    lifetime = 300;
                    max_bursts = 5;
                    break;
                case DifficultyHard:
                    burst_count = 12;
                    interval = 60;
                    lifetime = 240;
                    max_bursts = 4;
                    break;
                case DifficultyNormal:
                    burst_count = 10;
                    lifetime = 180;
                    interval = 60;
                    max_bursts = 2;
                    break;
                case DifficultyEasy:
                    lifetime = 60;
                    break;
                }
                if (sequence_time%interval == 0 && g_battle_difficulty != DifficultyEasy && count_2 < max_bursts) {
                    float n = 0;
                    if (0.0 < burst_count) {
                        do {
                            PACKET(story_sky_stone_params_2, (n*360.0)/burst_count, 4, 1);
                            SPAWN(TenshiStoryObjectSkyStone, 1, story_sky_stone_params_2);
                            n += 1.0;
                        } while (n < burst_count);
                    }
                    PACKET(story_sky_stone_params_2, 0, 0, 2);
                    SPAWN(TenshiStoryObjectSkyStone, 1, story_sky_stone_params_2);
                    owner_character->dispatch_character_wave_handle(1);
                    ++count_2;
                }
                if (sequence_time >= lifetime) state_0 = 3;
            }
            if (state_0 == 3) {
                scale_x *= AS_DOUBLE(0.95f);
                scale_y += AS_DOUBLE(0.1f);
                FADE(10, 10);
            }
            break;
        case 1:
            if (state_0 == 0) {
                if (OUTSIDE(1380.0f, -100.0, 1000.0, -200.0)) {
                    retire();
                    return;
                }
                if (attack_state.collision_result != 0 || owner_character->attack_state.health <= 0) {
                    state_0 = 1;
                    SCALE(2);
                }
                STEP();
            } else {
                SCALE(scale_x*AS_DOUBLE(0.95f));
                FADE(10, 10);
            }
            break;
        case 2:
            SCALE(scale_x*AS_DOUBLE(0.95f));
            FADE(10, 10);
            break;
        case 3:
            rotation_z += spin_0;
            spin_0 *= AS_DOUBLE(0.96f);
            velocity_x *= AS_DOUBLE(0.95f);
            velocity_y += AS_DOUBLE(0.1f);
            SCALE(scale_x+AS_DOUBLE(0.01f));
            FADE(10, 10);
            break;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiStoryObjectEarthCalmingStone:
        switch (sequence_index) {
        case 0:
            position_y = stage_surface_height_at_x(this)-offset_0;
            offset_0 *= AS_DOUBLE(0.9f);
            if (offset_0 <= AS_DOUBLE(0.05f) && offset_0 > 0.0) {
                offset_0 = 0;
                sequence_time = 0;
            }
            if (offset_0 == 0.0 && sequence_time >= 30) {
                next_sequence_block();
                velocity_y = RANDOM_FLOAT(70)+10.0;
                sequence_time = 0;
                return;
            }
            break;
        case 1:
            if (sequence_time >= 20) attack_state.remaining_hits = 0;
            velocity_y *= AS_DOUBLE(0.9f);
            if (velocity_y <= AS_DOUBLE(0.05f)) {
                next_sequence_block();
                attack_state.remaining_hits = 0;
                velocity_y = 0;
                return;
            }
            owner_character->pillar_x[work_short_0] = position_x;
            owner_character->pillar_y[work_short_0] = position_y;
            break;
        case 2:
            owner_character->pillar_x[work_short_0] = position_x;
            owner_character->pillar_y[work_short_0] = position_y;
            if ((owner_character->current_action == TenshiEarthCalmingStoneAlternatePattern && owner_character->sequence_index == 0) ||
                owner_character->attack_state.health <= 0 || sequence_time >= 150) {
                next_sequence_block();
                owner_character->pillar_x[work_short_0] = -1;
                owner_character->pillar_y[work_short_0] = -1;
                return;
            }
            break;
        case 3:
            FADE(20, 20);
            break;
        case 4:
            {
                if (owner_character->attack_state.health <= 0) {
                    retire();
                    return;
                }
                count_projectile_graze(0);
                for (int i = 0;i < 12;++i) {
                    double dy = square_float_value(position_y-owner_character->pillar_y[i]);
                    double dx = square_float_value(position_x-owner_character->pillar_x[i]);
                    if (dx+dy <= 10000.0) {
                        PACKET(story_earth_calming_stone_params_4, 0, 0, 5);
                        SPAWN(TenshiStoryObjectEarthCalmingStone, 1, story_earth_calming_stone_params_4);
                        story_earth_calming_stone_params_4[2] = 7;
                        SPAWN(TenshiStoryObjectEarthCalmingStone, 1, story_earth_calming_stone_params_4);
                        story_earth_calming_stone_params_4[2] = 6;
                        for (int count = 0; count < 2; ++count) {
                            story_earth_calming_stone_params_4[0] = RANDOM_FLOAT(360);
                            story_earth_calming_stone_params_4[1] = RANDOM_FLOAT(10)+5.0;
                            SPAWN(TenshiStoryObjectEarthCalmingStone, 1, story_earth_calming_stone_params_4);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (attack_state.remaining_hits <= 0 || position_y <= stage_surface_height_at_x(this)) {
                    PACKET(story_earth_calming_stone_params_3, 0, 0, 5);
                    SPAWN(TenshiStoryObjectEarthCalmingStone, 1, story_earth_calming_stone_params_3);
                    story_earth_calming_stone_params_3[2] = 7;
                    SPAWN(TenshiStoryObjectEarthCalmingStone, 1, story_earth_calming_stone_params_3);
                    story_earth_calming_stone_params_3[2] = 6;
                    for (int count = 0; count < 2; ++count) {
                        story_earth_calming_stone_params_3[0] = RANDOM_FLOAT(360);
                        story_earth_calming_stone_params_3[1] = RANDOM_FLOAT(10)+5.0;
                        SPAWN(TenshiStoryObjectEarthCalmingStone, 1, story_earth_calming_stone_params_3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (position_x < -100.0 || position_x > 1380.0f || position_y > 960.0) {
                    retire();
                    return;
                }
                break;
            }
        case 5:
            SCALE(scale_x+AS_DOUBLE(0.05f));
            FADE(10, 10);
            color_green -= 10;
            color_blue -= 10;
            break;
        case 6:
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
            MOVE();
            if (sequence_time >= 5) {
                FADE(10, 10);
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 7:
            SCALE(scale_x*AS_DOUBLE(0.9f));
            FADE(15, 15);
            color_green -= 15;
            color_blue -= 15;
            break;
        case 8:
            if (frame_index == 0) {
                if (owner_character->attack_state.health <= 0 ||
                    owner_character->current_action != TenshiEarthCalmingStonePattern ||
                    owner_character->sequence_index >= 2) {
                    set_sequence_frame(2);
                    return;
                }
                MOVE();
                spawn_params[SpawnParamSpeed] -= 3.0;
                if (spawn_params[SpawnParamSpeed] < 0.0) {
                    spawn_params[SpawnParamSpeed] = 0;
                    next_sequence_frame();
                    return;
                }
                offset_0 += facing*velocity_x;
                offset_1 += velocity_y;
                position_x = owner_character->position_x+offset_0;
                position_y = owner_character->position_y+offset_1;
            }
            if (frame_index == 1) {
                if (owner_character->attack_state.health <= 0 ||
                    owner_character->current_action != TenshiEarthCalmingStonePattern ||
                    owner_character->sequence_index >= 2) {
                    set_sequence_frame(2);
                    return;
                }
                position_x = owner_character->position_x+offset_0;
                position_y = owner_character->position_y+offset_1;
                int interval;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    interval = 1;
                    break;
                case DifficultyHard:
                    interval = 2;
                    break;
                case DifficultyNormal:
                    interval = 4;
                    break;
                case DifficultyEasy:
                    interval = 10;
                    break;
                }
                if (sequence_time%interval == 0) {
                    owner_character->dispatch_character_wave_handle(1);
                    PACKET(story_earth_calming_stone_params_2, RANDOM_FLOAT(360), 5, 4);
                    spawn_unparented_related_object(
                        TenshiStoryObjectEarthCalmingStone,
                        (lookup_orientation_cosine_quantized_abs(-story_earth_calming_stone_params_2[0]) * 50.0) * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-story_earth_calming_stone_params_2[0]) * 50.0 + position_y,
                        static_cast<unsigned char>(facing), 1,
                        story_earth_calming_stone_params_2,
                        3);
                    work_float_2 += 4.0;
                }
            }
            if (frame_index == 2) {
                velocity_y = velocity_x = 0;
                FADE(10, 10);
            }
            break;
        case 9:
            if (work_short_0 != 2 && owner_character->attack_state.health <= 0) work_short_0 = 2;
            if (work_short_0 == 0) {
                velocity_x *= AS_DOUBLE(0.99f);
                aux_sprite->position_x = position_x;
                if (velocity_y+position_y <= stage_surface_height_at_x(this)) {
                    owner_character->dispatch_character_wave_handle(2);
                    position_y = stage_surface_height_at_x(this);
                    work_short_0 = 2;
                    velocity_y = velocity_x = 0;
                    PACKET(story_earth_calming_stone_params, owner_character->next_rain_pillar_slot, RANDOM_FLOAT(70)+10.0, 1);
                    SPAWN(TenshiStoryObjectEarthCalmingStone, 1, story_earth_calming_stone_params);
                    if (owner_character->next_rain_pillar_slot <= 10.0f)
                        owner_character->next_rain_pillar_slot += 1.0;
                    else
                        owner_character->next_rain_pillar_slot = 0;
                    return;
                }
            }
            if (work_short_0 == 2) {
                velocity_x *= AS_DOUBLE(0.98f);
                velocity_y *= AS_DOUBLE(0.98f);
                SCALE(scale_x*AS_DOUBLE(0.99f));
                FADE(10, 10);
            }
            break;
        case 10:
            if (work_short_0 == 0) {
                if (parent_object != 0) {
                    position_x = parent_object->position_x;
                    position_y = stage_surface_height_at_x(this);
                    if (parent_object->position_y >= 255.0) {
                        color_alpha = 0;
                    } else {
                        color_alpha = static_cast<unsigned char>(static_cast<int>(255.0-parent_object->position_y));
                        SCALE(((255.0-parent_object->position_y)*0.5)/255.0+1.0);
                        if (parent_object->work_short_0 == 2) {
                            work_short_0 = 1;
                            break;
                        }
                    }
                }
            } else {
                scale_x += AS_DOUBLE(0.1f);
                scale_y += AS_DOUBLE(0.1f);
                FADE(10, 10);
            }
            break;
        default:
            break;
        }
        STEP();
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiStoryObjectWorldOverlook:
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            count_projectile_graze(5);
            velocity_y -= AS_DOUBLE(0.075f);
            if (attack_state.remaining_hits <= 0 || position_y <= stage_surface_height_at_x(this)) {
                PACKET(story_world_overlook_params, 0, 0, 1);
                SPAWN(TenshiStoryObjectWorldOverlook, 1, story_world_overlook_params);
                story_world_overlook_params[2] = 3;
                SPAWN(TenshiStoryObjectWorldOverlook, 1, story_world_overlook_params);
                story_world_overlook_params[2] = 2;
                for (int count = 0; count < 9; ++count) {
                    story_world_overlook_params[0] = RANDOM_FLOAT(360);
                    story_world_overlook_params[1] = RANDOM_FLOAT(10)+5.0;
                    SPAWN(TenshiStoryObjectWorldOverlook, 1, story_world_overlook_params);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            SCALE(scale_x+AS_DOUBLE(0.05f));
            FADE(5, 5);
            color_green -= 5;
            color_blue -= 5;
            break;
        case 2:
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
            MOVE();
            if (sequence_time >= 20) {
                FADE(10, 10);
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 3:
            SCALE(scale_x*AS_DOUBLE(0.9f));
            FADE(15, 15);
            color_green -= 15;
            color_blue -= 15;
            break;
        }
        STEP();
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case TenshiStoryObjectScarletWeatherRhapsody:
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != TenshiScarletWeatherRhapsodyTerrainStage) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(58, 107);
            if (owner_character->work_short_4 == 1 && sequence_time%2 == 0) {
                PACKET(story_scarlet_weather_rhapsody_params, RANDOM_FLOAT(360), RANDOM_FLOAT(600)+100.0, 1);
                spawn_parented_related_object(
                    TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y, static_cast<unsigned char>(facing), 1,
                    story_scarlet_weather_rhapsody_params, 3);
            }
            if (owner_character->work_short_4 == 2 && owner_character->work_short_1 == 0) {
                owner_character->work_short_1 = 1;
                sequence_time = 0;
                flag_0 = 0;
                work_float_0 = 0;
                PACKET(story_scarlet_weather_rhapsody_params_7, 0, 0, 14);
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    story_scarlet_weather_rhapsody_params_7[3] = 5;
                    break;
                case DifficultyHard:
                    story_scarlet_weather_rhapsody_params_7[3] = 4;
                    break;
                case DifficultyNormal:
                    story_scarlet_weather_rhapsody_params_7[3] = 3;
                    break;
                case DifficultyEasy:
                    story_scarlet_weather_rhapsody_params_7[3] = 1;
                    break;
                }
                spawn_parented_related_object(
                    TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y, static_cast<unsigned char>(facing), 1,
                    story_scarlet_weather_rhapsody_params_7,
                    4);
            }
            if (owner_character->work_short_4 == 3 && owner_character->work_short_1 == 0) {
                owner_character->work_short_1 = 1;
                sequence_time = 0;
                flag_0 = 0;
                work_float_0 = 0;
                story_scarlet_weather_rhapsody_params_9[0] = 0;
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50) story_scarlet_weather_rhapsody_params_9[0] = 45;
                story_scarlet_weather_rhapsody_params_9[1] = 4;
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50) story_scarlet_weather_rhapsody_params_9[1] = -4;
                story_scarlet_weather_rhapsody_params_9[2] = 15;
                story_scarlet_weather_rhapsody_params_9[3] = 100;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    story_scarlet_weather_rhapsody_params_9[4] = 360;
                    break;
                case DifficultyHard:
                    story_scarlet_weather_rhapsody_params_9[4] = 360;
                    break;
                case DifficultyNormal:
                    story_scarlet_weather_rhapsody_params_9[4] = 300;
                    break;
                case DifficultyEasy:
                    story_scarlet_weather_rhapsody_params_9[4] = 180;
                    break;
                }
                spawn_parented_related_object(
                    TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y, static_cast<unsigned char>(facing), 1,
                    story_scarlet_weather_rhapsody_params_9,
                    5);
                owner_character->dispatch_character_wave_handle(13);
            }
            if (owner_character->work_short_4 == 4) {
                switch (g_battle_difficulty) {
                case DifficultyNormal:
                    turn_heading_toward_related(0, 0.5f, 100);
                    break;
                case DifficultyHard:
                    turn_heading_toward_related(0, 0.75f, 100);
                    break;
                case DifficultyLunatic:
                    turn_heading_toward_related(0, 1, 100);
                    break;
                }
                if (owner_character->work_short_1 == 0) {
                    owner_character->work_short_1 = 1;
                    sequence_time = 0;
                    flag_0 = 0;
                    work_float_1 = work_float_0 = 0;
                    work_short_2 = 360;
                    spawn_params[SpawnParamHeading] =
                        -atan2_degrees((attack_state.opponent->position_y + 100.0) - position_y,
                                       facing * (attack_state.opponent->position_x - position_x));
                }
                int spread = work_short_2;
                float half_spread = spread*0.5;
                double heading = half_spread+spawn_params[SpawnParamHeading];
                PACKET(story_scarlet_weather_rhapsody_params_2, heading-RANDOM_FLOAT(spread), RANDOM_FLOAT(30)+20.0, 8);
                SPAWN(TenshiStoryObjectScarletWeatherRhapsody, 1, story_scarlet_weather_rhapsody_params_2);
                work_short_2 = 10;
            }
            if (owner_character->work_short_4 == 5) {
                turn_heading_toward_related(0, 0.2f, 100);
                if (owner_character->work_short_1 == 0) {
                    owner_character->work_short_1 = 1;
                    sequence_time = 0;
                    PACKET(story_scarlet_weather_rhapsody_params_6, spawn_params[SpawnParamHeading], 0, 13);
                    spawn_parented_related_object(TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y,
                                                  static_cast<unsigned char>(facing), 1,
                                                  story_scarlet_weather_rhapsody_params_6,
                                                  3);
                }
            }
            if (owner_character->work_short_4 == 6) {
                turn_heading_toward_related(0, 0.2f, 100);
                if (owner_character->work_short_1 == 0) {
                    owner_character->work_short_1 = 1;
                    sequence_time = 0;
                    PACKET(story_scarlet_weather_rhapsody_params_orbit_end, spawn_params[SpawnParamHeading], 0, 13);
                    spawn_parented_related_object(TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y,
                                                  static_cast<unsigned char>(facing), 1,
                                                  story_scarlet_weather_rhapsody_params_orbit_end,
                                                  3);
                    switch (g_battle_difficulty) {
                    case DifficultyHard:
                        PACKET(story_scarlet_weather_rhapsody_params_orbit_end, 0, 0, 14);
                        story_scarlet_weather_rhapsody_params_orbit_end[3] = 1;
                        spawn_parented_related_object(TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y,
                                                      static_cast<unsigned char>(facing), 1,
                                                      story_scarlet_weather_rhapsody_params_orbit_end,
                                                      4);
                        break;
                    case DifficultyLunatic:
                        PACKET(story_scarlet_weather_rhapsody_params_orbit_end, 0, 0, 14);
                        story_scarlet_weather_rhapsody_params_orbit_end[3] = 2;
                        spawn_parented_related_object(TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y,
                                                      static_cast<unsigned char>(facing), 1,
                                                      story_scarlet_weather_rhapsody_params_orbit_end,
                                                      4);
                        break;
                    }
                }
            }
            rotation_z -= 23.0;
            break;
        case 1:
            {
                rotation_z += work_float_1;
                work_float_1 *= AS_DOUBLE(0.99f);
                if (parent_object != 0) {
                    position_x = (lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                  spawn_params[SpawnParamSpeed]) *
                                     facing +
                                 parent_object->position_x;
                    position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading])*spawn_params[SpawnParamSpeed]+parent_object->position_y;
                    spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
                    if (flag_0 == 0) {
                        if (color_alpha <= 245) color_alpha += 10;
                        else {
                            color_alpha = 255;
                            flag_0 = 1;
                        }
                    } else if (spawn_params[SpawnParamSpeed] <= 75.0f) {
                        FADE(15, 15);
                        color_blue -= 15;
                        color_green -= 15;
                    }
                } else {
                    FADE(30, 30);
                    color_blue -= 30;
                    color_green -= 30;
                    return;
                }
                break;
            }
        case 2:
            count_projectile_graze(2);
            if (attack_state.collision_result != 0 ||
                position_y <= stage_surface_height_at_x(this) ||
                owner_character->attack_state.health <= 0 || owner_character->work_float_4 > 0.0) {
                PACKET(story_scarlet_weather_rhapsody_params_burst, 0, 0, 3);
                SPAWN(TenshiStoryObjectScarletWeatherRhapsody, 1, story_scarlet_weather_rhapsody_params_burst);
                story_scarlet_weather_rhapsody_params_burst[2] = 5;
                SPAWN(TenshiStoryObjectScarletWeatherRhapsody, 1, story_scarlet_weather_rhapsody_params_burst);
                story_scarlet_weather_rhapsody_params_burst[2] = 4;
                for (int count = 0; count < 2; ++count) {
                    story_scarlet_weather_rhapsody_params_burst[0] = RANDOM_FLOAT(360);
                    story_scarlet_weather_rhapsody_params_burst[1] = RANDOM_FLOAT(10)+5.0;
                    SPAWN(TenshiStoryObjectScarletWeatherRhapsody, 1, story_scarlet_weather_rhapsody_params_burst);
                }
                {
                    retire();
                    return;
                }
            }
            if (position_x < -100.0 || position_x > 1380.0f || position_y > 960.0) {
                retire();
                return;
            }
            break;
        case 3:
            SCALE(scale_x+AS_DOUBLE(0.05f));
            FADE(5, 5);
            color_green -= 5;
            color_blue -= 5;
            break;
        case 4:
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
            MOVE();
            if (sequence_time >= 20) {
                FADE(10, 10);
                color_green -= 10;
                color_blue -= 10;
            }
            break;
        case 5:
            SCALE(scale_x*AS_DOUBLE(0.9f));
            FADE(15, 15);
            color_green -= 15;
            color_blue -= 15;
            break;
        case 6:
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (parent_object->frame_index >= 2) SCALE(scale_x*AS_DOUBLE(0.98f));
            break;
        case 7:
            if (frame_index <= 1 && (owner_character->attack_state.health <= 0 || owner_character->work_float_4 > 0.0)) {
                attack_state.remaining_hits = 0;
                set_sequence_frame(2);
                return;
            }
            if (parent_object != 0) {
                if (frame_index == 0) {
                    scale_y += AS_DOUBLE(0.05f);
                    if (scale_y >= 1.5f) {
                        scale_y = 1.5f;
                        next_sequence_frame();
                        attack_state.remaining_hits = 1;
                        return;
                    }
                }
                if (frame_index == 1) count_projectile_graze(0);
            }
            if (frame_index == 2) {
                if (color_green < 10) {
                    retire();
                    return;
                }
                color_green -= 10;
                color_blue -= 10;
                color_alpha -= 10;
                scale_y *= AS_DOUBLE(0.9f);
            }
            break;
        case 8:
            rotation_z += work_float_1;
            work_float_1 *= AS_DOUBLE(0.99f);
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.98f);
            if (sequence_time >= 15) FADE(10, 10);
            if (OUTSIDE(1380.0f, -100.0, 1080.0f, -280.0f)) {
                retire();
                return;
            }
            break;
        case 9:
        case 10:
            if (parent_object != 0) {
                rotation_z = spawn_params[SpawnParamHeading];
                position_x = (lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading])*100.0)*facing+parent_object->position_x;
                position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading])*100.0+parent_object->position_y;
            }
            if (flag_0 == 0) {
                if (owner_character->attack_state.health <= 0 ||
                    owner_character->work_float_4 > 0.0 ||
                    static_cast<double>(sequence_time) > spawn_params[SpawnParamSpeed]) {
                    flag_0 = 1;
                    return;
                }
                if (sequence_time%2 == 0) {
                    double heading = spawn_params[SpawnParamHeading]+20.0;
                    PACKET(story_scarlet_weather_rhapsody_params_5, heading-RANDOM_FLOAT(40), RANDOM_FLOAT(40)+30.0, 8);
                    SPAWN(TenshiStoryObjectScarletWeatherRhapsody, 1, story_scarlet_weather_rhapsody_params_5);
                }
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 4) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
            }
            if (flag_0 == 1) {
                attack_state.remaining_hits = 0;
                scale_y *= AS_DOUBLE(0.97f);
                FADE(10, 10);
                color_blue -= 10;
                color_green -= 10;
            }
            break;
        case 11:
            if (parent_object != 0) {
                spawn_params[SpawnParamHeading] = parent_object->spawn_params[0];
                if (parent_object->work_short_0 == 0 && sequence_time%10 == 0) {
                    PACKET(story_scarlet_weather_rhapsody_params_4, spawn_params[SpawnParamHeading], 0, 12);
                    SPAWN(TenshiStoryObjectScarletWeatherRhapsody, 1, story_scarlet_weather_rhapsody_params_4);
                }
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (flag_0 == 0 && parent_object->work_short_0 == 1) {
                    flag_0 = 1;
                    return;
                }
            } else flag_0 = 1;
            if (flag_0 == 1) {
                SCALE(scale_x*AS_DOUBLE(0.95f));
                FADE(10, 10);
                color_blue -= 10;
                color_green -= 10;
            }
            break;
        case 12:
            SCALE(scale_x+AS_DOUBLE(0.4f));
            FADE(10, 10);
            color_blue -= 10;
            color_green -= 10;
            break;
        case 13:
            turn_heading_toward_related(0, 0.2f, 100);
            if (sequence_time >= 240) {
                retire();
                return;
            }
            break;
        case 14:
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (sequence_time%10 == 0) {
                if (!(work_float_0 <= spawn_params[3])) {
                    retire();
                    return;
                }
                owner_character->dispatch_character_wave_handle(1);
                for (float n = 0; n < 16.0f; n += 1.0) {
                    work_float_1 = n*22.5-work_float_0*3.0;
                    story_scarlet_weather_rhapsody_params_3[0] = work_float_1+45.0;
                    story_scarlet_weather_rhapsody_params_3[1] = 6.0-work_float_0;
                    story_scarlet_weather_rhapsody_params_3[2] = 2;
                    spawn_unparented_related_object(
                        TenshiStoryObjectScarletWeatherRhapsody,
                        (lookup_orientation_cosine_quantized_abs(-work_float_1) * 100.0) * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-work_float_1) * 100.0 + position_y,
                        static_cast<unsigned char>(facing), 1,
                        story_scarlet_weather_rhapsody_params_3,
                        3);
                }
                work_float_0 += 1.0;
            }
            break;
        case 15:
            {
            if (owner_character->attack_state.health <= 0 ||
                static_cast<double>(sequence_time) >= spawn_params[4] || parent_object == 0) {
                retire();
                return;
            }
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                int interval;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    interval = 4;
                    break;
                case DifficultyHard:
                    interval = 6;
                    break;
                case DifficultyNormal:
                    interval = 10;
                    break;
                case DifficultyEasy:
                    interval = 20;
                    break;
                }
                if (sequence_time%interval == 0) {
                    for (float n = 0; n < 4.0f; n += 1.0) {
                        PACKET(story_scarlet_weather_rhapsody_params_8, n*90.0-spawn_params[SpawnParamHeading], spawn_params[3], 7);
                        spawn_parented_related_object(
                            TenshiStoryObjectScarletWeatherRhapsody,
                            (lookup_orientation_cosine_quantized_abs(-story_scarlet_weather_rhapsody_params_8[0]) * spawn_params[3]) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-story_scarlet_weather_rhapsody_params_8[0]) * spawn_params[3] +
                                position_y,
                            static_cast<unsigned char>(facing), 1,
                            story_scarlet_weather_rhapsody_params_8,
                            3);
                    }
                    spawn_params[SpawnParamHeading] += spawn_params[SpawnParamSpeed];
                    spawn_params[3] += 6.0;
                }
                break;
            }
        case 18:
            SCALE(scale_x+AS_DOUBLE(0.35f));
            FADE(10, 10);
            color_blue -= 10;
            color_green -= 10;
            break;
        }
        STEP();
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case Tenshi::BACKDROP_TERRAIN_SEGMENT:
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (g_announced_weather != WEATHER_RANDOM) {
                if (color_red <= 250) {
                    color_red += 5;
                    color_green += 5;
                } else {
                    color_red = 255;
                    color_green = 255;
                }
            } else if (color_red >= 133) {
                color_red -= 5;
                color_green -= 5;
            } else {
                color_red = 128;
                color_green = 128;
            }
            if (flag_4 == 0) {
                if (owner_character->terrain_targets_active == 0) {
                    if (sequence_time%8 == 0) {
                        punishment_pillar_params[1] = 20;
                        punishment_pillar_params[2] = 4;
                        punishment_pillar_params[0] = RANDOM_FLOAT(360);
                        if (punishment_pillar_params[0] >= 0.0 && punishment_pillar_params[0] <= 180.0f)
                            spawn_unparented_related_object(
                                TenshiObjectPunishmentPillar, position_x, 0, static_cast<unsigned char>(facing), 1,
                                punishment_pillar_params,
                                3);
                        else
                            spawn_unparented_related_object(
                                TenshiObjectPunishmentPillar, position_x, 0, static_cast<unsigned char>(facing), -1,
                                punishment_pillar_params,
                                3);
                    }
                    if (velocity_y > 0.0) velocity_y = 0;
                    velocity_y -= 0.25;
                    if (position_y <= 0.0) {
                        fill_x = static_cast<float>(sequence_index*160);
                        fill_stage_surface_range(fill_x, 159.0+fill_x, 0);
                        velocity_y = position_y = 0;
                        if (owner_character->hand_count == 1) {
                            if (owner_character->hand[0].record_id >= TenshiStoryScarletWeatherRhapsody + DifficultyEasy &&
                                owner_character->hand[0].record_id <= TenshiStoryScarletWeatherRhapsody + DifficultyLunatic && g_battle_stage == 5) {
                                flag_4 = 1;
                                return;
                            }
                            {
                                retire();
                                return;
                            }
                        }
                    }
                    {
                        fill_x = static_cast<float>(sequence_index*160);
                        fill_stage_surface_range(fill_x, 159.0+fill_x, position_y);
                    }
                    owner_character->terrain_segment_heights[sequence_index] = position_y;
                } else {
                    aux_sprite->position_y = -owner_character->terrain_backdrop_shift;
                    if (position_y < owner_character->terrain_segment_heights[sequence_index]) {
                        if (flag_0 == 0) {
                            attack_state.collision_result = 0;
                            attack_state.remaining_hits = 1;
                            flag_0 = 1;
                            punishment_pillar_params_8[1] = 20;
                            punishment_pillar_params_8[2] = 4;
                            for (float n = 0; n < 8.0f; n += 1.0) {
                                punishment_pillar_params_8[0] = n*45.0+RANDOM_FLOAT(30);
                                if (punishment_pillar_params_8[0] >= 0.0 && punishment_pillar_params_8[0] <= 180.0f)
                                    spawn_unparented_related_object(
                                        TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                        static_cast<unsigned char>(facing), 1,
                                        punishment_pillar_params_8,
                                        3);
                                else
                                    spawn_unparented_related_object(
                                        TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                        static_cast<unsigned char>(facing), -1,
                                        punishment_pillar_params_8,
                                        3);
                            }
                        }
                        velocity_y = (owner_character->terrain_segment_heights[sequence_index]-position_y)*0.5;
                        if (velocity_y > 60.0) velocity_y = 60;
                        if (velocity_y < 1.0) {
                            attack_state.remaining_hits = 0;
                            velocity_y = 0;
                            flag_0 = 0;
                            position_y = owner_character->terrain_segment_heights[sequence_index];
                        }
                    } else if (position_y > owner_character->terrain_segment_heights[sequence_index]) {
                        if (flag_0 == 0) {
                            attack_state.remaining_hits = 0;
                            flag_0 = 1;
                            punishment_pillar_params_5[1] = 20;
                            punishment_pillar_params_5[2] = 4;
                            for (float n = 0; n < 8.0f; n += 1.0) {
                                punishment_pillar_params_5[0] = n*45.0+RANDOM_FLOAT(30);
                                if (punishment_pillar_params_5[0] >= 0.0 && punishment_pillar_params_5[0] <= 180.0f)
                                    spawn_unparented_related_object(
                                        TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                        static_cast<unsigned char>(facing), 1,
                                        punishment_pillar_params_5,
                                        3);
                                else
                                    spawn_unparented_related_object(
                                        TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                        static_cast<unsigned char>(facing), -1,
                                        punishment_pillar_params_5,
                                        3);
                            }
                        }
                        velocity_y = (owner_character->terrain_segment_heights[sequence_index]-position_y)*0.5;
                        if (velocity_y < -60.0) velocity_y = -60;
                        if (velocity_y > -1.0f) {
                            velocity_y = 0;
                            flag_0 = 0;
                            position_y = owner_character->terrain_segment_heights[sequence_index];
                        }
                    }
                    position_x = static_cast<float>(sequence_index*160)+80.0;
                    fill_x = static_cast<float>(sequence_index*160);
                    fill_stage_surface_range(fill_x, 159.0+fill_x, position_y);
                }
            }
            if (flag_4 == 1) {
                velocity_x = 0;
                if (owner_character->current_action == FighterDefeated && owner_character->sequence_index >= 5) {
                    retire();
                    return;
                }
            }
            break;
        }
        position_y += velocity_y;
        if (advance_frame_and_dispatch()) {
            retire();
            return;
        }
        return;
    case Tenshi::QUAKE_TERRAIN_SEGMENT:
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (g_announced_weather != WEATHER_RANDOM) {
                if (color_red <= 250) {
                    color_red += 5;
                    color_green += 5;
                } else {
                    color_red = 255;
                    color_green = 255;
                }
            } else if (color_red >= 133) {
                color_red -= 5;
                color_green -= 5;
            } else {
                color_red = 128;
                color_green = 128;
            }
            if (owner_character->terrain_targets_active == 0) {
                if (sequence_time%8 == 0) {
                    punishment_pillar_params_2[1] = 20;
                    punishment_pillar_params_2[2] = 4;
                    punishment_pillar_params_2[0] = RANDOM_FLOAT(360);
                    if (punishment_pillar_params_2[0] >= 0.0 && punishment_pillar_params_2[0] <= 180.0f)
                        spawn_unparented_related_object(
                            TenshiObjectPunishmentPillar, position_x, 0, static_cast<unsigned char>(facing), 1,
                            punishment_pillar_params_2,
                            3);
                    else
                        spawn_unparented_related_object(
                            TenshiObjectPunishmentPillar, position_x, 0, static_cast<unsigned char>(facing), -1,
                            punishment_pillar_params_2,
                            3);
                }
                if (velocity_y > 0.0) velocity_y = 0;
                velocity_y -= 0.25;
                if (position_y <= 0.0) {
                    fill_x = static_cast<float>(sequence_index*160);
                    fill_stage_surface_range(fill_x, 159.0+fill_x, 0);
                    {
                        retire();
                        return;
                    }
                }
                {
                    fill_x = static_cast<float>(sequence_index*160);
                    fill_stage_surface_range(fill_x, 159.0+fill_x, position_y);
                }
                owner_character->terrain_segment_heights[sequence_index] = position_y;
            } else {
                if (position_y < owner_character->terrain_segment_heights[sequence_index]) {
                    if (flag_0 == 0) {
                        attack_state.collision_result = 0;
                        attack_state.remaining_hits = 1;
                        flag_0 = 1;
                        punishment_pillar_params_3[1] = 20;
                        punishment_pillar_params_3[2] = 4;
                        for (float n = 0; n < 8.0f; n += 1.0) {
                            punishment_pillar_params_3[0] = n*45.0+RANDOM_FLOAT(30);
                            if (punishment_pillar_params_3[0] >= 0.0 && punishment_pillar_params_3[0] <= 180.0f)
                                spawn_unparented_related_object(
                                    TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), 1,
                                    punishment_pillar_params_3,
                                    3);
                            else
                                spawn_unparented_related_object(
                                    TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), -1,
                                    punishment_pillar_params_3,
                                    3);
                        }
                    }
                    velocity_y = (owner_character->terrain_segment_heights[sequence_index]-position_y)*0.5;
                    if (velocity_y > 60.0) velocity_y = 60;
                    if (velocity_y < 1.0) {
                        attack_state.remaining_hits = 0;
                        velocity_y = 0;
                        flag_0 = 0;
                        position_y = owner_character->terrain_segment_heights[sequence_index];
                    }
                } else if (position_y > owner_character->terrain_segment_heights[sequence_index]) {
                    if (flag_0 == 0) {
                        attack_state.remaining_hits = 1;
                        flag_0 = 1;
                        punishment_pillar_params_7[1] = 20;
                        punishment_pillar_params_7[2] = 4;
                        for (float n = 0; n < 8.0f; n += 1.0) {
                            punishment_pillar_params_7[0] = n*45.0+RANDOM_FLOAT(30);
                            if (punishment_pillar_params_7[0] >= 0.0 && punishment_pillar_params_7[0] <= 180.0f)
                                spawn_unparented_related_object(
                                    TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), 1,
                                    punishment_pillar_params_7,
                                    3);
                            else
                                spawn_unparented_related_object(
                                    TenshiObjectPunishmentPillar, position_x, stage_surface_height_at_x(this),
                                    static_cast<unsigned char>(facing), -1,
                                    punishment_pillar_params_7,
                                    3);
                        }
                    }
                    velocity_y = (owner_character->terrain_segment_heights[sequence_index]-position_y)*0.5;
                    if (velocity_y < -60.0) velocity_y = -60;
                    if (velocity_y > -1.0f) {
                        attack_state.remaining_hits = 0;
                        velocity_y = 0;
                        flag_0 = 0;
                        position_y = owner_character->terrain_segment_heights[sequence_index];
                    }
                }
                if (position_y == 0.0) color_alpha = 0;
                else color_alpha = 255;
                position_x = static_cast<float>(sequence_index*160)+80.0;
                fill_x = static_cast<float>(sequence_index*160);
                fill_stage_surface_range(fill_x, 159.0+fill_x, position_y);
            }
            break;
        }
        position_y += velocity_y;
        if (advance_frame_and_dispatch()) {
            retire();
            return;
        }
        return;
    case Tenshi::FINALE_TERRAIN_SEGMENT:
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (g_announced_weather == WEATHER_RANDOM && g_battle_stage != 6) {
                if (color_red >= 133) {
                    color_red -= 5;
                    color_green -= 5;
                } else {
                    color_red = 128;
                    color_green = 128;
                }
            } else if (color_red <= 250) {
                color_red += 5;
                color_green += 5;
            } else {
                color_red = 255;
                color_green = 255;
            }
            position_y = owner_character->terrain_segment_heights[sequence_index];
            position_x = static_cast<float>(sequence_index*160)+80.0;
            {
                fill_x = static_cast<float>(sequence_index*160);
                fill_stage_surface_range(fill_x, 159.0+fill_x, position_y);
            }
            if (flag_1 == 0) {
                if (owner_character->current_action == FighterDefeated && owner_character->work_short_0 == 0 && sequence_time%8 == 0) {
                    punishment_pillar_params_6[1] = 20;
                    punishment_pillar_params_6[2] = 4;
                    punishment_pillar_params_6[0] = RANDOM_FLOAT(360);
                    if (punishment_pillar_params_6[0] >= 0.0 && punishment_pillar_params_6[0] <= 180.0f)
                        spawn_unparented_related_object(
                            TenshiObjectPunishmentPillar, position_x, 0, static_cast<unsigned char>(facing), 1,
                            punishment_pillar_params_6,
                            3);
                    else
                        spawn_unparented_related_object(
                            TenshiObjectPunishmentPillar, position_x, 0, static_cast<unsigned char>(facing), -1,
                            punishment_pillar_params_6,
                            3);
                }
                if (owner_character->current_action != FighterDefeated) {
                    flag_1 = 1;
                    release_auxiliary_renderer();
                }
            }
            break;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case Tenshi::FINALE_INTRO_EFFECT:
        switch (sequence_index) {
        case 0:
            if (position_x > g_battle_camera.viewport_right && facing*velocity_x > 0.0) velocity_x *= -1.0;
            if (position_x < g_battle_camera.viewport_left && facing*velocity_x < 0.0) velocity_x *= -1.0;
            velocity_y -= 0.25;
            center_x = 3;
            center_y = 45;
            rotation_z -= 48.0;
            if (position_y <= 0.0) {
                rotation_z = position_y = velocity_y = velocity_x = 0;
                next_sequence_block();
                owner_character->finale_intro_state = Tenshi::FINALE_INTRO_LANDED;
            }
            STEP();
            break;
        case 2:
            position_y = stage_surface_height_at_x(this);
            if (owner_character->current_action == TenshiScarletWeatherRhapsodyTerrainStage) {
                retire();
                return;
            }
            if (owner_character->work_short_1 == 3 && work_short_0 == 0) {
                PACKET(finale_intro_effect_params_2, -90, 0, 4);
                spawn_parented_related_object(Tenshi::FINALE_INTRO_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, finale_intro_effect_params_2, 3);
            }
            if (owner_character->work_short_1 == 2 && sequence_time%2 == 0) {
                PACKET(finale_intro_effect_params, -75.0-RANDOM_FLOAT(30), RANDOM_FLOAT(30)+20.0, 3);
                SPAWN(Tenshi::FINALE_INTRO_EFFECT, 1, finale_intro_effect_params);
            }
            break;
        case 3:
            rotation_z += spin_1;
            spin_1 *= AS_DOUBLE(0.99f);
            MOVE();
            spawn_params[SpawnParamSpeed] *= AS_DOUBLE(0.98f);
            if (sequence_time >= 15) FADE(10, 10);
            STEP();
            if (OUTSIDE(1380.0f, -100.0, 1080.0f, -280.0f)) {
                retire();
                return;
            }
            break;
        case 4:
        case 5:
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (owner_character->current_action == TenshiScarletWeatherRhapsodyTerrainStage) {
                retire();
                return;
            }
            break;
        }
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    case FighterObjectGuardBarrier:
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterCrouchingGuardFirst - 1 && owner_character->current_action < FighterAirGuard) {
                position_x = static_cast<float>(facing*57)+owner_character->position_x;
                position_y = owner_character->position_y+60.0;
            }
            if (owner_character->current_action > FighterHitReactionLast && owner_character->current_action < FighterCrouchingGuardFirst) {
                position_x = static_cast<float>(facing*57)+owner_character->position_x;
                position_y = owner_character->position_y+94.0;
            }
            if (owner_character->current_action == FighterAirGuard) {
                position_x = static_cast<float>(facing*57)+owner_character->position_x;
                position_y = owner_character->position_y+100.0;
            }
            if (owner_character->current_action < FighterStandingGuardFirst || owner_character->current_action > FighterAirGuard) {
                next_sequence_block();
                owner_character->work_flag_1 = 0;
            }
        }
        if (sequence_index == 1) FADE(10, 10);
        if (advance_frame_and_dispatch()) { retire(); return; }
        return;
    default:
        advance_frame_and_dispatch();
        return;
    }
}

namespace th105 {

#undef SPAWN
#undef PACKET
#undef OUTSIDE
#undef ENTRY
#undef FADEGT
#undef FADE
#undef SCALE
#undef STEP
#undef MOVE
#undef RANDOM_FLOAT
#undef AS_DOUBLE

} // namespace th105
