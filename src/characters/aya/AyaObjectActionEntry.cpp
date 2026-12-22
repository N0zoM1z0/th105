#include "characters/FighterCommandBits.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/aya/AyaObject.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/aya/AyaActions.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

__forceinline static float unsigned_mt_mod_as_float(unsigned int limit)
{
    return static_cast<float>(mt19937_next_u32() % limit);
}

} // namespace th105

void AyaObject::finalize_action()
{
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    graze_count = 0;
    work_float_3 = 0.0f;
    clash_count = 0;
    work_float_4 = 0.0f;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;

    float shared_scalar;

    switch (current_action) {
    case AyaObjectShotB:
        attack_state.remaining_hits = 1;
        scale_x = 2.0f;
        scale_y = 2.0f;
        rotation_z = spawn_params[SpawnParamHeading];
        work_short_0 = 3;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case AyaObjectShotC:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case 803: {
        float *const heading = spawn_params;
        attack_state.remaining_hits = 1;
        select_sequence(static_cast<int>(heading[2]));
        if (sequence_index == 0)
            attack_state.remaining_hits = 3;
        return;
    }

    case AyaObjectShot6C:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        return;

    case AyaObjectShot2B: {
        attack_state.remaining_hits = 1;
        scale_x = 2.0f;
        scale_y = 2.0f;
        rotation_z = unsigned_mt_mod_as_float(360);
        float *const heading = spawn_params;
        rotation_x = 65.0f;
        set_velocity_polar(heading[0], heading[1]);
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    }

    case AyaObjectShippuusen:
        attack_state.skill_index = 0;
        scale_x = 1.5f;
        attack_state.remaining_hits = 1;
        scale_y = 1.5f;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case AyaObjectReppuusen:
        attack_state.skill_index = 4;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case AyaObjectUnlistedSkill: {
        ::Aya *const owner = owner_character;
        attack_state.skill_index = 8;
        attack_state.remaining_hits = 1;
        work_float_0 = static_cast<float>(175 * facing) + owner->position_x;
        work_float_1 = owner->position_y + 130.0f;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        int const sequence = sequence_index;
        switch (sequence) {
        case 0:
            rotation_z =
                -spawn_params[SpawnParamHeading] - static_cast<float>(90 * facing);
            return;
        case 2:
            rotation_z = unsigned_random_as_float(360);
            work_float_1 = unsigned_random_as_float(20) * 0.1f - 1.0f;
            return;
        }
        return;
    }

    case AyaObjectShissoufuubi:
        rotation_z = spawn_params[SpawnParamHeading];
        return;

    case AyaObjectShissouYuubi:
        rotation_z = spawn_params[SpawnParamHeading];
        return;

    case AyaObjectTenguNameshi: {
        {
            float *const heading = spawn_params;
            attack_state.skill_index = 9;
            select_sequence(static_cast<int>(heading[2]));
        }
        int const sequence = sequence_index;
        switch (sequence) {
        case 2: {
            float const scale = unsigned_mt_mod_as_float(10) * 0.1f + 1.0f;
            scale_x = scale;
            scale_y = scale;
            rotation_z = unsigned_random_as_float(360);
            work_float_0 = unsigned_random_as_float(20) + 10.0f;
            rotation_y = unsigned_random_as_float(25) + 50.0f;
            rotation_x =
                static_cast<float>(facing) * spawn_params[0];
            return;
        }
        case 0: {
            float *const heading = spawn_params;
            attack_state.remaining_hits = 1;
            rotation_z = heading[0];
            float payload[3] = {0.0f, 0.0f, 1.0f};
            reinterpret_cast< ::AyaObject *>(this)->spawn_unparented_related_object(
                AyaObjectTenguNameshi,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1,
                payload,
                3);
            return;
        }
        }
        return;
    }

    case AyaObjectTenguTachiTsumuji: {
        work_float_0 = 0.5f;
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 2 || sequence_index == 3) {
            float const scale = unsigned_mt_mod_as_float(50) * 0.01f;
            scale_x = scale;
            scale_y = scale;
            rotation_x = unsigned_mt_mod_as_float(60) + 60.0f;
            rotation_y = unsigned_mt_mod_as_float(60) - 30.0f;
            rotation_z = unsigned_mt_mod_as_float(360);
        }
        if (sequence_index == 4 ||
            sequence_index == 5 ||
            sequence_index == 6) {
            float *const heading = spawn_params;
            rotation_z = heading[0];
        }
        return;
    }

    case AyaObjectTenguDownburst: {
        {
            float *const heading = spawn_params;
            attack_state.skill_index = 6;
            attack_state.remaining_hits = 1;
            rotation_z = heading[0];
            select_sequence(static_cast<int>(heading[2]));
        }
        if (sequence_index == 1) {
            if (static_cast<unsigned int>(selector_random_roll(100)) <= 49u)
                work_float_1 = 1.0f;
            else
                work_float_1 = -1.0f;
        }
        if (sequence_index == 3) {
            float *const heading = spawn_params;
            velocity_x = heading[1];
            velocity_y = 0.0f;
        }
        if (sequence_index == 5)
            rotation_x = 80.0f;
        if (sequence_index == 6) {
            rotation_x = 80.0f;
            reinterpret_cast<unsigned char *>(this)[0x113] = 0x80;
        }
        return;
    }

    case AyaObjectTenguDrum: {
        {
            float *const heading = spawn_params;
            attack_state.skill_index = 10;
            select_sequence(static_cast<int>(heading[2]));
        }
        int const sequence = sequence_index;
        switch (sequence) {
        case 2: {
            float const scale = unsigned_mt_mod_as_float(10) * 0.1f + 1.0f;
            scale_x = scale;
            scale_y = scale;
            rotation_z = unsigned_random_as_float(360);
            work_float_0 = unsigned_random_as_float(20) + 10.0f;
            rotation_y = unsigned_random_as_float(25) + 50.0f;
            rotation_x =
                static_cast<float>(facing) * spawn_params[0];
            return;
        }
        case 0: {
            float *const heading = spawn_params;
            attack_state.remaining_hits = 1;
            rotation_z = heading[0];
            float payload[3] = {0.0f, 0.0f, 1.0f};
            reinterpret_cast< ::AyaObject *>(this)->spawn_unparented_related_object(
                AyaObjectTenguDrum,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1,
                payload,
                3);
            return;
        }
        }
        return;
    }

    case AyaObjectAnyaNoTsubute:
        attack_state.skill_index = 3;
        attack_state.remaining_hits = 1;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case AyaObjectKamaitachiVeiling: {
        attack_state.skill_index = 7;
        attack_state.remaining_hits = 1;
        if (owner_character->skill_levels[7] == 3)
            attack_state.remaining_hits = 2;
        if (owner_character->skill_levels[7] >= 4)
            attack_state.remaining_hits = 3;
        goto kamaitachi_objects_shared;
    }

    case AyaObjectMomijiSenpuu:
        attack_state.remaining_hits = 1;
        scale_x = 1.0f;
        scale_y = 2.0f;
        velocity_x = 10.0f;
        return;

    case AyaObjectTensonKourin:
        attack_state.remaining_hits = 1;
        scale_x = 1.2f;
        scale_y = 1.2f;
        return;

    case AyaObjectNingenKinsei: {
        attack_state.remaining_hits = 1;
        float scale = unsigned_random_as_float(50) * 0.01f + 1.0f;
        scale_x = scale;
        scale_y = scale;
        rotation_z = unsigned_random_as_float(360);
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            scale = unsigned_random_as_float(100) * 0.01f + 1.0f;
            scale_x = scale;
            scale_y = scale;
        }
        if (sequence_index > 1)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 2)
            work_float_0 = unsigned_random_as_float(20) - 10.0f;
        if (sequence_index == 3)
            work_float_0 = unsigned_random_as_float(14) - 7.0f;
        return;
    }

    case AyaObjectTenguMacroburst: {
        work_float_0 = 0.5f;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            ignores_time_stop = 1;
        if (sequence_index == 2 || sequence_index == 3) {
            ignores_time_stop = 1;
            float const scale = unsigned_mt_mod_as_float(50) * 0.01f;
            scale_x = scale;
            scale_y = scale;
            rotation_x = unsigned_mt_mod_as_float(60) + 60.0f;
            rotation_y = unsigned_mt_mod_as_float(60) - 30.0f;
            rotation_z = unsigned_mt_mod_as_float(360);
        }
        if (sequence_index == 4 || sequence_index == 6)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 4 || sequence_index == 5 || sequence_index == 6 || sequence_index == 7) {
            scale_x = unsigned_random_as_float(35) * 0.01f + 0.85f;
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    }

    case AyaObjectUnlistedSpell204:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;

    case AyaObjectTenguDouKaifuu:
        attack_state.remaining_hits = 10;
        velocity_x = 30.0f;
        scale_x = 2.0f;
        scale_y = 2.0f;
        return;

    case AyaObjectGensouFuubi: {
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3) {
            if (sequence_index == 1) {
                Character *const target = attack_state.opponent;
                float const dx = (target->position_x - position_x) *
                    static_cast<float>(facing);
                spawn_params[SpawnParamHeading] = -atan2_degrees(
                    (target->position_y + 100.0f) - position_y, dx);
                if (spawn_params[SpawnParamHeading] > 10.0f)
                    spawn_params[SpawnParamHeading] = 10.0f;
                if (spawn_params[SpawnParamHeading] < -10.0f)
                    spawn_params[SpawnParamHeading] = -10.0f;
            } else {
                scale_x = 2.0f;
                scale_y = unsigned_random_as_float(8) * 0.1f + 0.25f;
            }
            rotation_z = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 4)
            attack_state.remaining_hits = 1;
        if (sequence_index == 5) {
            scale_y = 30.0f;
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    }

    case AyaObjectKamaitachiBailing:
        attack_state.remaining_hits = 10;
    kamaitachi_objects_shared: {
        work_float_0 = 0.3f;
        scale_x = 0.25f;
        scale_y = 0.25f;
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 1) {
            float *const heading = spawn_params;
            rotation_x = heading[0];
            rotation_y = heading[1];
        }
        return;
    }

    case AyaObjectSarutahikoGuidance: {
        float *const heading = spawn_params;
        scale_x = 3.0f;
        scale_y = 2.0f;
        rotation_z = heading[0];
        select_sequence(static_cast<int>(heading[1]));
        return;
    }

    case AyaStoryObjectSarutahikoGuidance: {
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            float payload[3] = {0.0f, 0.0f, 1.0f};
            reinterpret_cast< ::AyaObject *>(this)->spawn_parented_related_object(
                AyaStoryObjectSarutahikoGuidance,
                position_x,
                position_y + 100.0f,
                static_cast<unsigned char>(facing),
                1,
                payload,
                3);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 1) {
            scale_x = 3.0f;
            scale_y = 2.0f;
        }
        if (sequence_index == 3) {
            scale_x = 2.0f;
            scale_y = 2.0f;
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 5) {
            velocity_x = 30.0f;
            velocity_y = -2.0f;
        }
        return;
    }

    case AyaStoryObjectHyouyouSen: {
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            rotation_z = spawn_params[SpawnParamHeading];
            work_float_0 = spawn_params[SpawnParamHeading];
            work_float_1 = 270.0f;
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 1)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 3) {
            rotation_z = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
        }
        return;
    }

    case AyaStoryObjectToriiTsumuji:
        attack_state.remaining_hits = 1;
        scale_x = 1.0f;
        scale_y = 2.0f;
        velocity_x = spawn_params[1];
        return;

    case AyaStoryObjectGensouFuubi: {
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        short const sequence = sequence_index;
        if (sequence == 1 || sequence == 2 || sequence == 3) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence == 4 || sequence == 5)
            reinterpret_cast<unsigned char *>(this)[0x113] = 0;
        if (sequence == 6) {
            rotation_z = spawn_params[SpawnParamHeading];
            shared_scalar = unsigned_random_as_float(50) * 0.01f;
            scale_x = shared_scalar + 1.0f;
            shared_scalar = unsigned_random_as_float(50) * 0.01f;
            scale_y = shared_scalar + 1.0f;
        }
        if (sequence_index == 7) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            work_float_0 = -5.0f - unsigned_random_as_float(50) * 0.1f;
        }
        return;
    }

    case FighterObjectParticle:
        start_common_particle();
        return;

    case AyaObjectTenguDrumEffect:
    case FighterObjectGuardBarrier:
        rotation_z = 0.0f;
        rotation_y = 60.0f;
        return;

    case AyaStoryObjectDownburst:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            velocity_x = 30.0f;
            velocity_y = 15.0f;
        }
        return;

    default:
        return;
    }
}
