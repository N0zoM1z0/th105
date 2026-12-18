// JP1.06a62FFF0: complete action initializer, independently reviewed.
#include "IkuActionInitialization.hpp"

namespace th105 {

void IkuActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 6.0f;
        return;

    case 5:
        velocity_x = -5.0f;
        return;

    case 214:
        reinterpret_cast<IkuEntryScratchView *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
        velocity_x = 0;
        work_short_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 10.0f;
        work_float_4 = 0;
        return;

    case 300:
    case 301:
    case 303:
    case 321:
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
        landing_slide = 0;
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
        velocity_x = 8.5f;
        acceleration_y = 0;
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 306:
        collision_result = 0;
        work_short_0 = 0;
        remaining_hits = 1;
        return;

    case 307:
    case 308:
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        remaining_hits = 4;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        velocity_x = 0;
        collision_result = 0;
        velocity_y = 0;
        work_short_0 = 0;
        remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case 320:
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 400:
    case 401:
    case 402:
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 404:
    case 406:
        collision_result = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 12.5f;
        velocity_y = 0;
        remaining_hits = 1;
        landing_slide = 0;
        collision_result = 0;
        work_short_0 = 0;
        return;

    case 409:
        acceleration_y = 0.35f;
        remaining_hits = 1;
        landing_slide = 0;
        collision_result = 0;
        work_short_0 = 0;
        return;

    case 410:
        collision_result = 0;
        zero_motion();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 411:
        collision_result = 0;
        zero_motion();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 412:
        collision_result = 0;
        zero_motion();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case 414:
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
        work_short_3 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        return;

    case 416:
    case 417:
        acceleration_y = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        velocity_x *= 0.15f;
        collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.15f;
        return;

    case 418:
        velocity_x = 10.5f;
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 500:
        skill_index = 0;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 4;
        return;

    case 501:
        skill_index = 0;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 6;
        return;

    case 505:
    case 506:
        skill_index = 4;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        work_short_0 = 0;
        collision_result = 1;
        work_flag_0 = 1;
        return;

    case 520:
    case 521:
        skill_index = 1;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 1;
        return;

    case 525:
    case 526:
        skill_index = 5;
        zero_motion();
        remaining_hits = 0;
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        return;

    case 540:
    case 541:
        skill_index = 2;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
        skill_index = 6;
        collision_result = 0;
        zero_motion();
        return;

    case 547:
        collision_result = 0;
        work_flag_0 = 0;
        skill_index = 2;
        remaining_hits = 1;
        return;

    case 560:
    case 561:
    case 562:
    case 563:
        skill_index = 3;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        skill_index = 7;
        collision_result = 0;
        zero_motion();
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 567:
    case 568:
        skill_index = 7;
        work_short_2 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        skill_index = 11;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 599:
        collision_result = 1;
        zero_motion();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case 600:
    case 602:
    case 606:
    case 650:
    case 710:
    case 720:
        collision_result = 0;
        zero_motion();
        return;

    case 601:
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 99;
        return;

    case 603:
        collision_result = 1;
        zero_motion();
        return;

    case 605:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 6;
        zero_motion();
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 607:
        zero_motion();
        landing_slide = 0;
        work_short_0 = 0;
        return;

    case 608:
    case 609:
    case 610:
    case 611:
    case 660:
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 612:
    case 615:
        collision_result = 1;
        zero_motion();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 613:
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 730:
        collision_result = 0;
        zero_motion();
        work_short_2 = 0;
        return;

    case 740:
        zero_motion();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case 780:
        zero_motion();
        return;

    case 781:
        work_float_0 = 13.0f;
        work_short_1 = 0;
        work_float_1 = 200.0f;
        work_short_0 = 0;
        return;

    case 797:
    case 798:
        velocity_x = 10.0f;
        velocity_y = -5.0f;
        acceleration_y = -0.12f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
