#include "characters/FighterCommandBits.hpp"
#include "characters/yukari/YukariObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yukari/YukariActions.hpp"

using namespace th105;

// JP1.06a 0x005964C0: YukariObject primary slot +0x3C action entry initializer.
// Evidence and finite trials: docs/YUKARI_OBJECT_ENTRY_2026_10_24.md.
namespace th105 {

#define SELECT() select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]))
#define MAYSELECT() if (spawn_params[2] != 0.0f) SELECT()
#define SPAWN(a, x, y, layer, count)                                                  \
    spawn_parented_related_object(a, x, y, static_cast<unsigned char>(facing), layer, \
                                  payload, count)
#define UNSPAWN(a, x, y, layer, count)                                                  \
    spawn_unparented_related_object(a, x, y, static_cast<unsigned char>(facing), layer, \
                                    payload, count)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

} // namespace th105

void YukariObject::finalize_action() {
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
        SELECT();
        if (sequence_index == 1) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = static_cast<float>(stage_surface_height_at_x(this) - 3.0);
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        if (sequence_index == 2) {
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = static_cast<float>(position_y - 10.0);
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        return;
    case YukariObjectShotC:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        work_float_0 = 255;
        SELECT();
        if (sequence_index == 4)
            scale_y = scale_x = static_cast<float>(selector_random_range(5, 15) * static_cast<double>(0.1f));
        return;
    case YukariObjectTamatebako:
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 0;
        SELECT();
        if (sequence_index == 0)
            position_y = stage_surface_height_at_x(this) + 650.0;
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3) {
            velocity_y = -25;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        return;
    case YukariObjectItarutokoroSeizan:
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 4;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 1) {
            velocity_y = -25;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x = static_cast<float>(
                position_x -
                (lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) * 100.0 - 105.0) *
                    facing);
            aux_sprite->position_y = static_cast<float>(position_y - lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 100.0);
            aux_sprite->scale_x = 4;
            aux_sprite->scale_y = 4;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        return;
    case YukariObjectMiwakuNoEsa: {
        float payload[3];
        attack_state.skill_index = 8;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            work_float_0 = 1;
            scale_x = 0;
            scale_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(YukariObjectMiwakuNoEsa, position_x, position_y, 1, 3);
        }
        if (sequence_index == 1)
            work_float_0 = 18;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 4) {
            work_float_0 = 1;
            scale_x = 0;
            scale_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(YukariObjectMiwakuNoEsa, position_x, position_y, 1, 3);
        }
        return;
    }
    case YukariObjectZenjiYouchouB:
        attack_state.skill_index = 1;
        SELECT();
        return;
    case YukariObjectGensouManjiGasa:
        attack_state.remaining_hits = 0;
        if (owner_character->skill_levels[5] >= 3)
            attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        attack_state.skill_index = 5;
        SELECT();
        return;
    case Yukari::SHOT_STOCKPILE_GAP:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        SELECT();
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
        attack_state.skill_index = 6;
        SELECT();
        if (sequence_index == 2)
            attack_state.remaining_hits = 0;
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            scale_x = 0.25f;
            scale_y = 0.25f;
        }
        if (sequence_index == 5) {
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = scale_x = static_cast<float>(selector_random_range(5, 15) * static_cast<double>(0.1f));
        }
        if (sequence_index == 6) {
            work_float_0 = 0.25f;
            rotation_z = spawn_params[SpawnParamHeading];
            scale_x = 0.5f;
            scale_y = 0.5f;
        }
        return;
    case YukariObjectGensouKyousouAna:
        attack_state.skill_index = 3;
        SELECT();
        if (sequence_index == 0) {
            scale_x = 0;
            work_float_0 = 0.2f;
        }
        if (sequence_index == 1) {
            scale_x = 0;
            work_float_0 = 0.1f;
            owner_character->replace_auxiliary_sprite(993);
            owner_character->aux_sprite->position_x = position_x;
            owner_character->aux_sprite->position_y = position_y;
            owner_character->aux_sprite->scale_x = 2;
            owner_character->aux_sprite->scale_y = 2;
            owner_character->aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        if (sequence_index == 2) {
            owner_character->replace_auxiliary_sprite(990);
            owner_character->aux_sprite->position_x = position_x;
            owner_character->aux_sprite->position_y = position_y;
            owner_character->aux_sprite->scale_x = 4;
            owner_character->aux_sprite->scale_y = 2;
            owner_character->aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        return;
    case YukariObjectNikutaiBunkaiKi: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        if (sequence_index == 4) {
            rotation_x = 85;
            rotation_z = random_float(360);
            work_float_0 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        if (sequence_index == 9) {
            center_x = 0;
            center_y = 135;
            attack_state.remaining_hits = 1;
            velocity_x = 6;
            velocity_y = 30;
            work_float_0 = -230;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(YukariObjectNikutaiBunkaiKi, position_x, static_cast<float>(position_y + 130.0), 1, 3);
        }
        if (sequence_index == 10) {
            center_x = 0;
            center_y = 135;
            attack_state.remaining_hits = 1;
            work_float_0 = -250;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(YukariObjectNikutaiBunkaiKi, position_x, static_cast<float>(position_y + 130.0), 1, 3);
        }
        return;
    }
    case YukariObjectMelee:
        SELECT();
        return;
    case YukariObjectFightergrounddashback:
        SELECT();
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
        MAYSELECT();
        if (sequence_index == 0) {
            scale_x = 0.2f;
            scale_y = 0.2f;
        }
        if (sequence_index == 2)
            scale_y = scale_x = spawn_params[1];
        return;
    case YukariObjectRanYakumo:
        MAYSELECT();
        if (sequence_index == 0) {
            work_float_0 = 1;
            ignores_time_stop = 1;
            scale_x = 0;
            scale_y = 3;
        }
        return;
    case YukariObjectDimensionBoundary:
        MAYSELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        return;
    case YukariObjectCharmingShijuuKekkai:
        rotation_z = spawn_params[SpawnParamHeading];
        rotation_x = -30 * facing;
        rotation_y = 60;
        MAYSELECT();
        if (sequence_index == 0) {
            scale_x = 0.2f;
            scale_y = 0.2f;
        }
        if (sequence_index == 2)
            scale_y = scale_x = spawn_params[1];
        if (sequence_index == 3)
            scale_y = scale_x = spawn_params[1];
        if (sequence_index == 4) {
            rotation_x = 75;
            rotation_z = 0;
            color_alpha = 0;
            rotation_y = 0;
        }
        return;
    case YukariObjectChen:
        MAYSELECT();
        if (sequence_index == 0) {
            work_float_0 = 1;
            attack_state.remaining_hits = 1;
            scale_x = 0;
            ignores_time_stop = 1;
            scale_y = 3;
        }
        return;
    case YukariObjectKyakkanKekkai:
        MAYSELECT();
        if (sequence_index == 1)
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 4) {
            scale_x = random_float(10) * static_cast<double>(0.05f) + 1.0;
            scale_y = random_float(10) * static_cast<double>(0.1f) + 1.0;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    case YukariObjectHikouchuuNest:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            scale_x = 0;
            ignores_time_stop = 1;
            scale_y = 0;
            work_float_0 = random_float(75) * static_cast<double>(0.01f) + 0.75;
            work_float_1 = 1;
            work_float_2 = 1;
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            scale_x = 1.5f;
            scale_y = random_float(5) * static_cast<double>(0.1f) + 0.5;
        }
        if (sequence_index == 2)
            work_float_0 = 0.4f;
        return;
    case YukariObjectAddictiveBait: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            work_float_0 = 1;
            scale_x = 0;
            scale_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(YukariObjectAddictiveBait, position_x, position_y, 1, 3);
        }
        if (sequence_index == 1)
            work_float_0 = 18;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 4) {
            work_float_0 = 1;
            scale_x = 0;
            scale_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(YukariObjectAddictiveBait, position_x, position_y, 1, 3);
        }
        return;
    }
    case YukariObjectAbandonedStation:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0)
            work_float_0 = 0.3f;
        if (sequence_index == 1) {
            stage_projection_enabled = 1;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 20;
            aux_sprite->scale_y = 4;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        return;
    case YukariStoryObjectEntrance:
        SELECT();
        if (sequence_index == 0) {
            scale_x = 0;
            work_float_0 = 0.1f;
            owner_character->replace_auxiliary_sprite(993);
            owner_character->aux_sprite->position_x = position_x;
            owner_character->aux_sprite->position_y = position_y;
            owner_character->aux_sprite->scale_x = 2;
            owner_character->aux_sprite->scale_y = 2;
            owner_character->aux_sprite->facing = static_cast<unsigned char>(owner_character->facing);
        }
        if (sequence_index == 4) {
            rotation_x = 85;
            rotation_z = random_float(360);
            work_float_0 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        return;
    case YukariStoryObjectDopplerEffect:
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            work_float_2 = 10;
            saved_x_0 = position_x;
            saved_y_1 = position_y;
        }
        if (sequence_index == 1) {
            work_float_2 = 12;
            attack_state.remaining_hits = 1;
            saved_x_0 = position_x;
            saved_y_1 = position_y;
        }
        return;
    case YukariStoryObjectSplitEverything: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        if (sequence_index == 4) {
            rotation_x = 85;
            rotation_z = random_float(360);
            work_float_0 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        if (sequence_index == 9) {
            center_x = 0;
            attack_state.remaining_hits = 1;
            center_y = 135;
            velocity_x = 0;
            velocity_y = 20;
            work_float_0 = -230;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(YukariStoryObjectSplitEverything, position_x, static_cast<float>(position_y + 130.0), 1, 3);
        }
        if (sequence_index == 10) {
            center_x = 0;
            attack_state.remaining_hits = 1;
            center_y = 135;
            work_float_0 = -250;
            replace_auxiliary_sprite(992);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = owner_character->position_y;
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(YukariStoryObjectSplitEverything, position_x, static_cast<float>(position_y + 130.0), 1, 3);
        }
        if (sequence_index == 12) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            scale_y = scale_x = static_cast<float>(random_float(6) * static_cast<double>(0.1f) + 0.75);
            for (int n = 3; n != 0; --n) {
                payload[0] = -10.0 - random_float(80);
                payload[1] = random_float(8) + 5.0;
                payload[2] = 13;
                UNSPAWN(YukariStoryObjectSplitEverything, position_x, position_y, 1, 3);
            }
        }
        if (sequence_index == 13) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_y = scale_x = static_cast<float>(random_float(6) * static_cast<double>(0.1f) + 0.75);
        }
        return;
    }
    case Yukari::STORY_AMBUSH_GAP:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            scale_x = 0;
            scale_y = 0;
            work_float_0 = random_float(75) * static_cast<double>(0.01f) + 0.75;
            work_float_1 = 1;
            work_float_2 = 1;
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(993);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            scale_x = 1.5f;
            scale_y = random_float(5) * static_cast<double>(0.1f) + 0.5;
        }
        if (sequence_index == 2)
            work_float_0 = 0.4f;
        return;
    case Yukari::STORY_CROSSFIRE: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            work_float_0 = 1;
            scale_x = 0;
            scale_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(Yukari::STORY_CROSSFIRE, position_x, position_y, 1, 3);
        }
        if (sequence_index == 1)
            work_float_0 = 18;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 4) {
            work_float_0 = 1;
            scale_x = 0;
            scale_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(Yukari::STORY_CROSSFIRE, position_x, position_y, 1, 3);
        }
        return;
    }
    case Yukari::STORY_FINALE_RING:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 1) {
            work_float_0 = 1;
            work_float_1 = 1;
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
        SELECT();
        if (sequence_index == 6) {
            rotation_x = 85;
            rotation_z = random_float(360);
            work_float_0 = random_float(20) - 10.0;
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

#undef UNSPAWN
#undef SPAWN
#undef MAYSELECT
#undef SELECT

} // namespace th105
