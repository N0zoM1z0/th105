#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/StrictFpMathPrimitives.hpp"
#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/komachi/KomachiActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

#define RANDOM_OFFSET(n, k) (static_cast<unsigned>(selector_random_roll(n) - k))
#define FADE_OR_DEACTIVATE(step)     \
    {                                \
        if (color_alpha >= step)     \
            color_alpha -= step;     \
        else                         \
            DEACTIVATE_AND_RETURN(); \
    }
#define FADE_ABOVE_OR_DEACTIVATE(step) \
    {                                  \
        if (color_alpha > (step))      \
            color_alpha -= step;       \
        else                           \
            DEACTIVATE_AND_RETURN();   \
    }
#define BURST(a, r, base, kind)                                       \
    {                                                                 \
        for (float n = 0; n < 8.0f; n += 1.0) {                       \
            float params[3];                                          \
            params[SpawnParamHeading] = n * 45.0 + RANDOM_FLOAT(40);  \
            params[SpawnParamSpeed] = RANDOM_FLOAT(r) * 0.01f + base; \
            params[SpawnParamVariant] = kind;                         \
            SPAWN_UNPARENTED_WITH(a, 1, params);                      \
        }                                                             \
    }
#define BURST_AND_VEL(a, r, base, kind)                               \
    {                                                                 \
        float params[3];                                              \
        for (float n = 0; n < 8.0f; n += 1.0) {                       \
            params[SpawnParamHeading] = n * 45.0 + RANDOM_FLOAT(40);  \
            params[SpawnParamSpeed] = RANDOM_FLOAT(r) * 0.01f + base; \
            params[SpawnParamVariant] = kind;                         \
            SPAWN_UNPARENTED_WITH(a, 1, params);                      \
        }                                                             \
        params[SpawnParamVelocityX0] = velocity_x;                    \
        params[SpawnParamVelocityY1] = velocity_y;                    \
        params[SpawnParamVariant] = Komachi::ORB_DRIFT;               \
        SPAWN_UNPARENTED_WITH(Komachi::BURSTABLE_ORB, 1, params);     \
    }
#define TRAIL(a, kind)                                                                      \
    {                                                                                       \
        float params[3];                                                                    \
        params[SpawnParamHeading] = RANDOM_FLOAT(360);                                      \
        params[SpawnParamSpeed] = RANDOM_FLOAT(20) * 0.1f;                                  \
        params[SpawnParamVariant] = kind;                                                   \
        spawn_unparented_related_object(a, RANDOM_OFFSET(100, 50) + position_x, position_y, \
                                        facing, 1, params, 3);                              \
    }
#define TRAIL_Y(a, kind)                                                                         \
    {                                                                                            \
        float params[3];                                                                         \
        params[SpawnParamHeading] = RANDOM_FLOAT(360);                                           \
        params[SpawnParamSpeed] = RANDOM_FLOAT(20) * 0.1f;                                       \
        params[SpawnParamVariant] = kind;                                                        \
        spawn_unparented_related_object(a, RANDOM_OFFSET(100, 50) + position_x,                  \
                                        position_y + 25.0 - RANDOM_FLOAT(50), facing, 1, params, \
                                        3);                                                      \
    }
#define CURVED_FADE_VALUES()                                                                \
    {                                                                                       \
        if (sequence_time >= delay_0)                                                       \
            FADE_OR_DEACTIVATE(10);                                                         \
        SET_SCALE(scale_x * 0.995f);                                                        \
        rate_0 += 0.25;                                                                     \
        spawn_params[SpawnParamHeading] -= 0.2f;                                            \
        if (spawn_params[SpawnParamHeading] < 0.2f)                                         \
            spawn_params[SpawnParamHeading] = 0.2f;                                         \
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]); \
        velocity_y = rate_0 + velocity_y;                                                   \
    }
#define CURVED_FADE()         \
    {                         \
        CURVED_FADE_VALUES(); \
        STEP_POSITION();      \
    }
#define ORBIT_WAVE_FACING()                                                                 \
    {                                                                                       \
        SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 3) * 0.2f + 1.0);   \
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]); \
        double facing_value = facing;                                                       \
        anchor_x_0 += facing_value * velocity_x;                                            \
        anchor_y_1 = velocity_y + anchor_y_1;                                               \
        double radius_wave = lookup_orientation_sine_quantized_abs(sequence_time * 4);      \
        float radius_scale = sequence_time * 0.75;                                          \
        radius_2 = radius_wave * radius_scale;                                              \
        position_x = lookup_orientation_cosine_quantized_abs(                               \
                         facing * (-spawn_params[SpawnParamHeading] - 90.0)) *              \
                         radius_2 * facing +                                                \
                     anchor_x_0;                                                            \
        position_y = lookup_orientation_sine_quantized_abs(                                 \
                         facing * (-spawn_params[SpawnParamHeading] - 90.0)) *              \
                         radius_2 +                                                         \
                     anchor_y_1;                                                            \
    }
#define ORBIT_WAVE_UNCAPTURED()                                                             \
    {                                                                                       \
        SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 3) * 0.2f + 1.0);   \
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]); \
        double facing_value = facing;                                                       \
        anchor_x_0 += facing_value * velocity_x;                                            \
        anchor_y_1 = velocity_y + anchor_y_1;                                               \
        double radius_wave = lookup_orientation_sine_quantized_abs(sequence_time * 4);      \
        float radius_scale = sequence_time * 0.75;                                          \
        radius_2 = radius_wave * radius_scale;                                              \
        position_x = lookup_orientation_cosine_quantized_abs(                               \
                         facing * (-spawn_params[SpawnParamHeading] - 90.0)) *              \
                         radius_2 +                                                         \
                     anchor_x_0;                                                            \
        position_y = lookup_orientation_sine_quantized_abs(                                 \
                         facing * (-spawn_params[SpawnParamHeading] - 90.0)) *              \
                         radius_2 +                                                         \
                     anchor_y_1;                                                            \
    }
#define EXPANDING_TAIL()                 \
    {                                    \
        SET_SCALE(growth_0 + scale_x);   \
        growth_0 *= 0.85f;               \
        if (sequence_time >= 0)          \
            FADE_ABOVE_OR_DEACTIVATE(5); \
    }
#define RESET_MOTION_RETURN() \
    {                         \
        velocity_x = 0;       \
        velocity_y = 0;       \
        scale_x = 1;          \
        scale_y = 1;          \
        return;               \
    }

} // namespace th105

