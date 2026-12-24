// 0x0053CEA0: per-frame behaviour of each YoumuObject action.
#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/StrictFpMathPrimitives.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/youmu/YoumuActions.hpp"
#include "battle/BattleState.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define FRAME_EXIT()             \
    do {                         \
        if (advance_animation()) \
            retire();            \
        return;                  \
    } while (0)
#define RADIAL_HANSHA_GEKAI_ZAN_B(final_kind, hard_only)                                           \
    {                                                                                              \
        if (owner_character->attack_state.health <= 0)                                             \
            RETIRE_AND_RETURN();                                                                   \
        if (sequence_time % 2 == 0 && count_0 < 8) {                                               \
            if (count_0 == 0)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading] + 90.0;                                \
            if (count_0 == 1)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading] - 90.0;                                \
            if (count_0 == 2)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading];                                       \
            if (count_0 == 3)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading] + 180.0;                               \
            if (count_0 == 4)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading] + 45.0;                                \
            if (count_0 == 5)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading] + 135.0;                               \
            if (count_0 == 6)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading] - 45.0;                                \
            if (count_0 == 7)                                                                      \
                heading_0 = spawn_params[SpawnParamHeading] - 135.0;                               \
            if (count_0 % 2 == 0)                                                                  \
                owner_character->play_character_sound(1);                                          \
            params[SpawnParamHeading] = 90.0 + heading_0;                                          \
            params[SpawnParamSpeed] = 0.5f;                                                        \
            params[SpawnParamVariant] = 2;                                                         \
            SPAWN_AT(                                                                              \
                YoumuObjectHanshaGekaiZanB,                                                        \
                lookup_orientation_cosine_quantized_abs(-heading_0) * 100.0 * facing + position_x, \
                lookup_orientation_sine_quantized_abs(-heading_0) * 100.0 + position_y, 1, 3);     \
            ++count_0;                                                                             \
        }                                                                                          \
        if (sequence_time >= spawn_params[SpawnParamDuration1]) {                                  \
            params[SpawnParamHeading] = 0;                                                         \
            params[SpawnParamSpeed] = 0;                                                           \
            params[SpawnParamVariant] = 0;                                                         \
            SPAWN_UNPARENTED(YoumuObjectHanshaGekaiZanB, 1, 3);                                    \
            float fragments[3];                                                                    \
            for (int n = 0; n < 6; ++n) {                                                          \
                fragments[SpawnParamHeading] = RANDOM_FLOAT(360);                                  \
                fragments[SpawnParamSpeed] = static_cast<float>(RANDOM_FLOAT(50) * 0.1f) + 10.0;   \
                fragments[SpawnParamVariant] = 1;                                                  \
                spawn_unparented_related_object(YoumuObjectHanshaGekaiZanB, position_x,            \
                                                position_y, facing, 1, fragments, 3);              \
            }                                                                                      \
            params[SpawnParamGrowth1] = 0.5f;                                                      \
            params[SpawnParamVariant] = final_kind;                                                \
            SPAWN_UNPARENTED(YoumuObjectHanshaGekaiZanB, 1, 3);                                    \
            params[SpawnParamVariant] = 1;                                                         \
            SPAWN_UNPARENTED(YoumuObjectHanshaGekaiZanB, 1, 3);                                    \
            if (!hard_only || g_battle_difficulty == DifficultyLunatic) {                          \
                for (int n = 0; n < 4; ++n) {                                                      \
                    fragments[SpawnParamHeading] = RANDOM_FLOAT(360);                              \
                    fragments[SpawnParamSpeed] =                                                   \
                        static_cast<float>(RANDOM_FLOAT(50) * 0.1f) + 5.0;                         \
                    fragments[SpawnParamVariant] = 7;                                              \
                    spawn_unparented_related_object(YoumuObjectHanshaGekaiZanB, position_x,        \
                                                    position_y, facing, 1, fragments, 3);          \
                }                                                                                  \
            }                                                                                      \
            owner_character->play_character_sound(4);                                              \
            RETIRE_AND_RETURN();                                                                   \
        }                                                                                          \
    }
} // namespace th105

