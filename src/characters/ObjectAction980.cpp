#include "characters/RosterFighters.hpp"
#include "characters/RosterObjectPools.hpp"

namespace th105 {
int __cdecl selector_random_roll(int limit);
}

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(th105::selector_random_roll(limit)));
}

template <typename FighterType, typename ObjectType>
void CharacterObjectEx<FighterType, ObjectType>::start_common_particle()
{
    if (spawn_params[SpawnParamVariant] > 0.0f)
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));

    if (sequence_index == 0) {
        work_float_0 = unsigned_random_as_float(360);
        float const scaled_random = unsigned_random_as_float(10) * 0.01f;
        work_float_1 = scaled_random + 2.0f;

        th105::Character *const owner = owner_character;
        work_short_0 = static_cast<short>(
            static_cast<int>(position_x - owner->position_x));
        work_short_1 = static_cast<short>(
            static_cast<int>(position_y - owner->position_y));
    }

    if (sequence_index == 1) {
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        velocity_y = 1.0f;
        float const scale =
            unsigned_random_as_float(5) * 0.01f + 0.2f;
        color_alpha = 0;
        scale_x = scale;
        scale_y = scale;
        work_float_0 = 0.0f;
    }
}

#define TH105_OBJECT_ACTION_980(Fighter) \
    template void CharacterObjectEx<Fighter, Fighter##Object>::start_common_particle();

TH105_OBJECT_ACTION_980(Reimu)
TH105_OBJECT_ACTION_980(Marisa)
TH105_OBJECT_ACTION_980(Sakuya)
TH105_OBJECT_ACTION_980(Alice)
TH105_OBJECT_ACTION_980(Patchouli)
TH105_OBJECT_ACTION_980(Youmu)
TH105_OBJECT_ACTION_980(Remilia)
TH105_OBJECT_ACTION_980(Yuyuko)
TH105_OBJECT_ACTION_980(Yukari)
TH105_OBJECT_ACTION_980(Suika)
TH105_OBJECT_ACTION_980(Udonge)
TH105_OBJECT_ACTION_980(Komachi)
TH105_OBJECT_ACTION_980(Aya)
TH105_OBJECT_ACTION_980(Iku)
TH105_OBJECT_ACTION_980(Tenshi)

#undef TH105_OBJECT_ACTION_980
