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
        field_736 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        field_73c = 12.0f;
        field_74c = 0;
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
        field_750 = 1;
        return;

    case 304:
        landing_slide = 0;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        field_750 = 1;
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
        field_730 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 307:
        collision_result = 0;
        field_730 = 0;
        remaining_hits = 1;
        field_750 = 1;
        return;

    case 308:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        field_750 = 1;
        return;

    case 309:
        remaining_hits = 1;
        collision_result = 0;
        field_750 = 1;
        return;

    case 310:
        field_730 = 0;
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
        field_73c = 0;
        field_730 = 0;
        field_732 = 0;
        field_744 = 0;
        field_750 = 1;
        return;

    case 401:
    case 402:
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_750 = 1;
        return;

    case 404: {
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_750 = 1;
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
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_750 = 1;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, position_x, position_y, static_cast<unsigned char>(facing), -1, payload, 3);
        return;
    }

    case 408:
        velocity_x = 13.5f;
        landing_slide = 0;
        field_730 = 0;
        collision_result = 0;
        velocity_y = 0;
        remaining_hits = 4;
        return;

    case 409:
        landing_slide = 0;
        acceleration_y = 0.35f;
        field_730 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 410:
    case 411:
        collision_result = 0;
        zero_motion();
        field_750 = 1;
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
        field_750 = 1;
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
        field_750 = 1;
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
        field_730 = 0;
        remaining_hits = 1;
        collision_result = 1;
        return;

    case 505:
        skill_index = 4;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        field_730 = 0;
        collision_result = 1;
        return;

    case 520:
    case 521:
        skill_index = 1;
        zero_motion();
        landing_slide = 0;
        field_730 = 0;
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
        field_730 = 0;
        collision_result = 1;
        return;

    case 540:
        skill_index = 2;
        collision_result = 1;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        field_750 = 0;
        return;

    case 542:
        skill_index = 2;
        remaining_hits = 1;
        collision_result = 1;
        field_750 = 0;
        return;

    case 545:
    case 546:
    case 547:
    case 548: {
        skill_index = 6;
        collision_result = 1;
        zero_motion();
        field_750 = 1;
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
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_750 = 1;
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
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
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
        field_730 = 0;
        return;

    case 700:
        return;

    case 720: {
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        field_784 = 25.0f;
        field_730 = 0;
        field_732 = 0;
        field_734 = 0;
        field_736 = 0;
        TenshiActionEntryView *peer = opponent;
        float distance = static_cast<float>((position_x-peer->position_x) / 45.0);
        distance = static_cast<float>(std::fabs(distance));
        field_780 = distance;
        field_788 = 0.5555555820465088f;
        return;
    }

    case 730:
        face_opponent_and_flip_horizontal_velocity();
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_73c = 0;
        return;

    case 731:
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        return;

    case 740:
    case 741:
        collision_result = 1;
        zero_motion();
        field_73c = 0;
        field_730 = 0;
        field_740 = 0;
        return;

    case 750: {
        float payload[3];
        field_74c = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        field_730 = 0;
        field_732 = 0;
        field_734 = 0;
        field_736 = 0;
        field_738 = 0;
        spawn_owned_object(940, static_cast<float>(position_x + facing * 30), static_cast<float>(position_y + 120.0), static_cast<unsigned char>(facing), 1, payload, 3);
        return;
    }

    case 780:
        zero_motion();
        return;

    case 788:
        field_730 = 0;
        return;

    case 795:
    case 797:
    case 798:
        field_730 = 0;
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
