#include "engine/AngleAtan2.hpp"

#include <math.h>
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

unsigned char AliceObject::update_owner_tracking_and_proximity()
{
    float const heading = -atan2_degrees(owner_character->position_y + 100.0 - position_y,
                                         owner_character->position_x - position_x);
    heading_2 = heading;

    float speed = speed_0 + 2.0;
    speed_0 = speed;
    if (speed > 20.0f)
        speed_0 = 20.0f;

    set_velocity_polar(heading, speed_0);

    if (position_x - owner_character->position_x > 0.0f)
        facing = -1;
    if (position_x - owner_character->position_x < 0.0f)
        facing = 1;

    float delta_x = owner_character->position_x - position_x;
    float distance_x = fabs(static_cast<double>(delta_x));
    if (distance_x < 20.0f) {
        float delta_y = owner_character->position_y + 100.0 - position_y;
        float distance_y = fabs(static_cast<double>(delta_y));
        if (distance_y < 20.0f) {
            --active;
            return 1;
        }
    }
    return 0;
}

unsigned char AliceObject::update_from_owner_and_target(short expected_state)
{
    position_x = owner_character->position_x;
    position_y = owner_character->position_y + 100.0;

    if (parent_object) {
        if (facing == 1) {
            rotation_z = -atan2_degrees(parent_object->position_y - position_y,
                                        parent_object->position_x - position_x);
        } else {
            rotation_z = atan2_degrees(parent_object->position_y - position_y,
                                       parent_object->position_x - position_x) +
                         180.0;
        }

        dx_squared_0 =
            (parent_object->position_x - position_x) * (parent_object->position_x - position_x);
        dy_squared_1 =
            (parent_object->position_y - position_y) * (parent_object->position_y - position_y);
        scale_2 = sqrt(dy_squared_1 + dx_squared_0);
        scale_x = scale_2 * 0.00390625;

        if (parent_object->sequence_index != expected_state) {
            return 0;
        }
    }

    --active;
    return 1;
}
