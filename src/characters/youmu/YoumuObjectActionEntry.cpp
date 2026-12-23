#include "characters/FighterCommandBits.hpp"
#include "characters/RosterObjectPools.hpp"
#include "battle/animation/AnimationSpriteState.hpp"
#include "battle/animation/AnimationAuxiliarySprite.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

#include <stddef.h>
#include "characters/RosterFighters.hpp"
#include "characters/youmu/YoumuActions.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
extern int g_battle_difficulty;

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

} // namespace th105

void YoumuObject::finalize_action()
{
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    work_float_3 = 0.0f;
    work_float_4 = 0.0f;
    graze_count = 0;
    clash_count = 0;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;

    //821 enters848 after its pointer load;812/854 enter before it.
    switch (current_action) {
    case YoumuObjectShotB: {
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            angle_2 = static_cast<float>(-atan2_degrees(
                static_cast<float>((attack_state.opponent->position_y - position_y) + 100.0),
                (attack_state.opponent->position_x - position_x) *
                    static_cast<float>(facing)));
            if (angle_2 > spawn_params[SpawnParamHeading4] + 10.0f)
                angle_2 = spawn_params[SpawnParamHeading4] + 10.0f;
            if (angle_2 < spawn_params[SpawnParamHeading4] - 10.0f)
                angle_2 = spawn_params[SpawnParamHeading4] - 10.0f;
            spawn_params[SpawnParamHeading] = angle_2;
            angle_2 = 0.0f;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    }

    case YoumuObjectPhantomChildA: {
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            float payload[3] = {0.0f, 0.0f, 2.0f};
            reinterpret_cast< ::YoumuObject *>(this)->spawn_unparented_related_object(
                YoumuObjectPhantomChildA, position_x, position_y,
                static_cast<unsigned char>(facing),
                1, payload, 3);
        }
        return;
    }

    case YoumuObjectHanshaGekaiZanA: {
        rotation_y = -60.0f;
        rotation_x =
            static_cast<float>(30 * static_cast<int>(facing));
        attack_state.skill_index = 0;
        attack_state.remaining_hits = 1;
        if (owner_character->skill_levels[YoumuLevelHanshaGekaiZan] == 0) {
            count_0 = 30;
            velocity_x = 2.0f;
        }
        if (owner_character->skill_levels[YoumuLevelHanshaGekaiZan] >= 1) {
            count_0 = 50;
            velocity_x = 3.0f;
        }
        if (owner_character->skill_levels[YoumuLevelHanshaGekaiZan] >= 4) {
            velocity_x = 4.0f;
            count_0 = 80;
            next_sequence_block();
            attack_state.remaining_hits = 2;
        }
        return;
    }

    case YoumuObjectGengetsuZan:
        attack_state.skill_index = 1;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case YoumuObjectShoujiRutenZan:
        attack_state.skill_index = 2;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case YoumuObjectPhantomChildB:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            float const scale = unsigned_random_as_float(50) * 0.01f + 0.5f;
            scale_x = scale;
            scale_y = scale;
        }
        if (sequence_index == 1) {
            rotation_z = unsigned_random_as_float(360);
            rotation_x =
                static_cast<float>(facing) * spawn_params[SpawnParamHeading];
            rotation_y = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(30) + 50));
        }
        return;

    case YoumuObjectKekkaFuzaZan:
        attack_state.skill_index = 4;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3)
            attack_state.remaining_hits = 2;
        velocity_x = spawn_params[SpawnParamVelocityX0];
        velocity_y = spawn_params[SpawnParamVelocityY1];
        return;

    case YoumuObjectShinshouZan: {
        float const scale = spawn_params[SpawnParamScale3];
        scale_x = scale;
        scale_y = scale;
        center_x = 220.0f;
        return;
    }

    case YoumuObjectPhantomChildC:
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 7;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            scale_x = 0.5f;
            scale_y = 0.5f;
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 1) {
            rotation_z = unsigned_random_as_float(360);
            spin_0 = 6.0f - unsigned_random_as_float(12);
            scale_x = 0.5f;
            scale_y = 0.5f;
        }
        if (sequence_index == 2) {
            float const scale = unsigned_random_as_float(10) * 0.1f + 0.5f;
            scale_x = scale;
            scale_y = scale;
            rotation_z = unsigned_random_as_float(360);
        }
        return;

    case YoumuObjectUnlistedSkill:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case YoumuObjectKeiganKen:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case YoumuObjectPhantomChildD: {
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 11;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float payload[3] = {0.0f, 0.0f, 1.0f};
            attack_state.remaining_hits = 1;
            reinterpret_cast< ::YoumuObject *>(this)->spawn_unparented_related_object(
                YoumuObjectPhantomChildD, position_x, position_y,
                static_cast<unsigned char>(facing),
                1, payload, 3);
        }
        if (sequence_index == 1)
            rate_0 = 0.25f;
        if (sequence_index == 3) {
            float const scale = unsigned_random_as_float(10) * 0.1f + 0.25f;
            scale_x = scale;
            scale_y = scale;
        }
        if (sequence_index == 4) {
            rotation_z = unsigned_random_as_float(360);
            float const scale = unsigned_random_as_float(5) * 0.1f + 1.0f;
            scale_x = scale;
            scale_y = scale;
        }
        return;
    }

    case YoumuObjectMelee:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case YoumuObjectGenseiZan:
        scale_x = 2.0f;
        scale_y = 2.0f;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case YoumuObjectMeisouZan:
        ignores_time_stop = 1;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case YoumuObjectYuumeiNoKurin:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            spin_0 = unsigned_random_as_float(5) + 10.0f;
            float const scaled_random = unsigned_random_as_float(10) * 0.01f;
            growth_1 = scaled_random + 0.4f;
        }
        return;

    case YoumuObjectMiraiEigouZan:
        ignores_time_stop = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3)
            scale_y = 3.0f;
        return;

    case YoumuObjectMeishinJikouZan:
        ignores_time_stop = 1;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case YoumuObjectYuumeiGumonji:
        ignores_time_stop = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            spin_0 = unsigned_random_as_float(5) + 10.0f;
            float const scaled_random = unsigned_random_as_float(10) * 0.01f;
            growth_1 = scaled_random + 0.6f;
        }
        if (sequence_index == 2) {
            float const scaled_random = unsigned_random_as_float(10) * 0.1f;
            scale_y = scaled_random + 1.0f;
            scale_x =
                static_cast<float>(mt19937_next_u32()) + 0.75f;
        }
        return;

    case YoumuObjectOukaSenSen:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(10) * 0.1f;
            float const scale = scaled_random + 0.5f;
            scale_x = scale;
            scale_y = scale;
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rate_0 = 3.0f - unsigned_random_as_float(6);
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            rate_0 = 0.2f;
            float const scaled_x = unsigned_random_as_float(15) * 0.1f;
            scale_x = scaled_x + 0.5f;
            float const scaled_y = unsigned_random_as_float(5) * 0.1f;
            scale_y = scaled_y + 0.1f;
            reinterpret_cast<AttackObject *>(this)->
                replace_auxiliary_sprite(991);
            aux_sprite->scale_x = 10.0f;
            aux_sprite->scale_y = 10.0f;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 4)
            attack_state.remaining_hits = 1;
        return;

    case YoumuObjectJoubutsuTokudatsuZan:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 4) {
            rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            scale_x = scale;
            scale_y = scale;
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_0 = static_cast<float>(
                5.0 - unsigned_random_as_float(10));
        }
        return;

    case Youmu::PHANTOM_OBJECT:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        attack_state.reflection_disabled = 1;
        if (sequence_index == 1)
            velocity_y = 4.0f;
        if (sequence_index == 4) {
            rotation_z = unsigned_random_as_float(360);
            rotation_x =
                static_cast<float>(facing) * spawn_params[SpawnParamHeading];
            rotation_y = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(30) + 50));
        }
        return;

    case YoumuStoryObjectTennyoGaeshi:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0 || sequence_index == 1) {
            velocity_y = 0.0f;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 5) {
            rotation_z = unsigned_random_as_float(360);
            float const scale = unsigned_random_as_float(50) * 0.01f + 0.75f;
            scale_x = scale;
            scale_y = scale;
            spin_1 = unsigned_random_as_float(50) * 0.1f - 2.5f;
        }
        return;

    case YoumuObjectHanshaGekaiZanB:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            rotation_z = unsigned_random_as_float(360);
            float const scaled_random =
                static_cast<float>(unsigned_random_as_float(10) * 0.1f);
            float const scale = scaled_random + 0.5f;
            scale_x = scale;
            scale_y = scale;
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_0 =
                static_cast<float>(3.0 - unsigned_random_as_float(6));
        }
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 3) {
            double const horizontal_random =
                unsigned_random_as_float(80) - 40.0;
            rotation_x = static_cast<float>(
                horizontal_random *
                static_cast<double>(facing));
            rotation_y = static_cast<float>(
                unsigned_random_as_float(80) - 40.0);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 4) {
            double const horizontal_random =
                unsigned_random_as_float(80) - 40.0;
            rotation_x = static_cast<float>(
                horizontal_random *
                static_cast<double>(facing));
            rotation_y = static_cast<float>(
                unsigned_random_as_float(80) - 40.0);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 6) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                interval_1 = 15;
                limit_2 = 12;
                break;
            case DifficultyHard:
                interval_1 = 20;
                limit_2 = 10;
                break;
            case DifficultyNormal:
                interval_1 = 25;
                limit_2 = 7;
                break;
            case DifficultyEasy:
                interval_1 = 30;
                limit_2 = 4;
                break;
            default:
                break;
            }
        }
        if (sequence_index == 7) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;

    case YoumuStoryObjectSoumokuJoubutsuZan:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            scale_x = scale;
            scale_y = scale;
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            unsigned int const decay_roll =
                static_cast<unsigned int>(selector_random_roll(6));
            spin_0 = 3.0f - static_cast<float>(decay_roll);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            growth_0 = 0.2f;
            float const scaled_x = unsigned_random_as_float(15) * 0.1f;
            scale_x = scaled_x + 0.5f;
            float const scaled_y = unsigned_random_as_float(5) * 0.1f;
            scale_y = scaled_y + 0.1f;
            reinterpret_cast<AttackObject *>(this)->
                replace_auxiliary_sprite(991);
            aux_sprite->scale_x = 10.0f;
            aux_sprite->scale_y = 10.0f;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 4)
            attack_state.remaining_hits = 1;
        if (sequence_index == 6)
            attack_state.remaining_hits = 1;
        if (sequence_index == 10) {
            rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            scale_x = scale;
            scale_y = scale;
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            unsigned int const decay_roll =
                static_cast<unsigned int>(selector_random_roll(10));
            spin_0 = 5.0f - static_cast<float>(decay_roll);
            attack_state.remaining_hits = 1;
        }
        return;

    case STORY_SLASH_PATTERN:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == SLASH_CHARGE) {
            rotation_z = spawn_params[SpawnParamHeading];
            scale_x = 20.0f;
            scale_y = 0.1f;
        }
        if (sequence_index == FRAGMENT_SHOT) {
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == RING_SHOT) {
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(
                spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == SLASH_FLASH)
            growth_0 = 0.5f;
        return;

    case FighterObjectParticle:
        start_common_particle();
        return;

    case FighterObjectStoryCarrier:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 3)
            velocity_y = -3.0f;
        return;

    default:
        return;
    }
}
