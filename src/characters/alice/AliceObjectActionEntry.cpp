// JP1.06a AliceObject slot+3C @ 0x0050C1C0. Numeric states and offset views
// precede naming; complete callable and emitted metadata are compared together.
#include "characters/FighterCommandBits.hpp"
#include "AliceObjectActionEntry.hpp"
#include "engine/AngleAtan2.hpp"
#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"

using namespace th105;

namespace th105 {
#define SELECT() select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]))
#define MOVE() set_velocity_polar(spawn_params[SpawnParamHeading],spawn_params[SpawnParamSpeed])
#define SPAWN(a, l, c)                                                                           \
    spawn_parented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                  l, payload, c)
#define UNSPAWN(a, l, c)                                                                           \
    spawn_unparented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                    l, payload, c)
#define AIM()                                                                                    \
    {                                                                                            \
        rotation_z = -atan2_degrees(                                                             \
            static_cast<float>(attack_state.opponent->position_y + 100.0 - position_y),          \
            static_cast<float>(attack_state.opponent->position_x - position_x));                 \
        dx_squared_0 =                                                                           \
            (parent_object->position_x - position_x) * (parent_object->position_x - position_x); \
        dy_squared_1 =                                                                           \
            (parent_object->position_y - position_y) * (parent_object->position_y - position_y); \
        float const distance = static_cast<float>(sqrt(dy_squared_1 + dx_squared_0));            \
        distance_2 = distance;                                                                   \
        scale_x = distance_2 * 0.00390625;                                                       \
    }
