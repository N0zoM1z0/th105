#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/RosterObjectPools.hpp"
// SakuyaObject::update_action (0x004E0D30).
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/SqrtFloat.hpp"
#include "engine/StrictFpMathPrimitives.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/collision/Collision.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/sakuya/SakuyaActions.hpp"
#include "characters/sakuya/SakuyaPlus.hpp"
#include "battle/animation/SecondaryAnimationRender.hpp"
#include <math.h>
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define BLOCKED_GRAZED_OR_CLASHED                                  \
    (attack_state.collision_result == CollisionGuardContact ||     \
     attack_state.collision_result == CollisionClashInterrupted || \
     attack_state.collision_result == CollisionGrazed ||           \
     attack_state.collision_result == CollisionClashResisted)
#define BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT                                  \
    (attack_state.collision_result == CollisionGuardContact ||              \
     attack_state.collision_result == CollisionClashInterrupted ||          \
     attack_state.collision_result == CollisionHitBelowReactionThreshold || \
     attack_state.collision_result == CollisionGrazed ||                    \
     attack_state.collision_result == CollisionClashResisted)

typedef char CheckSakuyaOwnerHealth[offsetof(Character, attack_state.health) == 0x174 ? 1 : -1];
typedef char CheckSakuyaOwnerGate[offsetof(Character, time_stop) == 0x48c ? 1 : -1];
typedef char CheckSakuyaOwnerScalarModifiers[offsetof(Character, skill_levels) == 0x604 ? 1 : -1];

} // namespace th105

__forceinline void SakuyaObject::advance_orbit()
{
    spawn_params[SpawnParamHeading] += 10.0;
    if (spawn_params[SpawnParamHeading] > 360.0f)
        spawn_params[SpawnParamHeading] -= 360.0;

    double facing_value = facing;
    position_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                     radius_0 * facing_value +
                 (facing_value * owner_character->velocity_x + owner_character->position_x);

    position_y =
        lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) * radius_0 * 0.25 +
        (owner_character->position_y + 125.0 + owner_character->velocity_y);

    if (spawn_params[SpawnParamHeading] >= 0.0f && spawn_params[SpawnParamHeading] <= 180.0f) {
        draw_layer = -1;
    } else {
        draw_layer = 1;
    }
}

namespace th105 {

static __forceinline void spawn_close_up_magic_child(SakuyaObject &object, const float (&params)[3])
{
    object.owner_character->spawn_owned_object_via_manager(SakuyaObjectCloseUpMagicChild,
                                                           object.position_x, object.position_y,
                                                           object.facing, -1, params, 3);
}

static __forceinline void spawn_night_mist_murderer_child(SakuyaObject &object,
                                                          const float (&params)[4])
{
    object.spawn_unparented_related_object(SakuyaObjectNightMistMurderer, object.position_x,
                                           object.position_y, object.facing, 1, params, 4);
}

static __forceinline void advance_fade_scale(SakuyaObject &object)
{
    double const delta = object.growth_0;
    object.scale_x = delta + object.scale_x;
    object.growth_0 -= 0.1f;
    if (object.growth_0 <= 0.02f)
        object.growth_0 = 0.02f;
}

// How often a knife may rebound before it flies off the stage.
enum KnifeBounceLimit { KnifeBounceLight = 1, KnifeBounceHeavy = 2 };

static unsigned char const knife_style_colors[KnifeStyleCount][3] = {
    {255, 255, 255}, {96, 160, 255}, {255, 88, 88}, {96, 255, 128}, {208, 120, 255}};

static void tint_knife(SakuyaObject &knife, int style)
{
    unsigned char const *const rgb = knife_style_colors[style];
    knife.color_red = rgb[0];
    knife.color_green = rgb[1];
    knife.color_blue = rgb[2];
    if (knife.secondary_renderer)
        knife.secondary_renderer->set_vertex_color(0xff000000u | rgb[0] << 16 | rgb[1] << 8 |
                                                   rgb[2]);
}

static void launch_knife(SakuyaObject &knife, float speed)
{
    knife.rotation_z = knife.spawn_params[SpawnParamHeading];
    knife.set_velocity_polar(knife.rotation_z, speed);
}

static float knife_speed(SakuyaObject const &knife)
{
    return sqrt(knife.velocity_x * knife.velocity_x + knife.velocity_y * knife.velocity_y);
}

static void turn_knife_to_opponent(SakuyaObject &knife, float max_step)
{
    float const speed = knife_speed(knife);
    knife.turn_heading_toward_related(0.0f, max_step, 90.0f);
    launch_knife(knife, speed);
}

// The heading follows a rebound, because most knives rebuild their velocity from it.
static void finish_knife_rebound(SakuyaObject &knife)
{
    ++knife.count_4;
    knife.rotation_z = -atan2_degrees(knife.velocity_y, knife.velocity_x);
    knife.spawn_params[SpawnParamHeading] = knife.rotation_z;
    knife.owner_character->play_character_sound(3);

    if (knife.state_3 == KnifeStyleSeeker)
        turn_knife_to_opponent(knife, 360.0f);
    if (knife.state_3 == KnifeStyleSplit && knife.count_4 == 1) {
        float const speed = knife_speed(knife);
        for (int side = -1; side <= 1; side += 2) {
            float params[3];
            params[SpawnParamHeading] = knife.rotation_z + side * 16.0f;
            params[SpawnParamSpeed] = speed;
            params[SpawnParamVariant] = knife.sequence_index;
            SakuyaObject *const piece =
                static_cast<SakuyaObject *>(static_cast<CharacterObject *>(
                    knife.spawn_unparented_related_object(knife.current_action, knife.position_x,
                                                          knife.position_y, knife.facing,
                                                          knife.draw_layer, params, 3)));
            piece->state_3 = KnifeStyleSilver;
            piece->count_4 = knife.count_4;
            launch_knife(*piece, speed);
        }
    }
}

static bool knife_can_hit(SakuyaObject const &knife)
{
    return knife.attack_state.collision_result == CollisionNone &&
           knife.attack_state.remaining_hits > 0;
}

// What the style does to a flying knife. False while it hangs in the air.
static bool apply_knife_style(SakuyaObject &knife)
{
    enum { HaltAt = 10, ReleaseAt = 34, CurveFrames = 45 };

    tint_knife(knife, knife.state_3);
    int const age = knife.count_2++;
    if (knife.state_3 == KnifeStyleCurve && age < CurveFrames)
        turn_knife_to_opponent(knife, 2.0f);
    if (knife.state_3 == KnifeStyleTimeLag && age >= HaltAt && age <= ReleaseAt) {
        if (age == HaltAt)
            knife.speed_2 = knife_speed(knife);
        knife.spawn_params[SpawnParamSpeed] = knife.speed_2;
        if (age < ReleaseAt) {
            knife.velocity_x = 0.0f;
            knife.velocity_y = 0.0f;
            knife.rotation_z += 45.0f;
            return false;
        }
        knife.turn_heading_toward_related(0.0f, 360.0f, 90.0f);
        launch_knife(knife, knife.speed_2);
        knife.owner_character->play_character_sound(1);
    }
    return true;
}

// Fly a knife in its style and rebound it from the screen edges and the ground.
static void bounce_knife(SakuyaObject &knife, int limit)
{
    if (!knife_can_hit(knife))
        return;
    bool const styled = knife.current_action <= SakuyaObjectShotCB ||
                        knife.current_action == SakuyaObjectMagicStarSword;
    if (styled && !apply_knife_style(knife))
        return;
    if (styled && knife.state_3 == KnifeStyleSeeker)
        ++limit;
    if (knife.count_4 >= limit)
        return;

    float const forward = knife.facing * knife.velocity_x;
    bool const at_wall =
        (forward > 0 && knife.position_x >= g_battle_camera.viewport_right) ||
        (forward < 0 && knife.position_x <= g_battle_camera.viewport_left);
    bool const at_floor_or_ceiling =
        (knife.velocity_y > 0 && knife.position_y >= g_battle_camera.viewport_top) ||
        (knife.velocity_y < 0 && knife.position_y <= stage_surface_height_at_x(&knife));
    if (at_wall)
        knife.velocity_x = -knife.velocity_x;
    if (at_floor_or_ceiling)
        knife.velocity_y = -knife.velocity_y;
    if (at_wall || at_floor_or_ceiling)
        finish_knife_rebound(knife);
}

} // namespace th105

