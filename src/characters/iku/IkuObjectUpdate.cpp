// 0x00632C30: per-frame behaviour of each IkuObject action.
#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/SqrtFloat.hpp"
#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/iku/IkuActions.hpp"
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
#define COLORFADE(d)            \
    do {                        \
        if (color_alpha >= d) { \
            color_red -= d;     \
            color_green -= d;   \
            color_alpha -= d;   \
        } else {                \
            retire();           \
            return;             \
        }                       \
    } while (0)
#define WARMCOLOR(d)              \
    do {                          \
        if (color_green >= d) {   \
            color_green -= d;     \
            color_red -= d;       \
        } else {                  \
            color_green = 0;      \
            color_red = 0;        \
            FADE_OR_RETIRE(d, d); \
        }                         \
    } while (0)
} // namespace th105

void IkuObject::update_action()
{
    // Each packet is consumed by a real object request.
    float shot_c_params[3], shot_c_params_2[3], shot_c_params_3[3], shot_c_params_4[3],
        shot_2c_params[3], shot_2c_params_2[3], static_homing_bullet_params[3],
        static_homing_bullet_params_2[3], static_homing_bullet_params_3[3],
        static_homing_bullet_params_4[3], static_homing_bullet_params_5[3],
        static_homing_bullet_params_6[3], static_homing_bullet_params_7[3], hagoromo_wind_params[3],
        hagoromo_wind_params_2[3], hagoromo_wind_params_3[3], ryuujin_wrath_params[3],
        ryuujin_wrath_params_2[3], ryuujin_wrath_params_3[3], shot_c_params_5[3],
        shot_c_params_6[3], ryuujin_lightning_params[3], dragon_eye_params[3],
        dragon_eye_params_2[3], raiko_dan_params[3], raiko_dan_params_2[3], raiko_dan_params_3[3],
        kouryuu_breath_params[3], kouryuu_breath_params_2[3], thunder_fish_swarm_params[3],
        thunder_fish_swarm_params_2[3], thunder_fish_swarm_params_3[3],
        thunder_fish_swarm_params_4[3], thunder_fish_swarm_params_5[3], melee_ward_aura_params[3],
        hagoromo_water_b_params[3], thunder_thornfish_params[3], thunder_thornfish_params_2[3],
        ryuuguu_messenger_swarm_params[3], story_dragon_eyes_params[3],
        story_dragon_eyes_params_2[3], story_dragon_eyes_params_3[3], story_dragon_eyes_params_4[3],
        story_kaminari_home_params_2[3], story_kaminari_home_params_3[3],
        story_kaminari_home_params[3], story_kaminari_home_params_4[3],
        story_thunder_thornfish_params[3];
    switch (current_action) {
    case IkuObjectShotB:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (frame_timer > 180 || attack_state.collision_result != 0 || position_y <= 0.0) {
                rotation_z = RANDOM_FLOAT(360);
                next_sequence_block();
                velocity_y = velocity_x = 0;
                return;
            }
            break;
        case 1:
            SET_SCALE(scale_x + 0.05f);
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    case IkuObjectShotC:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 2.0f)
                spawn_params[SpawnParamSpeed] = 2;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (count_projectile_graze(15)) {
                rotation_z = RANDOM_FLOAT(360);
                select_sequence(2);
                velocity_y = velocity_x = 0;
                return;
            }
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++timer_0 >= 15) {
                attack_state.collision_result = 0;
                timer_0 = 0;
            }
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (sequence_time >= 60) {
                owner_character->dispatch_character_wave_handle(2);
                shot_c_params[1] = 15;
                shot_c_params[2] = 1;
                for (int angle = 0; angle < 360; angle += 90) {
                    shot_c_params[0] = angle + 45.0;
                    SPAWN_UNPARENTED_WITH(IkuObjectShotC, 1, shot_c_params);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 3)) {
                retire();
                return;
            }
            spawn_params[SpawnParamSpeed] -= 0.7f;
            if (spawn_params[SpawnParamSpeed] < 1.0f)
                spawn_params[SpawnParamSpeed] = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (sequence_time >= 60 || attack_state.remaining_hits <= 0) {
                rotation_z = RANDOM_FLOAT(360);
                select_sequence(2);
                velocity_y = velocity_x = 0;
                return;
            }
            break;
        case 2:
            SET_SCALE(scale_x + 0.05f);
            break;
        case 3:
            if (sequence_time % 10 == 0)
                spawn_params[SpawnParamHeading] = -spawn_params[SpawnParamHeading];
            count_projectile_graze(0);
            count_recoverable_clash(1);
            if (attack_state.collision_result == th105::CollisionClashInterrupted ||
                attack_state.collision_result == th105::CollisionClashResisted) {
                SET_PAYLOAD(shot_c_params_2, RANDOM_FLOAT(360), 0, 2);
                SPAWN_UNPARENTED_WITH(IkuObjectShotC, 1, shot_c_params_2);
                attack_state.collision_result = 0;
                {
                    retire();
                    return;
                }
            }
            if (attack_state.collision_result != 0) {
                SET_PAYLOAD(shot_c_params_3, RANDOM_FLOAT(360), 0, 2);
                SPAWN_UNPARENTED_WITH(IkuObjectShotC, 1, shot_c_params_3);
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 0;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            break;
        case 4:
            if (parent_object != 0) {
                position_x = RANDOM_FLOAT(40) + parent_object->position_x - 20.0;
                position_y = RANDOM_FLOAT(40) + parent_object->position_y - 20.0;
            } else {
                color_alpha = 0;
                opacity_0 -= 5;
                if (opacity_0 <= 0) {
                    opacity_0 = 0;
                    {
                        retire();
                        return;
                    }
                }
                set_secondary_animation_sampling(0, 1);
                set_secondary_animation_alpha(opacity_0);
            }
            break;
        case 5: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 4)) {
                retire();
                return;
            }
            count_projectile_graze(5);
            if (count_recoverable_clash(3)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0) {
                if (attack_state.remaining_hits <= 0) {
                    retire();
                    return;
                }
                if (++timer_0 >= 4) {
                    timer_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (sequence_time % 5 == 0) {
                SET_PAYLOAD(shot_c_params_4, -atan2_degrees(velocity_y, velocity_x), 0, 6);
                SPAWN_UNPARENTED_WITH(IkuObjectShotC, 1, shot_c_params_4);
            }
            if (velocity_y + position_y <= stage_surface_height_at_x(this) && velocity_y < 0.0)
                velocity_y *= -1.0;
            if (position_x > 1380.0f || position_x < -100.0 || position_y > 1280.0f) {
                retire();
                return;
            }
            break;
        }
        case 6:
            if (sequence_time >= 10) {
                attack_state.remaining_hits = 0;
                WARMCOLOR(10);
            }
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    case IkuObjectShot2C:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 5)) {
                retire();
                return;
            }
            if (position_y < stage_surface_height_at_x(this)) {
                next_sequence_block();
                return;
            }
            rotation_z += 38.0;
            count_projectile_graze(0);
            if (sequence_time >= 90) {
                attack_state.remaining_hits = 0;
                next_sequence_block();
                return;
            }
            if (attack_state.collision_result != 0) {
                if (attack_state.remaining_hits <= 0) {
                    next_sequence_block();
                    return;
                }
                if (++count_1 > 5) {
                    attack_state.collision_result = 0;
                    count_1 = 0;
                }
            }
            if (sequence_time % 20 == 0) {
                if (position_y - stage_surface_height_at_x(this) <= 200.0) {
                    for (int angle = 0; angle < 360; angle += 60) {
                        shot_2c_params[0] = angle + 30.0 + RANDOM_FLOAT(30);
                        shot_2c_params[1] = 20;
                        shot_2c_params[2] = 2;
                        if (shot_2c_params[0] >= 0.0 && shot_2c_params[0] <= 180.0f) {
                            spawn_unparented_related_object(IkuObjectShot2C, position_x,
                                                            stage_surface_height_at_x(this), facing,
                                                            1, shot_2c_params, 3);
                        } else {
                            spawn_unparented_related_object(IkuObjectShot2C, position_x,
                                                            stage_surface_height_at_x(this), facing,
                                                            -1, shot_2c_params, 3);
                        }
                    }
                }
            }
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] <= 3.0f)
                spawn_params[SpawnParamSpeed] = 3;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        }
        case 1:
            rotation_z += 38.0;
            SET_SCALE(scale_x * 0.85f);
            FADE_OR_RETIRE(7, 7);
            STEP_POSITION();
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            rotation_z += spin_1;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 0)
                FADEGT(5, 5);
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            break;
        case 3:
            rotation_z -= 25.0;
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->sequence_index != 0) {
                    SET_SCALE(scale_x - 0.02f);
                    FADEGT(10, 10);
                } else if (sequence_time % 10 == 0) {
                    SET_PAYLOAD(shot_2c_params_2, rotation_x, 0, 4);
                    SPAWN_UNPARENTED_WITH(IkuObjectShot2C, 1, shot_2c_params_2);
                }
            } else {
                FADEGT(10, 10);
            }
            break;
        case 4:
            rotation_z -= 25.0;
            SET_SCALE(scale_x + 0.05f);
            velocity_x *= 0.95f;
            FADEGT(10, 10);
            STEP_POSITION();
            break;
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            rotation_z += spin_1;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 0)
                FADEGT(5, 5);
            position_x += facing * velocity_x * 0.25;
            position_y += velocity_y;
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectRyuugyoStrike:
        if (attack_state.collision_result == th105::CollisionClashOverpowered ||
            (owner_character->current_action != IkuSkillRyuugyoStrike &&
             owner_character->current_action != IkuSkillRyuugyoStrike + SkillStrong)) {
            retire();
            return;
        }
        position_relative_to_owner_offsets(130, 125);
        if (sequence_index == 1 && owner_character->frame_index >= 12) {
            select_sequence(2);
            return;
        }
        if (owner_character->attack_state.hit_stop > 0 && sequence_index <= 1)
            return;
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectHagoromoWaterA:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            angle_0 += 3.0;
            if (angle_0 >= 90.0f)
                angle_0 = 90;
            double wave = lookup_orientation_sine_quantized_abs(angle_0);
            SET_SCALE(wave + wave);
            if (sequence_time >= 5)
                FADE_OR_RETIRE(15, 15);
        } break;
        case 1: {
            if (owner_character->current_action != IkuSkillHagoromoWater &&
                owner_character->current_action != IkuSkillHagoromoWater + SkillStrong) {
                retire();
                return;
            }
            position_relative_to_owner_offsets(0, 0);
        } break;
        }
        if (owner_character->attack_state.hit_stop == 0 && advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    case IkuObjectRyuugyoWrath:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst) {
                for (int n = 0; n < 30; ++n) {
                    emit_effect(CommonEffectSmallOrb,
                                (static_cast<unsigned>(selector_random_roll(30) - 15)) + position_x,
                                facing * n * 30 + position_y + RANDOM_FLOAT(15), facing, 1);
                }
                {
                    retire();
                    return;
                }
            }
            position_y -= 160.0;
            if (position_y < stage_surface_height_at_x(this))
                position_y = stage_surface_height_at_x(this);
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_0 >= 10) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time >= 30) {
                scale_x *= 0.95f;
                if (sequence_time >= 25)
                    FADE_OR_RETIRE(15, 15);
            }
            break;
        }
        case 1:
            if (owner_character->current_action != IkuSkillRyuugyoWrath) {
                retire();
                return;
            }
            offset_0 -= 120.0;
            if (offset_0 < 0.0)
                offset_0 = 0;
            position_y = owner_character->position_y + 320.0 + offset_0;
            position_x = owner_character->position_x;
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_0 >= 10) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time >= 20) {
                scale_x *= 0.95f;
                if (sequence_time >= 25)
                    FADE_OR_RETIRE(15, 15);
            }
            break;
        case 2:
            if (owner_character->current_action != IkuSkillRyuugyoWrath) {
                retire();
                return;
            }
            position_y = owner_character->position_y;
            position_x = owner_character->position_x;
            count_projectile_graze(0);
            count_recoverable_clash(5);
            if (sequence_time >= 20)
                COLORFADE(15);
            break;
        case 3:
            if (owner_character->current_action != IkuSkillRyuugyoWrath) {
                retire();
                return;
            }
            position_y = owner_character->position_y;
            position_x = owner_character->position_x;
            if (sequence_time >= 20)
                COLORFADE(15);
            break;
        case 4:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.2f;
            SET_SCALE(scale_x * 0.99f);
            if (sequence_time >= 12)
                FADEGT(5, 5);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectStaticHomingBullet:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (owner_character->current_action != IkuSkillStaticHomingBullet &&
                owner_character->current_action != IkuSkillStaticHomingBullet + SkillStrong &&
                owner_character->current_action != IkuSkillStaticHomingBullet + SkillAirborne &&
                owner_character->current_action != IkuSkillStaticHomingBullet + SkillAirborneStrong)
                flag_0 = 1;
            count_projectile_graze(0);
            count_recoverable_clash(3);
            if (sequence_time % 5 == 0) {
                SET_PAYLOAD(static_homing_bullet_params, spawn_params[SpawnParamHeading], 0, 2);
                SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1, static_homing_bullet_params);
            }
            if (sequence_time % 2 == 0) {
                SET_PAYLOAD(static_homing_bullet_params_2, RANDOM_FLOAT(360),
                            RANDOM_FLOAT(10) + 2.0, 4);
                SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                      static_homing_bullet_params_2);
            }
            if (sequence_time >= 25 && owner_character->button_held != 0 && flag_0 == 0) {
                attack_state.remaining_hits = 0;
                attack_state.collision_result = 0;
                select_sequence(3);
                velocity_y = velocity_x = 0;
                return;
            }
            if (sequence_time >= 180) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        }
        case 1:
            SET_SCALE(scale_x + 0.01f);
            break;
        case 2:
            if (sequence_time >= 20)
                WARMCOLOR(10);
            break;
        case 3:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5) ||
                sequence_time >= 180) {
                retire();
                return;
            }
            count_projectile_graze(0);
            count_recoverable_clash(3);
            if (sequence_time <= 10) {
                attack_state.remaining_hits = 0;
                if (owner_character->skill_levels[IkuLevelStaticHomingBullet] >= 4)
                    sequence_time = 10;
                if (sequence_time == 10) {
                    spawn_params[SpawnParamHeading] =
                        -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                       facing * (attack_state.opponent->position_x - position_x));
                    attack_state.remaining_hits = 1;
                    SET_PAYLOAD(static_homing_bullet_params_3, RANDOM_FLOAT(360), 0, 1);
                    SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                          static_homing_bullet_params_3);
                    if (owner_character->skill_levels[IkuLevelStaticHomingBullet] >= 4) {
                        SET_PAYLOAD(static_homing_bullet_params_3,
                                    spawn_params[SpawnParamHeading] + 20.0,
                                    spawn_params[SpawnParamSpeed], 5);
                        SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                              static_homing_bullet_params_3);
                        SET_PAYLOAD(static_homing_bullet_params_3,
                                    spawn_params[SpawnParamHeading] - 20.0,
                                    spawn_params[SpawnParamSpeed], 5);
                        SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                              static_homing_bullet_params_3);
                    }
                }
            } else {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time % 5 == 0) {
                    SET_PAYLOAD(static_homing_bullet_params_4, spawn_params[SpawnParamHeading], 0,
                                2);
                    SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                          static_homing_bullet_params_4);
                }
                if (sequence_time % 2 == 0) {
                    SET_PAYLOAD(static_homing_bullet_params_5, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(10) + 2.0, 4);
                    SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                          static_homing_bullet_params_5);
                }
            }
            STEP_POSITION();
            break;
        case 4:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_x += 0.1f;
            scale_y *= 0.9f;
            if (sequence_time >= 25) {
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
            break;
        case 5:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 1, 2)) {
                retire();
                return;
            }
            if (sequence_time >= 180) {
                retire();
                return;
            }
            count_projectile_graze(0);
            count_recoverable_clash(1);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time % 5 == 0) {
                SET_PAYLOAD(static_homing_bullet_params_6, spawn_params[SpawnParamHeading], 0, 2);
                SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                      static_homing_bullet_params_6);
            }
            if (sequence_time % 10 == 0) {
                SET_PAYLOAD(static_homing_bullet_params_7, RANDOM_FLOAT(360),
                            RANDOM_FLOAT(10) + 2.0, 4);
                SPAWN_UNPARENTED_WITH(IkuObjectStaticHomingBullet, 1,
                                      static_homing_bullet_params_7);
            }
            STEP_POSITION();
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    case IkuObjectHagoromoWaterB:
        switch (sequence_index) {
        case 0:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (owner_character->current_action != IkuSkillRyuujinStrike) {
                retire();
                return;
            }
            if ((owner_character->sequence_index == 0 && owner_character->frame_index >= 13) ||
                (owner_character->sequence_index == 1 && owner_character->frame_index >= 7)) {
                flag_1 = 1;
                attack_state.remaining_hits = 0;
            } else {
                position_relative_to_owner_offsets(150, 120);
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_0 >= 6) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (flag_1 == 1) {
                SET_SCALE(scale_x * 0.85f);
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_red -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (owner_character->current_action != IkuSkillRyuujinStrike) {
                retire();
                return;
            }
            if ((owner_character->sequence_index == 1 && owner_character->frame_index >= 13) ||
                (owner_character->sequence_index == 1 && owner_character->frame_index >= 7)) {
                flag_1 = 1;
                attack_state.remaining_hits = 0;
            } else {
                position_relative_to_owner_offsets(150, 120);
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_0 >= 6) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (flag_1 == 1) {
                SET_SCALE(scale_x * 0.85f);
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_red -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            rotation_z += spin_1;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 0)
                FADEGT(5, 5);
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            break;
        case 3:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (owner_character->current_action != IkuSkillRyuujinStrike + SkillStrong) {
                retire();
                return;
            }
            if ((owner_character->sequence_index == 0 && owner_character->frame_index >= 13) ||
                (owner_character->sequence_index == 1 && owner_character->frame_index >= 7)) {
                flag_1 = 1;
                attack_state.remaining_hits = 0;
            } else {
                position_relative_to_owner_offsets(150, 195);
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_0 >= 6) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (flag_1 == 1) {
                SET_SCALE(scale_x * 0.85f);
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_red -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (owner_character->current_action != IkuSkillRyuujinStrike + SkillStrong) {
                retire();
                return;
            }
            if ((owner_character->sequence_index == 1 && owner_character->frame_index >= 13) ||
                (owner_character->sequence_index == 1 && owner_character->frame_index >= 7)) {
                flag_1 = 1;
                attack_state.remaining_hits = 0;
            } else {
                position_relative_to_owner_offsets(150, 195);
                count_projectile_graze(0);
                if (attack_state.collision_result != 0 && ++count_0 >= 6) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (flag_1 == 1) {
                SET_SCALE(scale_x * 0.85f);
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_red -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    case IkuObjectHagoromoWind:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
        case 6: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (position_y < stage_surface_height_at_x(this)) {
                select_sequence(1);
                return;
            }
            rotation_z += 38.0;
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 ||
                sequence_time >= (owner_character->skill_levels[IkuLevelHagoromoWind] + 6) * 10) {
                for (int angle = 0; angle < 360; angle += 60) {
                    SET_PAYLOAD(hagoromo_wind_params, angle + 30.0 + RANDOM_FLOAT(30), 20, 2);
                    if (hagoromo_wind_params[0] >= 0.0 && hagoromo_wind_params[0] <= 180.0f) {
                        SPAWN_UNPARENTED_WITH(IkuObjectHagoromoWind, 1, hagoromo_wind_params);
                    } else {
                        SPAWN_UNPARENTED_WITH(IkuObjectHagoromoWind, -1, hagoromo_wind_params);
                    }
                }
                select_sequence(1);
                return;
            }
            if (sequence_time % 20 == 0) {
                if (position_y - stage_surface_height_at_x(this) <= 200.0) {
                    for (int angle = 0; angle < 360; angle += 60) {
                        SET_PAYLOAD(hagoromo_wind_params_2, angle + 30.0 + RANDOM_FLOAT(30), 20, 2);
                        if (hagoromo_wind_params_2[0] >= 0.0 &&
                            hagoromo_wind_params_2[0] <= 180.0f) {
                            spawn_unparented_related_object(IkuObjectHagoromoWind, position_x,
                                                            stage_surface_height_at_x(this), facing,
                                                            1, hagoromo_wind_params_2, 3);
                        } else {
                            spawn_unparented_related_object(IkuObjectHagoromoWind, position_x,
                                                            stage_surface_height_at_x(this), facing,
                                                            -1, hagoromo_wind_params_2, 3);
                        }
                    }
                }
            }
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] <= 1.5f)
                spawn_params[SpawnParamSpeed] = 1.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        }
        case 1:
            rotation_z += 38.0;
            SET_SCALE(scale_x * 0.85f);
            FADE_OR_RETIRE(7, 7);
            STEP_POSITION();
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            rotation_z += spin_1;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 0)
                FADEGT(5, 5);
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            break;
        case 3:
            rotation_z -= 25.0;
            if (parent_object) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->sequence_index == 0 || parent_object->sequence_index == 6) {
                    if (sequence_time % 10 == 0) {
                        SET_PAYLOAD(hagoromo_wind_params_3, rotation_z, 0, 4);
                        SPAWN_UNPARENTED_WITH(IkuObjectHagoromoWind, 1, hagoromo_wind_params_3);
                    }
                    break;
                }
                SET_SCALE(scale_x - 0.02f);
            }
            FADEGT(10, 10);
            break;
        case 4:
            rotation_z -= 25.0;
            SET_SCALE(scale_x + 0.05f);
            velocity_x *= 0.95f;
            FADEGT(10, 10);
            STEP_POSITION();
            break;
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            rotation_z += spin_1;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 0)
                FADEGT(5, 5);
            position_x += facing * velocity_x * 0.25;
            position_y += velocity_y;
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectRyuujinWrath:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            SET_SCALE(scale_x * 0.9f);
            if (sequence_time >= 10) {
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_red -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            scale_x *= 0.99f;
            scale_y -= 0.001f;
            count_projectile_graze(0);
            count_recoverable_clash(0);
            growth_0 *= 0.95f;
            if (growth_0 <= 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 10) {
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_red -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3: {
            double scale = scale_x;
            SET_SCALE(scale + growth_0);
        }
            growth_0 *= 0.85f;
            if (growth_0 <= 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 3) {
                if (color_alpha >= 25) {
                    color_alpha -= 25;
                    color_green -= 25;
                    color_red -= 25;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.2f;
            SET_SCALE(scale_x * 0.99f);
            if (sequence_time >= 12)
                FADEGT(5, 5);
            break;
        case 5:
            velocity_y = 6;
            position_y += 6.0;
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0))
                flag_0 = 1;
            scale_x *= 0.95f;
            scale_y += 0.5;
            if (scale_x <= 0.01f && flag_0 == 0) {
                SET_PAYLOAD(ryuujin_wrath_params, 0, spawn_params[SpawnParamSpeed], 8);
                SPAWN_UNPARENTED_WITH(IkuObjectRyuujinWrath, 1, ryuujin_wrath_params);
                {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            position_y *= 0.85f;
            scale_x *= 0.99f;
            scale_y *= 0.95f;
            if (sequence_time >= 45) {
                retire();
                SET_PAYLOAD(ryuujin_wrath_params_2, 0, 0, 2);
                spawn_unparented_related_object(IkuObjectRyuujinWrath, position_x, 0, facing, 1,
                                                ryuujin_wrath_params_2, 3);
                ryuujin_wrath_params_2[2] = 3;
                spawn_unparented_related_object(IkuObjectRyuujinWrath, position_x, 0, facing, -1,
                                                ryuujin_wrath_params_2, 3);
                ryuujin_wrath_params_2[2] = 7;
                spawn_unparented_related_object(IkuObjectRyuujinWrath, position_x, 0, facing, 1,
                                                ryuujin_wrath_params_2, 3);
                for (int angle = 0; angle < 360; angle += 45) {
                    SET_PAYLOAD(ryuujin_wrath_params_2, angle + 22.5 + growth_0, 30, 4);
                    if (ryuujin_wrath_params_2[0] >= 0.0 && ryuujin_wrath_params_2[0] <= 180.0f) {
                        SPAWN_UNPARENTED_WITH(IkuObjectRyuujinWrath, 1, ryuujin_wrath_params_2);
                    } else {
                        SPAWN_UNPARENTED_WITH(IkuObjectRyuujinWrath, -1, ryuujin_wrath_params_2);
                    }
                }
                owner_character->dispatch_character_wave_handle(13);
                return;
            }
            break;
        case 7:
            if (sequence_time % 4 == 0)
                rotation_z = RANDOM_FLOAT(360);
            SET_SCALE(scale_x * 0.95f);
            growth_0 *= 0.95f;
            if (growth_0 <= 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 10) {
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_red -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 8:
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0) ||
                attack_state.opponent->attack_state.health <= 0) {
                retire();
                return;
            }
            if (sequence_time >= owner_character->skill_levels[IkuLevelRyuujinWrath] * 40 + 180 ||
                (owner_character->input_b == 0 && spawn_params[SpawnParamSpeed] == 0.0) ||
                (owner_character->input_c == 0 && spawn_params[SpawnParamSpeed] == 1.0)) {
                SET_PAYLOAD(ryuujin_wrath_params_3, 0, 0, 6);
                if (spawn_params[SpawnParamSpeed] == 0.0) {
                    spawn_unparented_related_object(IkuObjectRyuujinWrath,
                                                    attack_state.opponent->position_x, 640, facing,
                                                    1, ryuujin_wrath_params_3, 3);
                } else {
                    spawn_unparented_related_object(IkuObjectRyuujinWrath,
                                                    owner_character->position_x, 640, facing, 1,
                                                    ryuujin_wrath_params_3, 3);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 9:
            if (color_alpha <= 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (parent_object == 0) {
                retire();
                return;
            }
            SET_SCALE(scale_x + 0.02f);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectRyuujinLightning:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (sequence_time == 12) {
                turn_heading_toward_related(0, 360, 100);
                if (owner_character->skill_levels[IkuLevelRyuujinLightning] <= 1) {
                    if (spawn_params[SpawnParamHeading] > 30.0)
                        spawn_params[SpawnParamHeading] = 30;
                    if (spawn_params[SpawnParamHeading] < -30.0)
                        spawn_params[SpawnParamHeading] = -30;
                } else if (owner_character->skill_levels[IkuLevelRyuujinLightning] <= 3) {
                    if (spawn_params[SpawnParamHeading] > 45.0f)
                        spawn_params[SpawnParamHeading] = 45;
                    if (spawn_params[SpawnParamHeading] < -45.0f)
                        spawn_params[SpawnParamHeading] = -45;
                } else {
                    if (spawn_params[SpawnParamHeading] > 60.0)
                        spawn_params[SpawnParamHeading] = 60;
                    if (spawn_params[SpawnParamHeading] < -60.0)
                        spawn_params[SpawnParamHeading] = -60;
                }
                spawn_params[SpawnParamSpeed] = 25;
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                attack_state.remaining_hits = 1;
            }
            if (sequence_time >= 12 &&
                owner_character->skill_levels[IkuLevelRyuujinLightning] >= 4 && velocity_y < 0.0 &&
                position_y <= 0.0) {
                velocity_y = -velocity_y;
                velocity_x *= 0.5;
            }
            count_projectile_graze(0);
            count_recoverable_clash(1);
            if (attack_state.collision_result == th105::CollisionClashInterrupted ||
                attack_state.collision_result == th105::CollisionClashResisted) {
                SET_PAYLOAD(shot_c_params_5, RANDOM_FLOAT(360), 0, 2);
                SPAWN_UNPARENTED_WITH(IkuObjectShotC, 1, shot_c_params_5);
                attack_state.collision_result = 0;
                {
                    retire();
                    return;
                }
            }
            if (attack_state.collision_result != 0) {
                SET_PAYLOAD(shot_c_params_6, RANDOM_FLOAT(360), 0, 2);
                SPAWN_UNPARENTED_WITH(IkuObjectShotC, 1, shot_c_params_6);
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 0;
            }
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 3, 5)) {
                retire();
                return;
            }
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            break;
        case 1:
            if (parent_object != 0) {
                position_x = RANDOM_FLOAT(60) + parent_object->position_x - 30.0;
                position_y = RANDOM_FLOAT(60) + parent_object->position_y - 30.0;
                if (sequence_time % 3 == 0 && parent_object->sequence_time >= 12) {
                    SET_PAYLOAD(ryuujin_lightning_params, RANDOM_FLOAT(360), RANDOM_FLOAT(7) + 4.0,
                                2);
                    SPAWN_UNPARENTED_WITH(IkuObjectRyuujinLightning, 1, ryuujin_lightning_params);
                }
            } else {
                color_alpha = 0;
                opacity_0 -= 5;
                if (opacity_0 <= 0) {
                    opacity_0 = 0;
                    {
                        retire();
                        return;
                    }
                }
                set_secondary_animation_sampling(0, 1);
                set_secondary_animation_alpha(opacity_0);
            }
            break;
        case 2:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= 25) {
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_red -= 5;
                    color_green -= 5;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            SET_SCALE(scale_x * 0.7f);
            if (scale_x < 0.1f) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4: {
            double scale = scale_x;
            SET_SCALE(scale + growth_0);
        }
            growth_0 *= 0.95f;
            if (sequence_time >= 12) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    case IkuObjectDragonEye:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 2, 3)) {
                retire();
                return;
            }
            SET_SCALE(scale_x + 0.005f);
            if (parent_object) {
                if (sequence_time % 60 == 0) {
                    SET_PAYLOAD(dragon_eye_params, 0, 0, 1);
                    spawn_parented_related_object(IkuObjectDragonEye, position_x, position_y,
                                                  facing, 1, dragon_eye_params, 3);
                }
                position_x = lookup_orientation_cosine_quantized_abs(-parent_object->rotation_z) *
                                 50.0 * parent_object->scale_x * facing *
                                 spawn_params[SpawnParamSpeed] +
                             parent_object->position_x;
                position_y = lookup_orientation_sine_quantized_abs(-parent_object->rotation_z) *
                                 50.0 * parent_object->scale_x * spawn_params[SpawnParamSpeed] +
                             parent_object->position_y;
                if (parent_object->attack_state.remaining_hits > 0) {
                    if (sequence_time % 5 == 0) {
                        SET_PAYLOAD(dragon_eye_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(7) + 4.0,
                                    3);
                        SPAWN_UNPARENTED_WITH(IkuObjectDragonEye, 1, dragon_eye_params_2);
                    }
                    break;
                }
            }
            SET_SCALE(scale_x * 0.9f);
            if (scale_x <= 0.5f) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        case 1:
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 15) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2: {
            if (emit_repeated_effects_for_owner_state(ScatterOnOwnerHit, 0, 0))
                attack_state.remaining_hits = 0;
            if (count_projectile_graze(10) || sequence_time >= 360 ||
                ((owner_character->current_action == IkuSkillDragonEye ||
                  owner_character->current_action == IkuSkillDragonEye + SkillStrong ||
                  owner_character->current_action == IkuSkillDragonEye + SkillAirborne ||
                  owner_character->current_action == IkuSkillDragonEye + SkillAirborneStrong) &&
                 owner_character->frame_index == 0 && owner_character->sequence_index == 0))
                attack_state.remaining_hits = 0;
            if (attack_state.collision_result != 0) {
                if (count_0 <= 10) {
                    ++count_0;
                    return;
                }
                if (attack_state.remaining_hits > 0) {
                    if (++count_0 >= 20) {
                        count_0 = 0;
                        attack_state.collision_result = 0;
                    }
                }
            }
            if (attack_state.remaining_hits == 0) {
                scale_y *= 0.9f;
                if (scale_y <= 0.5f) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_red -= 10;
                        color_green -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            } else {
                rotation_z += spawn_params[SpawnParamHeading];
                scale_x += 0.05f;
                if (scale_x >= 5.0f)
                    scale_x = 5;
                publish_bounds_descriptor(scale_x * -50.0, 10, scale_x * 50.0, -10, rotation_z, 0,
                                          0);
                position_x += facing * 4;
            }
            break;
        }
        case 3:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SET_SCALE(scale_x * 0.9f);
            if (sequence_time >= 25) {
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
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectRaikoDan:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            spawn_params[SpawnParamSpeed] -= 1.0;
            if (spawn_params[SpawnParamSpeed] < 1.0f) {
                spawn_params[SpawnParamSpeed] = 1;
                owner_character->dispatch_character_wave_handle(2);
                raiko_dan_params[1] = 0;
                raiko_dan_params[2] = 1;
                for (int angle = 0; angle < 360; angle += 45) {
                    raiko_dan_params[0] = angle;
                    SPAWN_UNPARENTED_WITH(IkuObjectRaikoDan, 1, raiko_dan_params);
                }
                raiko_dan_params[2] = 4;
                SPAWN_UNPARENTED_WITH(IkuObjectRaikoDan, 1, raiko_dan_params);
                owner_character->dispatch_character_wave_handle(51);
                {
                    retire();
                    return;
                }
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time % 5 == 0) {
                SET_PAYLOAD(raiko_dan_params_2, 0, 0, 5);
                SPAWN_UNPARENTED_WITH(IkuObjectRaikoDan, 1, raiko_dan_params_2);
            }
            if (count_projectile_graze(15)) {
                rotation_z = RANDOM_FLOAT(360);
                select_sequence(2);
                velocity_y = velocity_x = 0;
                return;
            }
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_0 >= 15) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            break;
        case 1: {
            if (spawn_params[SpawnParamSpeed] < 1.0f)
                spawn_params[SpawnParamSpeed] = 1;
            spawn_params[SpawnParamSpeed] = (1.0 - ease_2) * 250.0;
            ease_2 *= 0.96f;
            spawn_params[SpawnParamHeading] += 4.0;
            count_projectile_graze(0);
            count_recoverable_clash(2);
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamSpeed] * facing +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamSpeed] +
                         saved_y_1;
            if (sequence_time < 60 && attack_state.remaining_hits > 0)
                break;
            select_sequence(2);
            for (int n = 0; n < 6; ++n) {
                SET_PAYLOAD(raiko_dan_params_3, RANDOM_FLOAT(360), RANDOM_FLOAT(6) + 6.0, 3);
                SPAWN_UNPARENTED_WITH(IkuObjectRaikoDan, 1, raiko_dan_params_3);
            }
            rotation_z = RANDOM_FLOAT(360);
            break;
        }
        case 2:
            SET_SCALE(scale_x + 0.05f);
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.95f;
            if (sequence_time >= 15) {
                SET_SCALE(scale_x * 0.99f);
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
        case 4: {
            double scale = scale_x;
            SET_SCALE(scale + growth_0);
        }
            growth_0 *= 0.9f;
            if (sequence_time >= 15) {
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
        case 5:
            if (sequence_time >= 6) {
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
        STEP_POSITION();
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    case IkuObjectRyuugyoDrill:
        if (attack_state.collision_result == th105::CollisionClashOverpowered ||
            owner_character->current_action != IkuSpellRyuugyoDrill) {
            retire();
            return;
        }
        position_relative_to_owner_offsets(130, 125);
        if (sequence_index == 1 && owner_character->frame_index >= 12) {
            select_sequence(2);
            return;
        }
        if (owner_character->attack_state.hit_stop > 0 && sequence_index <= 1)
            return;
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectElekiRyuuguu:
        switch (sequence_index) {
        case 0: {
            position_y -= 160.0;
            if (position_y < stage_surface_height_at_x(this))
                position_y = stage_surface_height_at_x(this);
            count_projectile_graze(0);
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_0 >= 10) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            if (sequence_time >= 30) {
                scale_x *= 0.95f;
                if (sequence_time >= 25)
                    FADE_OR_RETIRE(15, 15);
            }
            break;
        }
        case 1:
            if (owner_character->current_action != IkuSpellElekiRyuuguu) {
                retire();
                return;
            }
            offset_0 -= 120.0;
            if (offset_0 < 0.0)
                offset_0 = 0;
            position_y = owner_character->position_y + 320.0 + offset_0;
            position_x = owner_character->position_x;
            count_projectile_graze(0);
            if (sequence_time >= 20) {
                scale_x *= 0.95f;
                if (sequence_time >= 25)
                    FADE_OR_RETIRE(15, 15);
            }
            break;
        case 2:
            if (owner_character->current_action != IkuSpellElekiRyuuguu) {
                retire();
                return;
            }
            if (owner_character->sequence_index <= 1) {
                count_projectile_graze(0);
                count_recoverable_clash(0);
                position_y = owner_character->position_y;
                position_x = owner_character->position_x;
                if (attack_state.collision_result != 0 && ++count_0 >= 5) {
                    count_0 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
            } else
                COLORFADE(15);
            break;
        case 3:
            if (owner_character->current_action != IkuSpellElekiRyuuguu) {
                retire();
                return;
            }
            if (owner_character->sequence_index <= 1) {
                position_y = owner_character->position_y;
                position_x = owner_character->position_x;
            } else
                COLORFADE(15);
            break;
        case 4:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.2f;
            SET_SCALE(scale_x * 0.99f);
            if (sequence_time >= 12)
                FADEGT(5, 5);
            break;
        case 5:
            SET_SCALE(scale_x * 0.9f);
            if (sequence_time >= 5) {
                if (color_alpha > 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            SET_SCALE(scale_x + 0.15f);
            if (color_alpha > 15) {
                color_alpha -= 15;
                color_green -= 15;
                color_red -= 15;
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectKouryuuBreath:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (state_0 <= 1 && owner_character->attack_state.health <= 0)
                state_0 = 2;
            if (state_0 == 0) {
                SET_SCALE(scale_x + 0.1f);
                if (scale_x >= 1.0) {
                    state_0 = 1;
                    for (int angle = 0; angle < 360; angle += 45) {
                        SET_PAYLOAD(kouryuu_breath_params, angle + 22.5 + ease_0, 40, 4);
                        if (kouryuu_breath_params[0] >= 0.0 && kouryuu_breath_params[0] <= 180.0f) {
                            SPAWN_UNPARENTED_WITH(IkuObjectKouryuuBreath, 1, kouryuu_breath_params);
                        } else {
                            SPAWN_UNPARENTED_WITH(IkuObjectKouryuuBreath, -1,
                                                  kouryuu_breath_params);
                        }
                    }
                    SET_PAYLOAD(kouryuu_breath_params, 0, 0, 2);
                    spawn_parented_related_object(IkuObjectKouryuuBreath, position_x, position_y,
                                                  facing, 1, kouryuu_breath_params, 3);
                    kouryuu_breath_params[2] = 1;
                    SPAWN_UNPARENTED_WITH(IkuObjectKouryuuBreath, 1, kouryuu_breath_params);
                }
            }
            if (state_0 == 1) {
                velocity_y += 0.1f;
                if (velocity_y > 2.0f)
                    velocity_y = 2;
                if (sequence_time % 2 == 0) {
                    rotation_z = RANDOM_FLOAT(360);
                    SET_SCALE(static_cast<float>(RANDOM_FLOAT(10) * 0.1f) + 2.0);
                }
                if (sequence_time >= 160)
                    state_0 = 2;
            }
            if (state_0 == 2) {
                SET_SCALE(scale_x * 0.9f);
                COLORFADE(15);
            }
            position_y += velocity_y;
            break;
        case 1:
            scale_x *= 0.99f;
            if (owner_character->current_action != IkuSpellKouryuuBreath) {
                retire();
                return;
            }
            if (owner_character->sequence_index <= 1) {
                position_x = owner_character->position_x;
                position_y = owner_character->position_y + 360.0;
            }
            if (frame_index == 4) {
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_red -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (parent_object == 0)
                state_0 = 1;
            else {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->state_0 == 2)
                    state_0 = 1;
            }
            if (state_0 == 0) {
                if (sequence_time % 7 == 0) {
                    SET_PAYLOAD(kouryuu_breath_params_2, 0, 0, 3);
                    SPAWN_UNPARENTED_WITH(IkuObjectKouryuuBreath, 1, kouryuu_breath_params_2);
                }
                SET_SCALE((1.0 - ease_0) + 1.0);
                ease_0 *= 0.9f;
                publish_bounds_descriptor(scale_x * -80.0, scale_x * 80.0, scale_x * 80.0,
                                          scale_x * -80.0, 0, 0, 0);
                if (parent_object) {
                    if (parent_object->state_0 == 1) {
                        count_projectile_graze(0);
                        if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                            count_1 = 0;
                            attack_state.remaining_hits = 1;
                            attack_state.collision_result = 0;
                        }
                    } else
                        state_0 = 1;
                }
            }
            if (state_0 == 1) {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.9f);
                COLORFADE(15);
            }
            break;
        case 3:
            SET_SCALE(scale_x + 0.3f);
            COLORFADE(20);
            break;
        case 4:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.2f;
            SET_SCALE(scale_x * 0.99f);
            if (sequence_time >= 12)
                FADEGT(5, 5);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectThunderFishSwarm:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            count_projectile_graze(0);
            count_recoverable_clash(3);
            if (sequence_time % 5 == 0) {
                SET_PAYLOAD(thunder_fish_swarm_params, spawn_params[SpawnParamHeading], 0, 2);
                SPAWN_UNPARENTED_WITH(IkuObjectThunderFishSwarm, 1, thunder_fish_swarm_params);
            }
            if (sequence_time % 2 == 0) {
                SET_PAYLOAD(thunder_fish_swarm_params_2, RANDOM_FLOAT(360), RANDOM_FLOAT(10) + 2.0,
                            4);
                SPAWN_UNPARENTED_WITH(IkuObjectThunderFishSwarm, 1, thunder_fish_swarm_params_2);
            }
            if (sequence_time >= 30) {
                attack_state.remaining_hits = 0;
                attack_state.collision_result = 0;
                select_sequence(3);
                clash_count = 0;
                velocity_y = velocity_x = 0;
                return;
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 1:
            SET_SCALE(scale_x + 0.01f);
            break;
        case 2:
            if (sequence_time >= 20)
                WARMCOLOR(10);
            break;
        case 3:
            if (sequence_time >= 180) {
                retire();
                return;
            }
            count_projectile_graze(0);
            count_recoverable_clash(3);
            if (sequence_time <= 5) {
                attack_state.remaining_hits = 0;
                if (sequence_time == 5) {
                    spawn_params[SpawnParamHeading] =
                        -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                       facing * (attack_state.opponent->position_x - position_x));
                    attack_state.remaining_hits = 1;
                    SET_PAYLOAD(thunder_fish_swarm_params_3, RANDOM_FLOAT(360), 0, 1);
                    SPAWN_UNPARENTED_WITH(IkuObjectThunderFishSwarm, 1,
                                          thunder_fish_swarm_params_3);
                }
            } else {
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                if (sequence_time % 5 == 0) {
                    SET_PAYLOAD(thunder_fish_swarm_params_4, spawn_params[SpawnParamHeading], 0, 2);
                    SPAWN_UNPARENTED_WITH(IkuObjectThunderFishSwarm, 1,
                                          thunder_fish_swarm_params_4);
                }
                if (sequence_time % 2 == 0) {
                    SET_PAYLOAD(thunder_fish_swarm_params_5, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(10) + 2.0, 4);
                    SPAWN_UNPARENTED_WITH(IkuObjectThunderFishSwarm, 1,
                                          thunder_fish_swarm_params_5);
                }
                if (sequence_time >= 30 && count_0 < 2) {
                    ++count_0;
                    attack_state.remaining_hits = 0;
                    attack_state.collision_result = 0;
                    select_sequence(3);
                    clash_count = 0;
                    velocity_y = velocity_x = 0;
                    return;
                }
            }
            STEP_POSITION();
            break;
        case 4:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_x += 0.1f;
            scale_y *= 0.9f;
            if (sequence_time >= 25) {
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
            break;
        case 5:
            if (sequence_time >= 6) {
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
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2)) {
            retire();
            return;
        }
        if (AT_SEQUENCE_START(3))
            retire();
        return;
    case Iku::MELEE_WARD_AURA:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            position_y = owner_character->position_y;
            position_x = owner_character->position_x;
            if (owner_character->melee_ward_ticks <= 0)
                flag_0 = 1;
            if (flag_0 == 1)
                FADEGT(10, 10);
            else {
                if (sequence_time % 10 == 0) {
                    SET_PAYLOAD(melee_ward_aura_params, RANDOM_FLOAT(360), 0, 1);
                    if (static_cast<unsigned>(selector_random_roll(100)) > 50) {
                        spawn_unparented_related_object(Iku::MELEE_WARD_AURA, position_x,
                                                        position_y + 100.0, facing, 1,
                                                        melee_ward_aura_params, 3);
                    } else {
                        spawn_unparented_related_object(Iku::MELEE_WARD_AURA, position_x,
                                                        position_y + 100.0, -facing, 1,
                                                        melee_ward_aura_params, 3);
                    }
                }
                if (owner_character->position_y == stage_surface_height_at_x(owner_character)) {
                    if (color_alpha <= 245)
                        color_alpha += 10;
                    else
                        color_alpha = 255;
                    if (sequence_time % 60 == 0) {
                        for (int angle = 0; angle < 360; angle += 60) {
                            SET_PAYLOAD(hagoromo_water_b_params, angle + 30.0 + RANDOM_FLOAT(30),
                                        12, 2);
                            if (hagoromo_water_b_params[0] >= 0.0 &&
                                hagoromo_water_b_params[0] <= 180.0f) {
                                SPAWN_UNPARENTED_WITH(IkuObjectHagoromoWaterB, 1,
                                                      hagoromo_water_b_params);
                            } else {
                                SPAWN_UNPARENTED_WITH(IkuObjectHagoromoWaterB, -1,
                                                      hagoromo_water_b_params);
                            }
                        }
                    }
                } else if (color_alpha > 10)
                    color_alpha -= 10;
                else
                    color_alpha = 0;
            }
        } break;
        case 1: {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + 100.0;
            rotation_z += 15.0;
            SET_SCALE(scale_x + 0.05f);
            FADEGT(15, 15);
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectThunderThornfish:
        if (owner_character->attack_state.health <= 0 && state_0 == 0)
            state_0 = 1;
        switch (sequence_index) {
        case 1:
            if (owner_character->current_action != IkuSpellThunderThornfish && state_0 == 0)
                state_0 = 1;
            if (state_0 == 1) {
                SET_SCALE(scale_x * 0.9f);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            } else {
                position_relative_to_owner_offsets(0, 275);
                SET_SCALE(scale_x * 0.9f);
            }
            break;
        case 2:
            position_relative_to_owner_offsets(0, 100);
            ++count_2;
            if (state_0 < 2 && (count_2 >= 300 || owner_character->attack_state.health <= 0 ||
                                attack_state.opponent->attack_state.health <= 0 ||
                                (owner_character->current_action >= FighterSpellActionFirst &&
                                 owner_character->current_action <= FighterSpellActionLast &&
                                 (owner_character->current_action != IkuSpellThunderThornfish ||
                                  owner_character->sequence_index < 1)))) {
                state_0 = 2;
                attack_state.remaining_hits = 0;
            }
            if (state_0 == 0) {
                if (sequence_time % 4 == 0) {
                    rotation_z = RANDOM_FLOAT(360);
                    SET_SCALE(static_cast<float>(RANDOM_FLOAT(75) * 0.01f) + 0.75);
                    SET_PAYLOAD(thunder_thornfish_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(15) + 10.0, 4);
                    SPAWN_UNPARENTED_WITH(IkuObjectThunderThornfish, 1, thunder_thornfish_params);
                }
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++timer_1;
                }
                if (attack_state.collision_result != 0)
                    timer_1 += 15;
                if (timer_1 >= 15) {
                    timer_1 = 0;
                    attack_state.remaining_hits = 0;
                    state_0 = 1;
                    count_3 = 0;
                    return;
                }
            }
            if (state_0 == 1) {
                scale_x -= 0.1f;
                if (scale_x < 0.5f)
                    scale_x = 1;
                scale_y = scale_x;
                attack_state.remaining_hits = 0;
                if (++count_3 >= 40) {
                    owner_character->dispatch_character_wave_handle(0);
                    count_3 = 0;
                    state_0 = 0;
                    timer_1 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    SET_PAYLOAD(thunder_thornfish_params_2, 0, 0, 6);
                    spawn_parented_related_object(IkuObjectThunderThornfish, position_x, position_y,
                                                  facing, 1, thunder_thornfish_params_2, 3);
                    thunder_thornfish_params_2[2] = 5;
                    spawn_parented_related_object(IkuObjectThunderThornfish, position_x, position_y,
                                                  facing, 1, thunder_thornfish_params_2, 3);
                    thunder_thornfish_params_2[2] = 9;
                    spawn_parented_related_object(IkuObjectThunderThornfish, position_x, position_y,
                                                  facing, -1, thunder_thornfish_params_2, 3);
                    return;
                }
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.95f);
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
        case 3:
            if (state_0 <= 1 && parent_object) {
                if (parent_object->state_0 == 2) {
                    state_0 = 2;
                    return;
                }
                position_x = parent_object->position_x;
                position_y = stage_surface_height_at_x(this);
                if (parent_object->position_y >= 150.0f) {
                    SET_SCALE(1.0);
                    if (parent_object->position_y <= 405.0)
                        color_alpha = 405.0 - parent_object->position_y;
                    else
                        color_alpha = 0;
                } else {
                    SET_SCALE((150.0 - parent_object->position_y) / 150.0 + 1.0);
                    color_alpha = 255;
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
        case 4:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.98f;
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (sequence_time >= 10) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    retire();
                    return;
                }
            }
            STEP_POSITION();
            break;
        case 5:
            if (parent_object == 0 || parent_object->state_0 != 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (frame_timer == 0 && frame_index == 4)
                rotation_z = RANDOM_FLOAT(360);
            break;
        case 6:
            SET_SCALE(scale_x + 0.35f);
            if (sequence_time >= 10) {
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
        case 7:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || position_y <= 0.0 || state_0 == 1) {
                rotation_z = RANDOM_FLOAT(360);
                next_sequence_block();
                velocity_y = velocity_x = 0;
                return;
            }
            STEP_POSITION();
            break;
        case 8:
            SET_SCALE(scale_x + 0.05f);
            break;
        case 9:
            if (parent_object != 0) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                if (parent_object->state_0 != 0)
                    state_0 = 1;
            } else
                state_0 = 1;
            if (state_0 == 0) {
                if (color_alpha <= 250)
                    color_alpha += 5;
                else
                    color_alpha = 255;
                SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.3f + 1.2f);
            } else {
                SET_SCALE(scale_x * 0.995f);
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
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(1))
            retire();
        if (AT_SEQUENCE_START(2))
            retire();
        if (AT_SEQUENCE_START(9))
            retire();
        return;
    case IkuObjectRyuuguuMessengerSwarm:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (state_0 == 0) {
                if (sequence_time >= 2) {
                    float dx = position_x - saved_x_0;
                    float dy = position_y - saved_y_1;
                    float radius = sqrt_float_value(dx * dx + dy * dy);
                    velocity_x = (dx * 2.0 + facing * dy * 7.0) / radius;
                    velocity_y = (dy * 2.0 - dx * facing * 7.0) / radius;
                    spawn_params[SpawnParamHeading] =
                        -atan2_degrees(velocity_y, facing * velocity_x);
                }
                count_projectile_graze(0);
                count_recoverable_clash(3);
                if (sequence_time >= 8 && sequence_time % 8 == 0) {
                    SET_PAYLOAD(ryuuguu_messenger_swarm_params, spawn_params[SpawnParamHeading], 0,
                                2);
                    SPAWN_UNPARENTED_WITH(IkuObjectRyuuguuMessengerSwarm, 1,
                                          ryuuguu_messenger_swarm_params);
                }
                if (sequence_time >= 300) {
                    state_0 = 1;
                    return;
                }
            }
            if (state_0 == 1) {
                SET_SCALE(scale_x * 0.99f);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    retire();
                    return;
                }
            }
            position_x += velocity_x;
            position_y += velocity_y;
            break;
        case 1:
            SET_SCALE(scale_x + 0.01f);
            break;
        case 2:
            count_projectile_graze(0);
            count_recoverable_clash(3);
            if (sequence_time >= 0)
                WARMCOLOR(10);
            break;
        case 3:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_time >= 10) {
                SET_SCALE(scale_x * 0.98f);
                if (color_alpha >= 5) {
                    color_alpha -= 5;
                    color_red -= 5;
                    color_green -= 5;
                } else {
                    retire();
                    return;
                }
            }
            position_x += velocity_x;
            position_y += velocity_y;
            break;
        case 4:
            if (state_0 == 0) {
                SET_SCALE(scale_x + 0.1f);
                if (scale_x >= 1.0)
                    state_0 = 1;
            }
            if (state_0 == 1 && sequence_time % 2 == 0) {
                rotation_z = RANDOM_FLOAT(360);
                SET_SCALE(static_cast<float>(RANDOM_FLOAT(10) * 0.1f) + 2.0);
            }
            if (state_0 <= 1) {
                if ((owner_character->current_action == IkuSpellRyuuguuMessengerSwarm ||
                     owner_character->current_action ==
                         IkuSpellRyuuguuMessengerSwarm + SpellAirborne) &&
                    owner_character->sequence_index <= 1) {
                    position_x = owner_character->position_x;
                    position_y = owner_character->position_y + 275.0;
                } else
                    state_0 = 2;
            }
            if (state_0 == 2) {
                SET_SCALE(scale_x * 0.9f);
                COLORFADE(15);
            }
            break;
        case 5:
            SET_SCALE(scale_x + 0.5);
            COLORFADE(15);
            break;
        case 6:
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (sequence_time >= 4)
                attack_state.remaining_hits = 0;
            SET_SCALE(scale_x * 0.95f);
            COLORFADE(15);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    case IkuStoryObjectSpiralDescent:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0: {
            if (frame_index == 4) {
                scale_x *= 0.995f;
                scale_y *= 0.9995f;
                FADEGT(5, 5);
            }
        } break;
        case 1: {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + 100.0;
            if (sequence_time == 2)
                SET_SCALE(1.0);
            if (sequence_time > 30) {
                FADE_OR_RETIRE(5, 5);
                if (color_red >= 15) {
                    color_red -= 15;
                    color_green -= 15;
                }
            }
            SET_SCALE(scale_x * 0.95f);
        } break;
        case 2: {
            position_x = owner_character->position_x;
            position_y = owner_character->position_y + 100.0;
            if (sequence_time > 10) {
                FADE_OR_RETIRE(5, 5);
                if (color_red >= 5) {
                    color_red -= 5;
                    color_green -= 5;
                }
            }
            SET_SCALE(scale_x + 0.01f);
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuObjectMelee:
        switch (sequence_index) {
        case 4: {
            if (flag_0 == 0) {
                position_x = facing * 166 + owner_character->position_x;
                position_y = owner_character->position_y + 137.0;
                if (owner_character->current_action != FighterDashShotB) {
                    retire();
                    return;
                }
                if (owner_character->frame_index >= 8) {
                    flag_0 = 1;
                    SET_SCALE(1.5);
                    return;
                }
            }
            if (flag_0 > 0) {
                SET_SCALE(scale_x * 0.85f);
                if (scale_x <= 0.01) {
                    retire();
                    return;
                }
            }
        } break;
        case 5: {
            position_x = facing * 166 + owner_character->position_x;
            position_y = owner_character->position_y + 137.0;
            if (sequence_time >= 6) {
                SET_SCALE(scale_x * 0.85f);
                if (scale_x <= 0.01) {
                    retire();
                    return;
                }
            }
            if (owner_character->current_action != FighterDashShotB &&
                owner_character->current_action != FighterAttackAAAA) {
                retire();
                return;
            }
        } break;
        case 6: {
            if (flag_0 == 1) {
                position_x = facing * 96 + owner_character->position_x;
                position_y = owner_character->position_y + 129.0;
                if (owner_character->current_action != FighterAttackA ||
                    owner_character->frame_index >= 6)
                    flag_0 = 1;
            } else {
                SET_SCALE(scale_x * 0.95f);
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_red -= 15;
                } else {
                    retire();
                    return;
                }
            }
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case IkuStoryObjectDragonEyes:
        if (owner_character->attack_state.health <= 0 && flag_0 == 0)
            flag_0 = 1;
        switch (sequence_index) {
        case 0: {
            SET_SCALE(scale_x + 0.005f);
            if (parent_object) {
                if (sequence_time % 60 == 0) {
                    SET_PAYLOAD(story_dragon_eyes_params, 0, 0, 1);
                    spawn_parented_related_object(IkuStoryObjectDragonEyes, position_x, position_y,
                                                  facing, 1, story_dragon_eyes_params, 3);
                }
                position_x = lookup_orientation_cosine_quantized_abs(-parent_object->rotation_z) *
                                 50.0 * parent_object->scale_x * facing *
                                 spawn_params[SpawnParamSpeed] +
                             parent_object->position_x;
                position_y = lookup_orientation_sine_quantized_abs(-parent_object->rotation_z) *
                                 50.0 * parent_object->scale_x * spawn_params[SpawnParamSpeed] +
                             parent_object->position_y;
                if (parent_object->attack_state.remaining_hits == 0) {
                    SET_SCALE(scale_x * 0.9f);
                    if (scale_x <= 0.5f) {
                        if (color_alpha >= 10) {
                            color_alpha -= 10;
                            color_red -= 10;
                            color_green -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                } else {
                    if (sequence_time % 5 == 0) {
                        SET_PAYLOAD(story_dragon_eyes_params_2, RANDOM_FLOAT(360),
                                    RANDOM_FLOAT(7) + 4.0, 3);
                        SPAWN_UNPARENTED_WITH(IkuStoryObjectDragonEyes, 1,
                                              story_dragon_eyes_params_2);
                    }
                    if (sequence_time % 10 == 0 && g_battle_difficulty == DifficultyLunatic) {
                        SET_PAYLOAD(story_dragon_eyes_params_3, parent_object->rotation_z + 90.0, 0,
                                    7);
                        SPAWN_UNPARENTED_WITH(IkuStoryObjectDragonEyes, 1,
                                              story_dragon_eyes_params_3);
                    }
                }
            } else {
                SET_SCALE(scale_x * 0.9f);
                if (scale_x <= 0.5f) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_red -= 10;
                        color_green -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            break;
        }
        case 1:
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            SET_SCALE(scale_x + 0.02f);
            if (sequence_time >= 15) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            rotation_z += spawn_params[SpawnParamHeading];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                scale_x += 0.05f;
                if (scale_x >= 7.0)
                    scale_x = 7;
                break;
            case DifficultyHard:
                scale_x += 0.06f;
                if (scale_x >= 6.0f)
                    scale_x = 6;
                break;
            case DifficultyNormal:
                scale_x += 0.04f;
                if (scale_x >= 4.0f)
                    scale_x = 4;
                break;
            case DifficultyEasy:
                scale_x += 0.025f;
                if (scale_x >= 2.5f)
                    scale_x = 2.5f;
                break;
            }
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (flag_0 == 1 || owner_character->attack_state.health <= 0)
                attack_state.remaining_hits = 0;
            publish_bounds_descriptor(scale_x * -50.0, 10, scale_x * 50.0, -10, rotation_z, 0, 0);
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_1 >= 10) {
                count_1 = 0;
                attack_state.collision_result = 0;
            }
            if (attack_state.remaining_hits == 0 || sequence_time >= 300) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.9f;
                if (scale_y <= 0.1f) {
                    if (color_alpha >= 10) {
                        color_alpha -= 10;
                        color_red -= 10;
                        color_green -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamSpeed]) *
                             (facing * 3) +
                         position_x;
            position_y =
                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamSpeed]) * 3.0 +
                position_y;
            break;
        case 3:
            spawn_params[SpawnParamSpeed] *= 0.9f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SET_SCALE(scale_x * 0.9f);
            if (sequence_time >= 25) {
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
            break;
        case 4:
            if (parent_object == 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            scale_x *= 0.95f;
            break;
        case 5:
            if (owner_character->current_action != IkuDragonEyesPattern && flag_0 == 0)
                flag_0 = 1;
            if (flag_0 == 1) {
                SET_SCALE(scale_x * 0.9f);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            } else {
                position_relative_to_owner_offsets(100, 145);
                SET_SCALE(scale_x * 0.9f);
            }
            break;
        case 6:
            SET_SCALE(scale_x + 0.3f);
            if (color_alpha >= 10) {
                color_alpha -= 10;
                color_red -= 10;
                color_green -= 10;
            } else {
                retire();
                return;
            }
            break;
        case 7:
            if (attack_state.collision_result != 0 || sequence_time >= 60) {
                attack_state.remaining_hits = 0;
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_red -= 15;
                    color_green -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(5))
            retire();
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 3) {
            story_dragon_eyes_params_4[0] = static_cast<float>(RANDOM_FLOAT(10) * 0.1f) + 1.0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                story_dragon_eyes_params_4[0] *= -1.0;
            story_dragon_eyes_params_4[1] =
                -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                               facing * (attack_state.opponent->position_x - position_x));
            story_dragon_eyes_params_4[2] = 2;
            SPAWN_UNPARENTED_WITH(IkuStoryObjectDragonEyes, 1, story_dragon_eyes_params_4);
            SET_PAYLOAD(story_dragon_eyes_params_4, 0, 0, 6);
            SPAWN_UNPARENTED_WITH(IkuStoryObjectDragonEyes, 1, story_dragon_eyes_params_4);
        }
        return;
    case IkuStoryObjectKaminariHome:
        if (attack_state.collision_result == th105::CollisionClashOverpowered) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            if (owner_character->attack_state.health <= 0) {
                retire();
                return;
            }
            if (spawn_params[SpawnParamSpeed] == 0.0) {
                int limit, period;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    limit = 5;
                    period = 30;
                    break;
                case DifficultyHard:
                    limit = 4;
                    period = 30;
                    break;
                case DifficultyNormal:
                    limit = 3;
                    period = 30;
                    break;
                case DifficultyEasy:
                    limit = 2;
                    period = 45;
                    break;
                }
                if (sequence_time % period == 0) {
                    if (count_0 >= limit) {
                        retire();
                        return;
                    }
                    ++count_0;
                    SET_PAYLOAD(story_kaminari_home_params_2, 0, 45, 4);
                    spawn_unparented_related_object(
                        IkuStoryObjectKaminariHome, attack_state.opponent->position_x,
                        stage_surface_height_at_x(attack_state.opponent),
                        1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50), 1,
                        story_kaminari_home_params_2, 3);
                }
            }
            if (spawn_params[SpawnParamSpeed] == 1.0) {
                int limit, period;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    limit = 10;
                    period = 13;
                    break;
                case DifficultyHard:
                    limit = 8;
                    period = 15;
                    break;
                case DifficultyNormal:
                    limit = 6;
                    period = 20;
                    break;
                case DifficultyEasy:
                    limit = 4;
                    period = 25;
                    break;
                }
                if (sequence_time % period == 0) {
                    if (count_0 >= limit) {
                        retire();
                        return;
                    }
                    ++count_0;
                    SET_PAYLOAD(story_kaminari_home_params_3, 0, 15, 4);
                    spawn_unparented_related_object(
                        IkuStoryObjectKaminariHome, RANDOM_FLOAT(600) + position_x - 300.0,
                        stage_surface_height_at_x(this),
                        1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50), 1,
                        story_kaminari_home_params_3, 3);
                }
            }
            if (spawn_params[SpawnParamSpeed] == 2.0f) {
                int limit, period;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    limit = 8;
                    period = 40;
                    break;
                case DifficultyHard:
                    limit = 6;
                    period = 40;
                    break;
                case DifficultyNormal:
                    limit = 4;
                    period = 40;
                    break;
                case DifficultyEasy:
                    limit = 3;
                    period = 40;
                    break;
                }
                if (sequence_time % period == 0) {
                    if (count_0 >= limit) {
                        retire();
                        return;
                    }
                    ++count_0;
                    SET_PAYLOAD(story_kaminari_home_params, 0, 45, 4);
                    spawn_unparented_related_object(
                        IkuStoryObjectKaminariHome, RANDOM_FLOAT(1280), 0,
                        1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50), 1,
                        story_kaminari_home_params, 3);
                }
            }
            break;
        case 1:
            scale_x *= 0.98f;
            scale_y -= 0.001f;
            count_projectile_graze(0);
            count_recoverable_clash(0);
            growth_0 *= 0.95f;
            if (growth_0 <= 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 10) {
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_red -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2: {
            double scale = scale_x;
            SET_SCALE(scale + growth_0);
        }
            growth_0 *= 0.85f;
            if (growth_0 <= 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 3) {
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_red -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.2f;
            SET_SCALE(scale_x * 0.99f);
            if (sequence_time >= 12)
                FADEGT(5, 5);
            break;
        case 4:
            position_y *= 0.85f;
            scale_x *= 0.99f;
            scale_y *= 0.95f;
            if (sequence_time >= spawn_params[SpawnParamSpeed]) {
                retire();
                SET_PAYLOAD(story_kaminari_home_params_4, 0, 0, 5);
                spawn_unparented_related_object(IkuStoryObjectKaminariHome, position_x, 0, facing,
                                                1, story_kaminari_home_params_4, 3);
                story_kaminari_home_params_4[2] = 1;
                spawn_unparented_related_object(IkuStoryObjectKaminariHome, position_x, 0, facing,
                                                1, story_kaminari_home_params_4, 3);
                story_kaminari_home_params_4[2] = 2;
                spawn_unparented_related_object(IkuStoryObjectKaminariHome, position_x, 0, facing,
                                                -1, story_kaminari_home_params_4, 3);
                for (int angle = 0; angle < 360; angle += 45) {
                    SET_PAYLOAD(story_kaminari_home_params_4, angle + 22.5 + growth_0, 30, 3);
                    if (story_kaminari_home_params_4[0] >= 0.0 &&
                        story_kaminari_home_params_4[0] <= 180.0f) {
                        SPAWN_UNPARENTED_WITH(IkuStoryObjectKaminariHome, 1,
                                              story_kaminari_home_params_4);
                    } else {
                        SPAWN_UNPARENTED_WITH(IkuStoryObjectKaminariHome, -1,
                                              story_kaminari_home_params_4);
                    }
                }
                if (g_battle_difficulty == DifficultyLunatic) {
                    for (int n = 0; n < 7; ++n) {
                        SET_PAYLOAD(story_kaminari_home_params_4, -10.0 - RANDOM_FLOAT(160),
                                    RANDOM_FLOAT(25) + 10.0, 7);
                        SPAWN_UNPARENTED_WITH(IkuStoryObjectKaminariHome, 1,
                                              story_kaminari_home_params_4);
                    }
                }
                owner_character->dispatch_character_wave_handle(13);
                return;
            }
            break;
        case 5:
            if (sequence_time % 4 == 0)
                rotation_z = RANDOM_FLOAT(360);
            SET_SCALE(scale_x * 0.95f);
            growth_0 *= 0.95f;
            if (growth_0 <= 0.05f)
                growth_0 = 0.05f;
            if (sequence_time >= 10) {
                if (color_alpha >= 15) {
                    color_alpha -= 15;
                    color_green -= 15;
                    color_red -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            if (color_alpha <= 245)
                color_alpha += 10;
            else
                color_alpha = 255;
            if (parent_object == 0) {
                retire();
                return;
            }
            SET_SCALE(scale_x + 0.02f);
            break;
        case 7:
            if (owner_character->attack_state.health <= 0 && flag_0 == 0)
                flag_0 = 1;
            if (sequence_time >= 60)
                flag_0 = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || flag_0 == 1) {
                rotation_z = RANDOM_FLOAT(360);
                next_sequence_block();
                velocity_y = velocity_x = 0;
                return;
            }
            STEP_POSITION();
            break;
        case 8:
            SET_SCALE(scale_x + 0.05f);
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    case IkuStoryObjectThunderThornfish:
        if (owner_character->attack_state.health <= 0 && state_0 == 0)
            state_0 = 1;
        switch (sequence_index) {
        case 1:
            if (owner_character->current_action != IkuThunderThornfishPattern && state_0 == 0)
                state_0 = 1;
            if (state_0 == 1) {
                SET_SCALE(scale_x * 0.9f);
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_red -= 10;
                    color_green -= 10;
                } else {
                    retire();
                    return;
                }
            } else {
                position_relative_to_owner_offsets(0, 275);
                SET_SCALE(scale_x * 0.9f);
            }
            break;
        case 2:
            if (owner_character->current_action == IkuThunderThornfishPattern)
                position_relative_to_owner_offsets(0, 100);
            else
                state_0 = 1;
            if (state_0 == 0) {
                if (sequence_time % 4 == 0) {
                    rotation_z = RANDOM_FLOAT(360);
                    SET_SCALE(static_cast<float>(RANDOM_FLOAT(75) * 0.01f) + 0.75);
                    SET_PAYLOAD(story_thunder_thornfish_params, RANDOM_FLOAT(360),
                                RANDOM_FLOAT(15) + 10.0, 4);
                    SPAWN_UNPARENTED_WITH(IkuStoryObjectThunderThornfish, 1,
                                          story_thunder_thornfish_params);
                }
                if (attack_state.collision_result == th105::CollisionGrazed) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    ++timer_1;
                }
                if (attack_state.collision_result == th105::CollisionClashInterrupted) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    timer_1 += 2;
                }
                if (attack_state.collision_result == th105::CollisionClashResisted) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    timer_1 += 20;
                }
                if (attack_state.collision_result != 0 && ++timer_1 >= 10) {
                    timer_1 = 0;
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
                float lifetime;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    lifetime = 600;
                    break;
                case DifficultyHard:
                    lifetime = 540;
                    break;
                case DifficultyNormal:
                    lifetime = 480;
                    break;
                case DifficultyEasy:
                    lifetime = 360;
                    break;
                }
                if ((timer_1 + sequence_time) >= lifetime ||
                    owner_character->current_action != IkuThunderThornfishPattern)
                    state_0 = 1;
            } else {
                attack_state.remaining_hits = 0;
                SET_SCALE(scale_x * 0.95f);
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
        case 3:
            if (state_0 != 0) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    retire();
                    return;
                }
            } else if (parent_object) {
                if (parent_object->state_0 == 1) {
                    state_0 = 1;
                    return;
                }
                position_x = parent_object->position_x;
                position_y = stage_surface_height_at_x(this);
                if (parent_object->position_y >= 150.0f) {
                    SET_SCALE(1.0);
                    if (parent_object->position_y <= 405.0)
                        color_alpha = 405.0 - parent_object->position_y;
                    else
                        color_alpha = 0;
                } else {
                    SET_SCALE((150.0 - parent_object->position_y) / 150.0 + 1.0);
                    color_alpha = 255;
                }
            }
            break;
        case 4:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.98f;
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (sequence_time >= 10) {
                if (color_alpha >= 10) {
                    color_alpha -= 10;
                    color_green -= 10;
                    color_red -= 10;
                } else {
                    retire();
                    return;
                }
            }
            STEP_POSITION();
            break;
        case 5:
            if (parent_object == 0 || parent_object->state_0 != 0) {
                retire();
                return;
            }
            position_x = parent_object->position_x;
            position_y = parent_object->position_y;
            if (frame_timer == 0 && frame_index == 4)
                rotation_z = RANDOM_FLOAT(360);
            break;
        case 6:
            SET_SCALE(scale_x + 0.35f);
            if (sequence_time >= 10) {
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
        case 7:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || position_y <= 0.0 || state_0 == 1) {
                rotation_z = RANDOM_FLOAT(360);
                next_sequence_block();
                velocity_y = velocity_x = 0;
                return;
            }
            STEP_POSITION();
            break;
        case 8:
            SET_SCALE(scale_x + 0.05f);
            break;
        case 9:
            if (parent_object != 0) {
                position_x = parent_object->position_x;
                position_y = parent_object->position_y;
                state_0 = parent_object->state_0;
            } else
                state_0 = 1;
            if (state_0 == 0) {
                if (color_alpha <= 250)
                    color_alpha += 5;
                else
                    color_alpha = 255;
                SET_SCALE(lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * 0.3f + 1.2f);
            } else {
                SET_SCALE(scale_x * 0.995f);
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
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(1))
            retire();
        if (AT_SEQUENCE_START(9))
            retire();
        return;
    case IkuStoryObjectThunderGarden:
        if (owner_character->attack_state.health <= 0 && flag_0 == 0)
            flag_0 = 1;
        switch (sequence_index) {
        case 0:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (attack_state.collision_result != 0 || position_y <= 0.0 || flag_0 == 1) {
                rotation_z = RANDOM_FLOAT(360);
                next_sequence_block();
                velocity_y = velocity_x = 0;
                return;
            }
            STEP_POSITION();
            break;
        case 1:
            SET_SCALE(scale_x + 0.05f);
            break;
        case 2:
            if (flag_0 == 0) {
                scale_y += 0.01f;
                if (scale_y > 0.25f)
                    scale_y = 0.25f;
                if (sequence_time >= 60) {
                    owner_character->dispatch_character_wave_handle(1);
                    next_sequence_block();
                    attack_state.remaining_hits = 1;
                    scale_y = 2;
                    return;
                }
            } else {
                scale_y *= 0.98f;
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
        case 3:
            if (flag_0 == 0) {
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (sequence_time >= 30)
                    flag_0 = 1;
            } else {
                attack_state.remaining_hits = 0;
                scale_y *= 0.98f;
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
            SET_SCALE(scale_x + 0.5);
            if (sequence_time >= 10) {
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
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(2))
            retire();
        return;
    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        if (advance_frame_and_dispatch())
            retire();
        return;
    case Iku::STORY_REVEAL_SCREEN_EFFECT:
        switch (sequence_index) {
        case 0: {
            height_0 -= 15.0;
            color_green = owner_character->story_reveal_tint;
            color_blue = owner_character->story_reveal_tint;
            set_sprite_uv_size(0, height_0);
            if (owner_character->story_effect_phase_done > 0)
                FADE_OR_RETIRE(5, 5);
        } break;
        case 1:
        case 2: {
            color_green = owner_character->story_reveal_tint;
            color_blue = owner_character->story_reveal_tint;
            if (owner_character->story_effect_phase_done > 0)
                FADE_OR_RETIRE(5, 5);
            position_y += 30.0;
            if (position_y > 800.0) {
                retire();
                return;
            }
        } break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    case FighterObjectGuardBarrier:
        rotation_z += 20.0;
        SET_SCALE(scale_x + 0.05f);
        if (owner_character->current_action > FighterCrouchingGuardFirst - 1 &&
            owner_character->current_action < FighterAirGuard) {
            position_x = facing * 58 + owner_character->position_x;
            position_y = owner_character->position_y + 87.0;
        }
        if (owner_character->current_action > FighterHitReactionLast &&
            owner_character->current_action < FighterCrouchingGuardFirst) {
            position_x = facing * 71 + owner_character->position_x;
            position_y = owner_character->position_y + 137.0;
        }
        if (owner_character->current_action == FighterAirGuard) {
            position_x = facing * 43 + owner_character->position_x;
            position_y = owner_character->position_y + 136.0;
        }
        if (sequence_index == 1)
            FADE_OR_RETIRE(10, 10);
        if (advance_frame_and_dispatch())
            retire();
        if (AT_SEQUENCE_START(1))
            owner_character->guard_barrier_spawned = 0;
        return;
    }
    return;
}

namespace th105 {
#undef STEP_POSITION
#undef SET_SCALE
#undef FADEGT
#undef COLORFADE
#undef WARMCOLOR

} // namespace th105
