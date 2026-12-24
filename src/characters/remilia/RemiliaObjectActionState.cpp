// 0x00557690: per-frame behaviour of each RemiliaObject action.
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/remilia/RemiliaActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

#define ACTIVE_DEMON_LORD_WALK_B(period)                                                    \
    {                                                                                       \
        if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5)) {                                \
            retire();                                                                       \
            return;                                                                         \
        }                                                                                   \
        if (attack_state.collision_result == th105::CollisionGrazed) {                      \
            ++graze_count;                                                                  \
            ++attack_state.remaining_hits;                                                  \
            attack_state.collision_result = 0;                                              \
        }                                                                                   \
        count_recoverable_clash(5);                                                         \
        int const state = attack_state.collision_result;                                    \
        if (state == 4 || state == 8)                                                       \
            attack_state.remaining_hits = 0;                                                \
        if (state != 0 && ++timer_0 >= 3 && attack_state.remaining_hits > 0) {              \
            attack_state.collision_result = 0;                                              \
            timer_0 = 0;                                                                    \
        }                                                                                   \
        if (sequence_time % period == 0) {                                                  \
            float params[3];                                                                \
            params[SpawnParamHeading] = rotation_z;                                         \
            params[SpawnParamGrowth1] = 0;                                                  \
            params[SpawnParamVariant] = 1;                                                  \
            SPAWN_UNPARENTED(RemiliaObjectDemonLordWalkB, 1, 3);                            \
        }                                                                                   \
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]); \
        rotation_z = spawn_params[SpawnParamHeading];                                       \
    }

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

} // namespace th105

