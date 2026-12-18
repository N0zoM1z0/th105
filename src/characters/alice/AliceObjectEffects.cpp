#include "AliceObjectEffects.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/CharacterObjectEffects.hpp"
#include "characters/CharacterObjectRuntime.hpp"

#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

unsigned char AliceObject::update_owner_tracking_and_proximity()
{
    float const heading = static_cast<float>(-atan2_degrees(
        static_cast<float>(
            static_cast<double>(owner_character->position_y)
            + 100.0 - position_y),
        static_cast<float>(owner_character->position_x - position_x)));
    work_float_2 = heading;

    float speed = static_cast<float>(work_float_0 + 2.0);
    work_float_0 = speed;
    if (speed > 20.0f)
        work_float_0 = 20.0f;

    reinterpret_cast<AnimationObjectBase *>(
        reinterpret_cast<unsigned char *>(this) + 4)
        ->set_velocity_polar(heading, work_float_0);

    if (position_x - owner_character->position_x > 0.0f)
        facing = -1;
    if (position_x - owner_character->position_x < 0.0f)
        facing = 1;

    float delta_x = static_cast<float>(
        owner_character->position_x - position_x);
    float distance_x = static_cast<float>(fabs(static_cast<double>(delta_x)));
    if (distance_x < 20.0f) {
        float delta_y = static_cast<float>(
            static_cast<double>(owner_character->position_y)
            + 100.0 - position_y);
        float distance_y = static_cast<float>(fabs(static_cast<double>(delta_y)));
        if (distance_y < 20.0f) {
            --active;
            return 1;
        }
    }
    return 0;
}

unsigned char AliceObject::update_from_owner_and_target(
    short expected_state)
{
    position_x = owner_character->position_x;
    position_y = owner_character->position_y + 100.0;

    if (parent_object) {
        if (facing == 1) {
            rotation_z = static_cast<float>(-atan2_degrees(
                parent_object->position_y - position_y,
                parent_object->position_x - position_x));
        } else {
            rotation_z = static_cast<float>(atan2_degrees(
                parent_object->position_y - position_y,
                parent_object->position_x - position_x) + 180.0);
        }

        work_float_0 =
            (parent_object->position_x - position_x) * (parent_object->position_x - position_x);
        work_float_1 =
            (parent_object->position_y - position_y) * (parent_object->position_y - position_y);
        work_float_2 = static_cast<float>(
            sqrt(work_float_1 + work_float_0));
        scale_x = work_float_2 * 0.00390625;

        if (parent_object->sequence_index != expected_state) {
            return 0;
        }
    }

    --active;
    return 1;
}
