// JP1.06a64A0A0: complete target-reviewed action initializer.
#include "TenshiActionInitialization.hpp"
#include <cmath>

namespace th105 {

void TenshiActionEntryView::initialize_action_entry()
{
    float payload404[3];
    switch (current_action) {
    case 4:
        velocity_x = 4.5f;
        return;

    case 5:
        velocity_x = -4.5f;
        return;

    case 214:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 12.0f;
        work_float_4 = 0;
        return;

    case 300:
    case 301:
    case 303:
    case 322:
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 302:
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case 304:
        landing_slide = 0;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 305:
        velocity_y = 0;
        landing_slide = 0;
        collision_result = 0;
        velocity_x = 13.5f;
        remaining_hits = 1;
        acceleration_y = 0;
        return;

    case 306:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 307:
        collision_result = 0;
        work_short_0 = 0;
        remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case 308:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        work_short_0 = 0;
        acceleration_y = 0.5f;
        collision_result = 0;
        remaining_hits = 4;
        return;

    case 320:
        landing_slide = 0;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        return;

    case 321:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 400:
        collision_result = 0;
        zero_motion();
        work_float_0 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_flag_0 = 1;
        return;

    case 401:
    case 402:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 404: {
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        payload404[0] = 0;
        payload404[1] = 0;
        payload404[2] = 2;
        spawn_owned_object(848, position_x, position_y, static_cast<unsigned char>(facing), -1, payload404, 3);
        return;
    }

    case 406: {
        float payload[3];
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, position_x, position_y, static_cast<unsigned char>(facing), -1, payload, 3);
        return;
    }

    case 408:
        velocity_x = 13.5f;
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 0;
        velocity_y = 0;
        remaining_hits = 4;
        return;

    case 409:
        landing_slide = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 410:
    case 411:
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 412:
        collision_result = 0;
        zero_motion();
        return;

    case 414: {
        float payload[3];
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, position_x, position_y, static_cast<unsigned char>(facing), -1, payload, 3);
        return;
    }

    case 415: {
        float payload[3];
        collision_result = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, position_x, position_y, static_cast<unsigned char>(facing), -1, payload, 3);
        return;
    }

    case 416:
        collision_result = 0;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 418:
        velocity_x = 11.0f;
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 500:
    case 501:
        skill_index = 0;
        zero_motion();
        landing_slide = 0;
        acceleration_y = 0.55f;
        work_short_0 = 0;
        remaining_hits = 1;
        collision_result = 1;
        return;

    case 505:
        skill_index = 4;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 1;
        return;

    case 520:
    case 521:
        skill_index = 1;
        zero_motion();
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 99;
        collision_result = 1;
        return;

    case 525:
    case 526:
    case 527:
        skill_index = 5;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 1;
        return;

    case 540:
        skill_index = 2;
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 542:
        skill_index = 2;
        remaining_hits = 1;
        collision_result = 1;
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
    case 547:
    case 548: {
        skill_index = 6;
        collision_result = 1;
        zero_motion();
        work_flag_0 = 1;
        if (current_action == 547 || current_action == 548) {
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            spawn_owned_object(848, position_x, position_y, static_cast<unsigned char>(facing), -1, payload, 3);
        }
        return;
    }

    case 560:
    case 561:
        skill_index = 3;
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        skill_index = 7;
        collision_result = 0;
        remaining_hits = 0;
        zero_motion();
        return;

    case 599:
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 600:
    case 603:
    case 606:
    case 607:
    case 657:
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        return;

    case 601:
    case 604:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        landing_slide = 0;
        return;

    case 602:
        zero_motion();
        collision_result = 0;
        remaining_hits = 1;
        landing_slide = 0;
        return;

    case 605:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        return;

    case 700:
        return;

    case 720: {
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        policy_y = 25.0f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        TenshiActionEntryView *peer = opponent;
        float distance = static_cast<float>((position_x-peer->position_x) / 45.0);
        distance = static_cast<float>(std::fabs(distance));
        policy_x = distance;
        policy_scale = 0.5555555820465088f;
        return;
    }

    case 730:
        face_opponent_and_flip_horizontal_velocity();
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_float_0 = 0;
        return;

    case 731:
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 740:
    case 741:
        collision_result = 1;
        zero_motion();
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        return;

    case 750: {
        float payload[3];
        work_float_4 = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        spawn_owned_object(940, static_cast<float>(position_x + facing * 30), static_cast<float>(position_y + 120.0), static_cast<unsigned char>(facing), 1, payload, 3);
        return;
    }

    case 780:
        zero_motion();
        return;

    case 788:
        work_short_0 = 0;
        return;

    case 795:
    case 797:
    case 798:
        work_short_0 = 0;
        velocity_x = 0;
        velocity_y = -15.0f;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
