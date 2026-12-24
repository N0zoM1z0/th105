#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yukari/YukariActions.hpp"

using namespace th105;

// 0x005964C0: initial state of each YukariObject action.
namespace th105 {

#define SELECT_VARIANT_SEQUENCE()                \
    if (spawn_params[SpawnParamVariant] != 0.0f) \
    select_sequence(spawn_params[SpawnParamVariant])
#define SPAWN_CHILD(a, x, y, layer, count) \
    spawn_parented_related_object(a, x, y, facing, layer, params, count)
#define SPAWN_FREE(a, x, y, layer, count) \
    spawn_unparented_related_object(a, x, y, facing, layer, params, count)

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

} // namespace th105

void YukariObject::finalize_action()
{
    velocity_x = 0;
    velocity_y = 0;
    work_float_0 = 0;
    work_float_1 = 0;
    work_float_2 = 0;
    work_float_3 = 0;
    graze_count = 0;
    work_float_4 = 0;
    clash_count = 0;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;
    switch (current_action) {
    case YukariObjectShotB:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this) - 3.0;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 2) {
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y - 10.0;
            aux_sprite->facing = facing;
        }
        return;
    case YukariObjectShotC:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        alpha_0 = 255;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 4)
            scale_y = scale_x = selector_random_range(5, 15) * 0.1f;
        return;
    case YukariObjectTamatebako:
        attack_state.remaining_hits = 1;
        attack_state.skill_index = YukariLevelTamatebako;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            position_y = stage_surface_height_at_x(this) + 650.0;
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3) {
            velocity_y = -25;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = facing;
        }
        return;
    case YukariObjectItarutokoroSeizan:
        attack_state.remaining_hits = 1;
        attack_state.skill_index = YukariLevelItarutokoroSeizan;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            velocity_y = -25;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x =
                position_x -
                (lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) * 100.0 -
                 105.0) *
                    facing;
            aux_sprite->position_y =
                position_y -
                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 100.0;
            aux_sprite->scale_x = 4;
            aux_sprite->scale_y = 4;
            aux_sprite->facing = facing;
        }
        return;
    case YukariObjectMiwakuNoEsa: {
        float params[3];
        attack_state.skill_index = YukariLevelMiwakuNoEsa;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            ease_0 = 1;
            scale_x = 0;
            scale_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_FREE(YukariObjectMiwakuNoEsa, position_x, position_y, 1, 3);
        }
        if (sequence_index == 1)
            ease_0 = 18;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 4) {
            ease_0 = 1;
            scale_x = 0;
            scale_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_FREE(YukariObjectMiwakuNoEsa, position_x, position_y, 1, 3);
        }
        return;
    }
    case YukariObjectZenjiYouchouB:
        attack_state.skill_index = YukariLevelZenjiYouchou;
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case YukariObjectGensouManjiGasa:
        attack_state.remaining_hits = 0;
        if (owner_character->skill_levels[YukariLevelGensouManjiGasa] >= 3)
            attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        attack_state.skill_index = YukariLevelGensouManjiGasa;
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case Yukari::SHOT_STOCKPILE_GAP:
        attack_state.skill_index = YukariLevelChinsekiSouryuu;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == Yukari::CAPTURE_GAP_OPENING || sequence_index == Yukari::RELEASE_GAP)
            scale_x = 0;
        if (sequence_index == Yukari::RELEASED_SHOT)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == Yukari::RELEASED_SHOT_FADE) {
            rotation_x = random_float(360);
            rotation_y = random_float(360);
            rotation_z = random_float(360);
        }
        return;
    case Yukari::PAIRED_ORB:
        attack_state.skill_index = YukariLevelMatterAntimatterUniverse;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2)
            attack_state.remaining_hits = 0;
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            scale_x = 0.25f;
            scale_y = 0.25f;
        }
        if (sequence_index == 5) {
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = scale_x = selector_random_range(5, 15) * 0.1f;
        }
        if (sequence_index == 6) {
            growth_0 = 0.25f;
            rotation_z = spawn_params[SpawnParamHeading];
            scale_x = 0.5f;
            scale_y = 0.5f;
        }
        return;
    case YukariObjectGensouKyousouAna:
        attack_state.skill_index = YukariLevelGensouKyousouAna;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 0;
            growth_0 = 0.2f;
        }
        if (sequence_index == 1) {
            scale_x = 0;
            growth_0 = 0.1f;
            owner_character->replace_auxiliary_sprite(993);
            owner_character->aux_sprite->position_x = position_x;
            owner_character->aux_sprite->position_y = position_y;
            owner_character->aux_sprite->scale_x = 2;
            owner_character->aux_sprite->scale_y = 2;
            owner_character->aux_sprite->facing = facing;
        }
        if (sequence_index == 2) {
            owner_character->replace_auxiliary_sprite(990);
            owner_character->aux_sprite->position_x = position_x;
            owner_character->aux_sprite->position_y = position_y;
            owner_character->aux_sprite->scale_x = 4;
            owner_character->aux_sprite->scale_y = 2;
            owner_character->aux_sprite->facing = facing;
        }
        return;
    case YukariObjectNikutaiBunkaiKi: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 4) {
            rotation_x = 85;
            rotation_z = random_float(360);
            spin_0 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 9) {
            center_x = 0;
            center_y = 135;
            attack_state.remaining_hits = 1;
            velocity_x = 6;
            velocity_y = 30;
            offset_0 = -230;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
            params[SpawnParamHeading] = 0;
            params[SpawnParamGrowth1] = 0;
            params[SpawnParamVariant] = 0;
            SPAWN_CHILD(YukariObjectNikutaiBunkaiKi, position_x, position_y + 130.0, 1, 3);
        }
        if (sequence_index == 10) {
            center_x = 0;
            center_y = 135;
            attack_state.remaining_hits = 1;
            offset_0 = -250;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
            params[SpawnParamHeading] = 0;
            params[SpawnParamGrowth1] = 0;
            params[SpawnParamVariant] = 0;
            SPAWN_CHILD(YukariObjectNikutaiBunkaiKi, position_x, position_y + 130.0, 1, 3);
        }
        return;
    }
    case YukariObjectMelee:
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case YukariObjectFightergrounddashback:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = -6;
            velocity_y = 4;
        }
        if (sequence_index == 1)
            velocity_x = 6;
        return;
    case YukariObjectShijuuKekkai:
        rotation_z = spawn_params[SpawnParamHeading];
        rotation_x = -30 * facing;
        rotation_y = 60;
        SELECT_VARIANT_SEQUENCE();
        if (sequence_index == 0) {
            scale_x = 0.2f;
            scale_y = 0.2f;
        }
        if (sequence_index == 2)
            scale_y = scale_x = spawn_params[SpawnParamScale1];
        return;
    case YukariObjectRanYakumo:
        SELECT_VARIANT_SEQUENCE();
        if (sequence_index == 0) {
            ease_0 = 1;
            ignores_time_stop = 1;
            scale_x = 0;
            scale_y = 3;
        }
        return;
    case YukariObjectDimensionBoundary:
        SELECT_VARIANT_SEQUENCE();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        return;
    case YukariObjectCharmingShijuuKekkai:
        rotation_z = spawn_params[SpawnParamHeading];
        rotation_x = -30 * facing;
        rotation_y = 60;
        SELECT_VARIANT_SEQUENCE();
        if (sequence_index == 0) {
            scale_x = 0.2f;
            scale_y = 0.2f;
        }
        if (sequence_index == 2)
            scale_y = scale_x = spawn_params[SpawnParamScale1];
        if (sequence_index == 3)
            scale_y = scale_x = spawn_params[SpawnParamScale1];
        if (sequence_index == 4) {
            rotation_x = 75;
            rotation_z = 0;
            color_alpha = 0;
            rotation_y = 0;
        }
        return;
    case YukariObjectChen:
        SELECT_VARIANT_SEQUENCE();
        if (sequence_index == 0) {
            ease_0 = 1;
            attack_state.remaining_hits = 1;
            scale_x = 0;
            ignores_time_stop = 1;
            scale_y = 3;
        }
        return;
    case YukariObjectKyakkanKekkai:
        SELECT_VARIANT_SEQUENCE();
        if (sequence_index == 1)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 4) {
            scale_x = random_float(10) * 0.05f + 1.0;
            scale_y = random_float(10) * 0.1f + 1.0;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    case YukariObjectHikouchuuNest:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 0;
            ignores_time_stop = 1;
            scale_y = 0;
            scale_0 = random_float(75) * 0.01f + 0.75;
            ease_1 = 1;
            ease_2 = 1;
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = facing;
            scale_x = 1.5f;
            scale_y = random_float(5) * 0.1f + 0.5;
        }
        if (sequence_index == 2)
            growth_0 = 0.4f;
        return;
    case YukariObjectAddictiveBait: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            ease_0 = 1;
            scale_x = 0;
            scale_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_FREE(YukariObjectAddictiveBait, position_x, position_y, 1, 3);
        }
        if (sequence_index == 1)
            ease_0 = 18;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 4) {
            ease_0 = 1;
            scale_x = 0;
            scale_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_FREE(YukariObjectAddictiveBait, position_x, position_y, 1, 3);
        }
        return;
    }
    case YukariObjectAbandonedStation:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            growth_0 = 0.3f;
        if (sequence_index == 1) {
            stage_projection_enabled = 1;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 20;
            aux_sprite->scale_y = 4;
            aux_sprite->facing = facing;
        }
        return;
    case YukariStoryObjectEntrance:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 0;
            rate_0 = 0.1f;
            owner_character->replace_auxiliary_sprite(993);
            owner_character->aux_sprite->position_x = position_x;
            owner_character->aux_sprite->position_y = position_y;
            owner_character->aux_sprite->scale_x = 2;
            owner_character->aux_sprite->scale_y = 2;
            owner_character->aux_sprite->facing = owner_character->facing;
        }
        if (sequence_index == 4) {
            rotation_x = 85;
            rotation_z = random_float(360);
            rate_0 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
        }
        return;
    case YukariStoryObjectDopplerEffect:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            speed_2 = 10;
            saved_x_0 = position_x;
            saved_y_1 = position_y;
        }
        if (sequence_index == 1) {
            speed_2 = 12;
            attack_state.remaining_hits = 1;
            saved_x_0 = position_x;
            saved_y_1 = position_y;
        }
        return;
    case YukariStoryObjectSplitEverything: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 4) {
            rotation_x = 85;
            rotation_z = random_float(360);
            spin_0 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 9) {
            center_x = 0;
            attack_state.remaining_hits = 1;
            center_y = 135;
            velocity_x = 0;
            velocity_y = 20;
            offset_0 = -230;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 0;
            SPAWN_CHILD(YukariStoryObjectSplitEverything, position_x, position_y + 130.0, 1, 3);
        }
        if (sequence_index == 10) {
            center_x = 0;
            attack_state.remaining_hits = 1;
            center_y = 135;
            offset_0 = -250;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 0;
            SPAWN_CHILD(YukariStoryObjectSplitEverything, position_x, position_y + 130.0, 1, 3);
        }
        if (sequence_index == 12) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            scale_y = scale_x = random_float(6) * 0.1f + 0.75;
            for (int n = 3; n != 0; --n) {
                params[SpawnParamHeading] = -10.0 - random_float(80);
                params[SpawnParamSpeed] = random_float(8) + 5.0;
                params[SpawnParamVariant] = 13;
                SPAWN_FREE(YukariStoryObjectSplitEverything, position_x, position_y, 1, 3);
            }
        }
        if (sequence_index == 13) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_y = scale_x = random_float(6) * 0.1f + 0.75;
        }
        return;
    }
    case Yukari::STORY_AMBUSH_GAP:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 0;
            scale_y = 0;
            scale_0 = random_float(75) * 0.01f + 0.75;
            ease_1 = 1;
            ease_2 = 1;
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = facing;
            scale_x = 1.5f;
            scale_y = random_float(5) * 0.1f + 0.5;
        }
        if (sequence_index == 2)
            growth_0 = 0.4f;
        return;
    case Yukari::STORY_CROSSFIRE: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            ease_0 = 1;
            scale_x = 0;
            scale_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_FREE(Yukari::STORY_CROSSFIRE, position_x, position_y, 1, 3);
        }
        if (sequence_index == 1)
            ease_0 = 18;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 4) {
            ease_0 = 1;
            scale_x = 0;
            scale_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_FREE(Yukari::STORY_CROSSFIRE, position_x, position_y, 1, 3);
        }
        return;
    }
    case Yukari::STORY_FINALE_RING:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            ease_0 = 1;
            ease_1 = 1;
            scale_x = 0;
            scale_y = 0.1f;
        }
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case FighterObjectParticle:
        start_common_particle();
        return;
    case YukariObjectRecovery:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 6) {
            rotation_x = 85;
            rotation_z = random_float(360);
            spin_0 = random_float(20) - 10.0;
        }
        return;
    case FighterObjectGuardBarrier:
        rotation_x = facing * -30.0;
        rotation_y = 65;
        return;
    case Yukari::RECOVERY_EFFECT:
        center_x = 60;
        screen_space = 0;
        center_y = 135;
        return;
    }
}

namespace th105 {

#undef SPAWN_FREE
#undef SPAWN_CHILD
#undef SELECT_VARIANT_SEQUENCE

} // namespace th105