void YoumuObject::update_action()
{
    float params[5];
    switch (current_action) {
    case YoumuObjectShotB:
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 0) {
            if (owner_character->current_action > FighterLastBeforeHitReaction &&
                owner_character->current_action < FighterStandingGuardFirst)
                RETIRE_AND_RETURN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            if (sequence_time % 2 == 0) {
                owner_character->play_character_sound(0);
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 2;
                params[SpawnParamLimit3] = 0;
                params[SpawnParamHeading4] = spawn_params[SpawnParamHeading4];
                SPAWN_UNPARENTED(YoumuObjectShotB, 1, 5);
                params[SpawnParamVariant] = 3;
                SPAWN_UNPARENTED(YoumuObjectShotB, 1, 5);
                ++count_0;
            }
            if (count_0 >= spawn_params[SpawnParamLimit3])
                RETIRE_AND_RETURN();
        }
        if (sequence_index == 1) {
            if (frame_index == 0) {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                    RETIRE_AND_RETURN();
                spawn_params[SpawnParamSpeed] += 0.5;
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    attack_state.remaining_hits = 0;
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1200.0f, -120.0))
                    RETIRE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            } else {
                scale_y = scale_x = static_cast<float>(scale_x - 0.01f);
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            }
        }
        if (sequence_index == 2) {
            angle_0 += 5.0;
            if (angle_0 > 90.0f)
                angle_0 = 90;
            growth_1 -= 0.005f;
            scale_y = scale_x =
                static_cast<float>(lookup_orientation_cosine_quantized_abs(angle_0) + growth_1);
            if (sequence_time >= 18) {
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            } else {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                    RETIRE_AND_RETURN();
            }
            if (sequence_time == 18) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 5;
                params[SpawnParamVariant] = 1;
                params[SpawnParamLimit3] = 0;
                params[SpawnParamHeading4] = spawn_params[SpawnParamHeading4];
                SPAWN_UNPARENTED(YoumuObjectShotB, 1, 5);
            }
        }
        if (sequence_index == 3) {
            scale_y = scale_x = static_cast<float>(scale_x + 0.25);
            if (color_alpha >= 20)
                color_alpha -= 20;
            else
                RETIRE_AND_RETURN();
            color_green -= 20;
            color_red -= 20;
        }
        FRAME_EXIT();
    case YoumuObjectPhantomChildA:
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 0) {
            if (frame_index == 0) {
                if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 3))
                    RETIRE_AND_RETURN();
                spawn_params[SpawnParamSpeed] += 0.5;
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    attack_state.remaining_hits = 0;
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1200.0f, -120.0))
                    RETIRE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            } else {
                scale_y = scale_x = static_cast<float>(scale_x - 0.01f);
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            }
        }
        if (sequence_index == 1) {
            scale_y = scale_x = static_cast<float>(scale_x * 0.9f);
            if (sequence_time == 0) {
                params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                params[SpawnParamSpeed] = 6;
                params[SpawnParamVariant] = 0;
                SPAWN_UNPARENTED(YoumuObjectPhantomChildA, 1, 3);
            }
            if (sequence_time >= 0) {
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            }
        }
        if (sequence_index == 2) {
            scale_y = scale_x = static_cast<float>(scale_x + 0.25);
            if (color_alpha >= 40)
                color_alpha -= 40;
            else
                RETIRE_AND_RETURN();
            color_green -= 40;
            color_red -= 40;
        }
        FRAME_EXIT();
    case YoumuObjectHanshaGekaiZanA:
        attack_state.skill_index = YoumuLevelHanshaGekaiZan;
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 0) {
            if (attack_state.collision_result == CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (frame_index == 5) {
                --count_0;
                if (attack_state.remaining_hits == 0 || count_0 <= 0 ||
                    ((owner_character->current_action == YoumuSkillHanshaGekaiZan ||
                      owner_character->current_action == YoumuSkillHanshaGekaiZan + SkillStrong) &&
                     owner_character->frame_index == 0)) {
                    next_sequence_frame();
                    return;
                }
            }
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 0))
                RETIRE_AND_RETURN();
            rotation_z += 30.0;
        }
        if (sequence_index == 1) {
            if (attack_state.collision_result == CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (frame_index == 5) {
                --count_0;
                if (attack_state.collision_result != 0 && ++count_1 >= 6) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                }
                if (attack_state.remaining_hits == 0 || count_0 <= 0 ||
                    ((owner_character->current_action == YoumuSkillHanshaGekaiZan ||
                      owner_character->current_action == YoumuSkillHanshaGekaiZan + SkillStrong) &&
                     owner_character->frame_index == 0)) {
                    set_sequence_frame(7);
                    return;
                }
                if (sequence_time >= 15) {
                    next_sequence_frame();
                    return;
                }
            }
            if (frame_index == 6) {
                --count_0;
                if (attack_state.collision_result != 0 && ++count_1 >= 6) {
                    count_1 = 0;
                    attack_state.collision_result = 0;
                }
                if (attack_state.remaining_hits == 0 || count_0 <= 0 ||
                    ((owner_character->current_action == YoumuSkillHanshaGekaiZan ||
                      owner_character->current_action == YoumuSkillHanshaGekaiZan + SkillStrong) &&
                     owner_character->frame_index == 0)) {
                    next_sequence_frame();
                    return;
                }
            }
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 0, 0))
                RETIRE_AND_RETURN();
            rotation_z += 30.0;
        }
        velocity_x *= 0.95f;
        if (velocity_x < 0.1f)
            velocity_x = 0.1f;
        position_x += facing * velocity_x;
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            retire();
        return;
    case YoumuObjectGengetsuZan:
        attack_state.skill_index = YoumuLevelGengetsuZan;
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 0) {
            if (owner_character->current_action != YoumuSkillGengetsuZan &&
                owner_character->current_action != YoumuSkillGengetsuZan + SkillStrong)
                RETIRE_AND_RETURN();
            position_x = facing * owner_character->velocity_x + owner_character->position_x;
            position_y = owner_character->velocity_y + owner_character->position_y;
        }
        if (sequence_index == 1) {
            if (owner_character->current_action != YoumuSkillGengetsuZan &&
                owner_character->current_action != YoumuSkillGengetsuZan + SkillStrong)
                RETIRE_AND_RETURN();
            position_x = facing * owner_character->velocity_x + owner_character->position_x;
            position_y = owner_character->velocity_y + owner_character->position_y;
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            retire();
        return;
    case YoumuObjectShoujiRutenZan:
        attack_state.skill_index = YoumuLevelShoujiRutenZan;
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 0) {
            if (owner_character->current_action != YoumuSkillShoujiRutenZan)
                RETIRE_AND_RETURN();
            if (owner_character->sequence_index == 0) {
                position_x = facing * owner_character->velocity_x + owner_character->position_x;
                position_y = owner_character->velocity_y + owner_character->position_y;
            }
        }
        if (sequence_index == 1) {
            if (owner_character->current_action != YoumuSkillShoujiRutenZan)
                RETIRE_AND_RETURN();
            if (owner_character->sequence_index == 1) {
                position_x = facing * owner_character->velocity_x + owner_character->position_x;
                position_y = owner_character->velocity_y + owner_character->position_y;
            }
        }
        if (sequence_index == 0) {
            if (owner_character->current_action != YoumuSkillShoujiRutenZan)
                RETIRE_AND_RETURN();
            if (owner_character->sequence_index == 2 || owner_character->sequence_index == 7) {
                position_x = facing * owner_character->velocity_x + owner_character->position_x;
                position_y = owner_character->velocity_y + owner_character->position_y;
            }
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            retire();
        return;
    case YoumuObjectPhantomChildB:
        switch (sequence_index) {
        case 0:
            if (color_alpha < 8)
                RETIRE_AND_RETURN();
            scale_y = scale_x = static_cast<float>(scale_x * 0.99f);
            velocity_y -= 0.15f;
            color_alpha -= 8;
            break;
        case 1:
            if (color_alpha < 20)
                RETIRE_AND_RETURN();
            rotation_z += 15.0;
            scale_y = scale_x = static_cast<float>(scale_x + 0.05f);
            color_alpha -= 20;
            break;
        }
        STEP_POSITION();
        FRAME_EXIT();
    case YoumuObjectKekkaFuzaZan:
        attack_state.skill_index = YoumuLevelKekkaFuzaZan;
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index <= 1) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5))
                RETIRE_AND_RETURN();
            if (attack_state.collision_result == CollisionGrazed) {
                if (++graze_count < 10) {
                    ++attack_state.remaining_hits;
                    attack_state.collision_result = 0;
                } else {
                    attack_state.remaining_hits = 0;
                    select_sequence(2);
                    return;
                }
            }
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_0 >= 7) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            velocity_x -= 0.5;
            if (velocity_x < 5.0f)
                velocity_x = 5;
            if (attack_state.remaining_hits <= 0 || sequence_time >= 120) {
                select_sequence(2);
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x -= 0.2f;
            if (velocity_x < 0.0f)
                velocity_x = 0;
        }
        if (sequence_index <= 4 && sequence_index >= 3) {
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 3, 5))
                RETIRE_AND_RETURN();
            if (attack_state.collision_result == CollisionGrazed) {
                if (++graze_count < 10) {
                    ++attack_state.remaining_hits;
                    attack_state.collision_result = 0;
                } else {
                    attack_state.remaining_hits = 0;
                    select_sequence(5);
                    return;
                }
            }
            if (attack_state.collision_result != 0 && attack_state.remaining_hits > 0 &&
                ++count_0 >= 7) {
                count_0 = 0;
                attack_state.collision_result = 0;
            }
            velocity_x -= 0.5;
            if (velocity_x < 5.0f)
                velocity_x = 5;
            if (attack_state.remaining_hits <= 0 || sequence_time >= 120) {
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 5) {
            velocity_x -= 0.2f;
            if (velocity_x < 0.0f)
                velocity_x = 0;
        }
        if (position_x > 1500.0f || position_x < -300.0f)
            RETIRE_AND_RETURN();
        STEP_POSITION();
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            retire();
        return;
    case YoumuObjectShinshouZan:
        if (flag_0 == 0) {
            if ((owner_character->current_action != YoumuSkillShinshouZan &&
                 owner_character->current_action != YoumuSkillShinshouZan + SkillStrong) ||
                owner_character->frame_index >= 7) {
                flag_0 = 1;
                velocity_x = owner_character->velocity_x;
            }
            position_x = owner_character->position_x;
            position_y = owner_character->position_y;
        } else {
            if (velocity_x < 0.0f)
                velocity_x = 0;
            velocity_x *= 0.98f;
            position_x += facing * velocity_x;
            if (color_alpha < 10)
                RETIRE_AND_RETURN();
            scale_y *= 0.92f;
            scale_x += 0.05f;
            color_alpha -= 10;
        }
        FRAME_EXIT();
    case YoumuObjectPhantomChildC:
        switch (sequence_index) {
        case 0:
            if (attack_state.collision_result == CollisionGrazed) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            set_attack_bounds(static_cast<int>(scale_x * -80.0), static_cast<int>(scale_y * 80.0),
                              static_cast<int>(scale_x * 80.0), static_cast<int>(scale_y * -80.0),
                              0, 0, 0);
            if (color_alpha >= 8)
                color_alpha -= 8;
            else
                RETIRE_AND_RETURN();
            if (color_alpha <= 64)
                attack_state.remaining_hits = 0;
            scale_x += spawn_params[SpawnParamGrowth1];
            spawn_params[SpawnParamGrowth1] -= 0.15f;
            if (spawn_params[SpawnParamGrowth1] < 0.02f)
                spawn_params[SpawnParamGrowth1] = 0.02f;
            scale_y = scale_x;
            break;
        case 1:
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            rotation_z += spin_0;
            spin_0 *= 0.98f;
            scale_x += 0.1f;
            scale_y *= 0.85f;
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            scale_y = scale_x = static_cast<float>(scale_x * 0.98f);
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        }
        STEP_POSITION();
        FRAME_EXIT();
    case YoumuObjectUnlistedSkill:
        attack_state.skill_index = YoumuLevelSlot0Form2;
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 0) {
            if (attack_state.collision_result == 0) {
                if (owner_character->current_action > FighterLastBeforeHitReaction &&
                    owner_character->current_action < FighterStandingGuardFirst) {
                    for (int n = 0; n < 3; ++n)
                        emit_effect(CommonEffectSmallOrb, position_x, position_y,
                                    static_cast<unsigned char>(facing), 1);
                    RETIRE_AND_RETURN();
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 800.0, -120.0))
                    RETIRE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            } else {
                scale_y = scale_x = static_cast<float>(scale_x - 0.01f);
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            }
        }
        STEP_POSITION();
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            retire();
        return;
    case YoumuObjectKeiganKen:
        if (attack_state.collision_result == CollisionClashOverpowered ||
            (owner_character->current_action != YoumuSkillAshikiTama &&
             owner_character->current_action != YoumuSkillAshikiTama + SkillStrong))
            RETIRE_AND_RETURN();
        position_relative_to_owner_offsets(150, 115);
        if (advance_animation())
            retire();
        if (frame_timer == 0 && frame_index == 3)
            scale_x = 6;
        return;
    case YoumuObjectPhantomChildD:
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        switch (sequence_index) {
        case 0:
            if (scatter_if_owner_hit(ScatterOnOwnerHit, 1, 5))
                RETIRE_AND_RETURN();
            count_projectile_graze(4);
            if (OUTSIDE_BOUNDS(1480.0f, -200.0, 1300.0f, -200.0))
                RETIRE_AND_RETURN();
            if (sequence_time % 3 == 0) {
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = RANDOM_FLOAT(60) * 0.1f + 5.0;
                params[SpawnParamVariant] = 3;
                SPAWN_UNPARENTED(YoumuObjectPhantomChildD, 1, 3);
            }
            if (attack_state.remaining_hits <= 0) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED(YoumuObjectPhantomChildD, 1, 3);
                for (int n = 0; n < 6; ++n) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(360);
                    params[SpawnParamSpeed] = RANDOM_FLOAT(60) * 0.1f + 3.0;
                    params[SpawnParamVariant] = 1;
                    SPAWN_UNPARENTED(YoumuObjectPhantomChildD, 1, 3);
                }
                RETIRE_AND_RETURN();
            }
            scale_y = scale_x = static_cast<float>(
                lookup_orientation_cosine_quantized_abs(static_cast<float>(sequence_time * 6.0)) *
                    0.2f +
                0.8f);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 1:
            rate_0 *= 0.9f;
            if (rate_0 <= 0.02f)
                rate_0 = 0.02f;
            scale_y = scale_x = static_cast<float>(scale_x + rate_0);
            if (sequence_time >= 2) {
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        case 2:
            scale_x += 0.01f;
            scale_y *= 0.95f;
            if (color_alpha >= 20)
                color_alpha -= 20;
            else
                RETIRE_AND_RETURN();
            break;
        case 3:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            STEP_POSITION();
            break;
        case 4:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] *= 0.9f;
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            STEP_POSITION();
            break;
        }
        FRAME_EXIT();
    case YoumuObjectGenseiZan:
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            retire();
        return;
    case YoumuObjectMeisouZan:
        if (attack_state.collision_result == CollisionClashOverpowered ||
            owner_character->current_action != YoumuSpellMeisouZan)
            RETIRE_AND_RETURN();
        position_x = facing * owner_character->velocity_x + owner_character->position_x;
        position_y = owner_character->velocity_y + owner_character->position_y;
        if (owner_character->attack_state.hit_stop == 0) {
            if (advance_animation())
                retire();
        }
        return;
    case YoumuObjectYuumeiNoKurin:
        switch (sequence_index) {
        case 0:
            scale_y = scale_x = static_cast<float>(scale_x + 0.4f);
            if (sequence_time >= 5) {
                if (color_alpha > 25)
                    color_alpha -= 25;
                else
                    RETIRE_AND_RETURN();
                color_green -= 25;
                color_blue -= 25;
            }
            break;
        case 1:
            rotation_z += spin_0;
            spin_0 *= 0.98f;
            if (spin_0 <= 0.1f)
                spin_0 = 0.1f;
            scale_y = scale_x = static_cast<float>(growth_1 + scale_x);
            growth_1 *= 0.9f;
            if (color_alpha > 5)
                color_alpha -= 5;
            else
                RETIRE_AND_RETURN();
            break;
        }
        FRAME_EXIT();
    case YoumuObjectMiraiEigouZan:
        if (attack_state.collision_result == CollisionClashOverpowered)
            RETIRE_AND_RETURN();
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], 100);
            scale_x += 0.2f;
            scale_y -= 0.1f;
            if (scale_y <= 0.0f)
                RETIRE_AND_RETURN();
            STEP_POSITION();
        }
        if (sequence_index == 3) {
            scale_x += 0.1f;
            scale_y *= 0.98f;
            if (sequence_time >= 5) {
                if (color_alpha >= 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
            }
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            retire();
        return;
    case YoumuObjectMeishinJikouZan:
        if (attack_state.collision_result == CollisionClashOverpowered ||
            owner_character->current_action != YoumuSpellMeishinJikouZan)
            RETIRE_AND_RETURN();
        position_x = facing * owner_character->velocity_x + owner_character->position_x;
        position_y = owner_character->velocity_y + owner_character->position_y;
        if (owner_character->attack_state.hit_stop == 0) {
            if (advance_animation())
                retire();
        }
        return;
    case YoumuObjectYuumeiGumonji:
        switch (sequence_index) {
        case 0:
            scale_y = scale_x = static_cast<float>(scale_x + 0.4f);
            if (sequence_time >= 15) {
                if (color_alpha > 20)
                    color_alpha -= 20;
                else
                    RETIRE_AND_RETURN();
                color_green -= 20;
                color_blue -= 20;
            }
            break;
        case 1:
            rotation_z += spin_0;
            spin_0 *= 0.98f;
            if (spin_0 <= 0.1f)
                spin_0 = 0.1f;
            scale_y = scale_x = static_cast<float>(growth_1 + scale_x);
            growth_1 *= 0.9f;
            if (color_alpha > 5)
                color_alpha -= 5;
            else
                RETIRE_AND_RETURN();
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], 6);
            scale_x += 0.05f;
            scale_y *= 0.99f;
            if (sequence_time >= 10) {
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        }
        FRAME_EXIT();
    case YoumuObjectOukaSenSen:
        switch (sequence_index) {
        case 0:
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (frame_index >= 1) {
                if (color_alpha >= 15)
                    color_alpha -= 15;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 1:
            velocity_y -= 0.2f;
            velocity_x *= 0.98f;
            rotation_z += rate_0;
            rate_0 *= 0.95f;
            scale_y = scale_x = static_cast<float>(scale_x + 0.001f);
            if (color_alpha >= 5) {
                STEP_POSITION();
                color_alpha -= 5;
            } else
                RETIRE_AND_RETURN();
            break;
        case 2:
            scale_y += rate_0;
            rate_0 *= 0.95f;
            scale_x *= 0.9f;
            if (sequence_time >= 5) {
                if (color_alpha >= 15)
                    color_alpha -= 15;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 4:
            count_projectile_graze(0);
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        case 5:
            if (owner_character->attack_state.health <= 0)
                RETIRE_AND_RETURN();
            if (sequence_time >= spawn_params[SpawnParamDuration1]) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED(YoumuObjectOukaSenSen, 1, 3);
                params[SpawnParamVariant] = 0;
                SPAWN_AT(YoumuObjectOukaSenSen,
                         static_cast<float>(position_x + 100.0 - RANDOM_FLOAT(200)),
                         static_cast<float>(RANDOM_FLOAT(400) + position_y), 1, 3);
                RETIRE_AND_RETURN();
            }
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 1) {
            for (int n = 0; n < 6; ++n) {
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = static_cast<float>(RANDOM_FLOAT(50) * 0.1f) + 5.0;
                params[SpawnParamVariant] = 1;
                SPAWN_UNPARENTED(YoumuObjectOukaSenSen, 1, 3);
            }
        }
        return;
    case YoumuObjectJoubutsuTokudatsuZan:
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
            if (count_0 % 20 == 0 && sequence_index < 2) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 3;
                SPAWN_AT(YoumuObjectJoubutsuTokudatsuZan,
                         static_cast<float>(facing * 110 + position_x), position_y, 1, 3);
            }
            ++count_0;
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (attack_state.collision_result != 0 && ++count_1 >= 5) {
                count_1 = 0;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (sequence_index <= 1) {
                params[SpawnParamHeading] = RANDOM_FLOAT(40) - 100.0;
                params[SpawnParamSpeed] = RANDOM_FLOAT(25) + 5.0;
                params[SpawnParamVariant] = 4;
                SPAWN_AT(YoumuObjectJoubutsuTokudatsuZan,
                         static_cast<float>(facing * (RANDOM_FLOAT(150) + 25.0) + position_x),
                         static_cast<float>(position_y + 50.0), 1, 3);
                position_relative_to_owner_offsets(50, 0);
                if (sequence_index == 1) {
                    if (owner_character->current_action != YoumuSpellJoubutsuTokudatsuZan ||
                        owner_character->frame_index >= 10) {
                        attack_state.remaining_hits = 0;
                        next_sequence_block();
                        return;
                    } else
                        position_relative_to_owner_offsets(50, 0);
                }
            }
            break;
        case 3:
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (color_alpha >= 15)
                color_alpha -= 15;
            else
                RETIRE_AND_RETURN();
            break;
        case 4:
            velocity_y -= 0.4f;
            velocity_x *= 0.99f;
            rotation_z += spin_0;
            spin_0 *= 0.98f;
            if (sequence_time >= 60) {
                if (color_alpha >= 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            retire();
        return;
    case Youmu::PHANTOM_OBJECT:
        attack_state.opponent = owner_character->attack_state.opponent;
        if (sequence_index != 1 && sequence_index != 4 && sequence_index != 6 &&
            sequence_index != 7 &&
            (owner_character->current_action == YoumuSpellYuumeiNoKurin ||
             owner_character->current_action == YoumuSpellYuumeiGumonji)) {
            attack_state.health = 0;
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            select_sequence(6);
            degrees_0 = 0;
            ignores_time_stop = 1;
            return;
        }
        switch (sequence_index) {
        case 0:
            color_alpha = owner_character->color_alpha;
            attack_state.skill_index = NoSkillIndex;
            owner_character->phantom_command_status = 0;
            facing = owner_character->facing;
            if (owner_character->current_action == YoumuSenSenSankaPattern &&
                (owner_character->sequence_index == 1 || owner_character->sequence_index == 2)) {
                velocity_x += 1.5;
                velocity_y = 0;
                if (position_x > 1380.0f || position_x < -100.0)
                    velocity_x = 0;
            } else if (owner_character->phantom_follow_opponent_ticks == 0) {
                if (facing == 1)
                    velocity_x = (owner_character->position_x - 100.0 - position_x) * 0.025f;
                if (facing == -1)
                    velocity_x = (owner_character->position_x + 100.0 - position_x) * -0.025f;
                velocity_y = (owner_character->position_y + 200.0 - position_y) * 0.025f;
            } else {
                if (facing == 1)
                    velocity_x = (attack_state.opponent->position_x - 100.0 - position_x) * 0.025f;
                if (facing == -1)
                    velocity_x = (attack_state.opponent->position_x + 100.0 - position_x) * -0.025f;
                velocity_y = (attack_state.opponent->position_y + 200.0 - position_y) * 0.025f;
            }
            degrees_0 += 2;
            if (degrees_0 >= 360)
                degrees_0 -= 360;
            scale_y = scale_x = static_cast<float>(
                lookup_orientation_sine_quantized_abs(static_cast<float>(degrees_0)) * 0.2f + 1.0);
            if (degrees_0 % 10 == 0) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 1;
                SPAWN_AT(Youmu::PHANTOM_OBJECT,
                         static_cast<float>(RANDOM_FLOAT(50) - 25.0 + position_x),
                         static_cast<float>(RANDOM_FLOAT(50) - 25.0 + position_y), -1, 3);
            }
            if (owner_character->phantom_command == Youmu::PHANTOM_SPIRAL_SHOT) {
                attack_state.health = 0;
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                select_sequence(2);
                degrees_0 = 0;
                owner_character->play_character_sound(1);
                return;
            }
            if (owner_character->phantom_command == Youmu::PHANTOM_DASH) {
                attack_state.health = 0;
                attack_state.collision_result = 0;
                draw_layer = 1;
                attack_state.remaining_hits = 1;
                spawn_params[SpawnParamHeading] = -atan2_degrees(
                    static_cast<float>(attack_state.opponent->position_y - position_y + 100.0),
                    static_cast<float>(facing * (attack_state.opponent->position_x - position_x)));
                if (spawn_params[SpawnParamHeading] > 10.0f)
                    spawn_params[SpawnParamHeading] = 10;
                if (spawn_params[SpawnParamHeading] < -10.0f)
                    spawn_params[SpawnParamHeading] = -10;
                spawn_params[SpawnParamSpeed] = 40;
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                select_sequence(3);
                attack_state.skill_index = NoSkillIndex;
                degrees_0 = 0;
                owner_character->play_character_sound(2);
                return;
            }
            if (owner_character->phantom_command == Youmu::PHANTOM_DELAYED_SPIRAL_SHOT) {
                attack_state.health = 0;
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                select_sequence(5);
                degrees_0 = 0;
                owner_character->play_character_sound(1);
                return;
            }
            if (owner_character->phantom_command == Youmu::PHANTOM_DASH_AND_FOLLOW) {
                attack_state.health = 0;
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                draw_layer = 1;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                spawn_params[SpawnParamHeading] = -atan2_degrees(
                    static_cast<float>(attack_state.opponent->position_y - position_y + 100.0),
                    static_cast<float>(facing * (attack_state.opponent->position_x - position_x)));
                if (spawn_params[SpawnParamHeading] > 10.0f)
                    spawn_params[SpawnParamHeading] = 10;
                if (spawn_params[SpawnParamHeading] < -10.0f)
                    spawn_params[SpawnParamHeading] = -10;
                spawn_params[SpawnParamSpeed] = 40;
                select_sequence(8);
                attack_state.skill_index = YoumuLevelYorimashiNoBaku;
                degrees_0 = 0;
                owner_character->play_character_sound(2);
                return;
            }
            if (owner_character->phantom_command == Youmu::PHANTOM_SHOT_BARRAGE) {
                attack_state.health = 0;
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                select_sequence(9);
                degrees_0 = 0;
                owner_character->play_character_sound(1);
                return;
            }
            if (owner_character->phantom_command == Youmu::PHANTOM_ANGLE_SWEEP) {
                attack_state.health = 0;
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                select_sequence(10);
                angle_0 = 0;
                degrees_0 = 0;
                owner_character->play_character_sound(1);
                return;
            }
            if (owner_character->phantom_command == Youmu::PHANTOM_STORY_CENTER) {
                select_sequence(11);
                degrees_0 = 0;
                return;
            }
            break;
        case 1:
            if (color_alpha >= 13)
                color_alpha -= 13;
            else
                RETIRE_AND_RETURN();
            scale_y = scale_x = static_cast<float>(scale_x * 0.94f);
            velocity_y -= 0.1f;
            break;
        case 2:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            owner_character->phantom_command_status = 1;
            velocity_x *= 0.5;
            velocity_y *= 0.5;
            if (sequence_time >= 10 && sequence_time % 5 == 0 && count_0 <= 10) {
                owner_character->play_character_sound(0);
                params[SpawnParamHeading] = static_cast<float>(count_0 * 20);
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 1;
                SPAWN_AT(
                    YoumuObjectPhantomChildA,
                    static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 50.0 *
                            facing +
                        position_x),
                    static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                        position_y),
                    1, 3);
                params[SpawnParamHeading] = count_0 * 20 + 180.0;
                SPAWN_AT(
                    YoumuObjectPhantomChildA,
                    static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 50.0 *
                            facing +
                        position_x),
                    static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                        position_y),
                    1, 3);
                ++count_0;
            }
            if ((owner_character->current_action > FighterLastBeforeHitReaction &&
                 owner_character->current_action < FighterStandingGuardFirst) ||
                sequence_time >= 90) {
                owner_character->phantom_command_status = 0;
                select_sequence(0);
                count_0 = 0;
                return;
            }
            break;
        case 3:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            count_projectile_graze(0);
            if (attack_state.health <= -1) {
                attack_state.remaining_hits = 0;
                spawn_params[SpawnParamSpeed] = 0;
                velocity_x = 0;
                velocity_y = 0;
                select_sequence(0);
                draw_layer = -1;
                owner_character->phantom_command_status = 0;
                return;
            }
            if (sequence_time >= 14 || position_x > 1380.0f || position_x < -100.0) {
                spawn_params[SpawnParamSpeed] -= 4.0;
                if (spawn_params[SpawnParamSpeed] <= 0.0f) {
                    velocity_x = 0;
                    velocity_y = 0;
                    select_sequence(0);
                    draw_layer = -1;
                    owner_character->phantom_command_status = 0;
                    return;
                }
            } else {
                params[SpawnParamHeading] = spawn_params[SpawnParamSpeed];
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED(Youmu::PHANTOM_OBJECT, 1, 3);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 4:
            if (color_alpha >= 20)
                color_alpha -= 20;
            else
                RETIRE_AND_RETURN();
            rotation_z += 15.0;
            scale_y = scale_x = static_cast<float>(scale_x + 0.05f);
            break;
        case 5:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            owner_character->phantom_command_status = 1;
            velocity_x *= 0.5;
            velocity_y *= 0.5;
            if (sequence_time >= 30 && sequence_time % 5 == 0 && count_0 <= 17) {
                owner_character->play_character_sound(0);
                params[SpawnParamHeading] = static_cast<float>(count_0 * 25);
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 1;
                SPAWN_AT(
                    YoumuObjectPhantomChildA,
                    static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 50.0 *
                            facing +
                        position_x),
                    static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                        position_y),
                    1, 3);
                params[SpawnParamHeading] = count_0 * 25 + 180.0;
                SPAWN_AT(
                    YoumuObjectPhantomChildA,
                    static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 50.0 *
                            facing +
                        position_x),
                    static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 50.0 +
                        position_y),
                    1, 3);
                ++count_0;
            }
            if ((owner_character->current_action > FighterLastBeforeHitReaction &&
                 owner_character->current_action < FighterStandingGuardFirst) ||
                sequence_time >= 90) {
                owner_character->phantom_command_status = 0;
                select_sequence(0);
                count_0 = 0;
                return;
            }
            break;
        case 6:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            owner_character->phantom_command_status = 1;
            draw_layer = 1;
            if (owner_character->current_action != YoumuSpellYuumeiNoKurin &&
                owner_character->current_action != YoumuSpellYuumeiGumonji) {
                owner_character->phantom_command_status = 0;
                color_mode = ColorModeNormal;
                select_sequence(0);
                draw_layer = -1;
                degrees_0 = 0;
                return;
            }
            if (owner_character->phantom_mimic_ticks > 0) {
                draw_layer = -1;
                color_alpha = 128;
                select_sequence(7);
                return;
            }
            facing = owner_character->facing;
            if (facing == 1)
                velocity_x = (owner_character->position_x - position_x) * 0.1f;
            if (facing == -1)
                velocity_x = (owner_character->position_x - position_x) * -0.1f;
            velocity_y = (owner_character->position_y + 100.0 - position_y) * 0.1f;
            break;
        case 7:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            owner_character->phantom_command_status = 1;
            if (owner_character->phantom_mimic_ticks > 0) {
                color_mode = ColorModeGrayscale;
                apply_delayed_owner_pose(10);
                return;
            }
            owner_character->phantom_command_status = 0;
            ignores_time_stop = 0;
            color_mode = ColorModeNormal;
            color_alpha = 255;
            select_sequence(0);
            degrees_0 = 0;
            return;
        case 8:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            count_projectile_graze(0);
            if (attack_state.collision_result == CollisionHitConfirm)
                owner_character->phantom_follow_opponent_ticks = 180;
            if (sequence_time >= 14 || position_x > 1380.0f || position_x < -100.0 ||
                attack_state.health <=
                    (-1 - owner_character->skill_levels[YoumuLevelYorimashiNoBaku]) * 500) {
                attack_state.remaining_hits = 0;
                spawn_params[SpawnParamSpeed] = 0;
                velocity_x = 0;
                velocity_y = 0;
                select_sequence(0);
                draw_layer = -1;
                owner_character->phantom_command_status = 0;
                return;
            }
            params[SpawnParamHeading] = spawn_params[SpawnParamSpeed];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_UNPARENTED(YoumuObjectPhantomChildB, 1, 3);
            if (sequence_time % 2 == 0) {
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 0;
                SPAWN_AT(YoumuObjectPhantomChildB,
                         static_cast<float>(position_x + 50.0 - RANDOM_FLOAT(100)),
                         static_cast<float>(position_y + 50.0 - RANDOM_FLOAT(100)), 1, 3);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            break;
        case 9:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            owner_character->phantom_command_status = 1;
            velocity_x *= 0.5;
            velocity_y *= 0.5;
            if (sequence_time >= 10) {
                velocity_x = 0;
                velocity_y = 0;
                if (count_0 <= 4) {
                    if (sequence_time % 7 == 0) {
                        params[SpawnParamHeading] = static_cast<float>(count_0 * 20);
                        params[SpawnParamGrowth1] = 0.5f;
                        if (owner_character->skill_levels[YoumuLevelAshikiTama] >= 3)
                            params[SpawnParamGrowth1] = 0.6f;
                        params[SpawnParamVariant] = 0;
                        SPAWN_UNPARENTED(YoumuObjectPhantomChildC, 1, 3);
                        ++count_0;
                    }
                    if (sequence_time % 10 == 0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = 0;
                        params[SpawnParamVariant] = 1;
                        SPAWN_UNPARENTED(YoumuObjectPhantomChildC, 1, 3);
                    }
                    if (sequence_time % 2 == 0) {
                        params[SpawnParamHeading] = RANDOM_FLOAT(360);
                        params[SpawnParamSpeed] = RANDOM_FLOAT(60) * 0.1f + 10.0;
                        params[SpawnParamVariant] = 2;
                        SPAWN_UNPARENTED(YoumuObjectPhantomChildC, 1, 3);
                    }
                }
            }
            if ((owner_character->current_action > FighterLastBeforeHitReaction &&
                 owner_character->current_action < FighterStandingGuardFirst) ||
                sequence_time >= 120) {
                owner_character->phantom_command_status = 0;
                select_sequence(0);
                count_0 = 0;
                return;
            }
            break;
        case 10:
            owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
            owner_character->phantom_command_status = 1;
            velocity_x *= 0.5;
            velocity_y *= 0.5;
            if (sequence_time >= 5) {
                velocity_x = 0;
                velocity_y = 0;
                int limit;
                if (owner_character->skill_levels[YoumuLevelKushibiHanshin] <= 3)
                    limit = 3;
                if (owner_character->skill_levels[YoumuLevelKushibiHanshin] <= 1)
                    limit = 2;
                if (owner_character->skill_levels[YoumuLevelKushibiHanshin] >= 4)
                    limit = 4;
                if (count_0 <= limit && sequence_time % 7 == 0) {
                    params[SpawnParamHeading] = 30.0 - angle_0;
                    params[SpawnParamSpeed] = 15;
                    params[SpawnParamVariant] = 0;
                    SPAWN_UNPARENTED(YoumuObjectPhantomChildD, 1, 3);
                    ++count_0;
                    angle_0 += 10.0;
                    owner_character->play_character_sound(0);
                }
            }
            if ((owner_character->current_action > FighterLastBeforeHitReaction &&
                 owner_character->current_action < FighterStandingGuardFirst) ||
                sequence_time >= 150) {
                owner_character->phantom_command_status = 0;
                select_sequence(0);
                count_0 = 0;
                return;
            }
            break;
        case 11:
            attack_state.skill_index = NoSkillIndex;
            owner_character->phantom_command_status = 0;
            facing = -1;
            velocity_x = ((640.0 - position_x) / 30.0) * -1.0;
            velocity_y = (350.0 - position_y) / 30.0;
            if (velocity_x > 30.0)
                velocity_x = 30;
            if (velocity_x < -30.0)
                velocity_x = -30;
            if (velocity_y > 30.0)
                velocity_y = 30;
            if (velocity_y < -30.0)
                velocity_y = -30;
            degrees_0 += 2;
            if (degrees_0 >= 360)
                degrees_0 -= 360;
            scale_y = scale_x = static_cast<float>(
                lookup_orientation_sine_quantized_abs(static_cast<float>(degrees_0)) * 0.2f + 1.0);
            if (degrees_0 % 10 == 0) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 1;
                SPAWN_AT(Youmu::PHANTOM_OBJECT,
                         static_cast<float>(RANDOM_FLOAT(50) - 25.0 + position_x),
                         static_cast<float>(RANDOM_FLOAT(50) - 25.0 + position_y), -1, 3);
            }
            if (owner_character->current_action != YoumuRoukanMindsEyePattern) {
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                select_sequence(0);
                return;
            }
            if (owner_character->sequence_index == 2) {
                next_sequence_block();
                return;
            }
            break;
        case 12: {
            degrees_0 += 2;
            if (degrees_0 >= 360)
                degrees_0 -= 360;
            scale_y = scale_x = static_cast<float>(
                lookup_orientation_sine_quantized_abs(static_cast<float>(degrees_0)) * 0.2f + 1.0);
            if (degrees_0 % 10 == 0) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 1;
                SPAWN_AT(Youmu::PHANTOM_OBJECT,
                         static_cast<float>(RANDOM_FLOAT(50) - 25.0 + position_x),
                         static_cast<float>(RANDOM_FLOAT(50) - 25.0 + position_y), -1, 3);
            }
            if (owner_character->current_action != YoumuRoukanMindsEyePattern) {
                owner_character->phantom_command = Youmu::PHANTOM_NO_COMMAND;
                select_sequence(0);
                return;
            }
            velocity_x = facing * ((owner_character->position_x - position_x) / 30.0);
            velocity_y = (owner_character->position_y - position_y) / 30.0;
            if (velocity_x > 30.0)
                velocity_x = 30;
            if (velocity_x < -30.0)
                velocity_x = -30;
            if (velocity_y > 30.0)
                velocity_y = 30;
            if (velocity_y < -30.0)
                velocity_y = -30;
            // Neither switch sets these locals for unsupported identifiers.
            int ring_period;
            float ring_shot_count;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                ring_period = 90;
                ring_shot_count = 20;
                break;
            case DifficultyHard:
                ring_period = 90;
                ring_shot_count = 16;
                break;
            case DifficultyNormal:
                ring_period = 120;
                ring_shot_count = 12;
                break;
            case DifficultyEasy:
                ring_period = 150;
                ring_shot_count = 8;
                break;
            }
            if (sequence_time % ring_period == 0) {
                float n = 0;
                if (0.0 < ring_shot_count) {
                    do {
                        params[SpawnParamHeading] = n * 360.0 / ring_shot_count;
                        params[SpawnParamSpeed] = RANDOM_FLOAT(15) * 0.1f + 3.0;
                        params[SpawnParamVariant] = RING_SHOT;
                        SPAWN_UNPARENTED(STORY_SLASH_PATTERN, 1, 3);
                        n += 1.0;
                    } while (n < ring_shot_count);
                }
                params[SpawnParamVariant] = RING_FLASH;
                SPAWN_UNPARENTED(STORY_SLASH_PATTERN, 1, 3);
                owner_character->play_character_sound(1);
            }
            int slash_period;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                slash_period = 120;
                break;
            case DifficultyHard:
                slash_period = 120;
                break;
            case DifficultyNormal:
                slash_period = 120;
                break;
            case DifficultyEasy:
                slash_period = 180;
                break;
            }
            if (sequence_time % slash_period == 0) {
                params[SpawnParamHeading] = RANDOM_FLOAT(80) - 40.0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = SLASH_CHARGE;
                SPAWN_AT(STORY_SLASH_PATTERN, attack_state.opponent->position_x,
                         static_cast<float>(attack_state.opponent->position_y + 100.0), 1, 3);
                owner_character->play_character_sound(50);
            }
            break;
        }
        }
        STEP_POSITION();
        FRAME_EXIT();
    case YoumuObjectMelee:
        switch (sequence_index) {
        case 0:
            if (owner_character->current_action != FighterAttack6A)
                RETIRE_AND_RETURN();
            position_relative_to_owner_offsets(0, 0);
            break;
        case 1:
            if (owner_character->current_action != FighterAttack3A)
                RETIRE_AND_RETURN();
            position_relative_to_owner_offsets(0, 0);
            break;
        }
        if (owner_character->attack_state.hit_stop == 0 && advance_animation())
            RETIRE_AND_RETURN();
        if (frame_timer == 0 && frame_index == 0)
            retire();
        return;
    case YoumuStoryObjectTennyoGaeshi:
        switch (sequence_index) {
        case 0:
            scale_x += 0.01f;
            if (state_0 == 0) {
                if (owner_character->attack_state.health <= 0) {
                    state_0 = 2;
                    return;
                }
                scale_y += 0.1f;
                if (scale_y >= 1.0f) {
                    scale_y = 1;
                    state_0 = 1;
                    attack_state.remaining_hits = 1;
                }
            }
            if (state_0 == 1) {
                if (owner_character->attack_state.health <= 0 || sequence_time >= 90) {
                    state_0 = 2;
                    return;
                }
                set_attack_bounds(
                    0, 10, static_cast<int>(scale_x * 330.0), -10,
                    static_cast<short>(static_cast<int>(spawn_params[SpawnParamHeading])), 0, 0);
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0 && ++count_1 >= 10) {
                    count_1 = 0;
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                }
                if (flag_2 == 0 && owner_character->current_action == YoumuTennyoGaeshiPattern &&
                    owner_character->flag_0 == 1) {
                    flag_2 = 1;
                    float x = static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                            (scale_x * 300.0) * facing +
                        position_x);
                    float y = static_cast<float>(scale_x * 300.0 *
                                                     lookup_orientation_sine_quantized_abs(
                                                         -spawn_params[SpawnParamHeading]) +
                                                 position_y);
                    params[SpawnParamHeading] = -atan2_degrees(
                        static_cast<float>(attack_state.opponent->position_y + 100.0 - y),
                        static_cast<float>(facing * (attack_state.opponent->position_x - x)));
                    params[SpawnParamSpeed] = 2;
                    params[SpawnParamVariant] = 1;
                    SPAWN_AT(YoumuStoryObjectTennyoGaeshi, x, y, 1, 3);
                    params[SpawnParamGrowth1] = 0.5f;
                    params[SpawnParamVariant] = 4;
                    SPAWN_AT(YoumuStoryObjectTennyoGaeshi, x, y, 1, 3);
                    params[SpawnParamGrowth1] = 0.75f;
                    params[SpawnParamVariant] = 4;
                    SPAWN_AT(YoumuStoryObjectTennyoGaeshi, x, y, 1, 3);
                    if (g_battle_difficulty != DifficultyEasy) {
                        angle_1 = RANDOM_FLOAT(9);
                        float count = (g_battle_difficulty == DifficultyNormal) ? 10.0f : 18.0f;
                        float n = 0;
                        if (0.0 < count) {
                            do {
                                params[SpawnParamHeading] =
                                    static_cast<float>(n * (360.0 / count) + angle_1);
                                params[SpawnParamSpeed] = 5;
                                params[SpawnParamVariant] = 2;
                                SPAWN_AT(YoumuStoryObjectTennyoGaeshi, x, y, 1, 3);
                                n += 1.0;
                            } while (n < count);
                        }
                        params[SpawnParamVariant] = 3;
                        SPAWN_AT(YoumuStoryObjectTennyoGaeshi, x, y, 1, 3);
                    }
                }
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.98f;
                if (color_alpha >= 15)
                    color_alpha -= 15;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 1:
            scale_x += 0.1f;
            if (state_0 == 0) {
                if (owner_character->attack_state.health <= 0) {
                    state_0 = 2;
                    return;
                }
                scale_y += 0.2f;
                if (scale_y >= 1.0f) {
                    scale_y = 1;
                    state_0 = 1;
                    attack_state.remaining_hits = 1;
                }
            }
            if (state_0 == 1) {
                if (owner_character->attack_state.health <= 0 || sequence_time >= 90) {
                    state_0 = 2;
                    return;
                }
                set_attack_bounds(
                    0, 10, static_cast<int>(scale_x * 330.0), -10,
                    static_cast<short>(static_cast<int>(spawn_params[SpawnParamHeading])), 0, 0);
                count_projectile_graze(0);
                count_recoverable_clash(0);
                if (attack_state.collision_result != 0) {
                    state_0 = 2;
                    attack_state.remaining_hits = 0;
                }
            }
            if (state_0 == 2) {
                attack_state.remaining_hits = 0;
                scale_y *= 0.99f;
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 2:
            if (frame_index == 0) {
                if (owner_character->attack_state.health <= 0) {
                    next_sequence_frame();
                    attack_state.remaining_hits = 0;
                }
                spawn_params[SpawnParamSpeed] += 0.01f;
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    attack_state.remaining_hits = 0;
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1200.0f, -120.0))
                    RETIRE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            } else {
                scale_y = scale_x = static_cast<float>(scale_x - 0.01f);
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        case 3:
            scale_y = scale_x = static_cast<float>(scale_x * 0.95f);
            if (color_alpha >= 15) {
                color_green -= 15;
                color_alpha -= 15;
                color_red -= 15;
            } else
                RETIRE_AND_RETURN();
            break;
        case 4:
            scale_x += spawn_params[SpawnParamGrowth1];
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            scale_y = scale_x;
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            color_green -= 10;
            color_red -= 10;
            break;
        case 5:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spawn_params[SpawnParamSpeed] -= 0.5;
            if (spawn_params[SpawnParamSpeed] < 0.5f)
                spawn_params[SpawnParamSpeed] = 0.5f;
            position_x += facing * velocity_x;
            position_y += velocity_y * 0.25;
            rotation_z = spin_1 + rotation_z;
            scale_y = scale_x = static_cast<float>(scale_x + 0.02f);
            if (sequence_time >= 0) {
                if (color_alpha > 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        }
        FRAME_EXIT();
    case YoumuObjectHanshaGekaiZanB:
        switch (sequence_index) {
        case 0:
            scale_y = scale_x = static_cast<float>(scale_x + 0.35f);
            if (color_alpha >= 15)
                color_alpha -= 15;
            else if (color_alpha < 15)
                RETIRE_AND_RETURN();
            break;
        case 1:
            velocity_y -= 0.2f;
            velocity_x *= 0.98f;
            rotation_z += spin_0;
            spin_0 *= 0.95f;
            scale_y = scale_x = static_cast<float>(scale_x + 0.001f);
            if (color_alpha >= 5)
                color_alpha -= 5;
            else
                RETIRE_AND_RETURN();
            STEP_POSITION();
            break;
        case 2:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            scale_x += 0.1f;
            scale_y *= 0.98f;
            if (sequence_time < 10)
                break;
            if (color_alpha >= 20)
                color_alpha -= 20;
            else
                RETIRE_AND_RETURN();
            break;
        case 3:
        case 4:
            scale_y = scale_x = static_cast<float>(scale_x + spawn_params[SpawnParamGrowth1]);
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            count_projectile_graze(0);
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        case 5:
            RADIAL_HANSHA_GEKAI_ZAN_B(3, 0);
            break;
        case 6:
            if (owner_character->attack_state.health <= 0)
                RETIRE_AND_RETURN();
            if (sequence_time % interval_1 == 0 && count_0 < limit_2) {
                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                params[SpawnParamSpeed] = 20;
                params[SpawnParamVariant] = 5;
                SPAWN_UNPARENTED(YoumuObjectHanshaGekaiZanB, 1, 3);
                ++count_0;
                if (count_0 >= limit_2)
                    RETIRE_AND_RETURN();
            }
            turn_heading_toward_related(0, 360, 100);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            break;
        case 7:
            if (frame_index == 0) {
                if (owner_character->attack_state.health <= 0) {
                    next_sequence_frame();
                    attack_state.remaining_hits = 0;
                }
                spawn_params[SpawnParamSpeed] *= 0.98f;
                if (spawn_params[SpawnParamSpeed] < 1.0f)
                    spawn_params[SpawnParamSpeed] = 1;
                if (attack_state.collision_result != 0) {
                    next_sequence_frame();
                    attack_state.remaining_hits = 0;
                }
                if (OUTSIDE_BOUNDS(1380.0f, -100.0, 1200.0f, -120.0))
                    RETIRE_AND_RETURN();
                set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
                STEP_POSITION();
            } else {
                scale_y = scale_x = static_cast<float>(scale_x - 0.01f);
                if (color_alpha >= 15) {
                    color_green -= 15;
                    color_alpha -= 15;
                    color_red -= 15;
                } else
                    RETIRE_AND_RETURN();
            }
            break;
        case 8:
            RADIAL_HANSHA_GEKAI_ZAN_B(4, 1);
            break;
        }
        FRAME_EXIT();
    case YoumuStoryObjectSoumokuJoubutsuZan:
        switch (sequence_index) {
        case 0:
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (frame_index >= 1) {
                if (color_alpha >= 15)
                    color_alpha -= 15;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 1:
            velocity_y -= 0.1f;
            velocity_x *= 0.98f;
            rotation_z += spin_0;
            spin_0 *= 0.98f;
            scale_y = scale_x = static_cast<float>(scale_x + 0.001f);
            if (sequence_time >= 120 || attack_state.remaining_hits <= 0) {
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        case 2:
            scale_y += growth_0;
            growth_0 *= 0.95f;
            scale_x *= 0.98f;
            if (sequence_time >= 5) {
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 3:
            scale_x += spawn_params[SpawnParamGrowth1];
            spawn_params[SpawnParamGrowth1] *= 0.95f;
            scale_y *= 0.99f;
            if (sequence_time >= 10) {
                if (color_alpha >= 10)
                    color_alpha -= 10;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case 4:
            count_projectile_graze(0);
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        case 5:
            if (owner_character->attack_state.health <= 0)
                RETIRE_AND_RETURN();
            if (sequence_time % 4 == 0) {
                params[SpawnParamHeading] = 10.0 - RANDOM_FLOAT(45);
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 2;
                height_0 = static_cast<float>(position_y + 20.0 - RANDOM_FLOAT(40));
                SPAWN_AT(YoumuStoryObjectSoumokuJoubutsuZan,
                         static_cast<float>(RANDOM_FLOAT(100) + position_x - 50.0), height_0,
                         static_cast<signed char>(2 * (height_0 <= position_y) - 1), 3);
            }
            if (sequence_time % 5 == 0) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 4;
                SPAWN_UNPARENTED(YoumuStoryObjectSoumokuJoubutsuZan, 1, 3);
                params[SpawnParamVariant] = 0;
                SPAWN_AT(YoumuStoryObjectSoumokuJoubutsuZan,
                         static_cast<float>(position_x + 100.0 - RANDOM_FLOAT(200)),
                         static_cast<float>(RANDOM_FLOAT(200) + position_y), 1, 3);
            }
            if (sequence_time % 10 == 0) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamGrowth1] = RANDOM_FLOAT(15) * 0.01f + 0.2f;
                params[SpawnParamVariant] = 3;
                SPAWN_AT(YoumuStoryObjectSoumokuJoubutsuZan,
                         static_cast<float>(position_x + 100.0 - RANDOM_FLOAT(200)), position_y, 1,
                         3);
            }
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            STEP_POSITION();
            if (position_x < -100.0 || position_x > 1380.0f)
                RETIRE_AND_RETURN();
            break;
        case 6:
        case 7:
        case 8:
            if (count_0 % 20 == 0 && (sequence_index == 6 || sequence_index == 7)) {
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 9;
                SPAWN_AT(YoumuStoryObjectSoumokuJoubutsuZan,
                         static_cast<float>(facing * 110 + position_x), position_y, 1, 3);
            }
            ++count_0;
            count_projectile_graze(0);
            count_recoverable_clash(0);
            if (attack_state.collision_result != 0 && ++count_1 >= 15) {
                count_1 = 0;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (sequence_index == 7) {
                if (sequence_time % 5 == 0) {
                    params[SpawnParamHeading] = RANDOM_FLOAT(20) - 90.0;
                    params[SpawnParamSpeed] = RANDOM_FLOAT(15) + 20.0;
                    params[SpawnParamVariant] = 10;
                    SPAWN_AT(YoumuStoryObjectSoumokuJoubutsuZan,
                             static_cast<float>(facing * (RANDOM_FLOAT(150) + 25.0) + position_x),
                             static_cast<float>(position_y + 50.0), 1, 3);
                }
                if (sequence_time >= spawn_params[SpawnParamSpeed] ||
                    owner_character->attack_state.health <= 0) {
                    attack_state.remaining_hits = 0;
                    next_sequence_block();
                    return;
                }
            }
            break;
        case 9:
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (color_alpha >= 15)
                color_alpha -= 15;
            else
                RETIRE_AND_RETURN();
            break;
        case 10:
            velocity_y -= 0.4f;
            if (velocity_y < -3.0f)
                velocity_y = -3;
            velocity_x *= 0.99f;
            if (spin_0 > 0.0f && spin_0 < 0.5f)
                spin_0 = 0.5f;
            if (spin_0 < 0.0f && spin_0 > -0.5f)
                spin_0 = -0.5f;
            rotation_z += spin_0;
            spin_0 *= 0.98f;
            if (sequence_time >= 300 || attack_state.remaining_hits <= 0 ||
                owner_character->attack_state.health <= 0) {
                attack_state.remaining_hits = 0;
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            STEP_POSITION();
            break;
        }
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 9)
            RETIRE_AND_RETURN();
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 1) {
            for (int n = 0; n < 3; ++n) {
                params[SpawnParamHeading] = -RANDOM_FLOAT(90) - 45.0;
                params[SpawnParamSpeed] = static_cast<float>(RANDOM_FLOAT(70) * 0.1f) + 10.0;
                params[SpawnParamVariant] = 1;
                SPAWN_UNPARENTED(YoumuStoryObjectSoumokuJoubutsuZan, 1, 3);
            }
        }
        return;
    case STORY_SLASH_PATTERN:
        switch (sequence_index) {
        case SLASH_CHARGE:
            if (flag_0 == 0) {
                if (owner_character->attack_state.health <= 0) {
                    flag_0 = 1;
                    return;
                }
                scale_x += 0.2f;
                scale_y += 0.005f;
                if (sequence_time >= 60) {
                    params[SpawnParamHeading] = rotation_z;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = SLASH_FLASH;
                    SPAWN_UNPARENTED(STORY_SLASH_PATTERN, 1, 3);
                    owner_character->play_character_sound(51);
                    scale_y = 3;
                    attack_state.remaining_hits = 1;
                    next_sequence_block();
                    return;
                }
            } else {
                scale_y *= 0.99f;
                if (color_alpha >= 15)
                    color_alpha -= 15;
                else
                    RETIRE_AND_RETURN();
            }
            break;
        case SLASH_ACTIVE:
            velocity_y *= 0.9f;
            velocity_x *= 0.98f;
            if (sequence_time >= 10 || owner_character->attack_state.health <= 0) {
                owner_character->story_slash_line_active = 0;
                if (color_alpha >= 15)
                    color_alpha -= 15;
                else
                    RETIRE_AND_RETURN();
            } else {
                owner_character->story_slash_line_active = 1;
                owner_character->story_slash_origin_x = position_x;
                owner_character->story_slash_origin_y = position_y;
                owner_character->story_slash_angle = rotation_z;
            }
            break;
        case FRAGMENT_SHOT:
            if (frame_index == 0) {
                if (sequence_time >= 300 || attack_state.remaining_hits <= 0 ||
                    owner_character->attack_state.health <= 0) {
                    next_sequence_frame();
                    attack_state.remaining_hits = 0;
                    return;
                }
            } else {
                attack_state.remaining_hits = 0;
                scale_y = scale_x = static_cast<float>(scale_x * 0.95f);
                velocity_x = 0;
                velocity_y = 0;
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            if (position_x < -100.0 || position_x > 1380.0f || position_y < -200.0 ||
                position_y > 1000.0)
                RETIRE_AND_RETURN();
            STEP_POSITION();
            break;
        case RING_SHOT:
            if (flag_0 == 0) {
                if (g_battle_difficulty != DifficultyEasy &&
                    owner_character->story_slash_line_active != 0) {
                    float const dx = position_x - owner_character->story_slash_origin_x,
                                dy = position_y - owner_character->story_slash_origin_y;
                    double const yy = square_float_value(dy);
                    double const distance = square_float_value(dx) + yy;
                    double const sine_y =
                        lookup_orientation_sine_quantized_abs(owner_character->story_slash_angle) *
                        dy;
                    float const projected =
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(
                                               owner_character->story_slash_angle) *
                                               dx +
                                           sine_y);
                    // Squared perpendicular distance to the active slash's line.
                    if (distance - square_float_value(projected) <= 2500.0) {
                        float fragment_count;
                        switch (g_battle_difficulty) {
                        case DifficultyNormal:
                            fragment_count = 3;
                            break;
                        case DifficultyHard:
                            fragment_count = 5;
                            break;
                        case DifficultyLunatic:
                            fragment_count = 7;
                            break;
                        }
                        params[SpawnParamHeading] = 0;
                        params[SpawnParamSpeed] = 0;
                        params[SpawnParamVariant] = SHOT_BURST;
                        SPAWN_UNPARENTED(STORY_SLASH_PATTERN, 1, 3);
                        int n = 0;
                        if (0.0 < fragment_count) {
                            do {
                                params[SpawnParamHeading] = RANDOM_FLOAT(360);
                                params[SpawnParamSpeed] = RANDOM_FLOAT(20) * 0.1f + 3.0;
                                params[SpawnParamVariant] = FRAGMENT_SHOT;
                                SPAWN_UNPARENTED(STORY_SLASH_PATTERN, 1, 3);
                                ++n;
                            } while (n < fragment_count);
                        }
                        RETIRE_AND_RETURN();
                    }
                }
                if (sequence_time >= 300 || attack_state.remaining_hits <= 0 ||
                    owner_character->attack_state.health <= 0) {
                    params[SpawnParamHeading] = 0;
                    params[SpawnParamSpeed] = 0;
                    params[SpawnParamVariant] = SHOT_BURST;
                    SPAWN_UNPARENTED(STORY_SLASH_PATTERN, 1, 3);
                    scale_x = 2;
                    flag_0 = 1;
                    scale_y = 2;
                }
            } else {
                attack_state.remaining_hits = 0;
                scale_y = scale_x = static_cast<float>(scale_x * 0.95f);
                velocity_x = 0;
                velocity_y = 0;
                if (color_alpha >= 5)
                    color_alpha -= 5;
                else
                    RETIRE_AND_RETURN();
            }
            if (position_x < -100.0 || position_x > 1380.0f || position_y < -200.0 ||
                position_y > 1000.0)
                RETIRE_AND_RETURN();
            STEP_POSITION();
            break;
        case SHOT_BURST:
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (color_alpha >= 10)
                color_alpha -= 10;
            else
                RETIRE_AND_RETURN();
            break;
        case SLASH_FLASH:
            scale_x += 0.5;
            scale_y += growth_0;
            growth_0 *= 0.95f;
            if (color_alpha < 5 || sequence_time < 15)
                RETIRE_AND_RETURN();
            color_alpha -= 5;
            break;
        case RING_FLASH:
            scale_y = scale_x = static_cast<float>(scale_x + 0.2f);
            if (color_alpha >= 15)
                color_alpha -= 15;
            else
                RETIRE_AND_RETURN();
            break;
        }
        FRAME_EXIT();
    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        FRAME_EXIT();
    case FighterObjectStoryCarrier:
        switch (sequence_index) {
        case 0:
        case 1:
        case 2:
            owner_character->position_x = position_x;
            if (position_x > 1480.0f || position_x < -200.0)
                RETIRE_AND_RETURN();
            if (sequence_index >= 1)
                velocity_y -= acceleration_y;
            break;
        case 3: {
            velocity_y -= 0.1f;
            double const next_y = velocity_y + position_y;
            if (next_y <= stage_surface_height_at_x(this)) {
                owner_character->story_effect_phase_done = 1;
                position_y = stage_surface_height_at_x(this);
                velocity_x = 0;
                velocity_y = 0;
                acceleration_y = 0;
                select_sequence(4);
                return;
            }
            break;
        }
        case 5:
            if (owner_character->story_effect_resume_requested == 1) {
                next_sequence_block();
                facing = 1;
                return;
            }
            break;
        case 6:
        case 7:
            if (sequence_index >= 7)
                velocity_y -= acceleration_y;
            break;
        }
        STEP_POSITION();
        if (advance_animation())
            retire();
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 17.5f;
            velocity_y = 15;
            acceleration_y = 0.2f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7) {
            velocity_x = 10;
            velocity_y = 14;
            acceleration_y = 0.05f;
        }
        break;
    default:
        advance_animation();
        return;
    }
}

namespace th105 {
#undef RADIAL_HANSHA_GEKAI_ZAN_B
#undef FRAME_EXIT
}
