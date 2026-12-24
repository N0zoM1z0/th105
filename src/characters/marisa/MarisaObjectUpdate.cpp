// 0x004BBE00: per-frame behaviour of each MarisaObject action.
#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/marisa/MarisaObjectUpdate.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/marisa/MarisaActions.hpp"
#include "characters/ScriptRandom.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define FINISH()                 \
    do {                         \
        if (advance_animation()) \
            retire();            \
        return;                  \
    } while (0)
} // namespace th105

void MarisaObject::update_action()
{
    int count;
    switch (current_action) {
    case MarisaObjectShotB: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
            attack_state.remaining_hits = 1;
            count_0 = 0;
        }
        ++count_0;
        set_velocity_polar(spawn_params[SpawnParamHeading],
                           spawn_params[SpawnParamSpeed] + count_0 * 0.2f);
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -100.0)
            RETIRE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4))
                RETIRE_AND_RETURN();
            bool burst = frame_timer > 180 || attack_state.collision_result;
            if (!burst) {
                double y_before_height = position_y;
                burst = stage_surface_height_at_x(this) >= y_before_height;
            }
            if (burst) {
                owner_character->play_character_sound(1);
                retire();
                float params[3] = {0.0f, 0.0f, 0.0f};
                for (int count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamVariant] = 7.0f;
                    spawn_unparented_related_object(MarisaObjectShotB, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                params[SpawnParamVariant] = 8.0f;
                spawn_unparented_related_object(MarisaObjectShotB, position_x, position_y, facing,
                                                1, params, 3);
            }
            break;
        }
        case 2:
        case 3:
        case 4:
        case 5:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                RETIRE_AND_RETURN();
            rotation_z += 30.0;
            if (sequence_time == 10) {
                float params[3] = {0.0f, 0.0f, 8.0f};
                owner_character->spawn_owned_object_via_manager(MarisaObjectShotB, position_x,
                                                                position_y, facing, 1, params, 3);
                for (int count = 0; count < 4; ++count) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamVariant] = 7.0f;
                    spawn_unparented_related_object(MarisaObjectShotB, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                RETIRE_AND_RETURN();
            }
            break;
        case 6: {
            if (sequence_time > 20) {
                scale_x *= 0.85f;
                scale_y *= 0.85f;
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                if (sequence_time > 10)
                    color_alpha -= 10;
            } else {
                const double pulse_scale = (sequence_time % 2) * 0.1f + 2.0;
                scale_x = pulse_scale;
                scale_y = 0.1f * (sequence_time % 2) + 2.0;
            }
            break;
        }
        case 7:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.4f;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y + position_y;
            scale_x *= 0.97f;
            scale_y = scale_x;
            if (color_alpha < 5)
                RETIRE_AND_RETURN();
            color_alpha -= 5;
            color_red -= 5;
            color_green -= 5;
            break;
        case 8:
            scale_x += 0.3f;
            scale_y += 0.3f;
            if (color_alpha < 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
            color_red -= 20;
            color_green -= 20;
            break;
        }
        STEP_POSITION();
        FINISH();
    }
    case MarisaObjectShotC: {
        switch (sequence_index) {
        case 0: {
            if (attack_state.collision_result == th105::CollisionClashOverpowered ||
                scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5))
                RETIRE_AND_RETURN();
            spawn_params[SpawnParamSpeed] += 0.5;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += 10.0;
            const double pulse = lookup_orientation_sine_quantized_abs(10 * sequence_time) * 0.5;
            const double next_scale = pulse + 1.0;
            float scale = next_scale;
            scale_x = scale;
            scale_y = scale;
            if (sequence_time % 7 == 0) {
                float trail[3] = {spawn_params[SpawnParamHeading], 0.0f, 2.0f};
                spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y, facing,
                                                1, trail, 3);
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            count_projectile_graze(0);
            bool burst = sequence_time > 180 || attack_state.collision_result;
            if (!burst) {
                double y_before_height = position_y;
                burst = stage_surface_height_at_x(this) >= y_before_height;
            }
            if (burst) {
                owner_character->play_character_sound(3);
                retire();
                float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y, facing,
                                                1, params, 3);
                for (int count = 0; count < 12; ++count) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(10) + 5.0;
                    params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                params[SpawnParamVariant] = 6.0f;
                spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y, facing,
                                                1, params, 3);
            }
            STEP_POSITION();
            break;
        }
        case 1: {
            if (attack_state.collision_result == th105::CollisionClashOverpowered ||
                scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5))
                RETIRE_AND_RETURN();
            spawn_params[SpawnParamSpeed] += 0.5;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += 10.0;
            float scale = lookup_orientation_sine_quantized_abs(10 * sequence_time) * 0.5 + 1.0;
            scale_x = scale;
            scale_y = scale;
            if (sequence_time % 4 == 0) {
                float trail[3] = {spawn_params[SpawnParamHeading], 0.0f, 2.0f};
                spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y, facing,
                                                1, trail, 3);
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            count_projectile_graze(0);
            bool burst = sequence_time > 180 || attack_state.collision_result;
            if (!burst) {
                double y_before_height = position_y;
                burst = stage_surface_height_at_x(this) >= y_before_height;
            }
            if (burst) {
                owner_character->play_character_sound(3);
                retire();
                float params[3] = {0.0f, 0.0f, 4.0f};
                spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y, facing,
                                                1, params, 3);
                for (int count = 0; count < 12; ++count) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = static_cast<unsigned>(selector_random_roll(15) + 5);
                    params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                params[SpawnParamVariant] = 7.0f;
                spawn_unparented_related_object(MarisaObjectShotC, position_x, position_y, facing,
                                                1, params, 3);
            }
            STEP_POSITION();
            break;
        }
        case 2:
            scale_x += 0.1f;
            scale_y += 0.1f;
            if (color_alpha <= 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
            color_red -= 20;
            color_blue -= 20;
            break;
        case 3:
            if (frame_index > 0) {
                scale_x *= 0.85f;
                scale_y *= 0.85f;
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                if (frame_timer > 10) {
                    color_alpha -= 10;
                    if (color_green >= 20) {
                        color_green -= 20;
                        color_red -= 20;
                    }
                }
            } else {
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result) {
                    if (++count_2 > 5) {
                        count_2 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                scale_x = (sequence_time % 2) * 0.1f + 1.0;
                scale_y = 0.1f * (sequence_time % 2) + 1.0;
                if (!attack_state.remaining_hits) {
                    frame_timer = 0;
                    frame_index = 1;
                }
            }
            break;
        case 4:
            if (frame_index > 0) {
                scale_x *= 0.85f;
                scale_y *= 0.85f;
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                if (frame_timer > 10) {
                    color_alpha -= 10;
                    if (color_green >= 20) {
                        color_green -= 20;
                        color_red -= 20;
                    }
                }
            } else {
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result) {
                    if (++count_2 > 10) {
                        count_2 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                scale_x = (sequence_time % 2) * 0.1f + 1.0;
                scale_y = 0.1f * (sequence_time % 2) + 1.0;
                if (!attack_state.remaining_hits) {
                    frame_timer = 0;
                    frame_index = 1;
                }
            }
            break;
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.4f;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            STEP_POSITION();
            scale_x *= 0.97f;
            scale_y = scale_x;
            if (color_alpha < 5)
                RETIRE_AND_RETURN();
            color_alpha -= 5;
            color_red -= 5;
            color_green -= 5;
            break;
        case 6:
        case 7:
            scale_x += 0.3f;
            scale_y += 0.3f;
            if (color_alpha < 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_index > 2 && frame_timer == 0)
            retire();
        return;
    }
    case MarisaObjectShot2C: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 4, 5))
                RETIRE_AND_RETURN();
            rotation_z += 12.0;
            velocity_y -= 0.85f;
            if (position_x > 1380.0f || position_x < -100.0)
                RETIRE_AND_RETURN();
            int burst = attack_state.collision_result;
            if (!burst) {
                double y_before_height = position_y;
                burst = stage_surface_height_at_x(this) >= y_before_height;
            }
            if (burst) {
                retire();
                float params[3] = {0.0f, 0.0f, 1.0f};
                owner_character->play_character_sound(3);
                owner_character->spawn_owned_object_via_manager(MarisaObjectShot2C, position_x,
                                                                position_y, facing, 1, params, 3);
                for (count = 0; count < 8; ++count) {
                    params[SpawnParamHeading] = mt19937_next_u32() % 360u;
                    params[SpawnParamVariant] = 2.0f;
                    owner_character->spawn_owned_object_via_manager(
                        MarisaObjectShot2C, position_x, position_y, facing, 1, params, 3);
                }
                for (count = 0; count < 8; ++count) {
                    params[SpawnParamHeading] = mt19937_next_u32() % 360u;
                    params[SpawnParamVariant] = 3.0f;
                    owner_character->spawn_owned_object_via_manager(
                        MarisaObjectShot2C, position_x, position_y, facing, 1, params, 3);
                }
                params[SpawnParamVariant] = 4.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectShot2C, position_x,
                                                                position_y, facing, 1, params, 3);
                return;
            }
            break;
        }
        case 1:
            if (frame_index > 0) {
                scale_x *= 0.85f;
                scale_y *= 0.85f;
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                if (sequence_time > 10)
                    color_alpha -= 10;
            } else {
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result) {
                    if (++count_2 > 5) {
                        count_2 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                scale_x = (sequence_time % 2) * 0.1f + 1.0;
                scale_y = 0.1f * (sequence_time % 2) + 1.0;
                if (!attack_state.remaining_hits) {
                    frame_timer = 0;
                    frame_index = 1;
                }
            }
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.75;
            if (spawn_params[SpawnParamSpeed] < 0.25)
                spawn_params[SpawnParamSpeed] = 0.25f;
            spin_0 *= 0.995f;
            rotation_z = spin_0 + rotation_z;
            scale_x *= 1.005f;
            scale_y = scale_x;
            if (color_alpha < 5)
                RETIRE_AND_RETURN();
            color_alpha -= 5;
            if (color_red >= 10) {
                color_red -= 10;
                color_green -= 10;
            }
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.25;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            spin_0 *= 0.995f;
            rotation_z = spin_0 + rotation_z;
            scale_x *= 0.97f;
            scale_y = scale_x;
            if (color_alpha < 5)
                RETIRE_AND_RETURN();
            color_alpha -= 5;
            if (color_red >= 10) {
                color_red -= 10;
                color_green -= 10;
            }
            break;
        case 4:
            scale_x += 0.5;
            scale_y += 0.5;
            if (color_alpha < 25)
                RETIRE_AND_RETURN();
            color_alpha -= 25;
            break;
        }
        STEP_POSITION();
        FINISH();
    }
    case MarisaObjectShot6C: {
        if (sequence_index == 0 || sequence_index == 1) {
            if (count_0 % 3 == 0)
                attack_state.collision_result = 0;

            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (count = 0; count < 40; ++count)
                    emit_effect(CommonEffectSmallOrb,
                                RANDOM_FLOAT(15) + ((30 * count * facing) + position_x), position_y,
                                facing, 1);
                RETIRE_AND_RETURN();
            }
            if (owner_character->current_action == FighterShot6C &&
                owner_character->sequence_index < 5) {
                position_x = 44 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 85.0;
            } else if (owner_character->current_action == FighterAirShot6C &&
                       owner_character->sequence_index < 5) {
                position_x = 48 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 104.0;
            } else
                select_sequence(2);
            ++count_0;
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 0;
            scale_y *= 0.8f;
            scale_x += 0.1f;
            if (sequence_time == 40)
                RETIRE_AND_RETURN();
        }
        FINISH();
    }
    case MarisaObjectMeleeA: {
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x = facing * velocity_x + position_x;
            position_y += velocity_y;
            float scale = RANDOM_FLOAT(60) * 0.01f + 0.7f;
            scale_x = scale;
            scale_y = scale;
            if (attack_state.collision_result == th105::CollisionGrazed) {
                attack_state.collision_result = 0;
                ++attack_state.remaining_hits;
            }
            int land = attack_state.collision_result;
            if (!land) {
                double y_before_height = velocity_y + position_y;
                land = stage_surface_height_at_x(this) >= y_before_height;
            }
            if (land) {
                next_sequence_block();
                scale_x = 2.0f;
                scale_y = 2.0f;
                return;
            }
        }
        if (sequence_index == 1) {
            ++unread_short_0;
            scale_x *= 0.85f;
            scale_y = scale_x;
            if (color_alpha < 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -100.0)
            RETIRE_AND_RETURN();
        FINISH();
    }
    case MarisaObjectWitchLeyLineA: {
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        spawn_params[SpawnParamSpeed] -= 0.5;
        if (spawn_params[SpawnParamSpeed] < 0.0)
            spawn_params[SpawnParamSpeed] = 0.0f;
        rotation_z += 8.0;
        if (color_alpha <= 10)
            RETIRE_AND_RETURN();
        color_alpha -= 10;
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
            position_y < -100.0)
            RETIRE_AND_RETURN();
        STEP_POSITION();
        FINISH();
    }
    case MarisaObjectRadialStrike: {
        switch (sequence_index) {
        case 0:
            if (attack_state.collision_result == th105::CollisionClashOverpowered ||
                scatter_if_owner_hit(ScatterOnOwnerAirHit, 3, 7))
                RETIRE_AND_RETURN();
            count_projectile_graze(0);
            if (sequence_time > 0 && sequence_time % 5 == 0 && sequence_time <= 10) {
                for (count = 0; count < 6; ++count) {
                    float params[3];
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] =
                        static_cast<float>(mt19937_next_u32() % 50u) * 0.1f + 15.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(
                        MarisaObjectRadialStrike, 20 * sequence_time * facing + position_x,
                        position_y, facing, side_0, params, 3);
                }
            }
            if (sequence_time <= 120 && attack_state.remaining_hits > 0) {
                STEP_POSITION();
            } else {
                next_sequence_block();
                return;
            }
            break;
        case 1:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 2:
            scale_x += growth_0;
            scale_y = scale_x;
            growth_0 -= 0.2f;
            if (growth_0 <= 0.1f)
                growth_0 = 0.1f;
            if (sequence_time > 10) {
                if (color_alpha <= 8)
                    RETIRE_AND_RETURN();
                color_alpha -= 8;
                color_red -= 8;
                color_green -= 8;
            }
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.0)
                spawn_params[SpawnParamSpeed] = 0.0f;
            scale_x *= 0.95f;
            scale_y = scale_x;
            if (sequence_time > spawn_params[SpawnParamDuration3]) {
                if (color_alpha <= 15)
                    RETIRE_AND_RETURN();
                color_alpha -= 15;
                color_red -= 15;
                color_green -= 15;
            }
            STEP_POSITION();
            break;
        case 4:
            scale_x += growth_0;
            scale_y = scale_x;
            growth_0 -= 0.2f;
            if (growth_0 <= 0.1f)
                growth_0 = 0.1f;
            if (color_alpha <= 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
            color_red -= 20;
            color_green -= 20;
            break;
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.25 + position_y;
            scale_x += 0.01f;
            scale_y += 0.01f;
            if (color_alpha < 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            if (color_green >= 20) {
                color_green -= 20;
                color_red -= 20;
            }
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            retire();
        return;
    }
    case MarisaObjectUpSweep: {
        switch (sequence_index) {
        case 1: {
            short owner_action = owner_character->current_action;
            if (owner_action != MarisaSkillUpSweep &&
                owner_action != MarisaSkillUpSweep + SkillStrong &&
                owner_action != MarisaSkillUpSweep + SkillAirborne &&
                owner_action != MarisaSkillUpSweep + SkillAirborneStrong)
                RETIRE_AND_RETURN();
            double cosine =
                lookup_orientation_cosine_quantized_abs(-owner_character->rotation_z - 30.0);
            position_x = cosine * static_cast<float>(58 * facing) + owner_character->position_x;
            double y_offset =
                lookup_orientation_sine_quantized_abs(-owner_character->rotation_z - 30.0) * 58.0;
            position_y = y_offset + (owner_character->position_y + 100.0);
            rotation_z = owner_character->rotation_z;
            if (owner_character->sequence_index != 1)
                RETIRE_AND_RETURN();
            break;
        }
        case 0: {
            short owner_action = owner_character->current_action;
            if (owner_action != MarisaSkillUpSweep &&
                owner_action != MarisaSkillUpSweep + SkillStrong &&
                owner_action != MarisaSkillUpSweep + SkillAirborne &&
                owner_action != MarisaSkillUpSweep + SkillAirborneStrong)
                RETIRE_AND_RETURN();
            double cosine =
                lookup_orientation_cosine_quantized_abs(-owner_character->rotation_z - 30.0);
            position_x = cosine * static_cast<float>(58 * facing) + owner_character->position_x;
            double y_offset =
                lookup_orientation_sine_quantized_abs(-owner_character->rotation_z - 30.0) * 58.0;
            position_y = y_offset + (owner_character->position_y + 100.0);
            rotation_z = owner_character->rotation_z;
            float params[3];
            params[SpawnParamHeading] = (mt19937_next_u32() % 60u) + rotation_z - 30.0;
            float speed = RANDOM_FLOAT(150) * 0.1f;
            params[SpawnParamSpeed] = speed + 10.0;
            params[SpawnParamVariant] = mt19937_next_u32() & 3u;
            spawn_unparented_related_object(MarisaObjectWitchLeyLineA, position_x, position_y,
                                            facing, 1, params, 3);
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                owner_character->attack_state.collision_result = attack_state.collision_result;
                if (++count_0 >= 10) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (owner_character->sequence_index != 1)
                RETIRE_AND_RETURN();
            break;
        }
        }
        if (owner_character->attack_state.hit_stop == 0) {
            FINISH();
        }
        return;
    }
    case MarisaObjectStellarMissile: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (count = 0; count < 7; ++count)
                    emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                for (count = 0; count < 3; ++count)
                    emit_effect(CommonEffectBigOrb, position_x, position_y, facing, 1);
                RETIRE_AND_RETURN();
            }
            if (attack_state.collision_result == th105::CollisionGrazed) {
                attack_state.collision_result = 0;
                ++attack_state.remaining_hits;
            }
            if (sequence_time % 3 == 0) {
                float trail[3];
                trail[SpawnParamHeading] =
                    RANDOM_FLOAT(30) - 15.0 + spawn_params[SpawnParamHeading] + 180.0;
                trail[SpawnParamSpeed] = RANDOM_FLOAT(15) + 15.0;
                trail[SpawnParamVariant] = 5.0f;
                spawn_unparented_related_object(MarisaObjectStellarMissile, position_x, position_y,
                                                facing, 1, trail, 3);
            }
            if (sequence_time < 15 && attack_state.remaining_hits > 0) {
                spawn_params[SpawnParamSpeed] *= 0.9f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
                break;
            }
            owner_character->play_character_sound(31);
            float params[3];
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] =
                owner_character->skill_levels[MarisaLevelStellarMissile] >= 4 ? 6.0f : 1.0f;
            spawn_unparented_related_object(MarisaObjectStellarMissile, position_x, position_y,
                                            facing, 1, params, 3);
            params[SpawnParamVariant] = 2.0f;
            spawn_unparented_related_object(MarisaObjectStellarMissile, position_x, position_y,
                                            facing, 1, params, 3);
            for (count = 0; count < 6; ++count) {
                params[SpawnParamHeading] = static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                params[SpawnParamSpeed] =
                    static_cast<float>(mt19937_next_u32() % 50u) * 0.1f + 15.0;
                params[SpawnParamVariant] = 5.0f;
                if (params[SpawnParamHeading] < 0.0)
                    count_0 = 1;
                else
                    count_0 = -1;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectGroundStardust, position_x, position_y, facing, count_0, params, 3);
            }
            RETIRE_AND_RETURN();
        }
        case 1:
        case 6:
            if (attack_state.remaining_hits > 0 &&
                sequence_time <=
                    20 * ((owner_character->skill_levels[MarisaLevelStellarMissile] >= 4) + 3)) {
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result) {
                    if (++count_0 >= 10) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                }
            } else {
                attack_state.remaining_hits = 0;
                scale_x += 0.02f;
                scale_y = scale_x;
                if (color_alpha <= 10)
                    RETIRE_AND_RETURN();
                color_alpha -= 10;
                if (color_green >= 20) {
                    color_green -= 20;
                    color_red -= 20;
                }
            }
            break;
        case 2:
            scale_x += 0.25;
            scale_y = scale_x;
            if (color_alpha <= 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
            color_red -= 20;
            color_green -= 20;
            break;
        case 5: {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            double cosine =
                lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
            position_x = cosine * (facing * velocity_x) + position_x;
            double sine = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]);
            position_y = sine * (velocity_y * 0.25) + position_y;
            scale_x += 0.01f;
            scale_y += 0.01f;
            if (color_alpha < 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            if (color_green >= 20) {
                color_green -= 20;
                color_red -= 20;
            }
            break;
        }
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            retire();
        return;
    }
    case MarisaObjectGroundStardust: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1: {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst &&
                sequence_index == 0) {
                for (count = 0; count < 10; ++count)
                    emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                for (count = 0; count < 5; ++count)
                    emit_effect(CommonEffectBigOrb, position_x, position_y, facing, 1);
                RETIRE_AND_RETURN();
            }
            rotation_z += 8.0;
            if (sequence_index == 0)
                velocity_y -= 0.5;
            if (position_x > 1380.0f || position_x < -100.0)
                RETIRE_AND_RETURN();
            if (sequence_time % 3 == 0) {
                float trail[3];
                trail[SpawnParamHeading] = mt19937_next_u32() % 360u;
                trail[SpawnParamSpeed] = 5.0f;
                trail[SpawnParamVariant] = mt19937_next_u32() & 3u;
                spawn_unparented_related_object(MarisaObjectWitchLeyLineA, position_x, position_y,
                                                facing, 1, trail, 3);
            }
            double y_before_height = position_y;
            if (stage_surface_height_at_x(this) >= y_before_height) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                float params[3] = {0.0f, 0.0f, 4.0f};
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                emit_effect(CommonEffectSmokeB, position_x, position_y, -facing, -1);
                params[SpawnParamVariant] = 8.0f;
                if (owner_character->skill_levels[MarisaLevelGroundStardust] >= 2)
                    params[SpawnParamVariant] = 9.0f;
                if (owner_character->skill_levels[MarisaLevelGroundStardust] >= 4)
                    params[SpawnParamVariant] = 10.0f;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectGroundStardust, position_x, position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 6.0f;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectGroundStardust, position_x, position_y, facing, 1, params, 3);
                owner_character->play_character_sound(8);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] = (mt19937_next_u32() % 50u) * 0.1f + 25.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                    position_x, position_y, facing,
                                                                    side_0, params, 3);
                }
                RETIRE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        }
        case 2:
            if (sequence_time == 5 &&
                owner_character->skill_levels[MarisaLevelGroundStardust] >= 1) {
                float params[3];
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x - 100.0, position_y,
                                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 6.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x - 100.0, position_y,
                                                                facing, 1, params, 3);
                owner_character->play_character_sound(8);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] = (mt19937_next_u32() % 50u) * 0.1f + 15.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                    position_x - 100.0, position_y,
                                                                    facing, side_0, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x + 100.0, position_y,
                                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 6.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x + 100.0, position_y,
                                                                facing, 1, params, 3);
                owner_character->play_character_sound(8);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] = (mt19937_next_u32() % 50u) * 0.1f + 15.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                    position_x + 100.0, position_y,
                                                                    facing, side_0, params, 3);
                }
            }
            if (sequence_time == 10 &&
                owner_character->skill_levels[MarisaLevelGroundStardust] >= 4) {
                float params[3];
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x - 200.0, position_y,
                                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 6.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x - 200.0, position_y,
                                                                facing, 1, params, 3);
                owner_character->play_character_sound(8);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] = (mt19937_next_u32() % 50u) * 0.1f + 15.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                    position_x - 200.0, position_y,
                                                                    facing, side_0, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x + 200.0, position_y,
                                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 6.0f;
                owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                position_x + 200.0, position_y,
                                                                facing, 1, params, 3);
                owner_character->play_character_sound(8);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] = (mt19937_next_u32() % 50u) * 0.1f + 15.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(MarisaObjectGroundStardust,
                                                                    position_x + 200.0, position_y,
                                                                    facing, side_0, params, 3);
                }
            }
            if (sequence_time == 10)
                RETIRE_AND_RETURN();
            break;
        case 3:
            if (sequence_time > 0 && sequence_time % 5 == 0 && sequence_time <= 60) {
                float params[3];
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectGroundStardust, (20 * sequence_time * facing) + position_x,
                    position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 6.0f;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectGroundStardust, (20 * sequence_time * facing) + position_x,
                    position_y, facing, 1, params, 3);
                owner_character->play_character_sound(8);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] = (mt19937_next_u32() % 50u) * 0.1f + 15.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(
                        MarisaObjectGroundStardust, (20 * sequence_time * facing) + position_x,
                        position_y, facing, side_0, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 4.0f;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectGroundStardust, position_x - 20 * sequence_time * facing,
                    position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 6.0f;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectGroundStardust, position_x - 20 * sequence_time * facing,
                    position_y, facing, 1, params, 3);
                owner_character->play_character_sound(1);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] =
                        static_cast<float>(mt19937_next_u32() % 360u) - 180.0;
                    params[SpawnParamSpeed] =
                        static_cast<float>(mt19937_next_u32() % 50u) * 0.1f + 15.0;
                    params[SpawnParamVariant] = 5.0f;
                    if (params[SpawnParamHeading] < 0.0)
                        side_0 = 1;
                    else
                        side_0 = -1;
                    owner_character->spawn_owned_object_via_manager(
                        MarisaObjectGroundStardust, position_x - 20 * sequence_time * facing,
                        position_y, facing, side_0, params, 3);
                }
            }
            break;
        case 4:
            if (frame_index >= 2) {
                scale_x *= 0.9f;
                scale_y *= 0.9f;
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                if (frame_timer > 10) {
                    color_alpha -= 10;
                    if (color_green >= 20) {
                        color_green -= 20;
                        color_red -= 20;
                    }
                }
            } else {
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result) {
                    if (++count_2 > 10) {
                        count_2 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                scale_x = (sequence_time % 2) * 0.1f + 1.0;
                scale_y = 1.0 + 0.1f * (sequence_time % 2);
            }
            break;
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.25 + position_y;
            scale_x += 0.01f;
            scale_y += 0.01f;
            if (color_alpha < 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            if (color_green >= 20) {
                color_green -= 20;
                color_red -= 20;
            }
            break;
        case 6:
            scale_x += 0.4f;
            scale_y += 0.4f;
            if (color_alpha < 30)
                RETIRE_AND_RETURN();
            color_alpha -= 30;
            color_red -= 30;
            color_green -= 30;
            break;
        case 7: {
            if (!parent_object)
                RETIRE_AND_RETURN();

            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (parent_object->sequence_index >= 2)
                RETIRE_AND_RETURN();
            break;
        }
        case 8:
        case 9:
        case 10:
            if (frame_index >= 2) {
                scale_x *= 0.8f;
                scale_y *= 0.8f;
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                if (frame_timer > 4) {
                    color_alpha -= 10;
                    if (color_green >= 20) {
                        color_green -= 20;
                        color_red -= 20;
                    }
                }
            } else {
                count_projectile_graze(0);
                count_recoverable_clash(10);
                scale_x = (sequence_time % 2) * 0.1f + 1.0;
                scale_y = 1.0 + 0.1f * (sequence_time % 2);
            }
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_index > 0 && sequence_index < 7 && frame_timer == 0)
            retire();
        return;
    }
    case MarisaObjectDevildomTorchB: {
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 7))
                RETIRE_AND_RETURN();
            velocity_y -= 1.0;
            double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y) {
                select_sequence(3);
                velocity_y = 0.0f;
                velocity_x = 0.0f;
                position_y = 0.0f;
                return;
            }
            rotation_z += 8.0;
            position_y += velocity_y;
            position_x = facing * velocity_x + position_x;
        }
        if (sequence_index == 3) {
            signed char level = owner_character->skill_levels[MarisaLevelDevildomTorch];
            int limit = 2;
            if (level >= 2)
                limit = 3;
            if (level >= 4)
                ++limit;
            if (sequence_time % 6 == 0 && count_0 <= limit) {
                owner_character->play_character_sound(27);
                float params[2] = {5.0f, 9.0f};
                if (owner_character->skill_levels[MarisaLevelDevildomTorch] >= 2)
                    params[SpawnParamVelocityY1] = 11.0f;
                if (owner_character->skill_levels[MarisaLevelDevildomTorch] >= 3)
                    params[SpawnParamVelocityY1] = 13.0f;
                if (owner_character->skill_levels[MarisaLevelDevildomTorch] >= 4)
                    params[SpawnParamVelocityY1] = 18.0f;
                spawn_unparented_related_object(MarisaObjectDevildomTorchB,
                                                20 * sequence_time * facing + position_x,
                                                position_y, facing, 1, params, 2);
                ++count_0;
            }
            if (count_0 > limit)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 5) {
            velocity_y -= 0.15f;
            if (frame_index == 1)
                velocity_y *= 0.95f;
            if (velocity_y <= 0.5)
                velocity_y = 0.5f;
            float scale = 0.9f - 0.1f * (sequence_time % 3);
            scale_x = scale;
            scale_y = scale;
            count_projectile_graze(0);
            if (sequence_time >= 15) {
                velocity_y -= 0.2f;
                if (velocity_y <= 0.5)
                    velocity_y = 0.5f;
                attack_state.remaining_hits = 0;
                if (color_alpha <= 10)
                    RETIRE_AND_RETURN();
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            }
            if (sequence_time % 3 == 0 && sequence_time < 20) {
                float params[1] = {6.0f};
                spawn_unparented_related_object(
                    MarisaObjectDevildomTorchB, RANDOM_FLOAT(60) + position_x - 30.0,
                    RANDOM_FLOAT(60) + position_y - 30.0, facing, 1, params, 1);
            }
            position_y += velocity_y;
        }
        if (sequence_index == 6) {
            scale_x *= 0.98f;
            scale_y = scale_x;
            if (color_alpha <= 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            color_red -= 10;
            color_green -= 10;
            velocity_y += 0.05f;
            position_y = velocity_y + position_y;
        }
        if (sequence_index == 7) {
            scale_x += 0.1f;
            scale_y = 0.1f + scale_y;
            if (color_alpha <= 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            color_red -= 10;
            color_green -= 10;
        }
        if (sequence_index == 8) {
            scale_x = 0.05f + scale_x;
            scale_y = scale_x;
            if (color_alpha <= 8)
                RETIRE_AND_RETURN();
            color_alpha -= 8;
            color_red -= 8;
            color_green -= 8;
        }
        FINISH();
    }
    case MarisaObjectUnlistedSkillSlot3: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            if (state_0 <= 4) {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst)
                    state_0 = 5;
                if (owner_character->current_action == FighterSkillSlot3First + 10 ||
                    owner_character->current_action == FighterSkillSlot3First + 11) {
                    if (owner_character->frame_index == 0)
                        state_0 = 5;
                } else if (owner_character->current_action >= FighterSkillActionFirst &&
                           owner_character->current_action <= FighterStoryReturnLeft)
                    state_0 = 5;
            }
            short state = state_0;
            if (state == 0) {
                if (count_1 == 0)
                    owner_character->play_character_sound(32);
                velocity_x = 15.0f;
                velocity_y = 0.0f;
                if (count_1 % 4 == 0) {
                    float params[3] = {0.0f, 0.0f, 13.0f};
                    spawn_unparented_related_object(MarisaObjectUnlistedSkillSlot3, position_x,
                                                    position_y, facing, -1, params, 3);
                }
                if (++count_1 >= 10) {
                    state_0 = 1;
                    count_1 = 0;
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                }
            } else if (state == 1) {
                if (++count_1 >= 15) {
                    count_1 = 0;
                    state_0 = 2;
                }
            } else if (state == 2) {
                if (count_1 == 0)
                    owner_character->play_character_sound(32);
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (count_1 % 4 == 0) {
                    float params[3] = {0.0f, 0.0f, 13.0f};
                    spawn_unparented_related_object(MarisaObjectUnlistedSkillSlot3, position_x,
                                                    position_y, facing, -1, params, 3);
                }
                if (++count_1 >= 10) {
                    state_0 = 3;
                    count_1 = 0;
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                }
            } else if (state == 3) {
                if (++count_1 >= 60) {
                    count_1 = 0;
                    state_0 = 4;
                }
            } else if (state == 4) {
                int level = owner_character->skill_levels[MarisaLevelSlot2Form2];
                if (count_1 % (2 * (10 - level)) == 0 && count_2 < level + 2) {
                    ++count_2;
                    owner_character->play_character_sound(33);
                    float params[3];
                    params[SpawnParamHeading] =
                        -atan2_degrees(attack_state.opponent->position_y - position_y + 100.0,
                                       (attack_state.opponent->position_x - position_x) * facing);
                    params[SpawnParamSpeed] = 10.0f;
                    params[SpawnParamVariant] = 6.0f;
                    spawn_unparented_related_object(
                        MarisaObjectUnlistedSkillSlot3,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 50.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                            position_y,
                        facing, -1, params, 3);
                }
                if (count_1 == 120) {
                    state_0 = 5;
                    count_1 = 0;
                    return;
                }
                ++count_1;
            } else if (state == 5) {
                if (color_alpha < 12)
                    RETIRE_AND_RETURN();
                color_alpha -= 12;
            }
            break;
        }
        case 6: {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (count = 0; count < 10; ++count)
                    emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                for (count = 0; count < 5; ++count)
                    emit_effect(CommonEffectBigOrb, position_x, position_y, facing, 1);
                RETIRE_AND_RETURN();
            }
            if (attack_state.collision_result == th105::CollisionGrazed && ++graze_count <= 5) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                float params[3] = {0.0f, 0.0f, 9.0f};
                spawn_unparented_related_object(MarisaObjectUnlistedSkillSlot3, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 11.0f;
                spawn_unparented_related_object(MarisaObjectUnlistedSkillSlot3, position_x,
                                                position_y, facing, 1, params, 3);
                for (count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                    params[SpawnParamVariant] = 10.0f;
                    spawn_unparented_related_object(MarisaObjectUnlistedSkillSlot3, position_x,
                                                    position_y, facing, 1, params, 3);
                }
                RETIRE_AND_RETURN();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1280.0 ||
                position_y < -200.0)
                RETIRE_AND_RETURN();
            break;
        }
        case 7:
            scale_x += 0.1f;
            scale_y *= 0.95f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            } else
                RETIRE_AND_RETURN();
            break;
        case 8:
        case 11:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            } else
                RETIRE_AND_RETURN();
            break;
        case 9:
            scale_x *= 0.95f;
            scale_y = scale_x;
            if (color_alpha < 30)
                RETIRE_AND_RETURN();
            color_alpha -= 30;
            color_red -= 30;
            color_green -= 30;
            break;
        case 10: {
            scale_x *= 0.95f;
            scale_y += 0.15f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (color_alpha >= 20) {
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            } else
                RETIRE_AND_RETURN();
            break;
        }
        case 12: {
            if (!parent_object)
                RETIRE_AND_RETURN();

            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            float scale = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 1.0;
            scale_x = scale;
            scale_y = scale;
            unsigned char color =
                lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 127.0 + 127.0;
            color_red = color;
            color_green = color;
            if (parent_object->state_0 == 5) {
                if (color_alpha < 20)
                    RETIRE_AND_RETURN();
                color_alpha -= 20;
            }
            break;
        }
        case 13:
            scale_x += 0.1f;
            scale_y = scale_x;
            if (color_alpha >= 20) {
                color_alpha -= 20;
                color_red -= 20;
                color_green -= 20;
            } else
                RETIRE_AND_RETURN();
            break;
        }
        STEP_POSITION();
        FINISH();
    }
    case MarisaObjectMeteonicDebris: {
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3: {
            if (attack_state.collision_result == th105::CollisionClashOverpowered)
                RETIRE_AND_RETURN();
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (count = 0; count < 4; ++count)
                    emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                RETIRE_AND_RETURN();
            }

            rotation_z += 8.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamHeading] *= 0.98f;
            spawn_params[SpawnParamSpeed] += 0.75;
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            if (frame_timer <= 45 && attack_state.collision_result == 0) {
                STEP_POSITION();
                FINISH();
            }
            float params[3] = {0.0f, 0.0f, 7.0f};
            spawn_unparented_related_object(MarisaObjectMeteonicDebris, position_x, position_y,
                                            facing, 1, params, 3);
            select_sequence(6);
            return;
        }
        case 4: {
            if (sequence_time % 8 != 0) {
                float params[3] = {0.0f, 0.0f, 5.0f};
                spawn_parented_related_object(MarisaObjectWitchLeyLineA, position_x, position_y,
                                              facing, 1, params, 3);
            }

            if (owner_character->current_action <= FighterSkillSlot4First - 1 ||
                owner_character->current_action >= MarisaSkillMeteonicDebris + 4)
                RETIRE_AND_RETURN();
            if (owner_character->current_action == MarisaSkillMeteonicDebris ||
                owner_character->current_action == MarisaSkillMeteonicDebris + SkillStrong) {
                if (owner_character->sequence_index >= 4)
                    RETIRE_AND_RETURN();
                if (owner_character->sequence_index == 1) {
                    position_x = owner_character->position_x - 24 * facing;
                    position_y = owner_character->position_y + 95.0;
                }
                if (owner_character->sequence_index == 2) {
                    if (owner_character->frame_index == 0) {
                        position_x = owner_character->position_x - 12 * facing;
                        position_y = owner_character->position_y + 80.0;
                    }
                    if (owner_character->frame_index == 1) {
                        position_x = (18 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 80.0;
                    }
                    if (owner_character->frame_index == 2) {
                        position_x = (36 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 85.0;
                    }
                    if (owner_character->frame_index >= 3) {
                        position_x = (38 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 85.0;
                    }
                }
                if (owner_character->sequence_index == 3) {
                    position_x = (38 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 85.0;
                }
            }
            if (owner_character->current_action == MarisaSkillMeteonicDebris + SkillAirborne ||
                owner_character->current_action ==
                    MarisaSkillMeteonicDebris + SkillAirborneStrong) {
                if (owner_character->sequence_index >= 4)
                    RETIRE_AND_RETURN();
                if (owner_character->sequence_index == 1) {
                    position_x = owner_character->position_x - 23 * facing;
                    position_y = owner_character->position_y + 107.0;
                }
                if (owner_character->sequence_index == 2) {
                    if (owner_character->frame_index == 0) {
                        position_x = owner_character->position_x - 21 * facing;
                        position_y = owner_character->position_y + 96.0;
                    }
                    if (owner_character->frame_index == 1) {
                        position_x = (15 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 95.0;
                    }
                    if (owner_character->frame_index == 2) {
                        position_x = (45 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 105.0;
                    }
                    if (owner_character->frame_index >= 3) {
                        position_x = (47 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 103.0;
                    }
                }
                if (owner_character->sequence_index == 3) {
                    position_x = (47 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 103.0;
                }
            }
            scale_x = (sequence_time % 2) * static_cast<double>(0.2f) + 0.9f;
            scale_y = scale_x;
            break;
        }
        case 5:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            scale_x += 0.4f;
            scale_y = scale_x;
            if (color_alpha >= 30)
                color_alpha -= 30;
            else
                RETIRE_AND_RETURN();
            break;
        case 6:
            scale_x *= 0.8f;
            scale_y = scale_x;
            if (sequence_time >= 30)
                RETIRE_AND_RETURN();
            break;
        case 7:
            scale_x += 0.4f;
            scale_y = scale_x;
            if (color_alpha >= 30)
                color_alpha -= 30;
            else
                RETIRE_AND_RETURN();
            break;
        }
        FINISH();
    }
    case MarisaObjectNarrowSpark: {
        if (sequence_index == 0 || sequence_index == 1 || sequence_index == 6 ||
            sequence_index == 7) {
            if (count_0 % 3 == 0)
                attack_state.collision_result = 0;
            if (count_0 % 6 == 0) {
                float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_parented_related_object(MarisaObjectNarrowSpark, position_x, position_y,
                                              facing, 1, params, 3);
            }

            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (count = 0; count < 40; ++count)
                    emit_effect(CommonEffectSmallOrb,
                                RANDOM_FLOAT(15) + ((30 * count * facing) + position_x), position_y,
                                facing, 1);
                RETIRE_AND_RETURN();
            }
            if ((owner_character->current_action == MarisaSkillNarrowSpark ||
                 owner_character->current_action == MarisaSkillNarrowSpark + SkillStrong) &&
                owner_character->sequence_index < 4) {
                position_x = 44 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 85.0;
            } else if ((owner_character->current_action == MarisaSkillNarrowSpark + SkillAirborne ||
                        owner_character->current_action ==
                            MarisaSkillNarrowSpark + SkillAirborneStrong) &&
                       owner_character->sequence_index < 4) {
                position_x = 48 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 104.0;
            } else {
                if (sequence_index < 2)
                    select_sequence(2);
                else
                    select_sequence(8);
                return;
            }
            ++count_0;
        }
        if (sequence_index == 2 || sequence_index == 8) {
            attack_state.remaining_hits = 0;
            scale_y *= 0.8f;
            scale_x += 0.1f;
            if (sequence_time == 40)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 3) {
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            scale_x += 0.3f;
            scale_y = scale_x;
            if (color_alpha < 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 4) {
            if (sequence_time % 8 != 0) {
                float params[3] = {0.0f, 0.0f, 5.0f};
                spawn_parented_related_object(MarisaObjectNarrowSpark, position_x, position_y,
                                              facing, 1, params, 3);
            }

            if (owner_character->current_action <= MarisaSkillMeteonicDebris + 4 ||
                owner_character->current_action >= MarisaSkillNarrowSpark + 4)
                RETIRE_AND_RETURN();
            if (owner_character->current_action == MarisaSkillNarrowSpark ||
                owner_character->current_action == MarisaSkillNarrowSpark + SkillStrong) {
                if (owner_character->sequence_index >= 4)
                    RETIRE_AND_RETURN();
                if (owner_character->sequence_index == 1) {
                    position_x = owner_character->position_x - 24 * facing;
                    position_y = owner_character->position_y + 95.0;
                }
                if (owner_character->sequence_index == 2) {
                    if (owner_character->frame_index == 0) {
                        position_x = owner_character->position_x - 12 * facing;
                        position_y = owner_character->position_y + 80.0;
                    }
                    if (owner_character->frame_index == 1) {
                        position_x = (18 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 80.0;
                    }
                    if (owner_character->frame_index == 2) {
                        position_x = (36 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 85.0;
                    }
                    if (owner_character->frame_index >= 3) {
                        position_x = (38 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 85.0;
                    }
                }
                if (owner_character->sequence_index == 3) {
                    position_x = (38 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 85.0;
                }
            }
            if (owner_character->current_action == MarisaSkillNarrowSpark + SkillAirborne ||
                owner_character->current_action == MarisaSkillNarrowSpark + SkillAirborneStrong) {
                if (owner_character->sequence_index >= 4)
                    RETIRE_AND_RETURN();
                if (owner_character->sequence_index == 1) {
                    position_x = owner_character->position_x - 23 * facing;
                    position_y = owner_character->position_y + 107.0;
                }
                if (owner_character->sequence_index == 2) {
                    if (owner_character->frame_index == 0) {
                        position_x = owner_character->position_x - 21 * facing;
                        position_y = owner_character->position_y + 96.0;
                    }
                    if (owner_character->frame_index == 1) {
                        position_x = (15 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 95.0;
                    }
                    if (owner_character->frame_index == 2) {
                        position_x = (45 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 105.0;
                    }
                    if (owner_character->frame_index >= 3) {
                        position_x = (47 * facing) + owner_character->position_x;
                        position_y = owner_character->position_y + 103.0;
                    }
                }
                if (owner_character->sequence_index == 3) {
                    position_x = (47 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 103.0;
                }
            }
            scale_x = (sequence_time % 2) * static_cast<double>(0.2f) + 0.9f;
            scale_y = scale_x;
        }
        if (sequence_index == 5) {
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            scale_x += 0.4f;
            scale_y = scale_x;
            if (color_alpha >= 30)
                color_alpha -= 30;
            else
                RETIRE_AND_RETURN();
        }
        FINISH();
    }
    case MarisaObjectGreenSpread: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if (sequence_time == 0)
                replace_secondary_animation(989, 5.0f, 30, 1, RenderBlendAdditive);
            spawn_params[SpawnParamVelocityX0] -= 1.5;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            double cosine = lookup_orientation_cosine_quantized_abs(angle_0);
            velocity_y = cosine * spawn_params[SpawnParamAmplitude1];
            angle_0 += 10.0;
            if (angle_0 > 180.0) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                color_alpha = 0;
                if (!(alpha_1 >= 20.0))
                    RETIRE_AND_RETURN();
                set_secondary_animation_alpha(alpha_1);
                alpha_1 -= 20.0;
            } else {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    for (count = 0; count < 4; ++count)
                        emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                    RETIRE_AND_RETURN();
                }
            }
            position_x = facing * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        case 1:
            if (scale_x < 1.0) {
                scale_x += 0.2f;
                if (scale_x >= 1.0) {
                    scale_x = 1.0f;
                    attack_state.remaining_hits = 4;
                }
                scale_y = scale_x;
                break;
            }
            count_projectile_graze(0);
            if (attack_state.collision_result) {
                if (count_0 < 3)
                    ++count_0;
                else {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (sequence_time < 45 && attack_state.remaining_hits > 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                float speed = RANDOM_FLOAT(250) * 0.01f;
                params[SpawnParamSpeed] = speed + 10.0;
                params[SpawnParamVariant] = 5.0f;
                spawn_unparented_related_object(MarisaObjectGreenSpread, position_x, position_y,
                                                facing, 1, params, 3);
                break;
            }
            attack_state.remaining_hits = 0;
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        case 2:
        case 3:
            scale_x += 0.3f;
            scale_y += 0.3f;
            if (color_alpha >= 20)
                color_alpha -= 20;
            else
                RETIRE_AND_RETURN();
            break;
        case 4: {
            angle_0 += 10.0;
            if (angle_0 >= 180.0) {
                owner_character->play_character_sound(35);
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_unparented_related_object(MarisaObjectGreenSpread, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(MarisaObjectGreenSpread, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(MarisaObjectGreenSpread, position_x,
                                                stage_surface_height_at_x(this), facing, -1, params,
                                                3);
                RETIRE_AND_RETURN();
            }
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst)
                RETIRE_AND_RETURN();
            spawn_params[SpawnParamVelocityX0] -= 1.5;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            STEP_POSITION();
            break;
        }
        case 5:
            scale_x *= 0.99f;
            scale_y = scale_x;
            if (color_alpha < 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 6: {
            if (sequence_time == 0)
                replace_secondary_animation(989, 5.0f, 30, 1, RenderBlendAdditive);
            spawn_params[SpawnParamVelocityX0] -= 1.5;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            double cosine = lookup_orientation_cosine_quantized_abs(angle_0);
            velocity_y = cosine * spawn_params[SpawnParamAmplitude1];
            angle_0 += 10.0;
            if (angle_0 > 180.0) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                color_alpha = 0;
                if (!(alpha_1 >= 20.0))
                    RETIRE_AND_RETURN();
                set_secondary_animation_alpha(alpha_1);
                alpha_1 -= 20.0;
            } else {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    for (count = 0; count < 4; ++count)
                        emit_effect(CommonEffectSmallOrb, position_x, position_y, facing, 1);
                    RETIRE_AND_RETURN();
                }
            }
            position_x = facing * velocity_x + position_x;
            position_y += velocity_y;
            break;
        }
        }
        FINISH();
    }
    case MarisaObjectMeleeB: {
        switch (sequence_index) {
        case 0: {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            short action = owner_character->current_action;
            if (action != FighterAttackAAAA && action != FighterDashShotC &&
                action != FIGHTER_USE_GUARD_REVERSAL_CARD)
                RETIRE_AND_RETURN();
        } break;
        case 1: {
            if (spawn_params[SpawnParamSpeed] == 0.0) {
                if (owner_character->current_action == FighterAirAttack6A &&
                    owner_character->frame_index > 4) {
                    position_x = 67 * facing + owner_character->position_x;
                    position_y = owner_character->position_y + 110.0;
                }
            }
            if (spawn_params[SpawnParamSpeed] == 1.0) {
                if (owner_character->current_action == FighterAirAttack2A &&
                    owner_character->frame_index > 4) {
                    position_x = 30 * facing + owner_character->position_x;
                    position_y = owner_character->position_y + 30.0;
                }
            }
            if (spawn_params[SpawnParamSpeed] == 2.0) {
                if (owner_character->current_action == FighterDashShotB &&
                    owner_character->sequence_index > 0) {
                    position_x = 106 * facing + owner_character->position_x;
                    position_y = owner_character->position_y + 103.0;
                }
            }
        } break;
        case 2: {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.25 + position_y;
            rotation_z = spin_1 + rotation_z;
            scale_x += 0.02f;
            scale_y = scale_x;
            if (sequence_time >= 0) {
                if (color_alpha <= 5)
                    RETIRE_AND_RETURN();
                color_alpha -= 5;
            }
            position_x = facing * velocity_x + position_x;
            position_y = 0.25 * velocity_y + position_y;
        } break;
        }
        if (owner_character->attack_state.hit_stop == 0) {
            if (advance_animation())
                retire();
            if (sequence_time == 0) {
                if (frame_timer == 0 && frame_index == 0 && sequence_index == 1)
                    retire();
                if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 &&
                    sequence_index == 2)
                    retire();
            }
            if (sequence_index == 1 && frame_timer == 0 && frame_index == 3) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                float speed = RANDOM_FLOAT(10) * 0.1f;
                params[SpawnParamSpeed] = speed + 1.0;
                params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(MarisaObjectMeleeB, position_x, position_y, facing,
                                                1, params, 3);
            }
        }
        return;
    }
    case MarisaObjectWitchLeyLineB: {
        if (sequence_index == 0) {
            position_x = 109 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 84.0;
            if (owner_character->current_action != MarisaSkillWitchLeyLine ||
                owner_character->sequence_index != 1)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 1) {
            position_x = 61 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 232.0;
            short action = owner_character->current_action;
            if ((action != MarisaSkillMiasmaSweep &&
                 action != MarisaSkillMiasmaSweep + SkillStrong) ||
                owner_character->sequence_index != 1)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 2) {
            position_x = 61 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 232.0;
            if (owner_character->current_action != MarisaSpellEscapeVelocity ||
                owner_character->sequence_index != 1)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 3 || sequence_index == 4 || sequence_index == 5) {
            attack_state.skill_index = 5;
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                if (++count_0 > 5) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            position_relative_to_owner_offsets(38, 54);

            if ((owner_character->current_action == MarisaSkillBaskySweeper &&
                 owner_character->sequence_index == 1) ||
                (owner_character->current_action == MarisaSkillBaskySweeper + SkillStrong &&
                 owner_character->sequence_index == 1)) {
            } else
                RETIRE_AND_RETURN();
        }
        if (owner_character->attack_state.hit_stop == 0) {
            FINISH();
        }
        return;
    }
    case MarisaObjectMasterSpark: {
        switch (sequence_index) {
        case 0: {
            count_projectile_graze(0);
            if (sequence_time % 3 == 0) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }

            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 87.0;
            if (owner_character->current_action != MarisaSpellMasterSpark ||
                owner_character->sequence_index != 1)
                next_sequence_block();
            if (sequence_time > 60)
                next_sequence_block();
            scale_y -= 0.01f;
            break;
        }
        case 1:
            scale_y *= 0.8f;
            scale_x += 0.2f;
            if (sequence_time == 40)
                RETIRE_AND_RETURN();
            position_x = 30 * facing + position_x;
            break;
        case 2: {
            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 87.0;
            if (owner_character->current_action != MarisaSpellMasterSpark ||
                owner_character->sequence_index != 1)
                next_sequence_block();
            if (sequence_time > 40)
                next_sequence_block();
            break;
        }
        case 3:
            scale_y -= 0.01f;
            scale_x -= 0.01f;
            if (color_alpha > 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        case 4: {
            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 87.0;
            scale_y += 0.1f;
            scale_x += 0.05f;
            if (color_alpha > 15)
                color_alpha -= 15;
            else
                RETIRE_AND_RETURN();
            break;
        }
        }
        FINISH();
    }
    case MarisaObjectUnlistedSpell201: {
        switch (sequence_index) {
        case 0: {
            count_projectile_graze(0);
            scale_y = lookup_orientation_sine_quantized_abs(angle_0);

            rotation_z += spawn_params[SpawnParamSpin1];
            spawn_params[SpawnParamSpin1] *= 0.9f;
            if (spawn_params[SpawnParamSpin1] > -0.3f && spawn_params[SpawnParamSpin1] < 0.0)
                spawn_params[SpawnParamSpin1] = -0.3f;
            if (spawn_params[SpawnParamSpin1] < 0.3f && spawn_params[SpawnParamSpin1] > 0.0)
                spawn_params[SpawnParamSpin1] = 0.3f;
            if (angle_0 < 90.0f)
                angle_0 += 9.0;
            else {
                if (sequence_time % 3 == 0) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }

                position_x = 25 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 87.0;
                if (owner_character->current_action != FighterSpellActionFirst + 1 ||
                    owner_character->sequence_index != 1)
                    next_sequence_block();
                if (sequence_time >= 90)
                    next_sequence_block();
                scale_y -= 0.01f;
            }
            break;
        }
        case 1: {
            rotation_z += spawn_params[SpawnParamSpin1];
            spawn_params[SpawnParamSpin1] *= 0.9f;
            if (spawn_params[SpawnParamSpin1] > -0.3f && spawn_params[SpawnParamSpin1] < 0.0)
                spawn_params[SpawnParamSpin1] = -0.3f;
            if (spawn_params[SpawnParamSpin1] < 0.3f && spawn_params[SpawnParamSpin1] > 0.0)
                spawn_params[SpawnParamSpin1] = 0.3f;
            scale_y *= 0.8f;
            scale_x += 0.2f;
            if (sequence_time == 40)
                RETIRE_AND_RETURN();
            set_velocity_polar(rotation_z, 30.0f);
            break;
        }
        case 2: {
            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 87.0;
            if (owner_character->current_action != FighterSpellActionFirst + 1 ||
                owner_character->sequence_index != 1)
                next_sequence_block();
            if (sequence_time >= 90)
                next_sequence_block();
            break;
        }
        case 3:
            scale_y -= 0.01f;
            scale_x -= 0.01f;
            if (color_alpha > 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        }
        FINISH();
    }
    case MarisaObjectFinalSpark: {
        if (sequence_index == 0) {
            count_projectile_graze(0);
            if (scale_y < 1.5f)
                scale_y += 0.25;
            else if (sequence_time % 3 == 0) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }

            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 150.0;
            if (owner_character->current_action != MarisaSpellFinalSpark ||
                owner_character->sequence_index != 1)
                next_sequence_block();
            if (sequence_time > 90)
                next_sequence_block();
            scale_y += 0.001f;
        }
        if (sequence_index == 1) {
            scale_y *= 0.75;
            scale_x += 0.2f;
            if (sequence_time == 40)
                RETIRE_AND_RETURN();
            set_velocity_polar(-30.0f, 10.0f);
            STEP_POSITION();
        }
        if (sequence_index == 2) {
            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 150.0;
            if (owner_character->current_action != MarisaSpellFinalSpark ||
                owner_character->sequence_index != 1)
                next_sequence_block();
            if (sequence_time > 70)
                next_sequence_block();
        }
        if (sequence_index == 3) {
            scale_y -= 0.01f;
            scale_x -= 0.01f;
            if (color_alpha <= 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
        }
        if (sequence_index == 4) {
            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 150.0;
            scale_y += 0.15f;
            scale_x += 0.15f;
            if (color_alpha <= 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 5) {
            set_velocity_polar(-30.0f, 60.0f);
            STEP_POSITION();
            rotation_z += 30.0;
            scale_y += 0.4f;
            scale_x += 0.4f;
            if (color_alpha > 20)
                color_alpha -= 20;
            else
                RETIRE_AND_RETURN();
        }
        FINISH();
    }
    case MarisaObjectDragonMeteor: {
        if (sequence_index == 0) {
            count_projectile_graze(0);
            if (scale_y < 1.5f)
                scale_y += 0.25;
            else if (sequence_time % 3 == 0) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }

            position_x =
                (owner_character->velocity_x + 30.0) * facing + owner_character->position_x;
            position_y = (owner_character->position_y + 54.0) + owner_character->velocity_y;
            if (owner_character->current_action != MarisaSpellDragonMeteor ||
                (owner_character->sequence_index != 3 && owner_character->sequence_index != 2))
                next_sequence_block();
            if (sequence_time > 90)
                next_sequence_block();
            rotation_z = owner_character->aim_0;
        }
        if (sequence_index == 1) {
            scale_y *= 0.75;
            scale_x += 0.2f;
            if (sequence_time == 40)
                RETIRE_AND_RETURN();
            set_velocity_polar(rotation_z, 10.0f);
            STEP_POSITION();
        }
        if (sequence_index == 2) {
            position_x =
                (owner_character->velocity_x + 30.0) * facing + owner_character->position_x;
            position_y = (owner_character->position_y + 54.0) + owner_character->velocity_y;
            if (owner_character->current_action != MarisaSpellDragonMeteor ||
                (owner_character->sequence_index != 3 && owner_character->sequence_index != 2))
                next_sequence_block();
            if (sequence_time > 70)
                next_sequence_block();
            rotation_z = owner_character->aim_0;
        }
        if (sequence_index == 3) {
            scale_y -= 0.01f;
            scale_x -= 0.01f;
            if (color_alpha <= 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
        }
        if (sequence_index == 4) {
            position_x =
                (owner_character->velocity_x + 30.0) * facing + owner_character->position_x;
            position_y = (owner_character->position_y + 54.0) + owner_character->velocity_y;
            scale_y += 0.15f;
            scale_x += 0.15f;
            if (color_alpha <= 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 5) {
            rotation_z += 30.0;
            scale_y += 0.4f;
            scale_x += 0.4f;
            if (color_alpha <= 20)
                RETIRE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 10) {
            rotation_z += 2.0;
            if (owner_character->current_action != MarisaSpellDragonMeteor)
                RETIRE_AND_RETURN();
            if (owner_character->sequence_index == 0) {
                scale_x = 1.0 - ease_0;
                scale_y = scale_x;
                ease_0 *= 0.8f;
                float params[3] = {rotation_z, scale_x, 11.0f};
                spawn_unparented_related_object(MarisaObjectDragonMeteor, position_x, position_y,
                                                facing, -1, params, 3);
            } else {
                if (color_alpha <= 5)
                    RETIRE_AND_RETURN();
                color_alpha -= 5;
                color_green -= 5;
                color_red -= 5;
            }
        }
        if (sequence_index == 11) {
            scale_x += 0.05f;
            scale_y = scale_x;
            if (color_alpha <= 50)
                RETIRE_AND_RETURN();
            color_alpha -= 50;
            color_green -= 50;
            color_red -= 50;
        }
        FINISH();
    }
    case MarisaObjectDragonMeteorCastEffect: {
        if (sequence_index == 0) {
            if (sequence_time % 2 == 0) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }

            position_x = owner_character->position_x - 25 * facing;
            position_y = owner_character->position_y + 170.0;
            if (owner_character->current_action != MarisaSpellDragonMeteor ||
                owner_character->sequence_index != 1)
                next_sequence_block();
        }
        if (sequence_index == 1) {
            attack_state.remaining_hits = 0;
            scale_y *= 0.9f;
            scale_x += 0.2f;
            if (sequence_time == 20)
                RETIRE_AND_RETURN();
        }
        rotation_z -= 1.0;
        FINISH();
    }
    case MarisaObjectMasterSparkCastEffect: {
        if (sequence_index == 0) {
            if (sequence_time % 5 == 0) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }

            position_x = 25 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 87.0;
            if (owner_character->current_action != MarisaSpellMasterSpark ||
                owner_character->sequence_index != 1)
                next_sequence_block();
        }
        if (sequence_index == 1) {
            scale_y *= 0.9f;
            scale_x += 0.2f;
            if (sequence_time == 40)
                RETIRE_AND_RETURN();
            position_x = 30 * facing + position_x;
        }
        FINISH();
    }
    case 856: {
        if (sequence_index <= 5) {
            if (frame_index == 0) {
                distance_0 += spawn_params[SpawnParamSpeed];
                spawn_params[SpawnParamSpeed] -= 0.5;
                if (spawn_params[SpawnParamSpeed] < 0.3f)
                    spawn_params[SpawnParamSpeed] = 0.3f;
                if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                    next_sequence_frame();
                    float params[4] = {0.0f, 0.0f, 6.0f, 0.0f};
                    owner_character->play_character_sound(25);
                    spawn_parented_related_object(856, position_x, position_y,
                                                  owner_character->facing, 1, params, 4);
                }
            }
            if (frame_index == 1) {
                scale_y = scale_x = (frame_timer % 3) * 0.1f + 1.0;
                if (frame_timer % 5 == 0) {
                    float params[4] = {0.0f, 0.0f, 8.0f, 0.0f};
                    spawn_parented_related_object(856, position_x, position_y,
                                                  owner_character->facing, 1, params, 4);
                }
                if (frame_timer == 60)
                    next_sequence_frame();
            }
            if (frame_index == 2) {
                scale_x *= 0.85f;
                scale_y = scale_x;
                if (scale_y <= 0.05f)
                    RETIRE_AND_RETURN();
            }
            position_x = lookup_orientation_cosine_quantized_abs(3 * sequence_time +
                                                                 spawn_params[SpawnParamAngle0]) *
                             distance_0 * facing +
                         owner_character->position_x;
            position_y = lookup_orientation_sine_quantized_abs(3 * sequence_time +
                                                               spawn_params[SpawnParamAngle0]) *
                             distance_0 +
                         (owner_character->position_y + 100.0);
        }
        if (sequence_index == 6 || sequence_index == 7) {
            if (parent_object) {
                if (parent_object->frame_index <= 1) {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                }
            }
            if (sequence_index == 7 && sequence_time > 5) {
                attack_state.remaining_hits = 0;
                attack_state.collision_result = 0;
                scale_y *= 0.85f;
                if (scale_y <= 0.05f)
                    RETIRE_AND_RETURN();
            }
        }
        if (sequence_index == 8) {
            if (parent_object) {
                if (parent_object->frame_index <= 1) {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                }
            }
            scale_x += 0.3f;
            scale_y = scale_x;
            if (color_alpha >= 20)
                color_alpha -= 20;
            else
                RETIRE_AND_RETURN();
        }
        FINISH();
    }
    case MarisaObjectStardustReverie: {
        if (sequence_index == 0) {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            if (owner_character->current_action != MarisaSpellStardustReverie ||
                owner_character->sequence_index != 1)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 1) {
            position_x = 61 * facing + owner_character->position_x;
            position_y = owner_character->position_y + 232.0;
            if (owner_character->current_action != MarisaSpellStardustReverie ||
                owner_character->sequence_index != 1)
                RETIRE_AND_RETURN();
        }
        if (owner_character->attack_state.hit_stop == 0) {
            FINISH();
        }
        return;
    }
    case MarisaObjectBlazingStar: {
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_x = -30.0f;
            velocity_y = 9.99f;
        }
        if (sequence_index == 3) {
            velocity_x = 80.0f;
            velocity_y = 0.0f;
            if (position_y <= 150.0f)
                owner_character->emit_effect(CommonEffectSmokeB, position_x, 0.0f, facing, 1);
            if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = static_cast<float>(mt19937_next_u32() % 80u) - 40.0;
                params[SpawnParamSpeed] = static_cast<float>(mt19937_next_u32() % 15u) + 10.0;
                params[SpawnParamVariant] = 5.0f;
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectBlazingStar, position_x - 83 * facing, position_y + 77.0, -facing,
                    1, params, 3);
            }
            if (facing > 0) {
                if (owner_character->position_x < position_x &&
                    owner_character->sequence_index == 2 &&
                    owner_character->current_action == MarisaSpellBlazingStar)
                    owner_character->velocity_x = 80.0f;
            }
            if (facing < 0) {
                if (owner_character->position_x > position_x &&
                    owner_character->sequence_index == 2 &&
                    owner_character->current_action == MarisaSpellBlazingStar)
                    owner_character->velocity_x = 80.0f;
            }
            if (position_x > 2000.0 || position_x < -720.0f) {
                retire();
                owner_character->flag_0 = 1;
                return;
            }
        }
        if (sequence_index == 4) {
            velocity_x = 80.0f;
            velocity_y = 0.0f;
            if (owner_character->sequence_index != 2)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 5) {
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 1.0f)
                spawn_params[SpawnParamSpeed] = 1.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += 12.0;
            scale_x += 0.01f;
            scale_y = scale_x;
            if (color_alpha <= 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
        }
        STEP_POSITION();
        FINISH();
    }
    case MarisaObjectMeteonicShower: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (frame_index == 0 && sequence_index < 4) {
            rotation_z = spin_0 + rotation_z;
            spawn_params[SpawnParamSpeed] += 1.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            turn_heading_toward_related(0.0f, 0.2f, 100.0f);
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            if (frame_timer % 2 == 0) {
                float params[4] = {rotation_z, 0.0f, sequence_index, 1.0f};
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectMeteonicShower, position_x, position_y, facing, 1, params, 4);
            }
            if (attack_state.collision_result == th105::CollisionGrazed) {
                attack_state.collision_result = 0;
                ++attack_state.remaining_hits;
            }
            if (frame_timer > 240 || attack_state.collision_result != 0) {
                retire();
                float params[4] = {rotation_z, 0.0f, sequence_index, 1.0f};
                owner_character->spawn_owned_object_via_manager(
                    MarisaObjectMeteonicShower, position_x, position_y, facing, 1, params, 4);
            }
            STEP_POSITION();
        }
        if (frame_index == 1 && sequence_index < 4) {
            if (color_alpha <= 30)
                RETIRE_AND_RETURN();
            scale_x -= 0.05f;
            scale_y -= 0.05f;
            color_alpha -= 30;
        }
        if (sequence_index == 4) {
            if (color_alpha <= 40)
                RETIRE_AND_RETURN();
            scale_x += 0.1f;
            scale_y += 0.1f;
            color_alpha -= 40;
        }
        FINISH();
    }
    case MarisaObjectLuminousStrike: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 0) {
            rotation_z += rate_0;
            rate_0 += 0.1f;
            spawn_params[SpawnParamSpeed] += 1.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            if (sequence_time % 10 == 0) {
                float params[4] = {0.0f, 0.0f, 1.0f, 0.0f};
                spawn_parented_related_object(MarisaObjectLuminousStrike, position_x, position_y,
                                              facing, 1, params, 4);
            }
            if (attack_state.collision_result == th105::CollisionGrazed) {
                attack_state.collision_result = 0;
                ++attack_state.remaining_hits;
            }
            if (attack_state.collision_result != 0 && attack_state.remaining_hits <= 0) {
                retire();
                owner_character->play_character_sound(21);
                for (count = 0; count < 12; ++count) {
                    float params[4] = {0.0f, 0.0f, 2.0f, 0.0f};
                    spawn_unparented_related_object(MarisaObjectLuminousStrike, position_x,
                                                    position_y, facing, 1, params, 4);
                }
                return;
            }
            if (attack_state.collision_result != 0)
                attack_state.collision_result = 0;
            STEP_POSITION();
        }
        if (sequence_index == 1) {
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                attack_state.hit_stop = parent_object->attack_state.hit_stop;
                if (color_alpha < 20)
                    RETIRE_AND_RETURN();
                scale_x += 0.1f;
                scale_y += 0.1f;
                color_alpha -= 20;
            } else {
                if (color_alpha <= 30)
                    RETIRE_AND_RETURN();
                scale_x += 0.25;
                scale_y += 0.25;
                color_alpha -= 30;
            }
        }
        if (sequence_index == 2) {
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.0f)
                spawn_params[SpawnParamSpeed] = 0.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = rate_0 + rotation_z;
            if (color_alpha <= 10)
                RETIRE_AND_RETURN();
            scale_x += 0.005f;
            scale_y += 0.005f;
            color_alpha -= 10;
            STEP_POSITION();
        }
        if (sequence_index == 3) {
            if (color_alpha <= 8)
                RETIRE_AND_RETURN();
            scale_x = lookup_orientation_cosine_quantized_abs(3 * sequence_time) * 0.25 + scale_x;
            scale_y = scale_x;
            color_alpha -= 8;
        }
        if (sequence_index == 4) {
            if (!parent_object)
                RETIRE_AND_RETURN();
            attack_state.hit_stop = parent_object->attack_state.hit_stop;
            rotation_z -= rate_0;
            rate_0 += 0.1f;
            if (color_alpha > 128)
                color_alpha -= 20;
            else
                color_alpha = 128;
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x = lookup_orientation_cosine_quantized_abs(20 * sequence_time) * 0.1f + 1.2f;
            scale_y = scale_x;
        }
        FINISH();
    }
    case MarisaObjectUnlistedSpell210: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (frame_index == 0 && sequence_index < 4) {
            if (flag_0 == 0) {
                rotation_z += 12.0;
                spawn_params[SpawnParamSpeed] -= 0.1f;
                if (spawn_params[SpawnParamSpeed] <= 0.0f) {
                    flag_0 = 1;
                    spawn_params[SpawnParamSpeed] = 0.0f;
                }
                spawn_params[SpawnParamHeading] += 1.0;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (flag_0 == 1) {
                rotation_z += 12.0;
                spawn_params[SpawnParamSpeed] += 0.5;
                spawn_params[SpawnParamHeading] += 1.0;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            if (frame_timer > 240 || attack_state.collision_result != 0)
                retire();
            STEP_POSITION();
        }
        if (frame_index == 1 && sequence_index < 4) {
            if (color_alpha <= 20)
                RETIRE_AND_RETURN();
            scale_x *= 0.98f;
            scale_y = scale_x;
            color_alpha -= 20;
        }
        if (sequence_index == 4) {
            if (owner_character->current_action == FighterSpellActionFirst + 10 &&
                owner_character->sequence_index <= 1) {
                position_x = 28 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 185.0;
                float variation = RANDOM_FLOAT(20) * 0.01f;
                scale_x = variation + 0.9f;
                scale_y = scale_x;
            } else {
                if (color_alpha <= 20)
                    RETIRE_AND_RETURN();
                scale_x *= 0.85f;
                scale_y = scale_x;
                color_alpha -= 20;
            }
        }
        if (sequence_index == 5) {
            if (owner_character->current_action == FighterSpellActionFirst + 10 &&
                owner_character->sequence_index <= 1 && sequence_time < 40) {
                position_x = 28 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 185.0;
                growth_0 -= 0.05f;
                if (growth_0 < 0.01f)
                    growth_0 = 0.01f;
                scale_x += growth_0;
                scale_y = scale_x;
                if (color_alpha > 192) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                }
            } else {
                growth_0 -= 0.05f;
                if (growth_0 < 0.01f)
                    growth_0 = 0.01f;
                scale_x += growth_0;
                scale_y = scale_x;
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
            }
        }
        FINISH();
    }
    case MarisaObjectUnlistedSpell212: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index <= 1) {
            rotation_z += 8.0;
            if (position_x > 1380.0 || position_x < -100.0)
                RETIRE_AND_RETURN();
            if (sequence_time % 5 == 0) {
                float params[4] = {0.0f, 0.0f, 6.0f, 0.0f};
                spawn_parented_related_object(MarisaObjectUnlistedSpell212, position_x, position_y,
                                              facing, -1, params, 4);
            }
            if (sequence_index == 0)
                velocity_y -= 0.5;
            double previous_y = position_y;
            if (stage_surface_height_at_x(this) >= previous_y) {
                select_sequence(2);
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                position_y = 0.0f;
                emit_effect(CommonEffectSmokeB, position_x, 0.0f, facing, -1);
                emit_effect(CommonEffectSmokeB, position_x, position_y, -facing, -1);
                float params[4] = {0.0f, 0.0f, 4.0f, 0.0f};
                spawn_unparented_related_object(MarisaObjectUnlistedSpell212, position_x,
                                                position_y, facing, 1, params, 3);
                owner_character->play_character_sound(8);
                return;
            }
            STEP_POSITION();
        }
        if (sequence_index == 2) {
            if (sequence_time >= 0 && sequence_time % 3 == 0 && sequence_time <= 15) {
                double x = 20 * sequence_time * facing + position_x;
                if (x >= -100.0 && x <= 1380.0) {
                    float params[4] = {0.0f, 0.0f, 3.0f, 0.0f};
                    spawn_unparented_related_object(MarisaObjectUnlistedSpell212,
                                                    20 * sequence_time * facing + position_x,
                                                    position_y, facing, 1, params, 4);
                }
                x = position_x - 20 * sequence_time * facing;
                if (x >= -100.0 && x <= 1380.0) {
                    float params[4] = {0.0f, 0.0f, 3.0f, 0.0f};
                    spawn_unparented_related_object(MarisaObjectUnlistedSpell212,
                                                    position_x - 20 * sequence_time * facing,
                                                    position_y, facing, 1, params, 4);
                }
            }
            if (sequence_time >= 60)
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 3) {
            if (frame_index == 0) {
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.collision_result = 0;
                    ++attack_state.remaining_hits;
                }
                if (attack_state.collision_result != 0) {
                    if (++count_2 > 10) {
                        count_2 = 0;
                        attack_state.collision_result = 0;
                    }
                }
                scale_x = 0.1f * (sequence_time % 2) + 1.0;
                scale_y = 0.1f * (sequence_time % 2) + 1.0;
            }
            if (frame_index == 1) {
                scale_x *= 1.05f;
                scale_y = 1.05f * scale_y;
                if (color_alpha < 30)
                    RETIRE_AND_RETURN();
                if (sequence_time > 10)
                    color_alpha -= 30;
            }
        }
        if (sequence_index == 4) {
            scale_x += growth_0;
            scale_y = scale_x;
            growth_0 -= 0.15f;
            if (growth_0 <= 0.05f)
                growth_0 = 0.05f;
            if (color_alpha < 5)
                RETIRE_AND_RETURN();
            color_alpha -= 5;
            color_red -= 5;
            color_green -= 5;
        }
        if (sequence_index == 5) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 1.25;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x = facing * velocity_x + position_x;
            position_y += velocity_y;
            scale_x += 0.01f;
            scale_y += 0.01f;
            if (color_alpha < 10)
                RETIRE_AND_RETURN();
            if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            }
            position_x = facing * velocity_x + position_x;
            position_y += velocity_y;
        }
        if (sequence_index == 6) {
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            scale_x += 0.3f;
            scale_y += 0.3f;
            if (color_alpha < 30)
                RETIRE_AND_RETURN();
            color_alpha -= 30;
            color_red -= 30;
            color_green -= 30;
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0) {
            if (frame_timer == 0 && frame_index == 0 && sequence_index == 1)
                retire();
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
                retire();
        }
        return;
    }
    case Marisa::ORBITER_OBJECT: {
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            if (owner_character->orbit_command == Marisa::ORBIT_IDLE) {
                flag_0 = 0;
                count_1 = 0;
                work_short_2 = 0;
            }

            if (owner_character->attack_state.health <= 0 ||
                attack_state.opponent->attack_state.health <= 0 ||
                owner_character->orbit_lifetime_ticks <= 0) {
                float params[3] = {0.0f, 0.0f, 6.0f};
                spawn_unparented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                                owner_character->facing, 1, params, 3);
                params[SpawnParamVariant] = 7.0f;
                spawn_unparented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                                owner_character->facing, 1, params, 3);
                RETIRE_AND_RETURN();
            }
            if (owner_character->orbit_command == sequence_index + Marisa::FIRE_ORBITER_FIRST) {
                owner_character->orbit_command = Marisa::PICK_ORBITER_TO_FIRE;
                owner_character->play_character_sound(0);

                float params[3];
                params[SpawnParamHeading] = -atan2_degrees(
                    attack_state.opponent->position_y - owner_character->position_y,
                    (attack_state.opponent->position_x - owner_character->position_x) *
                        owner_character->facing);
                if (params[SpawnParamHeading] > 30.0)
                    params[SpawnParamHeading] = 30.0f;
                if (params[SpawnParamHeading] < -30.0)
                    params[SpawnParamHeading] = -30.0f;
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = 8.0f;
                spawn_unparented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                                owner_character->facing, 1, params, 3);
                params[SpawnParamVariant] = 9.0f;
                spawn_unparented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                                owner_character->facing, 1, params, 3);
                params[SpawnParamVariant] = 10.0f;
                spawn_unparented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                                owner_character->facing, 1, params, 3);
            }
            if (owner_character->orbit_command == Marisa::FIRE_ORBITER_BEAMS && flag_0 == 0) {
                flag_0 = 1;
                if (sequence_index == 0)
                    owner_character->play_character_sound(4);
                float params[3] = {0.0f, 0.0f, 19.0f};
                spawn_parented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                              owner_character->facing, 1, params, 3);
                params[SpawnParamVariant] = 21.0f;
                spawn_parented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                              owner_character->facing, 1, params, 3);
            }
            spawn_params[SpawnParamRadius1] += 5.0;
            if (spawn_params[SpawnParamRadius1] > 120.0)
                spawn_params[SpawnParamRadius1] = 120.0f;
            double cosine = lookup_orientation_cosine_quantized_abs(
                -spawn_params[SpawnParamHeading] - owner_character->orbit_angle);
            position_x =
                cosine * spawn_params[SpawnParamRadius1] * facing + owner_character->position_x;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading] -
                                                               owner_character->orbit_angle) *
                             spawn_params[SpawnParamRadius1] +
                         (owner_character->position_y + 100.0);
            break;
        }
        case 7:
        case 10:
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha > 10) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            } else
                RETIRE_AND_RETURN();
            break;
        case 8: {
            count_projectile_graze(5);
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                RETIRE_AND_RETURN();
            if (attack_state.remaining_hits <= 0) {
                float params[3] = {0.0f, 0.0f, 9.0f};
                spawn_unparented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 10.0f;
                spawn_unparented_related_object(Marisa::ORBITER_OBJECT, position_x, position_y,
                                                facing, 1, params, 3);
                RETIRE_AND_RETURN();
            }
            spawn_params[SpawnParamSpeed] += 0.1f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            break;
        }
        case 6:
        case 9:
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (color_alpha > 10) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            } else
                RETIRE_AND_RETURN();
            break;
        case 19:
        case 20:
            if (parent_object) {
                position_x = 50 * facing + parent_object->position_x;
                position_y = parent_object->position_y;
                rotation_z = lookup_orientation_sine_quantized_abs(
                                 -parent_object->spawn_params[SpawnParamHeading] -
                                 owner_character->orbit_angle) *
                             (-4.0);
            } else {
                flag_0 = 1;
                attack_state.remaining_hits = 0;
            }
            if (flag_0 == 0) {
                if (owner_character->orbit_attack_ticks <= 0) {
                    flag_0 = 1;
                    attack_state.remaining_hits = 0;
                    return;
                }
                scale_y += 0.1f;
                if (scale_y > 1.0f)
                    scale_y = 1.0f;
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                    count_1 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            } else {
                attack_state.remaining_hits = 0;
                scale_y *= 0.9f;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        case 21:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            } else
                flag_0 = 1;
            if (flag_0 == 0) {
                scale_x = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 1.0;
                scale_y = scale_x;
                if (color_alpha <= 245)
                    color_alpha += 10;
                else
                    color_alpha = 255;
                if (owner_character->orbit_attack_ticks <= 0) {
                    flag_0 = 1;
                    attack_state.remaining_hits = 0;
                    return;
                }
            } else {
                scale_y *= 0.98f;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        }
        FINISH();
    }
    case MarisaObjectFruitfulMasterSpark: {
        switch (sequence_index) {
        case 1:
        case 3:
        case 5:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            } else
                state_0 = 2;
            if (state_0 == 0) {
                if (owner_character->current_action != MarisaSpellFruitfulMasterSpark) {
                    state_0 = 2;
                    return;
                }
                if (owner_character->sequence_index >= 5) {
                    state_0 = 2;
                    return;
                }
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                    count_1 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.99f;
                scale_x += 0.2f;
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 2:
        case 4:
        case 6:
            scale_y += 0.2f;
            scale_x += 0.05f;
            if (color_alpha > 5)
                color_alpha -= 5;
            else
                RETIRE_AND_RETURN();
            break;
        case 7: {
            if (state_0 != 0) {
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
                break;
            }
            if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(70) * 0.1f + 10.0;
                params[SpawnParamVariant] = 12.0f;
                spawn_unparented_related_object(MarisaStoryObjectFruitfulMasterSpark, position_x,
                                                position_y, facing, 1, params, 3);
            }

            if (owner_character->current_action == MarisaSpellFruitfulMasterSpark) {
                position_x = 100 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 105.0;
                if (owner_character->current_action == MarisaSpellFruitfulMasterSpark &&
                    owner_character->sequence_index >= 5)
                    state_0 = 1;
            } else
                state_0 = 1;
            break;
        }
        case 9: {
            if (state_0 == 0) {
                radius_0 += spawn_params[SpawnParamSpeed];
                spawn_params[SpawnParamSpeed] *= 0.95f;
                scale_x += spawn_params[SpawnParamGrowth3];
                scale_y = scale_x;
                spawn_params[SpawnParamGrowth3] *= 0.8f;
                if (owner_character->current_action == MarisaSpellFruitfulMasterSpark &&
                    owner_character->sequence_index == 4) {
                    spawn_params[SpawnParamGrowth3] = 0.75f;
                    spawn_params[SpawnParamSpeed] = 7.0f;
                    state_0 = 1;
                }
                if (owner_character->current_action != MarisaSpellFruitfulMasterSpark) {
                    state_0 = 2;
                    return;
                }
            }
            if (state_0 == 1) {
                radius_0 += spawn_params[SpawnParamSpeed];
                spawn_params[SpawnParamSpeed] *= 0.9f;
                scale_x = spawn_params[SpawnParamGrowth3] + scale_x;
                scale_y = scale_x;
                spawn_params[SpawnParamGrowth3] = 0.95f * spawn_params[SpawnParamGrowth3];
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            if (!parent_object) {
                state_0 = 2;
                return;
            }
            double cosine =
                lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
            position_x = cosine * radius_0 * facing + parent_object->position_x;
            double sine = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]);
            position_y = sine * radius_0 + parent_object->position_y;
            if (state_0 == 2) {
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        }
        case 10:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            if (state_0 == 0) {
                if (owner_character->current_action != MarisaSpellFruitfulMasterSpark) {
                    state_0 = 2;
                    return;
                }
                if (scale_y < 0.1f)
                    scale_y += 0.005f;
                else {
                    scale_y = 0.1f;
                    attack_state.remaining_hits = 1;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                if (owner_character->current_action != MarisaSpellFruitfulMasterSpark) {
                    state_0 = 2;
                    return;
                }
                if (owner_character->sequence_index == 4) {
                    float params[3];
                    params[SpawnParamHeading] = rotation_z;
                    select_sequence(5);
                    params[SpawnParamVariant] = 6.0f;
                    scale_x = 4.0f;
                    scale_y = 2.0f;
                    state_0 = 0;
                    count_1 = 0;
                    params[SpawnParamSpeed] = 0.0f;
                    spawn_unparented_related_object(MarisaObjectFruitfulMasterSpark, position_x,
                                                    position_y, facing, 1, params, 3);
                    owner_character->play_character_sound(11);
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    return;
                }
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                    count_1 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.99f;
                scale_x += 0.2f;
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 11: {
            if (state_0 != 0) {
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
                break;
            }
            if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(30) * 0.1f + 2.0;
                params[SpawnParamVariant] = 12.0f;
                spawn_unparented_related_object(MarisaObjectFruitfulMasterSpark, position_x,
                                                position_y, facing, 1, params, 3);
            }

            if (owner_character->current_action == MarisaSpellFruitfulMasterSpark) {
                position_x = 100 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 105.0;
                if (owner_character->current_action == MarisaSpellFruitfulMasterSpark &&
                    owner_character->sequence_index == 4) {
                    select_sequence(7);
                    return;
                }
            }
            if (owner_character->current_action != MarisaSpellFruitfulMasterSpark) {
                state_0 = 1;
                return;
            }
            break;
        }
        case 12:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            scale_x *= 0.98f;
            scale_y = scale_x;
            if (sequence_time >= 10) {
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                color_alpha -= 10;
            }
            STEP_POSITION();
            break;
        }
        FINISH();
    }
    case MarisaStoryObjectPolarisUnique: {
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3: {
            if (owner_character->attack_state.health <= 0)
                RETIRE_AND_RETURN();
            if (sequence_time % 5 == 0) {
                float params[3];
                params[SpawnParamHeading] =
                    RANDOM_FLOAT(60) + (spawn_params[SpawnParamHeading] + 150.0);
                params[SpawnParamSpeed] = RANDOM_FLOAT(9) + 6.0;
                params[SpawnParamVariant] = sequence_index + 14.0;
                spawn_parented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                              position_y, facing, 1, params, 3);
            }
            if (sequence_time % 20 == 0) {
                float params[3] = {0.0f, 0.0f, sequence_index + 8.0};
                spawn_parented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                              position_y, facing, 1, params, 3);
            }
            rotation_z = spin_2 + rotation_z;
            count_projectile_graze(0);
            double vertical_squared = square_float_value(position_y - target_y_1);
            if (square_float_value(position_x - target_x_0) + vertical_squared <= 10000.0 ||
                attack_state.collision_result != 0) {
                owner_character->play_character_sound(3);
                float params[3] = {0.0f, 0.0f, 12.0f};
                spawn_unparented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 13.0f;
                spawn_unparented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                                position_y, facing, 1, params, 3);
                switch (g_battle_difficulty) {
                case DifficultyNormal: {
                    float index = 0.0f;
                    do {
                        params[SpawnParamHeading] = index * 60.0;
                        params[SpawnParamSpeed] = 6.0f;
                        params[SpawnParamVariant] = 18.0f;
                        spawn_unparented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                                        position_y, facing, 1, params, 3);
                        index += 1.0;
                    } while (index < 6.0f);
                    break;
                }
                case DifficultyHard: {
                    float index = 0.0f;
                    do {
                        params[SpawnParamHeading] = index * 36.0;
                        params[SpawnParamSpeed] = 6.0f;
                        params[SpawnParamVariant] = 18.0f;
                        spawn_unparented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                                        position_y, facing, 1, params, 3);
                        index += 1.0;
                    } while (index < 10.0f);
                    break;
                }
                case DifficultyLunatic: {
                    float index = 0.0f;
                    do {
                        params[SpawnParamHeading] = index * 22.5;
                        params[SpawnParamSpeed] = 6.0f;
                        params[SpawnParamVariant] = 18.0f;
                        spawn_unparented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                                        position_y, facing, 1, params, 3);
                        index += 1.0;
                    } while (index < 16.0f);
                    break;
                }
                }
                RETIRE_AND_RETURN();
            }
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 6.0f)
                spawn_params[SpawnParamSpeed] = 6.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            STEP_POSITION();
            break;
        }
        case 4:
        case 5:
        case 6:
        case 7:
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (color_alpha > 15)
                color_alpha -= 15;
            else
                RETIRE_AND_RETURN();
            break;
        case 8:
        case 9:
        case 10:
        case 11: {
            if (!parent_object)
                RETIRE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x += 0.05f;
            scale_y = scale_x;
            if (color_alpha > 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        }
        case 12:
            if (state_0 <= 1 && owner_character->attack_state.health <= 0) {
                state_0 = 2;
                attack_state.remaining_hits = 0;
                return;
            }
            if (state_0 == 0) {
                scale_x += 0.15f;
                scale_y = scale_x;
                if (scale_x > 1.0f) {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    state_0 = 1;
                    attack_state.remaining_hits = 1;
                    return;
                }
            }
            if (state_0 == 1) {
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (--count_1 <= 0)
                    attack_state.remaining_hits = 0;
                if (attack_state.remaining_hits <= 0) {
                    state_0 = 2;
                    return;
                }
            }
            if (state_0 == 2) {
                scale_x *= 0.99f;
                scale_y = scale_x;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_red -= 5;
                    color_green -= 5;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        case 13:
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha > 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        case 14:
        case 15:
        case 16:
        case 17:
            if (color_alpha <= 10)
                RETIRE_AND_RETURN();
            color_alpha -= 10;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 18:
            if (owner_character->attack_state.health <= 0 || attack_state.remaining_hits <= 0) {
                float params[3] = {0.0f, 0.0f, 4.0f};
                spawn_parented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                              position_y, facing, 1, params, 3);
                RETIRE_AND_RETURN();
            }
            if (sequence_time % 20 == 0) {
                float params[3] = {0.0f, 0.0f, 10.0f};
                spawn_parented_related_object(MarisaStoryObjectPolarisUnique, position_x,
                                              position_y, facing, 1, params, 3);
            }
            rotation_z += 2.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            STEP_POSITION();
            break;
        }
        FINISH();
    }
    case MarisaStoryObjectOrrerysUniverse: {
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            if (owner_character->attack_state.health <= 0) {
                float params[3] = {0.0f, 0.0f, 6.0f};
                spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamVariant] = 7.0f;
                spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                position_y, facing, 1, params, 3);
                RETIRE_AND_RETURN();
            }
            if (owner_character->current_action == MarisaOrrerysUniversePattern) {
                if (owner_character->sequence_index >= 2 && owner_character->sequence_index <= 4)
                    count_0 = 0;

                if (owner_character->sequence_index == 5 && owner_character->flag_4 == 1 &&
                    owner_character->random_3 == sequence_index + 1) {
                    owner_character->random_3 = 0;
                    owner_character->play_character_sound(0);
                    float params[3];
                    params[SpawnParamHeading] = -atan2_degrees(
                        attack_state.opponent->position_y - owner_character->position_y,
                        (attack_state.opponent->position_x - owner_character->position_x) * facing);
                    params[SpawnParamSpeed] = 7.0f;
                    params[SpawnParamVariant] = 8.0f;
                    spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                    position_y, facing, 1, params, 3);
                    params[SpawnParamVariant] = 9.0f;
                    spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                    position_y, facing, 1, params, 3);
                    params[SpawnParamVariant] = 10.0f;
                    spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                    position_y, facing, 1, params, 3);
                }

                if (owner_character->sequence_index == 6 && owner_character->flag_4 == 1 &&
                    sequence_time % 5 == 0) {
                    ++count_0;
                    owner_character->play_character_sound(0);
                    float params[3] = {spawn_params[SpawnParamHeading] + owner_character->heading_0,
                                       4.0f, (count_0 % 4) + 11.0};
                    spawn_parented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                  position_y, facing, 1, params, 3);
                    params[SpawnParamVariant] = 9.0f;
                    spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                    position_y, facing, 1, params, 3);
                }

                if (owner_character->sequence_index == 7 && owner_character->flag_4 == 1 &&
                    count_0 == 0) {
                    count_0 = 1;
                    if (sequence_index == 0)
                        owner_character->play_character_sound(10);
                    float params[3] = {spawn_params[SpawnParamHeading] + owner_character->heading_0,
                                       0.0f, 19.0f};
                    spawn_parented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                  position_y, facing, 1, params, 3);
                    params[SpawnParamVariant] = 21.0f;
                    spawn_parented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                  position_y, facing, 1, params, 3);
                }
            }
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading] -
                                                                 owner_character->heading_0) *
                             owner_character->distance_1 * facing +
                         owner_character->position_x;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading] -
                                                               owner_character->heading_0) *
                             owner_character->distance_1 +
                         (owner_character->position_y + 100.0);
            break;
        }
        case 6:
        case 9:
            scale_x *= 0.9f;
            scale_y = scale_x;
            if (color_alpha > 10) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            } else
                RETIRE_AND_RETURN();
            break;
        case 7:
        case 10:
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha > 10) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            } else
                RETIRE_AND_RETURN();
            break;
        case 8: {
            count_projectile_graze(5);
            if (owner_character->attack_state.health > 0 && attack_state.remaining_hits > 0) {
                spawn_params[SpawnParamSpeed] += 0.1f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
                if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f ||
                    position_y < -100.0)
                    RETIRE_AND_RETURN();
                break;
            }
            float params[3] = {0.0f, 0.0f, 9.0f};
            spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                            position_y, facing, 1, params, 3);
            params[SpawnParamVariant] = 10.0f;
            spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                            position_y, facing, 1, params, 3);
            RETIRE_AND_RETURN();
        }
        case 11:
        case 12:
        case 13:
        case 14:
            rotation_z = spin_0 + rotation_z;
            count_projectile_graze(1);
            if (owner_character->attack_state.health <= 0 || attack_state.remaining_hits <= 0) {
                float params[3];
                params[SpawnParamHeading] = rotation_z;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = sequence_index + 4.0;
                spawn_unparented_related_object(MarisaStoryObjectOrrerysUniverse, position_x,
                                                position_y, facing, 1, params, 3);
                RETIRE_AND_RETURN();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0f ||
                position_y < -100.0)
                RETIRE_AND_RETURN();
            break;
        case 15:
        case 16:
        case 17:
        case 18:
            scale_x += 0.2f;
            scale_y = scale_x;
            if (color_alpha > 15)
                color_alpha -= 15;
            else
                RETIRE_AND_RETURN();
            break;
        case 19:
        case 20: {
            if (parent_object) {
                position_x = lookup_orientation_cosine_quantized_abs(
                                 -parent_object->spawn_params[SpawnParamHeading] -
                                 owner_character->heading_0) *
                                 50.0 * facing +
                             parent_object->position_x;
                position_y = lookup_orientation_sine_quantized_abs(
                                 -parent_object->spawn_params[SpawnParamHeading] -
                                 owner_character->heading_0) *
                                 50.0 +
                             parent_object->position_y;
                rotation_z =
                    parent_object->spawn_params[SpawnParamHeading] + owner_character->heading_0;
            } else {
                flag_0 = 1;
                attack_state.remaining_hits = 0;
            }
            if (flag_0 == 0) {
                if (owner_character->attack_state.health <= 0) {
                    flag_0 = 1;
                    attack_state.remaining_hits = 0;
                    return;
                }
                if (owner_character->flag_4 == 0 ||
                    owner_character->current_action != MarisaOrrerysUniversePattern ||
                    owner_character->sequence_index != 7) {
                    flag_0 = 1;
                    attack_state.remaining_hits = 0;
                    return;
                }
                if (sequence_time <= 60) {
                    if (sequence_time == 60)
                        attack_state.remaining_hits = 1;
                } else {
                    scale_y += 0.1f;
                    if (scale_y > 1.0f)
                        scale_y = 1.0f;
                    count_projectile_graze(0);
                    if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                        count_1 = 0;
                        attack_state.remaining_hits = 1;
                        attack_state.collision_result = 0;
                    }
                }
            } else {
                attack_state.remaining_hits = 0;
                scale_y *= 0.9f;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        }
        case 21:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            } else
                flag_0 = 1;
            if (flag_0 == 0) {
                scale_x = lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.2f + 1.0;
                scale_y = scale_x;
                if (color_alpha <= 245)
                    color_alpha += 10;
                else
                    color_alpha = 255;

                if (owner_character->attack_state.health <= 0 || owner_character->flag_4 == 0 ||
                    owner_character->current_action != MarisaOrrerysUniversePattern ||
                    owner_character->sequence_index != 7) {
                    flag_0 = 1;
                    return;
                }
            } else {
                scale_y *= 0.98f;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        }
        FINISH();
    }
    case MarisaStoryObjectFruitfulMasterSpark: {
        switch (sequence_index) {
        case 1:
        case 3:
        case 5:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            if (state_0 == 0) {
                if (owner_character->current_action <= MarisaFruitfulMasterSparkPatternA - 1 ||
                    owner_character->current_action >= MarisaFruitfulMasterSparkFollowUpB + 1 ||
                    owner_character->sequence_index >= 2)
                    state_0 = 2;
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                    count_1 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.99f;
                scale_x += 0.2f;
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 2:
        case 4:
        case 6:
            scale_y += 0.2f;
            scale_x += 0.05f;
            if (color_alpha > 5)
                color_alpha -= 5;
            else
                RETIRE_AND_RETURN();
            break;
        case 7: {
            if (state_0 != 0) {
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
                break;
            }
            if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(70) * 0.1f + 10.0;
                params[SpawnParamVariant] = 12.0f;
                spawn_unparented_related_object(MarisaStoryObjectFruitfulMasterSpark, position_x,
                                                position_y, facing, 1, params, 3);
            }
            if (g_battle_difficulty == DifficultyLunatic && sequence_time % 3 == 0) {
                double center = spawn_params[SpawnParamHeading] + 180.0 + 60.0;
                float params[4];
                params[SpawnParamHeading] = center - RANDOM_FLOAT(120);
                params[SpawnParamSpeed] = RANDOM_FLOAT(13) + 12.0;
                params[SpawnParamVariant] = RANDOM_FLOAT(4);
                params[SpawnParamSpin3] = RANDOM_FLOAT(60) * 0.1f - 3.0;
                spawn_unparented_related_object(MarisaStoryObjectFruitfulMasterSparkChild,
                                                position_x, position_y, facing, 1, params, 4);
            }
            if (g_battle_difficulty == DifficultyHard && sequence_time % 5 == 0) {
                double center = spawn_params[SpawnParamHeading] + 180.0 + 40.0;
                float params[4];
                params[SpawnParamHeading] = center - RANDOM_FLOAT(80);
                params[SpawnParamSpeed] = RANDOM_FLOAT(13) + 12.0;
                params[SpawnParamVariant] = RANDOM_FLOAT(4);
                params[SpawnParamSpin3] = RANDOM_FLOAT(60) * 0.1f - 3.0;
                spawn_unparented_related_object(MarisaStoryObjectFruitfulMasterSparkChild,
                                                position_x, position_y, facing, 1, params, 4);
            }
            short action = owner_character->current_action;
            if (action == MarisaFruitfulMasterSparkPatternA ||
                action == MarisaFruitfulMasterSparkFollowUpA) {
                position_x = 100 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 105.0;
                if (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpA &&
                    owner_character->sequence_index > 1)
                    state_0 = 1;
            } else if (action == MarisaFruitfulMasterSparkPatternB ||
                       action == MarisaFruitfulMasterSparkFollowUpB) {
                position_x = 90 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 130.0;
                if (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpB &&
                    owner_character->sequence_index > 1)
                    state_0 = 1;
            } else {
                state_0 = 1;
                break;
            }
            break;
        }
        case 9: {
            if (state_0 == 0) {
                radius_0 += spawn_params[SpawnParamSpeed];
                spawn_params[SpawnParamSpeed] *= 0.95f;
                scale_x += spawn_params[SpawnParamGrowth3];
                scale_y = scale_x;
                spawn_params[SpawnParamGrowth3] *= 0.8f;
                short action = owner_character->current_action;
                if ((action == MarisaFruitfulMasterSparkFollowUpA ||
                     action == MarisaFruitfulMasterSparkFollowUpB) &&
                    owner_character->sequence_index == 1) {
                    spawn_params[SpawnParamGrowth3] = 0.75f;
                    spawn_params[SpawnParamSpeed] = 7.0f;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                radius_0 += spawn_params[SpawnParamSpeed];
                spawn_params[SpawnParamSpeed] *= 0.9f;
                scale_x = spawn_params[SpawnParamGrowth3] + scale_x;
                scale_y = scale_x;
                spawn_params[SpawnParamGrowth3] = 0.95f * spawn_params[SpawnParamGrowth3];
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            if (parent_object) {
                double cosine =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
                position_x = cosine * radius_0 * facing + parent_object->position_x;
                double sine =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]);
                position_y = sine * radius_0 + parent_object->position_y;
            }
            if (state_0 == 2) {
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        }
        case 10:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            if (state_0 == 0) {
                if (owner_character->current_action <= MarisaFruitfulMasterSparkPatternA - 1)
                    state_0 = 2;
                else if (owner_character->current_action >= MarisaFruitfulMasterSparkFollowUpB + 1)
                    state_0 = 2;
                if (scale_y < 0.1f)
                    scale_y += 0.005f;
                else {
                    scale_y = 0.1f;
                    attack_state.remaining_hits = 1;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                if (owner_character->current_action <= MarisaFruitfulMasterSparkPatternA - 1 ||
                    owner_character->current_action >= MarisaFruitfulMasterSparkFollowUpB + 1)
                    state_0 = 2;

                if ((owner_character->current_action == MarisaFruitfulMasterSparkFollowUpA ||
                     owner_character->current_action == MarisaFruitfulMasterSparkFollowUpB) &&
                    owner_character->sequence_index == 1) {
                    float params[3];
                    params[SpawnParamHeading] = rotation_z;
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        select_sequence(5);
                        params[SpawnParamVariant] = 6.0f;
                        scale_x = 4.0f;
                        scale_y = 2.0f;
                        break;
                    case DifficultyHard:
                        select_sequence(3);
                        params[SpawnParamVariant] = 4.0f;
                        scale_x = 6.0f;
                        scale_y = 1.5f;
                        break;
                    case DifficultyNormal:
                        select_sequence(3);
                        params[SpawnParamVariant] = 2.0f;
                        scale_x = 10.0f;
                        scale_y = 1.0f;
                        break;
                    case DifficultyEasy:
                        select_sequence(1);
                        params[SpawnParamVariant] = 2.0f;
                        scale_x = 10.0f;
                        scale_y = 1.0f;
                        break;
                    }
                    state_0 = 0;
                    count_1 = 0;
                    params[SpawnParamSpeed] = 0.0f;
                    spawn_unparented_related_object(MarisaStoryObjectFruitfulMasterSpark,
                                                    position_x, position_y, facing, 1, params, 3);
                    owner_character->play_character_sound(11);
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    return;
                }
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                    count_1 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.99f;
                scale_x += 0.2f;
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 11: {
            if (state_0 != 0) {
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
                break;
            }
            if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(30) * 0.1f + 2.0;
                params[SpawnParamVariant] = 12.0f;
                spawn_unparented_related_object(MarisaStoryObjectFruitfulMasterSpark, position_x,
                                                position_y, facing, 1, params, 3);
            }
            if (owner_character->current_action == MarisaFruitfulMasterSparkPatternA ||
                owner_character->current_action == MarisaFruitfulMasterSparkFollowUpA) {
                position_x = 100 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 105.0;
                if (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpA &&
                    owner_character->sequence_index == 1) {
                    select_sequence(7);
                    return;
                }
            }
            if (owner_character->current_action == MarisaFruitfulMasterSparkPatternB ||
                owner_character->current_action == MarisaFruitfulMasterSparkFollowUpB) {
                position_x = 90 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 130.0;
                if (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpB &&
                    owner_character->sequence_index == 1) {
                    select_sequence(7);
                    return;
                }
            }
            if (owner_character->current_action <= MarisaFruitfulMasterSparkPatternA - 1)
                state_0 = 1;
            else if (owner_character->current_action >= MarisaFruitfulMasterSparkFollowUpB + 1)
                state_0 = 1;
            break;
        }
        case 12:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            scale_x *= 0.98f;
            scale_y = scale_x;
            if (sequence_time >= 10) {
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                color_alpha -= 10;
            }
            STEP_POSITION();
            break;
        }
        FINISH();
    }
    case MarisaStoryObjectFruitfulMasterSparkChild: {
        rotation_z = spawn_params[SpawnParamSpin3] + rotation_z;
        if (frame_index == 0) {
            if (attack_state.collision_result != 0) {
                next_sequence_frame();
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
        } else {
            if (color_alpha < 5)
                RETIRE_AND_RETURN();
            color_alpha -= 5;
            scale_x += 0.05f;
            scale_y = scale_x;
        }
        STEP_POSITION();
        if (position_x > 1380.0f || position_x < -100.0 || position_y < -200.0 ||
            position_y > 1000.0)
            RETIRE_AND_RETURN();
        FINISH();
    }
    case FighterObjectParticle: {
        update_ping_pong_motion_and_periodic_spawn();
        FINISH();
    }
    case 989: {
        {
            if (owner_character->current_action < FighterHitCancelOnlyFirst)
                RETIRE_AND_RETURN();
            if (owner_character->attack_state.hit_stop > 0)
                return;
            if (sequence_index == 0) {
                position_x =
                    facing * spawn_params[SpawnParamOffsetX0] + owner_character->position_x;
                position_y = owner_character->position_y + spawn_params[SpawnParamOffsetY1];
                scale_x += 0.001f;
                scale_y += 0.001f;
                if (color_blue < 250)
                    color_blue += 5;
                else {
                    color_blue = 255;
                    color_green += 4;
                }
                if (sequence_time >= 120) {
                    select_sequence(2);
                    float params[3] = {0.0f, 0.0f, 3.0f};
                    spawn_parented_related_object(989, position_x, position_y, facing, 1, params,
                                                  3);
                    color_blue = 255;
                    color_green = 255;
                    color_red = 255;
                    return;
                }
            }
            if (sequence_index == 1) {
                if (color_alpha < 250)
                    color_alpha += 5;
                else
                    color_alpha = 255;
                scale_x -= 0.002f;
                scale_y -= 0.002f;
                if (parent_object) {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    if (parent_object->sequence_index == 2)
                        RETIRE_AND_RETURN();
                }
            }
            if (sequence_index == 2) {
                if (color_alpha < 10)
                    RETIRE_AND_RETURN();
                scale_x *= 0.9f;
                scale_y = scale_x;
                color_alpha -= 10;
                color_green -= 10;
                color_red -= 10;
            }
            if (sequence_index == 3) {
                if (color_alpha < 5)
                    RETIRE_AND_RETURN();
                scale_x += 0.1f;
                scale_y += 0.1f;
                color_alpha -= 5;
                color_green -= 5;
                color_red -= 5;
            }
            FINISH();
        }
    }
    case MarisaObjectSparkCharge: {
        {
            position_x = owner_character->position_x - 82 * facing;
            position_y = owner_character->position_y + 132.0;
            if ((owner_character->current_action == MarisaSpellMasterSpark &&
                 owner_character->sequence_index == 1) ||
                (owner_character->current_action == FighterSpellActionFirst + 1 &&
                 owner_character->sequence_index == 1) ||
                (owner_character->current_action == MarisaSpellFinalSpark &&
                 owner_character->sequence_index == 1) ||
                (owner_character->current_action == MarisaSpellFruitfulMasterSpark &&
                 owner_character->sequence_index == 4) ||
                (owner_character->current_action == MarisaSpellFruitfulMasterSpark &&
                 owner_character->sequence_index == 5) ||
                (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpA &&
                 owner_character->sequence_index == 1) ||
                (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpA &&
                 owner_character->sequence_index == 2) ||
                (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpB &&
                 owner_character->sequence_index == 1) ||
                (owner_character->current_action == MarisaFruitfulMasterSparkFollowUpB &&
                 owner_character->sequence_index == 2)) {
            } else
                RETIRE_AND_RETURN();
            FINISH();
        }
    }
    case FighterObjectGuardBarrier: {
        rotation_z += 5.0;
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterCrouchingGuardFirst - 1 &&
                owner_character->current_action < FighterAirGuard) {
                position_x = 57 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 60.0;
            }
            if (owner_character->current_action > FighterHitReactionLast &&
                owner_character->current_action < FighterCrouchingGuardFirst) {
                position_x = 57 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 94.0;
            }
            if (owner_character->current_action == FighterAirGuard) {
                position_x = 57 * facing + owner_character->position_x;
                position_y = owner_character->position_y + 100.0;
            }
            if (owner_character->current_action < FighterStandingGuardFirst ||
                owner_character->current_action > FighterAirGuard) {
                next_sequence_block();
                owner_character->guard_barrier_spawned = 0;
            }
        }
        if (sequence_index == 1) {
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
        }
        FINISH();
    }
    case FighterObjectStoryCarrier: {
        switch (sequence_index) {
        case 0:
        case 1: {
            owner_character->position_x = position_x;
            if (position_x > 1480.0f || position_x < -200.0)
                RETIRE_AND_RETURN();
            if (sequence_index >= 1)
                velocity_y -= acceleration_y;
        } break;
        }
        position_x = facing * velocity_x + position_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.2f;
        }
        return;
    }
    default:
        advance_animation();
        return;
    }
}
