#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AbsoluteScalarFloat.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/AngleRatio.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliPlus.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/animation/SecondaryAnimationRender.hpp"
#include <math.h>
#include "characters/ScriptRandom.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

#define ADVANCE_OR_RETIRE()        \
    do {                           \
        if (advance_animation()) { \
            retire();              \
            return;                \
        }                          \
    } while (0)

// state_3 of an ordinary shot is its element + 1.
float const EarthShotScale = 1.8f;

static int element_trail(PatchouliObject const &shot)
{
    static int const trails[ElementCount] = {994, 991, 993, 992, 995};
    return trails[shot.state_3 - 1];
}

static void tint_element_shot(PatchouliObject &shot)
{
    static unsigned char const colors[ElementCount][3] = {
        {255, 96, 64}, {96, 160, 255}, {96, 255, 112}, {255, 240, 128}, {224, 144, 64}};
    unsigned char const *const rgb = colors[shot.state_3 - 1];
    shot.color_red = rgb[0];
    shot.color_green = rgb[1];
    shot.color_blue = rgb[2];
}

// The sequences that fly and hit; the others are splashes of them.
static bool is_element_bullet(PatchouliObject const &shot)
{
    int const sequence = shot.sequence_index;
    return shot.current_action == PatchouliObjectShot4B
               ? sequence == 0
               : sequence == 0 || sequence == 5 || sequence == 6;
}

static void head_element_shot(PatchouliObject &shot)
{
    float const speed =
        sqrt(shot.velocity_x * shot.velocity_x + shot.velocity_y * shot.velocity_y);
    shot.rotation_z = shot.spawn_params[SpawnParamHeading];
    shot.set_velocity_polar(shot.rotation_z, speed);
}

static void rebound_metal_shot(PatchouliObject &shot)
{
    float const forward = shot.facing * shot.velocity_x;
    bool const at_wall =
        (forward > 0 && shot.position_x >= g_battle_camera.viewport_right) ||
        (forward < 0 && shot.position_x <= g_battle_camera.viewport_left);
    bool const at_floor_or_ceiling =
        (shot.velocity_y > 0 && shot.position_y >= g_battle_camera.viewport_top) ||
        (shot.velocity_y < 0 &&
         shot.position_y + shot.velocity_y <= stage_surface_height_at_x(&shot));
    if (shot.count_4 >= 2 || (!at_wall && !at_floor_or_ceiling))
        return;
    if (at_wall)
        shot.velocity_x = -shot.velocity_x;
    if (at_floor_or_ceiling)
        shot.velocity_y = -shot.velocity_y;
    shot.spawn_params[SpawnParamHeading] = -atan2_degrees(shot.velocity_y, shot.velocity_x);
    head_element_shot(shot);
    if (++shot.count_4 != 1)
        return;
    // The first rebound also breaks a piece off.
    float params[3] = {shot.rotation_z + 20.0f, shot.spawn_params[SpawnParamSpeed],
                       static_cast<float>(shot.sequence_index)};
    PatchouliObject *const piece =
        static_cast<PatchouliObject *>(static_cast<CharacterObject *>(
            shot.spawn_unparented_related_object(shot.current_action, shot.position_x,
                                                 shot.position_y, shot.facing, 1, params, 3)));
    piece->state_3 = shot.state_3;
    piece->count_4 = shot.count_4;
}

// What the element does, before the shot's own handler sees the contact.
static void fly_element_shot(PatchouliObject &shot)
{
    enum { WoodHits = 3, WoodRehitDelay = 5, EarthClashes = 12 };

    if (!is_element_bullet(shot))
        return;
    if (shot.sequence_time == 0 && shot.count_1 == 0) {
        shot.count_1 = 1;
        if (shot.current_action == PatchouliObjectShotC)
            shot.replace_secondary_animation(element_trail(shot), 8.0f, 8, 1, RenderBlendAdditive);
        if (shot.state_3 - 1 == ElementEarth) {
            shot.spawn_params[SpawnParamSpeed] *= 0.5f;
            shot.velocity_x *= 0.5f;
            shot.velocity_y *= 0.5f;
            shot.scale_x = shot.scale_y = EarthShotScale;
            shot.set_attack_bounds(-42, -42, 42, 42, 0, 0, 0);
        }
    }

    unsigned int &result = shot.attack_state.collision_result;
    bool const clashed = result == CollisionClashInterrupted ||
                         result == CollisionClashOverpowered || result == CollisionClashResisted;
    bool const touched = result != CollisionNone && result != CollisionGrazed && !clashed;
    switch (shot.state_3 - 1) {
    case ElementFire:
        if ((touched || clashed) && shot.count_4 == 0) {
            shot.count_4 = 1;
            float params[3] = {0.0f, 0.25f, ElementRingVariant + ElementFire};
            shot.spawn_unparented_related_object(Patchouli::ELEMENT_ORB, shot.position_x,
                                                 shot.position_y, shot.facing, 1, params, 3);
            params[SpawnParamHeading] = RANDOM_FLOAT(360);
            params[SpawnParamSpeed] = 20.0f;
            params[SpawnParamVariant] = ElementShotVariant + ElementFire;
            shot.spawn_unparented_related_object(Patchouli::ELEMENT_ORB, shot.position_x,
                                                 shot.position_y, shot.facing, 1, params, 3);
        }
        break;
    case ElementWater:
        if (result == CollisionNone) {
            shot.turn_heading_toward_related(0.0f, 2.5f, 100.0f);
            head_element_shot(shot);
        }
        break;
    case ElementWood:
        if (touched && shot.count_4 < WoodHits - 1) {
            ++shot.count_4;
            shot.count_2 = WoodRehitDelay;
            shot.attack_state.remaining_hits = 0;
            result = CollisionNone;
        } else if (shot.count_2 > 0 && --shot.count_2 == 0) {
            shot.attack_state.remaining_hits = 1;
        }
        break;
    case ElementMetal:
        if (result == CollisionNone)
            rebound_metal_shot(shot);
        break;
    case ElementEarth:
        if (clashed && shot.count_4 < EarthClashes) {
            ++shot.count_4;
            shot.attack_state.remaining_hits = 1;
            result = CollisionNone;
        }
        break;
    }
}

} // namespace th105

