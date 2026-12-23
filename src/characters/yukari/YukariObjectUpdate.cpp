// 0x0058DB80: per-frame behaviour of each YukariObject action.
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/StrictFpMathPrimitives.hpp"
#include "battle/BattleCamera.hpp"
#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yukari/YukariActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define STEP_POSITION()                    \
    do {                                   \
        position_x += facing * velocity_x; \
        position_y += velocity_y;          \
    } while (0)
#define SET_SCALE(v) scale_y = scale_x = v
#define FADEGT(t, d)          \
    do {                      \
        if (color_alpha > t)  \
            color_alpha -= d; \
        else {                \
            retire();         \
            return;           \
        }                     \
    } while (0)
#define COLORFADE(t, d)         \
    do {                        \
        if (color_alpha >= t) { \
            color_alpha -= d;   \
            color_red -= d;     \
            color_green -= d;   \
        } else {                \
            retire();           \
            return;             \
        }                       \
    } while (0)
} // namespace th105

void YukariObject::update_action()
{
    float shot_c_params[3], shot_c_params_2[3], shot_c_params_3[3], tamatebako_params[3],
        tamatebako_params_2[3], itarutokoro_seizan_params[3], miwaku_no_esa_params[3],
        miwaku_no_esa_params_2[3], miwaku_no_esa_params_3[3], miwaku_no_esa_params_4[3],
        shot_stockpile_gap_params[3], shot_stockpile_gap_params_2[3], paired_orb_params[3],
        paired_orb_params_2[3], paired_orb_params_3[3], paired_orb_params_4[3],
        shijuu_kekkai_params[3], ran_yakumo_params[3], charming_shijuu_kekkai_params[3],
        charming_shijuu_kekkai_params_2[3], ran_yakumo_params_2[3], kyakkan_kekkai_params[3],
        kyakkan_kekkai_params_2[4], kyakkan_kekkai_params_3[4], kyakkan_kekkai_params_4[4],
        kyakkan_kekkai_params_5[4], kyakkan_kekkai_params_6[3], kyakkan_kekkai_params_7[3],
        hikouchuu_nest_params[3], addictive_bait_params[3], addictive_bait_params_2[3],
        abandoned_station_params[3], abandoned_station_params_2[3], abandoned_station_params_3[3],
        abandoned_station_params_4[3], story_split_everything_params[3], story_ambush_gap_params[3],
        story_crossfire_params[3], story_crossfire_params_2[3], miwaku_no_esa_params_5[3],
        miwaku_no_esa_params_6[3], story_finale_ring_params[3];
    float miwaku_no_esa_params_7[3], addictive_bait_params_3[3], story_crossfire_params_3[3],
        story_crossfire_params_4[3], story_crossfire_params_5[3], story_crossfire_params_6[3];
    switch (current_action) {
    case YukariObjectShotB:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (frame_index == 0) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 2)) {
                    retire();
                    return;
                }
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    velocity_y = velocity_x = 0;
                    return;
                }
                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (frame_index == 1) {
                SET_SCALE(scale_x * 0.85f);
                if (color_alpha >= 20)
                    color_alpha -= 20;
                else {
                    color_alpha = 0;
                    retire();
                    return;
                }
            }
            break;
        case 1:
            if (frame_index == 0) {
                if (sequence_time == 5)
                    release_auxiliary_renderer();
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 2)) {
                    retire();
                    return;
                }
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    velocity_y = velocity_x = 0;
                    return;
                }
                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (frame_index == 1) {
                SET_SCALE(scale_x * 0.85f);
                if (color_alpha >= 20)
                    color_alpha -= 20;
                else {
                    color_alpha = 0;
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (frame_index == 0) {
                if (sequence_time == 5)
                    release_auxiliary_renderer();
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 2)) {
                    retire();
                    return;
                }
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    velocity_y = velocity_x = 0;
                    return;
                }
                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (frame_index == 1) {
                SET_SCALE(scale_x * 0.85f);
                if (color_alpha >= 20)
                    color_alpha -= 20;
                else {
                    color_alpha = 0;
                    retire();
                    return;
                }
            }
            break;
        case 3:
            if (owner_character->current_action == FighterShot2B &&
                owner_character->frame_index <= 10)
                position_relative_to_owner_offsets(0, 0);
            else if (owner_character->current_action == FighterAirShot2B &&
                     owner_character->frame_index <= 11)
                position_relative_to_owner_offsets(0, 30);
            else if (frame_index <= 20) {
                set_sequence_frame(21);
                return;
            }
            break;
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 800.0, -120.0)) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectShotC:
        switch (sequence_index) {
        case 0:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                next_sequence_block();
                SET_SCALE(1.0);
                spawn_params[SpawnParamHeading] -= 90.0;
                spawn_params[SpawnParamSpeed] = 10;
                return;
            }
            break;
        case 1:
            if (sequence_time == 0)
                replace_secondary_animation(991, 5, 20, 1, 2);
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            count_projectile_graze(5);
            if (attack_state.collision_result != 0) {
                next_sequence_block();
                velocity_y = velocity_x = 0;
                SET_PAYLOAD(shot_c_params, RANDOM_FLOAT(360), 0, 3);
                SPAWN_UNPARENTED_WITH(YukariObjectShotC, 1, shot_c_params);
                shot_c_params[2] = 4;
                float n = 0;
                do {
                    shot_c_params[0] = RANDOM_FLOAT(360);
                    shot_c_params[1] = RANDOM_FLOAT(20) + 10.0;
                    SPAWN_UNPARENTED_WITH(YukariObjectShotC, 1, shot_c_params);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            spawn_params[SpawnParamSpeed] += 1.0;
            if (spawn_params[SpawnParamSpeed] > 30.0)
                spawn_params[SpawnParamSpeed] = 30;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1680.0, -400.0, 1400.0f, -520.0f)) {
                retire();
                return;
            }
            break;
        case 2:
            SET_SCALE(scale_x * 0.98f);
            if (sequence_time >= 10) {
                release_secondary_animation_renderer();
                COLORFADE(15, 15);
            } else {
                alpha_0 -= 25.0;
                if (alpha_0 <= 0.0)
                    alpha_0 = 0;
                set_secondary_animation_alpha(alpha_0);
            }
            break;
        case 3:
            scale_x += 0.3f;
            scale_y += 0.3f;
            COLORFADE(10, 10);
            break;
        case 4:
            if (sequence_time >= 20)
                COLORFADE(10, 10);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 5:
            if (sequence_time == 0)
                replace_secondary_animation(991, 5, 20, 1, 2);
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                select_sequence(7);
                sequence_time = 0;
                SET_SCALE(1.0);
                spawn_params[SpawnParamHeading] += 90.0;
                spawn_params[SpawnParamSpeed] = 10;
                count_0 = 0;
                return;
            }
            break;
        case 6:
            if (sequence_time == 0)
                replace_secondary_animation(991, 5, 20, 1, 2);
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                select_sequence(8);
                sequence_time = 0;
                SET_SCALE(1.0);
                spawn_params[SpawnParamHeading] -= 90.0;
                spawn_params[SpawnParamSpeed] = 10;
                count_0 = 0;
                return;
            }
            break;
        case 7:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            count_projectile_graze(5);
            if (attack_state.collision_result != 0) {
                next_sequence_block();
                velocity_y = velocity_x = 0;
                SET_PAYLOAD(shot_c_params_2, RANDOM_FLOAT(360), 0, 3);
                SPAWN_UNPARENTED_WITH(YukariObjectShotC, 1, shot_c_params_2);
                shot_c_params_2[2] = 4;
                float n = 0;
                do {
                    shot_c_params_2[0] = RANDOM_FLOAT(360);
                    shot_c_params_2[1] = RANDOM_FLOAT(20) + 10.0;
                    SPAWN_UNPARENTED_WITH(YukariObjectShotC, 1, shot_c_params_2);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            if (sequence_time >= spawn_params[SpawnParamDuration3] && count_0 == 0) {
                spawn_params[SpawnParamHeading] += 45.0;
                ++count_0;
            }
            spawn_params[SpawnParamSpeed] += 1.0;
            if (spawn_params[SpawnParamSpeed] > 30.0)
                spawn_params[SpawnParamSpeed] = 30;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1680.0, -400.0, 1400.0f, -520.0f)) {
                retire();
                return;
            }
            break;
        case 8:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            count_projectile_graze(5);
            if (attack_state.collision_result != 0) {
                next_sequence_block();
                velocity_y = velocity_x = 0;
                SET_PAYLOAD(shot_c_params_3, RANDOM_FLOAT(360), 0, 3);
                SPAWN_UNPARENTED_WITH(YukariObjectShotC, 1, shot_c_params_3);
                shot_c_params_3[2] = 4;
                float n = 0;
                do {
                    shot_c_params_3[0] = RANDOM_FLOAT(360);
                    shot_c_params_3[1] = RANDOM_FLOAT(20) + 10.0;
                    SPAWN_UNPARENTED_WITH(YukariObjectShotC, 1, shot_c_params_3);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            if (sequence_time >= spawn_params[SpawnParamDuration3] && flag_0 == 0) {
                flag_0 = 1;
                spawn_params[SpawnParamHeading] -= 45.0;
            }
            spawn_params[SpawnParamSpeed] += 1.0;
            if (spawn_params[SpawnParamSpeed] > 30.0)
                spawn_params[SpawnParamSpeed] = 30;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1680.0, -400.0, 1400.0f, -520.0f)) {
                retire();
                return;
            }
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectTamatebako:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst && frame_index <= 20) {
                set_sequence_frame(21);
                return;
            }
            if (frame_timer == 0 && frame_index == 10) {
                SET_PAYLOAD(tamatebako_params, 0, 0, 1);
                SPAWN_UNPARENTED_WITH(YukariObjectTamatebako, 1, tamatebako_params);
            }
            break;
        case 1:
        case 2:
        case 3:
            if (frame_index == 0) {
                velocity_y -= 0.5;
                if (velocity_y + position_y <= stage_surface_height_at_x(this)) {
                    release_auxiliary_renderer();
                    velocity_y = 0;
                    position_y = stage_surface_height_at_x(this);
                    next_sequence_frame();
                    owner_character->publish_battle_layout_scalar(5);
                    owner_character->dispatch_character_wave_handle(11);
                    tamatebako_params_2[2] = 4;
                    float n = 0;
                    do {
                        tamatebako_params_2[0] = n * 60.0 - 20.0 + RANDOM_FLOAT(40);
                        tamatebako_params_2[1] = RANDOM_FLOAT(8) + 20.0;
                        if (tamatebako_params_2[0] < 0.0 || tamatebako_params_2[0] > 180.0f)
                            side_0 = -1;
                        else
                            side_0 = 1;
                        SPAWN_UNPARENTED_WITH(YukariObjectTamatebako, side_0, tamatebako_params_2);
                        n += 1.0;
                    } while (n < 6.0f);
                }
            }
            if (frame_index == 1)
                FADE_OR_RETIRE(5, 5);
            STEP_POSITION();
            break;
        case 4:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            FADE_OR_RETIRE(10, 10);
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            break;
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -120.0) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(1))
            retire();
        return;
    case YukariObjectItarutokoroSeizan:
        switch (sequence_index) {
        case 0: {
            if (state_0 == 0) {
                SET_SCALE(growth_0 + scale_x);
                growth_0 *= 0.8f;
                if (growth_0 <= 0.01f)
                    growth_0 = 0;
                if (sequence_time == 2) {
                    float n = 0;
                    do {
                        SET_PAYLOAD(itarutokoro_seizan_params, n * 10.0 - 30.0, 35, 1);
                        spawn_unparented_related_object(
                            YukariObjectItarutokoroSeizan,
                            facing * (lookup_orientation_cosine_quantized_abs(
                                          -itarutokoro_seizan_params[0]) *
                                          100.0 -
                                      100.0) +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-itarutokoro_seizan_params[0]) *
                                    100.0 +
                                position_y,
                            facing, 1, itarutokoro_seizan_params, 3);
                        n += 1.0;
                    } while (n < 7.0);
                }
            } else {
                scale_x *= 0.85f;
                scale_y += 0.1f;
                if (scale_x <= 0.01f) {
                    retire();
                    return;
                }
            }
            if (owner_character->current_action != YukariSkillItarutokoroSeizan ||
                (owner_character->sequence_index == 0 && owner_character->frame_index >= 8) ||
                (owner_character->sequence_index == 1 && owner_character->frame_index >= 6))
                state_0 = 1;
        } break;
        case 1: {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            count_projectile_graze(0);
            if (sequence_time >= 4 && state_0 == 0) {
                if (state_4 == 0)
                    state_4 = attack_state.remaining_hits != 0 ? 2 : 1;
                attack_state.remaining_hits = 0;
                spawn_params[SpawnParamSpeed] *= 0.25;
                if (spawn_params[SpawnParamSpeed] <= 0.01f) {
                    spawn_params[SpawnParamSpeed] = 0;
                    attack_state.remaining_hits = 0;
                    state_0 = 1;
                    sequence_time = 0;
                }
                if (owner_character->current_action != YukariSkillItarutokoroSeizan) {
                    state_0 = 1;
                    attack_state.remaining_hits = 0;
                    sequence_time = 0;
                }
            }
            if (state_0 == 1 && (sequence_time >= 20 ||
                                 owner_character->current_action != YukariSkillItarutokoroSeizan)) {
                state_0 = 2;
                if (sequence_time >= 20 &&
                    owner_character->skill_levels[YukariLevelItarutokoroSeizan] >= 4 &&
                    state_4 == 2) {
                    state_0 = 3;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                sequence_time = 0;
            }
            if (state_0 == 2) {
                spawn_params[SpawnParamSpeed] = -40;
                if (sequence_time >= 10) {
                    retire();
                    return;
                }
            }
            if (state_0 == 3) {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 2)) {
                    retire();
                    return;
                }
                set_velocity_polar(
                    spawn_params[SpawnParamHeading],
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                            10.0 +
                        20.0);
                count_projectile_graze(0);
                if (attack_state.remaining_hits <= 0)
                    FADE_OR_RETIRE(5, 5);
                if (position_x > 1680.0 || position_x < -400.0) {
                    retire();
                    return;
                }
            }
            STEP_POSITION();
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectMiwakuNoEsa:
        switch (sequence_index) {
        case 0:
            rotation_z += 3.0;
            if (sequence_time >= 80) {
                SET_SCALE(scale_x + 0.2f);
                COLORFADE(25, 25);
            } else {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                    retire();
                    return;
                }
                if (sequence_time % 6 == 0) {
                    SET_PAYLOAD(miwaku_no_esa_params, rotation_z, scale_x, 3);
                    SPAWN_UNPARENTED_WITH(YukariObjectMiwakuNoEsa, 1, miwaku_no_esa_params);
                }
                if (sequence_time == 40 || sequence_time == 45 || sequence_time == 50 ||
                    (sequence_time == 55 &&
                     owner_character->skill_levels[YukariLevelMiwakuNoEsa] >= 4)) {
                    SET_PAYLOAD(miwaku_no_esa_params_2, RANDOM_FLOAT(360), 80.0 - sequence_time, 1);
                    spawn_unparented_related_object(
                        YukariObjectMiwakuNoEsa,
                        lookup_orientation_cosine_quantized_abs(180.0f -
                                                                miwaku_no_esa_params_2[0]) *
                                1280.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(180.0f - miwaku_no_esa_params_2[0]) *
                                1280.0 +
                            position_y,
                        facing, 1, miwaku_no_esa_params_2, 3);
                    owner_character->dispatch_character_wave_handle(22);
                }
                SET_SCALE(1.0 - ease_0);
                ease_0 *= 0.9f;
            }
            break;
        case 1: {
            float width = 18.0 - ease_0;
            scale_x = width + width;
            scale_y *= 0.95f;
            ease_0 *= 0.8f;
            if (color_green >= 3) {
                color_red -= 3;
                color_green -= 3;
            } else {
                color_red = 0;
                color_green = 0;
            }
            if (sequence_time == spawn_params[SpawnParamSpeed]) {
                SET_PAYLOAD(miwaku_no_esa_params_3, spawn_params[SpawnParamHeading], 80, 2);
                SPAWN_UNPARENTED_WITH(YukariObjectMiwakuNoEsa, 1, miwaku_no_esa_params_3);
            }
            if (scale_y <= 0.005f) {
                retire();
                return;
            }
            break;
        }
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_x += 0.75;
            scale_y *= 0.98f;
            if (sequence_time >= 40) {
                attack_state.remaining_hits = 0;
                COLORFADE(5, 5);
            }
            STEP_POSITION();
            break;
        case 3:
            rotation_z -= 3.0;
            SET_SCALE(scale_x + 0.1f);
            COLORFADE(10, 10);
            break;
        case 4:
            rotation_z += 3.0;
            if (sequence_time >= 80) {
                SET_SCALE(scale_x + 0.2f);
                COLORFADE(25, 25);
            } else {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                    retire();
                    return;
                }
                if (sequence_time % 6 == 0) {
                    SET_PAYLOAD(miwaku_no_esa_params_4, rotation_z, scale_x, 3);
                    SPAWN_UNPARENTED_WITH(YukariObjectMiwakuNoEsa, 1, miwaku_no_esa_params_4);
                }
                if (sequence_time == 40 || sequence_time == 45 || sequence_time == 50 ||
                    sequence_time == 55 || sequence_time == 60 ||
                    (sequence_time == 65 &&
                     owner_character->skill_levels[YukariLevelMiwakuNoEsa] >= 4)) {
                    SET_PAYLOAD(miwaku_no_esa_params_7, RANDOM_FLOAT(360), 80.0 - sequence_time, 1);
                    spawn_unparented_related_object(
                        YukariObjectMiwakuNoEsa,
                        lookup_orientation_cosine_quantized_abs(180.0f -
                                                                miwaku_no_esa_params_7[0]) *
                                1280.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(180.0f - miwaku_no_esa_params_7[0]) *
                                1280.0 +
                            position_y,
                        facing, 1, miwaku_no_esa_params_7, 3);
                    owner_character->dispatch_character_wave_handle(22);
                }
                SET_SCALE(1.0 - ease_0);
                ease_0 *= 0.9f;
            }
            break;
        case 5:
            rotation_z -= 6.0;
            SET_SCALE(scale_x + 0.15f);
            COLORFADE(20, 20);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectZenjiYouchouB:
        if (sequence_index == 0) {
            rotation_z += 20.0;
            if (flag_0 == 0) {
                if (owner_character->current_action == YukariSkillZenjiYouchou ||
                    owner_character->current_action == YukariSkillZenjiYouchou + SkillStrong) {
                    position_relative_to_owner_offsets(0, 135);
                    if ((owner_character->current_action == YukariSkillZenjiYouchou &&
                         owner_character->sequence_index >= 2) ||
                        (owner_character->current_action == YukariSkillZenjiYouchou + SkillStrong &&
                         owner_character->sequence_index >= 2)) {
                        flag_0 = 1;
                        return;
                    }
                } else
                    flag_0 = 1;
            } else
                FADE_OR_RETIRE(20, 20);
        }
        if (sequence_index == 1) {
            rotation_z -= 20.0;
            if (flag_0 == 0) {
                if (owner_character->current_action == YukariSkillZenjiYouchou ||
                    owner_character->current_action == YukariSkillZenjiYouchou + SkillStrong) {
                    position_relative_to_owner_offsets(0, 135);
                    if ((owner_character->current_action == YukariSkillZenjiYouchou &&
                         owner_character->sequence_index >= 2) ||
                        (owner_character->current_action == YukariSkillZenjiYouchou + SkillStrong &&
                         owner_character->sequence_index >= 2)) {
                        flag_0 = 1;
                        return;
                    }
                } else
                    flag_0 = 1;
            } else
                FADE_OR_RETIRE(20, 20);
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectGensouManjiGasa:
        rotation_z += 20.0;
        if (sequence_index == 0 || sequence_index == 2) {
            if (owner_character->current_action != YukariSkillGensouManjiGasa &&
                owner_character->current_action != YukariSkillGensouManjiGasa + SkillStrong) {
                next_sequence_block();
                return;
            }
            if (attack_state.collision_result != 0 && ++count_0 >= 10) {
                count_0 = 0;
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }
            if (owner_character->sequence_index == 1 ||
                (owner_character->sequence_index == 2 && owner_character->frame_index <= 7))
                position_relative_to_owner_offsets(0, 135);
            if (owner_character->sequence_index == 2 && owner_character->frame_index == 8) {
                attack_state.collision_result = 0;
                if (owner_character->skill_levels[YukariLevelGensouManjiGasa] >= 4)
                    attack_state.remaining_hits = 5;
                if (owner_character->skill_levels[YukariLevelGensouManjiGasa] <= 3)
                    attack_state.remaining_hits = 4;
                if (owner_character->skill_levels[YukariLevelGensouManjiGasa] <= 1)
                    attack_state.remaining_hits = 3;
                sequence_time = 0;
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 1 || sequence_index == 3) {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (attack_state.remaining_hits <= 0 || sequence_time >= 120) {
                attack_state.remaining_hits = 0;
                spawn_params[SpawnParamSpeed] *= 0.85f;
                FADE_OR_RETIRE(10, 10);
            } else {
                spawn_params[SpawnParamSpeed] += 0.5;
                if (spawn_params[SpawnParamSpeed] > 15.0)
                    spawn_params[SpawnParamSpeed] = 15;
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0) {
                if (count_1 == 0) {
                    spawn_params[SpawnParamSpeed] = 1;
                    ++count_1;
                } else if (++count_1 >= 10) {
                    attack_state.collision_result = 0;
                    count_1 = 0;
                }
            }
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case Yukari::SHOT_STOCKPILE_GAP:
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1000.0, -120.0)) {
            retire();
            return;
        }
        switch (sequence_index) {
        case Yukari::CAPTURE_GAP_OPENING:
        case Yukari::CAPTURE_GAP_ACTIVE:
        case Yukari::CAPTURE_GAP_CLOSING:
            if (sequence_index <= 1 &&
                emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 8)) {
                retire();
                return;
            }
            if (sequence_index == Yukari::CAPTURE_GAP_OPENING) {
                scale_x += 0.1f;
                if (scale_x >= 1.0) {
                    scale_x = 1;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == Yukari::CAPTURE_GAP_ACTIVE) {
                if (attack_state.collision_result == th105::CollisionClashResisted) {
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    ++owner_character->stored_shot_count;
                    if (owner_character->skill_levels[YukariLevelChinsekiSouryuu] >= 4)
                        ++owner_character->stored_shot_count;
                    if (owner_character->stored_shot_count >= 14)
                        owner_character->stored_shot_count = 13;
                }
                if (sequence_time >=
                    (owner_character->skill_levels[YukariLevelChinsekiSouryuu] + 4) * 15) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == Yukari::CAPTURE_GAP_CLOSING) {
                scale_x *= 0.85f;
                if (scale_x <= 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case Yukari::RELEASE_GAP:
            if (state_0 <= 1 && emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 8)) {
                owner_character->stored_shot_count = 0;
                {
                    retire();
                    return;
                }
            }
            if (state_0 == 0) {
                scale_x += 0.1f;
                if (scale_x >= 1.0) {
                    scale_x = 1;
                    state_0 = 1;
                    sequence_time = 0;
                    return;
                }
            }
            if (state_0 == 1 && sequence_time % 5 == 0) {
                if (owner_character->stored_shot_count >= 1) {
                    owner_character->dispatch_character_wave_handle(1);
                    SET_PAYLOAD(shot_stockpile_gap_params, RANDOM_FLOAT(360), 12,
                                Yukari::RELEASED_SHOT);
                    SPAWN_UNPARENTED_WITH(Yukari::SHOT_STOCKPILE_GAP, 1, shot_stockpile_gap_params);
                    --owner_character->stored_shot_count;
                } else {
                    state_0 = 2;
                    return;
                }
            }
            if (state_0 == 2) {
                scale_x *= 0.85f;
                if (scale_x <= 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            // Compares the cached WORD with 5.
            if (sequence_index == 5)
                scale_x *= 0.85f;
            break;
        case Yukari::RELEASED_SHOT:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                retire();
                return;
            }
            if (sequence_time == 0)
                replace_secondary_animation(991, 20, 10, 1, 2);
            if (state_0 == 0) {
                spawn_params[SpawnParamSpeed] -= 0.5;
                if (spawn_params[SpawnParamSpeed] < 0.0) {
                    spawn_params[SpawnParamSpeed] = 0;
                    state_0 = 1;
                    turn_heading_toward_related(0, 180, 100);
                }
            } else {
                spawn_params[SpawnParamSpeed] += 1.0;
                if (spawn_params[SpawnParamSpeed] > 30.0)
                    spawn_params[SpawnParamSpeed] = 30;
                turn_heading_toward_related(0, 0.5f, 100);
            }
            if (attack_state.remaining_hits == 0) {
                retire();
                SET_PAYLOAD(shot_stockpile_gap_params_2, 0, 0, Yukari::RELEASED_SHOT_FADE);
                SPAWN_UNPARENTED_WITH(Yukari::SHOT_STOCKPILE_GAP, 1, shot_stockpile_gap_params_2);
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case Yukari::RELEASED_SHOT_FADE:
            if (color_alpha < 30) {
                retire();
                return;
            }
            SET_SCALE(scale_x + 0.2f);
            color_alpha -= 30;
            color_green -= 30;
            color_red -= 30;
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(Yukari::RELEASE_GAP)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(6))
            retire();
        return;
    case Yukari::PAIRED_ORB:
        switch (sequence_index) {
        case 0:
            scale_x = lookup_orientation_cosine_quantized_abs(sequence_time * 5.0) * 0.25 + 0.75;
            scale_y =
                lookup_orientation_cosine_quantized_abs(sequence_time * 5.0 + 135.0f) * 0.25 + 0.75;
            if (spawn_params[SpawnParamSpeed] == 1.0)
                rotation_z += 0.5;
            if (spawn_params[SpawnParamSpeed] == 2.0f)
                rotation_z -= 0.5;
            if (sequence_time % 60 == 0) {
                SET_PAYLOAD(
                    paired_orb_params, RANDOM_FLOAT(360),
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(10) - 5)) * 0.2f,
                    4);
                spawn_parented_related_object(Yukari::PAIRED_ORB, position_x, position_y, facing, 1,
                                              paired_orb_params, 3);
            }
            if (flag_4 == 1 && emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 4)) {
                owner_character->paired_orb_count = 0;
                {
                    retire();
                    return;
                }
            }
            if (owner_character->paired_orb_count == 0) {
                next_sequence_block();
                return;
            }
            if (owner_character->attack_state.health <= 0 ||
                attack_state.opponent->attack_state.health <= 0) {
                owner_character->paired_orb_count = 0;
                next_sequence_block();
                return;
            }
            if (owner_character->paired_orb_count == 2) {
                flag_4 = 1;
                if (owner_character->sequence_index == 0 && owner_character->frame_index == 0 &&
                    owner_character->current_action >= Yukari::CAST_PAIRED_ORB_B &&
                    owner_character->current_action <= YukariSkillMatterAntimatterUniverse + 4) {
                    owner_character->paired_orb_count = 0;
                    next_sequence_block();
                    return;
                }
                if (spawn_params[SpawnParamSpeed] == 1.0) {
                    spawn_params[SpawnParamHeading] =
                        -atan2_degrees(owner_character->paired_orb_y[1] - position_y,
                                       facing * (owner_character->paired_orb_x[1] - position_x));
                    owner_character->paired_orb_x[0] = position_x;
                    owner_character->paired_orb_y[0] = position_y;
                }
                if (spawn_params[SpawnParamSpeed] == 2.0f) {
                    spawn_params[SpawnParamHeading] =
                        -atan2_degrees(owner_character->paired_orb_y[0] - position_y,
                                       facing * (owner_character->paired_orb_x[0] - position_x));
                    owner_character->paired_orb_x[1] = position_x;
                    owner_character->paired_orb_y[1] = position_y;
                }
                if (square_float_value(owner_character->paired_orb_y[0] -
                                       owner_character->paired_orb_y[1]) +
                        square_float_value(owner_character->paired_orb_x[0] -
                                           owner_character->paired_orb_x[1]) <=
                    square_int_value(10)) {
                    if (spawn_params[SpawnParamSpeed] == 2.0f) {
                        SET_PAYLOAD(paired_orb_params_2, 0, 0, 2);
                        spawn_unparented_related_object(
                            Yukari::PAIRED_ORB,
                            (owner_character->paired_orb_x[1] + position_x) * 0.5,
                            (owner_character->paired_orb_y[1] + position_y) * 0.5, facing, 1,
                            paired_orb_params_2, 3);
                        owner_character->paired_orb_count = 0;
                        owner_character->dispatch_character_wave_handle(20);
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        retire();
                        return;
                    }
                }
                speed_0 += 0.3f;
                double limit =
                    2.0 + owner_character->skill_levels[YukariLevelMatterAntimatterUniverse] * 2.0;
                if (speed_0 >= limit)
                    speed_0 = limit;
                set_velocity_polar(spawn_params[SpawnParamHeading], speed_0);
                STEP_POSITION();
            }
            break;
        case 1:
            if (spawn_params[SpawnParamSpeed] == 1.0)
                rotation_z += 10.0;
            if (spawn_params[SpawnParamSpeed] == 2.0f)
                rotation_z -= 10.0;
        case 3:
            scale_x *= 0.85f;
            scale_y += 0.1f;
            if (scale_x <= 0.01f) {
                retire();
                return;
            }
            break;
        case 2:
            count_projectile_graze(0);
            if (scale_0 != 1.0) {
                scale_0 = lookup_orientation_sine_quantized_abs(sequence_time * 15);
                if (scale_0 == 1.0) {
                    attack_state.remaining_hits = 10;
                    sequence_time = 0;
                }
            } else {
                if (attack_state.remaining_hits <= 0 ||
                    sequence_time >=
                        ((owner_character->skill_levels[YukariLevelMatterAntimatterUniverse] >= 4) +
                         2) *
                            30) {
                    next_sequence_block();
                    return;
                }
                if (attack_state.collision_result != 0 && ++count_0 >= 5) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
                if (sequence_time % 3 == 0) {
                    SET_PAYLOAD(paired_orb_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(20) + 10.0, 5);
                    SPAWN_UNPARENTED_WITH(Yukari::PAIRED_ORB, 1, paired_orb_params_3);
                }
                if (sequence_time % 7 == 0) {
                    SET_PAYLOAD(paired_orb_params_4, RANDOM_FLOAT(360),
                                static_cast<unsigned>(selector_random_roll(20) - 10), 6);
                    spawn_parented_related_object(Yukari::PAIRED_ORB, position_x, position_y,
                                                  facing, 1, paired_orb_params_4, 3);
                }
            }
            scale_x = (lookup_orientation_cosine_quantized_abs(sequence_time * 50.0) * 0.5 + 1.5) *
                      scale_0;
            scale_y =
                (lookup_orientation_cosine_quantized_abs(sequence_time * 50.0 + 135.0f) * 0.5 +
                 1.5) *
                scale_0;
            break;
        case 4:
            SET_SCALE(scale_x + 0.01f);
            rotation_z += spawn_params[SpawnParamSpeed];
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            FADEGT(2, 2);
            break;
        case 5:
            if (sequence_time >= 20)
                COLORFADE(10, 10);
            spawn_params[SpawnParamSpeed] *= 0.85f;
            scale_x *= 0.9f;
            scale_y += 0.2f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 6:
            SET_SCALE(growth_0 + scale_x);
            growth_0 *= 0.95f;
            rotation_z += spawn_params[SpawnParamSpeed];
            FADEGT(10, 10);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectGensouKyousouAna:
        switch (sequence_index) {
        case 0: {
            if (flag_0 == 0) {
                short owner_action = owner_character->current_action;
                if (owner_action == YukariSkillGensouKyousouAna ||
                    owner_action == YukariSkillGensouKyousouAna + SkillStrong ||
                    owner_action == YukariSkillGensouKyousouAna + SkillAirborne ||
                    owner_action == YukariSkillGensouKyousouAna + SkillAirborneStrong) {
                    position_relative_to_owner_offsets(0, 100);
                    if (owner_character->frame_index <= 4 && owner_character->sequence_index == 0) {
                        scale_x += growth_0;
                        growth_0 *= 0.9f;
                    }
                    if (owner_character->frame_index == 5 && owner_character->sequence_index == 0)
                        scale_x *= 0.8f;
                    if (owner_character->frame_index == 6 && owner_character->sequence_index == 0) {
                        retire();
                        return;
                    }
                } else
                    flag_0 = 1;
            }
            if (flag_0 == 1) {
                scale_x *= 0.8f;
                if (scale_x <= 0.01f) {
                    retire();
                    return;
                }
            }
        } break;
        case 1: {
            scale_x += growth_0;
            growth_0 *= 0.9f;
            if (growth_0 <= 0.01f ||
                (owner_character->current_action != YukariSkillGensouKyousouAna &&
                 owner_character->current_action != YukariSkillGensouKyousouAna + SkillAirborne)) {
                owner_character->release_auxiliary_renderer();
                FADE_OR_RETIRE(5, 5);
            }
        } break;
        case 2: {
            if (sequence_time >= 10)
                owner_character->release_auxiliary_renderer();
            if (owner_character->current_action != YukariSkillGensouKyousouAna + SkillStrong &&
                owner_character->current_action !=
                    YukariSkillGensouKyousouAna + SkillAirborneStrong) {
                owner_character->release_auxiliary_renderer();
                if (frame_index <= 20) {
                    set_sequence_frame(21);
                    return;
                }
            }
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectNikutaiBunkaiKi:
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.hit_stop == 0)
                rotation_z += 20.0;
            if (parent_object != 0) {
                position_x = facing * parent_object->velocity_x + parent_object->position_x;
                position_y = parent_object->position_y + 130.0f + parent_object->velocity_y;
                aux_sprite->position_y = stage_surface_height_at_x(this);
            } else {
                release_auxiliary_renderer();
                position_x = facing * owner_character->velocity_x + owner_character->position_x;
                position_y = owner_character->position_y + 130.0f + owner_character->velocity_y;
                if (owner_character->current_action != YukariSkillNikutaiBunkaiKi &&
                    owner_character->current_action != YukariSkillNikutaiBunkaiKi + SkillStrong) {
                    retire();
                    return;
                }
                if (owner_character->sequence_index == 3)
                    FADE_OR_RETIRE(20, 20);
            }
            break;
        case 1:
        case 6:
            if (owner_character->current_action == YukariSkillNikutaiBunkaiKi ||
                owner_character->current_action == YukariSkillNikutaiBunkaiKi + SkillStrong) {
                position_x = owner_character->position_x;
                position_y = owner_character->position_y;
            }
            break;
        case 2:
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            if ((owner_character->current_action != YukariSkillNikutaiBunkaiKi &&
                 owner_character->current_action != YukariSkillNikutaiBunkaiKi + SkillStrong) ||
                (owner_character->current_action == YukariSkillNikutaiBunkaiKi &&
                 owner_character->sequence_index != 0) ||
                (owner_character->current_action == YukariSkillNikutaiBunkaiKi + SkillStrong &&
                 owner_character->sequence_index != 0)) {
                next_sequence_block();
                return;
            }
            break;
        case 4:
            rotation_z += spin_0;
            spin_0 *= 0.95f;
            SET_SCALE(scale_x + spawn_params[SpawnParamGrowth1]);
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            FADE_OR_RETIRE(5, 5);
            break;
        case 5:
            velocity_y = -20;
            position_x = owner_character->position_x;
            if (position_y <= owner_character->position_y - 230.0) {
                retire();
                return;
            }
            position_y += velocity_y;
            break;
        case 7:
            if (owner_character->current_action == YukariSkillNikutaiBunkaiKi ||
                owner_character->current_action == YukariSkillNikutaiBunkaiKi + SkillStrong) {
                position_x = owner_character->position_x;
                position_y = stage_surface_height_at_x(owner_character);
            }
            if ((owner_character->current_action != YukariSkillNikutaiBunkaiKi &&
                 owner_character->current_action != YukariSkillNikutaiBunkaiKi + SkillStrong) ||
                (owner_character->current_action == YukariSkillNikutaiBunkaiKi &&
                 owner_character->sequence_index >= 2) ||
                (owner_character->current_action == YukariSkillNikutaiBunkaiKi + SkillStrong &&
                 owner_character->sequence_index >= 2)) {
                next_sequence_block();
                return;
            }
            break;
        case 9:
            position_x = owner_character->position_x;
            velocity_y -= 0.5;
            rotation_z -= 40.0;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            offset_0 += velocity_y;
            position_y = offset_0 + owner_character->position_y;
            owner_character->rotation_z = rotation_z;
            if (offset_0 >= 0.0) {
                owner_character->select_sequence(2);
                owner_character->position_x = position_x;
                owner_character->position_y = position_y;
                owner_character->velocity_y = velocity_y;
                owner_character->acceleration_y = 1;
                retire();
                return;
            }
            break;
        case 10:
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + offset_0;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            offset_0 += 20.0;
            if (offset_0 > -115.0)
                offset_0 = -115;
            if (owner_character->attack_state.hit_stop == 0)
                rotation_z -= 40.0;
            if (owner_character->current_action != YukariSkillNikutaiBunkaiKi + SkillStrong) {
                retire();
                return;
            }
            if (owner_character->sequence_index == 1 && owner_character->frame_index == 2) {
                next_sequence_block();
                velocity_y = 17.5f;
            }
            break;
        case 11:
            position_x = owner_character->position_x;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            velocity_y -= 0.5;
            rotation_z -= 40.0;
            offset_0 += velocity_y;
            position_y = offset_0 + owner_character->position_y;
            owner_character->rotation_z = rotation_z;
            if (offset_0 >= 0.0) {
                owner_character->select_sequence(2);
                owner_character->position_x = position_x;
                owner_character->position_y = position_y;
                owner_character->velocity_y = velocity_y;
                owner_character->acceleration_y = 1;
                retire();
                return;
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(4)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(9))
            retire();
        return;
    case YukariObjectMelee:
        switch (sequence_index) {
        case 0:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttackFarA) {
                retire();
                return;
            }
            break;
        case 1:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAirAttackA &&
                owner_character->current_action != FighterDashShotB) {
                retire();
                return;
            }
            break;
        case 2:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterDashAttackA &&
                owner_character->current_action != FighterAirAttack8A) {
                retire();
                return;
            }
            break;
        case 3:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAirAttack6A) {
                retire();
                return;
            }
            break;
        case 5:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttackAAA &&
                owner_character->current_action != FighterAttackAAAA) {
                retire();
                return;
            }
            break;
        case 6:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttack3A &&
                owner_character->current_action != FighterDashShotC) {
                retire();
                return;
            }
            break;
        }
        if (owner_character->attack_state.hit_stop == 0 && advance_frame_and_dispatch()) {
            retire();
            return;
        }
        if (frame_index == 0 && frame_timer == 0)
            retire();
        return;
    case YukariObjectFightergrounddashback:
        switch (sequence_index) {
        case 0: {
            velocity_y -= 0.1f;
            if (sequence_time >= 60)
                FADE_OR_RETIRE(10, 10);
        } break;
        case 1: {
            if (owner_character->current_action != FighterGroundDashBack) {
                retire();
                return;
            }
            velocity_y -= 0.1f;
            if (velocity_y + position_y <= stage_surface_height_at_x(this)) {
                retire();
                owner_character->select_sequence(6);
                owner_character->facing = facing;
                return;
            }
        } break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectShijuuKekkai:
        switch (sequence_index) {
        case 0: {
            rotation_z -= 10.0;
            if (owner_character->current_action == YukariSpellShijuuKekkai) {
                if (scale_x != 1.0) {
                    SET_SCALE(lookup_orientation_sine(sequence_time * 18));
                    if (scale_x == 1.0) {
                        unread_short_0 = 1;
                        attack_state.remaining_hits = 1;
                    }
                }
                if (sequence_time % 5 == 0) {
                    SET_PAYLOAD(shijuu_kekkai_params, rotation_z, scale_x, 2);
                    SPAWN_UNPARENTED_WITH(YukariObjectShijuuKekkai, 1, shijuu_kekkai_params);
                }
                if (owner_character->frame_index <= 6) {
                    position_relative_to_owner_offsets(150, 145);
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                        count_1 = 0;
                        attack_state.collision_result = 0;
                        attack_state.remaining_hits = 1;
                    }
                } else {
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    next_sequence_block();
                    return;
                }
            } else {
                next_sequence_block();
                attack_state.remaining_hits = 0;
            }
        } break;
        case 1:
            rotation_z -= 10.0;
            if (sequence_time == 2)
                attack_state.remaining_hits = 0;
            if (sequence_time >= 2)
                FADE_OR_RETIRE(15, 15);
            break;
        case 2: {
            SET_SCALE(scale_x + 0.025f);
            rotation_z -= 5.0;
            COLORFADE(10, 10);
            set_velocity_polar(-30, 3);
            STEP_POSITION();
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectRanYakumo:
        if (sequence_index < 3) {
            if (owner_character->current_action >= FighterSpellActionFirst &&
                owner_character->current_action <= FighterSpellActionLast &&
                owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                SET_SCALE(1.0);
                rotation_z = 0;
                select_sequence(3);
                return;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                SET_SCALE(1.0);
                rotation_z = 0;
                select_sequence(3);
                return;
            }
        }
        switch (sequence_index) {
        case 0:
            scale_x = 1.0 - ease_0;
            scale_y = ease_0 * 2 + 1.0;
            ease_0 *= 0.8f;
            if (ease_0 <= 0.005f) {
                ease_0 = 0;
                ignores_time_stop = 0;
            }
            if (owner_character->current_action == YukariSpellRanYakumo &&
                owner_character->frame_index == 6) {
                SET_SCALE(1.0);
                next_sequence_block();
                return;
            }
            if (owner_character->current_action != YukariSpellRanYakumo) {
                SET_SCALE(1.0);
                select_sequence(3);
                return;
            }
            break;
        case 1:
            position_x += facing * 25;
            {
                float dx = position_x - attack_state.opponent->position_x;
                float distance = fabs(dx);
                if (distance <= 50.0) {
                    owner_character->dispatch_character_wave_handle(52);
                    next_sequence_block();
                    attack_state.remaining_hits = 15;
                    SET_PAYLOAD(ran_yakumo_params, 0, 0, 4);
                    spawn_parented_related_object(YukariObjectRanYakumo, position_x, position_y,
                                                  facing, -1, ran_yakumo_params, 3);
                    return;
                }
            }
            if (position_x > 1480.0f || position_x < -200.0) {
                retire();
                owner_character->unread_first_reset_flag = 0;
            }
            break;
        case 2:
            rotation_z -= 30.0;
            position_x += facing;
            if (attack_state.remaining_hits > 0) {
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_0 >= 4) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            } else {
                rotation_z = 0;
                next_sequence_block();
                return;
            }
            break;
        case 3:
            scale_x *= 0.8f;
            scale_y += 0.1f;
            if (scale_x <= 0.01f) {
                retire();
                owner_character->unread_first_reset_flag = 0;
                return;
            }
            break;
        case 4:
            rotation_z -= 30.0;
            if (parent_object != 0) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->sequence_index != 2) {
                    retire();
                    return;
                }
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(3))
            rotation_z = 0;
        return;
    case YukariObjectDimensionBoundary:
        if (owner_character->attack_state.health <= 0 && sequence_index < 2) {
            select_sequence(2);
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2: {
            STEP_POSITION();
            if (spawn_params[SpawnParamHeading] == 0.0) {
                position_y = 0;
                if (facing != 0 && position_x >= g_battle_camera.viewport_right) {
                    position_x = g_battle_camera.viewport_right;
                    spawn_params[SpawnParamHeading] = -90;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++count_0;
                }
                if (facing == -1 && position_x <= g_battle_camera.viewport_left) {
                    position_x = g_battle_camera.viewport_left;
                    spawn_params[SpawnParamHeading] = -90;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++count_0;
                }
            }
            if (spawn_params[SpawnParamHeading] == -90.0f) {
                if (facing != 0)
                    position_x = g_battle_camera.viewport_right;
                if (facing == -1)
                    position_x = g_battle_camera.viewport_left;
                if (position_y >= g_battle_camera.viewport_top) {
                    position_y = g_battle_camera.viewport_top;
                    spawn_params[SpawnParamHeading] = 180;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++count_0;
                }
            }
            if (spawn_params[SpawnParamHeading] == 180.0f) {
                position_y = g_battle_camera.viewport_top;
                if (facing == -1 && position_x >= g_battle_camera.viewport_right) {
                    position_x = g_battle_camera.viewport_right;
                    spawn_params[SpawnParamHeading] = 90;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++count_0;
                }
                if (facing == 1 && position_x <= g_battle_camera.viewport_left) {
                    position_x = g_battle_camera.viewport_left;
                    spawn_params[SpawnParamHeading] = 90;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++count_0;
                }
            }
            if (spawn_params[SpawnParamHeading] == 90.0f) {
                if (facing == -1)
                    position_x = g_battle_camera.viewport_right;
                if (facing == 1)
                    position_x = g_battle_camera.viewport_left;
                if (position_y <= 0.0) {
                    position_y = 0;
                    spawn_params[SpawnParamHeading] = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++count_0;
                }
            }
            if (sequence_index < 2 && count_0 >= 5) {
                select_sequence(2);
                return;
            }
            if (sequence_index == 2) {
                attack_state.remaining_hits = 0;
                COLORFADE(6, 6);
                spawn_params[SpawnParamSpeed] *= 0.95f;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectCharmingShijuuKekkai:
        switch (sequence_index) {
        case 0:
            rotation_z -= 10.0;
            if (owner_character->current_action == YukariSpellCharmingShijuuKekkai) {
                if (scale_x != 1.0) {
                    SET_SCALE(lookup_orientation_sine(sequence_time * 18));
                    if (scale_x == 1.0) {
                        state_0 = 1;
                        attack_state.remaining_hits = 1;
                    }
                } else {
                    push_0 += 0.2f;
                    if (push_0 > 8.0f)
                        push_0 = 8;
                    owner_character->outgoing_push_x = push_0;
                    if ((attack_state.opponent->position_x > position_x &&
                         attack_state.opponent->facing == 1) ||
                        (attack_state.opponent->position_x < position_x &&
                         attack_state.opponent->facing == -1))
                        owner_character->outgoing_push_x = -push_0;
                }
                if (sequence_time % 5 == 0) {
                    SET_PAYLOAD(charming_shijuu_kekkai_params, rotation_z, scale_x, 2);
                    SPAWN_UNPARENTED_WITH(YukariObjectCharmingShijuuKekkai, 1,
                                          charming_shijuu_kekkai_params);
                    charming_shijuu_kekkai_params[2] = 3;
                    SPAWN_UNPARENTED_WITH(YukariObjectCharmingShijuuKekkai, 1,
                                          charming_shijuu_kekkai_params);
                }
                if (sequence_time % 15 == 0) {
                    SET_PAYLOAD(charming_shijuu_kekkai_params_2, 0, 0, 4);
                    spawn_unparented_related_object(YukariObjectCharmingShijuuKekkai, position_x,
                                                    owner_character->position_y, facing, -1,
                                                    charming_shijuu_kekkai_params_2, 3);
                }
                if (owner_character->frame_index <= 7) {
                    position_relative_to_owner_offsets(150, 145);
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                        count_1 = 0;
                        attack_state.collision_result = 0;
                        attack_state.remaining_hits = 1;
                    }
                } else {
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    next_sequence_block();
                    return;
                }
            } else {
                next_sequence_block();
                attack_state.remaining_hits = 0;
            }
            break;
        case 1:
            rotation_z -= 10.0;
            if (sequence_time == 2)
                attack_state.remaining_hits = 0;
            if (sequence_time >= 2)
                FADE_OR_RETIRE(15, 15);
            break;
        case 2:
            SET_SCALE(scale_x + 0.025f);
            rotation_z -= 5.0;
            COLORFADE(10, 10);
            set_velocity_polar(-30, 10);
            STEP_POSITION();
            break;
        case 3:
            SET_SCALE(scale_x - 0.025f);
            rotation_z += 5.0;
            COLORFADE(10, 10);
            set_velocity_polar(-30, -10);
            STEP_POSITION();
            break;
        case 4:
            if (state_0 == 0) {
                if (color_alpha <= 240)
                    color_alpha += 15;
                else {
                    color_alpha = 255;
                    state_0 = 1;
                }
                if (owner_character->current_action != YukariSpellCharmingShijuuKekkai ||
                    owner_character->frame_index > 7)
                    state_0 = 2;
            }
            if (state_0 == 1 && scale_x < 0.25f)
                FADE_OR_RETIRE(10, 10);
            if (state_0 == 2)
                FADE_OR_RETIRE(10, 10);
            SET_SCALE(scale_x * 0.9f);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectChen:
        if (sequence_index < 3) {
            if (owner_character->current_action >= FighterSpellActionFirst &&
                owner_character->current_action <= FighterSpellActionLast &&
                owner_character->sequence_index == 0 && owner_character->frame_index == 0) {
                SET_SCALE(1.0);
                rotation_z = 0;
                select_sequence(3);
                return;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0)) {
                SET_SCALE(1.0);
                rotation_z = 0;
                select_sequence(3);
                return;
            }
        }
        switch (sequence_index) {
        case 0:
            scale_x = 1.0 - ease_0;
            scale_y = ease_0 * 2 + 1.0;
            ease_0 *= 0.8f;
            if (ease_0 <= 0.005f) {
                ease_0 = 0;
                ignores_time_stop = 0;
            }
            if (owner_character->current_action == YukariSpellChen &&
                owner_character->frame_index == 6) {
                SET_SCALE(1.0);
                next_sequence_block();
                velocity_x = 8;
                velocity_y = 20;
                acceleration_y = 0.75f;
                return;
            }
            if (owner_character->current_action != YukariSpellChen) {
                SET_SCALE(1.0);
                select_sequence(3);
                return;
            }
            break;
        case 1:
        case 2: {
            if ((facing * velocity_x > 0.0 && position_x >= g_battle_camera.viewport_right) ||
                (facing * velocity_x < 0.0 && position_x <= g_battle_camera.viewport_left)) {
                velocity_x = -velocity_x;
                owner_character->dispatch_character_wave_handle(57);
            }
            if (velocity_y < 0.0 && position_y <= stage_surface_height_at_x(this)) {
                velocity_y *= -1.0;
                if (velocity_y < 20.0f)
                    velocity_y = 20;
                if (velocity_x > 30.0)
                    velocity_y = 30;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                owner_character->dispatch_character_wave_handle(57);
            }
            rotation_z -= 30.0;
            velocity_y -= acceleration_y;
            STEP_POSITION();
            if (sequence_time >= 240) {
                rotation_z = 0;
                next_sequence_block();
                return;
            }
            break;
        }
        case 3:
            scale_x *= 0.8f;
            scale_y += 0.1f;
            if (scale_x <= 0.01f) {
                retire();
                owner_character->unread_first_reset_flag = 0;
                return;
            }
            break;
        case 4:
            rotation_z -= 30.0;
            if (parent_object != 0) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->sequence_index != 2) {
                    retire();
                    return;
                }
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2)) {
            SET_PAYLOAD(ran_yakumo_params_2, 0, 0, 4);
            spawn_parented_related_object(YukariObjectRanYakumo, position_x, position_y, facing, -1,
                                          ran_yakumo_params_2, 3);
            sequence_time = 0;
        }
        return;
    case YukariObjectKyakkanKekkai:
        if (owner_character->attack_state.health <= 0 &&
            (sequence_index == 0 || sequence_index == 3)) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time % 2 == 0) {
                SET_PAYLOAD(kyakkan_kekkai_params, RANDOM_FLOAT(360), RANDOM_FLOAT(30) * 0.1f + 2.0,
                            1);
                SPAWN_UNPARENTED_WITH(YukariObjectKyakkanKekkai, 1, kyakkan_kekkai_params);
            }
            if (position_x >= g_battle_camera.viewport_right &&
                spawn_params[SpawnParamHeading] == 0.0) {
                SET_PAYLOAD(kyakkan_kekkai_params_2, 90, 6, 3);
                kyakkan_kekkai_params_2[3] = 1;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai,
                                                g_battle_camera.viewport_right, position_y, 1, 1,
                                                kyakkan_kekkai_params_2, 4);
                kyakkan_kekkai_params_2[0] = -90;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai,
                                                g_battle_camera.viewport_right, position_y, 1, 1,
                                                kyakkan_kekkai_params_2, 4);
                {
                    retire();
                    return;
                }
            }
            if (position_x <= g_battle_camera.viewport_left &&
                spawn_params[SpawnParamHeading] == 180.0f) {
                SET_PAYLOAD(kyakkan_kekkai_params_3, 90, 6, 3);
                kyakkan_kekkai_params_3[3] = -1;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai,
                                                g_battle_camera.viewport_left, position_y, 1, 1,
                                                kyakkan_kekkai_params_3, 4);
                kyakkan_kekkai_params_3[0] = -90;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai,
                                                g_battle_camera.viewport_left, position_y, 1, 1,
                                                kyakkan_kekkai_params_3, 4);
                {
                    retire();
                    return;
                }
            }
            if (position_y >= g_battle_camera.viewport_top &&
                spawn_params[SpawnParamHeading] == -90.0f) {
                SET_PAYLOAD(kyakkan_kekkai_params_4, 0, 6, 3);
                kyakkan_kekkai_params_4[3] = 2;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai, position_x,
                                                g_battle_camera.viewport_top, 1, 1,
                                                kyakkan_kekkai_params_4, 4);
                kyakkan_kekkai_params_4[0] = 180;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai, position_x,
                                                g_battle_camera.viewport_top, 1, 1,
                                                kyakkan_kekkai_params_4, 4);
                {
                    retire();
                    return;
                }
            }
            if (position_y <= 0.0 && spawn_params[SpawnParamHeading] == 90.0f) {
                SET_PAYLOAD(kyakkan_kekkai_params_5, 0, 6, 3);
                kyakkan_kekkai_params_5[3] = -2;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai, position_x, 0, 1, 1,
                                                kyakkan_kekkai_params_5, 4);
                kyakkan_kekkai_params_5[0] = 180;
                spawn_unparented_related_object(YukariObjectKyakkanKekkai, position_x, 0, 1, 1,
                                                kyakkan_kekkai_params_5, 4);
                {
                    retire();
                    return;
                }
            }
            STEP_POSITION();
            break;
        case 1:
            spawn_params[SpawnParamSpeed] *= 0.98f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SET_SCALE(scale_x * 0.99f);
            FADE_OR_RETIRE(8, 8);
            STEP_POSITION();
            break;
        case 3:
            if (sequence_time >= 240) {
                retire();
                return;
            }
            if (sequence_time % 5 == 0) {
                SET_PAYLOAD(kyakkan_kekkai_params_6, RANDOM_FLOAT(360),
                            RANDOM_FLOAT(50) * 0.1f + 3.0, 1);
                SPAWN_UNPARENTED_WITH(YukariObjectKyakkanKekkai, 1, kyakkan_kekkai_params_6);
            }
            STEP_POSITION();
            if (sequence_time % 5 == 0) {
                if (spawn_params[SpawnParamSelector3] == -2.0f)
                    kyakkan_kekkai_params_7[0] = 0;
                if (spawn_params[SpawnParamSelector3] == 2.0f)
                    kyakkan_kekkai_params_7[0] = 180;
                if (spawn_params[SpawnParamSelector3] == -1.0f)
                    kyakkan_kekkai_params_7[0] = 90;
                if (spawn_params[SpawnParamSelector3] == 1.0)
                    kyakkan_kekkai_params_7[0] = -90;
                kyakkan_kekkai_params_7[1] = 0;
                kyakkan_kekkai_params_7[2] = 4;
                SPAWN_UNPARENTED_WITH(YukariObjectKyakkanKekkai, 1, kyakkan_kekkai_params_7);
            }
            if (spawn_params[SpawnParamSelector3] == -2.0f) {
                position_y = 0;
                if (position_x >= g_battle_camera.viewport_right && velocity_x > 0.0) {
                    position_x = g_battle_camera.viewport_right;
                    velocity_x = -velocity_x;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (position_x <= g_battle_camera.viewport_left && velocity_x < 0.0) {
                    position_x = g_battle_camera.viewport_left;
                    velocity_x = -velocity_x;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            if (spawn_params[SpawnParamSelector3] == 2.0f) {
                position_y = g_battle_camera.viewport_top;
                if (position_x >= g_battle_camera.viewport_right && velocity_x > 0.0) {
                    position_x = g_battle_camera.viewport_right;
                    velocity_x = -velocity_x;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (position_x <= g_battle_camera.viewport_left && velocity_x < 0.0) {
                    position_x = g_battle_camera.viewport_left;
                    velocity_x = -velocity_x;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            if (spawn_params[SpawnParamSelector3] == 1.0) {
                position_x = g_battle_camera.viewport_right;
                if (position_y >= g_battle_camera.viewport_top && velocity_y > 0.0) {
                    position_y = g_battle_camera.viewport_top;
                    velocity_y = -velocity_y;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (position_y <= 0.0 && velocity_y < 0.0) {
                    position_y = 0;
                    velocity_y = -velocity_y;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            if (spawn_params[SpawnParamSelector3] == -1.0f) {
                position_x = g_battle_camera.viewport_left;
                if (position_y >= g_battle_camera.viewport_top && velocity_y > 0.0) {
                    position_y = g_battle_camera.viewport_top;
                    velocity_y = -velocity_y;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (position_y <= 0.0 && velocity_y < 0.0) {
                    position_y = 0;
                    velocity_y = -velocity_y;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            break;
        case 4:
            scale_x += 0.025f;
            scale_y *= 0.95f;
            FADE_OR_RETIRE(15, 15);
            {
                if (spawn_params[SpawnParamHeading] == 0.0)
                    position_y = 0;
                if (spawn_params[SpawnParamHeading] == 180.0f)
                    position_y = g_battle_camera.viewport_top;
                if (spawn_params[SpawnParamHeading] == -90.0f)
                    position_x = g_battle_camera.viewport_right;
                if (spawn_params[SpawnParamHeading] == 90.0f)
                    position_x = g_battle_camera.viewport_left;
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectHikouchuuNest:
        switch (sequence_index) {
        case 0: {
            if (owner_character->current_action == YukariSpellHikouchuuNest ||
                owner_character->current_action == YukariSpellHikouchuuNest + SpellAirborne) {
                if (attack_state.opponent->position_x - position_x > 0.0)
                    facing = 1;
                else
                    facing = -1;
                if (owner_character->sequence_index == 2 && flag_0 == 0 &&
                    ++count_1 >= spawn_params[SpawnParamLimit1] * 2) {
                    SET_PAYLOAD(hikouchuu_nest_params, RANDOM_FLOAT(14) - 7.0,
                                RANDOM_FLOAT(15) + 60.0, 1);
                    SPAWN_UNPARENTED_WITH(YukariObjectHikouchuuNest, 1, hikouchuu_nest_params);
                    hikouchuu_nest_params[2] = 2;
                    SPAWN_UNPARENTED_WITH(YukariObjectHikouchuuNest, 1, hikouchuu_nest_params);
                    owner_character->dispatch_character_wave_handle(2);
                    flag_0 = 1;
                }
            } else
                flag_0 = 1;
            if (flag_0 == 1) {
                SET_SCALE(scale_x * 0.95f);
                FADE_OR_RETIRE(6, 6);
            } else {
                scale_y = scale_0 * (1.0 - ease_1);
                ease_1 *= 0.95f;
                if (sequence_time >= 15) {
                    scale_x = scale_0 * (1.0 - ease_2);
                    ease_2 *= 0.95f;
                }
            }
        } break;
        case 1: {
            if (flag_0 == 0) {
                if (sequence_time >= 20)
                    release_auxiliary_renderer();
                if (owner_character->attack_state.health <= 0)
                    flag_0 = 1;
            } else {
                release_auxiliary_renderer();
                scale_y *= 0.9f;
                scale_x += 0.05f;
                FADE_OR_RETIRE(10, 10);
            }
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1100.0f, -150.0f)) {
                retire();
                return;
            }
            STEP_POSITION();
        } break;
        case 2: {
            SET_SCALE(growth_0 + scale_x);
            growth_0 *= 0.9f;
            FADE_OR_RETIRE(10, 10);
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectAddictiveBait:
        switch (sequence_index) {
        case 0:
            rotation_z += 3.0;
            if (sequence_time >= 80) {
                SET_SCALE(scale_x + 0.2f);
                COLORFADE(25, 25);
            } else {
                if (sequence_time % 6 == 0) {
                    SET_PAYLOAD(addictive_bait_params, rotation_z, scale_x, 3);
                    SPAWN_UNPARENTED_WITH(YukariObjectAddictiveBait, 1, addictive_bait_params);
                }
                if (sequence_time == 40 || sequence_time == 45 || sequence_time == 50) {
                    SET_PAYLOAD(addictive_bait_params_2, RANDOM_FLOAT(360), 80.0 - sequence_time,
                                1);
                    spawn_unparented_related_object(
                        YukariObjectAddictiveBait,
                        lookup_orientation_cosine_quantized_abs(180.0f -
                                                                addictive_bait_params_2[0]) *
                                1280.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(180.0f - addictive_bait_params_2[0]) *
                                1280.0 +
                            position_y,
                        facing, 1, addictive_bait_params_2, 3);
                    owner_character->dispatch_character_wave_handle(22);
                }
                SET_SCALE(1.0 - ease_0);
                ease_0 *= 0.9f;
                if (owner_character->attack_state.health <= 0) {
                    retire();
                    return;
                }
            }
            break;
        case 1: {
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            float width = 18.0 - ease_0;
            scale_x = width + width;
            scale_y *= 0.95f;
            ease_0 *= 0.8f;
            if (color_green >= 3) {
                color_red -= 3;
                color_green -= 3;
            } else {
                color_red = 0;
                color_green = 0;
            }
            if (sequence_time == spawn_params[SpawnParamSpeed]) {
                SET_PAYLOAD(addictive_bait_params_3, spawn_params[SpawnParamHeading], 80, 2);
                SPAWN_UNPARENTED_WITH(YukariObjectAddictiveBait, 1, addictive_bait_params_3);
            }
            if (scale_y <= 0.005f) {
                retire();
                return;
            }
            break;
        }
        case 2:
            if (owner_character->attack_state.health <= 0) {
                sequence_time = 40;
                attack_state.remaining_hits = 0;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_x += 0.75;
            if (scale_x >= 36.0f)
                scale_x = 36;
            scale_y *= 0.98f;
            if (sequence_time >= 40) {
                attack_state.remaining_hits = 0;
                COLORFADE(5, 5);
            }
            STEP_POSITION();
            break;
        case 3:
            rotation_z -= 3.0;
            SET_SCALE(scale_x + 0.1f);
            COLORFADE(10, 10);
            break;
        case 5:
            rotation_z -= 6.0;
            SET_SCALE(scale_x + 0.15f);
            COLORFADE(20, 20);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariObjectAbandonedStation:
        switch (sequence_index) {
        case 0: {
            if (flag_0 == 0) {
                SET_SCALE(growth_0 + scale_x);
                growth_0 *= 0.8f;
                if (growth_0 <= 0.01f)
                    growth_0 = 0;
                if (sequence_time == 4) {
                    SET_PAYLOAD(abandoned_station_params, 0, 0, 1);
                    spawn_unparented_related_object(YukariObjectAbandonedStation, position_x, 0,
                                                    facing, -1, abandoned_station_params, 3);
                    owner_character->dispatch_character_wave_handle(55);
                    owner_character->dispatch_character_wave_handle(54);
                }
                if (sequence_time == 40) {
                    SET_PAYLOAD(abandoned_station_params_2, 0, 0, 1);
                    spawn_unparented_related_object(YukariObjectAbandonedStation, position_x, 0,
                                                    facing, -1, abandoned_station_params_2, 3);
                }
                if (sequence_time == 76) {
                    SET_PAYLOAD(abandoned_station_params_3, 0, 0, 1);
                    spawn_unparented_related_object(YukariObjectAbandonedStation, position_x, 0,
                                                    facing, -1, abandoned_station_params_3, 3);
                }
                if (sequence_time == 112) {
                    SET_PAYLOAD(abandoned_station_params_4, 0, 0, 1);
                    spawn_unparented_related_object(YukariObjectAbandonedStation, position_x, 0,
                                                    facing, -1, abandoned_station_params_4, 3);
                }
            } else {
                scale_x *= 0.85f;
                scale_y += 0.1f;
                if (scale_x <= 0.01f) {
                    retire();
                    return;
                }
            }
            if (owner_character->current_action != YukariSpellAbandonedStation ||
                owner_character->frame_index >= 8)
                flag_0 = 1;
        } break;
        case 1: {
            velocity_x = 30;
            int mod = sequence_time % 60;
            if (mod == 0 || mod == 10)
                owner_character->publish_battle_layout_scalar(4);
            if (position_x >= 2280.0f || position_x < -1000.0) {
                retire();
                return;
            }
            STEP_POSITION();
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case YukariStoryObjectEntrance:
        switch (sequence_index) {
        case 0:
            scale_x += rate_0;
            rate_0 *= 0.9f;
            if (sequence_time >= 60) {
                owner_character->release_auxiliary_renderer();
                FADE_OR_RETIRE(5, 5);
            }
            break;
        case 1:
            position_x = owner_character->position_x;
            break;
        case 2:
            position_x = owner_character->position_x;
            if (owner_character->current_action != YukariStoryEventVolley ||
                owner_character->sequence_index == 1) {
                next_sequence_block();
                return;
            }
            break;
        case 4:
            rotation_z += rate_0;
            rate_0 *= 0.95f;
            SET_SCALE(scale_x + spawn_params[SpawnParamGrowth1]);
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            FADE_OR_RETIRE(5, 5);
            break;
        case 5:
            velocity_y -= 0.3f;
            if (velocity_y < -5.0f)
                velocity_y = -5;
            if (position_y <= -230.0) {
                retire();
                return;
            }
            position_y += velocity_y;
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(4))
            retire();
        return;
    case YukariStoryObjectDopplerEffect:
        switch (sequence_index) {
        case 0: {
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_y_1;
            if (flag_0 == 0) {
                count_projectile_graze(0);
                count_recoverable_clash(0);
                spawn_params[SpawnParamRadius1] += speed_2;
                spawn_params[SpawnParamHeading] += facing * 2;
                if (attack_state.collision_result != 0 && ++count_1 >= 15) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
                if (owner_character->attack_state.health <= 0 ||
                    spawn_params[SpawnParamRadius1] >= 1280.0f) {
                    flag_0 = 1;
                    attack_state.remaining_hits = 0;
                    SET_SCALE(4);
                }
            } else {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.9f);
                FADE_OR_RETIRE(10, 10);
            }
        } break;
        case 1: {
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_y_1;
            if (flag_0 == 0) {
                count_projectile_graze(0);
                count_recoverable_clash(0);
                spawn_params[SpawnParamHeading] += facing * 2;
                spawn_params[SpawnParamRadius1] += speed_2;
                speed_2 -= 0.2f;
                if (speed_2 < 0.0)
                    speed_2 = 0;
                if (speed_2 == 0.0 && ++count_3 >= 40) {
                    count_3 = 0;
                    speed_2 = 10;
                }
                if (attack_state.collision_result != 0 && ++count_1 >= 15) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
                if (owner_character->attack_state.health <= 0 ||
                    spawn_params[SpawnParamRadius1] >= 1280.0f) {
                    flag_0 = 1;
                    attack_state.remaining_hits = 0;
                    SET_SCALE(4);
                }
            } else {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.9f);
                FADE_OR_RETIRE(10, 10);
            }
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(4))
            retire();
        return;
    case YukariStoryObjectSplitEverything:
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.hit_stop == 0)
                rotation_z += 20.0;
            if (parent_object != 0) {
                position_x = facing * parent_object->velocity_x + parent_object->position_x;
                position_y = parent_object->position_y + 130.0f + parent_object->velocity_y;
            } else {
                release_auxiliary_renderer();
                position_x = facing * owner_character->velocity_x + owner_character->position_x;
                position_y = owner_character->position_y + 130.0f + owner_character->velocity_y;
                if (owner_character->current_action != YukariSplitEverythingPatternA &&
                    owner_character->current_action != YukariSplitEverythingPatternB) {
                    retire();
                    return;
                }
                if (owner_character->sequence_index == 3)
                    FADE_OR_RETIRE(20, 20);
            }
            break;
        case 1:
        case 6:
            if (owner_character->current_action == YukariSplitEverythingPatternA ||
                owner_character->current_action == YukariSplitEverythingPatternB) {
                position_x = owner_character->position_x;
                position_y = owner_character->position_y;
            }
            break;
        case 2:
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            if ((owner_character->current_action != YukariSplitEverythingPatternA &&
                 owner_character->current_action != YukariSplitEverythingPatternB) ||
                (owner_character->current_action == YukariSplitEverythingPatternA &&
                 owner_character->sequence_index != 0) ||
                (owner_character->current_action == YukariSplitEverythingPatternB &&
                 owner_character->sequence_index != 0)) {
                next_sequence_block();
                return;
            }
            break;
        case 4:
            rotation_z += spin_0;
            spin_0 *= 0.95f;
            SET_SCALE(scale_x + spawn_params[SpawnParamGrowth1]);
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            FADE_OR_RETIRE(5, 5);
            break;
        case 5:
            velocity_y = -20;
            position_x = owner_character->position_x;
            if (position_y <= owner_character->position_y - 230.0) {
                retire();
                return;
            }
            position_y += velocity_y;
            break;
        case 7:
            if (owner_character->current_action == YukariSplitEverythingPatternA ||
                owner_character->current_action == YukariSplitEverythingPatternB) {
                position_x = owner_character->position_x;
                position_y = owner_character->position_y;
            }
            if ((owner_character->current_action != YukariSplitEverythingPatternA &&
                 owner_character->current_action != YukariSplitEverythingPatternB) ||
                (owner_character->current_action == YukariSplitEverythingPatternA &&
                 owner_character->sequence_index >= 2) ||
                (owner_character->current_action == YukariSplitEverythingPatternB &&
                 owner_character->sequence_index >= 2)) {
                next_sequence_block();
                return;
            }
            break;
        case 9:
            position_x = owner_character->position_x;
            velocity_y -= 0.3f;
            rotation_z -= 40.0;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            offset_0 += velocity_y;
            position_y = offset_0 + owner_character->position_y;
            owner_character->rotation_z = rotation_z;
            if (offset_0 >= 0.0) {
                owner_character->select_sequence(2);
                owner_character->position_x = position_x;
                owner_character->position_y = position_y;
                owner_character->velocity_y = velocity_y;
                owner_character->acceleration_y = 0.3f;
                {
                    retire();
                    return;
                }
            }
            break;
        case 10:
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + offset_0;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            offset_0 += 20.0;
            if (offset_0 > -115.0)
                offset_0 = -115;
            if (owner_character->attack_state.hit_stop == 0)
                rotation_z -= 40.0;
            if (owner_character->current_action != YukariSplitEverythingPatternB) {
                retire();
                return;
            }
            if (owner_character->sequence_index == 1 && owner_character->frame_index == 2) {
                next_sequence_block();
                velocity_y = 17.5f;
            }
            if (owner_character->sequence_index == 1 && owner_character->frame_index == 1) {
                switch (g_battle_difficulty) {
                case DifficultyNormal:
                    if (sequence_time % 6 == 0) {
                        SET_PAYLOAD(story_split_everything_params, -50.0 - RANDOM_FLOAT(50),
                                    RANDOM_FLOAT(50) * 0.1f + 5.0, 12);
                        spawn_unparented_related_object(YukariStoryObjectSplitEverything,
                                                        facing * 150 + position_x,
                                                        owner_character->position_y, facing, 1,
                                                        story_split_everything_params, 3);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time % 4 == 0) {
                        SET_PAYLOAD(story_split_everything_params, -50.0 - RANDOM_FLOAT(50),
                                    RANDOM_FLOAT(80) * 0.1f + 8.0, 12);
                        spawn_unparented_related_object(YukariStoryObjectSplitEverything,
                                                        facing * 150 + position_x,
                                                        owner_character->position_y, facing, 1,
                                                        story_split_everything_params, 3);
                    }
                    break;
                case DifficultyLunatic:
                    if (sequence_time % 2 == 0) {
                        SET_PAYLOAD(story_split_everything_params, -50.0 - RANDOM_FLOAT(50),
                                    RANDOM_FLOAT(100) * 0.1f + 10.0, 12);
                        spawn_unparented_related_object(YukariStoryObjectSplitEverything,
                                                        facing * 150 + position_x,
                                                        owner_character->position_y, facing, 1,
                                                        story_split_everything_params, 3);
                    }
                    break;
                }
            }
            break;
        case 11:
            if (owner_character->current_action != YukariSplitEverythingPatternB) {
                retire();
                return;
            }
            position_x = owner_character->position_x;
            aux_sprite->position_x = position_x;
            velocity_y -= 0.5;
            rotation_z -= 40.0;
            offset_0 += velocity_y;
            position_y = offset_0 + owner_character->position_y;
            owner_character->rotation_z = rotation_z;
            if (offset_0 >= 0.0) {
                owner_character->select_sequence(2);
                owner_character->position_x = position_x;
                owner_character->position_y = position_y;
                owner_character->velocity_y = velocity_y;
                owner_character->acceleration_y = 1;
                {
                    retire();
                    return;
                }
            }
            break;
        case 12:
            if (flag_0 == 0) {
                if (attack_state.collision_result != 0 ||
                    owner_character->attack_state.health <= 0 ||
                    (position_y <= 0.0 && velocity_y < 0.0)) {
                    SET_SCALE(3);
                    flag_0 = 1;
                }
                velocity_y -= 0.15f;
                STEP_POSITION();
            } else {
                SET_SCALE(scale_x * 0.9f);
                COLORFADE(10, 10);
            }
            if (position_x < -50.0 || position_x > 1330.0f) {
                retire();
                return;
            }
            break;
        case 13:
            velocity_y -= 0.15f;
            STEP_POSITION();
            SET_SCALE(scale_x * 0.9f);
            COLORFADE(10, 10);
            if (position_x < -50.0 || position_x > 1330.0f) {
                retire();
                return;
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(4)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(9))
            retire();
        return;
    case Yukari::STORY_AMBUSH_GAP:
        switch (sequence_index) {
        case 0: {
            if (sequence_time >= 60) {
                if (attack_state.opponent->position_x - position_x > 0.0)
                    facing = 1;
                else
                    facing = -1;
                if (sequence_time == 60) {
                    SET_PAYLOAD(story_ambush_gap_params, 0, RANDOM_FLOAT(10) + 30.0, 1);
                    SPAWN_UNPARENTED_WITH(Yukari::STORY_AMBUSH_GAP, 1, story_ambush_gap_params);
                    story_ambush_gap_params[2] = 2;
                    SPAWN_UNPARENTED_WITH(Yukari::STORY_AMBUSH_GAP, 1, story_ambush_gap_params);
                    owner_character->dispatch_character_wave_handle(2);
                }
                SET_SCALE(scale_x * 0.95f);
                FADE_OR_RETIRE(6, 6);
            } else {
                scale_y = scale_0 * (1.0 - ease_1);
                ease_1 *= 0.95f;
                if (sequence_time >= 15) {
                    scale_x = scale_0 * (1.0 - ease_2);
                    ease_2 *= 0.95f;
                }
            }
        } break;
        case 1: {
            if (flag_0 == 0) {
                if (sequence_time >= 20)
                    release_auxiliary_renderer();
                if (owner_character->attack_state.health <= 0)
                    flag_0 = 1;
            } else {
                release_auxiliary_renderer();
                scale_y *= 0.9f;
                scale_x += 0.05f;
                FADE_OR_RETIRE(10, 10);
            }
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1100.0f, -150.0f)) {
                retire();
                return;
            }
            STEP_POSITION();
        } break;
        case 2: {
            SET_SCALE(growth_0 + scale_x);
            growth_0 *= 0.9f;
            FADE_OR_RETIRE(10, 10);
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case Yukari::STORY_CROSSFIRE:
        switch (sequence_index) {
        case 0:
            rotation_z += 3.0;
            if (sequence_time >= 80) {
                SET_SCALE(scale_x + 0.2f);
                COLORFADE(25, 25);
            } else {
                if (sequence_time % 6 == 0) {
                    SET_PAYLOAD(story_crossfire_params, rotation_z, scale_x, 3);
                    SPAWN_UNPARENTED_WITH(Yukari::STORY_CROSSFIRE, 1, story_crossfire_params);
                }
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    if (sequence_time == 40 || sequence_time == 45 || sequence_time == 50) {
                        SET_PAYLOAD(story_crossfire_params_4, RANDOM_FLOAT(360),
                                    80.0 - sequence_time, 1);
                        spawn_unparented_related_object(Yukari::STORY_CROSSFIRE,
                                                        lookup_orientation_cosine_quantized_abs(
                                                            180.0f - story_crossfire_params_4[0]) *
                                                                1280.0 * facing +
                                                            position_x,
                                                        lookup_orientation_sine_quantized_abs(
                                                            180.0f - story_crossfire_params_4[0]) *
                                                                1280.0 +
                                                            position_y,
                                                        facing, 1, story_crossfire_params_4, 3);
                        owner_character->dispatch_character_wave_handle(22);
                    }
                    break;
                case DifficultyHard:
                    if (sequence_time == 40 || sequence_time == 45 || sequence_time == 50) {
                        SET_PAYLOAD(story_crossfire_params_5, RANDOM_FLOAT(360),
                                    80.0 - sequence_time, 1);
                        spawn_unparented_related_object(Yukari::STORY_CROSSFIRE,
                                                        lookup_orientation_cosine_quantized_abs(
                                                            180.0f - story_crossfire_params_5[0]) *
                                                                1280.0 * facing +
                                                            position_x,
                                                        lookup_orientation_sine_quantized_abs(
                                                            180.0f - story_crossfire_params_5[0]) *
                                                                1280.0 +
                                                            position_y,
                                                        facing, 1, story_crossfire_params_5, 3);
                        owner_character->dispatch_character_wave_handle(22);
                    }
                    break;
                case DifficultyNormal:
                    if (sequence_time == 45 || sequence_time == 50) {
                        SET_PAYLOAD(story_crossfire_params_6, RANDOM_FLOAT(360),
                                    80.0 - sequence_time, 1);
                        spawn_unparented_related_object(Yukari::STORY_CROSSFIRE,
                                                        lookup_orientation_cosine_quantized_abs(
                                                            180.0f - story_crossfire_params_6[0]) *
                                                                1280.0 * facing +
                                                            position_x,
                                                        lookup_orientation_sine_quantized_abs(
                                                            180.0f - story_crossfire_params_6[0]) *
                                                                1280.0 +
                                                            position_y,
                                                        facing, 1, story_crossfire_params_6, 3);
                        owner_character->dispatch_character_wave_handle(22);
                    }
                    break;
                case DifficultyEasy:
                    if (sequence_time == 50) {
                        SET_PAYLOAD(story_crossfire_params_2, RANDOM_FLOAT(360),
                                    80.0 - sequence_time, 1);
                        spawn_unparented_related_object(Yukari::STORY_CROSSFIRE,
                                                        lookup_orientation_cosine_quantized_abs(
                                                            180.0f - story_crossfire_params_2[0]) *
                                                                1280.0 * facing +
                                                            position_x,
                                                        lookup_orientation_sine_quantized_abs(
                                                            180.0f - story_crossfire_params_2[0]) *
                                                                1280.0 +
                                                            position_y,
                                                        facing, 1, story_crossfire_params_2, 3);
                        owner_character->dispatch_character_wave_handle(22);
                    }
                    break;
                }
                SET_SCALE(1.0 - ease_0);
                ease_0 *= 0.9f;
                if (owner_character->attack_state.health <= 0) {
                    retire();
                    return;
                }
            }
            break;
        case 1: {
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            float width = 18.0 - ease_0;
            scale_x = width + width;
            scale_y *= 0.95f;
            ease_0 *= 0.8f;
            if (color_green >= 3) {
                color_red -= 3;
                color_green -= 3;
            } else {
                color_red = 0;
                color_green = 0;
            }
            if (sequence_time == spawn_params[SpawnParamSpeed]) {
                SET_PAYLOAD(story_crossfire_params_3, spawn_params[SpawnParamHeading], 80, 2);
                SPAWN_UNPARENTED_WITH(Yukari::STORY_CROSSFIRE, 1, story_crossfire_params_3);
            }
            if (scale_y <= 0.005f) {
                retire();
                return;
            }
            break;
        }
        case 2:
            if (owner_character->attack_state.health <= 0) {
                sequence_time = 40;
                attack_state.remaining_hits = 0;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_x += 0.75;
            scale_y *= 0.98f;
            if (sequence_time >= 40) {
                attack_state.remaining_hits = 0;
                COLORFADE(5, 5);
            }
            STEP_POSITION();
            break;
        case 3:
            rotation_z -= 3.0;
            SET_SCALE(scale_x + 0.1f);
            COLORFADE(10, 10);
            break;
        case 4:
            rotation_z += 3.0;
            if (sequence_time >= 80) {
                SET_SCALE(scale_x + 0.2f);
                COLORFADE(25, 25);
            } else {
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                    retire();
                    return;
                }
                if (sequence_time % 6 == 0) {
                    SET_PAYLOAD(miwaku_no_esa_params_5, rotation_z, scale_x, 3);
                    SPAWN_UNPARENTED_WITH(YukariObjectMiwakuNoEsa, 1, miwaku_no_esa_params_5);
                }
                if (sequence_time == 40 || sequence_time == 45 || sequence_time == 50 ||
                    sequence_time == 55 || sequence_time == 60) {
                    SET_PAYLOAD(miwaku_no_esa_params_6, RANDOM_FLOAT(360), 80.0 - sequence_time, 1);
                    spawn_unparented_related_object(
                        YukariObjectMiwakuNoEsa,
                        lookup_orientation_cosine_quantized_abs(180.0f -
                                                                miwaku_no_esa_params_6[0]) *
                                1280.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(180.0f - miwaku_no_esa_params_6[0]) *
                                1280.0 +
                            position_y,
                        facing, 1, miwaku_no_esa_params_6, 3);
                    owner_character->dispatch_character_wave_handle(22);
                }
                SET_SCALE(1.0 - ease_0);
                ease_0 *= 0.9f;
                if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                    retire();
                    return;
                }
            }
            break;
        case 5:
            rotation_z -= 6.0;
            SET_SCALE(scale_x + 0.15f);
            COLORFADE(20, 20);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case Yukari::STORY_FINALE_RING:
        switch (sequence_index) {
        case 1:
            if (flag_0 == 0) {
                if (owner_character->attack_state.health <= 0) {
                    flag_0 = 1;
                    return;
                }
                scale_x = (1.0 - ease_0) * 15.0;
                ease_0 *= 0.95f;
                rotation_z = (1.0 - ease_1) * 360.0 + spawn_params[SpawnParamAngle0];
                ease_1 *= 0.92f;
                if (sequence_time >= 60) {
                    if (scale_y < 2.0f)
                        scale_y += 0.05f;
                    if (scale_y >= 2.0f) {
                        flag_0 = 0;
                        scale_y = 2;
                        next_sequence_block();
                        attack_state.remaining_hits = 1;
                        return;
                    }
                }
            } else {
                attack_state.remaining_hits = 0;
                scale_y *= 0.9f;
                COLORFADE(5, 5);
            }
            break;
        case 2:
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (flag_0 != 0) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.9f;
                COLORFADE(5, 5);
                break;
            }
            if (owner_character->attack_state.health <= 0) {
                flag_0 = 1;
                return;
            }
            {
                int counter = sequence_time;
                if (counter >= 30) {
                    int interval;
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        interval = 6;
                        break;
                    case DifficultyHard:
                        interval = 8;
                        break;
                    case DifficultyNormal:
                        interval = 10;
                        break;
                    case DifficultyEasy:
                        interval = 20;
                        break;
                    }
                    if (counter % interval == 0) {
                        float radius = (counter - 20) * 10.0;
                        if (radius <= 1480.0f) {
                            owner_character->dispatch_character_wave_handle(2);
                            SET_PAYLOAD(story_finale_ring_params,
                                        rotation_z + 90.0 + spawn_params[SpawnParamSpread1] * 0.5,
                                        3, 3);
                            spawn_unparented_related_object(
                                Yukari::STORY_FINALE_RING,
                                lookup_orientation_cosine_quantized_abs(-rotation_z) * radius +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-rotation_z) * radius +
                                    position_y,
                                facing, 1, story_finale_ring_params, 3);
                            story_finale_ring_params[0] =
                                (rotation_z - 90.0) - spawn_params[SpawnParamSpread1] * 0.5;
                            spawn_unparented_related_object(
                                Yukari::STORY_FINALE_RING,
                                lookup_orientation_cosine_quantized_abs(-rotation_z) * radius +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-rotation_z) * radius +
                                    position_y,
                                facing, 1, story_finale_ring_params, 3);
                            SET_PAYLOAD(story_finale_ring_params, 0, 0, 4);
                            spawn_unparented_related_object(
                                Yukari::STORY_FINALE_RING,
                                lookup_orientation_cosine_quantized_abs(-rotation_z) * radius +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-rotation_z) * radius +
                                    position_y,
                                facing, 1, story_finale_ring_params, 3);
                        }
                    }
                    if (sequence_time >= 90)
                        flag_0 = 1;
                }
            }
            break;
        case 3:
            scale_x += 0.01f;
            if (attack_state.collision_result != 0 || position_y <= 0.0 ||
                owner_character->attack_state.health <= 0) {
                SET_SCALE(2);
                select_sequence(4);
                return;
            }
            STEP_POSITION();
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1100.0f, -150.0f)) {
                retire();
                return;
            }
            break;
        case 4:
            SET_SCALE(scale_x * 0.9f);
            COLORFADE(10, 10);
            break;
        case 5:
            SET_SCALE(scale_x + 0.2f);
            COLORFADE(10, 10);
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
    case YukariObjectRecovery:
        if (sequence_index == 0 || sequence_index == 1) {
            short owner_action = owner_character->current_action;
            if ((owner_action == FighterGetUp || owner_action == FighterGetUpBack ||
                 owner_action == FighterGetUpForward) &&
                owner_character->frame_index <= 8) {
                position_x = owner_character->position_x;
                position_y = owner_character->position_y;
            }
            if (sequence_index == 1 &&
                (owner_character->current_action == FighterGetUp ||
                 owner_character->current_action == FighterGetUpBack ||
                 owner_character->current_action == FighterGetUpForward) &&
                owner_character->frame_index >= 9) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 3 || sequence_index == 4) {
            short owner_action = owner_character->current_action;
            if ((owner_action == FighterGetUp || owner_action == FighterGetUpBack ||
                 owner_action == FighterGetUpForward) &&
                owner_character->frame_index >= 10 && owner_character->frame_index <= 22) {
                position_x = owner_character->position_x;
                position_y = owner_character->position_y + 228.0;
            }
            if (sequence_index == 4 &&
                (owner_character->current_action == FighterGetUp ||
                 owner_character->current_action == FighterGetUpBack ||
                 owner_character->current_action == FighterGetUpForward) &&
                owner_character->frame_index >= 22) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 6) {
            rotation_z += spin_0;
            spin_0 *= 0.95f;
            SET_SCALE(scale_x + spawn_params[SpawnParamGrowth1]);
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            FADE_OR_RETIRE(5, 5);
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(3)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(6))
            retire();
        return;
    case FighterObjectGuardBarrier:
        rotation_z += spawn_params[SpawnParamSpin0];
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterCrouchingGuardFirst - 1 &&
                owner_character->current_action < FighterAirGuard) {
                position_x = facing * 60 + owner_character->position_x;
                position_y = owner_character->position_y + 80.0;
            }
            if (owner_character->current_action > FighterHitReactionLast &&
                owner_character->current_action < FighterCrouchingGuardFirst) {
                position_x = facing * 80 + owner_character->position_x;
                position_y = owner_character->position_y + 130.0;
            }
            if (owner_character->current_action == FighterAirGuard) {
                position_x = facing * 75 + owner_character->position_x;
                position_y = owner_character->position_y + 140.0;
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
    case Yukari::RECOVERY_EFFECT:
        color_alpha = owner_character->color_alpha;
        if (sequence_index == 0)
            position_y = owner_character->position_y;
        if (sequence_index < 3)
            position_x = owner_character->position_x;
        owner_character->recovery_effect_spawned = 1;
        if (owner_character->sequence_index == 0 && owner_character->frame_index == 0 &&
            ((owner_character->current_action >= FighterAirHit &&
              owner_character->current_action <= FighterAirHitBlownBackGroundBounce) ||
             owner_character->current_action == FighterAirRecoverBackward ||
             owner_character->current_action == FighterAirRecoverForward ||
             owner_character->current_action == FighterAirGuardCrush)) {
            retire();
            owner_character->recovery_effect_spawned = 0;
            return;
        }
        if (owner_character->sequence_index == 0 && owner_character->frame_index == 0 &&
            owner_character->current_action >= FighterHeldDazed &&
            owner_character->current_action <= FighterHeldRangeEnd - 1) {
            retire();
            owner_character->recovery_effect_spawned = 0;
            return;
        }
        if (sequence_index == 0 &&
            (owner_character->current_action == FighterGroundImpact - 1 ||
             owner_character->current_action == FighterGroundImpact) &&
            owner_character->sequence_index == 3) {
            next_sequence_block();
            rotation_z = 0;
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) &&
            (owner_character->current_action == FighterGetUp ||
             owner_character->current_action == FighterGetUpBack ||
             owner_character->current_action == FighterGetUpForward ||
             owner_character->current_action == FighterStoryReturnRight ||
             owner_character->current_action == YukariYakumoNestPattern) &&
            owner_character->sequence_index == 0 && owner_character->frame_index == 1) {
            select_sequence(3);
            return;
        }
        if (sequence_index == 0)
            rotation_z -= 35.0;
        if (advance_frame_and_dispatch()) {
            retire();
            owner_character->recovery_effect_spawned = 0;
        }
        return;
    default:
        advance_frame_and_dispatch();
        return;
    }
}

namespace th105 {
#undef STEP_POSITION
#undef SET_SCALE
#undef FADEGT
#undef COLORFADE

} // namespace th105
