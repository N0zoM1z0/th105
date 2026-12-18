#include "AliceObjectEffects.hpp"
#include "engine/AngleAtan2.hpp"
#include "CharacterObjectEffects.hpp"
#include "CharacterObjectRuntime.hpp"

#include <math.h>

namespace th105 {

struct AliceObjectOwnerTrackingView {
    CharacterObjectEffectEmitter object_000;
    float work_float_2;

    unsigned char update_owner_tracking_and_proximity();
};

typedef char CheckAliceObjectOwnerTrackingAngleOffset[
    offsetof(AliceObjectOwnerTrackingView, work_float_2) == 0x378 ? 1 : -1];

unsigned char AliceObjectOwnerTrackingView::update_owner_tracking_and_proximity()
{
    float const heading = static_cast<float>(-atan2_degrees(
        static_cast<float>(
            static_cast<double>(object_000.owner_character->position_y)
            + 100.0 - object_000.position_y),
        static_cast<float>(object_000.owner_character->position_x - object_000.position_x)));
    work_float_2 = heading;

    float speed = static_cast<float>(object_000.work_float_0 + 2.0);
    object_000.work_float_0 = speed;
    if (speed > 20.0f)
        object_000.work_float_0 = 20.0f;

    reinterpret_cast<CharacterObjectRuntime *>(
        reinterpret_cast<unsigned char *>(this) + 4)
        ->set_oriented_components_f0_f4(heading, object_000.work_float_0);

    if (object_000.position_x - object_000.owner_character->position_x > 0.0f)
        object_000.facing = -1;
    if (object_000.position_x - object_000.owner_character->position_x < 0.0f)
        object_000.facing = 1;

    float delta_x = static_cast<float>(
        object_000.owner_character->position_x - object_000.position_x);
    float distance_x = static_cast<float>(fabs(static_cast<double>(delta_x)));
    if (distance_x < 20.0f) {
        float delta_y = static_cast<float>(
            static_cast<double>(object_000.owner_character->position_y)
            + 100.0 - object_000.position_y);
        float distance_y = static_cast<float>(fabs(static_cast<double>(delta_y)));
        if (distance_y < 20.0f) {
            --object_000.lifetime_330;
            return 1;
        }
    }
    return 0;
}

unsigned char AliceObjectFlightState::update_from_owner_and_target(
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
        distance_scale_11c = work_float_2 * 0.00390625;

        if (parent_object->state_13e != expected_state) {
            return 0;
        }
    }

    --lifetime_330;
    return 1;
}

} // namespace th105
