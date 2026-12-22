#include "characters/FighterCommandBits.hpp"
#include "characters/remilia/RemiliaObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/remilia/RemiliaActions.hpp"

using namespace th105;

namespace th105 {

__forceinline static float random_float(int limit) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(limit)));
}

} // namespace th105

void RemiliaObject::finalize_action() {
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    work_float_3 = 0.0f;
    graze_count = 0;
    work_float_4 = 0.0f;
    clash_count = 0;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;
    switch (current_action) {
    case RemiliaObjectShotB:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            float payload[3];
            payload[0] = spawn_params[SpawnParamHeading];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_parented_related_object(RemiliaObjectShotB, position_x, position_y, facing, -1,
                           payload, 3);
        }
        if (sequence_index == 1)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 2 || sequence_index == 3) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.05f + 1.0f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case RemiliaObjectShotC:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            attack_state.remaining_hits = 10;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    case 803:
        attack_state.remaining_hits = 1;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaObjectDemonLordWalkA:
        attack_state.skill_index = 0;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.05f + 1.0f;
        }
        return;
    case RemiliaObjectVampireClaw:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaObjectServantFlier:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 1;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            rotation_y = 70.0f;
            work_float_0 = 1.0f;
            work_float_1 = random_float(360) - 180.0f;
            work_float_3 = (work_float_1 < 0.0f) * 2;
            work_float_4 = 10.0f;
        }
        if (sequence_index == 1) {
            replace_secondary_animation(991, 10.0f, 20, 1, 2);
            attack_state.remaining_hits = 2;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 2) {
            rotation_y = 70.0f;
            work_float_0 = 0.15f;
        }
        if (sequence_index == 3) {
            rotation_y = 70.0f;
            work_float_0 = 0.2f;
            work_float_1 = 12.0f;
        }
        return;
    case RemiliaObjectChainGang:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 5;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaObjectDemonsDinnerFork:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 9;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        return;
    case RemiliaObjectDemonLordCradle:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaObjectDemonLordWalkB:
        attack_state.skill_index = 6;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            attack_state.remaining_hits = 4;
        if (sequence_index == 3)
            attack_state.remaining_hits = 4;
        if (sequence_index == 4)
            attack_state.remaining_hits = 4;
        return;
    case RemiliaObjectDemonLordArrow:
        attack_state.skill_index = 3;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            center_x = 0.0f;
            center_y = 80.0f;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    case RemiliaObjectSealingFear:
        attack_state.skill_index = 7;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0:
            rotation_z = random_float(360);
            rotation_x = 85 * facing;
            return;
        case 1:
            rotation_z = random_float(360);
            work_float_1 = random_float(20) * 0.1f - 1.0f;
            return;
        case 3:
            rotation_z = random_float(360);
            rotation_x = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50)) * facing;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                rotation_y = 180.0f;
            scale_y = scale_x = random_float(40) * 0.01f + 0.8f;
            return;
        case 4:
        case 6:
            attack_state.remaining_hits = 1;
            return;
        case 5:
            scale_x = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            return;
        case 7:
            scale_x = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            return;
        }
        return;
    case RemiliaObjectMelee:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaObjectRedNightlessCastle:
        ignores_time_stop = 1;
        attack_state.remaining_hits = 1;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaObjectHeartBreak:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0 || sequence_index == 1)
            ignores_time_stop = 1;
        if (sequence_index == 2 || sequence_index == 3) {
            double const angle = spawn_params[0];
            attack_state.remaining_hits = 1;
            rotation_z = static_cast<float>(angle);
        }
        if (sequence_index == 4)
            work_float_0 = 0.25f;
        return;
    case RemiliaObjectDemonKingCradle:
        ignores_time_stop = 1;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0 || sequence_index == 1) {
            rotation_z = random_float(360);
            rotation_y = 45.0f;
            rotation_x = -45 * facing;
            work_float_0 = 0.3f;
            work_float_1 = 12.0f;
        }
        return;
    case RemiliaObjectScarletDevil:
        ignores_time_stop = 1;
        attack_state.remaining_hits = 1;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 4)
            work_float_0 = 1.0f;
        if (sequence_index == 6) {
            scale_x = static_cast<float>(random_float(100) * 0.01f) + 0.25f;
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 10.0f;
            aux_sprite->scale_y = 10.0f;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y;
            aux_sprite->facing = facing;
            velocity_y = 30.0f;
        }
        return;
    case RemiliaObjectSpearTheGungnir:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0 || sequence_index == 1)
            ignores_time_stop = 1;
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 5;
            float payload[3];
            payload[0] = spawn_params[SpawnParamHeading];
            payload[1] = 0.0f;
            payload[2] = 6.0f;
            spawn_parented_related_object(RemiliaObjectSpearTheGungnir, position_x, position_y, facing, 1,
                           payload, 3);
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 4)
            work_float_0 = 0.25f;
        if (sequence_index == 5) {
            rotation_y = 70.0f;
            work_float_0 = 0.4f;
            work_float_1 = 12.0f;
        }
        if (sequence_index == 6)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 7)
            work_float_0 = 0.4f;
        return;
    case RemiliaObjectDraculaCradle:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0 || sequence_index == 1) {
            rotation_z = random_float(360);
            rotation_y = 60.0f;
            rotation_x = -50 * facing;
            work_float_0 = 0.6f;
            work_float_1 = 12.0f;
        }
        if (sequence_index == 2) {
            rotation_z = -120.0f;
            work_float_0 = 1.0f;
        }
        return;
    case RemiliaObjectBadLadyScramble:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0 || sequence_index == 1) {
            rotation_z = random_float(360);
            rotation_y = 60.0f;
            rotation_x = 50 * facing;
            work_float_0 = 0.6f;
            work_float_1 = 12.0f;
        }
        if (sequence_index == 2) {
            rotation_z = -60.0f;
            work_float_0 = 1.0f;
        }
        return;
    case RemiliaObjectMiserableFate:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaStoryObjectMiserableFate:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case RemiliaStoryObjectBombardNight:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0:
            rotation_z = random_float(360);
            rotation_x = 85 * facing;
            return;
        case 1:
            rotation_z = random_float(360);
            work_float_1 = random_float(20) * 0.1f - 1.0f;
            return;
        case 2:
            rotation_z = spawn_params[SpawnParamHeading];
            return;
        case 3:
            rotation_z = random_float(360);
            rotation_x = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50)) * facing;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                rotation_y = 180.0f;
            scale_y = scale_x = random_float(40) * 0.01f + 0.8f;
            return;
        case 4:
            attack_state.remaining_hits = 1;
            return;
        case 5:
            scale_x = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            return;
        case 6:
            scale_y = scale_x = 3.0f;
            color_alpha = 0;
            rotation_x = 85.0f;
            return;
        case 7:
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            return;
        case 8:
            rotation_z = spawn_params[SpawnParamHeading];
            return;
        case 9:
            rotation_z = spawn_params[SpawnParamHeading];
            return;
        case 10:
            rotation_z = random_float(360);
            rotation_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50));
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                rotation_x = 180.0f;
            scale_y = scale_x = random_float(40) * 0.01f + 0.8f;
            return;
        }
        return;
    case RemiliaStoryObjectVampireSwoop:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0 || sequence_index == 5) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            color_alpha = 0;
            attack_state.remaining_hits = 0;
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2) {
            work_float_0 = 1.0f;
            rotation_z = random_float(360);
            rotation_x = random_float(140) - 70.0f;
            rotation_y = random_float(140) - 70.0f;
        }
        if (sequence_index == 3)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5f;
        return;
    case RemiliaStoryObjectRemiliaStalker:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 1)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5f;
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 5)
            scale_y = scale_x = random_float(15) * 0.1f + 0.25f;
        if (sequence_index == 6) {
            work_float_0 = 1.0f;
            rotation_z = random_float(360);
            rotation_x = random_float(140) - 70.0f;
            rotation_y = random_float(140) - 70.0f;
        }
        if (sequence_index == 7) {
            work_float_0 = 1.0f;
            color_alpha = 0;
        }
        return;
    case FighterObjectParticle:
        start_common_particle();
        return;
    case FighterObjectGuardBarrier:
        return;
    }
}
