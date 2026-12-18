#include "characters/RosterObjectPools.hpp"
#include "characters/aya/AyaObjectActionView.hpp"
#include "engine/AngleAtan2.hpp"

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

void AyaObjectActionView::initialize_action_entry()
{
    velocity_x() = 0.0f;
    velocity_y() = 0.0f;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    graze_count = 0;
    work_float_3 = 0.0f;
    work_short_5 = 0;
    work_float_4 = 0.0f;
    remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;

    float shared_scalar;

    switch (current_action) {
    case 800:
        remaining_hits = 1;
        sprite_state.scale_x = 2.0f;
        sprite_state.scale_y = 2.0f;
        sprite_state.rotation_z = spawn_params[0];
        work_short_0 = 3;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 801:
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 803: {
        float *const heading = spawn_params;
        remaining_hits = 1;
        select_sequence(static_cast<int>(heading[2]));
        if (sequence_index == 0)
            remaining_hits = 3;
        return;
    }

    case 804:
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        return;

    case 807: {
        remaining_hits = 1;
        sprite_state.scale_x = 2.0f;
        sprite_state.scale_y = 2.0f;
        sprite_state.rotation_z = unsigned_mt_mod_as_float(360);
        float *const heading = spawn_params;
        sprite_state.rotation_x = 65.0f;
        motion_core()->set_velocity_polar(heading[0], heading[1]);
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    }

    case 810:
        state_17c = 0;
        sprite_state.scale_x = 1.5f;
        remaining_hits = 1;
        sprite_state.scale_y = 1.5f;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 811:
        state_17c = 4;
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 812: {
        CharacterObjectEffectEmitter *const owner = owner_character;
        state_17c = 8;
        remaining_hits = 1;
        work_float_0 = static_cast<float>(175 * sprite_state.facing) + owner->position_x;
        work_float_1 = owner->position_y + 130.0f;
        select_sequence(static_cast<int>(spawn_params[2]));
        int const sequence = sequence_index;
        switch (sequence) {
        case 0:
            sprite_state.rotation_z =
                -spawn_params[0] - static_cast<float>(90 * sprite_state.facing);
            return;
        case 2:
            sprite_state.rotation_z = unsigned_random_as_float(360);
            work_float_1 = unsigned_random_as_float(20) * 0.1f - 1.0f;
            return;
        }
        return;
    }

    case 815:
        sprite_state.rotation_z = spawn_params[0];
        return;

    case 816:
        sprite_state.rotation_z = spawn_params[0];
        return;

    case 817: {
        {
            float *const heading = spawn_params;
            state_17c = 9;
            select_sequence(static_cast<int>(heading[2]));
        }
        int const sequence = sequence_index;
        switch (sequence) {
        case 2: {
            float const scale = unsigned_mt_mod_as_float(10) * 0.1f + 1.0f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = unsigned_random_as_float(360);
            work_float_0 = unsigned_random_as_float(20) + 10.0f;
            sprite_state.rotation_y = unsigned_random_as_float(25) + 50.0f;
            sprite_state.rotation_x =
                static_cast<float>(sprite_state.facing) * spawn_params[0];
            return;
        }
        case 0: {
            float *const heading = spawn_params;
            remaining_hits = 1;
            sprite_state.rotation_z = heading[0];
            float payload[3] = {0.0f, 0.0f, 1.0f};
            reinterpret_cast< ::AyaObject *>(this)->spawn_unparented_related_object(
                817,
                sprite_state.position_x,
                sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1,
                reinterpret_cast<const unsigned int *>(payload),
                3);
            return;
        }
        }
        return;
    }

    case 820: {
        work_float_0 = 0.5f;
        state_17c = 2;
        remaining_hits = 1;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 2 || sequence_index == 3) {
            float const scale = unsigned_mt_mod_as_float(50) * 0.01f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_x = unsigned_mt_mod_as_float(60) + 60.0f;
            sprite_state.rotation_y = unsigned_mt_mod_as_float(60) - 30.0f;
            sprite_state.rotation_z = unsigned_mt_mod_as_float(360);
        }
        if (sequence_index == 4 ||
            sequence_index == 5 ||
            sequence_index == 6) {
            float *const heading = spawn_params;
            sprite_state.rotation_z = heading[0];
        }
        return;
    }

    case 821: {
        {
            float *const heading = spawn_params;
            state_17c = 6;
            remaining_hits = 1;
            sprite_state.rotation_z = heading[0];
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
            velocity_x() = heading[1];
            velocity_y() = 0.0f;
        }
        if (sequence_index == 5)
            sprite_state.rotation_x = 80.0f;
        if (sequence_index == 6) {
            sprite_state.rotation_x = 80.0f;
            reinterpret_cast<unsigned char *>(this)[0x113] = 0x80;
        }
        return;
    }

    case 822: {
        {
            float *const heading = spawn_params;
            state_17c = 10;
            select_sequence(static_cast<int>(heading[2]));
        }
        int const sequence = sequence_index;
        switch (sequence) {
        case 2: {
            float const scale = unsigned_mt_mod_as_float(10) * 0.1f + 1.0f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = unsigned_random_as_float(360);
            work_float_0 = unsigned_random_as_float(20) + 10.0f;
            sprite_state.rotation_y = unsigned_random_as_float(25) + 50.0f;
            sprite_state.rotation_x =
                static_cast<float>(sprite_state.facing) * spawn_params[0];
            return;
        }
        case 0: {
            float *const heading = spawn_params;
            remaining_hits = 1;
            sprite_state.rotation_z = heading[0];
            float payload[3] = {0.0f, 0.0f, 1.0f};
            reinterpret_cast< ::AyaObject *>(this)->spawn_unparented_related_object(
                822,
                sprite_state.position_x,
                sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1,
                reinterpret_cast<const unsigned int *>(payload),
                3);
            return;
        }
        }
        return;
    }

    case 825:
        state_17c = 3;
        remaining_hits = 1;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 826: {
        state_17c = 7;
        remaining_hits = 1;
        if (*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_character) + 0x60b) == 3)
            remaining_hits = 2;
        if (*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_character) + 0x60b) >= 4)
            remaining_hits = 3;
        goto action826_861_shared;
    }

    case 850:
        remaining_hits = 1;
        sprite_state.scale_x = 1.0f;
        sprite_state.scale_y = 2.0f;
        velocity_x() = 10.0f;
        return;

    case 851:
        remaining_hits = 1;
        sprite_state.scale_x = 1.2f;
        sprite_state.scale_y = 1.2f;
        return;

    case 852: {
        remaining_hits = 1;
        float scale = unsigned_random_as_float(50) * 0.01f + 1.0f;
        sprite_state.scale_x = scale;
        sprite_state.scale_y = scale;
        sprite_state.rotation_z = unsigned_random_as_float(360);
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            scale = unsigned_random_as_float(100) * 0.01f + 1.0f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        }
        if (sequence_index > 1)
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        if (sequence_index == 2)
            work_float_0 = unsigned_random_as_float(20) - 10.0f;
        if (sequence_index == 3)
            work_float_0 = unsigned_random_as_float(14) - 7.0f;
        return;
    }

    case 853: {
        work_float_0 = 0.5f;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            state_344 = 1;
        if (sequence_index == 2 || sequence_index == 3) {
            state_344 = 1;
            float const scale = unsigned_mt_mod_as_float(50) * 0.01f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_x = unsigned_mt_mod_as_float(60) + 60.0f;
            sprite_state.rotation_y = unsigned_mt_mod_as_float(60) - 30.0f;
            sprite_state.rotation_z = unsigned_mt_mod_as_float(360);
        }
        if (sequence_index == 4 || sequence_index == 6)
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        if (sequence_index == 4 || sequence_index == 5 || sequence_index == 6 || sequence_index == 7) {
            sprite_state.scale_x = unsigned_random_as_float(35) * 0.01f + 0.85f;
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
        }
        return;
    }

    case 854:
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 855:
        remaining_hits = 10;
        velocity_x() = 30.0f;
        sprite_state.scale_x = 2.0f;
        sprite_state.scale_y = 2.0f;
        return;

    case 856: {
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3) {
            if (sequence_index == 1) {
                CharacterObjectEffectEmitter *const target = opponent;
                float const dx = (target->position_x - sprite_state.position_x) *
                    static_cast<float>(sprite_state.facing);
                spawn_params[0] = -atan2_degrees(
                    (target->position_y + 100.0f) - sprite_state.position_y, dx);
                if (spawn_params[0] > 10.0f)
                    spawn_params[0] = 10.0f;
                if (spawn_params[0] < -10.0f)
                    spawn_params[0] = -10.0f;
            } else {
                sprite_state.scale_x = 2.0f;
                sprite_state.scale_y = unsigned_random_as_float(8) * 0.1f + 0.25f;
            }
            sprite_state.rotation_z = spawn_params[0];
            remaining_hits = 1;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index == 4)
            remaining_hits = 1;
        if (sequence_index == 5) {
            sprite_state.scale_y = 30.0f;
            sprite_state.rotation_z = spawn_params[0];
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        }
        return;
    }

    case 861:
        remaining_hits = 10;
    action826_861_shared: {
        work_float_0 = 0.3f;
        sprite_state.scale_x = 0.25f;
        sprite_state.scale_y = 0.25f;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            float *const heading = spawn_params;
            sprite_state.rotation_x = heading[0];
            sprite_state.rotation_y = heading[1];
        }
        return;
    }

    case 862: {
        float *const heading = spawn_params;
        sprite_state.scale_x = 3.0f;
        sprite_state.scale_y = 2.0f;
        sprite_state.rotation_z = heading[0];
        select_sequence(static_cast<int>(heading[1]));
        return;
    }

    case 900: {
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            float payload[3] = {0.0f, 0.0f, 1.0f};
            reinterpret_cast< ::AyaObject *>(this)->spawn_parented_related_object(
                900,
                sprite_state.position_x,
                sprite_state.position_y + 100.0f,
                static_cast<unsigned char>(sprite_state.facing),
                1,
                reinterpret_cast<const unsigned int *>(payload),
                3);
            remaining_hits = 1;
        }
        if (sequence_index == 1) {
            sprite_state.scale_x = 3.0f;
            sprite_state.scale_y = 2.0f;
        }
        if (sequence_index == 3) {
            sprite_state.scale_x = 2.0f;
            sprite_state.scale_y = 2.0f;
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
        }
        if (sequence_index == 5) {
            velocity_x() = 30.0f;
            velocity_y() = -2.0f;
        }
        return;
    }

    case 901: {
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            sprite_state.rotation_z = spawn_params[0];
            work_float_0 = spawn_params[0];
            work_float_1 = 270.0f;
            remaining_hits = 1;
        }
        if (sequence_index == 1)
            sprite_state.rotation_z = spawn_params[0];
        if (sequence_index == 2)
            sprite_state.rotation_z = spawn_params[0];
        if (sequence_index == 3) {
            sprite_state.rotation_z = spawn_params[0];
            remaining_hits = 1;
        }
        return;
    }

    case 902:
        remaining_hits = 1;
        sprite_state.scale_x = 1.0f;
        sprite_state.scale_y = 2.0f;
        velocity_x() = spawn_params[1];
        return;

    case 903: {
        select_sequence(static_cast<int>(spawn_params[2]));
        short const sequence = sequence_index;
        if (sequence == 1 || sequence == 2 || sequence == 3) {
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
        }
        if (sequence == 4 || sequence == 5)
            reinterpret_cast<unsigned char *>(this)[0x113] = 0;
        if (sequence == 6) {
            sprite_state.rotation_z = spawn_params[0];
            shared_scalar = unsigned_random_as_float(50) * 0.01f;
            sprite_state.scale_x = shared_scalar + 1.0f;
            shared_scalar = unsigned_random_as_float(50) * 0.01f;
            sprite_state.scale_y = shared_scalar + 1.0f;
        }
        if (sequence_index == 7) {
            remaining_hits = 1;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            work_float_0 = -5.0f - unsigned_random_as_float(50) * 0.1f;
        }
        return;
    }

    case 980:
        continue_action_980_596370();
        return;

    case 990:
    case 998:
        sprite_state.rotation_z = 0.0f;
        sprite_state.rotation_y = 60.0f;
        return;

    case 997:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            velocity_x() = 30.0f;
            velocity_y() = 15.0f;
        }
        return;

    default:
        return;
    }
}

} // namespace th105
