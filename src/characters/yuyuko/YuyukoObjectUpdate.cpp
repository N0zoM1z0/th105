// 0x0056F700: per-frame behaviour of each YuyukoObject action.
#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/SqrtFloat.hpp"
#include "engine/StrictFpMathPrimitives.hpp"
#include "battle/BattleCamera.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define STEP_POSITION()                    \
    do {                                   \
        position_x += facing * velocity_x; \
        position_y += velocity_y;          \
    } while (0)
#define SET_SCALE(v) scale_y = scale_x = v
} // namespace th105

void YuyukoObject::update_action()
{
    float story_hover_aura_params[3], koushi_no_rei_params[3], shot_b_params[3],
        yuurei_no_kanmitsu_params[3], story_chou_no_hane_child_params[3],
        yomotsu_hirasaka_params[3], story_chou_no_hane_child_params_2[3], ageha_yari_params[3],
        story_chou_no_hane_params[3], shot_c_params[3], story_chou_no_hane_params_2[3],
        ghastly_dream_params[3], story_meikai_mystery_spot_params[3], shikkai_houkou_params[3],
        story_meikai_mystery_spot_params_2[3], koushi_no_rei_params_2[3], yuuga_yuugatou_params[3],
        yuukochou_params[3], ageha_shisou_params[3], muju_no_yume_params[3], chou_no_hane_params[3],
        yomotsu_hirasaka_params_2[3], chou_no_hane_params_2[3], shot_b_params_2[3],
        chou_no_hane_params_3[3], yuurei_no_kanmitsu_params_2[3], chou_no_hane_params_4[3],
        shikkai_houkou_params_2[3], muju_promissory_note_params[3], koushi_no_rei_params_3[3],
        muju_promissory_note_params_2[3], koushi_no_rei_params_4[3],
        muju_promissory_note_params_3[3], yuukochou_params_2[3], kasho_no_eimin_params[3],
        yuukochou_params_3[3], muju_no_yume_params_2[3], shot_b_params_3[3],
        muju_no_yume_params_3[3], melee_params[3], story_chou_no_hane_child_params_3[3],
        muju_promissory_note_params_4[3], gensoukyou_yomigaeri_params[3],
        muju_promissory_note_params_5[3], sphere_bloom_params[3], ageha_yari_params_2[3];
    switch (current_action) {
    case YuyukoObjectShotB:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || sequence_time >= 120) {
                retire();
                for (int count = 0; count < 4; ++count) {
                    SET_PAYLOAD(shot_b_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(50) * 0.1f + 5.0,
                                sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectShotB, 1, shot_b_params_2);
                }
                return;
            }
            if (scale_x < 1.0) {
                scale_x += 0.02f;
                if (scale_x > 1.0)
                    scale_x = 1;
                scale_y = scale_x;
            } else
                SET_SCALE(scale_x + 0.01f);
            spawn_params[SpawnParamSpeed] += 0.2f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || sequence_time >= 60) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(shot_b_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(50) * 0.1f + 5.0,
                                sequence_index - 8);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectShotB, 1, shot_b_params_3);
                }
                return;
            }
            spawn_params[SpawnParamSpeed] *= 0.92f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 16:
        case 17:
        case 18:
        case 19:
            SET_SCALE(scale_x * 0.98f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectShotC:
        switch (sequence_index) {
        case 0:
            SET_SCALE(scale_x - 0.03f);
            FADE_OR_RETIRE(15, 15);
            break;
        case 1:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            if (sequence_time == 0)
                replace_secondary_animation(990, 20, 10, 1, 2);
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.1f + 0.8f);
            velocity_x += 0.3f;
            if (position_y > owner_character->attack_state.opponent->position_y + 100.0) {
                velocity_y -= 0.3f;
                if (velocity_y < -8.0f)
                    velocity_y = -8;
            } else {
                velocity_y += 0.3f;
                if (velocity_y > 8.0f)
                    velocity_y = 8;
            }
            count_projectile_graze(5);
            if (attack_state.collision_result != 0) {
                retire();
                return;
            }
            break;
        case 2:
            FADE_OR_RETIRE(13, 13);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += accel_0;
            accel_0 += 0.2f;
            break;
        case 3:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (state_0 <= 1) {
                SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 10.0) * 0.1f +
                          0.9f);
                if (attack_state.remaining_hits == 0 || sequence_time >= 150 ||
                    ((owner_character->current_action == FighterShot6C ||
                      owner_character->current_action == FighterAirShot6C) &&
                     owner_character->sequence_index == 0 && owner_character->frame_index == 0))
                    state_0 = 2;
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && ++count_1 >= 4 &&
                attack_state.remaining_hits > 0) {
                count_1 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time % 5 == 0) {
                SET_PAYLOAD(shot_c_params, 0, 0, 4);
                spawn_unparented_related_object(
                    YuyukoObjectShotC, (RANDOM_FLOAT(70) - 35.0) + position_x,
                    (RANDOM_FLOAT(70) - 35.0) + position_y, facing, -1, shot_c_params, 3);
            }
            if (state_0 == 0) {
                spawn_params[SpawnParamSpeed] -= 0.5;
                if (spawn_params[SpawnParamSpeed] <= 0.0) {
                    spawn_params[SpawnParamSpeed] = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                turn_heading_toward_related(0, 10, 100);
                spawn_params[SpawnParamSpeed] += 0.05f;
                if (spawn_params[SpawnParamSpeed] >= 3.0f)
                    spawn_params[SpawnParamSpeed] = 3;
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                velocity_y = velocity_x = 0;
                SET_SCALE(scale_x * 0.9f);
                FADE_OR_RETIRE(15, 15);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 4:
            FADE_OR_RETIRE(10, 10);
            SET_SCALE(scale_x * 0.97f);
            velocity_y += 0.5;
            break;
        case 5:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            if (sequence_time == 0)
                replace_secondary_animation(990, 20, 10, 1, 2);
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.1f + 0.8f);
            count_projectile_graze(5);
            if (attack_state.collision_result != 0) {
                retire();
                return;
            }
            spawn_params[SpawnParamSpeed] *= 0.98f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            accel_0 += 0.1f;
            velocity_y += accel_0;
            break;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectYuukochou:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index <= 3) {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || sequence_time >= 180) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(yuukochou_params_3, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectYuukochou, 1, yuukochou_params_3);
                }
                return;
            }
            spawn_params[SpawnParamSpeed] += 0.2f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
        }
        if (sequence_index >= 8 && sequence_index <= 11) {
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
        }
        if (sequence_index == 12) {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            if (sequence_time % 3 == 0) {
                SET_PAYLOAD(yuukochou_params, 0, 0, 13);
                spawn_unparented_related_object(
                    YuyukoObjectYuukochou, (RANDOM_FLOAT(50) - 25.0) + position_x,
                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1, yuukochou_params, 3);
            }
            if (position_x >= g_battle_camera.viewport_right ||
                position_x <= g_battle_camera.viewport_left ||
                position_y >= g_battle_camera.viewport_top) {
                retire();
                owner_character->dispatch_character_wave_handle(11);
                angle_1 = -atan2_degrees((attack_state.opponent->position_y + 100.0) - position_y,
                                         facing * (attack_state.opponent->position_x - position_x));
                float pattern = RANDOM_FLOAT(4);
                int offset = 0;
                do {
                    SET_PAYLOAD(yuukochou_params_2, (offset + angle_1) - 15.0, 0, pattern);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectYuukochou, 1, yuukochou_params_2);
                    offset += 15;
                } while (offset < 45);
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 13) {
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y -= 0.1f;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectKoushiNoRei:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 4)) {
                retire();
                return;
            }
            if (flag_0 == 0) {
                if (position_y <= stage_surface_height_at_x(this)) {
                    flag_0 = 1;
                    spawn_params[SpawnParamSpeed] = 0;
                }
                if (sequence_time % 5 == 0) {
                    SET_PAYLOAD(koushi_no_rei_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectKoushiNoRei, 1, koushi_no_rei_params);
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                    flag_0 = 1;
                    spawn_params[SpawnParamSpeed] = 0;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            } else {
                if (flag_1 == 0) {
                    flag_1 = 1;
                    ++parent_object->count_1;
                    for (int count = 0; count < 8; ++count) {
                        SET_PAYLOAD(koushi_no_rei_params_4, RANDOM_FLOAT(360),
                                    RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                        SPAWN_UNPARENTED_WITH(YuyukoObjectKoushiNoRei, 1, koushi_no_rei_params_4);
                    }
                }
                velocity_y = velocity_x = 0;
                SET_SCALE(scale_x * 0.95f);
                if (scale_x <= 0.3f)
                    FADE_OR_RETIRE(12, 12);
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            publish_bounds_descriptor(scale_x * -32.0, 10, 0, -10, rotation_z, 0, 0);
            if (parent_object == 0) {
                retire();
                return;
            }
            count_projectile_graze(20);
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            scale_x = sqrt_float_value(square_float_value(position_y - saved_y_1) +
                                       square_float_value(position_x - saved_x_0)) *
                      0.03125;
            rotation_z = -atan2_degrees(position_y - saved_y_1, facing * (position_x - saved_x_0));
            scale_y = 1;
            if (attack_state.remaining_hits <= 0)
                parent_object->flag_0 = 1;
            if (parent_object->flag_0 == 1) {
                attack_state.remaining_hits = 0;
                FADE_OR_RETIRE(10, 10);
            }
            break;
        case 12:
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (int count = 0; count < 4; ++count) {
                    emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                }
                {
                    retire();
                    return;
                }
            }
            if (sequence_time % 3 == 0) {
                SET_PAYLOAD(koushi_no_rei_params_2, 0, 0, 13);
                spawn_unparented_related_object(
                    YuyukoObjectKoushiNoRei, (RANDOM_FLOAT(50) - 25.0) + position_x,
                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1, koushi_no_rei_params_2, 3);
            }
            if (!(position_x >= g_battle_camera.viewport_right ||
                  position_x <= g_battle_camera.viewport_left ||
                  position_y >= g_battle_camera.viewport_top)) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                break;
            }
            retire();
            owner_character->dispatch_character_wave_handle(15);
            SET_PAYLOAD(koushi_no_rei_params_3, spawn_params[SpawnParamHeading], 0, 14);
            SPAWN_UNPARENTED_WITH(YuyukoObjectKoushiNoRei, 1, koushi_no_rei_params_3);
            return;
        case 13:
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y -= 0.1f;
            break;
        case 14:
            if (count_0 == 0 && ((owner_character->current_action >= FighterHitReactionFirst &&
                                  owner_character->current_action <= FighterHitReactionLast) ||
                                 count_1 >= limit_4))
                count_0 = 1;
            if (count_0 >= 1) {
                ++count_0;
                SET_SCALE(scale_x * 0.98f);
                if (count_0 >= 15)
                    FADE_OR_RETIRE(10, 10);
            }
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectSphereBloom:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 0)) {
                retire();
                return;
            }
            spawn_params[SpawnParamSpeed] *= 0.97f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y *= 0.25;
            if (sequence_time >= 90) {
                sphere_bloom_params[0] = 0;
                sphere_bloom_params[1] = 0;
                sphere_bloom_params[2] =
                    owner_character->skill_levels[YuyukoLevelSphereBloom] >= 4   ? 5.0f
                    : owner_character->skill_levels[YuyukoLevelSphereBloom] >= 3 ? 4.0f
                                                                                 : 1.0f;
                SPAWN_UNPARENTED_WITH(YuyukoObjectSphereBloom, 1, sphere_bloom_params);
                for (int count = 0; count < 2; ++count) {
                    SET_PAYLOAD(sphere_bloom_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, 2);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectSphereBloom, 1, sphere_bloom_params);
                }
                for (int count = 0; count < 2; ++count) {
                    SET_PAYLOAD(sphere_bloom_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(150) * 0.1f + 5.0, 3);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectSphereBloom, 1, sphere_bloom_params);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            count_projectile_graze(0);
            if (sequence_time >= 2)
                attack_state.remaining_hits = 0;
            SET_SCALE(scale_x * 0.8f);
            if (sequence_time >= 10)
                FADE_OR_RETIRE(6, 6);
            break;
        case 2:
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 3:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 4:
            count_projectile_graze(0);
            if (sequence_time >= 4) {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.8f);
            }
            if (sequence_time >= 30)
                FADE_OR_RETIRE(6, 6);
            break;
        case 5:
            count_projectile_graze(0);
            if (sequence_time >= 10) {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.8f);
            }
            if (sequence_time >= 30)
                FADE_OR_RETIRE(6, 6);
            break;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectMishouNoHikari:
        attack_state.skill_index = 1;
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                retire();
                return;
            }
            if (owner_character->current_action == YuyukoSkillMishouNoHikari ||
                owner_character->current_action == YuyukoSkillMishouNoHikari + SkillStrong ||
                owner_character->current_action == YuyukoSkillMishouNoHikari + SkillAirborne ||
                owner_character->current_action ==
                    YuyukoSkillMishouNoHikari + SkillAirborneStrong) {
                if (owner_character->frame_index >= 1 && owner_character->frame_index <= 16 &&
                    flag_0 == 0) {
                    position_x = facing * 95 + owner_character->position_x;
                    position_y = owner_character->position_y + 145.0;
                } else {
                    flag_0 = 1;
                    if (count_1 < 10) {
                        SET_SCALE(scale_x * 0.9f);
                        ++count_1;
                    } else {
                        SET_SCALE(scale_x + 0.01f);
                        if (color_alpha > 15) {
                            color_alpha -= 15;
                            color_blue -= 15;
                            color_green -= 15;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
            } else {
                flag_0 = 1;
                if (count_1 < 10) {
                    SET_SCALE(scale_x * 0.9f);
                    ++count_1;
                } else {
                    SET_SCALE(scale_x + 0.01f);
                    if (color_alpha > 15) {
                        color_alpha -= 15;
                        color_blue -= 15;
                        color_green -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
            }
        }
        if (sequence_index == 1) {
            if (frame_index <= 1) {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    float n = 0;
                    do {
                        emit_effect(CommonEffectSmallOrb,
                                    facing * (n * 130.0 *
                                              lookup_orientation_cosine_quantized_abs(rotation_z)) +
                                        position_x,
                                    lookup_orientation_sine_quantized_abs(rotation_z) * 130.0 +
                                        position_y,
                                    facing, 1);
                        n += 1.0;
                    } while (n < 12.0f);
                    {
                        retire();
                        return;
                    }
                }
                if (owner_character->current_action != YuyukoSkillMishouNoHikari &&
                    owner_character->current_action != YuyukoSkillMishouNoHikari + SkillStrong &&
                    owner_character->current_action != YuyukoSkillMishouNoHikari + SkillAirborne &&
                    owner_character->current_action !=
                        YuyukoSkillMishouNoHikari + SkillAirborneStrong) {
                    sequence_time = 0;
                    set_sequence_frame(2);
                    return;
                }
                position_x = facing * 95 + owner_character->position_x;
                position_y = 145.0 + owner_character->position_y;
                if (owner_character->frame_index >= 15 || owner_character->frame_index == 0) {
                    sequence_time = 0;
                    set_sequence_frame(2);
                    return;
                }
                angle_0 += 3.0;
                if (angle_0 > 90.0f)
                    angle_0 = 90;
                rotation_z = lookup_orientation_sine_quantized_abs(angle_0) *
                             spawn_params[SpawnParamAmplitude0];
                if (frame_index >= 1) {
                    angle_1 += 9.0;
                    if (angle_1 > 90.0f)
                        angle_1 = 90;
                    scale_y = lookup_orientation_sine_quantized_abs(angle_1) * 2.0;
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        ++attack_state.remaining_hits;
                        attack_state.collision_result = 0;
                    }
                    if (attack_state.collision_result != 0 && ++count_0 >= 10) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                }
            } else {
                scale_y *= 0.85f;
                if (sequence_time >= 20) {
                    retire();
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectAgehaYari:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 2)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || sequence_time >= 180) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(ageha_yari_params, RANDOM_FLOAT(360), RANDOM_FLOAT(50) * 0.1f + 5.0,
                                sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectAgehaYari, 1, ageha_yari_params);
                }
                return;
            }
            spawn_params[SpawnParamSpeed] -= 0.02f;
            if (spawn_params[SpawnParamSpeed] < 2.0f)
                spawn_params[SpawnParamSpeed] = 2;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
            color_alpha = parent_object->color_alpha;
            break;
        case 12:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 4)) {
                retire();
                return;
            }
            if (flag_0 == 0) {
                if (scale_x >= 6.0f)
                    scale_x += 0.02f;
                else
                    scale_x += 0.25;
            } else
                scale_x *= 0.92f;
            scale_y = scale_x;
            count_projectile_graze(0);
            if (count_recoverable_clash(1)) {
                flag_0 = 1;
                attack_state.remaining_hits = 0;
            }
            if (attack_state.remaining_hits < 0) {
                SET_SCALE(scale_x * 0.95f);
                FADE_OR_RETIRE(10, 10);
            } else {
                if (sequence_time % 2 == 0) {
                    SET_PAYLOAD(ageha_yari_params_2, 0, scale_x, 15);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectAgehaYari, 1, ageha_yari_params_2);
                }
                if (owner_character->skill_levels[YuyukoLevelAgehaYari] <= 2) {
                    if (sequence_time % 3 == 0) {
                        SET_PAYLOAD(ageha_yari_params_2,
                                    lookup_orientation_sine_quantized_abs(sequence_time * 27.0) *
                                            45.0 +
                                        180.0,
                                    4, 16);
                        spawn_unparented_related_object(
                            YuyukoObjectAgehaYari, facing * (scale_x * 100.0) + position_x,
                            position_y, facing, 1, ageha_yari_params_2, 3);
                        SET_PAYLOAD(
                            ageha_yari_params_2,
                            lookup_orientation_sine_quantized_abs(sequence_time * 27.0 + 180.0) *
                                    45.0 +
                                180.0,
                            4, 16);
                        spawn_unparented_related_object(
                            YuyukoObjectAgehaYari, facing * (scale_x * 100.0) + position_x,
                            position_y, facing, 1, ageha_yari_params_2, 3);
                    }
                } else if (owner_character->skill_levels[YuyukoLevelAgehaYari] <= 3) {
                    if (sequence_time % 2 == 0) {
                        SET_PAYLOAD(ageha_yari_params_2,
                                    lookup_orientation_sine_quantized_abs(sequence_time * 27.0) *
                                            45.0 +
                                        180.0,
                                    7, 16);
                        spawn_unparented_related_object(
                            YuyukoObjectAgehaYari, facing * (scale_x * 100.0) + position_x,
                            position_y, facing, 1, ageha_yari_params_2, 3);
                        SET_PAYLOAD(
                            ageha_yari_params_2,
                            lookup_orientation_sine_quantized_abs(sequence_time * 27.0 + 180.0) *
                                    45.0 +
                                180.0,
                            7, 16);
                        spawn_unparented_related_object(
                            YuyukoObjectAgehaYari, facing * (scale_x * 100.0) + position_x,
                            position_y, facing, 1, ageha_yari_params_2, 3);
                    }
                } else {
                    SET_PAYLOAD(ageha_yari_params_2,
                                lookup_orientation_sine_quantized_abs(sequence_time * 27.0) * 45.0 +
                                    180.0,
                                10, 16);
                    spawn_unparented_related_object(YuyukoObjectAgehaYari,
                                                    facing * (scale_x * 100.0) + position_x,
                                                    position_y, facing, 1, ageha_yari_params_2, 3);
                    SET_PAYLOAD(
                        ageha_yari_params_2,
                        lookup_orientation_sine_quantized_abs(sequence_time * 27.0 + 180.0) * 45.0 +
                            180.0,
                        10, 16);
                    spawn_unparented_related_object(YuyukoObjectAgehaYari,
                                                    facing * (scale_x * 100.0) + position_x,
                                                    position_y, facing, 1, ageha_yari_params_2, 3);
                }
            }
            publish_bounds_descriptor(0, scale_y * 5.0, scale_x * 100.0, scale_y * -5.0, rotation_z,
                                      0, 0);
            break;
        case 13:
            SET_SCALE(scale_x * 0.9f);
            if (scale_x <= 0.2f)
                FADE_OR_RETIRE(10, 10);
            break;
        case 14:
            SET_SCALE(scale_x + spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.85f;
            if (spawn_params[SpawnParamSpeed] <= 0.05f)
                spawn_params[SpawnParamSpeed] = 0.05f;
            if (sequence_time >= 10)
                FADE_OR_RETIRE(10, 10);
            break;
        case 15:
            scale_x += 0.15f;
            scale_y *= 0.9f;
            FADE_OR_RETIRE(20, 20);
            break;
        case 16:
            if (count_0 == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 2)) {
                    retire();
                    return;
                }
                if (color_alpha <= 235)
                    color_alpha += 20;
                else {
                    color_alpha = 255;
                    count_0 = 1;
                    attack_state.remaining_hits = 1;
                }
            }
            if (count_0 >= 1) {
                ++count_0;
                spawn_params[SpawnParamSpeed] *= 0.9f;
                if (attack_state.remaining_hits <= 0 || count_0 >= 10) {
                    attack_state.remaining_hits = 0;
                    FADE_OR_RETIRE(10, 10);
                } else if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 2)) {
                    retire();
                    return;
                }
            }
            if (spawn_params[SpawnParamSpeed] < 1.0)
                spawn_params[SpawnParamSpeed] = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        }
        if (OUTSIDE_BOUNDS(1880.0, -600.0f, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectShikkaiHoukou:
        attack_state.skill_index = 2;
        if (sequence_index == 0) {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            ++count_4;
            spawn_params[SpawnParamRadius1] =
                150.0 + lookup_orientation_cosine(sequence_time * 9) * 150.0;
            position_x = lookup_orientation_cosine_quantized_abs((count_4 * 4) +
                                                                 spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         anchor_x_0;
            position_y = lookup_orientation_sine_quantized_abs((count_4 * 4) +
                                                               spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] +
                         anchor_y_1;
            if (sequence_time >= 10) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 1) {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (int count = 0; count < 4; ++count) {
                    emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                }
                {
                    retire();
                    return;
                }
            }
            factor_2 *= 0.94f;
            anchor_x_0 += facing * (factor_2 * 7.5);
            anchor_y_1 += factor_2 * 15.0;
            ++count_4;
            position_x = lookup_orientation_cosine_quantized_abs((count_4 * 4) +
                                                                 spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         anchor_x_0;
            position_y = lookup_orientation_sine_quantized_abs((count_4 * 4) +
                                                               spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] +
                         anchor_y_1;
            if (sequence_time % 3 == 0) {
                SET_PAYLOAD(shikkai_houkou_params_2, 0, 0, 3);
                spawn_unparented_related_object(
                    YuyukoObjectShikkaiHoukou, (RANDOM_FLOAT(50) - 25.0) + position_x,
                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1, shikkai_houkou_params_2, 3);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && ++count_0 >= 20) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (owner_character->skill_levels[YuyukoLevelShikkaiHoukou] >= 4) {
                if (sequence_time >= 90) {
                    next_sequence_block();
                    return;
                }
            } else if (sequence_time >= 60) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2) {
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
        }
        if (sequence_index == 3) {
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y += 0.1f;
        }
        if (sequence_index == 4) {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            ++count_4;
            spawn_params[SpawnParamRadius1] =
                150.0 + lookup_orientation_cosine(sequence_time * 9) * 150.0;
            position_x = lookup_orientation_cosine_quantized_abs((count_4 * 4) +
                                                                 spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         anchor_x_0;
            position_y = lookup_orientation_sine_quantized_abs((count_4 * 4) +
                                                               spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] +
                         anchor_y_1;
            if (sequence_time >= 10) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 5) {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (int count = 0; count < 4; ++count) {
                    emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                }
                {
                    retire();
                    return;
                }
            }
            ++count_4;
            position_x = lookup_orientation_cosine_quantized_abs((count_4 * 4) +
                                                                 spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         anchor_x_0;
            position_y = lookup_orientation_sine_quantized_abs((count_4 * 4) +
                                                               spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] +
                         anchor_y_1;
            if (sequence_time % 3 == 0) {
                SET_PAYLOAD(shikkai_houkou_params, 0, 0, 3);
                spawn_unparented_related_object(
                    YuyukoObjectShikkaiHoukou, (RANDOM_FLOAT(50) - 25.0) + position_x,
                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1, shikkai_houkou_params, 3);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && ++count_0 >= 20) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (owner_character->current_action != YuyukoSkillShikkaiHoukou ||
                owner_character->sequence_index == 0 || owner_character->sequence_index == 3) {
                select_sequence(2);
                return;
            }
            if (owner_character->skill_levels[YuyukoLevelShikkaiHoukou] >= 4) {
                if (sequence_time >= 90) {
                    select_sequence(2);
                    return;
                }
            } else if (sequence_time >= 60) {
                select_sequence(2);
                return;
            }
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectYuureiNoKanmitsu:
        switch (sequence_index) {
        case 0: {
            if ((owner_character->current_action == YuyukoSkillYuureiNoKanmitsu ||
                 owner_character->current_action == YuyukoSkillYuureiNoKanmitsu + SkillStrong ||
                 owner_character->current_action == YuyukoSkillYuureiNoKanmitsu + SkillAirborne ||
                 owner_character->current_action ==
                     YuyukoSkillYuureiNoKanmitsu + SkillAirborneStrong) &&
                owner_character->sequence_index < 3) {
                if (sequence_time % 4 == 0) {
                    SET_PAYLOAD(yuurei_no_kanmitsu_params_2, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(125) + 50.0, 3);
                    spawn_parented_related_object(YuyukoObjectYuureiNoKanmitsu, position_x,
                                                  position_y, facing, 1,
                                                  yuurei_no_kanmitsu_params_2, 3);
                }
                if (sequence_time % 6 == 0 && counter_0 < 5.0f) {
                    SET_PAYLOAD(yuurei_no_kanmitsu_params,
                                (spawn_params[SpawnParamHeading] + 144.0) - counter_0 * 72.0, 6, 1);
                    spawn_parented_related_object(YuyukoObjectYuureiNoKanmitsu,
                                                  owner_character->facing * 55 +
                                                      owner_character->position_x,
                                                  owner_character->position_y + 180.0, facing, 1,
                                                  yuurei_no_kanmitsu_params, 3);
                    counter_0 += 1.0;
                }
                if (owner_character->facing * owner_character->input_horizontal > 0) {
                    velocity_x += 0.25;
                    if (velocity_x > 10.0f)
                        velocity_x = 10;
                }
                if (owner_character->facing * owner_character->input_horizontal < 0) {
                    velocity_x -= 0.25;
                    if (velocity_x < -10.0f)
                        velocity_x = -10;
                }
                if (owner_character->input_vertical > 0) {
                    velocity_y -= 0.25;
                    if (velocity_y < -10.0f)
                        velocity_y = -10;
                }
                if (owner_character->input_vertical < 0) {
                    velocity_y += 0.25;
                    if (velocity_y > 10.0f)
                        velocity_y = 10;
                }
                if (owner_character->input_horizontal == 0) {
                    if (velocity_x > 0.0) {
                        velocity_x -= 0.25;
                        if (velocity_x < 0.0)
                            velocity_x = 0;
                    }
                    if (velocity_x < 0.0) {
                        velocity_x += 0.25;
                        if (velocity_x > 0.0)
                            velocity_x = 0;
                    }
                }
                if (owner_character->input_vertical == 0) {
                    if (velocity_y > 0.0) {
                        velocity_y -= 0.25;
                        if (velocity_y < 0.0)
                            velocity_y = 0;
                    }
                    if (velocity_y < 0.0) {
                        velocity_y += 0.25;
                        if (velocity_y > 0.0)
                            velocity_y = 0;
                    }
                }
            } else
                count_0 = 1;
            if (count_0 == 0)
                SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 0.8f);
            else {
                SET_SCALE(scale_x * 0.9f);
                FADE_OR_RETIRE(25, 25);
            }
        } break;
        case 1: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            if (sequence_time == 0)
                replace_secondary_animation(990, 15, 60, 1, 2);
            count_projectile_graze(20);
            if (attack_state.remaining_hits <= 0) {
                velocity_x *= 0.95f;
                velocity_y *= 0.95f;
                SET_SCALE(scale_x * 0.95f);
                if (scale_x < 0.1f) {
                    retire();
                    return;
                }
                velocity_x *= 0.98f;
                velocity_y *= 0.98f;
                alpha_0 -= 25.0;
                if (alpha_0 < 0.0)
                    alpha_0 = 0;
                set_secondary_animation_alpha(alpha_0);
            } else if (parent_object != 0) {
                if (facing * (position_x - parent_object->position_x) < 0.0) {
                    velocity_x += 0.2f;
                    if (velocity_x > 6.0f)
                        velocity_x = 6;
                }
                if (facing * (position_x - parent_object->position_x) > 0.0) {
                    velocity_x -= 0.2f;
                    if (velocity_x < -6.0f)
                        velocity_x = -6;
                }
                if (position_y - parent_object->position_y > 0.0) {
                    velocity_y -= 0.2f;
                    if (velocity_y < -6.0f)
                        velocity_y = -6;
                }
                if (position_y - parent_object->position_y < 0.0) {
                    velocity_y += 0.2f;
                    if (velocity_y > 6.0f)
                        velocity_y = 6;
                }
            } else {
                if (++count_0 >= 10)
                    attack_state.remaining_hits = 0;
                velocity_x *= 0.98f;
                velocity_y *= 0.98f;
            }
        } break;
        case 3: {
            if (parent_object != 0) {
                position_x =
                    lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    parent_object->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    parent_object->position_y;
                spawn_params[SpawnParamRadius1] *= 0.95f;
                FADE_OR_RETIRE(5, 5);
            } else
                FADE_OR_RETIRE(35, 35);
        } break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectKochouYumeNoMaiB:
        attack_state.skill_index = 3;
        switch (sequence_index) {
        case 1: {
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
        } break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(1))
            retire();
        return;
    case YuyukoObjectSakasaByoubu:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            SET_SCALE(scale_x * 0.6f);
            if (sequence_time >= 10)
                retire();
        } break;
        case 1:
        case 2:
        case 3:
        case 4: {
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
        } break;
        }
        if (position_x > 1380.0f) {
            retire();
            return;
        }
        if (position_x < -100.0) {
            retire();
            return;
        }
        if (position_y > 1060.0f) {
            retire();
            return;
        }
        if (position_y < -100.0) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectMelee:
        switch (sequence_index) {
        case 1:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttackA) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 2:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttack2A) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 3:
            position_relative_to_owner_offsets(30, 120);
            if (owner_character->current_action != FighterAttackFarA &&
                owner_character->current_action != FighterAttackAA) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 4:
            position_relative_to_owner_offsets(20, 100);
            if (owner_character->current_action != FighterAttack6A &&
                owner_character->current_action != FighterDashShotB &&
                owner_character->current_action != FIGHTER_USE_GUARD_REVERSAL_CARD) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 5:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttack3A) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 6:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAirAttackA) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 7:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAirAttack6A &&
                owner_character->current_action != FighterDashShotC) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 8:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAirAttack2A) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 10:
            if (count_0 == 0) {
                if (sequence_time % 2 == 0) {
                    SET_PAYLOAD(melee_params, 0, 0, 11);
                    spawn_unparented_related_object(
                        YuyukoObjectMelee, (RANDOM_FLOAT(60) + position_x) - 30.0,
                        (RANDOM_FLOAT(60) + position_y) - 30.0, facing, 1, melee_params, 3);
                }
                facing = owner_character->facing;
                velocity_x -= 2.0;
                velocity_y += 0.2f;
                if (velocity_x < 0.0)
                    velocity_x = 0;
                if (velocity_y > 0.0)
                    velocity_y = 0;
                offset_0 += facing * velocity_x;
                offset_1 += velocity_y;
                position_x = owner_character->position_x + offset_0;
                position_y = owner_character->position_y + offset_1;
                if (owner_character->current_action != FighterDashAttackA)
                    count_0 = 1;
            } else {
                SET_SCALE(scale_x * 0.9f);
                if (++count_0 > 15) {
                    retire();
                    return;
                }
            }
            break;
        case 11:
            velocity_y += 0.35f;
            SET_SCALE(scale_x * 0.98f);
            FADE_OR_RETIRE(12, 12);
            position_y += velocity_y;
            break;
        case 12:
            position_relative_to_owner_offsets(30, 120);
            if (owner_character->current_action != FighterAttackAAA) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        }
        if (owner_character->attack_state.hit_stop != 0)
            return;
        if (advance_frame_and_dispatch() || AT_SEQUENCE_START(12)) {
            retire();
            return;
        }
        if (sequence_index <= 9 && frame_index == 0 && frame_timer == 0)
            retire();
        return;
    case YuyukoObjectGhastlyDream:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (sequence_time >= 90) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(ghastly_dream_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectGhastlyDream, 1, ghastly_dream_params);
                }
                return;
            }
            spawn_params[SpawnParamHeading] += spin_0;
            spin_0 *= 0.99f;
            spawn_params[SpawnParamSpeed] *= 0.99f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectYomotsuHirasaka:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 1: {
            if (position_x > 1480.0f || position_x < -200.0) {
                retire();
                return;
            }
            if (attack_state.remaining_hits > 0) {
                velocity_x += 0.05f;
                velocity_y =
                    lookup_orientation_sine_quantized_abs(sequence_time * 3) * amplitude_1 +
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 5.0;
            }
            count_projectile_graze(10);
            if (attack_state.remaining_hits <= 0) {
                SET_PAYLOAD(yomotsu_hirasaka_params, 360, RANDOM_FLOAT(7) + 7.0, 2);
                SPAWN_UNPARENTED_WITH(YuyukoObjectYomotsuHirasaka, 1, yomotsu_hirasaka_params);
                {
                    retire();
                    return;
                }
            }
        } break;
        case 2: {
            FADE_OR_RETIRE(13, 13);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += accel_0;
            accel_0 += 0.2f;
        } break;
        case 4: {
            if (state_0 == 0) {
                SET_SCALE(1.0 - ease_0);
                ease_0 *= 0.85f;
                if (ease_0 <= 0.005f) {
                    ease_0 = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 2)
                SET_SCALE(scale_x * 0.8f);
            if (state_0 <= 1) {
                if ((owner_character->current_action == YuyukoSpellYomotsuHirasaka ||
                     owner_character->current_action ==
                         YuyukoSpellYomotsuHirasaka + SpellAirborne) &&
                    owner_character->sequence_index == 1)
                    position_relative_to_owner_offsets(105, 146);
                else
                    state_0 = 2;
                if (sequence_time % 5 == 0) {
                    SET_PAYLOAD(yomotsu_hirasaka_params_2, 30.0 - RANDOM_FLOAT(60),
                                static_cast<float>(RANDOM_FLOAT(40) * 0.1f) + 2.0, 1);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectYomotsuHirasaka, 1,
                                          yomotsu_hirasaka_params_2);
                }
            }
        } break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectMujuNoYume:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (position_x > 1480.0f || position_x < -200.0) {
                retire();
                return;
            }
            if (sequence_time % 2 == 0) {
                SET_PAYLOAD(muju_no_yume_params, RANDOM_FLOAT(360), RANDOM_FLOAT(10), 1);
                SPAWN_UNPARENTED_WITH(YuyukoObjectMujuNoYume, 1, muju_no_yume_params);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result == th105::CollisionHitConfirm ||
                attack_state.collision_result == th105::CollisionHitBelowReactionThreshold) {
                position_x = attack_state.opponent->position_x;
                position_y = attack_state.opponent->position_y + 100.0;
                color_alpha = 0;
                draw_layer = -1;
                select_sequence(4);
                owner_character->dispatch_character_wave_handle(53);
                return;
            }
            if (attack_state.remaining_hits <= 0) {
                SET_PAYLOAD(muju_no_yume_params_3, 360, RANDOM_FLOAT(7) + 7.0, 2);
                SPAWN_UNPARENTED_WITH(YuyukoObjectMujuNoYume, 1, muju_no_yume_params_3);
                {
                    retire();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 1:
            FADE_OR_RETIRE(13, 13);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rate_0 += 0.2f;
            velocity_y += accel_1;
            break;
        case 2:
            FADE_OR_RETIRE(13, 13);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += rate_0;
            rate_0 += 0.2f;
            break;
        case 3:
            angle_0 += spin_1;
            if (parent_object != 0) {
                position_x = lookup_orientation_cosine_quantized_abs(-angle_0) *
                                 spawn_params[SpawnParamHeading] * facing +
                             attack_state.opponent->position_x;
                position_y = (lookup_orientation_sine_quantized_abs(-angle_0) *
                                  spawn_params[SpawnParamHeading] * 0.2f +
                              attack_state.opponent->position_y) +
                             spawn_params[SpawnParamSpeed];
                if (angle_0 >= 0.0) {
                    int angle = static_cast<int>(angle_0) % 360;
                    if (angle >= 180)
                        draw_layer = -1;
                    else if (angle >= 0)
                        draw_layer = 1;
                } else {
                    int angle = static_cast<int>(angle_0) % 360;
                    draw_layer = angle < -180 ? 1 : -1;
                }
                if (sequence_time < duration_0 && parent_object->flag_0 != 1) {
                    if (color_alpha <= 245)
                        color_alpha += 10;
                    else
                        color_alpha = 255;
                } else
                    FADE_OR_RETIRE(5, 5);
            } else
                FADE_OR_RETIRE(5, 5);
            break;
        case 4:
            position_x = attack_state.opponent->position_x;
            position_y = attack_state.opponent->position_y + 100.0;
            scale_x = lookup_orientation_sine_quantized_abs(sequence_time * 6) * 0.25 + 1.0;
            scale_y = lookup_orientation_sine_quantized_abs(sequence_time * 6 + 45) * 0.25 + 1.0;
            if (flag_0 == 0) {
                if (attack_state.opponent->attack_state.health <= 0)
                    flag_0 = 1;
                if (attack_state.opponent->attack_state.health >= 7)
                    attack_state.opponent->attack_state.health -= 6;
                else if (attack_state.opponent->attack_state.health > 0)
                    attack_state.opponent->attack_state.health = 1;
                if (color_alpha <= 235)
                    color_alpha += 20;
                else
                    color_alpha = 255;
                if (attack_state.opponent->attack_state.health <= 1 ||
                    emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0) ||
                    sequence_time >= 300 ||
                    (owner_character->current_action >= FighterSpellActionFirst &&
                     owner_character->current_action <= FighterSpellActionLast &&
                     owner_character->sequence_index == 0 && owner_character->frame_index == 0))
                    flag_0 = 1;
                if (sequence_time % 15 == 0) {
                    SET_PAYLOAD(muju_no_yume_params_2, RANDOM_FLOAT(175) + 100.0,
                                RANDOM_FLOAT(150) + 50.0, 3);
                    spawn_parented_related_object(YuyukoObjectMujuNoYume, position_x, position_y,
                                                  facing, 1, muju_no_yume_params_2, 3);
                }
            }
            if (flag_0 == 1) {
                scale_x *= 0.98f;
                scale_x = scale_y;
                FADE_OR_RETIRE(5, 5);
            }
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectKashoNoEimin:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (sequence_time >= 90) {
                spawn_params[SpawnParamSpeed] += 0.3f;
                if (attack_state.remaining_hits <= 0) {
                    retire();
                    for (int count = 0; count < 3; ++count) {
                        SET_PAYLOAD(kasho_no_eimin_params, RANDOM_FLOAT(360),
                                    RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                        SPAWN_UNPARENTED_WITH(YuyukoObjectKashoNoEimin, 1, kasho_no_eimin_params);
                    }
                    return;
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                    retire();
                    return;
                }
            } else {
                spawn_params[SpawnParamHeading] += spin_0;
                spin_0 *= 0.99f;
                spawn_params[SpawnParamSpeed] *= 0.99f;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectGensoukyouYomigaeri:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 1:
            if (position_y > 1000.0) {
                retire();
                return;
            }
            if (attack_state.remaining_hits > 0) {
                velocity_y += 0.05f;
                velocity_x =
                    facing *
                    (lookup_orientation_sine_quantized_abs(sequence_time * 3) * amplitude_1 +
                     lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         5.0);
            }
            count_projectile_graze(10);
            break;
        case 2:
            FADE_OR_RETIRE(13, 13);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += accel_0;
            accel_0 += 0.2f;
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            velocity_y *= 0.2f;
            rotation_z += spin_1;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 0) {
                if (color_alpha > 5)
                    color_alpha -= 5;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            if (state_0 == 0) {
                SET_SCALE(1.0 - ease_0);
                ease_0 *= 0.85f;
                if (ease_0 <= 0.005f) {
                    ease_0 = 0;
                    state_0 = 1;
                }
            }
            if (state_0 == 2)
                SET_SCALE(scale_x * 0.8f);
            if (state_0 <= 1) {
                if (++count_1 >= 210 ||
                    emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                    state_0 = 2;
                    return;
                }
                if (owner_character->attack_state.health <= 0 ||
                    attack_state.opponent->attack_state.health <= 0)
                    state_0 = 2;
                if (sequence_time % 4 == 0 && sequence_time >= 20) {
                    SET_PAYLOAD(gensoukyou_yomigaeri_params, -60.0 - RANDOM_FLOAT(60),
                                static_cast<float>(RANDOM_FLOAT(120) * 0.1f) + 10.0, 1);
                    spawn_unparented_related_object(
                        YuyukoObjectGensoukyouYomigaeri, (position_x + 100.0) - RANDOM_FLOAT(200),
                        position_y, facing, 1, gensoukyou_yomigaeri_params, 3);
                    SET_PAYLOAD(gensoukyou_yomigaeri_params,
                                static_cast<unsigned>(selector_random_roll(6) + sequence_time * 5),
                                25, 3);
                    if (gensoukyou_yomigaeri_params[0] >= 0.0 &&
                        gensoukyou_yomigaeri_params[0] <= 180.0f)
                        SPAWN_UNPARENTED_WITH(YuyukoObjectGensoukyouYomigaeri, 1,
                                              gensoukyou_yomigaeri_params);
                    else
                        SPAWN_UNPARENTED_WITH(YuyukoObjectGensoukyouYomigaeri, -1,
                                              gensoukyou_yomigaeri_params);
                }
            }
            if (position_x > attack_state.opponent->position_x)
                velocity_x -= facing * 0.1f;
            if (position_x < attack_state.opponent->position_x)
                velocity_x += facing * 0.1f;
            if (velocity_x > 2.0f)
                velocity_x = 2;
            if (velocity_x < -2.0f)
                velocity_x = -2;
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectMujuPromissoryNote:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (position_x > 1480.0f || position_x < -200.0) {
                retire();
                return;
            }
            if (sequence_time % 2 == 0) {
                SET_PAYLOAD(muju_promissory_note_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(10), 1);
                SPAWN_UNPARENTED_WITH(YuyukoObjectMujuPromissoryNote, 1,
                                      muju_promissory_note_params_3);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result == th105::CollisionHitConfirm ||
                attack_state.collision_result == th105::CollisionHitBelowReactionThreshold) {
                position_x = attack_state.opponent->position_x;
                position_y = attack_state.opponent->position_y + 100.0;
                color_alpha = 0;
                draw_layer = -1;
                select_sequence(4);
                owner_character->dispatch_character_wave_handle(53);
                float n = 0;
                do {
                    SET_PAYLOAD(muju_promissory_note_params, n * 45.0, n * 40.0 + 40.0, 3);
                    spawn_parented_related_object(YuyukoObjectMujuPromissoryNote, position_x,
                                                  position_y, facing, 1,
                                                  muju_promissory_note_params, 3);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            if (attack_state.remaining_hits <= 0) {
                SET_PAYLOAD(muju_promissory_note_params_2, 360, RANDOM_FLOAT(7) + 7.0, 2);
                SPAWN_UNPARENTED_WITH(YuyukoObjectMujuPromissoryNote, 1,
                                      muju_promissory_note_params_2);
                {
                    retire();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 1:
            FADE_OR_RETIRE(13, 13);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rate_0 += 0.2f;
            velocity_y += accel_1;
            break;
        case 2:
            FADE_OR_RETIRE(13, 13);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += rate_0;
            rate_0 += 0.2f;
            break;
        case 3:
            spawn_params[SpawnParamHeading] += 2.0;
            if (parent_object != 0) {
                ease_2 *= 0.95f;
                distance_1 = 200.0 - ease_2;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        distance_1 * facing +
                    attack_state.opponent->position_x;
                position_y =
                    (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         distance_1 * 0.2f +
                     attack_state.opponent->position_y) +
                    100.0;
                if (spawn_params[SpawnParamHeading] >= 0.0) {
                    int angle = static_cast<int>(spawn_params[SpawnParamHeading]) % 360;
                    if (angle >= 180)
                        draw_layer = -1;
                    else if (angle >= 0)
                        draw_layer = 1;
                } else {
                    int angle = static_cast<int>(spawn_params[SpawnParamHeading]) % 360;
                    draw_layer = angle < -180 ? 1 : -1;
                }
                if (sequence_time >= spawn_params[SpawnParamSpeed] || parent_object->flag_0 == 1) {
                    for (int count = 0; count < 6; ++count) {
                        SET_PAYLOAD(muju_promissory_note_params_4, RANDOM_FLOAT(360),
                                    RANDOM_FLOAT(50) * 0.1f + 5.0, 5);
                        SPAWN_UNPARENTED_WITH(YuyukoObjectMujuPromissoryNote, 1,
                                              muju_promissory_note_params_4);
                    }
                    for (int count = 0; count < 8; ++count) {
                        SET_PAYLOAD(muju_promissory_note_params_4, RANDOM_FLOAT(360),
                                    RANDOM_FLOAT(125) * 0.1f + 5.0, 6);
                        SPAWN_UNPARENTED_WITH(YuyukoObjectMujuPromissoryNote, 1,
                                              muju_promissory_note_params_4);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (color_alpha <= 245)
                    color_alpha += 10;
                else
                    color_alpha = 255;
            } else
                FADE_OR_RETIRE(5, 5);
            break;
        case 4:
            position_x = attack_state.opponent->position_x;
            position_y = attack_state.opponent->position_y + 100.0;
            scale_x = lookup_orientation_sine_quantized_abs(sequence_time * 6) * 0.25 + 1.0;
            scale_y = lookup_orientation_sine_quantized_abs(sequence_time * 6 + 45) * 0.25 + 1.0;
            if (flag_0 == 0) {
                if (color_alpha <= 235)
                    color_alpha += 20;
                else
                    color_alpha = 255;
                if (sequence_time >= 360) {
                    owner_character->dispatch_character_wave_handle(54);
                    SET_PAYLOAD(muju_promissory_note_params_5, 0, 0, 7);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectMujuPromissoryNote, 1,
                                          muju_promissory_note_params_5);
                    muju_promissory_note_params_5[2] = 8;
                    SPAWN_UNPARENTED_WITH(YuyukoObjectMujuPromissoryNote, 1,
                                          muju_promissory_note_params_5);
                    for (int count = 0; count < 16; ++count) {
                        SET_PAYLOAD(muju_promissory_note_params_5, RANDOM_FLOAT(360),
                                    RANDOM_FLOAT(25) + 7.0, 9);
                        SPAWN_UNPARENTED_WITH(YuyukoObjectMujuPromissoryNote, 1,
                                              muju_promissory_note_params_5);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (attack_state.opponent->attack_state.health <= 0 ||
                    emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0))
                    flag_0 = 1;
            }
            if (flag_0 == 1) {
                scale_x *= 0.98f;
                scale_x = scale_y;
                FADE_OR_RETIRE(5, 5);
            }
            break;
        case 5:
            rotation_z += spin_0;
            spin_0 *= 0.95f;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 6:
            spawn_params[SpawnParamSpeed] *= 0.95f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= 15) {
                SET_SCALE(scale_x * 0.98f);
                FADE_OR_RETIRE(10, 10);
            }
            break;
        case 7:
            if (sequence_time >= 2)
                attack_state.remaining_hits = 0;
            SET_SCALE(scale_x - 0.005f);
            if (sequence_time >= 20)
                FADE_OR_RETIRE(2, 2);
            break;
        case 8:
            SET_SCALE(scale_x + 0.2f);
            FADE_OR_RETIRE(15, 15);
            break;
        case 9:
            rotation_z += spin_0;
            spin_0 *= 0.95f;
            spawn_params[SpawnParamSpeed] *= 0.8f;
            velocity_y += accel_1;
            if (sequence_time >= 60) {
                accel_1 -= 0.01f;
                FADE_OR_RETIRE(2, 2);
            }
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectChouNoHane:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index <= 3) {
            if (owner_character->attack_state.health <= 0) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(chou_no_hane_params_4, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectChouNoHane, 1, chou_no_hane_params_4);
                }
                return;
            }
            if (attack_state.collision_result != 0 || sequence_time >= 180) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(chou_no_hane_params_3, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectChouNoHane, 1, chou_no_hane_params_3);
                }
                return;
            }
            spawn_params[SpawnParamSpeed] += 0.2f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
        }
        if (sequence_index >= 8 && sequence_index <= 11) {
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
        }
        if (sequence_index == 12) {
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            if (sequence_time % 3 == 0) {
                SET_PAYLOAD(chou_no_hane_params_2, 0, 0, 13);
                spawn_unparented_related_object(
                    YuyukoObjectChouNoHane, (RANDOM_FLOAT(50) - 25.0) + position_x,
                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1, chou_no_hane_params_2, 3);
            }
            if (position_x >= g_battle_camera.viewport_right ||
                position_x <= g_battle_camera.viewport_left ||
                position_y >= g_battle_camera.viewport_top) {
                retire();
                owner_character->dispatch_character_wave_handle(11);
                angle_1 = -atan2_degrees((attack_state.opponent->position_y + 100.0) - position_y,
                                         facing * (attack_state.opponent->position_x - position_x));
                float pattern = RANDOM_FLOAT(4);
                int n = 0;
                do {
                    SET_PAYLOAD(chou_no_hane_params, (n + angle_1) - 15.0, 0, pattern);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectChouNoHane, 1, chou_no_hane_params);
                    n += 15;
                } while (n < 45);
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 13) {
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y -= 0.1f;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectAgehaShisou:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || sequence_time >= 180) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(ageha_shisou_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoObjectAgehaShisou, 1, ageha_shisou_params);
                }
                return;
            }
            spawn_params[SpawnParamSpeed] -= 0.02f;
            if (spawn_params[SpawnParamSpeed] < 2.0f)
                spawn_params[SpawnParamSpeed] = 2;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
            break;
        case 12:
            if (state_0 == 0) {
                if (owner_character->attack_state.health <= 0) {
                    attack_state.remaining_hits = 0;
                    state_0 = 1;
                }
                scale_x += 0.5;
                if (scale_x >= 10.0f)
                    scale_x = 10;
                scale_y = scale_x;
                count_projectile_graze(0);
                count_recoverable_clash(3);
                publish_bounds_descriptor(0, scale_y * 5.0, scale_x * 100.0, scale_y * -5.0,
                                          rotation_z, 0, 0);
            }
            if (state_0 == 1) {
                scale_x *= 0.98f;
                scale_y *= 0.85f;
                FADE_OR_RETIRE(10, 10);
            }
            break;
        case 13:
            SET_SCALE(scale_x * 0.98f);
            if (scale_x <= 0.55f)
                FADE_OR_RETIRE(10, 10);
            break;
        case 14:
            if ((owner_character->current_action == YuyukoSpellAgehaShisou ||
                 owner_character->current_action == YuyukoSpellAgehaShisou + SpellAirborne) &&
                owner_character->sequence_index <= 1) {
                if (state_0 == 0) {
                    scale_y += 0.1f;
                    if (scale_y >= 1.0) {
                        scale_y = 1;
                        if (sequence_time >= 20)
                            state_0 = 1;
                    }
                }
                if (state_0 == 1) {
                    scale_x = (1.0 - ease_0) * 0.9f + 0.1f;
                    ease_0 *= 0.9f;
                }
                position_relative_to_owner_offsets(-20, 0);
            } else
                state_0 = 2;
            if (state_0 == 2) {
                scale_x *= 0.9f;
                FADE_OR_RETIRE(10, 10);
            }
            break;
        case 15:
            SET_SCALE(scale_x + spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.85f;
            if (spawn_params[SpawnParamSpeed] <= 0.05f)
                spawn_params[SpawnParamSpeed] = 0.05f;
            if (sequence_time >= 10)
                FADE_OR_RETIRE(10, 10);
            break;
        }
        if (OUTSIDE_BOUNDS(1880.0, -600.0f, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoObjectYuugaYuugatou:
        if (sequence_index == 1) {
            if (flag_0 == 0) {
                if (color_alpha <= 250)
                    color_alpha += 5;
                else {
                    color_alpha = 255;
                    attack_state.remaining_hits = 1;
                    flag_0 = 1;
                }
            } else {
                count_projectile_graze(0);
                if (sequence_time % 3 == 0) {
                    SET_PAYLOAD(yuuga_yuugatou_params, 0, 0, 3);
                    spawn_unparented_related_object(YuyukoObjectYuugaYuugatou,
                                                    (RANDOM_FLOAT(50) - 25.0) + position_x,
                                                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing,
                                                    -1, yuuga_yuugatou_params, 3);
                }
                if (attack_state.collision_result != 0 && ++count_1 >= 10) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
            }
            spawn_params[SpawnParamRadius1] -= 2.0;
            if (owner_character->attack_state.health <= 0 ||
                attack_state.opponent->attack_state.health <= 0) {
                next_sequence_block();
                return;
            }
            ++count_4;
            position_x = lookup_orientation_cosine_quantized_abs((count_4 * 6) +
                                                                 spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs((count_4 * 6) +
                                                               spawn_params[SpawnParamAngle0]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_y_1;
            if (spawn_params[SpawnParamRadius1] <= 100.0) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2) {
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
        }
        if (sequence_index == 3) {
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y += 0.1f;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoStoryObjectMeikaiMysterySpot: {
        switch (sequence_index) {
        case 0:
            if (flag_0 == 0) {
                if (color_alpha <= 245)
                    color_alpha += 10;
                else {
                    color_alpha = 255;
                    flag_0 = 1;
                    attack_state.remaining_hits = 1;
                }
            }
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (owner_character->attack_state.health <= 0) {
                select_sequence(2);
                return;
            }
            spawn_params[SpawnParamHeading] -= 2.0;
            spawn_params[SpawnParamRadius1] -= 3.0;
            if (spawn_params[SpawnParamRadius1] <= 150.0f) {
                if (g_battle_difficulty == DifficultyEasy) {
                    select_sequence(2);
                    flag_0 = 0;
                    return;
                }
                spawn_params[SpawnParamRadius1] = 150;
                attack_state.remaining_hits = 1;
                next_sequence_block();
                angle_3 = -atan2_degrees((attack_state.opponent->position_y + 100.0) - anchor_y_1,
                                         facing * (attack_state.opponent->position_x - anchor_x_0));
            }
            {
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    anchor_x_0;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    anchor_y_1;
            }
            if (sequence_time % 6 == 0) {
                SET_PAYLOAD(story_meikai_mystery_spot_params_2, 0, 0, 3);
                spawn_unparented_related_object(YuyukoStoryObjectMeikaiMysterySpot,
                                                (RANDOM_FLOAT(50) - 25.0) + position_x,
                                                (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1,
                                                story_meikai_mystery_spot_params_2, 3);
            }
            break;
        case 1:
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (attack_state.collision_result != 0 && ++count_0 >= 10) {
                attack_state.remaining_hits = 1;
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (owner_character->attack_state.health <= 0) {
                select_sequence(2);
                return;
            }
            speed_4 += 0.5;
            if (speed_4 >= 5.0f)
                speed_4 = 5;
            set_velocity_polar(angle_3, speed_4);
            anchor_x_0 += facing * velocity_x;
            anchor_y_1 += velocity_y;
            {
                spawn_params[SpawnParamHeading] -= 4.0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    anchor_x_0;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    anchor_y_1;
            }
            if (sequence_time >= 300) {
                select_sequence(2);
                return;
            }
            if (sequence_time % 6 == 0) {
                SET_PAYLOAD(story_meikai_mystery_spot_params, 0, 0, 3);
                spawn_unparented_related_object(YuyukoStoryObjectMeikaiMysterySpot,
                                                (RANDOM_FLOAT(50) - 25.0) + position_x,
                                                (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1,
                                                story_meikai_mystery_spot_params, 3);
            }
            break;
        case 2:
            velocity_y = velocity_x = 0;
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.96f);
            break;
        case 3:
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y += 0.1f;
            break;
        case 4:
            if (state_0 == 0) {
                if (color_alpha <= 245)
                    color_alpha += 10;
                else {
                    color_alpha = 255;
                    state_0 = 1;
                }
            }
            if (state_0 == 1 &&
                (owner_character->current_action != YuyukoMeikaiMysterySpotPattern ||
                 owner_character->sequence_index >= 2))
                state_0 = 2;
            if (state_0 == 2) {
                SET_SCALE(scale_x * 0.95f);
                FADE_OR_RETIRE(13, 13);
            } else
                position_relative_to_owner_offsets(50, 170);
            break;
        case 5:
            FADE_OR_RETIRE(15, 15);
            SET_SCALE(scale_x + 0.2f);
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    }
    case YuyukoStoryObjectChouNoHane:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0 || attack_state.health <= -700) {
                SET_PAYLOAD(story_chou_no_hane_params, 0, 0, 5);
                SPAWN_UNPARENTED_WITH(YuyukoStoryObjectChouNoHane, 1, story_chou_no_hane_params);
                retire();
                return;
            }
            if (sequence_time % 7 == 0) {
                SET_PAYLOAD(story_chou_no_hane_params_2, 0, 0, 3);
                spawn_unparented_related_object(YuyukoStoryObjectChouNoHane,
                                                (RANDOM_FLOAT(50) - 25.0) + position_x,
                                                (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1,
                                                story_chou_no_hane_params_2, 3);
            }
            if (position_x >= g_battle_camera.viewport_right ||
                position_x <= g_battle_camera.viewport_left ||
                position_y >= g_battle_camera.viewport_top || position_y <= 0.0) {
                if (position_x >= g_battle_camera.viewport_right ||
                    position_x <= g_battle_camera.viewport_left)
                    velocity_x = -velocity_x;
                if (position_y >= g_battle_camera.viewport_top || position_y <= 0.0)
                    velocity_y = -velocity_y;
                spawn_params[SpawnParamHeading] = -atan2_degrees(velocity_y, velocity_x);
                owner_character->dispatch_character_wave_handle(11);
                int n = 0;
                do {
                    SET_PAYLOAD(story_chou_no_hane_child_params_3,
                                (n + spawn_params[SpawnParamHeading]) - 15.0,
                                RANDOM_FLOAT(50) * 0.1f, 0);
                    SPAWN_UNPARENTED_WITH(YuyukoStoryObjectChouNoHaneChild, 1,
                                          story_chou_no_hane_child_params_3);
                    n += 15;
                } while (n < 45);
                story_chou_no_hane_child_params_3[2] = 5;
                SPAWN_UNPARENTED_WITH(YuyukoStoryObjectChouNoHane, 1,
                                      story_chou_no_hane_child_params_3);
                story_chou_no_hane_child_params_3[2] = 4;
                SPAWN_UNPARENTED_WITH(YuyukoStoryObjectChouNoHane, 1,
                                      story_chou_no_hane_child_params_3);
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] += 0.05f;
            break;
        case 2:
            velocity_y = velocity_x = 0;
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.96f);
            break;
        case 3:
            FADE_OR_RETIRE(13, 13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y -= 0.1f;
            break;
        case 4:
            FADE_OR_RETIRE(10, 10);
            SET_SCALE(scale_x * 0.98f);
            break;
        case 5:
            FADE_OR_RETIRE(20, 20);
            SET_SCALE(scale_x + 0.3f);
            break;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YuyukoStoryObjectChouNoHaneChild:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index <= 3) {
            if (owner_character->attack_state.health <= 0) {
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(story_chou_no_hane_child_params_2, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoStoryObjectChouNoHaneChild, 1,
                                          story_chou_no_hane_child_params_2);
                }
                {
                    retire();
                    return;
                }
            }
            if (attack_state.collision_result != 0) {
                retire();
                for (int count = 0; count < 3; ++count) {
                    SET_PAYLOAD(story_chou_no_hane_child_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(50) * 0.1f + 5.0, sequence_index + 4);
                    SPAWN_UNPARENTED_WITH(YuyukoStoryObjectChouNoHaneChild, 1,
                                          story_chou_no_hane_child_params);
                }
                return;
            }
            spawn_params[SpawnParamSpeed] += 0.05f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            rotation_z += spin_0;
            velocity_x *= 0.97f;
            velocity_y -= 0.15f;
            SET_SCALE(scale_x - 0.01f);
            if (sequence_time >= 15)
                FADE_OR_RETIRE(10, 10);
        }
        if (sequence_index >= 8 && sequence_index <= 11) {
            velocity_y = velocity_x = 0;
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.5 + 1.0);
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case Yuyuko::STORY_SPIRAL_EMITTER:
        switch (sequence_index) {
        case 0: {
            if (owner_character->attack_state.health <= 0) {
                select_sequence(2);
                velocity_y = velocity_x = 0;
                return;
            }
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_y_1;
            spawn_params[SpawnParamRadius1] -= 3.0;
            if (spawn_params[SpawnParamRadius1] < 100.0)
                spawn_params[SpawnParamRadius1] = 100;
            spawn_params[SpawnParamHeading] += 4.0;
            if (color_alpha <= 251)
                color_alpha += 4;
            else {
                color_alpha = 255;
                attack_state.remaining_hits = 1;
                next_sequence_block();
                return;
            }
        } break;
        case 1: {
            if (owner_character->attack_state.health <= 0) {
                select_sequence(2);
                velocity_y = velocity_x = 0;
                return;
            }
            if (sequence_time % 10 == 0) {
                SET_PAYLOAD(shot_b_params, RANDOM_FLOAT(360), RANDOM_FLOAT(50) * 0.1f + 5.0, 4);
                SPAWN_UNPARENTED_WITH(YuyukoObjectShotB, 1, shot_b_params);
            }
            count_projectile_graze(0);
            count_recoverable_clash(0);
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_y_1;
            spawn_params[SpawnParamRadius1] -= 3.0;
            if (spawn_params[SpawnParamRadius1] < 100.0)
                spawn_params[SpawnParamRadius1] = 100;
            spawn_params[SpawnParamHeading] += 4.0;
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        } break;
        case 2: {
            SET_SCALE(scale_x * 0.99f);
            FADE_OR_RETIRE(10, 10);
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case Yuyuko::STORY_HOVER_AURA:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != Yuyuko::STORY_HOVER) {
                retire();
                return;
            }
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            if (flag_0 == 0) {
                scale_x = (1.0 - ease_1) * 0.95f + 0.05f;
                scale_y = (1.0 - ease_0) * 0.95f + 0.05f;
                if (ease_0 > 0.0)
                    ease_0 *= 0.9f;
                if (sequence_time >= 20)
                    ease_0 = 0;
                if (sequence_time >= 30 && ease_1 > 0.0)
                    ease_1 *= 0.9f;
            }
            if (sequence_time % 120 == 60) {
                ease_1 = 0;
                SET_PAYLOAD(story_hover_aura_params, 0, 0, 1);
                SPAWN_UNPARENTED_WITH(Yuyuko::STORY_HOVER_AURA, -1, story_hover_aura_params);
            }
            break;
        case 1:
            if (owner_character->current_action != Yuyuko::STORY_HOVER) {
                retire();
                return;
            }
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            SET_SCALE(scale_x + growth_0);
            growth_0 *= 0.95f;
            FADE_OR_RETIRE(6, 6);
            break;
        case 2:
            if (owner_character->current_action != Yuyuko::STORY_HOVER ||
                owner_character->sequence_index != Yuyuko::STORY_HOVER_APPEARANCE) {
                retire();
                return;
            }
            SET_SCALE(scale_x + 0.01f);
            break;
        case 3: {
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         spawn_params[SpawnParamRadius1] * facing;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         100.0;
            spawn_params[SpawnParamRadius1] *= 0.97f;
        }
            SET_SCALE(scale_x * 0.99f);
            if (sequence_time >= 20)
                FADE_OR_RETIRE(10, 10);
            break;
        case 4:
            SET_SCALE(scale_x + growth_0);
            growth_0 *= 0.95f;
            if (sequence_time >= 20)
                FADE_OR_RETIRE(10, 10);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case FighterObjectGuardBarrier:
        rotation_z += 5.0;
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterCrouchingGuardFirst - 1 &&
                owner_character->current_action < FighterAirGuard) {
                position_x = facing * 57 + owner_character->position_x;
                position_y = owner_character->position_y + 60.0;
            }
            if (owner_character->current_action > FighterHitReactionLast &&
                owner_character->current_action < FighterCrouchingGuardFirst) {
                position_x = facing * 57 + owner_character->position_x;
                position_y = owner_character->position_y + 94.0;
            }
            if (owner_character->current_action == FighterAirGuard) {
                position_x = facing * 57 + owner_character->position_x;
                position_y = owner_character->position_y + 100.0;
            }
            if (owner_character->current_action < FighterStandingGuardFirst ||
                owner_character->current_action > FighterAirGuard) {
                next_sequence_block();
                owner_character->guard_barrier_spawned = 0;
            }
        }
        if (sequence_index == 1)
            FADE_OR_RETIRE(10, 10);
        if (advance_frame_and_dispatch())
            retire();
        return;
    default:
        advance_frame_and_dispatch();
        return;
    }
}

namespace th105 {
#undef STEP_POSITION
#undef SET_SCALE

} // namespace th105