__forceinline static float random_float(int n) { return static_cast<float>(static_cast<unsigned>(selector_random_roll(n))); }
} // namespace th105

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
        SELECT();
        return;

    case AliceObjectShotBA: {
        float payload[3];
        if (spawn_params[SpawnParamVariant] >= 2)
            SELECT();
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 10;
        }
        if (sequence_index == 7) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(AliceObjectShot6B, 1, 3);
        }
        if (sequence_index == 10) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 12;
            attack_state.remaining_hits = 8;
            SPAWN(AliceObjectShotBA, 1, 3);
            for (float n = 0; n <= 3; n += 1.0) {
                payload[0] = 0;
                payload[1] = n * 90.0;
                payload[2] = 11;
                SPAWN(AliceObjectShotBA, 1, 3);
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
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(AliceObjectShot6B, 1, 3);
        }
        if (sequence_index == 6 && parent_object)
            AIM();
        return;
    }

    case AliceObjectShot6BChild:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index >= 7) {
            random_0 = selector_random_roll(15) + 5;
            float product = random_float(15)*static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(product + 0.5);
        }
        return;

    case Alice::DEPLOYABLE_DOLL: {
        float payload[3];
        if (spawn_params[SpawnParamVariant] >= 2)
            SELECT();
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(Alice::DEPLOYABLE_DOLL, 1, 3);
        }
        if (sequence_index == 7 && parent_object)
            AIM();
        return;
    }

    case AliceObjectDeployableDollChild:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        return;

    case AliceObjectShot6BChildB:
        scale_x = 4;
        scale_y = 0.1f;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        count_0 = 0;
        return;

    case AliceObjectNingyouSousou: {
        float payload[3];
        attack_state.skill_index = 0;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 4;
            if (owner_character->skill_levels[AliceLevelNingyouSousou] >= 2)
                attack_state.remaining_hits = 5;
            if (owner_character->skill_levels[AliceLevelNingyouSousou] >= 4)
                ++attack_state.remaining_hits;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(AliceObjectNingyouSousou, 1, 3);
        }
        if (sequence_index == 4 && parent_object)
            AIM();
        if (sequence_index == 5) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case AliceObjectNingyouKisou: {
        float payload[3];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 4;
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(AliceObjectNingyouKisou, 1, 3);
        }
        if (sequence_index == 2 && parent_object)
            AIM();
        if (sequence_index == 3) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case AliceObjectNingyouMusou: {
        float payload[3];
        attack_state.skill_index = 1;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0)
            MOVE();
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(AliceObjectNingyouMusou, 1, 3);
            payload[2] = 4;
            UNSPAWN(AliceObjectNingyouMusou, 1, 3);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectNingyouKasou: {
        float payload[3];
        attack_state.skill_index = 5;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
            attack_state.remaining_hits = owner_character->skill_levels[AliceLevelNingyouKasou] >= 4;
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(AliceObjectNingyouKasou, 1, 3);
            payload[2] = 4;
            UNSPAWN(AliceObjectNingyouKasou, 1, 3);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectOoedoKarakuriDoll: {
        float payload[3];
        attack_state.skill_index = 9;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0 || sequence_index == 9) {
            stage_projection_enabled = 1;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(AliceObjectOoedoKarakuriDoll, 1, 3);
            payload[2] = 4;
            UNSPAWN(AliceObjectOoedoKarakuriDoll, 1, 3);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectNingyouOkisou: {
        float payload[4];
        attack_state.skill_index = 2;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            payload[3] = 0;
            SPAWN(AliceObjectNingyouOkisou, 1, 4);
        }
        if (sequence_index == 6 && parent_object)
            AIM();
        return;
    }

    case AliceObjectNingyouSensou: {
        float payload[3];
        attack_state.skill_index = 6;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_x = -2;
            velocity_y = 0;
        }
        if (sequence_index == 4) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            spawn_unparented_related_object(
                AliceObjectNingyouSensou, static_cast<float>(position_x - static_cast<signed char>(facing) * 140),
                position_y, static_cast<unsigned char>(facing), 1,
                payload, 3);
        }
        return;
    }

    case Alice::COMMANDED_DOLL: {
        float payload[3];
        attack_state.skill_index = 3;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 4;
            if (owner_character->skill_levels[AliceLevelNingyouShinki] >= 2)
                attack_state.remaining_hits = 5;
            if (owner_character->skill_levels[AliceLevelNingyouShinki] >= 4)
                ++attack_state.remaining_hits;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(AliceObjectNingyouSousou, 1, 3);
        }
        if (sequence_index == 4 && parent_object)
            AIM();
        if (sequence_index == 5) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case Alice::DOLL_CHAIN_PROJECTILE:
        attack_state.skill_index = 11;
        SELECT();
        if (sequence_index == 0 || sequence_index == 3 || sequence_index == 5 || sequence_index == 6)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2 || sequence_index == 4)
            growth_0 = 0.4f;
        return;

    case AliceObjectSummonOrbitDoll:
        speed_1 = 20;
        attack_state.remaining_hits = 1;
        return;

    case AliceObjectOrbitDollActivation: {
        float payload[3];
        attack_state.skill_index = 7;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(AliceObjectOrbitDollActivation, 1, 3);
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case AliceObjectOrbitDollAllActivation: {
        float payload[3];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 7;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(AliceObjectOrbitDollAllActivation, 1, 3);
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case AliceObjectMelee: {
        float payload[3];
        SELECT();
        if (sequence_index == 1) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(AliceObjectMelee, 1, 3);
        }
        if (sequence_index == 5 || sequence_index == 13)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(AliceObjectMelee, 1, 3);
        }
        if (sequence_index == 8) {
            for (int n = 0; n < 6; ++n) {
                payload[0] = n * 60.0 + 30.0;
                payload[1] = 0;
                payload[2] = 6;
                if (!(payload[0] <= 90.0) && !(payload[0] >= 270.0))
                    SPAWN(AliceObjectMelee, 1, 3);
                else
                    SPAWN(AliceObjectMelee, -1, 3);
            }
        }
        if (sequence_index == 10 && parent_object)
            AIM();
        if (sequence_index == 11) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(AliceObjectMelee, 1, 3);
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 14) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(AliceObjectMelee, 1, 3);
        }
        if (sequence_index == 16) {
            for (int n = 0; n < 6; ++n) {
                payload[0] = n * 60.0 + 30.0;
                payload[1] = 0;
                payload[2] = 14;
                if (!(payload[0] <= 90.0) && !(payload[0] >= 270.0))
                    SPAWN(AliceObjectMelee, 1, 3);
                else
                    SPAWN(AliceObjectMelee, -1, 3);
            }
        }
        if (sequence_index == 19) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(AliceObjectMelee, 1, 3);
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
        float payload[3];
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            float const dx = attack_state.opponent->position_x-position_x;
            float const magnitude = static_cast<float>(fabs(static_cast<double>(dx)));
            velocity_x = magnitude / 42.0;
            if (velocity_x < 2)
                velocity_x = 2;
            velocity_y = 20;
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(AliceObjectArtfulSacrifice, -1, 3);
            payload[2] = 4;
            UNSPAWN(AliceObjectArtfulSacrifice, 1, 3);
            for (int angle = 0; angle < 360; angle += 45) {
                payload[0] = angle;
                payload[1] = 30;
                payload[2] = 5;
                UNSPAWN(AliceObjectArtfulSacrifice, 1, 3);
            }
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectLittleLegion: {
        float payload[4];
        speed_2 = 20;
        radius_3 = 100;
        SELECT();
        if (sequence_index == 0) {
            anchor_x_0 = position_x;
            saved_y_1 = position_y;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(AliceObjectLittleLegion, 1, 4);
        }
        if (sequence_index == 4 && parent_object)
            AIM();
        if (sequence_index == 5) {
            scale_y = scale_x = 2;
            rotation_x = 70;
        }
        return;
    }

    case AliceObjectShanghaiDoll: {
        float payload[3];
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(AliceObjectShanghaiDoll, 1, 3);
        }
        if (sequence_index == 6) {
            owner_character->dispatch_character_wave_handle(23);
            scale_x = 50;
            attack_state.remaining_hits = 0;
            scale_y = 0.1f;
        }
        if (sequence_index == 7)
            rotation_y = 70;
        return;
    }

    case AliceObjectReturnInanimateness: {
        float payload[3];
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            float const dx = attack_state.opponent->position_x-position_x;
            float const magnitude = static_cast<float>(fabs(static_cast<double>(dx)));
            velocity_x = magnitude / 22.0;
            if (velocity_x < 2)
                velocity_x = 2;
            velocity_y = 20;
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(AliceObjectReturnInanimateness, -1, 3);
            payload[2] = 4;
            UNSPAWN(AliceObjectReturnInanimateness, 1, 3);
            for (int angle = 0; angle < 360; angle += 30) {
                payload[0] = angle;
                payload[1] = 40;
                payload[2] = 5;
                UNSPAWN(AliceObjectReturnInanimateness, 1, 3);
            }
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    }

    case AliceObjectDollsWar: {
        float payload[4];
        speed_2 = 30;
        SELECT();
        if (sequence_index == 0) {
            anchor_x_0 = position_x;
            saved_y_1 = position_y;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(AliceObjectLittleLegion, 1, 4);
        }
        if (sequence_index == 4 && parent_object)
            AIM();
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
        float payload[3];
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(AliceObjectHouraiDoll, 1, 3);
        }
        if (sequence_index == 6) {
            owner_character->dispatch_character_wave_handle(27);
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case AliceObjectSeekerDolls: {
        float payload[4];
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(AliceObjectSeekerDolls, 1, 3);
        }
        if (sequence_index == 7 && parent_object)
            AIM();
        if (sequence_index == 8) {
            spin_0 = (static_cast<int>(spawn_params[SpawnParamOrdinal3])%2) * 4 - 2.0;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 0;
            scale_x = 4;
            scale_y = 0.1f;
            rotation_z = spawn_params[SpawnParamHeading];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 9;
            payload[3] = 0;
            SPAWN(AliceObjectSeekerDolls, 1, 4);
        }
        return;
    }

    case AliceObjectHollandDoll: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(AliceObjectHollandDoll, -1, 3);
        }
        if (sequence_index == 3) {
            angle_0 = 1;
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
        float payload[3];
        SELECT();
        if (sequence_index == 1) {
            velocity_x = 10;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 20;
            SPAWN(AliceObjectFutureBunraku, -1, 3);
            payload[2] = 24;
            SPAWN(AliceObjectFutureBunraku, -1, 3);
        }
        if (sequence_index == 21 || sequence_index == 22) {
            rotation_z = spawn_params[SpawnParamHeading];
            MOVE();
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
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 34;
            SPAWN(AliceObjectFutureBunraku, 1, 3);
        }
        if (sequence_index == 34) {
            owner_character->dispatch_character_wave_handle(23);
            attack_state.remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case Alice::SPELL_COMMANDED_DOLL:
        SELECT();
        if (sequence_index == 6)
            scale_y = scale_x = static_cast<float>(random_float(10)*static_cast<double>(0.1f) + 0.5);
        return;

    case AliceStoryObjectSuicideSquad: {
        float payload[3];
        attack_state.skill_index = 1;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0)
            MOVE();
        if (sequence_index == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            UNSPAWN(AliceStoryObjectSuicideSquad, 1, 3);
            payload[2] = 5;
            UNSPAWN(AliceStoryObjectSuicideSquad, 1, 3);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    }

    case AliceStoryObjectSoldierOfCross: {
        float payload[3];
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(AliceStoryObjectSoldierOfCross, 1, 3);
        }
        if (sequence_index == 2 && parent_object)
            AIM();
        if (sequence_index == 3 || sequence_index == 4) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case AliceStoryObjectSoullessFolkDance:
        SELECT();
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
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index <= 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 7.0;
            UNSPAWN(AliceStoryObjectSoullessFolkDanceChild, 1, 3);
            scale_y = 0.5f;
            scale_x = 3;
        }
        return;
    }

    case FighterObjectParticle:
        start_common_particle();
        return;
        // Explicit no-op state has its own observed switch-table entry.

    case FighterObjectGuardBarrier:
        return;

    case FighterObjectStoryCarrier:
        SELECT();
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        return;
    }
}

namespace th105 {
#undef AIM
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT
}