void RemiliaObject::update_action()
{
    switch (current_action) {
    case RemiliaObjectShotB: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered ||
            OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3)) {
                retire();
                return;
            }
            if (frame_timer >= 90 || attack_state.collision_result != 0) {
                retire();
                float params[3];
                params[SpawnParamVariant] = 2;
                for (int n = 0; n < 3; ++n) {
                    params[SpawnParamHeading] = random_float(360);
                    params[SpawnParamSpeed] = random_float(5) + 10.0;
                    SPAWN_UNPARENTED(RemiliaObjectShotB, 1, 3);
                }
                params[SpawnParamVariant] = 3;
                for (int n = 0; n < 3; ++n) {
                    params[SpawnParamHeading] = random_float(360);
                    params[SpawnParamSpeed] = random_float(10) + 5.0;
                    SPAWN_UNPARENTED(RemiliaObjectShotB, 1, 3);
                }
                return;
            }
        }
        if (sequence_index == 1) {
            if (!parent_object) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
            velocity_x = parent_object->velocity_x;
            velocity_y = parent_object->velocity_y;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= 0.5;
            if (color_alpha < 10) {
                retire();
                return;
            }
            color_alpha -= 10;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        return;
    }

    case RemiliaObjectShotC: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 2)) {
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
                replace_secondary_animation(991, 20, 20, 1, RenderBlendAdditive);
            }
            if (attack_state.collision_result == th105::CollisionGrazed && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            count_recoverable_clash(1);
            int const state = attack_state.collision_result;
            if (state == 4 || state == 8)
                attack_state.remaining_hits = 0;
            if (state != 0) {
                spawn_params[SpawnParamSpeed] = 2;
                ++count_0;
                if (count_0 >= 3) {
                    if (attack_state.remaining_hits <= 0)
                        goto burst;
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (attack_state.remaining_hits <= 0) {
            burst:
                float params[3];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 1;
                SPAWN_UNPARENTED(RemiliaObjectShotC, 1, 3);
                retire();
                return;
            }
            spawn_params[SpawnParamSpeed] += 0.5;
            if (spawn_params[SpawnParamSpeed] >= 6.0f)
                turn_heading_toward_related(0, 0.5f, 100);
            if (spawn_params[SpawnParamSpeed] > 12.0f)
                spawn_params[SpawnParamSpeed] = 12;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1) {
            scale_y = scale_x = scale_x * 0.9f;
            if (sequence_time >= 10) {
                if (color_alpha < 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
            }
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        return;
    }

    case RemiliaObjectDemonLordWalkA:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= 15) {
                if (color_alpha < 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
            }
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.15f;
        }
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectVampireClaw:
        if (owner_character->current_action != RemiliaSkillVampireClaw &&
            owner_character->current_action != RemiliaSkillVampireClaw + SkillStrong) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->sequence_index == 0)
                position_relative_to_owner_offsets(0, 0);
            break;
        case 1:
            if (owner_character->sequence_index == 1)
                position_relative_to_owner_offsets(0, 0);
            break;
        case 2:
            if (owner_character->sequence_index == 2)
                position_relative_to_owner_offsets(0, 0);
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            retire();
        return;

    case RemiliaObjectServantFlier: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 2)) {
                retire();
                return;
            }
            scale_x = 1.0f - ease_0;
            ease_0 *= 0.85f;
            scale_y = scale_x;
            rotation_z = angle_2 + angle_1;
            angle_1 *= 0.95f;
            angle_2 = drift_3 + angle_2;
            if (static_cast<double>(sequence_time) >= spawn_params[SpawnParamDuration3]) {
                owner_character->play_character_sound(1);
                float params[3];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 1;
                SPAWN_UNPARENTED(RemiliaObjectServantFlier, 1, 3);
                params[SpawnParamVariant] = 2;
                SPAWN_UNPARENTED(RemiliaObjectServantFlier, 1, 3);
                params[SpawnParamVariant] = 3;
                SPAWN_UNPARENTED(RemiliaObjectServantFlier, 1, 3);
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            velocity_x += accel_4;
            accel_4 *= 0.95f;
            position_x += facing * velocity_x * 0.25;
            position_y += velocity_y;
            break;
        }
        case 1:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 2)) {
                retire();
                return;
            }
            if (attack_state.collision_result == th105::CollisionGrazed && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            count_recoverable_clash(3);
            if (attack_state.collision_result != 0) {
                spawn_params[SpawnParamSpeed] = 2;
                ++count_0;
                if (count_0 >= 3) {
                    if (attack_state.remaining_hits <= 0) {
                        retire();
                        return;
                    }
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (attack_state.remaining_hits <= 0) {
                retire();
                return;
            }
            spawn_params[SpawnParamSpeed] += 0.5;
            if (spawn_params[SpawnParamSpeed] >= 6.0f)
                turn_heading_toward_related(0, 0.5f, 100);
            if (spawn_params[SpawnParamSpeed] > 12.0f)
                spawn_params[SpawnParamSpeed] = 12;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            position_x += facing * velocity_x;
            position_y += velocity_y;
            break;
        case 2:
            if (color_alpha < 5) {
                retire();
                return;
            }
            scale_y = scale_x = growth_0 + scale_x;
            growth_0 *= 0.9f;
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            break;
        case 3:
            if (color_alpha < 5) {
                retire();
                return;
            }
            scale_y = scale_x = growth_0 + scale_x;
            rotation_z -= spin_1;
            spin_1 *= 0.9f;
            growth_0 = 0.9f * growth_0;
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            break;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        if (advance_animation())
            retire();
        return;
    }

    case RemiliaObjectChainGang: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if ((owner_character->current_action != RemiliaSkillChainGang &&
                 owner_character->current_action != RemiliaSkillChainGang + SkillStrong) ||
                owner_character->sequence_index >= 3) {
                scale_y = scale_x = scale_x * 0.9f;
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            } else {
                position_relative_to_owner_offsets(20, 100);
            }
            break;
        case 1:
        case 2: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 2)) {
                retire();
                return;
            }
            if (sequence_time == 1 &&
                (owner_character->current_action == RemiliaSkillChainGang ||
                 owner_character->current_action == RemiliaSkillChainGang + SkillStrong) &&
                (owner_character->sequence_index == 1 || owner_character->sequence_index == 2)) {
                heading_2 = spawn_params[SpawnParamHeading];
                float const wanted =
                    -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                   (attack_state.opponent->position_x - position_x) * facing);
                float const delta = wanted - spawn_params[SpawnParamHeading];
                float diff = static_cast<int>(delta) % 360;
                if (diff > 180.0f)
                    diff -= 360.0;
                if (diff < -180.0f)
                    diff = 360.0 + diff;
                float const magnitude = fabs(diff);
                if (magnitude <= 20.0f)
                    heading_2 = wanted;
                else if (diff < 0.0f)
                    heading_2 -= 20.0;
                else if (diff > 0.0f)
                    heading_2 += 20.0;
                float params[4];
                params[SpawnParamHeading] = heading_2;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamOrdinal3] = spawn_params[SpawnParamOrdinal3] + 1.0;
                if (sequence_index == 1) {
                    params[SpawnParamVariant] = 2;
                    SPAWN_AT(
                        RemiliaObjectChainGang,
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 +
                            position_y,
                        1, 4);
                } else {
                    params[SpawnParamVariant] = 1;
                    SPAWN_AT(
                        RemiliaObjectChainGang,
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 +
                            position_y,
                        1, 4);
                }
                params[SpawnParamVariant] = 3;
                SPAWN_AT(RemiliaObjectChainGang,
                         lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 * facing +
                             position_x,
                         lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 +
                             position_y,
                         1, 4);
                next_sequence_frame();
            }
            if (sequence_time >= 90) {
                float params[4];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                params[SpawnParamOrdinal3] = 0;
                SPAWN_AT(RemiliaObjectChainGang,
                         lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 * facing +
                             position_x,
                         lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 +
                             position_y,
                         1, 4);
                owner_character->play_character_sound(17);
                retire();
                return;
            }
            break;
        }
        case 3:
            scale_y = scale_x = scale_x * 0.9f;
            if (sequence_time >= 4) {
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            scale_y = scale_x = scale_x * 0.9f;
            if (sequence_time >= 4) {
                attack_state.remaining_hits = 0;
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_animation())
            retire();
        return;
    }

    case RemiliaObjectDemonsDinnerFork:
        if (attack_state.collision_result == th105::CollisionClashOverpowered ||
            OUTSIDE_BOUNDS(1480.0f, -200.0, 1160.0f, -400.0)) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 4)) {
                retire();
                return;
            }
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.remaining_hits <= 0) {
                if (color_alpha < 15) {
                    retire();
                    return;
                }
                color_alpha -= 15;
                color_green -= 15;
                color_blue -= 15;
            } else if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = rotation_z;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 2;
                SPAWN_UNPARENTED(RemiliaObjectDemonsDinnerFork, 1, 3);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x += facing * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 2) {
            scale_x += 0.05f;
            scale_y *= 0.95f;
            if (color_alpha < 15) {
                retire();
                return;
            }
            color_alpha -= 15;
            color_green -= 15;
            color_blue -= 15;
        }
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectDemonLordCradle:
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != RemiliaSkillDemonLordCradle) {
                retire();
                return;
            }
            if (owner_character->sequence_index <= 3)
                position_relative_to_owner_offsets(0, 0);
            else {
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                goto fade;
            }
            break;
        case 1:
            if (owner_character->current_action != RemiliaSkillDemonLordCradle + SkillStrong) {
                retire();
                return;
            }
            if (owner_character->sequence_index <= 3)
                position_relative_to_owner_offsets(0, 0);
            else {
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                goto fade;
            }
            break;
        fade:
            color_alpha -= 20;
            color_green -= 20;
            color_blue -= 20;
            break;
        }
        if (owner_character->attack_state.hit_stop != 0)
            return;
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectDemonLordWalkB:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0)
            ACTIVE_DEMON_LORD_WALK_B(10);
        if (sequence_index == 1) {
            scale_y = scale_x = scale_x + 0.15f;
            if (sequence_time >= 10) {
                if (color_alpha < 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
            }
        }
        if (sequence_index == 2) {
            scale_y = scale_x = spawn_params[SpawnParamGrowth1] + scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.8f;
            if (color_alpha < 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
        }
        if (sequence_index == 3)
            ACTIVE_DEMON_LORD_WALK_B(7);
        if (sequence_index == 4)
            ACTIVE_DEMON_LORD_WALK_B(5);
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectDemonLordArrow:
        if (sequence_index == 0) {
            if ((owner_character->current_action != RemiliaSkillDemonLordArrow &&
                 owner_character->current_action != RemiliaSkillDemonLordArrow + SkillStrong) ||
                owner_character->sequence_index != 4) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(0, 0);
        }
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectSealingFear: {
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0) ||
            attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            scale_y = scale_x = scale_x + 0.2f;
            if (color_alpha < 15) {
                retire();
                return;
            }
            color_alpha -= 15;
            color_green -= 15;
            color_blue -= 15;
            break;
        case 1:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            rotation_z = spin_1 + rotation_z;
            scale_y = scale_x = scale_x + 0.02f;
            if (sequence_time >= 0) {
                if (color_alpha <= 5) {
                    retire();
                    return;
                }
                color_alpha -= 5;
            }
            break;
        case 2:
            if ((owner_character->current_action != RemiliaSkillSealingFear &&
                 owner_character->current_action != RemiliaSkillSealingFear + SkillStrong) ||
                owner_character->sequence_index != 3) {
                retire();
                return;
            }
            position_x = facing * owner_character->velocity_x + owner_character->position_x;
            position_y = owner_character->velocity_y + owner_character->position_y;
            break;
        case 3:
            rotation_z += 5.0;
            scale_y = scale_x = scale_x + 0.05f;
            if (color_alpha <= 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            break;
        case 4: {
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            double const y = position_y;
            if (y - stage_surface_height_at_x(this) > 10.0)
                retire();
            else {
                double const next_y = position_y;
                if (next_y - stage_surface_height_at_x(this) < -10.0 ||
                    attack_state.remaining_hits <= 0)
                    retire();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 3.0;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += velocity_x * facing;
            position_y = velocity_y + position_y;
            float params[3];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_AT(RemiliaObjectSealingFear,
                     (static_cast<unsigned>(selector_random_roll(40))) + position_x - 20.0,
                     position_y, 1, 3);
            break;
        }
        case 6: {
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            double const y = position_y;
            if (y - stage_surface_height_at_x(this) > 10.0)
                retire();
            else {
                double const next_y = position_y;
                if (next_y - stage_surface_height_at_x(this) < -10.0 ||
                    attack_state.remaining_hits <= 0)
                    retire();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 3.0;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += velocity_x * facing;
            position_y = velocity_y + position_y;
            float params[3];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_AT(RemiliaObjectSealingFear,
                     (static_cast<unsigned>(selector_random_roll(40))) + position_x - 20.0,
                     position_y, 1, 3);
            break;
        }
        case 5:
        case 7:
            scale_x += 0.05f;
            scale_y *= 0.98f;
            if (sequence_time >= 0) {
                if (color_alpha > 10) {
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
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            retire();
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7) {
            retire();
            return;
        }
        return;
    }

    case RemiliaObjectMelee:
        switch (sequence_index) {
        case 0:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttack6A &&
                owner_character->current_action != FighterAttackAAAA) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 1:
        case 2:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAttackAAA) {
                retire();
                return;
            }
            if (owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        case 3:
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
        case 4:
            position_relative_to_owner_offsets(0, 0);
            if (owner_character->current_action != FighterAirAttack2A ||
                owner_character->frame_index == 0) {
                retire();
                return;
            }
            break;
        }
        if (owner_character->attack_state.hit_stop != 0)
            return;
        if (advance_animation()) {
            retire();
            return;
        }
        if (sequence_index > 9 || frame_index != 0 || frame_timer != 0)
            return;
        retire();
        return;

    case RemiliaObjectRedNightlessCastle:
        if (attack_state.collision_result == th105::CollisionGrazed) {
            ++graze_count;
            ++attack_state.remaining_hits;
            attack_state.collision_result = 0;
        }
        if (attack_state.collision_result != 0 && ++count_0 >= 6) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            count_0 = 0;
        }
        if (sequence_index <= 1) {
            if (owner_character->current_action != RemiliaSpellRedNightlessCastle ||
                owner_character->sequence_index >= 4) {
                select_sequence(2);
                attack_state.remaining_hits = 0;
                return;
            }
            position_x = owner_character->position_x;
        }
        position_y = stage_surface_height_at_x(this);
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectHeartBreak:
        switch (sequence_index) {
        case 0:
        case 1:
            if (owner_character->current_action != RemiliaSpellHeartBreak) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(0, 0);
            break;
        case 2: {
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float const angle = spawn_params[SpawnParamHeading];
            rotation_z = angle;
            if (position_x > 1680.0 || position_x < -400.0) {
                retire();
                return;
            }
            float params[3];
            params[SpawnParamHeading] = angle;
            params[SpawnParamSpeed] = 5;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(RemiliaObjectHeartBreak, 1, 3);
            break;
        }
        case 3:
            if (color_alpha < 5) {
                retire();
                return;
            }
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            scale_y *= 0.95f;
            scale_x += 0.01f;
            rotation_z = spawn_params[SpawnParamHeading];
            spawn_params[SpawnParamSpeed] = 0.95f * spawn_params[SpawnParamSpeed];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 4:
            if (color_alpha < 5) {
                retire();
                return;
            }
            scale_y = scale_x = growth_0 + scale_x;
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            growth_0 *= 0.9f;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        if (sequence_time != 0 || frame_timer != 0 || frame_index != 0 || sequence_index != 2)
            return;
        retire();
        return;

    case RemiliaObjectDemonKingCradle:
        switch (sequence_index) {
        case 0:
            if (color_alpha < 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
            scale_y = scale_x = growth_0 + scale_x;
            rotation_z -= spin_1;
            spin_1 *= 0.9f;
            growth_0 = 0.9f * growth_0;
            break;
        case 1:
            if (color_alpha >= 10) {
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
                scale_y = scale_x = growth_0 + scale_x;
                rotation_z -= spin_1;
                spin_1 *= 0.9f;
                growth_0 = 0.9f * growth_0;
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectScarletDevil:
        if (attack_state.collision_result == th105::CollisionGrazed) {
            ++graze_count;
            ++attack_state.remaining_hits;
            attack_state.collision_result = 0;
        }
        if (attack_state.collision_result != 0 && ++count_0 >= 6) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            count_0 = 0;
        }
        if (sequence_index <= 1) {
            if (owner_character->current_action != RemiliaSpellScarletDevil ||
                owner_character->sequence_index >= 3) {
                select_sequence(2);
                attack_state.remaining_hits = 0;
                return;
            }
            position_x = owner_character->position_x;
            position_y = stage_surface_height_at_x(this);
        }
        if (sequence_index == 4) {
            scale_y = scale_x = 1.0f - ease_0;
            ease_0 *= 0.85f;
            if (count_0 == 0) {
                if (owner_character->current_action == RemiliaSpellScarletDevil &&
                    owner_character->sequence_index < 3)
                    position_x = owner_character->position_x;
                else
                    count_0 = 1;
            }
            if (count_0 == 1) {
                if (color_alpha <= 20) {
                    retire();
                    return;
                }
                color_alpha -= 20;
            }
            position_y = stage_surface_height_at_x(this);
        }
        if (sequence_index == 5) {
            if (frame_index == 17) {
                if (color_alpha <= 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
            }
            scale_y = scale_x = scale_x + 0.6f;
            position_y = owner_character->position_y + 200.0;
            position_x = owner_character->position_x;
        }
        if (sequence_index == 6) {
            velocity_y += 0.25;
            position_y = velocity_y + position_y;
            if (position_y >= 1400.0f) {
                retire();
                return;
            }
        }
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectSpearTheGungnir:
        switch (sequence_index) {
        case 0:
        case 1:
            if (owner_character->current_action != RemiliaSpellSpearTheGungnir) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(0, 0);
            break;
        case 2: {
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_0 >= 2) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float const angle = spawn_params[SpawnParamHeading];
            rotation_z = angle;
            if (position_x > 1680.0 || position_x < -400.0) {
                retire();
                return;
            }
            float params[3];
            params[SpawnParamHeading] = angle;
            params[SpawnParamSpeed] = 5;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(RemiliaObjectSpearTheGungnir, 1, 3);
            if (sequence_time % 2 == 0) {
                double const y = position_y;
                if (stage_surface_height_at_x(this) <= y) {
                    double const next_y = position_y;
                    if (next_y - stage_surface_height_at_x(this) <= 300.0) {
                        float ground_params[3];
                        ground_params[SpawnParamHeading] = 0;
                        ground_params[SpawnParamSpeed] = 0;
                        ground_params[SpawnParamVariant] = 7;
                        spawn_unparented_related_object(RemiliaObjectSpearTheGungnir, position_x,
                                                        stage_surface_height_at_x(this), facing, 1,
                                                        ground_params, 3);
                    }
                }
            }
            break;
        }
        case 3:
            if (color_alpha < 5) {
                retire();
                return;
            }
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            scale_y *= 0.95f;
            scale_x += 0.01f;
            rotation_z = spawn_params[SpawnParamHeading];
            spawn_params[SpawnParamSpeed] = 0.95f * spawn_params[SpawnParamSpeed];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 4:
            if (color_alpha < 5) {
                retire();
                return;
            }
            scale_y = scale_x = growth_0 + scale_x;
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            growth_0 *= 0.9f;
            break;
        case 5:
            if (color_alpha < 5) {
                retire();
                return;
            }
            color_alpha -= 5;
            color_green -= 5;
            color_blue -= 5;
            scale_y = scale_x = growth_0 + scale_x;
            rotation_z -= spin_1;
            spin_1 *= 0.9f;
            growth_0 = 0.9f * growth_0;
            break;
        case 6:
            if (!parent_object) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            break;
        case 7:
            if (color_alpha >= 5) {
                scale_x = growth_0 + scale_x;
                scale_y *= 0.95f;
                color_alpha -= 5;
                color_green -= 5;
                color_blue -= 5;
                growth_0 *= 0.9f;
            } else {
                retire();
                return;
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        if (sequence_time != 0 || frame_timer != 0 || frame_index != 0 || sequence_index != 2)
            return;
        retire();
        return;

    case RemiliaObjectDraculaCradle:
        switch (sequence_index) {
        case 0:
            if (color_alpha < 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
            scale_y = scale_x = growth_0 + scale_x;
            rotation_z -= spin_1;
            spin_1 *= 0.9f;
            growth_0 = 0.9f * growth_0;
            break;
        case 1:
            if (color_alpha >= 10) {
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
                scale_y = scale_x = growth_0 + scale_x;
                rotation_z -= spin_1;
                spin_1 *= 0.9f;
                growth_0 = 0.9f * growth_0;
            } else {
                retire();
                return;
            }
            break;
        case 2:
            scale_y = scale_x = 1.0f - ease_0;
            ease_0 *= 0.9f;
            if (owner_character->current_action != RemiliaSpellDraculaCradle ||
                owner_character->sequence_index > 2) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(90, 125);
            break;
        }
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectBadLadyScramble:
        switch (sequence_index) {
        case 0:
            if (color_alpha < 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            color_green -= 10;
            color_blue -= 10;
            scale_y = scale_x = growth_0 + scale_x;
            rotation_z -= spin_1;
            spin_1 *= 0.9f;
            growth_0 = 0.9f * growth_0;
            break;
        case 1:
            if (color_alpha >= 10) {
                color_alpha -= 10;
                color_green -= 10;
                color_blue -= 10;
                scale_y = scale_x = growth_0 + scale_x;
                rotation_z -= spin_1;
                spin_1 *= 0.9f;
                growth_0 = 0.9f * growth_0;
            } else {
                retire();
                return;
            }
            break;
        case 2:
            scale_y = scale_x = 1.0f - ease_0;
            ease_0 *= 0.9f;
            if (owner_character->current_action != RemiliaSpellBadLadyScramble ||
                owner_character->sequence_index != 4) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(90, 25);
            break;
        }
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectMiserableFate: {
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != RemiliaSpellMiserableFate ||
                owner_character->sequence_index >= 2) {
                scale_y = scale_x = scale_x * 0.9f;
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            } else {
                position_relative_to_owner_offsets(20, 100);
            }
            break;
        case 1:
        case 2: {
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            if (sequence_time == 1 &&
                owner_character->current_action == RemiliaSpellMiserableFate &&
                owner_character->sequence_index <= 1 && spawn_params[SpawnParamOrdinal3] <= 45.0f) {
                heading_2 = spawn_params[SpawnParamHeading];
                float const wanted =
                    -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                   (attack_state.opponent->position_x - position_x) * facing);
                float const delta = wanted - spawn_params[SpawnParamHeading];
                float diff = static_cast<int>(delta) % 360;
                if (diff > 180.0f)
                    diff -= 360.0;
                if (diff < -180.0f)
                    diff = 360.0 + diff;
                float const magnitude = fabs(diff);
                if (magnitude <= 7.0)
                    heading_2 = wanted;
                else if (diff < 0.0f)
                    heading_2 -= 7.0;
                else if (diff > 0.0f)
                    heading_2 += 7.0;
                float params[4];
                params[SpawnParamHeading] = heading_2;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamOrdinal3] = spawn_params[SpawnParamOrdinal3] + 1.0;
                if (sequence_index == 1) {
                    params[SpawnParamVariant] = 2;
                    SPAWN_AT(
                        RemiliaObjectMiserableFate,
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 +
                            position_y,
                        1, 4);
                } else {
                    params[SpawnParamVariant] = 1;
                    SPAWN_AT(
                        RemiliaObjectMiserableFate,
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 +
                            position_y,
                        1, 4);
                }
                params[SpawnParamVariant] = 3;
                SPAWN_AT(RemiliaObjectMiserableFate,
                         lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 * facing +
                             position_x,
                         lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 +
                             position_y,
                         1, 4);
                next_sequence_frame();
            }
            if (sequence_time >= 30) {
                float params[4];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                params[SpawnParamOrdinal3] = 0;
                SPAWN_AT(RemiliaObjectMiserableFate,
                         lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 * facing +
                             position_x,
                         lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 +
                             position_y,
                         1, 4);
                owner_character->play_character_sound(17);
                retire();
                return;
            }
            break;
        }
        case 3:
            scale_y = scale_x = scale_x * 0.9f;
            if (sequence_time >= 4) {
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            scale_y = scale_x = scale_x * 0.9f;
            if (sequence_time >= 4) {
                attack_state.remaining_hits = 0;
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_animation())
            retire();
        return;
    }

    case RemiliaStoryObjectMiserableFate: {
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if ((owner_character->current_action != RemiliaMiserableFatePattern &&
                 owner_character->current_action != RemiliaMiserableFatePatternB) ||
                (owner_character->current_action == RemiliaMiserableFatePattern &&
                 owner_character->sequence_index >= 2) ||
                (owner_character->current_action == RemiliaMiserableFatePatternB &&
                 owner_character->sequence_index >= 3)) {
                scale_y = scale_x = scale_x * 0.9f;
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            } else {
                if (owner_character->current_action == RemiliaMiserableFatePattern)
                    position_relative_to_owner_offsets(20, 100);
                if (owner_character->current_action == RemiliaMiserableFatePatternB)
                    position_relative_to_owner_offsets(0, 200);
            }
            break;
        case 1:
        case 2: {
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            if (sequence_time == 1 &&
                ((owner_character->current_action == RemiliaMiserableFatePattern &&
                  owner_character->sequence_index <= 1) ||
                 (owner_character->current_action == RemiliaMiserableFatePatternB &&
                  owner_character->sequence_index <= 2))) {
                heading_2 = spawn_params[SpawnParamHeading];
                float const wanted =
                    -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                   (attack_state.opponent->position_x - position_x) * facing);
                float const delta = wanted - spawn_params[SpawnParamHeading];
                float diff = static_cast<int>(delta) % 360;
                if (diff > 180.0f)
                    diff -= 360.0;
                if (diff < -180.0f)
                    diff = 360.0 + diff;
                float const magnitude = fabs(diff);
                if (magnitude <= 7.0)
                    heading_2 = wanted;
                else if (diff < 0.0f)
                    heading_2 -= 7.0;
                else if (diff > 0.0f)
                    heading_2 += 7.0;
                float params[4];
                params[SpawnParamHeading] = heading_2;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamOrdinal3] = spawn_params[SpawnParamOrdinal3] + 1.0;
                if (sequence_index == 1) {
                    params[SpawnParamVariant] = 2;
                    SPAWN_AT(
                        RemiliaStoryObjectMiserableFate,
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 +
                            position_y,
                        1, 4);
                } else {
                    params[SpawnParamVariant] = 1;
                    SPAWN_AT(
                        RemiliaStoryObjectMiserableFate,
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                28.0 +
                            position_y,
                        1, 4);
                }
                params[SpawnParamVariant] = 3;
                SPAWN_AT(RemiliaStoryObjectMiserableFate,
                         lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 * facing +
                             position_x,
                         lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 +
                             position_y,
                         1, 4);
                next_sequence_frame();
            }
            if (sequence_time >= 45) {
                float params[4];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                params[SpawnParamOrdinal3] = 0;
                SPAWN_AT(RemiliaStoryObjectMiserableFate,
                         lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 * facing +
                             position_x,
                         lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 28.0 +
                             position_y,
                         1, 4);
                owner_character->play_character_sound(17);
                retire();
                return;
            }
            break;
        }
        case 3:
            scale_y = scale_x = scale_x * 0.9f;
            if (sequence_time >= 4) {
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            scale_y = scale_x = scale_x * 0.9f;
            if (sequence_time >= 4) {
                attack_state.remaining_hits = 0;
                if (color_alpha >= 30)
                    color_alpha -= 30;
                else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_animation())
            retire();
        return;
    }

    case RemiliaStoryObjectBombardNight: {
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1360.0f, -100.0) ||
            attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            scale_y = scale_x = scale_x + 0.2f;
            if (color_alpha >= 15) {
                color_alpha -= 15;
                color_green -= 15;
                color_blue -= 15;
            } else {
                retire();
                return;
            }
            break;
        case 1:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            rotation_z = spin_1 + rotation_z;
            scale_y = scale_x = scale_x + 0.02f;
            if (sequence_time >= 0) {
                if (color_alpha > 5)
                    color_alpha -= 5;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (owner_character->current_action != RemiliaBombardNightPatternA ||
                owner_character->sequence_index != 3) {
                retire();
                return;
            }
            position_x = owner_character->velocity_x * facing + owner_character->position_x;
            position_y = owner_character->velocity_y + owner_character->position_y;
            break;
        case 3:
        case 10:
            rotation_z += 5.0;
            scale_y = scale_x = scale_x + 0.05f;
            if (color_alpha <= 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            break;
        case 4: {
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result != 0 && ++count_0 >= 5) {
                count_0 = 0;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            double const y = position_y;
            if (y - stage_surface_height_at_x(this) > 10.0)
                retire();
            else {
                double const next_y = position_y;
                if (next_y - stage_surface_height_at_x(this) < -10.0)
                    retire();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += velocity_x * facing;
            position_y = velocity_y + position_y;
            float params[3];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_AT(RemiliaStoryObjectBombardNight,
                     (static_cast<unsigned>(selector_random_roll(40))) + position_x - 20.0,
                     position_y, 1, 3);
            break;
        }
        case 5:
            scale_x += 0.05f;
            scale_y *= 0.98f;
            if (sequence_time >= 0) {
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            rotation_z += 3.0;
            if (owner_character->current_action != RemiliaBombardNightPatternA ||
                owner_character->sequence_index >= 4)
                flag_0 = 1;
            if (flag_0 == 0) {
                if (color_alpha < 250)
                    color_alpha += 5;
                else
                    color_alpha = 255;
                scale_y = scale_x = scale_x + 0.05f;
                position_x = owner_character->position_x;
            } else {
                if (color_alpha > 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_blue -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 7:
            if (attack_state.collision_result == th105::CollisionGrazed && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (sequence_time % 5 == 0) {
                float params[3];
                params[SpawnParamHeading] = rotation_z;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 8;
                SPAWN_UNPARENTED(RemiliaStoryObjectBombardNight, 1, 3);
            }
            if (attack_state.collision_result != 0) {
                retire();
                return;
            }
            position_x += facing * velocity_x;
            position_y += velocity_y;
            break;
        case 8:
            if (color_alpha > 15) {
                color_alpha -= 15;
                color_green -= 15;
                color_blue -= 15;
            } else {
                retire();
                return;
            }
            break;
        case 9:
            if (owner_character->current_action != RemiliaBombardNightPatternB ||
                owner_character->sequence_index != 4) {
                retire();
                return;
            }
            position_x = owner_character->velocity_x * facing + owner_character->position_x;
            position_y = owner_character->velocity_y + owner_character->position_y;
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_time != 0 || frame_timer != 0 || frame_index != 0 || sequence_index != 6)
            return;
        retire();
        return;
    }

    case RemiliaStoryObjectVampireSwoop:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0 || sequence_time >= 120) {
                float params[3];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED(RemiliaStoryObjectVampireSwoop, 1, 3);
                retire();
                return;
            }
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
                replace_secondary_animation(991, 20, 10, 1, RenderBlendAdditive);
            }
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            spawn_params[SpawnParamSpeed] += 0.25;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 1:
            if (owner_character->attack_state.health <= 0 || sequence_time >= 60) {
                float params[3];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED(RemiliaStoryObjectVampireSwoop, 1, 3);
                retire();
                return;
            }
            if (flag_0 == 0) {
                if (color_alpha <= 245)
                    color_alpha += 10;
                else {
                    color_alpha = 255;
                    attack_state.remaining_hits = 1;
                    flag_0 = 1;
                    replace_secondary_animation(991, 20, 10, 1, RenderBlendAdditive);
                }
            }
            if (attack_state.collision_result == th105::CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            break;
        case 2:
            scale_y = scale_x = (1.0f - ease_0) * 4.0;
            ease_0 *= 0.95f;
            if (sequence_time >= 15) {
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (sequence_time >= 15) {
                scale_y = scale_x = scale_x * 0.99f;
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            scale_y = scale_x = scale_x * 0.95f;
            if (color_alpha < 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            break;
        case 5:
            if (attack_state.collision_result == th105::CollisionGrazed && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (owner_character->attack_state.health <= 0 || sequence_time >= 240 ||
                attack_state.remaining_hits <= 0) {
                float params[3];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED(RemiliaStoryObjectVampireSwoop, 1, 3);
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            if (position_x > 1380.0f || position_x < -100.0 || position_y < -200.0 ||
                position_y > 960.0) {
                retire();
                return;
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        return;

    case RemiliaStoryObjectRemiliaStalker:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (flag_0 == 0) {
                scale_x += 0.3f;
                if (scale_x >= 10.0f)
                    scale_x = 10;
                scale_y = (1.0f - ease_0) * 0.8f + 0.2f;
                ease_0 *= 0.95f;
                if (owner_character->attack_state.health <= 0)
                    flag_0 = 1;
                if (owner_character->state_0 == 2) {
                    flag_0 = 1;
                    float params[3];
                    params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                    params[SpawnParamSpeed] = 40;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED(RemiliaStoryObjectRemiliaStalker, 1, 3);
                }
                position_x = owner_character->position_x;
                position_y = owner_character->position_y + 230.0;
            }
            if (flag_0 == 1) {
                if (color_alpha < 5) {
                    retire();
                    return;
                }
                color_alpha -= 5;
                color_blue -= 5;
                color_green -= 5;
            }
            break;
        case 1:
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
                replace_secondary_animation(991, 60, 10, 1, RenderBlendAdditive);
            }
            if (owner_character->attack_state.health <= 0) {
                attack_state.remaining_hits = 0;
                if (color_alpha < 25) {
                    retire();
                    return;
                }
                color_alpha -= 25;
                color_blue -= 25;
                color_green -= 25;
            } else if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = random_float(360);
                params[SpawnParamSpeed] = random_float(11) + 4.0;
                params[SpawnParamVariant] = 2;
                SPAWN_UNPARENTED(RemiliaStoryObjectRemiliaStalker, 1, 3);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (position_x > 1380.0f || position_x < -100.0 || position_y < -200.0 ||
                position_y > 960.0) {
                retire();
                return;
            }
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            scale_y = scale_x = scale_x * 0.99f;
            if (color_alpha < 15) {
                retire();
                return;
            }
            color_alpha -= 15;
            color_green -= 15;
            color_blue -= 15;
            break;
        case 3:
            if (attack_state.collision_result == th105::CollisionGrazed && ++graze_count < 2) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (owner_character->attack_state.health <= 0 || sequence_time >= 240 ||
                attack_state.remaining_hits <= 0) {
                select_sequence(4);
                velocity_x = 0;
                velocity_y = 0;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            if (position_x > 1380.0f || position_x < -100.0 || position_y < -200.0 ||
                position_y > 960.0) {
                retire();
                return;
            }
            break;
        case 4:
            scale_y = scale_x = scale_x * 0.95f;
            if (color_alpha < 10) {
                retire();
                return;
            }
            color_alpha -= 10;
            break;
        case 5:
            if (flag_0 == 0) {
                double const horizontal =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                    spawn_params[SpawnParamRadius1];
                position_x = horizontal * facing + owner_character->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    (owner_character->position_y + 230.0);
                spawn_params[SpawnParamRadius1] *= 0.9f;
                scale_y = scale_x = scale_x * 0.99f;
                if (owner_character->current_action != RemiliaRemiliaStalkerFollowUp)
                    flag_0 = 1;
                if (sequence_time >= 20) {
                    if (color_alpha < 5) {
                        retire();
                        return;
                    }
                    color_alpha -= 5;
                    color_green -= 5;
                    color_blue -= 5;
                }
            }
            if (flag_0 == 1) {
                scale_y = scale_x = scale_x * 0.99f;
                if (color_alpha < 5) {
                    retire();
                    return;
                }
                color_alpha -= 5;
                color_green -= 5;
                color_blue -= 5;
            }
            break;
        case 6:
            scale_y = scale_x = (1.0f - ease_0) * 4.0;
            ease_0 *= 0.95f;
            if (sequence_time >= 15) {
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 7:
            scale_y = scale_x = 1.0f - ease_0;
            ease_0 *= 0.95f;
            if (owner_character->state_0 != 1 ||
                owner_character->current_action != RemiliaRemiliaStalkerFollowUp)
                flag_0 = 1;
            if (flag_0 == 0) {
                if (color_alpha <= 235)
                    color_alpha += 20;
                else
                    color_alpha = 255;
                position_x = owner_character->position_x;
                position_y = owner_character->position_y + 230.0;
            } else {
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else {
                    retire();
                    return;
                }
            }
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            retire();
        return;

    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        if (advance_animation())
            retire();
        return;

    case RemiliaObjectRedNightlessCastleCastEffect:
        position_x = owner_character->position_x - facing * 82;
        position_y = owner_character->position_y + 132.0;
        if (owner_character->current_action != RemiliaSpellRedNightlessCastle ||
            owner_character->sequence_index != 1) {
            retire();
            return;
        }
        if (advance_animation())
            retire();
        return;

    case FighterObjectGuardBarrier:
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterCrouchingGuardFirst - 1 &&
                owner_character->current_action < FighterAirGuard)
                position_relative_to_owner_offsets(55, 55);
            if (owner_character->current_action > FighterHitReactionLast &&
                owner_character->current_action < FighterCrouchingGuardFirst)
                position_relative_to_owner_offsets(35, 95);
            if (owner_character->current_action == FighterAirGuard)
                position_relative_to_owner_offsets(85, 90);
        }
        if (advance_animation()) {
            retire();
            owner_character->guard_barrier_spawned = 0;
        }
        return;

    default:
        advance_animation();
        return;
    }
}