void KomachiObject::update_action()
{
    switch (current_action) {
    case KomachiObjectShotB:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index <= 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4))
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
            const double next_rotation = rotation_z + 2.0;
            rotation_z = next_rotation;
            if (frame_index == 0) {
                const double next_speed = spawn_params[SpawnParamSpeed] + 0.05f;
                spawn_params[SpawnParamSpeed] = next_speed;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (attack_state.collision_result != 0) {
                    owner_character->play_character_sound(3);
                    velocity_x *= -0.5;
                    float speed = RANDOM_FLOAT(25) * 0.1f;
                    sequence_time = 0;
                    velocity_y = speed + 5.0;
                    next_sequence_frame();
                    return;
                }
            }
            if (frame_index == 1) {
                velocity_y -= 0.3f;
                if (sequence_time >= 30)
                    FADE_OR_DEACTIVATE(5);
            }
            STEP_POSITION();
            break;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(1))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(2))
            DEACTIVATE_AND_RETURN();
        return;

    case KomachiObjectShotC: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5) || spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            ORBIT_WAVE_UNCAPTURED();
            count_projectile_graze(0);
            if (attack_state.collision_result != 0) {
                BURST_AND_VEL(KomachiObjectShotC, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            break;
        case 1:
            CURVED_FADE();
            break;
        case 2: {
            float params[3];
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5))
                DEACTIVATE_AND_RETURN();
            rotation_z -= 40.0;
            count_projectile_graze(0);
            count_recoverable_clash(3);
            if (frame_index == 0) {
                spawn_params[SpawnParamSpeed] -= 0.1f;
                if (spawn_params[SpawnParamSpeed] < 10.0f)
                    spawn_params[SpawnParamSpeed] = 10.0f;
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    return;
                }
                if (sequence_time % 6 == 1) {
                    params[SpawnParamHeading] = rotation_z;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 3;
                    SPAWN_UNPARENTED_WITH(KomachiObjectShotC, 1, params);
                }
            }
            if (frame_index == 1) {
                spawn_params[SpawnParamSpeed] -= 0.75;
                if (spawn_params[SpawnParamSpeed] < 0.5f)
                    spawn_params[SpawnParamSpeed] = 0.5f;
                SET_SCALE(scale_x + 0.1f);
                FADE_ABOVE_OR_DEACTIVATE(15);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        }
        case 3:
            rotation_z -= 10.0;
            FADE_ABOVE_OR_DEACTIVATE(15);
            break;
        case 4:
            SET_SCALE(scale_x + 0.5);
            FADE_ABOVE_OR_DEACTIVATE(8);
            break;
        }
        if (OUTSIDE_BOUNDS(1680.0, -400.0, 1360.0f, -400.0))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(1))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(2))
            DEACTIVATE_AND_RETURN();
        return;
    }
    case KomachiObjectMayowazuIkitaHitodama: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5))
                DEACTIVATE_AND_RETURN();
            if (sequence_time % 3 == 0)
                TRAIL(KomachiObjectMayowazuIkitaHitodama, 2);
            count_projectile_graze(0);
            if (attack_state.collision_result != 0) {
                BURST(KomachiObjectMayowazuIkitaHitodama, 150, 15.0, 3);
                DEACTIVATE_AND_RETURN();
            }
            if ((fabsf(position_x - attack_state.opponent->position_x) < 60.0 &&
                 attack_state.opponent->position_y > position_y) ||
                position_y != stage_surface_height_at_x(this)) {
                float params[3];
                if (owner_character->skill_levels[KomachiLevelMayowazuIkitaHitodama] <= 2) {
                    params[SpawnParamHeading] = -90;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMayowazuIkitaHitodama, 1, params);
                }
                if (owner_character->skill_levels[KomachiLevelMayowazuIkitaHitodama] == 3) {
                    params[SpawnParamHeading] = -70;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 4;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMayowazuIkitaHitodama, 1, params);
                    params[SpawnParamHeading] = -110;
                    params[SpawnParamVariant] = 4;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMayowazuIkitaHitodama, 1, params);
                }
                if (owner_character->skill_levels[KomachiLevelMayowazuIkitaHitodama] == 4) {
                    params[SpawnParamHeading] = -70;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 4;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMayowazuIkitaHitodama, 1, params);
                    params[SpawnParamHeading] = -110;
                    params[SpawnParamVariant] = 4;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMayowazuIkitaHitodama, 1, params);
                    params[SpawnParamHeading] = -50;
                    params[SpawnParamVariant] = 4;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMayowazuIkitaHitodama, 1, params);
                    params[SpawnParamHeading] = -130;
                    params[SpawnParamVariant] = 4;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMayowazuIkitaHitodama, 1, params);
                }
                DEACTIVATE_AND_RETURN();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        }
        case 1:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5) || spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            count_projectile_graze(0);
            if (sequence_time % 3 == 0)
                TRAIL_Y(KomachiObjectMayowazuIkitaHitodama, 2);
            if (attack_state.collision_result != 0) {
                BURST(KomachiObjectMayowazuIkitaHitodama, 150, 15.0, 3);
                DEACTIVATE_AND_RETURN();
            }
            spawn_params[SpawnParamSpeed] =
                lookup_orientation_sine_quantized_abs(sequence_time * 6) * 3.0 + 5.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 2:
            spawn_params[SpawnParamSpeed] *= 0.995f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            FADE_OR_DEACTIVATE(10);
            break;
        case 3:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= delay_0) {
                SET_SCALE(scale_x * 0.98f);
                FADE_OR_DEACTIVATE(5);
            }
            break;
        case 4:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 5))
                DEACTIVATE_AND_RETURN();
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            count_projectile_graze(0);
            if (sequence_time % 3 == 0)
                TRAIL_Y(KomachiObjectMayowazuIkitaHitodama, 2);
            if (attack_state.collision_result != 0) {
                BURST(KomachiObjectMayowazuIkitaHitodama, 150, 15.0, 3);
                DEACTIVATE_AND_RETURN();
            }
            spawn_params[SpawnParamSpeed] =
                lookup_orientation_sine_quantized_abs(sequence_time * 6) * 3.0 + 5.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            factor_0 *= 0.98f;
            velocity_x *= factor_0;
            break;
        case 5:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 2))
                DEACTIVATE_AND_RETURN();
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            count_projectile_graze(0);
            if (sequence_time % 3 == 0)
                TRAIL_Y(KomachiObjectMayowazuIkitaHitodama, 2);
            if (attack_state.collision_result != 0) {
                BURST(KomachiObjectMayowazuIkitaHitodama, 150, 15.0, 3);
                DEACTIVATE_AND_RETURN();
            }
            spawn_params[SpawnParamSpeed] =
                lookup_orientation_sine_quantized_abs(sequence_time * 6) * 3.0 + 5.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            factor_0 *= 0.98f;
            velocity_x *= factor_0;
            break;
        }
        if (OUTSIDE_BOUNDS(1680.0, -400.0, 1360.0f, -400.0))
            DEACTIVATE_AND_RETURN();
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiObjectReaperScythe:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            count_projectile_graze(0);
            break;
        case 1:
            count_projectile_graze(0);
            break;
        case 2:
            count_projectile_graze(0);
            break;
        case 3:
            count_projectile_graze(0);
            break;
        case 4:
            count_projectile_graze(0);
            break;
        }
        if (advance_animation())
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(1))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(2))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(3))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(4))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(5))
            DEACTIVATE_AND_RETURN();
        return;

    case KomachiObjectPassingHitodama:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5))
                DEACTIVATE_AND_RETURN();
            if (sequence_time % 3 == 0)
                TRAIL(KomachiObjectMayowazuIkitaHitodama, 2);
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 ||
                position_y != stage_surface_height_at_x(this)) {
                BURST(KomachiObjectPassingHitodama, 150, 15.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 1:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= delay_0) {
                SET_SCALE(scale_x * 0.98f);
                FADE_OR_DEACTIVATE(5);
            }
            break;
        case 2:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5))
                DEACTIVATE_AND_RETURN();
            if (sequence_time % 2 == 0)
                TRAIL(KomachiObjectPassingHitodama, 3);
            count_projectile_graze(0);
            count_recoverable_clash(3);
            if (attack_state.collision_result != 0 ||
                position_y != stage_surface_height_at_x(this)) {
                BURST(KomachiObjectPassingHitodama, 150, 15.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 3:
            if (color_alpha >= 6) {
                velocity_y += accel_0;
                color_alpha -= 6;
            } else {
                DEACTIVATE_AND_RETURN();
            }
            break;
        }
        if (OUTSIDE_BOUNDS(1680.0, -400.0, 1360.0f, -400.0))
            DEACTIVATE_AND_RETURN();
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();

    case KomachiObjectJibakurei:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5)) {
                BURST(KomachiObjectJibakurei, 50, 5.0, 2);
                DEACTIVATE_AND_RETURN();
            }
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            velocity_y -= 0.5;
            if (velocity_y < -6.0f)
                velocity_y = -6.0f;
            count_projectile_graze(10);
            count_recoverable_clash(4);
            if (attack_state.collision_result != 0 || sequence_time >= 120) {
                BURST_AND_VEL(KomachiObjectJibakurei, 50, 5.0, 2);
                DEACTIVATE_AND_RETURN();
            }
            break;
        case 1:
            FADE_ABOVE_OR_DEACTIVATE(15);
            break;
        case 2:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1360.0f, -100.0))
            DEACTIVATE_AND_RETURN();
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();

    case KomachiObjectDakkonNoGiA:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            SET_SCALE(scale_x + 0.015f);
            rotation_z -= 34.0;
            FADE_OR_DEACTIVATE(10);
            spawn_params[SpawnParamSpeed] *= 0.85f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            rotation_z += spin_1;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 0)
                FADE_ABOVE_OR_DEACTIVATE(5);
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();

    case KomachiObjectDakkonNoGiB: {
        switch (sequence_index) {
        case 0:
            rotation_z += 2.0;
            if (state_0 == 0) {
                if (color_alpha <= 235) {
                    color_alpha += 20;
                } else {
                    color_alpha = 255;
                    state_0 = 1;
                }
            }
            if (state_0 <= 1) {
                SET_SCALE(scale_x + 0.005f);
                if ((owner_character->current_action <= FighterSkillSlot2Last ||
                     (owner_character->current_action >= KomachiSkillMugenNoMichi &&
                      owner_character->current_action != KomachiSoulGamePatternA + 1)) ||
                    owner_character->flag_4 == 1) {
                    state_0 = 2;
                    return;
                }
                if (spawn_params[SpawnParamSpeed] == 0.0) {
                    position_x = owner_character->position_x;
                    position_y = owner_character->position_y + 100.0;
                }
                if (spawn_params[SpawnParamSpeed] == 1.0) {
                    position_x = attack_state.opponent->position_x;
                    position_y = attack_state.opponent->position_y + 100.0;
                }
            }
            if (state_0 == 2) {
                SET_SCALE(scale_x + 0.05f);
                FADE_OR_DEACTIVATE(10);
            }
            break;
        case 1:
            if (frame_index == 0) {
                SET_SCALE(scale_x + 0.2f);
            } else {
                scale_x += 0.02f;
                scale_y *= 0.95f;
                FADE_OR_DEACTIVATE(10);
            }
            break;
        case 2:
            SET_SCALE(scale_x + 0.3f);
            FADE_ABOVE_OR_DEACTIVATE(10);
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            SET_SCALE(scale_x * 0.99f);
            FADE_ABOVE_OR_DEACTIVATE(10);
            STEP_POSITION();
            break;
        case 4: {
            if (sequence_time % 10 == 0) {
                float params[3];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 5;
                spawn_unparented_related_object(
                    KomachiObjectDakkonNoGiB, (RANDOM_FLOAT(50) - 25.0) + position_x,
                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1, params, 3);
            }
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 1)) {
                BURST(KomachiObjectJibakurei, 50, 5.0, 2);
                DEACTIVATE_AND_RETURN();
            }
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            velocity_y += 0.05f;
            if (attack_state.collision_result != 0 || sequence_time >= 30) {
                BURST(KomachiObjectJibakurei, 50, 5.0, 2);
                DEACTIVATE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        }
        case 5:
            FADE_OR_DEACTIVATE(13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y -= 0.1f;
            STEP_POSITION();
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiObjectMugenNoMichi: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            float params[3];
            SET_SCALE(scale_x * 0.9f);
            if (sequence_time >= 15) {
                if (sequence_time == 15) {
                    params[SpawnParamScale0] = spawn_params[SpawnParamScale0];
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMugenNoMichi, 1, params);
                }
                FADE_OR_DEACTIVATE(10);
            }
            break;
        }
        case 1: {
            float params[3];
            count_projectile_graze(0);
            if (sequence_time >= 4)
                attack_state.remaining_hits = 0;
            if (ease_0 != 0.0) {
                scale_x = (1.0 - ease_0) * spawn_params[SpawnParamScale0];
                ease_0 *= 0.75;
                if (ease_0 <= 0.01f) {
                    ease_0 = 0;
                    params[SpawnParamScale0] = spawn_params[SpawnParamScale0];
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 2;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMugenNoMichi, 1, params);
                    params[SpawnParamVariant] = 3;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMugenNoMichi, 1, params);
                }
            } else {
                FADE_OR_DEACTIVATE(10);
            }
            break;
        }
        case 2:
            height_0 += 2.0;
            height_0 += (spawn_params[SpawnParamScale0] - scale_x) * 10.0;
            set_sprite_uv_size(0, height_0);
            if (flag_0 == 0 &&
                (sequence_time >=
                     (owner_character->skill_levels[KomachiLevelMugenNoMichi] + 6) * 30 ||
                 (owner_character->sequence_index == 0 && owner_character->frame_index == 0 &&
                  (owner_character->current_action == KomachiSkillMugenNoMichi ||
                   owner_character->current_action == KomachiSkillMugenNoMichi + SkillStrong))))
                flag_0 = 1;
            if (flag_0 == 1) {
                FADE_OR_DEACTIVATE(5);
                scale_x *= 0.98f;
            } else if (fabsf(position_x - attack_state.opponent->position_x) <= scale_x * 50.0) {
                attack_state.opponent->horizontal_movement_scale = 0.2f;
            }
            break;
        case 3:
            height_0 += 8.0;
            height_0 += (spawn_params[SpawnParamScale0] - scale_x) * 30.0;
            set_sprite_uv_size(0, height_0);
            if (flag_0 == 0 &&
                (sequence_time >=
                     (owner_character->skill_levels[KomachiLevelMugenNoMichi] + 6) * 30 ||
                 (owner_character->sequence_index == 0 && owner_character->frame_index == 0 &&
                  (owner_character->current_action == KomachiSkillMugenNoMichi ||
                   owner_character->current_action == KomachiSkillMugenNoMichi + SkillStrong))))
                flag_0 = 1;
            if (flag_0 == 1) {
                FADE_OR_DEACTIVATE(5);
                scale_x *= 0.98f;
            }
            break;
        case 4:
            EXPANDING_TAIL();
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiObjectTrialWelcome:
        if (sequence_index == 0) {
            if (lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) > 0.0)
                draw_layer = -1;
            else
                draw_layer = 1;
            spawn_params[SpawnParamHeading] += roll_0;
            spawn_params[SpawnParamRadius1] *= 0.95f;
            offset_1 += speed_2;
            speed_2 += 0.1f;
            position_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                             (spawn_params[SpawnParamRadius1] + 50.0) * facing +
                         owner_character->position_x;
            position_y =
                (spawn_params[SpawnParamRadius1] + 50.0) *
                    lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) * 0.25 +
                owner_character->position_y + offset_1;
            if (flag_0 == 0) {
                if (color_alpha <= 245) {
                    color_alpha += 10;
                } else {
                    color_alpha = 255;
                    flag_0 = 1;
                }
            } else {
                FADE_OR_DEACTIVATE(7);
            }
        }
        DEACTIVATE_AFTER_LAST_FRAME();

    case KomachiObjectLazyFuyuureiB:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5)) {
                BURST(KomachiObjectLazyFuyuureiB, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            ORBIT_WAVE_FACING();
            if (attack_state.collision_result == CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result != 0) {
                BURST_AND_VEL(KomachiObjectLazyFuyuureiB, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1860.0, -600.0f))
            DEACTIVATE_AND_RETURN();
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();

    case Komachi::BURSTABLE_ORB: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case Komachi::ORB_DRIFT: {
            float params[3];
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 0))
                DEACTIVATE_AND_RETURN();
            if (sequence_time >= 90) {
                FADE_OR_DEACTIVATE(10);
            } else {
                if (owner_character->orb_burst_ticks != 0) {
                    select_sequence(Komachi::ORB_BURST);
                    params[SpawnParamHeading] = 0;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = Komachi::ORB_BURST_FLASH;
                    SPAWN_UNPARENTED_WITH(Komachi::BURSTABLE_ORB, 1, params);
                    RESET_MOTION_RETURN();
                }
            }
            SET_SCALE(scale_x * 0.995f);
            velocity_y += 0.025f;
            spawn_params[SpawnParamVelocityX0] *= 0.95f;
            spawn_params[SpawnParamVelocityY1] *= 0.95f;
            position_x += facing * spawn_params[SpawnParamVelocityX0];
            position_y += spawn_params[SpawnParamVelocityY1] + velocity_y;
            break;
        }
        case Komachi::ORB_BURST:
            if (sequence_time < 15) {
                count_projectile_graze(0);
            } else {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.95f);
                FADE_OR_DEACTIVATE(10);
            }
            break;
        case Komachi::ORB_BURST_FLASH:
            SET_SCALE(scale_x + 0.15f);
            FADE_OR_DEACTIVATE(20);
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiObjectLonelyJibakureiB:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 3) * 0.2f + 1.0);
            if ((position_x - attack_state.opponent->position_x) * facing < 0.0) {
                velocity_x += 0.2f;
                if (velocity_x > 6.0f)
                    velocity_x = 6.0f;
            }
            if ((position_x - attack_state.opponent->position_x) * facing > 0.0) {
                velocity_x -= 0.2f;
                if (velocity_x < -6.0f)
                    velocity_x = -6.0f;
            }
            if (position_y - attack_state.opponent->position_y - 100.0 > 0.0) {
                velocity_y -= 0.2f;
                if (velocity_y < -6.0f)
                    velocity_y = -6.0f;
            }
            if (position_y - attack_state.opponent->position_y - 100.0 < 0.0) {
                velocity_y += 0.2f;
                if (velocity_y > 6.0f)
                    velocity_y = 6.0f;
            }
            if (sequence_time >=
                    (owner_character->skill_levels[KomachiLevelLonelyJibakurei] + 3) * 60 ||
                ((owner_character->current_action == KomachiSkillLonelyJibakurei ||
                  owner_character->current_action == KomachiSkillLonelyJibakurei + SkillStrong) &&
                 owner_character->sequence_index == 0 && owner_character->frame_index == 0)) {
                BURST_AND_VEL(KomachiObjectLonelyJibakureiB, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            if (attack_state.opponent->attack_state.health <= 0 ||
                owner_character->attack_state.health <= 0) {
                BURST(KomachiObjectLonelyJibakureiB, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE_BOUNDS(1680.0, -400.0, 1360.0f, -400.0))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(1))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(2))
            DEACTIVATE_AND_RETURN();
        return;

    case KomachiObjectRiverFlow:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 1:
            SET_SCALE(scale_x + growth_0);
            velocity_y -= 0.3f;
            growth_0 -= 0.3f;
            if (growth_0 < 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 30)
                FADE_OR_DEACTIVATE(15);
            STEP_POSITION();
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();

    case KomachiObjectWanderingFuyuurei:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            ORBIT_WAVE_UNCAPTURED();
            count_projectile_graze(0);
            count_recoverable_clash(2);
            if (attack_state.collision_result != 0) {
                BURST_AND_VEL(KomachiObjectWanderingFuyuurei, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE_BOUNDS(1680.0, -400.0, 1360.0f, -400.0))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(1))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(2))
            DEACTIVATE_AND_RETURN();
        return;

    case KomachiObjectYaegiriFerry: {
        switch (sequence_index) {
        case 0: {
            float params[3];
            velocity_x += 0.1f;
            velocity_y = lookup_orientation_sine_quantized_abs(sequence_time * 3) *
                         spawn_params[SpawnParamAmplitude1];
            count_projectile_graze(0);
            if (sequence_time % 3 == 0) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 1;
                spawn_unparented_related_object(
                    KomachiObjectYaegiriFerry, (RANDOM_FLOAT(50) - 25.0) + position_x,
                    (RANDOM_FLOAT(50) - 25.0) + position_y, facing, -1, params, 3);
            }
            break;
        }
        case 1:
            FADE_OR_DEACTIVATE(13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y -= 0.1f;
            break;
        case 3:
            SET_SCALE(scale_x + growth_0);
            velocity_y -= 0.3f;
            growth_0 -= 0.3f;
            if (growth_0 < 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 30)
                FADE_OR_DEACTIVATE(15);
            break;
        }
        if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1860.0, -600.0f))
            DEACTIVATE_AND_RETURN();
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiObjectFushakuShinmyou:
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != KomachiSpellFushakuShinmyou)
                DEACTIVATE_AND_RETURN();
            if (state_0 == 0) {
                spawn_params[SpawnParamHeading] += 2.0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    owner_character->position_x;
                position_y =
                    (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         spawn_params[SpawnParamRadius1] +
                     owner_character->position_y) *
                        0.2f +
                    100.0 + offset_0;
                if (lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                {
                    float *params = spawn_params;
                    params[SpawnParamRadius1] += speed_1;
                }
                speed_1 *= 0.95f;
                offset_0 = velocity_y + offset_0;
                if (position_y >= 150.0f) {
                    velocity_y -= 0.5;
                    if (velocity_y < 0.0) {
                        velocity_x = 0;
                        state_0 = 1;
                    }
                }
            }
            if (state_0 == 1) {
                spawn_params[SpawnParamHeading] += 2.0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    owner_character->position_x;
                position_y =
                    (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         spawn_params[SpawnParamRadius1] +
                     owner_character->position_y) *
                        0.2f +
                    100.0 + offset_0;
                if (lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                ++count_1;
                if (count_1 >= 45) {
                    state_0 = 2;
                    count_1 = 0;
                }
            }
            if (state_0 == 2) {
                spawn_params[SpawnParamRadius1] -= 10.0;
                if (spawn_params[SpawnParamRadius1] < 0.0)
                    spawn_params[SpawnParamRadius1] = 0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    owner_character->position_x;
                position_y =
                    (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         spawn_params[SpawnParamRadius1] +
                     owner_character->position_y) *
                        0.2f +
                    100.0 + offset_0;
                draw_layer = 1;
                if (spawn_params[SpawnParamRadius1] == 0.0)
                    state_0 = 3;
            }
            if (state_0 == 3) {
                float dy = attack_state.opponent->position_y + 100.0 - position_y;
                float dx = attack_state.opponent->position_x - position_x;
                spawn_params[SpawnParamHeading] = -atan2_degrees(dy, dx * facing);
                set_velocity_polar(spawn_params[SpawnParamHeading], 20);
                if (square_float_value(dx) + square_float_value(dy) <= 100.0) {
                    position_x = attack_state.opponent->position_x;
                    position_y = attack_state.opponent->position_y + 100.0;
                    if (owner_character->state_0 == 0)
                        owner_character->state_0 = 1;
                    DEACTIVATE_AND_RETURN();
                }
                STEP_POSITION();
            }
            break;
        case 1:
            if (owner_character->current_action != KomachiSpellFushakuShinmyou)
                DEACTIVATE_AND_RETURN();
            if (state_0 == 0) {
                spawn_params[SpawnParamHeading] -= 2.0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    attack_state.opponent->position_x;
                position_y =
                    (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         spawn_params[SpawnParamRadius1] +
                     owner_character->position_y) *
                        0.2f +
                    100.0 + offset_0;
                if (lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                {
                    float *params = spawn_params;
                    params[SpawnParamRadius1] += speed_1;
                }
                speed_1 *= 0.95f;
                offset_0 = velocity_y + offset_0;
                if (position_y >= 150.0f) {
                    velocity_y -= 0.5;
                    if (velocity_y < 0.0) {
                        velocity_x = 0;
                        state_0 = 1;
                    }
                }
            }
            if (state_0 == 1) {
                spawn_params[SpawnParamHeading] -= 2.0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    attack_state.opponent->position_x;
                position_y =
                    (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         spawn_params[SpawnParamRadius1] +
                     owner_character->position_y) *
                        0.2f +
                    100.0 + offset_0;
                if (lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                ++count_1;
                if (count_1 >= 45) {
                    state_0 = 2;
                    count_1 = 0;
                }
            }
            if (state_0 == 2) {
                spawn_params[SpawnParamRadius1] -= 10.0;
                if (spawn_params[SpawnParamRadius1] < 0.0)
                    spawn_params[SpawnParamRadius1] = 0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    attack_state.opponent->position_x;
                position_y =
                    (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                         spawn_params[SpawnParamRadius1] +
                     owner_character->position_y) *
                        0.2f +
                    100.0 + offset_0;
                if (lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                if (spawn_params[SpawnParamRadius1] == 0.0)
                    state_0 = 3;
            }
            if (state_0 == 3) {
                float dy = owner_character->position_y + 100.0 - position_y;
                float dx = owner_character->position_x - position_x;
                spawn_params[SpawnParamHeading] = -atan2_degrees(dy, dx * facing);
                set_velocity_polar(spawn_params[SpawnParamHeading], 20);
                if (square_float_value(dx) + square_float_value(dy) <= 100.0) {
                    position_x = owner_character->position_x;
                    position_y = owner_character->position_y + 100.0;
                    retire();
                    return;
                }
                STEP_POSITION();
            }
            break;
        case 2:
        case 3:
            FADE_OR_DEACTIVATE(13);
            SET_SCALE(scale_x * 0.94f);
            velocity_y -= 0.1f;
            STEP_POSITION();
            break;
        case 4:
            SET_SCALE(scale_x * 0.98f);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (sequence_time >= 30)
                FADE_OR_DEACTIVATE(15);
            STEP_POSITION();
            break;
        case 5:
            SET_SCALE(scale_x + 0.2f);
            FADE_OR_DEACTIVATE(15);
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();

    case KomachiObjectGrudgeJibakurei:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (spawn_burst_if_ordered())
                DEACTIVATE_AND_RETURN();
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 3) * 0.2f + 1.0);
            if ((position_x - attack_state.opponent->position_x) * facing < 0.0) {
                velocity_x += 0.2f;
                if (velocity_x > 6.0f)
                    velocity_x = 6.0f;
            }
            if ((position_x - attack_state.opponent->position_x) * facing > 0.0) {
                velocity_x -= 0.2f;
                if (velocity_x < -6.0f)
                    velocity_x = -6.0f;
            }
            if (position_y - attack_state.opponent->position_y - 100.0 > 0.0) {
                velocity_y -= 0.2f;
                if (velocity_y < -6.0f)
                    velocity_y = -6.0f;
            }
            if (position_y - attack_state.opponent->position_y - 100.0 < 0.0) {
                velocity_y += 0.2f;
                if (velocity_y > 6.0f)
                    velocity_y = 6.0f;
            }
            if (sequence_time >= 900) {
                BURST_AND_VEL(KomachiObjectGrudgeJibakurei, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            if (attack_state.opponent->attack_state.health <= 0 ||
                owner_character->attack_state.health <= 0) {
                BURST(KomachiObjectGrudgeJibakurei, 50, 5.0, 1);
                DEACTIVATE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE_BOUNDS(1680.0, -400.0, 1360.0f, -400.0))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(1))
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(2))
            DEACTIVATE_AND_RETURN();
        return;

    case KomachiObjectSenbetsuScythe: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.01f + 5.0;
                params[SpawnParamVariant] = 1;
                spawn_unparented_related_object(
                    KomachiObjectSenbetsuScythe, (30.0 + position_x) - RANDOM_FLOAT(60),
                    (position_y + 30.0) - RANDOM_FLOAT(60), facing, 1, params, 3);
            }
            if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED_WITH(KomachiObjectSenbetsuScythe, 1, params);
            }
            if (!has_crossed_stage_surface_while_descending()) {
                position_y += velocity_y;
                break;
            }
            owner_character->shake_camera(5);
            owner_character->play_character_sound(54);
            {
                float params[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    params[SpawnParamHeading] = -RANDOM_FLOAT(160) - 10.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(200) * 0.01f + 20.0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED_WITH(KomachiObjectSenbetsuScythe, 1, params);
                }
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 2;
                SPAWN_UNPARENTED_WITH(KomachiObjectSenbetsuScythe, -1, params);
            }
            DEACTIVATE_AND_RETURN();
        }
        case 1:
            spawn_params[SpawnParamSpeed] *= 0.95f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= delay_0) {
                SET_SCALE(scale_x * 0.98f);
                FADE_OR_DEACTIVATE(5);
            }
            STEP_POSITION();
            break;
        case 2:
        case 4:
            EXPANDING_TAIL();
            break;
        case 3:
            spawn_params[SpawnParamSpeed] *= 0.95f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += spin_1;
            spin_1 *= 0.95f;
            SET_SCALE(scale_x + 0.005f);
            FADE_OR_DEACTIVATE(5);
            STEP_POSITION();
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiObjectMugenNoHazama: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            float params[3];
            SET_SCALE(scale_x * 0.9f);
            if (sequence_time >= 15) {
                if (sequence_time == 15) {
                    params[SpawnParamHeading] = 0;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMugenNoHazama, 1, params);
                }
                FADE_OR_DEACTIVATE(10);
            }
            break;
        }
        case 1: {
            float params[3];
            count_projectile_graze(0);
            if (sequence_time >= 4)
                attack_state.remaining_hits = 0;
            if (ease_0 != 0.0) {
                scale_x = 1.0 - ease_0;
                ease_0 *= 0.75;
                if (ease_0 <= 0.01f) {
                    ease_0 = 0;
                    params[SpawnParamHeading] = 0;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 2;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMugenNoHazama, 1, params);
                    params[SpawnParamVariant] = 3;
                    SPAWN_UNPARENTED_WITH(KomachiObjectMugenNoHazama, 1, params);
                }
            } else {
                FADE_OR_DEACTIVATE(10);
            }
            break;
        }
        case 2: {
            height_0 += 2.0;
            height_0 += (1.0 - scale_x) * 10.0;
            set_sprite_uv_size(0, height_0);
            if (sequence_time >= 480 || attack_state.opponent->attack_state.health <= 0)
                flag_0 = 1;
            if (flag_0 == 0) {
                if (fabsf(position_x - attack_state.opponent->position_x) <= 100.0)
                    attack_state.opponent->horizontal_movement_scale = 0.1f;
            } else {
                FADE_OR_DEACTIVATE(5);
                scale_x *= 0.98f;
            }
            break;
        }
        case 3: {
            height_0 += 8.0;
            height_0 += (1.0 - scale_x) * 30.0;
            set_sprite_uv_size(0, height_0);
            if (sequence_time >= 180) {
                FADE_OR_DEACTIVATE(5);
                scale_x *= 0.98f;
            }
            break;
        }
        case 4:
            EXPANDING_TAIL();
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiStoryObjectAwakenedJibakurei: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if (owner_character->attack_state.health <= 0) {
                float params[3];
                for (float n = 0; n < 4.0f; n += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(10) + 6.0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectAwakenedJibakurei, 1, params);
                }
                DEACTIVATE_AND_RETURN();
            }
            if (color_alpha < 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            velocity_y = lookup_orientation_sine_quantized_abs(sequence_time * 4.0) * amplitude_0;
            SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 0.2f + 1.0);
            {
                double facing_value = facing;
                position_x += facing_value * velocity_x;
                position_y = velocity_y + position_y;
            }
            if (owner_character->current_action == KomachiAwakenedJibakureiPatternB &&
                owner_character->flag_0 == 1)
                flag_0 = 1;
            if (flag_0 == 1) {
                ++count_1;
                if (count_1 >= spawn_params[SpawnParamSpeed] * 2.0f) {
                    attack_state.remaining_hits = 1;
                    select_sequence(2);
                    float params[3];
                    params[SpawnParamHeading] = 0;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 3;
                    color_alpha = 255;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectAwakenedJibakurei, 1, params);
                    if (g_battle_difficulty == DifficultyLunatic) {
                        for (float n = 0; n < 4.0f; n += 1.0) {
                            params[SpawnParamHeading] = RANDOM_FLOAT(360);
                            params[SpawnParamSpeed] = RANDOM_FLOAT(16) + 6.0;
                            params[SpawnParamVariant] = 4;
                            SPAWN_UNPARENTED_WITH(KomachiStoryObjectAwakenedJibakurei, 1, params);
                        }
                    }
                    RESET_MOTION_RETURN();
                }
            }
            break;
        }
        case 1:
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] <= 0.2f)
                spawn_params[SpawnParamSpeed] = 0.2f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            FADE_OR_DEACTIVATE(10);
            STEP_POSITION();
            break;
        case 2:
            if (sequence_time < 60) {
                count_projectile_graze(0);
            } else {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.95f);
                FADE_OR_DEACTIVATE(10);
            }
            break;
        case 3:
            SET_SCALE(scale_x + 0.3f);
            FADE_OR_DEACTIVATE(20);
            break;
        case 4:
            factor_0 *= 0.7f;
            if (factor_0 <= 0.25f)
                factor_0 = 0.25f;
            turn_heading_toward_related(0, 0.5f, 100);
            set_velocity_polar(spawn_params[SpawnParamHeading],
                               spawn_params[SpawnParamSpeed] * factor_0);
            count_projectile_graze(2);
            if (attack_state.remaining_hits <= 0 || owner_character->attack_state.health <= 0 ||
                sequence_time >= 180)
                flag_0 = 1;
            if (flag_0 == 1) {
                attack_state.remaining_hits = 0;
                FADE_OR_DEACTIVATE(10);
            }
            STEP_POSITION();
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -200.0))
                DEACTIVATE_AND_RETURN();
            break;
        case 5:
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] <= 0.2f)
                spawn_params[SpawnParamSpeed] = 0.2f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            FADE_OR_DEACTIVATE(10);
            STEP_POSITION();
            break;
        case 6:
            SET_SCALE(scale_x + 0.5);
            FADE_ABOVE_OR_DEACTIVATE(8);
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiStoryObjectSenbetsuScythe: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            float params[3];
            SET_SCALE(scale_x * 0.9f);
            if (sequence_time >= 15) {
                if (sequence_time == 15) {
                    params[SpawnParamHeading] = 0;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
                }
                FADE_OR_DEACTIVATE(10);
            }
            break;
        }
        case 1: {
            float params[3];
            count_projectile_graze(0);
            if (sequence_time >= 4)
                attack_state.remaining_hits = 0;
            if (ease_0 != 0.0) {
                scale_x = (1.0 - ease_0) * 2.0;
                ease_0 *= 0.75;
                if (ease_0 <= 0.01f) {
                    ease_0 = 0;
                    params[SpawnParamHeading] = 0;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = 2;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
                    params[SpawnParamVariant] = 3;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
                }
            } else {
                FADE_OR_DEACTIVATE(10);
            }
            break;
        }
        case 2: {
            height_0 += 2.0;
            height_0 += (2.0 - scale_x) * 10.0;
            set_sprite_uv_size(0, height_0);
            if (owner_character->current_action != KomachiSenbetsuScythePattern)
                flag_0 = 1;
            if (flag_0 == 1) {
                FADE_OR_DEACTIVATE(5);
                scale_x *= 0.98f;
            } else if (fabsf(position_x - attack_state.opponent->position_x) <= scale_x * 100.0) {
                attack_state.opponent->horizontal_movement_scale = 0.1f;
            }
            break;
        }
        case 3: {
            height_0 += 8.0;
            height_0 += (2.0 - scale_x) * 30.0;
            set_sprite_uv_size(0, height_0);
            if (owner_character->current_action != KomachiSenbetsuScythePattern)
                flag_0 = 1;
            if (flag_0 == 1) {
                FADE_OR_DEACTIVATE(5);
                scale_x *= 0.98f;
            }
            break;
        }
        case 4:
            EXPANDING_TAIL();
            break;
        case 5:
            break;
        case 6:
            spawn_params[SpawnParamSpeed] *= 0.95f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z += spin_1;
            spin_1 *= 0.95f;
            SET_SCALE(scale_x + 0.005f);
            FADE_OR_DEACTIVATE(5);
            STEP_POSITION();
            break;
        case 7:
            spawn_params[SpawnParamSpeed] *= 0.95f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= random_0) {
                SET_SCALE(scale_x * 0.98f);
                FADE_OR_DEACTIVATE(5);
            }
            STEP_POSITION();
            break;
        case 8:
            SET_SCALE(scale_x + growth_0);
            growth_0 *= 0.85f;
            if (sequence_time >= 6)
                FADE_ABOVE_OR_DEACTIVATE(5);
            break;
        case 9:
            SET_SCALE(scale_x * 0.98f);
            if (sequence_time >= 6)
                FADE_ABOVE_OR_DEACTIVATE(5);
            break;
        case 10: {
            float params[3];
            params[SpawnParamHeading] = RANDOM_FLOAT(360);
            params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.01f + 5.0;
            params[SpawnParamVariant] = 6;
            SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
            if (has_crossed_stage_surface_while_descending()) {
                owner_character->play_character_sound(54);
                float params[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    params[SpawnParamHeading] = -RANDOM_FLOAT(160) - 10.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(200) * 0.01f + 20.0;
                    params[SpawnParamVariant] = 7;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
                }
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 8;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                params[SpawnParamVariant] = 9;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                DEACTIVATE_AND_RETURN();
            }
            position_y += velocity_y;
            break;
        }
        case 11: {
            float params[3];
            params[SpawnParamHeading] = RANDOM_FLOAT(360);
            params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.01f + 5.0;
            params[SpawnParamVariant] = 6;
            SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
            if (has_crossed_stage_surface_while_descending()) {
                owner_character->play_character_sound(54);
                float params[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    params[SpawnParamHeading] = -RANDOM_FLOAT(160) - 10.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(200) * 0.01f + 20.0;
                    params[SpawnParamVariant] = 7;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
                }
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 8;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                params[SpawnParamVariant] = 9;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                DEACTIVATE_AND_RETURN();
            }
            position_y += velocity_y;
            break;
        }
        case 12: {
            float params[3];
            params[SpawnParamHeading] = RANDOM_FLOAT(360);
            params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.01f + 5.0;
            params[SpawnParamVariant] = 6;
            SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
            if (has_crossed_stage_surface_while_descending()) {
                owner_character->play_character_sound(54);
                float params[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    params[SpawnParamHeading] = -RANDOM_FLOAT(160) - 10.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(200) * 0.01f + 20.0;
                    params[SpawnParamVariant] = 7;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
                }
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 8;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                params[SpawnParamVariant] = 9;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                DEACTIVATE_AND_RETURN();
            }
            position_y += velocity_y;
            break;
        }
        case 13: {
            float params[3];
            params[SpawnParamHeading] = RANDOM_FLOAT(360);
            params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.01f + 5.0;
            params[SpawnParamVariant] = 6;
            SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
            if (has_crossed_stage_surface_while_descending()) {
                owner_character->play_character_sound(54);
                float params[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    params[SpawnParamHeading] = -RANDOM_FLOAT(160) - 10.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(200) * 0.01f + 20.0;
                    params[SpawnParamVariant] = 7;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, 1, params);
                }
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 8;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                params[SpawnParamVariant] = 9;
                SPAWN_UNPARENTED_WITH(KomachiStoryObjectSenbetsuScythe, -1, params);
                DEACTIVATE_AND_RETURN();
            }
            position_y += velocity_y;
            break;
        }
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiStoryObjectSoulGameA: {
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            count_projectile_graze(0);
            count_recoverable_clash(1);
            if (attack_state.remaining_hits <= 0 || owner_character->attack_state.health <= 0 ||
                sequence_time >= delay_0) {
                float params[3];
                for (float n = 0; n < 4.0f; n += 1.0) {
                    params[SpawnParamHeading] = n * 90.0 + RANDOM_FLOAT(40);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(150) * 0.01f + 15.0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED_WITH(KomachiStoryObjectSoulGameA, 1, params);
                }
                DEACTIVATE_AND_RETURN();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        }
        case 1:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= delay_0) {
                SET_SCALE(scale_x * 0.98f);
                FADE_OR_DEACTIVATE(5);
            }
            STEP_POSITION();
            break;
        case 2:
            SET_SCALE(scale_x + 0.15f);
            FADE_OR_DEACTIVATE(10);
            break;
        case 3:
            SET_SCALE(scale_x * 0.95f);
            FADE_OR_DEACTIVATE(5);
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    }
    case KomachiStoryObjectSoulGameB:
        switch (sequence_index) {
        case 0:
            rotation_z += 2.0;
            if (state_0 == 0) {
                if (color_alpha <= 235) {
                    color_alpha += 20;
                } else {
                    color_alpha = 255;
                    state_0 = 1;
                }
            }
            if (state_0 <= 1) {
                SET_SCALE(scale_x + 0.005f);
                if (owner_character->current_action != KomachiSoulGamePatternB ||
                    owner_character->flag_4 == 1) {
                    state_0 = 2;
                    return;
                }
                if (spawn_params[SpawnParamSpeed] == 0.0) {
                    position_x = owner_character->position_x;
                    position_y = owner_character->position_y + 100.0;
                }
                if (spawn_params[SpawnParamSpeed] == 1.0) {
                    position_x = attack_state.opponent->position_x;
                    position_y = attack_state.opponent->position_y + 100.0;
                }
            }
            if (state_0 == 2) {
                SET_SCALE(scale_x + 0.05f);
                FADE_OR_DEACTIVATE(10);
            }
            break;
        case 1:
            if (frame_index == 0) {
                SET_SCALE(scale_x + 0.2f);
            } else {
                scale_x += 0.02f;
                scale_y *= 0.95f;
                FADE_OR_DEACTIVATE(10);
            }
            break;
        case 2:
            SET_SCALE(scale_x + 0.3f);
            FADE_ABOVE_OR_DEACTIVATE(10);
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            SET_SCALE(scale_x * 0.99f);
            FADE_ABOVE_OR_DEACTIVATE(10);
            STEP_POSITION();
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();

    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        DEACTIVATE_AFTER_LAST_FRAME();

    case KomachiObjectRiverFlowCastEffect:
        position_x = owner_character->position_x - facing * 82;
        position_y = owner_character->position_y + 132.0;
        if (owner_character->current_action != KomachiSpellRiverFlow ||
            owner_character->sequence_index != 1)
            DEACTIVATE_AND_RETURN();
        DEACTIVATE_AFTER_LAST_FRAME();

    case FighterObjectStoryCarrier:
        switch (sequence_index) {
        case 0:
        case 1:
            owner_character->position_x = position_x;
            if (position_x > 1480.0f || position_x < -200.0)
                DEACTIVATE_AND_RETURN();
            if (sequence_index >= 1)
                velocity_y -= acceleration_y;
            break;
        case 2:
            velocity_y -= 0.35f;
            if (velocity_y + position_y <= stage_surface_height_at_x(this)) {
                owner_character->story_effect_phase_done = 1;
                position_y = stage_surface_height_at_x(this);
                velocity_x = 0;
                velocity_y = 0;
                acceleration_y = 0;
                select_sequence(3);
                return;
            }
            break;
        case 4:
            if (owner_character->story_effect_resume_requested == 1) {
                next_sequence_block();
                facing = 1;
                return;
            }
            break;
        case 5:
        case 6:
            if (sequence_index >= 6)
                velocity_y -= acceleration_y;
            break;
        }
        position_x += facing * velocity_x;
        position_y = velocity_y + position_y;
        if (advance_animation())
            retire();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.2f;
        }
        if (AT_SEQUENCE_START(6)) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.2f;
        }
        return;

    default:
        advance_animation();
        return;
    }
}