// 0x00520890: per-frame behaviour of each PatchouliObject action.
void PatchouliObject::update_action()
{
    switch (current_action) {
    case PatchouliObjectShot4B: {
        fly_element_shot(*this);
        if (position_x > 1380.0f) {
            retire();
            return;
        }
        if (position_x < -100.0 || position_y > 1240.0 || position_y < -240.0 ||
            attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(0))
            replace_secondary_animation(element_trail(*this), 10.0f, 10, 1, RenderBlendAdditive);
        switch (sequence_index) {
        case 0:
            if (frame_index <= 1) {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 5)) {
                    retire();
                    return;
                }
                turn_heading_toward_related(0.0f, 0.5f, 100.0f);
                set_velocity_polar(spawn_params[SpawnParamHeading],
                                   pace_0 * 0.1f + spawn_params[SpawnParamSpeed]);
                scale_x = (selector_random_range(0, 4) - 2) * 0.05 + 1.0;
                if (state_3 - 1 == ElementEarth)
                    scale_x *= EarthShotScale;
                scale_y = scale_x;
                count_projectile_graze(3);
                count_recoverable_clash(3);
                if (attack_state.collision_result != 0 && frame_index == 1) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    set_sequence_frame(2);
                    release_secondary_animation_renderer();
                    for (int count = 0; count < 6; ++count) {
                        float params[3];
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = static_cast<float>(RANDOM_FLOAT(70) * 0.1f) + 8.0;
                        params[SpawnParamVariant] = 1.0f;
                        spawn_unparented_related_object(PatchouliObjectShot4B, position_x,
                                                        position_y, facing, 1, params, 3);
                    }
                    return;
                }
            }
            if (frame_index == 2) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x *= 0.99f;
                scale_y = 0.99f * scale_y;
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                } else {
                    color_alpha = 0;
                    retire();
                    return;
                }
            }
            pace_0 += 2;
            STEP_POSITION();
            break;
        case 1: {
            scale_x *= 0.95f;
            scale_y = 0.95f * scale_y;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.25;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            if (color_alpha >= 20) {
                color_alpha -= 20;
            } else {
                color_alpha = 0;
                retire();
                return;
            }
            STEP_POSITION();
            break;
        }
        case 2: {
            rotation_z += 12.5;
            if (count_projectile_graze(5))
                attack_state.remaining_hits = 0;
            spawn_params[SpawnParamSpeed] -= 0.75;
            if (spawn_params[SpawnParamSpeed] <= 2.0f)
                spawn_params[SpawnParamSpeed] = 2.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (attack_state.collision_result != 0 && ++count_0 >= 5) {
                count_0 = 0;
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
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 5)) {
                    retire();
                    return;
                }
                if (sequence_time >= 60)
                    attack_state.remaining_hits = 0;
                if (sequence_time % 10 == 0) {
                    float params[3] = {rotation_z, 0.2f, 3.0f};
                    spawn_unparented_related_object(PatchouliObjectShot4B, position_x, position_y,
                                                    facing, 1, params, 3);
                }
            }
            STEP_POSITION();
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
            STEP_POSITION();
            break;
        }
        tint_element_shot(*this);
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(1))
            retire();
        return;
    }
    case PatchouliObjectShotC: {
        fly_element_shot(*this);
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
            position_y < -100.0) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4)) {
                retire();
                return;
            }
            rate_0 += 0.3f;
            turn_heading_toward_related(0.0f, 2.0f, 100.0f);
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading],
                               spawn_params[SpawnParamSpeed] + rate_0);
            count_projectile_graze(0);
            count_recoverable_clash(2);
            if (frame_timer >= 180 || attack_state.collision_result != 0) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                select_sequence(3);
                float params[3] = {0.0f, 0.0f, 4.0f};
                spawn_unparented_related_object(PatchouliObjectShotC, position_x, position_y,
                                                facing, 1, params, 3);
            }
            break;
        }
        case 2:
            scale_x = rate_0 + scale_x;
            scale_y = scale_x;
            rate_0 *= 0.8f;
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
            scale_x -= 0.02f;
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
            break;
        case 5: {
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading],
                               spawn_params[SpawnParamSpeed] + rate_0);
            double next_y;
            if (attack_state.collision_result != 0 ||
                (next_y = velocity_y + position_y, stage_surface_height_at_x(this) >= next_y)) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                select_sequence(3);
                float params[3] = {0.0f, 0.0f, 4.0f};
                spawn_unparented_related_object(PatchouliObjectShotC, position_x, position_y,
                                                facing, 1, params, 3);
            }
            break;
        }
        case 6:
            if (frame_index == 0) {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4)) {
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
                    float params[3];
                    params[SpawnParamVariant] = 8.0f;
                    for (int count = 0; count < 3; ++count) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        float speed = RANDOM_FLOAT(20) * 0.1f;
                        params[SpawnParamSpeed] = speed + 4.0;
                        spawn_unparented_related_object(PatchouliObjectShotC, position_x,
                                                        position_y, facing, 1, params, 3);
                    }
                    return;
                }
            }
            if (frame_index == 1) {
                scale_x *= 0.99f;
                scale_y = 0.99f * scale_y;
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
            scale_x += 0.01f;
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
            scale_x = rate_0 + scale_x;
            scale_y = scale_x;
            velocity_y -= 0.3f;
            rate_0 -= 0.3f;
            if (rate_0 < 0.05f)
                rate_0 = 0.05f;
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
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            count_projectile_graze(0);
            velocity_x -= 0.25;
            if (velocity_x < 1.0f)
                velocity_x = 1.0f;
            velocity_y += 0.2f;
            if (velocity_y > 2.0f)
                velocity_y = 2.0f;
            if (sequence_time >= 60 || attack_state.remaining_hits <= 0) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 && ++count_0 >= 5) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time % 2 == 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 5.0;
                params[SpawnParamVariant] = 10.0f;
                spawn_unparented_related_object(PatchouliObjectShotC, position_x, position_y,
                                                facing, 1, params, 3);
            }
            break;
        case 10: {
            rotation_z = rate_0 + rotation_z;
            accel_1 += 0.1f;
            rate_0 *= 0.95f;
            scale_x += 0.005f;
            scale_y = scale_x;
            spawn_params[SpawnParamSpeed] -= 0.25;
            if (spawn_params[SpawnParamSpeed] < 0.0f)
                spawn_params[SpawnParamSpeed] = 0.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += accel_1;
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
        tint_element_shot(*this);
        STEP_POSITION();
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectSummerRed: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (sequence_time % 6 == 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.1f;
                params[SpawnParamVariant] = 5.0f;
                spawn_unparented_related_object(
                    PatchouliObjectSummerRed, RANDOM_FLOAT(100) + position_x - 50.0,
                    RANDOM_FLOAT(100) + position_y - 50.0, facing, 1, params, 3);
            }
            count_projectile_graze(0);
            count_recoverable_clash(10);
            double current_y;
            if (attack_state.collision_result != 0 ||
                (current_y = position_y, stage_surface_height_at_x(this) >= current_y)) {
                owner_character->play_character_sound(4);
                float params[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                facing, 1, params, 3);
                retire();
                return;
            }
        }
        if (sequence_index == 1) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            count_projectile_graze(0);
            count_recoverable_clash(3);
            double current_y;
            if (attack_state.collision_result != 0 ||
                (current_y = position_y, stage_surface_height_at_x(this) >= current_y)) {
                owner_character->play_character_sound(4);
                float params[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                facing, 1, params, 3);
                retire();
                return;
            }
        }
        if (sequence_index == 2) {
            scale_x -= 0.01f;
            scale_y -= 0.01f;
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
            scale_x = lookup_orientation_cosine(3 * sequence_time) * 0.1f + scale_x;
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
            rotation_z = spin_0 + rotation_z;
            spin_0 *= 0.92f;
            scale_x += 0.05f;
            scale_y = scale_x;
            if (color_alpha >= 8) {
                color_alpha -= 8;
                color_green -= 8;
                color_blue -= 8;
            } else {
                retire();
                return;
            }
            velocity_y += 0.1f;
        }
        if (sequence_index == 6) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (owner_character->skill_levels[PatchouliLevelSummerRed] <= 3) {
                if (sequence_time % 6 == 0) {
                    float params[3];
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.1f;
                    params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectSummerRed, RANDOM_FLOAT(100) + position_x - 50.0,
                        RANDOM_FLOAT(100) + position_y - 50.0, facing, 1, params, 3);
                }
            } else if (sequence_time % 5 == 0) {
                float params[3];
                params[SpawnParamHeading] =
                    lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 70.0 - rotation_z;
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = 7.0f;
                spawn_unparented_related_object(
                    PatchouliObjectSummerRed, position_x,
                    lookup_orientation_sine_quantized_abs(sequence_time * 6.0) * 50.0 + position_y,
                    -facing, 1, params, 3);
                params[SpawnParamHeading] = -params[SpawnParamHeading] - rotation_z;
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = 7.0f;
                spawn_unparented_related_object(
                    PatchouliObjectSummerRed, position_x,
                    lookup_orientation_sine_quantized_abs(
                        static_cast<float>(-static_cast<float>(sequence_time)) * 6.0f) *
                            50.0 +
                        position_y,
                    -facing, 1, params, 3);
            }
            count_projectile_graze(0);
            count_recoverable_clash(10);
            double current_y;
            if (attack_state.collision_result != 0 ||
                (current_y = position_y, stage_surface_height_at_x(this) >= current_y)) {
                owner_character->play_character_sound(4);
                float params[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                facing, 1, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(PatchouliObjectSummerRed, position_x, position_y,
                                                facing, 1, params, 3);
                retire();
                return;
            }
        }
        if (sequence_index == 7) {
            scale_x += 0.005f;
            scale_y = scale_x;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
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
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
            position_y < -100.0) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    }
    case PatchouliObjectSummerFlame: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            int lower = scale_x * -20.0;
            set_attack_bounds(lower, scale_x * 20.0, scale_x * 20.0, lower, 0, 0, 0);
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 2)) {
                retire();
                return;
            }
            velocity_x -= 0.25;
            if (velocity_x < 1.0f)
                velocity_x = 1.0f;
            velocity_y += 0.2f;
            if (velocity_y > 4.0f)
                velocity_y = 4.0f;
            rotation_z = spin_0 + rotation_z;
            spin_0 *= 0.95f;
            if (sequence_time < 45 && attack_state.remaining_hits > 0) {
                scale_x += 0.05f;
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
            STEP_POSITION();
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectWinterElement: {
        if (sequence_index == 0) {
            if (velocity_y > 0.0f) {
                velocity_y -= 2.0;
                if (velocity_y < 0.0f)
                    velocity_y = 0.0f;
            }
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 0)) {
                next_sequence_block();
                attack_state.remaining_hits = 0;
            }
            if (sequence_time % 15 == 0) {
                float params[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                stage_surface_height_at_x(this), facing, 1, params,
                                                3);
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                stage_surface_height_at_x(this), facing, -1, params,
                                                3);
            }
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_1 > 15) {
                count_1 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time >
                    10 * (owner_character->skill_levels[PatchouliLevelWinterElement] + 5) ||
                ((owner_character->current_action == PatchouliSkillWinterElement ||
                  owner_character->current_action == PatchouliSkillWinterElement + SkillStrong) &&
                 owner_character->sequence_index == 0 && owner_character->frame_index == 0)) {
                next_sequence_block();
                attack_state.remaining_hits = 0;
            }
        }
        if (sequence_index == 1) {
            scale_x *= 0.95f;
            velocity_y = -2.0f;
            if (color_alpha < 15) {
                retire();
                return;
            }
            color_alpha -= 15;
        }
        if (sequence_index == 2) {
            scale_x += 0.05f;
            if (growth_0 > 0.0f)
                growth_0 -= 0.1f;
            if (growth_0 <= 0.0f) {
                growth_0 = 0.0f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            double scale = scale_y;
            float rounded = scale + growth_0;
            scale_y = rounded * 0.98f;
        }
        if (sequence_index == 3) {
            scale_x += 0.025f;
            scale_y = scale_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
        }
        if (sequence_index == 4) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 0)) {
                retire();
                return;
            }
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            if (sequence_time % 10 == 0) {
                float params[3] = {0.0f, 0.0f, 3.0f};
                spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                stage_surface_height_at_x(this), facing, -1, params,
                                                3);
            }
            if (sequence_time > spawn_params[SpawnParamSpeed]) {
                owner_character->play_character_sound(5);
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                stage_surface_height_at_x(this) - 800.0, facing, -1,
                                                params, 3);
                for (int count = 0; count < 6; ++count) {
                    params[SpawnParamHeading] = -60.0 - RANDOM_FLOAT(60);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 10.0;
                    params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(PatchouliObjectWinterElement, position_x,
                                                    stage_surface_height_at_x(this), facing, -1,
                                                    params, 3);
                }
                retire();
                return;
            }
        }
        if (sequence_index == 5) {
            velocity_x *= 0.95f;
            velocity_y -= 0.35f;
            if (color_alpha >= 5) {
                color_alpha -= 5;
                color_red -= 5;
                color_green -= 5;
            } else {
                retire();
                return;
            }
        }
        STEP_POSITION();
        if (advance_animation())
            retire();
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    }
    case PatchouliObjectCondensedBubble: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            velocity_x = velocity_0;
            velocity_y = lookup_orientation_sine(2 * sequence_time) * 2.0 + velocity_1;
            velocity_0 *= 0.98f;
            velocity_1 = 0.98f * velocity_1;
            if (frame_index == 0) {
                scale_x += 0.1f;
                if (scale_x > 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
            }
            if (frame_index == 1 && ++count_4 >= 180) {
                owner_character->play_character_sound(13);
                float params[3];
                for (float index = 0.0f; index < 12.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 10.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectCondensedBubble,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
                if (owner_character->skill_levels[PatchouliLevelCondensedBubble] >= 2) {
                    for (float index = 0.0f; index < 6.0f; index += 1.0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(40) + index * 60.0;
                        params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                        params[SpawnParamVariant] = 5.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectCondensedBubble,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 +
                                position_y,
                            facing, 1, params, 3);
                    }
                }
                retire();
                return;
            }
            if (attack_state.health < 0) {
                owner_character->play_character_sound(13);
                next_sequence_block();
                float params[3];
                for (float index = 0.0f; index < 12.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectCondensedBubble,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            break;
        }
        case 1:
        case 4:
            scale_x += 0.2f;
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
            velocity_x *= 0.98f;
            break;
        case 3: {
            velocity_x = velocity_0;
            velocity_y = lookup_orientation_sine(2 * sequence_time) * 2.0 + velocity_1;
            velocity_0 *= 0.98f;
            velocity_1 = 0.98f * velocity_1;
            if (frame_index == 0) {
                scale_x += 0.1f;
                if (scale_x > 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
            }
            if (frame_index == 1 && ++count_4 >= 180) {
                owner_character->play_character_sound(13);
                float params[3];
                for (float index = 0.0f; index < 12.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 10.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectCondensedBubble,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
                for (float index = 0.0f; index < 8.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(40) + index * 45.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                    params[SpawnParamVariant] = 6.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectCondensedBubble,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
                retire();
                return;
            }
            if (attack_state.health < 0) {
                owner_character->play_character_sound(13);
                next_sequence_block();
                float params[3];
                for (float index = 0.0f; index < 12.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectCondensedBubble,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            break;
        }
        case 5: {
            if (frame_index == 0) {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4)) {
                    retire();
                    return;
                }
                if (owner_character->attack_state.health <= 0 ||
                    attack_state.collision_result != 0) {
                    next_sequence_frame();
                    return;
                }
            }
            if (frame_index == 1) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x += 0.2f;
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 3.0f)
                spawn_params[SpawnParamSpeed] = 3.0f;
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -200.0f) {
                retire();
                return;
            }
            break;
        }
        case 6: {
            if (frame_index == 0) {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4)) {
                    retire();
                    return;
                }
                if (owner_character->attack_state.health <= 0 ||
                    attack_state.collision_result != 0) {
                    next_sequence_frame();
                    return;
                }
            }
            if (frame_index == 1) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x += 0.2f;
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 6.0f)
                spawn_params[SpawnParamSpeed] = 6.0f;
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -200.0f) {
                retire();
                return;
            }
            break;
        }
        }
        position_x = velocity_x * facing + position_x;
        position_y = velocity_y + position_y;
        if (advance_animation())
            retire();
        if (AT_SEQUENCE_START(1)) {
            owner_character->play_character_sound(13);
            float params[3];
            for (float index = 0.0f; index < 12.0f; index += 1.0) {
                params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 10.0;
                params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(
                    PatchouliObjectCondensedBubble,
                    lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                        position_y,
                    facing, 1, params, 3);
            }
            retire();
            return;
        }
        if (AT_SEQUENCE_START(2))
            retire();
        if (AT_SEQUENCE_START(4)) {
            owner_character->play_character_sound(13);
            float params[3];
            for (float index = 0.0f; index < 12.0f; index += 1.0) {
                params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 10.0;
                params[SpawnParamVariant] = 2.0f;
                spawn_unparented_related_object(
                    PatchouliObjectCondensedBubble,
                    lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                        position_y,
                    facing, 1, params, 3);
            }
            retire();
        }
        return;
    }
    case PatchouliObjectSpringWind: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            scale_x += 0.01f;
            scale_y += 0.01f;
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
            if (spin_0 < 0.5f)
                spin_0 = 0.5f;
            rotation_z = spin_0 + rotation_z;
            scale_x += 0.03f;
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
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (spawn_params[SpawnParamSpeed] <= 2.0f)
                spawn_params[SpawnParamSpeed] = 2.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
            position_y < -100.0) {
            retire();
            return;
        }
        STEP_POSITION();
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(1)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(4))
            retire();
        return;
    }
    case PatchouliObjectFlashOfSpring: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            position_relative_to_owner_offsets(100, 110);
            rotation_z += 5.0;
            if (sequence_time % 5 == 0) {
                float params[3] = {RANDOM_FLOAT(360), 15.0f, 2.0f};
                spawn_parented_related_object(PatchouliObjectFlashOfSpring, position_x, position_y,
                                              facing, 1, params, 3);
            }
            if (sequence_time % 20 == 0) {
                float params[3] = {sequence_time, 0.0f, 1.0f};
                spawn_parented_related_object(PatchouliObjectFlashOfSpring, position_x, position_y,
                                              facing, 1, params, 3);
            }
            short action = owner_character->current_action;
            if (action == PatchouliSkillFlashOfSpring ||
                action == PatchouliSkillFlashOfSpring + SkillStrong) {
                if (owner_character->sequence_index == 3) {
                    float params[3] = {0.2f, 0.0f, 4.0f};
                    spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                    position_y, facing, 1, params, 3);
                    retire();
                    return;
                }
            } else {
                float params[3] = {0.2f, 0.0f, 4.0f};
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, params, 3);
                retire();
                return;
            }
            if (owner_character->sequence_index == 2) {
                float params[3] = {0.2f, 5.0f, 4.0f};
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamGrowth0] = 0.4f;
                params[SpawnParamSpeed] = 7.0f;
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamGrowth0] = 0.6f;
                params[SpawnParamSpeed] = 9.0f;
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, params, 3);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 100.0f;
                params[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, params, 3);
                owner_character->play_character_sound(15);
                for (float index = 0.0f; index < 8.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 45.0;
                    params[SpawnParamSpeed] = 15.0f;
                    params[SpawnParamVariant] = 7.0f;
                    if (params[SpawnParamHeading] <= 180.0f)
                        spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                        stage_surface_height_at_x(this), facing, 1,
                                                        params, 3);
                    else
                        spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                        stage_surface_height_at_x(this), facing, -1,
                                                        params, 3);
                }
                retire();
                return;
            }
            break;
        }
        case 1: {
            if (!parent_object) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z -= 5.0;
            scale_x -= 0.1f;
            scale_y = scale_x;
            if (color_alpha <= 245)
                color_alpha += 10;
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
            STEP_POSITION();
            break;
        case 3: {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 7)) {
                retire();
                return;
            }
            float params[3] = {RANDOM_FLOAT(360), 2.0f, 5.0f};
            spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x, position_y,
                                            facing, 1, params, 3);
            params[SpawnParamHeading] = RANDOM_FLOAT(360);
            params[SpawnParamSpeed] = 1.0f;
            spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x - 50 * facing,
                                            position_y, facing, 1, params, 3);
            if (owner_character->skill_levels[PatchouliLevelFlashOfSpring] >= 3 &&
                (attack_state.collision_result == CollisionClashInterrupted ||
                 attack_state.collision_result == CollisionClashResisted)) {
                float burst[3] = {0.0f, 0.5f, 6.0f};
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, burst, 3);
                burst[SpawnParamDuration0] = 40.0f;
                burst[SpawnParamSpeed] = 15.0f;
                if (owner_character->skill_levels[PatchouliLevelFlashOfSpring] >= 4)
                    burst[SpawnParamSpeed] = 30.0f;
                burst[SpawnParamVariant] = 8.0f;
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, burst, 3);
                for (float index = 0.0f; index < 3.0f; index += 1.0) {
                    burst[SpawnParamScale1] = 3.0f;
                    burst[SpawnParamVariant] = 9.0f;
                    spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                    position_y, facing, 1, burst, 3);
                }
                for (float index = 0.0f; index < 8.0f; index += 1.0) {
                    burst[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 45.0;
                    burst[SpawnParamSpeed] = 15.0f;
                    burst[SpawnParamVariant] = 7.0f;
                    if (burst[SpawnParamHeading] <= 180.0f)
                        spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                        stage_surface_height_at_x(this), facing, 1,
                                                        burst, 3);
                    else
                        spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                        stage_surface_height_at_x(this), facing, -1,
                                                        burst, 3);
                }
                retire();
                return;
            }
            if (attack_state.collision_result != 0) {
                float burst[3] = {0.0f, 0.5f, 6.0f};
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, burst, 3);
                for (float index = 0.0f; index < 8.0f; index += 1.0) {
                    burst[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 45.0;
                    burst[SpawnParamSpeed] = 15.0f;
                    burst[SpawnParamVariant] = 7.0f;
                    if (burst[SpawnParamHeading] <= 180.0f)
                        spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                        stage_surface_height_at_x(this), facing, 1,
                                                        burst, 3);
                    else
                        spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                        stage_surface_height_at_x(this), facing, -1,
                                                        burst, 3);
                }
                retire();
                return;
            }
            position_x = velocity_x * facing + position_x;
            position_y = velocity_y + position_y;
            break;
        }
        case 4: {
            set_velocity_polar(0.0f, spawn_params[SpawnParamSpeed]);
            scale_x = spawn_params[SpawnParamGrowth0] + scale_x;
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth0] *= 0.9f;
            spawn_params[SpawnParamSpeed] = 0.9f * spawn_params[SpawnParamSpeed];
            if (color_alpha >= 5) {
                color_alpha -= 5;
            } else {
                retire();
                return;
            }
            STEP_POSITION();
            break;
        }
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.98f;
            if (color_alpha >= 5) {
                color_alpha -= 5;
            } else {
                retire();
                return;
            }
            STEP_POSITION();
            break;
        case 6: {
            rotation_z += 20.0;
            scale_x = spawn_params[SpawnParamGrowth1] + scale_x;
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.9f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
            STEP_POSITION();
            break;
        }
        case 7:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            scale_x += 0.005f;
            scale_y = scale_x;
            if (sequence_time >= 10) {
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.2f + position_y;
            break;
        case 8: {
            float dir = facing;
            position_x = dir * spawn_params[SpawnParamSpeed] + position_x;
            spawn_params[SpawnParamSpeed] *= 0.85f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            if (frame_index >= 1) {
                retire();
                return;
            }
            if (sequence_time >= spawn_params[SpawnParamDuration0]) {
                next_sequence_frame();
                return;
            }
            if (sequence_time % 15 == 0) {
                float params[3] = {0.0f, 3.0f, 9.0f};
                spawn_unparented_related_object(PatchouliObjectFlashOfSpring, position_x,
                                                position_y, facing, 1, params, 3);
            }
            count_projectile_graze(0);
            count_recoverable_clash(0);
            break;
        }
        case 9: {
            scale_x = 4.0 - spawn_params[SpawnParamScale1];
            scale_y = scale_x;
            spawn_params[SpawnParamScale1] *= 0.95f;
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
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
            position_y < -100.0) {
            retire();
            return;
        }
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(1))
            retire();
        return;
    }
    case PatchouliObjectAutumnEdge: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 0))
                state_0 = 2;
            short action = owner_character->current_action;
            if ((action != PatchouliSkillAutumnEdge &&
                 action != PatchouliSkillAutumnEdge + SkillStrong) ||
                owner_character->state_0 == 2)
                state_0 = 2;
            if (state_0 <= 1) {
                position_x = owner_character->position_x + offset_0;
                position_y = owner_character->position_y + offset_1;
            }
            if (state_0 == 0) {
                if (color_alpha <= 235)
                    color_alpha += 20;
                else {
                    color_alpha = 255;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (state_0 == 2) {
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
            scale_x += 0.15f;
            scale_y = scale_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
            break;
        case 2: {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 2)) {
                retire();
                return;
            }
            short action = owner_character->current_action;
            if (action == PatchouliSkillAutumnEdge ||
                action == PatchouliSkillAutumnEdge + SkillStrong) {
                if (owner_character->state_0 == 2) {
                    float params[3] = {spawn_params[SpawnParamHeading], 0.0f, 1.0f};
                    spawn_unparented_related_object(PatchouliObjectAutumnEdge, position_x,
                                                    position_y, facing, 1, params, 3);
                    next_sequence_block();
                    color_alpha = 255;
                    return;
                }
            } else
                state_0 = 2;
            if (state_0 <= 1) {
                position_x = owner_character->position_x + offset_0;
                position_y = owner_character->position_y + offset_1;
            }
            if (state_0 == 0) {
                if (color_alpha <= 235)
                    color_alpha += 20;
                else
                    color_alpha = 255;
            }
            if (state_0 == 1) {
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (state_0 == 2) {
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        case 3: {
            count_projectile_graze(0);
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 2)) {
                retire();
                return;
            }
            if (attack_state.remaining_hits <= 0) {
                scale_y *= 0.9f;
                scale_x += 0.1f;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
                spawn_params[SpawnParamSpeed] *= 0.95f;
            } else {
                float params[3] = {spawn_params[SpawnParamHeading], 0.0f, 4.0f};
                spawn_unparented_related_object(PatchouliObjectAutumnEdge, position_x, position_y,
                                                facing, -1, params, 3);
            }
            set_velocity_polar(
                spawn_params[SpawnParamHeading],
                (lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) * 0.5 +
                 0.5) *
                    spawn_params[SpawnParamSpeed]);
            if (state_0 == 0) {
                if (attack_state.collision_result == CollisionHitConfirm ||
                    attack_state.collision_result == CollisionHitBelowReactionThreshold ||
                    attack_state.collision_result == CollisionGuardContact) {
                    if (owner_character->skill_levels[PatchouliLevelAutumnEdge] >= 4) {
                        owner_character->linked_shot_redirect_ticks = 2;
                        state_0 = 1;
                    }
                }
                if (state_0 == 0 && owner_character->linked_shot_redirect_ticks != 0) {
                    select_sequence(5);
                    attack_state.remaining_hits = 0;
                    attack_state.collision_result = 0;
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    return;
                }
            }
            STEP_POSITION();
            break;
        }
        case 4:
            scale_x += 0.05f;
            scale_y = scale_x;
            if (color_alpha >= 20) {
                color_alpha -= 20;
            } else {
                retire();
                return;
            }
            break;
        case 5:
            if (frame_index == 0)
                rotation_z += 35.0;
            else {
                set_velocity_polar(angle_2, speed_1);
                speed_1 += 2.0;
                float params[3] = {angle_2, 0.0f, 4.0f};
                spawn_unparented_related_object(PatchouliObjectAutumnEdge, position_x, position_y,
                                                facing, -1, params, 3);
            }
            STEP_POSITION();
            break;
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
            position_y < -100.0) {
            retire();
            return;
        }
        if (advance_animation()) {
            retire();
            return;
        }
        if (sequence_index == 5 && frame_timer == 0 && frame_index == 1) {
            float dx = (attack_state.opponent->position_x - position_x) * facing;
            angle_2 = -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y, dx);
            rotation_z = angle_2;
            speed_1 = 20.0f;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        return;
    }
    case PatchouliObjectAutumnBlade: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            rotation_z += 60.0;
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 5)) {
                retire();
                return;
            }
            if (sequence_time % 5 == 0) {
                float params[3] = {rotation_z, 0.0f, 2.0f};
                spawn_unparented_related_object(PatchouliObjectAutumnBlade, position_x, position_y,
                                                facing, -1, params, 3);
            }
            if (position_y <= 0.0f && velocity_y < 0.0f)
                velocity_y = -velocity_y;
            count_projectile_graze(0);
            if (attack_state.remaining_hits <= 0) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0)
                attack_state.collision_result = 0;
            STEP_POSITION();
        } break;
        case 1: {
            if (!parent_object) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z = parent_object->rotation_z;
        } break;
        case 2: {
            rotation_z += 60.0;
            scale_x += 0.05f;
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
        } break;
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
            position_y < -100.0) {
            retire();
            return;
        }
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(1))
            retire();
        return;
    }
    case PatchouliObjectUnlistedSkillSlot4: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            velocity_y -= 0.1f;
            if (velocity_y <= 0.0f)
                velocity_y = 0.0f;
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            angle_0 += 3.0;
            if (angle_0 > 90.0f)
                angle_0 = 90.0f;
            rotation_z = lookup_orientation_cosine_quantized_abs(angle_0) * 360.0 +
                         spawn_params[SpawnParamHeading];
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
            double current_y = position_y;
            if (stage_surface_height_at_x(this) >= current_y) {
                velocity_y = 0.0f;
                velocity_x = 0.0f;
                next_sequence_block();
                return;
            }
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 5)) {
                retire();
                return;
            }
            spawn_params[SpawnParamSpeed] += 1.0;
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result == CollisionGrazed) {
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
            position_x =
                parent_object->facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            if (color_alpha >= 5) {
                color_alpha -= 5;
            } else {
                retire();
                return;
            }
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
            position_y < -100.0) {
            retire();
            return;
        }
        STEP_POSITION();
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectDoyouSpear: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 5)) {
                retire();
                return;
            }
            if (position_y >= 1300.0f) {
                if (spawn_params[SpawnParamDelay3] <= 0.0f) {
                    next_sequence_block();
                    position_y = 1300.0f;
                    rotation_z = 0.0f;
                    velocity_y = -20.0f;
                    release_auxiliary_renderer();
                    return;
                }
                spawn_params[SpawnParamDelay3] -= 1.0;
            }
        }
        if (sequence_index == 1) {
            velocity_y -= 0.75;
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 5)) {
                retire();
                return;
            }
            count_projectile_graze(0);
            double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) + 50.0 >= next_y ||
                attack_state.collision_result != 0) {
                owner_character->play_character_sound(10);
                for (float index = 0.0f; index < 4.0f; index += 1.0) {
                    float params[3];
                    params[SpawnParamHeading] = RANDOM_FLOAT(10) - (index * 40.0 + 20.0) - 5.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 10.0;
                    params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(PatchouliObjectDoyouSpear, position_x,
                                                    position_y - 50.0, facing, 1, params, 3);
                }
                retire();
                return;
            }
            if (static_cast<unsigned>(selector_random_roll(100)) <= 5) {
                float params[3];
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpin1] = 3.0 - RANDOM_FLOAT(60) * 0.1f;
                params[SpawnParamVariant] = 4.0f;
                spawn_unparented_related_object(
                    PatchouliObjectDoyouSpear, RANDOM_FLOAT(100) + position_x - 50.0,
                    RANDOM_FLOAT(150) + position_y, facing, 1, params, 3);
            }
        }
        if (sequence_index == 2) {
            velocity_y -= 0.85f;
            rotation_z = spin_0 + rotation_z;
            velocity_x *= 0.95f;
            if (has_crossed_stage_surface_while_descending() || attack_state.remaining_hits <= 0) {
                for (float index = 0.0f; index < 4.0f; index += 1.0) {
                    float params[3];
                    params[SpawnParamHeading] = RANDOM_FLOAT(10) - (index * 40.0 + 20.0) - 5.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 10.0;
                    params[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(PatchouliObjectDoyouSpear, position_x,
                                                    position_y, facing, 1, params, 3);
                }
                retire();
                return;
            }
        }
        if (sequence_index == 3) {
            scale_x += 0.01f;
            scale_y += 0.01f;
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
            rotation_z = spawn_params[SpawnParamSpin1] + rotation_z;
            spawn_params[SpawnParamSpin1] *= 0.98f;
            scale_x -= 0.005f;
            scale_y -= 0.005f;
            if (color_alpha > 5) {
                color_alpha -= 5;
            } else {
                retire();
                return;
            }
            velocity_y -= 0.05f;
        }
        if (sequence_index == 5) {
            velocity_x = 0.98f * velocity_x;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
            velocity_y -= 0.5;
            rotation_z = spin_0 + rotation_z;
            if (has_crossed_stage_surface_while_descending()) {
                retire();
                return;
            }
        }
        STEP_POSITION();
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    }
    case PatchouliObjectEmeraldCity: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (position_y >= aux_sprite->position_y - 200.0)
                spawn_params[SpawnParamSpeed] *= 0.5;
            if (position_y >= aux_sprite->position_y)
                spawn_params[SpawnParamSpeed] = 0.0f;
            if (spawn_params[SpawnParamSpeed] <= 10.0f)
                attack_state.remaining_hits = 0;
            else {
                float params[3] = {RANDOM_FLOAT(360), 1.0f, 2.0f};
                double center_x = position_x + 100.0;
                spawn_unparented_related_object(
                    PatchouliObjectEmeraldCity, center_x - RANDOM_FLOAT(200),
                    RANDOM_FLOAT(200) + (position_y + 150.0), facing, 1, params, 3);
            }
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (sequence_time >= 50) {
                rotation_z -= rate_0;
                rate_0 += 0.01f;
                velocity_y -= 0.05f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            } else
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        }
        case 1: {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.25 + position_y;
            rotation_z = rate_0 + rotation_z;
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
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.995f;
            STEP_POSITION();
            rotation_z = rate_0 + rotation_z;
            scale_x += 0.001f;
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
        case 3: {
            if (position_y >= aux_sprite->position_y - 150.0)
                spawn_params[SpawnParamSpeed] *= 0.5;
            if (position_y >= aux_sprite->position_y)
                spawn_params[SpawnParamSpeed] = 0.0f;
            if (spawn_params[SpawnParamSpeed] <= 10.0f)
                attack_state.remaining_hits = 0;
            else {
                float params[3] = {RANDOM_FLOAT(360), 1.0f, 2.0f};
                double center_x = position_x + 100.0;
                spawn_unparented_related_object(
                    PatchouliObjectEmeraldCity, center_x - RANDOM_FLOAT(200),
                    RANDOM_FLOAT(200) + (position_y + 150.0), facing, 1, params, 3);
            }
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (sequence_time >= 50) {
                rotation_z -= rate_0;
                rate_0 += 0.01f;
                velocity_y -= 0.05f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            } else
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        }
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectMelee: {
        {
            int collision = attack_state.collision_result;
            if (collision == CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 0: {
                short action = owner_character->current_action;
                if ((action != FighterAttackFarA && action != FIGHTER_USE_GUARD_REVERSAL_CARD &&
                     action != FighterDashShotC) ||
                    owner_character->sequence_index != 0 || owner_character->frame_index < 1) {
                    retire();
                    return;
                }
                position_x = owner_character->position_x;
                position_y = owner_character->position_y;
                break;
            }
            case 1: {
                if (owner_character->current_action != FighterAttackFarA ||
                    owner_character->sequence_index != 1 || owner_character->frame_index < 1) {
                    retire();
                    return;
                }
                position_x = owner_character->position_x;
                position_y = owner_character->position_y;
                break;
            }
            case 5: {
                if (owner_character->current_action != FighterAirAttack6A ||
                    owner_character->frame_index < 5 || owner_character->frame_index > 12) {
                    retire();
                    return;
                }
                owner_character->attack_state.collision_result = collision;
                if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                    ++count_1 >= 8) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                }
                scale_x += 0.1f;
                if (scale_x > 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] -= 3.0;
                if (spawn_params[SpawnParamSpeed] < 0.5f)
                    spawn_params[SpawnParamSpeed] = 0.5f;
                offset_0 = facing * velocity_x + offset_0;
                offset_1 = velocity_y + offset_1;
                position_x = owner_character->position_x + offset_0;
                position_y = owner_character->position_y + offset_1;
                break;
            }
            case 6: {
                flag_0 = 1;
                short action = owner_character->current_action;
                if (action == FighterDashAttackA && owner_character->frame_index >= 5 &&
                    owner_character->frame_index <= 12) {
                    facing = owner_character->facing;
                    position_x = (110 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 86.0;
                } else if (action == FighterAirAttackA && owner_character->frame_index >= 2 &&
                           owner_character->frame_index <= 8) {
                    facing = owner_character->facing;
                    position_x = (63 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 53.0;
                } else {
                    retire();
                    return;
                }
                break;
            }
            case 7: {
                if (owner_character->current_action != FighterAirAttack2A) {
                    retire();
                    return;
                }
                if (owner_character->sequence_index == 0 && owner_character->frame_index >= 3 &&
                    owner_character->frame_index <= 5) {
                    facing = owner_character->facing;
                    position_x = (40 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 47.0;
                } else if (owner_character->sequence_index == 1 &&
                           owner_character->frame_index >= 1 && owner_character->frame_index <= 3) {
                    facing = owner_character->facing;
                    position_x = (40 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 47.0;
                } else {
                    retire();
                    return;
                }
                break;
            }
            case 8: {
                if (owner_character->current_action != FighterDashShotB ||
                    owner_character->frame_index < 4 || owner_character->frame_index > 12) {
                    retire();
                    return;
                }
                scale_x += 0.1f;
                if (scale_x > 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                spawn_params[SpawnParamSpeed] -= 3.0;
                if (spawn_params[SpawnParamSpeed] < 0.5f)
                    spawn_params[SpawnParamSpeed] = 0.5f;
                offset_0 = facing * velocity_x + offset_0;
                offset_1 = velocity_y + offset_1;
                position_x = owner_character->position_x + offset_0;
                position_y = owner_character->position_y + offset_1;
                if (owner_character->attack_state.hit_stop > 0)
                    return;
                break;
            }
            case 9: {
                if (owner_character->current_action != FighterAttackAA ||
                    owner_character->frame_index > 11 || owner_character->frame_index < 1) {
                    retire();
                    return;
                }
                position_relative_to_owner_offsets(122, 133);
                if (owner_character->attack_state.hit_stop > 0)
                    return;
                break;
            }
            case 10:
                rotation_z += 10.0;
                scale_x *= 0.99f;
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
                scale_x += 0.1f;
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 12: {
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
                        if (sequence_time == 3)
                            attack_state.remaining_hits = 1;
                        if (sequence_time % 5 == 0) {
                            float params[3] = {0.0f, 0.0f, 13.0f};
                            spawn_unparented_related_object(PatchouliObjectMelee, position_x,
                                                            position_y + 90.0, facing, 1, params,
                                                            3);
                        }
                    }
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                offset_0 = facing * velocity_x + offset_0;
                offset_1 = velocity_y + offset_1;
                spawn_params[SpawnParamSpeed] *= 0.6f;
                position_relative_to_owner_offsets(static_cast<int>(offset_0) + 34,
                                                   static_cast<int>(offset_1) + 122);
                break;
            }
            case 13:
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                if (spin_0 < 0.5f)
                    spin_0 = 0.5f;
                rotation_z = spin_0 + rotation_z;
                scale_x += 0.03f;
                scale_y = scale_x;
                if (color_alpha > 10) {
                    color_alpha -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            }
            if (advance_animation()) {
                retire();
                return;
            }
            if (frame_index == 0 && frame_timer == 0 && flag_0 == 0)
                retire();
            return;
        }
    }
    case PatchouliObjectStElmoPillarA: {
        switch (sequence_index) {
        case 0:
            scale_x += 0.1f;
            scale_y += 0.1f;
            if (scale_x > 2.0f)
                scale_x = 2.0f;
            if (scale_y > 2.0f)
                scale_y = 2.0f;
            if (owner_character->current_action != PatchouliSpellStElmoPillar) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(-55, 230);
            if (owner_character->frame_index == 8) {
                next_sequence_block();
                float ground_x = attack_state.opponent->position_x -
                                 lookup_orientation_ratio_quantized_abs(-20) *
                                     attack_state.opponent->position_y * (-facing);
                float dx = (ground_x - position_x) * facing;
                float angle = -atan2_degrees(-position_y, dx);
                spawn_params[SpawnParamHeading] = angle;
                if (angle >= 60.0f)
                    spawn_params[SpawnParamHeading] = 60.0f;
                if (spawn_params[SpawnParamHeading] <= 10.0f)
                    spawn_params[SpawnParamHeading] = 10.0f;
            }
            break;
        case 1: {
            set_velocity_polar(spawn_params[SpawnParamHeading], 40.0f);
            float params[3] = {0.0f, 0.0f, 6.0f};
            double center_y = position_y + 40.0;
            double center_x = position_x + 40.0;
            spawn_unparented_related_object(PatchouliObjectStElmoPillarA,
                                            center_x - RANDOM_FLOAT(80),
                                            center_y - RANDOM_FLOAT(80), facing, 1, params, 3);
            double current_y = position_y;
            if (stage_surface_height_at_x(this) >= current_y) {
                owner_character->play_character_sound(51);
                shake_camera(10.0f);
                float burst[3] = {15.0f, 0.0f, 2.0f};
                spawn_unparented_related_object(PatchouliObjectStElmoPillarA, position_x,
                                                position_y, facing, 1, burst, 3);
                burst[SpawnParamHeading] = 0.0f;
                burst[SpawnParamSpeed] = 0.0f;
                burst[SpawnParamVariant] = 3.0f;
                spawn_unparented_related_object(PatchouliObjectStElmoPillarA, position_x,
                                                position_y, facing, 1, burst, 3);
                for (int count = 0; count < 16; ++count) {
                    burst[SpawnParamHeading] = RANDOM_FLOAT(360);
                    burst[SpawnParamSpeed] = RANDOM_FLOAT(25) + 5.0;
                    burst[SpawnParamVariant] = 4.0f;
                    spawn_unparented_related_object(PatchouliObjectStElmoPillarA, position_x,
                                                    position_y, facing, 1, burst, 3);
                }
                for (int angle = 0; angle < 360; angle += 45) {
                    burst[SpawnParamHeading] =
                        static_cast<unsigned>(angle + selector_random_roll(40));
                    burst[SpawnParamSpeed] = 22.0f;
                    burst[SpawnParamVariant] = 5.0f;
                    spawn_unparented_related_object(PatchouliObjectStElmoPillarA, position_x,
                                                    position_y, facing, 1, burst, 3);
                }
                retire();
                return;
            }
            position_x = velocity_x * facing + position_x;
            position_y = velocity_y + position_y;
            break;
        }
        case 2:
            count_projectile_graze(0);
            count_recoverable_clash(5);
            break;
        case 3:
            scale_x = rate_0 + scale_x;
            scale_y = scale_x;
            rate_0 *= 0.9f;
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
            spawn_params[SpawnParamSpeed] *= 0.95f;
            STEP_POSITION();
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
            spawn_params[SpawnParamSpeed] *= 0.9f;
            rotation_z = rate_0 + rotation_z;
            rate_0 *= 0.97f;
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.2f + position_y;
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
            scale_x += 0.02f;
            scale_y = scale_x;
            velocity_y -= 0.3f;
            position_y = velocity_y + position_y;
            break;
        }
        if (advance_animation())
            retire();
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    }
    case PatchouliObjectNoachianDeluge: {
        {
            int collision = attack_state.collision_result;
            if (collision == CollisionClashOverpowered) {
                retire();
                return;
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1060.0 ||
                position_y < -100.0) {
                retire();
                return;
            }
            switch (sequence_index) {
            case 1: {
                if (frame_index == 0 && collision != 0) {
                    count_projectile_graze(0);
                    if (attack_state.remaining_hits == 0 || attack_state.collision_result != 0) {
                        velocity_x = 0.0f;
                        velocity_y = 0.0f;
                        set_sequence_frame(1);
                        scale_x = 2.0f;
                        scale_y = 2.0f;
                        float params[3];
                        params[SpawnParamVariant] = 3.0f;
                        for (int count = 0; count < 2; ++count) {
                            params[SpawnParamHeading] = RANDOM_FLOAT(360);
                            float speed = RANDOM_FLOAT(20) * 0.1f;
                            params[SpawnParamSpeed] = speed + 4.0;
                            spawn_unparented_related_object(PatchouliObjectNoachianDeluge,
                                                            position_x, position_y, facing, 1,
                                                            params, 3);
                        }
                        return;
                    }
                }
                if (frame_index == 1) {
                    scale_x *= 0.99f;
                    scale_y = 0.99f * scale_y;
                    if (color_alpha >= 30) {
                        color_alpha -= 30;
                    } else {
                        color_alpha = 0;
                        retire();
                        return;
                    }
                }
            } break;
            case 2: {
                scale_x += 0.01f;
                scale_y = scale_x;
                if (color_alpha >= 30) {
                    color_alpha -= 30;
                    color_green -= 30;
                    color_red -= 30;
                } else {
                    retire();
                    return;
                }
            } break;
            case 3: {
                scale_x = rate_0 + scale_x;
                scale_y = scale_x;
                velocity_y -= 0.3f;
                rate_0 -= 0.3f;
                if (rate_0 < 0.05f)
                    rate_0 = 0.05f;
                if (sequence_time >= 10) {
                    if (color_alpha >= 15) {
                        color_alpha -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
            } break;
            }
            STEP_POSITION();
            ADVANCE_OR_RETIRE();
            return;
        }
    }
    case PatchouliObjectElementalHarvester: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            rotation_z -= 15.0;
            if (flag_0 == 0) {
                scale_x += 0.1f;
                if (scale_x >= 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
                if (owner_character->current_action == PatchouliSpellElementalHarvester &&
                    owner_character->sequence_index == 1) {
                    position_x = owner_character->position_x;
                    position_y = owner_character->position_y + 100.0;
                } else
                    flag_0 = 1;
            }
            if (flag_0 == 1) {
                scale_x -= 0.1f;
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
                scale_x += 0.1f;
                if (scale_x >= 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
                if (owner_character->current_action == PatchouliSpellElementalHarvester &&
                    owner_character->sequence_index == 1) {
                    position_x = lookup_orientation_cosine_quantized_abs(
                                     sequence_time * 6.0 - spawn_params[SpawnParamHeading]) *
                                     150.0 * facing +
                                 owner_character->position_x;
                    position_y = lookup_orientation_sine_quantized_abs(
                                     sequence_time * 6.0 - spawn_params[SpawnParamHeading]) *
                                     150.0 +
                                 (owner_character->position_y + 100.0);
                } else
                    flag_0 = 1;
            }
            if (flag_0 == 1) {
                scale_x -= 0.1f;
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
                scale_x += 0.1f;
                if (scale_x >= 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
                if (owner_character->current_action == PatchouliSpellElementalHarvester &&
                    owner_character->sequence_index == 1) {
                    position_x = lookup_orientation_cosine_quantized_abs(
                                     -spawn_params[SpawnParamHeading] - sequence_time * 9.0) *
                                     spawn_params[SpawnParamRadius1] * facing +
                                 owner_character->position_x;
                    position_y = lookup_orientation_sine_quantized_abs(
                                     -spawn_params[SpawnParamHeading] - sequence_time * 9.0) *
                                     spawn_params[SpawnParamRadius1] +
                                 (owner_character->position_y + 100.0);
                } else
                    flag_0 = 1;
            }
            if (flag_0 == 1) {
                scale_x -= 0.1f;
                scale_y = scale_x;
                if (scale_x <= 0.0f) {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            rotation_z -= spin_0;
            spin_0 *= 0.98f;
            scale_x += 0.005f;
            scale_y = scale_x;
            if (color_alpha >= 15) {
                color_alpha -= 15;
            } else {
                retire();
                return;
            }
            break;
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectRoyalFlare: {
        switch (sequence_index) {
        case 0: {
            position_x = (20 * owner_character->facing) + owner_character->position_x;
            if (sequence_time % 5 == 0) {
                float params[3] = {RANDOM_FLOAT(360), 12.0f, 5.0f};
                spawn_unparented_related_object(PatchouliObjectRoyalFlare, position_x, position_y,
                                                facing, 1, params, 3);
            }
            if (sequence_time % 3 == 0) {
                float params[3];
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamRadius1] = RANDOM_FLOAT(200) + 60.0;
                params[SpawnParamVariant] = 6.0f;
                spawn_parented_related_object(
                    PatchouliObjectRoyalFlare,
                    lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                            params[SpawnParamRadius1] * facing +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                            params[SpawnParamRadius1] +
                        position_y,
                    facing, 1, params, 3);
            }
            position_y += 0.5;
            if (owner_character->current_action != PatchouliSpellRoyalFlare) {
                retire();
                return;
            }
            if (owner_character->sequence_index == 1) {
                owner_character->play_character_sound(54);
                next_sequence_block();
                attack_state.remaining_hits = 99;
                attack_state.collision_result = 0;
                float params[3];
                for (float index = 0.0f; index < 3.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(40) + index * 120.0;
                    params[SpawnParamSelector1] = 0.0f;
                    params[SpawnParamVariant] = 4.0f;
                    spawn_parented_related_object(PatchouliObjectRoyalFlare, position_x, position_y,
                                                  facing, 1, params, 3);
                }
                for (float index = 0.0f; index < 4.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(45) + index * 90.0 + 160.0;
                    params[SpawnParamSelector1] = 1.0f;
                    params[SpawnParamVariant] = 4.0f;
                    spawn_parented_related_object(PatchouliObjectRoyalFlare, position_x, position_y,
                                                  facing, 1, params, 3);
                }
            }
            break;
        }
        case 1:
            if (flag_0 == 0) {
                scale_x = (1.0 - ease_0) * 25.0 + 1.0;
                scale_y = scale_x;
                ease_0 *= 0.95f;
                int lower = scale_x * -70.0;
                set_attack_bounds(lower, scale_x * 70.0, scale_x * 70.0, lower, 0, 0, 0);
                count_projectile_graze(0);
                if (sequence_time % 2 == 0) {
                    float params[3];
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(40) + 20.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(PatchouliObjectRoyalFlare, position_x,
                                                    position_y, facing, 1, params, 3);
                }
                if (sequence_time % 2 == 0) {
                    float params[3];
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                    params[SpawnParamVariant] = 7.0f;
                    spawn_unparented_related_object(PatchouliObjectRoyalFlare, position_x,
                                                    position_y, facing, 1, params, 3);
                }
                if (sequence_time % 15 == 0) {
                    float params[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(PatchouliObjectRoyalFlare, position_x,
                                                    position_y, facing, 1, params, 3);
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
                    position_x = (20 * owner_character->facing) + owner_character->position_x;
                else
                    flag_0 = 1;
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
            scale_x += 0.1f;
            scale_y *= 0.99f;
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
            STEP_POSITION();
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
            rotation_z = spin_2 + rotation_z;
            if (flag_0 == 0) {
                scale_y = (1.0 - ease_1) * ease_0;
                ease_1 *= 0.9f;
                if (!parent_object)
                    flag_0 = 1;
                else {
                    position_x = parent_object->position_x;
                    position_y = parent_object->position_y;
                    if (parent_object->flag_0 == 1)
                        flag_0 = 1;
                }
            }
            if (flag_0 == 1) {
                spin_2 *= 0.98f;
                scale_y *= 0.85f;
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
            STEP_POSITION();
            break;
        case 6: {
            if (!parent_object) {
                retire();
                return;
            }
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         parent_object->position_x;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         parent_object->position_y;
            spawn_params[SpawnParamRadius1] *= 0.95f;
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
                if (sequence_time >= 30)
                    flag_0 = 1;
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
            spawn_params[SpawnParamSpeed] *= 0.9f;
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
            STEP_POSITION();
            break;
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectSilentSelene: {
        switch (sequence_index) {
        case 0:
            rotation_z -= 1.0;
            if (state_0 == 0) {
                if (owner_character->current_action != PatchouliSpellSilentSelene ||
                    owner_character->sequence_index >= 3) {
                    state_0 = 2;
                    return;
                }
                scale_x = (1.0 - ease_0) * 2.0;
                scale_y = scale_x;
                ease_0 *= 0.97f;
                if (ease_0 <= 0.01f)
                    ease_0 = 0.0f;
                position_relative_to_owner_offsets(0, 0);
                short phase = owner_character->sequence_index;
                if (phase == 1 || phase == 2) {
                    if (sequence_time % 10 == 0) {
                        float params[3];
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamRadius1] = RANDOM_FLOAT(250) + 50.0;
                        params[SpawnParamVariant] = 4.0f;
                        if (count_1 % 2 == 0) {
                            if (params[SpawnParamHeading] <= 180.0f)
                                spawn_parented_related_object(PatchouliObjectSilentSelene,
                                                              position_x, position_y, 1, 1, params,
                                                              3);
                            else
                                spawn_parented_related_object(PatchouliObjectSilentSelene,
                                                              position_x, position_y, 1, -1, params,
                                                              3);
                        } else {
                            if (params[SpawnParamHeading] <= 180.0f)
                                spawn_parented_related_object(PatchouliObjectSilentSelene,
                                                              position_x, position_y, -1, 1, params,
                                                              3);
                            else
                                spawn_parented_related_object(PatchouliObjectSilentSelene,
                                                              position_x, position_y, -1, -1,
                                                              params, 3);
                        }
                        owner_character->play_character_sound(56);
                        ++count_1;
                    }
                    if (sequence_time % 20 == 0) {
                        float params[3] = {RANDOM_FLOAT(360), 0.0f, 3.0f};
                        if (count_2 % 2 == 0)
                            spawn_parented_related_object(PatchouliObjectSilentSelene, position_x,
                                                          position_y, facing, 1, params, 3);
                        else
                            spawn_parented_related_object(PatchouliObjectSilentSelene, position_x,
                                                          position_y, -facing, 1, params, 3);
                        ++count_2;
                    }
                }
            }
            if (state_0 == 2) {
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
        case 1: {
            if (!parent_object) {
                retire();
                return;
            }
            rotation_z = parent_object->rotation_z;
            if (parent_object->state_0 == 0) {
                scale_x = parent_object->scale_x;
                scale_y = scale_x;
                position_relative_to_owner_offsets(0, 0);
                color_alpha =
                    127.0 - lookup_orientation_cosine_quantized_abs(4 * sequence_time) * 127.0;
            }
            if (parent_object->state_0 == 2) {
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
        case 2: {
            if (!parent_object) {
                retire();
                return;
            }
            rotation_z = -parent_object->rotation_z;
            if (parent_object->state_0 == 0) {
                scale_x = parent_object->scale_x;
                scale_y = scale_x;
                position_relative_to_owner_offsets(0, 0);
            }
            if (parent_object->state_0 == 2) {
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
                rotation_z = spin_0 + rotation_z;
                if (state_0 == 0) {
                    if (color_alpha <= 235) {
                        color_alpha += 20;
                        color_green += 20;
                        color_red += 20;
                    } else {
                        color_alpha = 255;
                        color_green = 255;
                        color_red = 255;
                        sequence_time = 0;
                        state_0 = 1;
                        return;
                    }
                }
                if (state_0 == 1 && sequence_time >= 40)
                    state_0 = 2;
                if (state_0 == 2) {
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
                rotation_z = spin_0 + rotation_z;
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
                if (scale_y >= 40.0f)
                    scale_y = 40.0f;
                scale_x += 0.05f;
                if (scale_x >= 0.75f)
                    scale_x = 0.75f;
                set_attack_bounds(scale_x * -30.0, scale_y * -32.0, scale_x * 30.0, 0, 0, 0, 0);
                spawn_params[SpawnParamHeading] += 3.0;
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    parent_object->position_x;
                double orbit_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]);
                position_y =
                    orbit_y * spawn_params[SpawnParamRadius1] * 0.2f + parent_object->position_y;
                draw_layer =
                    (static_cast<int>(spawn_params[SpawnParamHeading]) % 360 <= 180) ? 1 : -1;
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_0 >= 6) {
                    count_0 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (sequence_time >= 60) {
                    attack_state.remaining_hits = 0;
                    scale_x *= 0.9f;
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
                scale_x *= 0.8f;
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
                scale_x *= 0.8f;
                scale_y = scale_x;
                if (scale_x < 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            if (parent_object) {
                if (sequence_time % 2 == 0 && position_y <= 960.0f) {
                    float params[3];
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    float speed = RANDOM_FLOAT(60) * 0.1f;
                    params[SpawnParamSpeed] = speed + 2.0;
                    params[SpawnParamVariant] = 7.0f;
                    spawn_unparented_related_object(PatchouliObjectSilentSelene, position_x,
                                                    position_y, facing, draw_layer, params, 3);
                }
                position_x = parent_object->position_x;
                position_y = parent_object->scale_y * 32.0 + parent_object->position_y;
                scale_x = parent_object->scale_x;
                scale_y = scale_x;
                draw_layer = parent_object->draw_layer;
            } else {
                attack_state.remaining_hits = 0;
                scale_x *= 0.8f;
                scale_y = scale_x;
                if (scale_x < 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case 7:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            STEP_POSITION();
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
        case 8: {
            position_relative_to_owner_offsets(0, 0);
            scale_x = spawn_params[SpawnParamGrowth1] + scale_x;
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.96f;
            if (spawn_params[SpawnParamGrowth1] <= 0.05f)
                spawn_params[SpawnParamGrowth1] = 0.05f;
            rotation_z += 2.0;
            if (sequence_time % 8 == 0) {
                float params[4] = {rotation_z, color_alpha, 9.0f, scale_x};
                spawn_unparented_related_object(PatchouliObjectSilentSelene, position_x, position_y,
                                                facing, 1, params, 4);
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
        ADVANCE_OR_RETIRE();
        return;
    }
    case Patchouli::ELEMENT_ORB: {
        if (advance_animation()) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4: {
            spawn_params[SpawnParamHeading] += 2.0;
            if (state_0 == Patchouli::ORB_APPEARING) {
                if (owner_character->element_orb_ticks <= 0) {
                    state_0 = Patchouli::ORB_EXPIRING;
                    return;
                }
                if (color_alpha < 245)
                    color_alpha += 10;
                else {
                    color_alpha = 255;
                    state_0 = Patchouli::ORB_ARMED;
                }
                if (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                spawn_params[SpawnParamRadius1] = 150.0 - ease_2 * 150.0;
                ease_2 *= 0.98f;
                double orbit_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
                position_x = orbit_x * spawn_params[SpawnParamRadius1] * facing +
                             owner_character->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * 0.2f +
                    (owner_character->position_y + 100.0);
            }
            if (state_0 == Patchouli::ORB_ARMED) {
                if (owner_character->element_orb_ticks <= 0) {
                    state_0 = Patchouli::ORB_EXPIRING;
                    return;
                }
                if (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                spawn_params[SpawnParamRadius1] = 150.0 - ease_2 * 150.0;
                ease_2 *= 0.95f;
                double orbit_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
                position_x = orbit_x * spawn_params[SpawnParamRadius1] * facing +
                             owner_character->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * 0.2f +
                    (owner_character->position_y + 100.0);
                if ((sequence_index == 0 &&
                     owner_character->current_action >= FighterSkillActionFirst &&
                     owner_character->current_action <= FighterSkillSlot1Last) ||
                    (sequence_index == 1 &&
                     owner_character->current_action >= PatchouliSkillWinterElement &&
                     owner_character->current_action <= FighterSkillSlot2Last) ||
                    (sequence_index == 2 &&
                     owner_character->current_action >= PatchouliSkillSpringWind &&
                     owner_character->current_action <= FighterSkillSlot3Last) ||
                    (sequence_index == 3 &&
                     owner_character->current_action >= PatchouliSkillAutumnEdge &&
                     owner_character->current_action <= FighterSkillSlot4Last) ||
                    (sequence_index == 4 &&
                     owner_character->current_action >= PatchouliSkillDoyouSpear &&
                     owner_character->current_action < PatchouliStonesShort)) {
                    float params[3];
                    for (int count = 0; count < 8; ++count) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                        params[SpawnParamVariant] = sequence_index + 5.0;
                        spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x,
                                                        position_y, facing, 1, params, 3);
                    }
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamGrowth1] = 0.25f;
                    params[SpawnParamVariant] = sequence_index + 10.0;
                    for (float index = 0.0f; index < 8.0f; index += 1.0) {
                        params[SpawnParamHeading] = index * 45.0;
                        params[SpawnParamSpeed] = 35.0f;
                        params[SpawnParamVariant] = sequence_index + 15.0;
                        spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x,
                                                        position_y, facing, 1, params, 3);
                    }
                    spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x, position_y,
                                                    facing, 1, params, 3);
                    owner_character->play_character_sound(60);
                    color_alpha = 0;
                    count_1 = 0;
                    state_0 = Patchouli::ORB_RECHARGING;
                }
            }
            if (state_0 == Patchouli::ORB_RECHARGING) {
                if (owner_character->element_orb_ticks <= 0) {
                    state_0 = Patchouli::ORB_EXPIRING;
                    return;
                }
                if (++count_1 >= 210) {
                    count_1 = 0;
                    float params[3];
                    for (int count = 0; count < 8; ++count) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                        params[SpawnParamVariant] = sequence_index + 5.0;
                        spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x,
                                                        position_y, facing, 1, params, 3);
                    }
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamGrowth1] = 0.25f;
                    params[SpawnParamVariant] = sequence_index + 10.0;
                    spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x, position_y,
                                                    facing, 1, params, 3);
                    color_alpha = 255;
                    state_0 = Patchouli::ORB_ARMED;
                }
                if (lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) >= 0.0)
                    draw_layer = -1;
                else
                    draw_layer = 1;
                spawn_params[SpawnParamRadius1] = 100.0 - ease_2 * 100.0;
                ease_2 *= 0.95f;
                double orbit_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]);
                position_x = orbit_x * spawn_params[SpawnParamRadius1] * facing +
                             owner_character->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * 0.2f +
                    (owner_character->position_y + 100.0);
            }
            if (state_0 == Patchouli::ORB_EXPIRING) {
                float params[3];
                for (int count = 0; count < 8; ++count) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                    params[SpawnParamVariant] = sequence_index + 5.0;
                    spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamGrowth1] = 0.5f;
                params[SpawnParamVariant] = sequence_index + 10.0;
                spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x, position_y,
                                                facing, 1, params, 3);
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
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (sequence_time >= 5) {
                scale_x *= 0.99f;
                scale_y = scale_x;
                if (color_alpha >= 7) {
                    color_alpha -= 7;
                } else {
                    retire();
                    return;
                }
            }
            STEP_POSITION();
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14: {
            scale_x = spawn_params[SpawnParamGrowth1] + scale_x;
            scale_y = scale_x;
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            if (spawn_params[SpawnParamGrowth1] < 0.05f)
                spawn_params[SpawnParamGrowth1] = 0.05f;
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
            if (owner_character->attack_state.health <= 0)
                state_0 = Patchouli::ORB_RECHARGING;
            if (state_0 == Patchouli::ORB_APPEARING) {
                spawn_params[SpawnParamSpeed] *= 0.8f;
                turn_heading_toward_related(0.0f, 0.25f, 100.0f);
                if (spawn_params[SpawnParamSpeed] <= 0.1f) {
                    spawn_params[SpawnParamSpeed] = 0.0f;
                    state_0 = Patchouli::ORB_ARMED;
                    turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                    if (sequence_index == 15)
                        replace_secondary_animation(994, 10.0f, 15, 1, RenderBlendAdditive);
                    if (sequence_index == 16)
                        replace_secondary_animation(991, 10.0f, 15, 1, RenderBlendAdditive);
                    if (sequence_index == 17)
                        replace_secondary_animation(993, 10.0f, 15, 1, RenderBlendAdditive);
                    if (sequence_index == 18)
                        replace_secondary_animation(992, 10.0f, 15, 1, RenderBlendAdditive);
                    if (sequence_index == 19)
                        replace_secondary_animation(995, 10.0f, 15, 1, RenderBlendAdditive);
                }
            }
            if (state_0 == Patchouli::ORB_ARMED) {
                spawn_params[SpawnParamSpeed] += 0.75;
                if (spawn_params[SpawnParamSpeed] >= 30.0f)
                    spawn_params[SpawnParamSpeed] = 30.0f;
                turn_heading_toward_related(0.0f, 0.5f, 100.0f);
                if (attack_state.remaining_hits <= 0)
                    state_0 = Patchouli::ORB_RECHARGING;
                if (position_x > 1480.0f || position_x < -200.0 || position_y > 1000.0 ||
                    position_y < -300.0) {
                    retire();
                    return;
                }
            }
            if (state_0 == Patchouli::ORB_RECHARGING) {
                float params[3];
                for (int count = 0; count < 4; ++count) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 10.0;
                    params[SpawnParamVariant] = sequence_index + -10.0;
                    spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x, position_y,
                                                    facing, 1, params, 3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamGrowth1] = 0.25f;
                params[SpawnParamVariant] = sequence_index - 5.0;
                spawn_unparented_related_object(Patchouli::ELEMENT_ORB, position_x, position_y,
                                                facing, 1, params, 3);
                retire();
                return;
            } else {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            }
            break;
        }
        return;
    }
    case PatchouliObjectJellyfishPrincess: {
        switch (sequence_index) {
        case 0: {
            owner_character->melee_invulnerable_time = 3;
            owner_character->bullet_invulnerable_time = 3;
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + 100.0;
            if (owner_character->attack_state.health <= 0 ||
                attack_state.opponent->attack_state.health <= 0 || sequence_time >= 600) {
                float params[3];
                for (float index = 0.0f; index < 12.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectJellyfishPrincess,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
                select_sequence(2);
                return;
            }
            short action = owner_character->current_action;
            if (action < PatchouliSpellStElmoPillar ||
                attack_state.opponent->current_action > FighterSpellActionLast ||
                (action == PatchouliSpellJellyfishPrincess &&
                 owner_character->sequence_index >= 1)) {
                if (frame_index == 0) {
                    scale_x += 0.1f;
                    if (scale_x > 1.0f)
                        scale_x = 1.0f;
                    scale_y = scale_x;
                }
                if (frame_index == 1) {
                    scale_x =
                        lookup_orientation_sine_quantized_abs(sequence_time * 12.0) * amplitude_0 +
                        1.0;
                    scale_y = lookup_orientation_sine_quantized_abs(sequence_time * 12.0 + 90.0) *
                                  amplitude_0 +
                              1.0;
                    scale_x =
                        lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.1f + scale_x;
                    scale_y =
                        lookup_orientation_sine_quantized_abs(sequence_time * 3.0 + 90.0) * 0.1f +
                        scale_y;
                    if (amplitude_0 > 0.0f) {
                        amplitude_0 -= 0.025f;
                        if (amplitude_0 < 0.0f)
                            amplitude_0 = 0.0f;
                    }
                    if (health_1 != attack_state.health) {
                        health_1 = attack_state.health;
                        amplitude_0 = 0.3f;
                    }
                    if (attack_state.health < -3000.0) {
                        owner_character->play_character_sound(13);
                        next_sequence_block();
                        float params[3];
                        for (float index = 0.0f; index < 12.0f; index += 1.0) {
                            params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                            params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                            params[SpawnParamVariant] = 2.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincess,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        60.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        60.0 +
                                    position_y,
                                facing, 1, params, 3);
                        }
                        return;
                    }
                }
            } else {
                float params[3];
                for (float index = 0.0f; index < 12.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectJellyfishPrincess,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
                select_sequence(2);
                return;
            }
            break;
        }
        case 1:
            scale_x += 0.2f;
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
            velocity_x *= 0.98f;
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
                if (owner_character->attack_state.health <= 0 ||
                    attack_state.collision_result != 0) {
                    flag_0 = 1;
                    float params[3];
                    for (float index = 0.0f; index < 4.0f; index += 1.0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(60) + index * 90.0;
                        params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectJellyfishPrincessChild,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 +
                                position_y,
                            facing, 1, params, 3);
                    }
                }
                if (position_x < 0.0f || position_x > 1280.0 || position_y < 0.0f ||
                    position_y > 900.0) {
                    flag_0 = 1;
                    float params[3];
                    for (float index = 0.0f; index < 4.0f; index += 1.0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(60) + index * 90.0;
                        params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectJellyfishPrincessChild,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 +
                                position_y,
                            facing, 1, params, 3);
                    }
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        for (float index = 0.0f; index < 4.0f; index += 1.0) {
                            params[SpawnParamHeading] = RANDOM_FLOAT(360);
                            params[SpawnParamSpeed] = RANDOM_FLOAT(10) + 5.0;
                            params[SpawnParamVariant] = 5.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        60.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        60.0 +
                                    position_y,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyHard:
                        for (float index = 0.0f; index < 2.0f; index += 1.0) {
                            params[SpawnParamHeading] = RANDOM_FLOAT(360);
                            params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 4.0;
                            params[SpawnParamVariant] = 5.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        60.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        60.0 +
                                    position_y,
                                facing, 1, params, 3);
                        }
                        break;
                    }
                }
            }
            if (flag_0 == 1) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x += 0.2f;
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
            if (flag_0 == 0 && (owner_character->attack_state.health <= 0 ||
                                attack_state.collision_result != 0 || sequence_time >= 120)) {
                flag_0 = 1;
                float params[3];
                for (float index = 0.0f; index < 3.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(60) + index * 90.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                    params[SpawnParamVariant] = 4.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectJellyfishPrincessChild,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
            }
            if (flag_0 == 1) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x += 0.2f;
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 2.0f)
                spawn_params[SpawnParamSpeed] = 2.0f;
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -200.0) {
                retire();
                return;
            }
            break;
        }
        STEP_POSITION();
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    }
    case PatchouliObjectSatelliteHimawari: {
        switch (sequence_index) {
        case 0:
        case 1: {
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             (spawn_params[SpawnParamRadius1] * 0.15f) +
                         saved_y_1;
            double scale = 2.0 - lookup_orientation_cosine_quantized_abs(6 * sequence_time);
            scale_x = scale;
            scale_y = scale_x;
            spawn_params[SpawnParamHeading] -= 3.0;
            spawn_params[SpawnParamRadius1] = speed_2 + 1.7f + spawn_params[SpawnParamRadius1];
            saved_y_1 += 2.0;
            speed_2 *= 0.95f;
            int phase_age = sequence_time % 60;
            if (phase_age == 30 || phase_age == 33 || phase_age == 36 || phase_age == 39 ||
                phase_age == 42 || phase_age == 45) {
                float params[3] = {0.0f, 7.0 - ((sequence_time % 60) - 30.0) * 0.2f,
                                   (sequence_index == 1) + 4.0};
                spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x,
                                                position_y, facing, 1, params, 3);
                owner_character->play_character_sound(0);
            }
            phase_age = sequence_time % 60;
            if (phase_age == 30 || phase_age == 0) {
                float params[3] = {0.0f, 0.0f, 2.0f + (sequence_index == 1)};
                spawn_parented_related_object(PatchouliObjectSatelliteHimawari, position_x,
                                              position_y, facing, 1, params, 3);
            }
            if (attack_state.opponent->attack_state.health > 0 &&
                owner_character->attack_state.health > 0 && sequence_time < 360)
                break;
            float params[3] = {0.0f, 0.0f, (sequence_index == 1) + 8.0};
            spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x,
                                            position_y, facing, 1, params, 3);
            for (int count = 0; count < 12; ++count) {
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                float speed = RANDOM_FLOAT(50) * 0.1f;
                params[SpawnParamSpeed] = speed + 5.0;
                params[SpawnParamVariant] = (sequence_index == 1) + 10.0;
                spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x,
                                                position_y, facing, 1, params, 3);
            }
            retire();
            return;
        }
        case 2:
        case 3:
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
            }
            scale_x = 2.0 - ease_0;
            scale_y = scale_x;
            ease_0 *= 0.98f;
            if (color_alpha >= 5) {
                color_alpha -= 5;
            } else {
                retire();
                return;
            }
            break;
        case 4:
        case 5: {
            position_y -= spawn_params[SpawnParamSpeed];
            count_projectile_graze(3);
            if (!(position_y <= 0.0f) && attack_state.remaining_hits > 0 && sequence_time < 600)
                break;
            float params[3] = {0.0f, 0.0f, (sequence_index == 5) + 6.0};
            spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x,
                                            position_y, facing, 1, params, 3);
            for (int count = 0; count < 4; ++count) {
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                float speed = RANDOM_FLOAT(40) * 0.1f;
                params[SpawnParamSpeed] = speed + 3.0;
                params[SpawnParamVariant] = (sequence_index == 5) + 10.0;
                spawn_unparented_related_object(PatchouliObjectSatelliteHimawari, position_x,
                                                position_y, facing, 1, params, 3);
            }
            retire();
            return;
        }
        case 6:
        case 7:
            scale_x *= 0.7f;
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
            scale_x = 2.5 - ease_0 * 1.5;
            scale_y = scale_x;
            ease_0 *= 0.94f;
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
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
            STEP_POSITION();
            break;
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectPhotosynthesis: {
        if (sequence_index == 0) {
            if (state_0 == 0) {
                scale_x = 1.0 - ease_0 * 0.75;
                ease_0 *= 0.92f;
                if (color_alpha <= 250)
                    color_alpha += 5;
                else {
                    color_alpha = 255;
                    scale_x = 1.0f;
                    state_0 = 1;
                }
            }
            if (state_0 == 1) {
                unread_float_1 += 1.0;
                scale_x = lookup_orientation_sine_quantized_abs(angle_0) * 0.1f + 1.0;
                ++count_1;
                if (attack_state.opponent->attack_state.health <= 0) {
                    state_0 = 2;
                    return;
                }
                ::Patchouli *owner = owner_character;
                if (owner->attack_state.health <= 0 || count_1 >= 480 ||
                    (owner->current_action >= FighterSpellActionFirst &&
                     owner->current_action <= FighterLastBeforeStory &&
                     (owner->current_action != PatchouliSpellPhotosynthesis ||
                      owner->sequence_index == 0))) {
                    state_0 = 2;
                    return;
                }
                if (absolute_scalar_float(owner->position_x - position_x) <= 100.0f)
                    owner->spirit += 10;
            }
            if (state_0 == 2) {
                scale_x *= 0.97f;
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                } else {
                    retire();
                    return;
                }
            }
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case 861: {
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
            scale_x += 0.1f;
            scale_y += 1.0;
            rotation_z = spawn_params[SpawnParamSpin1] * 0.5 + rotation_z;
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
        if (advance_animation())
            retire();
        if (AT_SEQUENCE_START(1))
            retire();
        return;
    }
    case PatchouliObjectStElmoPillarB: {
        if (owner_character->current_action != PatchouliSpellStElmoPillar) {
            retire();
            return;
        }
        position_relative_to_owner_offsets(66, 67);
        if (owner_character->frame_index >= 13) {
            retire();
            return;
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliStoryObjectAkibaSummer: {
        if (attack_state.collision_result == CollisionClashOverpowered) {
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
                int lower = scale_x * -20.0;
                set_attack_bounds(lower, scale_x * 20.0, scale_x * 20.0, lower, 0, 0, 0);
                if (owner_character->attack_state.health <= 0) {
                    state_0 = 2;
                    return;
                }
                accel_1 += 0.2f;
                if (accel_1 > 2.0f)
                    accel_1 = 2.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                velocity_y += accel_1;
                spawn_params[SpawnParamSpeed] *= 0.98f;
                if (spawn_params[SpawnParamSpeed] < 1.0f)
                    spawn_params[SpawnParamSpeed] = 1.0f;
                rotation_z = spin_0 + rotation_z;
                spin_0 *= 0.95f;
                count_projectile_graze(0);
                count_recoverable_clash(3);
                if (sequence_time >= delay_3 || attack_state.remaining_hits <= 0) {
                    state_0 = 2;
                    return;
                }
                scale_x += 0.05f;
                scale_y = scale_x;
                double current_y = position_y;
                if (stage_surface_height_at_x(this) >= current_y) {
                    for (int count = 0; count < 3; ++count) {
                        float params[3];
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] =
                            RANDOM_FLOAT(30) * 0.1f + spawn_params[SpawnParamSpeed];
                        params[SpawnParamVariant] = 1.0f;
                        spawn_unparented_related_object(PatchouliStoryObjectAkibaSummer, position_x,
                                                        position_y, facing, 1, params, 3);
                    }
                    retire();
                    return;
                }
            }
            if (state_0 == 2) {
                velocity_x *= 0.9f;
                velocity_y = 0.9f * velocity_y;
                rotation_z = spin_0 + rotation_z;
                spin_0 *= 0.95f;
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
            STEP_POSITION();
            break;
        case 1: {
            accel_1 += 0.2f;
            if (accel_1 > 2.0f)
                accel_1 = 2.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += accel_1;
            spawn_params[SpawnParamSpeed] *= 0.92f;
            if (spawn_params[SpawnParamSpeed] < 1.0f)
                spawn_params[SpawnParamSpeed] = 1.0f;
            rotation_z = spin_0 + rotation_z;
            spin_0 *= 0.95f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.2f + position_y;
            break;
        }
        case 2:
            if (position_x > 1580.0f || position_x < -300.0 || position_y > 1000.0) {
                retire();
                return;
            }
            if (state_0 == 0) {
                int lower = scale_x * -20.0;
                set_attack_bounds(lower, scale_x * 20.0, scale_x * 20.0, lower, 0, 0, 0);
                if (owner_character->attack_state.health <= 0) {
                    state_0 = 2;
                    return;
                }
                accel_1 += 0.2f;
                if (accel_1 > 2.0f)
                    accel_1 = 2.0f;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                velocity_y += accel_1;
                spawn_params[SpawnParamSpeed] *= 0.98f;
                if (spawn_params[SpawnParamSpeed] < 1.0f)
                    spawn_params[SpawnParamSpeed] = 1.0f;
                rotation_z = spin_0 + rotation_z;
                spin_0 *= 0.95f;
                count_projectile_graze(0);
                count_recoverable_clash(3);
                if (sequence_time >= 75 || attack_state.remaining_hits <= 0) {
                    state_0 = 2;
                    return;
                }
                scale_x += 0.05f;
                scale_y = scale_x;
                double current_y = position_y;
                if (stage_surface_height_at_x(this) >= current_y) {
                    for (int count = 0; count < 3; ++count) {
                        float params[3];
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] =
                            RANDOM_FLOAT(30) * 0.1f + spawn_params[SpawnParamSpeed];
                        params[SpawnParamVariant] = 3.0f;
                        spawn_unparented_related_object(PatchouliStoryObjectAkibaSummer, position_x,
                                                        position_y, facing, 1, params, 3);
                    }
                    retire();
                    return;
                }
            }
            if (state_0 == 2) {
                velocity_x *= 0.9f;
                velocity_y = 0.9f * velocity_y;
                rotation_z = spin_0 + rotation_z;
                spin_0 *= 0.95f;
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
            STEP_POSITION();
            break;
        case 3: {
            accel_1 += 0.2f;
            if (accel_1 > 2.0f)
                accel_1 = 2.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y += accel_1;
            spawn_params[SpawnParamSpeed] *= 0.92f;
            if (spawn_params[SpawnParamSpeed] < 1.0f)
                spawn_params[SpawnParamSpeed] = 1.0f;
            rotation_z = spin_0 + rotation_z;
            spin_0 *= 0.95f;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
            position_x = facing * velocity_x + position_x;
            position_y = velocity_y * 0.2f + position_y;
            break;
        }
        case 4:
        case 5:
            velocity_x *= 0.95f;
            velocity_y *= 0.95f;
            rotation_z = spin_0 + rotation_z;
            spin_0 = 0.95f * spin_0;
            if (color_alpha >= 10) {
                color_alpha -= 10;
            } else {
                retire();
                return;
            }
            STEP_POSITION();
            break;
        }
        ADVANCE_OR_RETIRE();
        return;
    }
    case PatchouliObjectJellyfishPrincessChild: {
        switch (sequence_index) {
        case 0: {
            owner_character->melee_invulnerable_time = 3;
            owner_character->bullet_invulnerable_time = 3;
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + 100.0;
            if (owner_character->attack_state.health <= 0) {
                float params[3];
                for (float index = 0.0f; index < 12.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                    params[SpawnParamVariant] = 2.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectJellyfishPrincessChild,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
            }
            if (frame_index == 0) {
                scale_x += 0.1f;
                if (scale_x > 1.0f)
                    scale_x = 1.0f;
                scale_y = scale_x;
            }
            if (frame_index == 1) {
                scale_x =
                    lookup_orientation_sine_quantized_abs(sequence_time * 12.0) * amplitude_0 + 1.0;
                scale_y = lookup_orientation_sine_quantized_abs(sequence_time * 12.0 + 90.0) *
                              amplitude_0 +
                          1.0;
                scale_x =
                    lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.1f + scale_x;
                scale_y = lookup_orientation_sine_quantized_abs(sequence_time * 3.0 + 90.0) * 0.1f +
                          scale_y;
                if (amplitude_0 > 0.0f) {
                    amplitude_0 -= 0.025f;
                    if (amplitude_0 < 0.0f)
                        amplitude_0 = 0.0f;
                }
                if (health_1 != attack_state.health) {
                    health_1 = attack_state.health;
                    amplitude_0 = 0.3f;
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
                if (attack_state.health < -500 * count_2) {
                    ++count_2;
                    for (int i = 0; i < count; ++i) {
                        float params[3];
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(60) * 0.1f + 4.0;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_unparented_related_object(PatchouliObjectJellyfishPrincessChild,
                                                        position_x, position_y, facing, 1, params,
                                                        3);
                    }
                }
                if (attack_state.health < threshold) {
                    owner_character->play_character_sound(13);
                    next_sequence_block();
                    float params[3];
                    for (float index = 0.0f; index < 12.0f; index += 1.0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(20) + index * 30.0;
                        params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                        params[SpawnParamVariant] = 2.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectJellyfishPrincessChild,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 +
                                position_y,
                            facing, 1, params, 3);
                    }
                } else {
                    if (frame_index != 1)
                        break;
                    ++sequence_time;
                }
                return;
            }
            break;
        }
        case 1:
            scale_x += 0.2f;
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
            velocity_x *= 0.98f;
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
                if (owner_character->attack_state.health <= 0 ||
                    attack_state.collision_result != 0) {
                    flag_0 = 1;
                    float params[3];
                    for (float index = 0.0f; index < 4.0f; index += 1.0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(60) + index * 90.0;
                        params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectJellyfishPrincessChild,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 +
                                position_y,
                            facing, 1, params, 3);
                    }
                }
                if (position_x < 0.0f || position_x > 1280.0 || position_y < 0.0f ||
                    position_y > 900.0) {
                    flag_0 = 1;
                    float params[3];
                    for (float index = 0.0f; index < 4.0f; index += 1.0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(60) + index * 90.0;
                        params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                        params[SpawnParamVariant] = 4.0f;
                        spawn_unparented_related_object(
                            PatchouliObjectJellyfishPrincessChild,
                            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                    60.0 +
                                position_y,
                            facing, 1, params, 3);
                    }
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        for (float index = 0.0f; index < 4.0f; index += 1.0) {
                            params[SpawnParamHeading] = RANDOM_FLOAT(360);
                            params[SpawnParamSpeed] = RANDOM_FLOAT(10) + 5.0;
                            params[SpawnParamVariant] = 5.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        60.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        60.0 +
                                    position_y,
                                facing, 1, params, 3);
                        }
                        break;
                    case DifficultyHard:
                        for (float index = 0.0f; index < 2.0f; index += 1.0) {
                            params[SpawnParamHeading] = RANDOM_FLOAT(360);
                            params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 4.0;
                            params[SpawnParamVariant] = 5.0f;
                            spawn_unparented_related_object(
                                PatchouliObjectJellyfishPrincessChild,
                                lookup_orientation_cosine_quantized_abs(
                                    -params[SpawnParamHeading]) *
                                        60.0 * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                                        60.0 +
                                    position_y,
                                facing, 1, params, 3);
                        }
                        break;
                    }
                }
            }
            if (flag_0 == 1) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x += 0.2f;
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
            if (flag_0 == 0 && (owner_character->attack_state.health <= 0 ||
                                attack_state.collision_result != 0 || sequence_time >= 120)) {
                flag_0 = 1;
                float params[3];
                for (float index = 0.0f; index < 3.0f; index += 1.0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(60) + index * 90.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(5) + 3.0;
                    params[SpawnParamVariant] = 4.0f;
                    spawn_unparented_related_object(
                        PatchouliObjectJellyfishPrincessChild,
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 60.0 *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 60.0 +
                            position_y,
                        facing, 1, params, 3);
                }
            }
            if (flag_0 == 1) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x += 0.2f;
                scale_y = scale_x;
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                } else {
                    retire();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 2.0f)
                spawn_params[SpawnParamSpeed] = 2.0f;
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1000.0 ||
                position_y < -200.0) {
                retire();
                return;
            }
            break;
        }
        STEP_POSITION();
        if (advance_animation()) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    }
    case PatchouliStoryObjectSunshineReflector: {
        switch (sequence_index) {
        case 0:
            if (state_0 == 0) {
                rotation_y *= 0.8f;
                if (rotation_y <= 1.0f) {
                    rotation_y = 0.0f;
                    state_0 = 1;
                    float params[3];
                    if (spawn_params[SpawnParamSelector3] == 0.0f) {
                        params[SpawnParamHeading] = 0.0f;
                        params[SpawnParamSpeed] = 0.0f;
                        params[SpawnParamVariant] = 1.0f;
                        spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                        position_x, position_y, facing, -1, params,
                                                        3);
                    } else {
                        params[SpawnParamHeading] = 0.0f;
                        params[SpawnParamSpeed] = 0.0f;
                        params[SpawnParamVariant] = 2.0f;
                        spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                        position_x, position_y, facing, -1, params,
                                                        3);
                    }
                }
                if (owner_character->attack_state.health <= 0) {
                    state_0 = 1;
                    return;
                }
            }
            if (state_0 == 1) {
                draw_layer = 1;
                scale_x += 0.1f;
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
            if (state_0 == 0) {
                if (sequence_time >= 90 || owner_character->attack_state.health <= 0) {
                    float params[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                    position_x, position_y, facing, 1, params, 3);
                    params[SpawnParamVariant] = 9.0f;
                    for (int count = 0; count < 6; ++count) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(10) * 0.1f + 10.0;
                        spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                        position_x, position_y, facing, 1, params,
                                                        3);
                    }
                    owner_character->play_character_sound(62);
                    retire();
                    return;
                }
                if (attack_state.health < 0) {
                    float params[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                    position_x, position_y, facing, 1, params, 3);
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
                    params[SpawnParamVariant] = 7.0f;
                    double limit = count;
                    for (int index = 0; index < limit; ++index) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.1f + speed;
                        spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                        RANDOM_FLOAT(200) + position_x - 100.0,
                                                        RANDOM_FLOAT(200) + position_y - 100.0,
                                                        facing, 1, params, 3);
                    }
                    owner_character->play_character_sound(62);
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (state_0 == 0) {
                if (sequence_time >= 90) {
                    float params[3] = {0.0f, 0.0f, 5.0f};
                    spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                    position_x, position_y, facing, 1, params, 3);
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
                    params[SpawnParamVariant] = 8.0f;
                    double limit = count;
                    for (int index = 0; index < limit; ++index) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(50) * 0.1f + speed;
                        spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                        RANDOM_FLOAT(200) + position_x - 100.0,
                                                        RANDOM_FLOAT(200) + position_y - 100.0,
                                                        facing, 1, params, 3);
                    }
                    owner_character->play_character_sound(62);
                    retire();
                    return;
                }
                if (attack_state.health < 0 || owner_character->attack_state.health <= 0) {
                    float params[3] = {0.0f, 0.0f, 5.0f};
                    spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                    position_x, position_y, facing, 1, params, 3);
                    params[SpawnParamVariant] = 10.0f;
                    for (int count = 0; count < 6; ++count) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(10) + 10.0;
                        spawn_unparented_related_object(PatchouliStoryObjectSunshineReflector,
                                                        position_x, position_y, facing, 1, params,
                                                        3);
                    }
                    owner_character->play_character_sound(62);
                    retire();
                    return;
                }
            }
            break;
        case 3:
        case 5:
            scale_x += 0.1f;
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
            scale_x += 0.3f;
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
            if (state_0 <= 2) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (owner_character->attack_state.health <= 0) {
                    attack_state.remaining_hits = 0;
                    scale_x *= 3.0;
                    scale_y = 3.0 * scale_y;
                    state_0 = 3;
                    return;
                }
            }
            if (state_0 == 0) {
                spawn_params[SpawnParamSpeed] *= 0.9f;
                if (spawn_params[SpawnParamSpeed] <= 0.1f) {
                    spawn_params[SpawnParamSpeed] = 0.0f;
                    state_0 = 1;
                    return;
                }
            }
            if (state_0 == 1 && ++count_1 >= 10) {
                state_0 = 2;
                attack_state.remaining_hits = 1;
                turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                spawn_params[SpawnParamHeading] =
                    RANDOM_FLOAT(30) - 15.0 + spawn_params[SpawnParamHeading];
                rotation_z = spawn_params[SpawnParamHeading];
                growth_2 = 0.3f;
                return;
            }
            if (state_0 == 2) {
                spawn_params[SpawnParamSpeed] += 0.75;
                scale_x = growth_2 + scale_x;
                growth_2 = 0.9f * growth_2;
                scale_y *= 0.95f;
                if (scale_y < 0.25f)
                    scale_y = 0.25f;
                count_projectile_graze(1);
                if (attack_state.collision_result != 0) {
                    attack_state.remaining_hits = 0;
                    scale_x *= 3.0;
                    scale_y = 3.0 * scale_y;
                    state_0 = 3;
                    return;
                }
            }
            if (state_0 == 3) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                scale_x = 0.9f * scale_x;
                scale_y = scale_x;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                } else {
                    retire();
                    return;
                }
            }
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 960.0 ||
                position_y < -200.0f) {
                retire();
                return;
            }
            break;
        case 9:
        case 10: {
            spawn_params[SpawnParamSpeed] *= 0.95f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spin_0 + rotation_z;
            spin_0 *= 0.9f;
            scale_x *= 0.99f;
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
        STEP_POSITION();
        ADVANCE_OR_RETIRE();
        return;
    }
    case FighterObjectParticle: {
        update_ping_pong_motion_and_periodic_spawn();
        ADVANCE_OR_RETIRE();
        return;
    }
    case FighterObjectGuardBarrier: {
        rotation_z += 1.0;
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterStandingGuardLast) {
                if (owner_character->current_action < FighterAirGuard) {
                    position_x = (57 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 60.0;
                }
            }
            if (owner_character->current_action > FighterHitReactionLast) {
                if (owner_character->current_action < FighterCrouchingGuardFirst) {
                    position_x = (57 * facing) + owner_character->position_x;
                    position_y = owner_character->position_y + 94.0;
                }
            }
            if (owner_character->current_action == FighterAirGuard) {
                position_x = (57 * facing) + owner_character->position_x;
                position_y = owner_character->position_y + 100.0;
            }
            if (owner_character->current_action < FighterStandingGuardFirst ||
                owner_character->current_action > FighterAirGuard) {
                next_sequence_block();
                owner_character->guard_barrier_spawned = 0;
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
        ADVANCE_OR_RETIRE();
        return;
    }
    default:
        advance_animation();
        return;
    }
}
