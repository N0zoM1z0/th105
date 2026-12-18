// JP1.06a56C840: complete target-reviewed action initializer.
#include "YuyukoActionInitialization.hpp"

namespace th105 {

void YuyukoActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 4.0f;
        return;

    case 5:
        velocity_x = -4.0f;
        return;

    case 214:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 9.0f;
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
        velocity_x = 12.0f;
        remaining_hits = 1;
        acceleration_y = 0;
        return;

    case 306:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 307:
    case 309:
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 308:
        remaining_hits = 4;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        velocity_x = 0;
        work_short_0 = 0;
        velocity_y = 0;
        collision_result = 0;
        remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case 320:
        landing_slide = 0;
        zero_motion();
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 321:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 400:
    case 401:
    case 411:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 402:
    case 410:
    case 412:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case 404:
    case 406:
        work_short_3 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 14.5f;
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 0;
        velocity_y = 0;
        remaining_hits = 1;
        return;

    case 409:
        landing_slide = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 414:
    case 416:
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
        work_short_2 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 418:
        velocity_x = 15.0f;
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 500:
    case 501:
        skill_index = 0;
        zero_motion();
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 1;
        return;

    case 502:
    case 503:
        skill_index = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 1;
        return;

    case 505:
    case 506:
        skill_index = 4;
        zero_motion();
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 1;
        return;

    case 507:
    case 508:
        skill_index = 4;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 1;
        return;

    case 510:
    case 511:
        skill_index = 8;
        zero_motion();
        collision_result = 1;
        landing_slide = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        return;

    case 512:
    case 513:
        velocity_x *= 0.2f;
        landing_slide = 0;
        work_short_0 = 0;
        skill_index = 8;
        collision_result = 1;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        work_float_1 = 0;
        return;

    case 520:
    case 521:
        skill_index = 1;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        return;

    case 522:
    case 523:
        velocity_x *= 0.2f;
        collision_result = 0;
        landing_slide = 0;
        skill_index = 1;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        return;

    case 525:
    case 526:
        skill_index = 5;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        return;

    case 540:
    case 541:
        skill_index = 2;
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
        skill_index = 6;
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 547:
        skill_index = 2;
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 0;
        return;

    case 560:
    case 561:
        skill_index = 3;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 562:
        skill_index = 3;
        work_short_3 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 565:
    case 566:
    case 567:
        skill_index = 7;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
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
    case 602:
    case 605:
    case 606:
        collision_result = 1;
        zero_motion();
        return;

    case 601:
    case 604:
    case 608:
    case 610:
    case 611:
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 651:
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        work_short_1 = 0;
        collision_result = 1;
        velocity_x *= 0.2f;
        return;

    case 603:
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 607:
    case 657:
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 612:
    case 615:
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 613:
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 700:
        return;

    case 701:
    case 702:
    case 703:
        if (landing_slide == 0) {
            zero_motion();
        }
        return;

    case 704:
    case 707:
        zero_motion();
        return;

    case 705:
        velocity_x = 6.0f;
        return;

    case 706:
        velocity_x = -6.0f;
        return;

    case 708:
        velocity_x = 0;
        work_short_0 = 0;
        return;

    case 709:
        work_short_0 = 0;
        return;

    case 710:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 720:
    case 730:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_float_0 = 0;
        return;

    case 725:
        velocity_x = 4.0f;
        work_short_0 = 0;
        return;

    case 726:
        work_short_0 = 0;
        velocity_x = -4.0f;
        return;

    case 731:
        collision_result = 0;
        zero_motion();
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = position_y;
        work_float_2 = 0;
        return;

    case 797:
        work_short_0 = 0;
        dispatch_character_wave_handle(50);
        return;

    case 798:
        work_short_0 = 0;
        dispatch_character_wave_handle(50);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