void SakuyaObject::update_action()
{
    float *params;
    switch (current_action) {
    case SakuyaObjectShot6B:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index <= 2) {
            if (frame_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 2))
                DEACTIVATE_AND_RETURN();
            if (frame_index == 0) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                bounce_knife(*this, KnifeBounceLight);
            } else
                velocity_y -= 0.5;
            spawn_params[SpawnParamSpeed] += 0.5;
            if (frame_index < 2 && (attack_state.collision_result == CollisionGrazed ||
                                    attack_state.collision_result == CollisionGuardContact ||
                                    attack_state.collision_result == CollisionClashInterrupted ||
                                    attack_state.collision_result == CollisionClashResisted)) {
                owner_character->play_character_sound(3);
                set_sequence_frame(2);
                const double scale = 0.5 - RANDOM_FLOAT(30) * 0.01f;
                velocity_x = -velocity_x * scale;
                velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.1f) + 5.0;
            }
            if (frame_index == 2) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        }
        if (sequence_index == 3 || sequence_index == 7) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            if (parent_object->frame_index != 0)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
            tint_knife(*this, parent_object->state_3);
        }
        if (sequence_index >= 4 && sequence_index <= 6) {
            if (frame_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4))
                DEACTIVATE_AND_RETURN();
            if (frame_timer == 0 && frame_index == 0)
                replace_secondary_animation(994, 4.0f, 5, 2, RenderBlendAdditive);
            if (frame_index == 0)
                bounce_knife(*this, KnifeBounceLight);
            if (frame_index < 2 && (attack_state.collision_result == CollisionGuardContact ||
                                    attack_state.collision_result == CollisionClashInterrupted ||
                                    attack_state.collision_result == CollisionClashResisted)) {
                owner_character->play_character_sound(3);
                set_sequence_frame(2);
                release_secondary_animation_renderer();
                velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.1f) + 5.0;
            }
            if (frame_index == 2) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1000.0, -160.0f))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            --active;
        if (frame_timer == 0 && frame_index == 2)
            --active;
        return;
    case SakuyaObjectShotCA:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1:
        case 2: {
            if (frame_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 4))
                DEACTIVATE_AND_RETURN();
            if (frame_timer == 0 && frame_index == 0)
                replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
            if (frame_index < 2) {
                count_projectile_graze(10);
                if (BLOCKED_GRAZED_OR_CLASHED) {
                    attack_state.remaining_hits = 0;
                    set_sequence_frame(2);
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    release_secondary_animation_renderer();
                    velocity_x = -velocity_x * 0.5;
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.1f) + 5.0;
                    return;
                }
                if (frame_index == 0)
                    bounce_knife(*this, KnifeBounceHeavy);
            }
            if (frame_index == 2) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        } break;
        case 3: {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            if (parent_object->frame_index != 0)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
            tint_knife(*this, parent_object->state_3);
        } break;
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1000.0, -160.0f))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            --active;
        if (frame_timer == 0 && frame_index == 2)
            --active;
        return;
    case SakuyaObjectShot2C:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1:
        case 2: {
            if (frame_timer == 0 && frame_index == 0)
                replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
            if (frame_index <= 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5))
                DEACTIVATE_AND_RETURN();
            if (frame_index < 3) {
                count_projectile_graze(5);
                if (BLOCKED_GRAZED_OR_CLASHED) {
                    attack_state.remaining_hits = 0;
                    set_sequence_frame(4);
                    owner_character->play_character_sound(3);
                    release_secondary_animation_renderer();
                    velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.05f) + 5.0;
                }
                if (frame_index == 0 || frame_index == 2)
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                if (frame_index == 2)
                    bounce_knife(*this, KnifeBounceHeavy);
                if (frame_index == 1)
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed] * 0.05f);
            }
            if (frame_index == 4) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        } break;
        case 3: {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            if (parent_object->frame_index != 2)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
            tint_knife(*this, parent_object->state_3);
        } break;
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1000.0, -160.0f))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            --active;
        if (frame_timer == 0 && frame_index == 3)
            --active;
        if (sequence_index <= 2 && frame_timer == 0 && frame_index == 2) {
            replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
            float params[3] = {spawn_params[SpawnParamHeading], 0, 3};
            SPAWN_PARENTED(SakuyaObjectShot2C, -1, 3);
        }
        return;
    case SakuyaObjectShotCB:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        // The frame-index-1 update is shared; both alpha calls remain.
        switch (sequence_index) {
        case 0:
        case 1:
            if (frame_index == 0 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                DEACTIVATE_AND_RETURN();
            if (frame_timer == 0 && frame_index == 0)
                replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
            if (frame_index == 0) {
                if (BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT) {
                    release_secondary_animation_renderer();
                    set_sequence_frame(1);
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    velocity_x = -velocity_x;
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                    return;
                }
                if (knife_can_hit(*this))
                    apply_knife_style(*this);
                if (attack_state.remaining_hits <= 0) {
                    alpha_1 -= 20.0;
                    color_alpha = alpha_1;
                    if (alpha_1 < 0)
                        DEACTIVATE_AND_RETURN();
                    set_secondary_animation_alpha(alpha_1);
                } else if (sequence_index == 0 && velocity_y < 0 &&
                           position_y <= stage_surface_height_at_x(this)) {
                    velocity_y = -velocity_y;
                    attack_state.collision_result = 0;
                    next_sequence_block();
                    finish_knife_rebound(*this);
                }
            }
            if (frame_index == 1) {
                rotation_z += 30.0;
                velocity_y -= 0.5;
                if (position_y + velocity_y <= 0 && velocity_y < 0)
                    velocity_y = -velocity_y * 0.5;
                if (sequence_time >= 30) {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            }
            goto step_shot_cb;
        case 2:
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            tint_knife(*this, parent_object->state_3);
            if (!(parent_object->frame_index <= 0 &&
                  parent_object->attack_state.remaining_hits > 0)) {
                if (color_alpha < 20)
                    goto retire_inline;
                color_alpha -= 20;
            }
            goto step_shot_cb;
        case 3:
        case 4:
            if (frame_index == 0 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                DEACTIVATE_AND_RETURN();
            if (frame_timer == 0 && frame_index == 0)
                replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
            if (frame_index == 0) {
                if (BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT) {
                    release_secondary_animation_renderer();
                    next_sequence_frame();
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    velocity_x = -velocity_x;
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                    return;
                }
                if (knife_can_hit(*this))
                    apply_knife_style(*this);
                if (attack_state.remaining_hits <= 0) {
                    alpha_1 -= 20.0;
                    color_alpha = alpha_1;
                    if (alpha_1 < 0)
                        DEACTIVATE_AND_RETURN();
                    set_secondary_animation_alpha(alpha_1);
                } else if (sequence_index == 3) {
                    if (facing * velocity_x > 0 && position_x >= g_battle_camera.viewport_right) {
                        owner_character->play_character_sound(3);
                        velocity_x = -velocity_x;
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        finish_knife_rebound(*this);
                    }
                    if (facing * velocity_x < 0 && position_x <= g_battle_camera.viewport_left) {
                        owner_character->play_character_sound(3);
                        velocity_x = -velocity_x;
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        finish_knife_rebound(*this);
                    }
                }
            }
            if (frame_index == 1) {
                rotation_z += 30.0;
                velocity_y -= 0.5;
                if (position_y + velocity_y <= 0 && velocity_y < 0)
                    velocity_y = -velocity_y * 0.5;
                if (sequence_time >= 30) {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            }
            goto step_shot_cb;
        default:
            goto step_shot_cb;
        }
    step_shot_cb:
        STEP_POSITION();
        if (advance_animation()) {
        retire_inline:
            --active;
            return;
        }
        return;
    case 804: {
        if (attack_state.collision_result == CollisionClashOverpowered ||
            (owner_character->current_action > FighterLastBeforeHitReaction &&
             owner_character->current_action < FighterStandingGuardFirst && sequence_index == 0)) {
            --active;
            return;
        }

        if (AT_SEQUENCE_START(0)) {
            attack_state.remaining_hits = 1;
            work_short_0 = 0;
        }

        if (sequence_index == 0) {
            if (frame_index == 0) {
                rotation_z -= 30.0;
                spawn_params[SpawnParamSpeed] -= 2.5;
                if (spawn_params[SpawnParamSpeed] < 0)
                    spawn_params[SpawnParamSpeed] = 0;
            }
            if (frame_index == 1) {
                if (frame_timer == 0) {
                    replace_secondary_animation(994, 6.0f, 20, 1, RenderBlendAdditive);
                    turn_heading_toward_related(0, 180.0f, 100.0f);
                }
                spawn_params[SpawnParamSpeed] += 2.5;
                rotation_z = spawn_params[SpawnParamHeading];
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (attack_state.collision_result == CollisionGrazed) {
                    ++attack_state.remaining_hits;
                    attack_state.collision_result = 0;
                }
                if (attack_state.collision_result != 0) {
                    if (attack_state.remaining_hits > 0) {
                        attack_state.collision_result = 0;
                    } else {
                        next_sequence_block();
                        scale_y = scale_x = 2.0f;
                    }
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x += facing * velocity_x;
            position_y += velocity_y;
            if (frame_index == 1) {
                float params[3] = {spawn_params[SpawnParamHeading], 0, 2};
                owner_character->spawn_owned_object_via_manager(804, position_x, position_y, facing,
                                                                -1, params, 3);
            }
        }

        if (sequence_index == 1) {
            scale_x += 0.1f;
            scale_y *= 0.65f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            position_x += facing * velocity_x;
            position_y += velocity_y;
        }
        if (position_x > 1680.0 || position_x < -400.0 || position_y > 960.0 ||
            position_y < -120.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(1)) {
            --active;
        }
        if (AT_SEQUENCE_START(2)) {
            --active;
        }
        return;
    }
    case SakuyaObjectCloseUpMagicChild: {
        if (attack_state.collision_result == CollisionClashOverpowered ||
            (owner_character->current_action > FighterLastBeforeHitReaction &&
             owner_character->current_action < FighterStandingGuardFirst && frame_index < 2)) {
            --active;
            return;
        }
        if (AT_SEQUENCE_START(0)) {
            attack_state.remaining_hits = 1;
            pace_0 = 25;
            radius_1 = 0;
        }

        if (sequence_index == 0) {
            radius_1 += pace_0;
            pace_0 -= 5;
            if (pace_0 < 0)
                pace_0 = 0;

            Character *owner = owner_character;
            double cosine =
                lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]);
            position_x = cosine * radius_1 * facing + owner->position_x;
            double owner_y = owner->position_y;
            position_y =
                owner_y -
                lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) * radius_1 +
                130.0;

            if (owner_character->current_action == SakuyaSkillMagicStarSword &&
                owner_character->sequence_index == 2) {
                next_sequence_block();
                replace_secondary_animation(994, 6.0f, 10, 1, RenderBlendAdditive);
            }
            if (owner_character->current_action != SakuyaSkillMagicStarSword)
                select_sequence(2);

            float params[3] = {spawn_params[SpawnParamHeading], 0, 3};
            spawn_close_up_magic_child(*this, params);
        }

        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] += 1.0;
            position_x += facing * velocity_x;
            position_y += velocity_y;

            float params[3] = {spawn_params[SpawnParamHeading], 0, 3};
            spawn_close_up_magic_child(*this, params);
            if (attack_state.collision_result == CollisionGrazed) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result != 0) {
                if (attack_state.remaining_hits > 0) {
                    attack_state.collision_result = 0;
                } else {
                    next_sequence_block();
                }
            }
        }

        if (sequence_index == 2) {
            release_secondary_animation_renderer();
            if (color_alpha <= 10) {
                --active;
                return;
            }
            color_alpha -= 10;
        }
        if (position_x > 1380.0f || position_x < -100.0 || position_y > 960.0 ||
            position_y < -120.0) {
            --active;
            return;
        }
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(3)) {
            --active;
        }
        return;
    }
    case SakuyaObjectCloseUpMagic:
        if (sequence_index <= 1) {
            if (owner_character->current_action < FighterSkillActionFirst ||
                owner_character->current_action > SakuyaSkillCloseUpMagic + SkillAirborneStrong ||
                sequence_index > 2) {
                if (color_alpha > 20)
                    color_alpha -= 20;
                else
                    DEACTIVATE_AND_RETURN();
            } else {
                position_x = facing * owner_character->velocity_x + owner_character->position_x;
                position_y = owner_character->velocity_y + owner_character->position_y;
            }
            rotation_z += 10.0;
        }
        if (sequence_index == 2) {
            rotation_z -= 40.0;
            radius_0 += 15.0;
            if (radius_0 > spawn_params[SpawnParamRadius1])
                radius_0 = spawn_params[SpawnParamRadius1];
            if (owner_character->current_action < FighterSkillActionFirst ||
                owner_character->current_action > SakuyaSkillCloseUpMagic + SkillAirborneStrong ||
                owner_character->sequence_index > 2) {
                advance_orbit();
                if (color_alpha <= 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            } else {
                advance_orbit();
            }
        }
        if (sequence_index == 3) {
            rotation_z -= 20.0;
            radius_0 += 15.0;
            if (radius_0 > spawn_params[SpawnParamRadius1])
                radius_0 = spawn_params[SpawnParamRadius1];
            if (owner_character->current_action < FighterSkillActionFirst ||
                owner_character->current_action > SakuyaSkillCloseUpMagic + SkillAirborneStrong ||
                owner_character->sequence_index > 2) {
                advance_orbit();
                if (color_alpha <= 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            } else {
                advance_orbit();
            }
        }
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(1))
            --active;
        return;
    case SakuyaObjectBounceNoBounce:
        if (attack_state.collision_result == CollisionClashOverpowered || is_outside_wide())
            DEACTIVATE_AND_RETURN();
        if (sequence_index <= 2 && frame_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
            DEACTIVATE_AND_RETURN();
        if (sequence_index == 0 || sequence_index == 1 || sequence_index == 2) {
            if (frame_index == 0) {
                if (BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT) {
                    next_sequence_frame();
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    velocity_x = -velocity_x * 0.5;
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                    return;
                }
                if (attack_state.remaining_hits <= 0) {
                    alpha_1 -= 20.0;
                    color_alpha = alpha_1;
                    if (alpha_1 < 0)
                        DEACTIVATE_AND_RETURN();
                } else if (sequence_index < 2) {
                    if (facing * velocity_x > 0 && position_x >= g_battle_camera.viewport_right) {
                        velocity_x = -velocity_x;
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (facing * velocity_x < 0 && position_x <= g_battle_camera.viewport_left) {
                        velocity_x = -velocity_x;
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (velocity_y > 0 && position_y >= g_battle_camera.viewport_top) {
                        velocity_y = -velocity_y;
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                }
            }
            if (frame_index == 1) {
                rotation_z += 30.0;
                velocity_y -= 0.5;
                if (position_y + velocity_y <= 0 && velocity_y < 0)
                    velocity_y = -velocity_y * 0.5;
                if (sequence_time >= 30) {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            }
        }
        if (sequence_index == 3) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            if (parent_object->attack_state.remaining_hits <= 0) {
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaObjectMagicStarSword:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(0))
            replace_secondary_animation(994, 6.0f, 30, 2, RenderBlendAdditive);
        if (sequence_index == 0) {
            if (frame_index == 0) {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 2, 2))
                    DEACTIVATE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                count_projectile_graze(10);
                if (attack_state.collision_result == CollisionGuardContact ||
                    attack_state.collision_result == CollisionClashInterrupted ||
                    attack_state.collision_result == CollisionHitBelowReactionThreshold ||
                    attack_state.collision_result == CollisionClashResisted) {
                    release_secondary_animation_renderer();
                    next_sequence_frame();
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    velocity_x = -velocity_x * 0.25;
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                    return;
                }
                bounce_knife(*this, KnifeBounceHeavy);
            } else {
                velocity_y -= 0.35f;
                rotation_z -= 30.0;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        }
        if (sequence_index == 1) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            tint_knife(*this, parent_object->state_3);
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1680.0, -400.0, 1000.0, -160.0f))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(1))
            --active;
        return;
    case SakuyaObjectVanishingEverythingB:
        if (sequence_index <= 5) {
            velocity_y -= 0.1f;
            position_y += velocity_y;
            position_x += facing * velocity_x;
            if (random_0 < 5)
                rotation_z += step_3;
            if (random_0 > 4)
                rotation_z -= step_3;
            if (random_1 < 5)
                rotation_x += step_4;
            if (random_1 > 4)
                rotation_x -= step_4;
            if (random_2 < 5)
                rotation_y += step_4;
            if (random_2 > 4)
                rotation_y -= step_4;
            if (color_alpha <= 8)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 8;
        }
        if (sequence_index == 6 || sequence_index == 7) {
            velocity_x *= 0.9f;
            position_y += velocity_y;
            position_x += facing * velocity_x;
            if (frame_index > 0) {
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        }
        if (sequence_index == 8) {
            fade_0 -= 0.2f;
            if (fade_0 < 0.001f)
                fade_0 = 0.01f;
            double const delta = fade_0;
            scale_y = scale_x = delta + scale_x;
            if (sequence_time >= 5) {
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        }
        if (sequence_index == 9 || sequence_index == 10) {
            velocity_x *= 0.9f;
            position_y += velocity_y;
            position_x += facing * velocity_x;
            if (color_alpha <= 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaObjectPropellingSilver:
        switch (sequence_index) {
        case 0:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 2))
                DEACTIVATE_AND_RETURN();
            rotation_z += 20.0;
            if (frame_index <= 1) {
                params = spawn_params;
                radius_0 += params[SpawnParamGrowth1];
                params[SpawnParamGrowth1] -= 0.5;
                if (params[SpawnParamGrowth1] <= 0.1f)
                    params[SpawnParamGrowth1] = 0.1f;
                angle_1 += facing * 6;
                position_x = origin_x_0 + lookup_orientation_cosine_quantized_abs(
                                              angle_1 + spawn_params[SpawnParamHeading]) *
                                              radius_0;
                position_y = origin_y_1 + lookup_orientation_sine_quantized_abs(
                                              spawn_params[SpawnParamHeading] + angle_1) *
                                              radius_0;
                if (frame_index == 1) {
                    if (frame_timer == 0) {
                        float child[3] = {0, 0, 1};
                        spawn_parented_related_object(SakuyaObjectPropellingSilver, position_x,
                                                      position_y, facing, 1, child, 3);
                        child[SpawnParamSpin1] = -15;
                        child[SpawnParamVariant] = 4;
                        spawn_unparented_related_object(SakuyaObjectPropellingSilver, position_x,
                                                        position_y, facing, 1, child, 3);
                    }
                    if (BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT) {
                        set_sequence_frame(3);
                        owner_character->play_character_sound(3);
                        sequence_time = 0;
                        velocity_x = static_cast<unsigned>(selector_random_roll(16) - 8);
                        velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                        return;
                    }
                    if (attack_state.remaining_hits <= 0) {
                        set_sequence_frame(2);
                        return;
                    }
                }
            }
            if (frame_index == 2 || frame_index == 3) {
                if (frame_timer == 0 && frame_index == 2) {
                    velocity_x = static_cast<unsigned>(selector_random_roll(16) - 8);
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                }
                velocity_y -= 0.35f;
                rotation_z += 10.0;
                position_x += facing * velocity_x;
                position_y += velocity_y;
                if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    DEACTIVATE_AND_RETURN();
            }
            break;
        case 1:
            rotation_z -= 20.0;
            radius_0 += 15.0;
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            if (parent_object->frame_index != 1)
                DEACTIVATE_AND_RETURN();
            break;
        case 2:
            advance_fade_scale(*this);
            if (sequence_time <= 3)
                scale_y += 0.5;
            else
                scale_y *= 0.9f;
            if (sequence_time >= 5) {
                if (color_green >= 10) {
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 10)
                        color_alpha -= 10;
                    else
                        DEACTIVATE_AND_RETURN();
                }
            }
            break;
        case 3:
        case 4:
            advance_fade_scale(*this);
            scale_y = scale_x;
            rotation_z += spawn_params[SpawnParamSpin1];
            spawn_params[SpawnParamSpin1] *= 0.95f;
            if (sequence_time >= 5) {
                if (color_green >= 10) {
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 10)
                        color_alpha -= 10;
                    else
                        DEACTIVATE_AND_RETURN();
                }
            }
            break;
        }
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(1))
            --active;
        return;
    case SakuyaObjectSquareRicochet:
        if (attack_state.collision_result == CollisionClashOverpowered ||
            (sequence_index <= 2 && frame_index < 2 &&
             scatter_if_owner_hit(ScatterOnOwnerAirHit, 3, 5)))
            DEACTIVATE_AND_RETURN();
        if (sequence_index == 0 || sequence_index == 1 || sequence_index == 2) {
            if (frame_timer == 0 && frame_index == 0)
                replace_secondary_animation(994, 6.0f, 40, 2, RenderBlendAdditive);

            if (frame_index == 0) {
                if (count_projectile_graze(15))
                    attack_state.remaining_hits = 0;
                if (owner_character->skill_levels[SakuyaLevelSquareRicochet] <= 1 &&
                    attack_state.collision_result != 0) {
                    attack_state.remaining_hits = 0;
                }

                if (BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT && attack_state.remaining_hits <= 0) {
                    next_sequence_frame();
                    owner_character->play_character_sound(3);
                    release_secondary_animation_renderer();
                    sequence_time = 0;
                    velocity_x = -velocity_x;
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                    return;
                }

                if (attack_state.remaining_hits <= 0 ||
                    OUTSIDE_BOUNDS(1380.0f, -100.0, 900.0, -200.0)) {
                    alpha_1 -= 20.0;
                    color_alpha = alpha_1;
                    if (alpha_1 < 0)
                        DEACTIVATE_AND_RETURN();
                    set_secondary_animation_alpha(alpha_1);
                } else if (sequence_index <= 2 && attack_state.remaining_hits > 1) {
                    if (facing * velocity_x > 0 && position_x >= g_battle_camera.viewport_right) {
                        owner_character->play_character_sound(3);
                        velocity_x = -velocity_x;
                        if (attack_state.collision_result == 0)
                            --attack_state.remaining_hits;
                        attack_state.collision_result = 0;
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (facing * velocity_x < 0 && position_x <= g_battle_camera.viewport_left) {
                        owner_character->play_character_sound(3);
                        velocity_x = -velocity_x;
                        if (attack_state.collision_result == 0)
                            --attack_state.remaining_hits;
                        attack_state.collision_result = 0;
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (velocity_y > 0 && position_y >= g_battle_camera.viewport_top) {
                        owner_character->play_character_sound(3);
                        velocity_y = -velocity_y;
                        if (attack_state.collision_result == 0)
                            --attack_state.remaining_hits;
                        attack_state.collision_result = 0;
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (velocity_y < 0 && position_y <= g_battle_camera.viewport_bottom) {
                        owner_character->play_character_sound(3);
                        velocity_y = -velocity_y;
                        if (attack_state.collision_result == 0)
                            --attack_state.remaining_hits;
                        attack_state.collision_result = 0;
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                }
            }

            if (frame_index == 1) {
                rotation_z += 30.0;
                velocity_y -= 0.5;
                if (position_y + velocity_y <= 0 && velocity_y < 0)
                    velocity_y = -velocity_y * 0.5;
                if (sequence_time >= 30) {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            }
        }

        if (sequence_index == 3) {
            if (parent_object) {
                facing = parent_object->facing;
                position_x = facing * parent_object->velocity_x + parent_object->position_x;
                position_y = parent_object->velocity_y + parent_object->position_y;
                rotation_z = parent_object->rotation_z;
                if (parent_object->attack_state.remaining_hits <= 0) {
                    if (color_alpha < 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
                if (parent_object->frame_index > 0)
                    DEACTIVATE_AND_RETURN();
            } else {
                DEACTIVATE_AND_RETURN();
            }
        }
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaObjectRikenNoKen:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1:
        case 2: {
            if (frame_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 2, 5))
                DEACTIVATE_AND_RETURN();
            if (frame_timer == 0 && frame_index == 2) {
                replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
                float params[3] = {spawn_params[SpawnParamHeading], 0, 3};
                SPAWN_PARENTED(SakuyaObjectRikenNoKen, -1, 3);
            }
            if (frame_index < 3) {
                if (BLOCKED_GRAZED_OR_CLASHED) {
                    attack_state.remaining_hits = 0;
                    owner_character->play_character_sound(3);
                    set_sequence_frame(4);
                    release_secondary_animation_renderer();
                    velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.05f) + 5.0;
                }
                if (frame_index == 0 || frame_index == 2)
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                if (frame_index == 2)
                    bounce_knife(*this, KnifeBounceHeavy);
                if (frame_index == 1) {
                    velocity_x = 0;
                    velocity_y = 0;
                    if ((owner_character->current_action == SakuyaSkillRikenNoKen &&
                         owner_character->sequence_index == 0 &&
                         owner_character->frame_index == 8) ||
                        (owner_character->current_action == SakuyaSkillRikenNoKen + SkillStrong &&
                         owner_character->sequence_index == 0 &&
                         owner_character->frame_index == 8) ||
                        (owner_character->current_action == SakuyaSkillRikenNoKen + SkillAirborne &&
                         owner_character->sequence_index == 0 &&
                         owner_character->frame_index == 8) ||
                        (owner_character->current_action ==
                             SakuyaSkillRikenNoKen + SkillAirborneStrong &&
                         owner_character->sequence_index == 0 &&
                         owner_character->frame_index == 8)) {
                        next_sequence_frame();
                        return;
                    }
                }
            }
            if (frame_index == 4) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        } break;
        case 3: {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            if (parent_object->frame_index != 2)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
        } break;
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1000.0, -160.0f))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            --active;
        if (frame_timer == 0 && frame_index == 3)
            --active;
        return;
    case SakuyaObjectPerfectMaidA:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            if (frame_index < 2 && scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                DEACTIVATE_AND_RETURN();
            if (frame_index == 0)
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (frame_index == 1) {
                if (owner_character->time_stop <= 0) {
                    next_sequence_frame();
                    ignores_time_stop = 0;
                    replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
                    float params[3] = {spawn_params[SpawnParamHeading], 0, 1};
                    SPAWN_PARENTED(SakuyaObjectPerfectMaidA, -1, 3);
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], 0);
            }
            if (frame_index == 2) {
                if (BLOCKED_GRAZED_OR_CLASHED) {
                    attack_state.remaining_hits = 0;
                    set_sequence_frame(4);
                    owner_character->play_character_sound(3);
                    release_secondary_animation_renderer();
                    velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.05f) + 5.0;
                    return;
                }
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    release_secondary_animation_renderer();
                    return;
                }
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                bounce_knife(*this, KnifeBounceHeavy);
            }
            if (frame_index == 3) {
                velocity_x = 0;
                velocity_y = 0;
                if (sequence_time >= 20)
                    DEACTIVATE_AND_RETURN();
            }
            if (frame_index == 4) {
                rotation_z -= 5.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        } break;
        case 1: {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            if (parent_object->frame_index != 2)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
        } break;
        case 2: {
            scale_x -= 0.15f;
            if (scale_x < 1)
                scale_x = 1;
            scale_y = scale_x;
            if (sequence_time >= 20)
                DEACTIVATE_AND_RETURN();
        } break;
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1580.0f, -300.0f, 1200.0f, -300.0f))
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            DEACTIVATE_AND_RETURN();
        if (AT_SEQUENCE_START(1))
            DEACTIVATE_AND_RETURN();
        if (frame_timer == 0 && frame_index == 3)
            DEACTIVATE_AND_RETURN();
        return;
    case SakuyaObjectMelee:
        switch (sequence_index) {
        case 0: {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            if (owner_character->current_action != FighterAirAttack2A)
                DEACTIVATE_AND_RETURN();
        } break;
        case 1: {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
            if (owner_character->current_action != FighterAttack3A &&
                owner_character->current_action != FighterAirAttack8A)
                DEACTIVATE_AND_RETURN();
        } break;
        case 2: {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params = spawn_params;
            params[SpawnParamSpeed] -= 0.5;
            if (params[SpawnParamSpeed] < 0.5f)
                params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            rotation_z += spin_1;
            scale_y = scale_x = scale_x + 0.02f;
            if (sequence_time >= 0) {
                if (color_alpha <= 5)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 5;
            }
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
        } break;
        }
        if (owner_character->attack_state.hit_stop != 0)
            return;
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(1))
            --active;
        if (AT_SEQUENCE_START(2))
            --active;
        return;
    case SakuyaObjectKillingDoll:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index == 0) {
            spawn_params[SpawnParamSpeed] -= 2.0;
            if (spawn_params[SpawnParamSpeed] < 1) {
                spawn_params[SpawnParamSpeed] = 1;
                next_sequence_block();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            rotation_z += 40.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                next_sequence_block();
                const float heading =
                    -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                   facing * (attack_state.opponent->position_x - position_x));
                spawn_params[SpawnParamHeading] = heading;
                rotation_z = heading;

                float children[4] = {spawn_params[SpawnParamHeading], 0, 4, 0};
                spawn_parented_related_object(SakuyaObjectKillingDoll, position_x, position_y,
                                              facing, -1, children, 4);
                children[SpawnParamVariant] = 5;
                spawn_parented_related_object(SakuyaObjectKillingDoll, position_x, position_y,
                                              facing, -1, children, 4);
                spawn_params[SpawnParamSpeed] = 35.0f;
                return;
            }
        }
        if (sequence_index == 2) {
            spawn_params[SpawnParamSpeed] += 0.2f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            bounce_knife(*this, KnifeBounceHeavy);
            if (OUTSIDE_BOUNDS(1680.0, -400.0, 1300.0f, -360.0f))
                DEACTIVATE_AND_RETURN();
        }
        if (sequence_index == 4) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        if (sequence_index == 5) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            scale_x += 0.1f;
            scale_y *= 0.95f;
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    case Sakuya::ALTERNATING_STOP_SCREEN_EFFECT:
        rotation_z += 0.25;
        if (owner_character->alternating_time_stop_ticks <= 0 || flag_0 != 0)
            flag_0 = 1;
        else if (color_alpha < 220)
            color_alpha += 25;
        else
            color_alpha = 255;
        if (flag_0 == 1) {
            if (color_alpha > 10)
                color_alpha -= 10;
            else
                DEACTIVATE_AND_RETURN();
        }
        return;
    case SakuyaObjectInscribeRedSoul:
        if (sequence_index == 0) {
            scale_x += 0.1f;
            scale_y += 0.02f;
        }
        if (sequence_index == 1 &&
            ((owner_character->current_action > FighterLastBeforeHitReaction &&
              owner_character->current_action < FighterStandingGuardFirst) ||
             owner_character->current_action != SakuyaSpellInscribeRedSoul || sequence_time >= 15))
            DEACTIVATE_AND_RETURN();
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaObjectNightMistMurderer:
        if (attack_state.collision_result == CollisionClashOverpowered) {
            --active;
            return;
        }
        if (sequence_index == 0) {
            rotation_z += 40.0;
            spawn_params[SpawnParamSpeed] -= 1.0;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                --active;
                float params[4];
                params[SpawnParamSpeed] = 30;
                params[SpawnParamVariant] = 1;
                params[SpawnParamDuration3] = 90;
                owner_character->play_character_sound(13);

                float child_index = 0;
                do {
                    params[SpawnParamHeading] =
                        (spawn_params[SpawnParamHeading] + 15.0) - child_index * 15.0;
                    spawn_night_mist_murderer_child(*this, params);
                    child_index += 1.0;
                } while (child_index < 3.0f);

                params[SpawnParamVariant] = 6;
                spawn_night_mist_murderer_child(*this, params);
                params[SpawnParamVariant] = 7;
                spawn_night_mist_murderer_child(*this, params);
            }
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= spawn_params[SpawnParamDuration3]) {
                next_sequence_block();
                spawn_params[SpawnParamHeading] =
                    -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                   facing * (attack_state.opponent->position_x - position_x));
                spawn_params[SpawnParamSpeed] = 80.0f;
                rotation_z = spawn_params[SpawnParamHeading];
                return;
            }
        }
        if (sequence_index == 2) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            bounce_knife(*this, KnifeBounceHeavy);
            if (sequence_time >= 180)
                DEACTIVATE_AND_RETURN();
        }
        if (sequence_index == 4) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        if (sequence_index == 5) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            scale_x += 0.1f;
            scale_y *= 0.95f;
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        if (sequence_index == 6) {
            scale_y = scale_x = scale_x - 0.01f;
            if (color_alpha <= 20) {
                --active;
                return;
            }
            color_alpha -= 20;
            color_blue -= 20;
            color_green -= 20;
        }
        if (sequence_index == 7) {
            scale_y = scale_x = scale_x + 0.2f;
            if (color_alpha <= 30)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 30;
            color_blue -= 30;
            color_green -= 30;
        }
        STEP_POSITION();
        if (advance_animation()) {
            --active;
            return;
        }
        return;
    case Sakuya::CONTINUOUS_STOP_SCREEN_EFFECT:
        if (owner_character->continuous_time_stop_ticks <= 0 || flag_0 != 0) {
            flag_0 = 1;
        } else if (color_alpha < 220) {
            color_alpha += 25;
        } else {
            color_alpha = 255;
        }
        if (flag_0 == 1) {
            if (color_alpha > 10)
                color_alpha -= 10;
            else
                DEACTIVATE_AND_RETURN();
        }
        return;
    case SakuyaObjectSoulSculpture:
        if (sequence_index == 0) {
            scale_x += 0.5;
            scale_y += 0.02f;
        }
        if (sequence_index == 1) {
            scale_x += 0.5;
            scale_y *= 0.98f;
            spawn_params[SpawnParamSpeed] += 1.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= 120 || scale_y <= 0.1f)
                DEACTIVATE_AND_RETURN();
        }
        if (sequence_index == 2 &&
            ((owner_character->current_action > FighterLastBeforeHitReaction &&
              owner_character->current_action < FighterStandingGuardFirst) ||
             owner_character->current_action != SakuyaSpellSoulSculpture || sequence_time >= 40))
            DEACTIVATE_AND_RETURN();
        STEP_POSITION();
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(1))
            --active;
        return;
    case SakuyaObjectSilverBound:
        if (attack_state.collision_result == CollisionClashOverpowered || is_outside_wide())
            DEACTIVATE_AND_RETURN();
        if (sequence_index <= 2) {
            if (frame_index == 0) {
                if (BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT) {
                    next_sequence_frame();
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    velocity_x = -velocity_x * 0.5;
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                    return;
                }
                if (attack_state.remaining_hits <= 0) {
                    alpha_1 -= 20.0;
                    color_alpha = alpha_1;
                    if (alpha_1 < 0)
                        DEACTIVATE_AND_RETURN();
                } else if (sequence_index < 1) {
                    if (facing * velocity_x > 0 && position_x >= g_battle_camera.viewport_right) {
                        velocity_x = -velocity_x;
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (facing * velocity_x < 0 && position_x <= g_battle_camera.viewport_left) {
                        velocity_x = -velocity_x;
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (velocity_y > 0 && position_y >= g_battle_camera.viewport_top) {
                        velocity_y = -velocity_y;
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (velocity_y < 0 && position_y <= 0) {
                        velocity_y = -velocity_y;
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                }
            }
            if (frame_index == 1) {
                rotation_z += 30.0;
                velocity_y -= 0.5;
                if (position_y + velocity_y <= 0 && velocity_y < 0)
                    velocity_y = -velocity_y * 0.5;
                if (sequence_time >= 30) {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            }
        }
        if (sequence_index == 3) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            if (parent_object->attack_state.remaining_hits <= 0) {
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaObjectEternalMeek:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index == 0) {
            if (frame_index == 0) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                bounce_knife(*this, KnifeBounceHeavy);
            } else
                velocity_y -= 0.5;
            spawn_params[SpawnParamSpeed] += 0.5;
            if (frame_index < 2 &&
                (attack_state.collision_result == CollisionGrazed ||
                 attack_state.collision_result == CollisionGuardContact ||
                 attack_state.collision_result == CollisionClashInterrupted ||
                 attack_state.collision_result == CollisionHitBelowReactionThreshold)) {
                set_sequence_frame(2);
                velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.1f) + 5.0;
            }
            if (frame_index == 2) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        }
        if (sequence_index == 1) {
            if (frame_index == 0) {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                bounce_knife(*this, KnifeBounceHeavy);
            } else
                velocity_y -= 0.5;
            spawn_params[SpawnParamSpeed] += 0.5;
            if (frame_index < 2) {
                count_projectile_graze(0);
                if (attack_state.collision_result == CollisionGuardContact ||
                    attack_state.collision_result == CollisionClashInterrupted ||
                    attack_state.collision_result == CollisionHitBelowReactionThreshold) {
                    set_sequence_frame(2);
                    velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.1f) + 5.0;
                }
            }
            if (frame_index == 2) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            if (parent_object->frame_index != 0)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
        }
        STEP_POSITION();
        if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1000.0, -160.0f))
            DEACTIVATE_AND_RETURN();
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaObjectLuminesRicochet:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        if (sequence_index == 0) {
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0)
                replace_secondary_animation(994, 4.0f, 10, 2, RenderBlendAdditive);
            if (frame_index == 0) {
                if (facing * velocity_x > 0 && position_x >= g_battle_camera.viewport_right &&
                    sequence_time <= 150) {
                    float child[4] = {0, 0, 2, 0};
                    spawn_unparented_related_object(SakuyaObjectLuminesRicochet, 1280.0f,
                                                    position_y, facing, 1, child, 4);
                    owner_character->play_character_sound(7);
                    velocity_x = -velocity_x;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    rotation_z = -atan2_degrees(velocity_y, velocity_x);
                }
                if (facing * velocity_x < 0 && position_x <= g_battle_camera.viewport_left &&
                    sequence_time <= 150) {
                    float child[4] = {0, 0, 2, 0};
                    spawn_unparented_related_object(SakuyaObjectLuminesRicochet, 0, position_y,
                                                    facing, 1, child, 4);
                    owner_character->play_character_sound(7);
                    velocity_x = -velocity_x;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    rotation_z = -atan2_degrees(velocity_y, velocity_x);
                }
                if (velocity_y > 0 && position_y >= g_battle_camera.viewport_top &&
                    sequence_time <= 150) {
                    float child[4] = {0, 0, 2, 0};
                    spawn_unparented_related_object(SakuyaObjectLuminesRicochet, position_x,
                                                    position_y, facing, 1, child, 4);
                    owner_character->play_character_sound(7);
                    velocity_y = -velocity_y;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    rotation_z = -atan2_degrees(velocity_y, velocity_x);
                }
                if (velocity_y < 0 && position_y <= 0 && sequence_time <= 150) {
                    float child[4] = {0, 0, 2, 0};
                    spawn_unparented_related_object(SakuyaObjectLuminesRicochet, position_x,
                                                    position_y, facing, 1, child, 4);
                    owner_character->play_character_sound(7);
                    velocity_y = -velocity_y;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                    ++unread_short_0;
                    rotation_z = -atan2_degrees(velocity_y, velocity_x);
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1000.0, -160.0f))
                    DEACTIVATE_AND_RETURN();
            }
            if (frame_index == 1) {
                rotation_z += 30.0;
                velocity_y -= 0.5;
                if (position_y + velocity_y <= 0 && velocity_y < 0)
                    velocity_y = -velocity_y * 0.5;
                if (sequence_time >= 30) {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            }
        }
        if (sequence_index == 1) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        if (sequence_index == 2) {
            scale_y = scale_x = scale_x - 0.01f;
            if (color_alpha <= 20)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 20;
        }
        if (sequence_index == 3) {
            scale_y = scale_x = scale_x + 0.1f;
            if (color_alpha <= 30)
                DEACTIVATE_AND_RETURN();
            color_alpha -= 30;
        }
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaObjectStopwatch:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            rotation_z += 1.0;
            if (state_0 == 0) {
                scale_x += 0.05f;
                if (scale_x >= 1.0f) {
                    scale_x = 1;
                    scale_y = 1;
                    state_0 = 1;
                }
                scale_y = scale_x;
            }
            if (state_0 == 1) {
                ++count_1;
                if (count_1 >= 300)
                    state_0 = 2;
                float radius = scale_x * 90.0;
                double y_square =
                    square_float_value(attack_state.opponent->position_y + 100.0 - position_y);
                if (sqrt_float_value(
                        square_float_value(attack_state.opponent->position_x - position_x) +
                        y_square) < radius)
                    attack_state.opponent->attack_state.hit_stop = 2;
            }
            if (state_0 == 2) {
                scale_y = scale_x = scale_x - 0.025f;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 1)
                spawn_params[SpawnParamSpeed] = 1;
            STEP_POSITION();
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1000.0, -260.0f))
                DEACTIVATE_AND_RETURN();
            break;
        }
        case 1:
            rotation_z -= 2.0;
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x = parent_object->scale_x;
            scale_y = parent_object->scale_y;
            color_alpha = parent_object->color_alpha;
            break;
        case 2:
            rotation_z += 6.0;
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x = parent_object->scale_x;
            scale_y = parent_object->scale_y;
            color_alpha = parent_object->color_alpha;
            break;
        case 3:
            rotation_z += 1.0;
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                scale_x = parent_object->scale_x;
                scale_y = parent_object->scale_y;
                color_alpha = parent_object->color_alpha;
            } else
                DEACTIVATE_AND_RETURN();
            break;
        case 4:
            advance_fade_scale(*this);
            if (sequence_time <= 3)
                scale_y += 0.5;
            else
                scale_y *= 0.9f;
            if (sequence_time >= 5) {
                if (color_green >= 10) {
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 10)
                        color_alpha -= 10;
                    else
                        DEACTIVATE_AND_RETURN();
                }
            }
            break;
        case 5:
        case 6:
            advance_fade_scale(*this);
            scale_y = scale_x;
            rotation_z += spawn_params[SpawnParamSpin1];
            spawn_params[SpawnParamSpin1] *= 0.95f;
            if (sequence_time >= 5) {
                if (color_green >= 10) {
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 10)
                        color_alpha -= 10;
                    else
                        DEACTIVATE_AND_RETURN();
                }
            }
            break;
        }
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaStoryObjectSilverBound:
        if (attack_state.collision_result == CollisionClashOverpowered || is_outside_wide())
            DEACTIVATE_AND_RETURN();
        if (sequence_index <= 2) {
            if (frame_index == 0) {
                count_projectile_graze(3);
                if (owner_character->attack_state.health <= 0 ||
                    BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT) {
                    next_sequence_frame();
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    velocity_x = -velocity_x * 0.5;
                    velocity_y = RANDOM_FLOAT(40) * 0.1f + 6.0;
                    return;
                }
                if (attack_state.remaining_hits <= 0) {
                    alpha_1 -= 20.0;
                    color_alpha = alpha_1;
                    if (alpha_1 < 0)
                        DEACTIVATE_AND_RETURN();
                } else if (sequence_index == 0 ||
                           (sequence_index == 1 && (g_battle_difficulty == DifficultyLunatic ||
                                                    g_battle_difficulty == DifficultyHard))) {
                    if (facing * velocity_x > 0 && position_x >= g_battle_camera.viewport_right) {
                        velocity_x = -velocity_x;
                        if (sequence_index == 0) {
                            velocity_x *= 0.5;
                            velocity_y *= 0.5;
                        }
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (facing * velocity_x < 0 && position_x <= g_battle_camera.viewport_left) {
                        velocity_x = -velocity_x;
                        if (sequence_index == 0) {
                            velocity_x *= 0.5;
                            velocity_y *= 0.5;
                        }
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (velocity_y > 0 && position_y >= g_battle_camera.viewport_top) {
                        velocity_y = -velocity_y;
                        if (sequence_index == 0) {
                            velocity_x *= 0.5;
                            velocity_y *= 0.5;
                        }
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                    if (velocity_y < 0 && position_y <= 0) {
                        velocity_y = -velocity_y;
                        if (sequence_index == 0) {
                            velocity_x *= 0.5;
                            velocity_y *= 0.5;
                        }
                        owner_character->play_character_sound(3);
                        attack_state.collision_result = 0;
                        next_sequence_block();
                        rotation_z = -atan2_degrees(velocity_y, velocity_x);
                    }
                }
            }
            if (frame_index == 1) {
                rotation_z += 30.0;
                velocity_y -= 0.5;
                if (position_y + velocity_y <= 0 && velocity_y < 0)
                    velocity_y = -velocity_y * 0.5;
                if (sequence_time >= 30) {
                    if (color_alpha <= 20)
                        DEACTIVATE_AND_RETURN();
                    color_alpha -= 20;
                }
            }
        }
        if (sequence_index == 3) {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            rotation_z = parent_object->rotation_z;
            if (parent_object->attack_state.remaining_hits <= 0) {
                if (color_alpha < 20)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 20;
            }
            if (parent_object->frame_index > 0)
                DEACTIVATE_AND_RETURN();
        }
        STEP_POSITION();
        DEACTIVATE_AFTER_LAST_FRAME();
    case SakuyaStoryObjectStopwatch:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0: {
            rotation_z += 1.0;
            if (state_0 == 0) {
                scale_x += 0.05f;
                if (scale_x >= 1) {
                    scale_x = 1;
                    scale_y = 1;
                    state_0 = 1;
                }
                scale_y = scale_x;
            }
            if (state_0 == 1) {
                ++count_1;
                if (count_1 >= 600 || count_2 > 180)
                    state_0 = 2;
                float radius = scale_x * 90.0;
                double y_square =
                    square_float_value(attack_state.opponent->position_y + 100.0 - position_y);
                if (sqrt_float_value(
                        square_float_value(attack_state.opponent->position_x - position_x) +
                        y_square) < radius) {
                    ++count_2;
                    attack_state.opponent->attack_state.hit_stop = 2;
                }
            }
            if (state_0 == 2) {
                scale_y = scale_x = scale_x - 0.025f;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 1.5f)
                spawn_params[SpawnParamSpeed] = 1.5f;
            STEP_POSITION();
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1000.0, -260.0f))
                DEACTIVATE_AND_RETURN();
            break;
        }
        case 1:
            rotation_z -= 2.0;
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                scale_x = parent_object->scale_x;
                scale_y = parent_object->scale_y;
                color_alpha = parent_object->color_alpha;
            } else
                DEACTIVATE_AND_RETURN();
            break;
        case 2:
            rotation_z += 6.0;
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x = parent_object->scale_x;
            scale_y = parent_object->scale_y;
            color_alpha = parent_object->color_alpha;
            break;
        case 3:
            rotation_z += 1.0;
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x = parent_object->scale_x;
            scale_y = parent_object->scale_y;
            color_alpha = parent_object->color_alpha;
            break;
        case 4:
            advance_fade_scale(*this);
            scale_y = sequence_time <= 3 ? scale_y + 0.5 : scale_y * 0.9f;
            if (sequence_time >= 5) {
                if (color_green >= 10) {
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 10)
                        color_alpha -= 10;
                    else
                        DEACTIVATE_AND_RETURN();
                }
            }
            break;
        case 5:
        case 6:
            advance_fade_scale(*this);
            scale_y = scale_x;
            rotation_z += spawn_params[SpawnParamSpin1];
            spawn_params[SpawnParamSpin1] *= 0.95f;
            if (sequence_time >= 5) {
                if (color_green >= 10) {
                    color_green -= 10;
                    color_blue -= 10;
                } else {
                    color_green = 0;
                    color_blue = 0;
                    if (color_alpha >= 10)
                        color_alpha -= 10;
                    else
                        DEACTIVATE_AND_RETURN();
                }
            }
            break;
        case 7:
            if (frame_index < 2) {
                count_projectile_graze(10);
                if (owner_character->attack_state.health <= 0 || BLOCKED_GRAZED_OR_CLASHED) {
                    attack_state.remaining_hits = 0;
                    set_sequence_frame(2);
                    owner_character->play_character_sound(3);
                    sequence_time = 0;
                    velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.1f) + 5.0;
                    return;
                }
            }
            if (frame_index == 2) {
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
            STEP_POSITION();
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1000.0, -260.0f))
                DEACTIVATE_AND_RETURN();
            break;
        case 8:
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            if (parent_object->frame_index != 0)
                DEACTIVATE_AND_RETURN();
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            facing = parent_object->facing;
            break;
        }
        break;
    case Sakuya::TIME_STOP_KNIFE_VOLLEY:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1:
        case 2: {
            if (frame_index < 2) {
                switch (g_battle_difficulty) {
                case DifficultyHard:
                case DifficultyLunatic:
                    count_projectile_graze(0);
                    break;
                case DifficultyNormal:
                    count_projectile_graze(10);
                    break;
                case DifficultyEasy:
                    count_projectile_graze(1);
                    break;
                }
                if (owner_character->attack_state.health <= 0 || BLOCKED_GRAZED_OR_CLASHED) {
                    attack_state.remaining_hits = 0;
                    owner_character->play_character_sound(3);
                    set_sequence_frame(2);
                    release_secondary_animation_renderer();
                    velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.05f) + 5.0;
                }
                if (sequence_index == 0 || sequence_index == 1) {
                    if (frame_index == 0) {
                        if (owner_character->continuous_time_stop_ticks > 0) {
                            velocity_x = 0;
                            velocity_y = 0;
                            if (owner_character->continuous_time_stop_ticks > 30) {
                                rotation_z += spin_0;
                                attack_state.remaining_hits = 0;
                            }
                            if (owner_character->continuous_time_stop_ticks == 30) {
                                attack_state.remaining_hits = 1;
                                attack_state.collision_result = 0;
                                next_sequence_block();
                                turn_heading_toward_related(0, 360.0f, 100.0f);
                                spawn_params[SpawnParamHeading] =
                                    (RANDOM_FLOAT(30) - 15.0) + spawn_params[SpawnParamHeading];
                                rotation_z = spawn_params[SpawnParamHeading];
                                spawn_params[SpawnParamSpeed] = RANDOM_FLOAT(30) * 0.1f + 3.0;
                                return;
                            }
                        } else {
                            set_velocity_polar(spawn_params[SpawnParamHeading],
                                               spawn_params[SpawnParamSpeed] + boost_1);
                            boost_1 *= 0.85f;
                            rotation_z = spawn_params[SpawnParamHeading];
                        }
                    } else {
                        ignores_time_stop = 0;
                    }
                }
                if (sequence_index == 2) {
                    ignores_time_stop = 0;
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    rotation_z = spawn_params[SpawnParamHeading];
                }
            }
            if (frame_index == 2) {
                ignores_time_stop = 0;
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        } break;
        case 3: {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
            if (parent_object->frame_index > 1)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            facing = parent_object->facing;
        } break;
        }
        STEP_POSITION();
        if (position_x > 1780.0 || position_x < -500.0 || position_y > 1400.0f ||
            position_y < -560.0f)
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            --active;
        if (frame_timer == 0 && frame_index == 3)
            --active;
        return;
    case Sakuya::TIME_STOP_KNIFE_RING:
        if (attack_state.collision_result == CollisionClashOverpowered)
            DEACTIVATE_AND_RETURN();
        switch (sequence_index) {
        case 0:
        case 1:
        case 2: {
            if (frame_index < 2) {
                switch (sequence_index) {
                case 0:
                    count_projectile_graze(0);
                    break;
                case 1:
                    count_projectile_graze(0);
                    break;
                case 2:
                    count_projectile_graze(1);
                    break;
                }
                if (owner_character->attack_state.health <= 0 || BLOCKED_GRAZED_OR_CLASHED) {
                    attack_state.remaining_hits = 0;
                    owner_character->play_character_sound(3);
                    set_sequence_frame(2);
                    release_secondary_animation_renderer();
                    velocity_x = -velocity_x * (0.5 - RANDOM_FLOAT(30) * 0.01f);
                    velocity_y = static_cast<float>(RANDOM_FLOAT(30) * 0.05f) + 5.0;
                }
                if (sequence_index == 0 || sequence_index == 1) {
                    if (frame_index == 0) {
                        if (owner_character->continuous_time_stop_ticks > 0) {
                            attack_state.remaining_hits = 0;
                            // The ring enters its held sequence at the start of the stop.
                            if (owner_character->continuous_time_stop_ticks == 60) {
                                next_sequence_block();
                                return;
                            }
                            if (owner_character->continuous_time_stop_ticks == 1) {
                                attack_state.remaining_hits = 1;
                                attack_state.collision_result = 0;
                            }
                        }
                    } else {
                        ignores_time_stop = 0;
                    }
                }
                if (sequence_index == 2) {
                    ignores_time_stop = 0;
                    set_velocity_polar(spawn_params[SpawnParamHeading],
                                       spawn_params[SpawnParamSpeed]);
                    rotation_z = spawn_params[SpawnParamHeading];
                }
            }
            if (frame_index == 2) {
                ignores_time_stop = 0;
                rotation_z -= 30.0;
                velocity_y -= 0.5;
                if (color_alpha <= 10)
                    DEACTIVATE_AND_RETURN();
                color_alpha -= 10;
            }
        } break;
        case 3: {
            if (!parent_object)
                DEACTIVATE_AND_RETURN();
            facing = parent_object->facing;
            rotation_z = parent_object->rotation_z;
            if (parent_object->frame_index > 1)
                DEACTIVATE_AND_RETURN();
            position_x = facing * parent_object->velocity_x + parent_object->position_x;
            position_y = parent_object->velocity_y + parent_object->position_y;
            facing = parent_object->facing;
        } break;
        }
        if (owner_character->continuous_time_stop_ticks == 0)
            STEP_POSITION();
        if (position_x > 1780.0 || position_x < -500.0 || position_y > 1400.0f ||
            position_y < -560.0f)
            DEACTIVATE_AND_RETURN();
        if (advance_animation())
            --active;
        if (frame_timer == 0 && frame_index == 3)
            --active;
        return;
    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        DEACTIVATE_AFTER_LAST_FRAME();
    case FighterObjectGuardBarrier:
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterStandingGuardLast &&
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
        if (sequence_index == 1) {
            if (color_alpha >= 10) {
                color_alpha -= 10;
                DEACTIVATE_AFTER_LAST_FRAME();
            }
            DEACTIVATE_AND_RETURN();
        }
        break;
    case FighterObjectStoryCarrier:
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
            owner_character->position_x = position_x;
            if (position_x > 1480.0f || position_x < -200.0)
                DEACTIVATE_AND_RETURN();
            if (sequence_index >= 1)
                velocity_y -= acceleration_y;
            break;
        case 4: {
            velocity_y -= 0.35f;
            const double next_y = velocity_y + position_y;
            if (next_y <= stage_surface_height_at_x(this)) {
                owner_character->story_effect_phase_done = 1;
                position_y = stage_surface_height_at_x(this);
                velocity_x = 0;
                velocity_y = 0;
                acceleration_y = 0;
                select_sequence(5);
                return;
            }
            break;
        }
        case 6:
            if (owner_character->story_effect_resume_requested == 1) {
                next_sequence_block();
                facing = 1;
                return;
            }
            break;
        case 7:
        case 8:
            if (sequence_index >= 8)
                velocity_y -= acceleration_y;
            break;
        }
        position_x += facing * velocity_x;
        position_y += velocity_y;
        if (advance_animation())
            --active;
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.2f;
        }
        if (AT_SEQUENCE_START(8)) {
            velocity_x = 15.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.2f;
        }
        return;
    default:
        advance_animation();
        return;
    }
    DEACTIVATE_AFTER_LAST_FRAME();
}

namespace th105 {
#undef BLOCKED_GRAZED_OR_CLASHED
#undef BLOCKED_GRAZED_CLASHED_OR_WEAK_HIT
}
