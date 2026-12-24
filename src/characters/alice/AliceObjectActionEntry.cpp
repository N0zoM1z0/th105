#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define AIM_AT_OPPONENT()                                                                        \
    {                                                                                            \
        rotation_z = -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,      \
                                    attack_state.opponent->position_x - position_x);             \
        dx_squared_0 =                                                                           \
            (parent_object->position_x - position_x) * (parent_object->position_x - position_x); \
        dy_squared_1 =                                                                           \
            (parent_object->position_y - position_y) * (parent_object->position_y - position_y); \
        float const distance = sqrt(dy_squared_1 + dx_squared_0);                                \
        distance_2 = distance;                                                                   \
        scale_x = distance_2 * 0.00390625;                                                       \
    }
__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}
} // namespace th105

// 0x0050C1C0: initial state of each AliceObject action.
void AliceObject::finalize_action()
{
    velocity_x = 0;
    velocity_y = 0;
    work_float_0 = 0;
    work_float_1 = 0;
    work_float_2 = 0;
    graze_count = 0;
    work_float_3 = 0;
    clash_count = 0;
    work_float_4 = 0;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;
    switch (current_action) {
    case AliceObjectShotBChild:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        return;

    case AliceObjectShotBA: {
        float params[3];
        if (spawn_params[SpawnParamVariant] >= 2)
            select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 10;
        }
        if (sequence_index == 7) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED(AliceObjectShot6B, 1, 3);
        }
        if (sequence_index == 10) {
            params[SpawnParamOffsetX0] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 12;
            attack_state.remaining_hits = 8;
            SPAWN_PARENTED(AliceObjectShotBA, 1, 3);
            for (float n = 0; n <= 3; n += 1.0) {
                params[SpawnParamOffsetX0] = 0;
                params[SpawnParamAngle1] = n * 90.0;
                params[SpawnParamVariant] = 11;
                SPAWN_PARENTED(AliceObjectShotBA, 1, 3);
            }
        }
        if (sequence_index == 11) {
            rotation_z = spawn_params[SpawnParamAngle1];
            scale_x = 1;
            scale_y = 0;
        }
        if (sequence_index == 12) {
            scale_x = 0;
            scale_y = 0;
        }
        return;
    }

    case AliceObjectShotBB:
        velocity_x = 40;
        velocity_y = 10;
        return;

    case AliceObjectShot6B: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED(AliceObjectShot6B, 1, 3);
        }
        if (sequence_index == 6 && parent_object)
            AIM_AT_OPPONENT();
        return;
    }

    case AliceObjectShot6BChild:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 7) {
            random_0 = selector_random_roll(15) + 5;
            float product = random_float(15) * 0.1f;
            scale_y = scale_x = product + 0.5;
        }
        return;

    case Alice::DEPLOYABLE_DOLL: {
        float params[3];
        if (spawn_params[SpawnParamVariant] >= 2)
            select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_PARENTED(Alice::DEPLOYABLE_DOLL, 1, 3);
        }
        if (sequence_index == 7 && parent_object)
            AIM_AT_OPPONENT();
        return;
    }

    case AliceObjectDeployableDollChild:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        return;

    case AliceObjectShot6BChildB:
        scale_x = 4;
        scale_y = 0.1f;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        count_0 = 0;
        return;

    case AliceObjectNingyouSousou: {
        float params[3];
        attack_state.skill_index = AliceLevelNingyouSousou;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 4;
            if (owner_character->skill_levels[AliceLevelNingyouSousou] >= 2)
                attack_state.remaining_hits = 5;
            if (owner_character->skill_levels[AliceLevelNingyouSousou] >= 4)
                ++attack_state.remaining_hits;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_PARENTED(AliceObjectNingyouSousou, 1, 3);
        }
        if (sequence_index == 4 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 5) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case AliceObjectNingyouKisou: {
        float params[3];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = AliceLevelNingyouKisou;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            SPAWN_PARENTED(AliceObjectNingyouKisou, 1, 3);
        }
        if (sequence_index == 2 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 3) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case AliceObjectNingyouMusou: {
        float params[3];
        attack_state.skill_index = AliceLevelNingyouMusou;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 2) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(AliceObjectNingyouMusou, 1, 3);
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(AliceObjectNingyouMusou, 1, 3);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectNingyouKasou: {
        float params[3];
        attack_state.skill_index = AliceLevelNingyouKasou;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
            attack_state.remaining_hits =
                owner_character->skill_levels[AliceLevelNingyouKasou] >= 4;
        }
        if (sequence_index == 2) {
            params[SpawnParamVelocityX0] = 0;
            params[SpawnParamVelocityY1] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(AliceObjectNingyouKasou, 1, 3);
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(AliceObjectNingyouKasou, 1, 3);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectOoedoKarakuriDoll: {
        float params[3];
        attack_state.skill_index = AliceLevelOoedoKarakuriDoll;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 9) {
            stage_projection_enabled = 1;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 2) {
            params[SpawnParamVelocityX0] = 0;
            params[SpawnParamVelocityY1] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(AliceObjectOoedoKarakuriDoll, 1, 3);
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(AliceObjectOoedoKarakuriDoll, 1, 3);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectNingyouOkisou: {
        float params[4];
        attack_state.skill_index = AliceLevelNingyouOkisou;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            params[SpawnParamDelay3] = 0;
            SPAWN_PARENTED(AliceObjectNingyouOkisou, 1, 4);
        }
        if (sequence_index == 6 && parent_object)
            AIM_AT_OPPONENT();
        return;
    }

    case AliceObjectNingyouSensou: {
        float params[3];
        attack_state.skill_index = AliceLevelNingyouSensou;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = -2;
            velocity_y = 0;
        }
        if (sequence_index == 4) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            spawn_unparented_related_object(AliceObjectNingyouSensou, position_x - facing * 140,
                                            position_y, facing, 1, params, 3);
        }
        return;
    }

    case Alice::COMMANDED_DOLL: {
        float params[3];
        attack_state.skill_index = AliceLevelNingyouShinki;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 4;
            if (owner_character->skill_levels[AliceLevelNingyouShinki] >= 2)
                attack_state.remaining_hits = 5;
            if (owner_character->skill_levels[AliceLevelNingyouShinki] >= 4)
                ++attack_state.remaining_hits;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_PARENTED(AliceObjectNingyouSousou, 1, 3);
        }
        if (sequence_index == 4 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 5) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case Alice::DOLL_CHAIN_PROJECTILE:
        attack_state.skill_index = AliceLevelSeekerWire;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 3 || sequence_index == 5 ||
            sequence_index == 6)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2 || sequence_index == 4)
            growth_0 = 0.4f;
        return;

    case AliceObjectSummonOrbitDoll:
        speed_1 = 20;
        attack_state.remaining_hits = 1;
        return;

    case AliceObjectOrbitDollActivation: {
        float params[3];
        attack_state.skill_index = AliceLevelNingyouSp;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 5) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED(AliceObjectOrbitDollActivation, 1, 3);
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case AliceObjectOrbitDollAllActivation: {
        float params[3];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = AliceLevelNingyouSp;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 5) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED(AliceObjectOrbitDollAllActivation, 1, 3);
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case AliceObjectMelee: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_PARENTED(AliceObjectMelee, 1, 3);
        }
        if (sequence_index == 5 || sequence_index == 13)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 6) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_PARENTED(AliceObjectMelee, 1, 3);
        }
        if (sequence_index == 8) {
            for (int n = 0; n < 6; ++n) {
                params[SpawnParamHeading] = n * 60.0 + 30.0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 6;
                if (!(params[SpawnParamHeading] <= 90.0) && !(params[SpawnParamHeading] >= 270.0))
                    SPAWN_PARENTED(AliceObjectMelee, 1, 3);
                else
                    SPAWN_PARENTED(AliceObjectMelee, -1, 3);
            }
        }
        if (sequence_index == 10 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 11) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_PARENTED(AliceObjectMelee, 1, 3);
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 14) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_PARENTED(AliceObjectMelee, 1, 3);
        }
        if (sequence_index == 16) {
            for (int n = 0; n < 6; ++n) {
                params[SpawnParamHeading] = n * 60.0 + 30.0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 14;
                if (!(params[SpawnParamHeading] <= 90.0) && !(params[SpawnParamHeading] >= 270.0))
                    SPAWN_PARENTED(AliceObjectMelee, 1, 3);
                else
                    SPAWN_PARENTED(AliceObjectMelee, -1, 3);
            }
        }
        if (sequence_index == 19) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_PARENTED(AliceObjectMelee, 1, 3);
        }
        if (sequence_index == 22) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case AliceObjectArtfulSacrifice: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            float const dx = attack_state.opponent->position_x - position_x;
            float const magnitude = fabs(static_cast<double>(dx));
            velocity_x = magnitude / 42.0;
            if (velocity_x < 2)
                velocity_x = 2;
            velocity_y = 20;
        }
        if (sequence_index == 2) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(AliceObjectArtfulSacrifice, -1, 3);
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(AliceObjectArtfulSacrifice, 1, 3);
            for (int angle = 0; angle < 360; angle += 45) {
                params[SpawnParamHeading] = angle;
                params[SpawnParamSpeed] = 30;
                params[SpawnParamVariant] = 5;
                SPAWN_UNPARENTED(AliceObjectArtfulSacrifice, 1, 3);
            }
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectLittleLegion: {
        float params[4];
        speed_2 = 20;
        radius_3 = 100;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            anchor_x_0 = position_x;
            saved_y_1 = position_y;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            params[SpawnParamAngle3] = 0;
            SPAWN_PARENTED(AliceObjectLittleLegion, 1, 4);
        }
        if (sequence_index == 4 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 5) {
            scale_y = scale_x = 2;
            rotation_x = 70;
        }
        return;
    }

    case AliceObjectShanghaiDoll: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 5) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED(AliceObjectShanghaiDoll, 1, 3);
        }
        if (sequence_index == 6) {
            owner_character->play_character_sound(23);
            scale_x = 50;
            attack_state.remaining_hits = 0;
            scale_y = 0.1f;
        }
        if (sequence_index == 7)
            rotation_y = 70;
        return;
    }

    case AliceObjectReturnInanimateness: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            float const dx = attack_state.opponent->position_x - position_x;
            float const magnitude = fabs(static_cast<double>(dx));
            velocity_x = magnitude / 22.0;
            if (velocity_x < 2)
                velocity_x = 2;
            velocity_y = 20;
        }
        if (sequence_index == 2) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(AliceObjectReturnInanimateness, -1, 3);
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(AliceObjectReturnInanimateness, 1, 3);
            for (int angle = 0; angle < 360; angle += 30) {
                params[SpawnParamHeading] = angle;
                params[SpawnParamSpeed] = 40;
                params[SpawnParamVariant] = 5;
                SPAWN_UNPARENTED(AliceObjectReturnInanimateness, 1, 3);
            }
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectDollsWar: {
        float params[4];
        speed_2 = 30;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            anchor_x_0 = position_x;
            saved_y_1 = position_y;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            params[SpawnParamAngle3] = 0;
            SPAWN_PARENTED(AliceObjectLittleLegion, 1, 4);
        }
        if (sequence_index == 4 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 5) {
            scale_y = scale_x = 2;
            rotation_x = 70;
            rotation_z = 0;
        }
        if (sequence_index == 6) {
            scale_y = scale_x = 2.5f;
            rotation_x = 70;
            rotation_z = 0;
        }
        return;
    }

    case AliceObjectHouraiDoll: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 5) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED(AliceObjectHouraiDoll, 1, 3);
        }
        if (sequence_index == 6) {
            owner_character->play_character_sound(27);
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case AliceObjectSeekerDolls: {
        float params[4];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_PARENTED(AliceObjectSeekerDolls, 1, 3);
        }
        if (sequence_index == 7 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 8) {
            spin_0 = (static_cast<int>(spawn_params[SpawnParamOrdinal3]) % 2) * 4 - 2.0;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 0;
            scale_x = 4;
            scale_y = 0.1f;
            rotation_z = spawn_params[SpawnParamHeading];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 9;
            params[SpawnParamOrdinal3] = 0;
            SPAWN_PARENTED(AliceObjectSeekerDolls, 1, 4);
        }
        return;
    }

    case AliceObjectHollandDoll: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_PARENTED(AliceObjectHollandDoll, -1, 3);
        }
        if (sequence_index == 3) {
            ease_0 = 1;
            scale_y = scale_x = 0.25f;
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = 0;
            scale_x = 1.5f;
        }
        return;
    }

    case AliceObjectFutureBunraku: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            velocity_x = 10;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 20;
            SPAWN_PARENTED(AliceObjectFutureBunraku, -1, 3);
            params[SpawnParamVariant] = 24;
            SPAWN_PARENTED(AliceObjectFutureBunraku, -1, 3);
        }
        if (sequence_index == 21 || sequence_index == 22) {
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 23) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        if (sequence_index >= 26 && sequence_index <= 32) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 33) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 34;
            SPAWN_PARENTED(AliceObjectFutureBunraku, 1, 3);
        }
        if (sequence_index == 34) {
            owner_character->play_character_sound(23);
            attack_state.remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case Alice::SPELL_COMMANDED_DOLL:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 6)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
        return;

    case AliceStoryObjectSuicideSquad: {
        float params[3];
        attack_state.skill_index = AliceLevelNingyouMusou;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(AliceStoryObjectSuicideSquad, 1, 3);
            params[SpawnParamVariant] = 5;
            SPAWN_UNPARENTED(AliceStoryObjectSuicideSquad, 1, 3);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    }

    case AliceStoryObjectSoldierOfCross: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            SPAWN_PARENTED(AliceStoryObjectSoldierOfCross, 1, 3);
        }
        if (sequence_index == 2 && parent_object)
            AIM_AT_OPPONENT();
        if (sequence_index == 3 || sequence_index == 4) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case AliceStoryObjectSoullessFolkDance:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], 10);
            saved_x_0 = position_x;
            saved_y_1 = position_y;
        }
        if (sequence_index == 5)
            rotation_z = spawn_params[SpawnParamHeading];
        return;

    case AliceStoryObjectSoullessFolkDanceChild: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 6) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 7.0;
            SPAWN_UNPARENTED(AliceStoryObjectSoullessFolkDanceChild, 1, 3);
            scale_y = 0.5f;
            scale_x = 3;
        }
        return;
    }

    case FighterObjectParticle:
        start_common_particle();
        return;
        // The no-op state has its own switch entry.

    case FighterObjectGuardBarrier:
        return;

    case FighterObjectStoryCarrier:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        return;
    }
}

namespace th105 {
#undef AIM_AT_OPPONENT
}
