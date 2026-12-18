#include "SakuyaActionInitialization.hpp"

namespace th105 {

void SakuyaActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 6.0f;
        return;

    case 5:
        velocity_x = -6.0f;
        return;

    case 214:
        field_736 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 75.0f;
        field_73c = 10.5f;
        field_74c = 0;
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
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        remaining_hits = 1;
        field_750 = 1;
        return;

    case 304:
        landing_slide = 0;
        remaining_hits = 2;
        collision_result = 0;
        zero_motion();
        field_750 = 1;
        return;

    case 305:
        velocity_y = 0;
        if (velocity_x < 12.5) {
            velocity_x = 12.5f;
        }
        acceleration_y = 0;
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 306:
        field_730 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 307:
    case 309:
        remaining_hits = 1;
        collision_result = 0;
        field_750 = 1;
        return;

    case 308:
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        remaining_hits = 1;
        collision_result = 0;
        field_750 = 1;
        return;

    case 310:
        velocity_x = 0;
        field_730 = 0;
        velocity_y = 0;
        collision_result = 0;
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
        field_750 = 1;
        field_730 = 0;
        field_732 = 0;
        field_734 = 0;
        return;

    case 404:
    case 405:
    case 406:
        field_734 = 0;
        field_732 = 0;
        acceleration_y = 0;
        field_730 = 0;
        collision_result = 0;
        field_750 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 12.5f;
        landing_slide = 0;
        field_730 = 0;
        collision_result = 0;
        velocity_y = 0;
        remaining_hits = 3;
        return;

    case 409:
        landing_slide = 0;
        acceleration_y = 0.35f;
        field_730 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 410:
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_73c = 0;
        field_732 = 0;
        field_734 = 0;
        field_750 = 1;
        return;

    case 411:
        collision_result = 0;
        zero_motion();
        field_750 = 1;
        field_736 = 0;
        field_732 = 0;
        field_730 = 0;
        return;

    case 412:
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        return;

    case 414:
        field_73c = 0;
        collision_result = 0;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        field_730 = 0;
        field_732 = 0;
        field_734 = 0;
        field_750 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
    case 416:
        acceleration_y = 0;
        collision_result = 0;
        field_750 = 1;
        velocity_x *= 0.2f;
        field_730 = 0;
        field_732 = 0;
        field_734 = 0;
        velocity_y *= 0.2f;
        return;

    case 418:
        if (velocity_x < 12.5) {
            velocity_x = 12.5f;
        }
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 500:
        skill_index = 0;
        zero_motion();
        remaining_hits = 4;
        collision_result = 0;
        landing_slide = 0;
        field_730 = 0;
        return;

    case 501:
        skill_index = 0;
        zero_motion();
        remaining_hits = 5;
        collision_result = 0;
        landing_slide = 0;
        field_730 = 0;
        return;

    case 502:
        skill_index = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        remaining_hits = 4;
        collision_result = 0;
        landing_slide = 0;
        field_730 = 0;
        return;

    case 503:
        skill_index = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        remaining_hits = 5;
        collision_result = 0;
        landing_slide = 0;
        field_730 = 0;
        return;

    case 504:
        skill_index = 0;
        zero_motion();
        velocity_x = 10.0f;
        landing_slide = 0;
        velocity_y = 10.0f;
        field_730 = 0;
        remaining_hits = 1;
        acceleration_y = 0.55f;
        collision_result = 1;
        return;

    case 505:
    case 506:
        skill_index = 4;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        collision_result = 1;
        return;

    case 520:
    case 521:
        skill_index = 1;
        zero_motion();
        field_73c = 0;
        landing_slide = 0;
        field_730 = 0;
        field_732 = 0;
        collision_result = 1;
        field_750 = 1;
        return;

    case 525:
    case 526:
        skill_index = 5;
        zero_motion();
        field_73c = 0;
        landing_slide = 0;
        field_730 = 0;
        field_732 = 0;
        collision_result = 1;
        field_750 = 1;
        return;

    case 540:
    case 541:
        skill_index = 2;
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        field_750 = 0;
        return;

    case 542:
    case 543:
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        field_750 = 0;
        skill_index = 2;
        velocity_y *= 0.2f;
        return;

    case 545:
    case 546:
        skill_index = 6;
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        field_750 = 0;
        return;

    case 547:
    case 548:
        acceleration_y = 0;
        skill_index = 6;
        collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        field_750 = 0;
        return;

    case 560:
    case 561:
        skill_index = 3;
        collision_result = 0;
        zero_motion();
        field_750 = 1;
        field_736 = 0;
        field_732 = 0;
        field_730 = 0;
        return;

    case 562:
        skill_index = 3;
        field_736 = 0;
        field_732 = 0;
        acceleration_y = 0;
        field_730 = 0;
        collision_result = 0;
        field_750 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 565:
    case 566:
        skill_index = 7;
        collision_result = 0;
        zero_motion();
        field_750 = 1;
        field_736 = 0;
        field_732 = 0;
        field_730 = 0;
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
        collision_result = 1;
        zero_motion();
        return;

    case 601:
    case 602:
    case 605:
    case 607:
        field_730 = 0;
        field_732 = 0;
        collision_result = 0;
        zero_motion();
        return;

    case 603:
    case 604:
    case 608:
    case 609:
    case 610:
    case 611:
    case 720:
        field_730 = 0;
        field_732 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 606:
    case 656:
    case 710:
    case 711:
        zero_motion();
        landing_slide = 0;
        return;

    case 612:
    case 615:
        collision_result = 1;
        zero_motion();
        field_750 = 1;
        field_738 = 0;
        field_736 = 0;
        field_732 = 0;
        field_730 = 0;
        return;

    case 613:
        collision_result = 0;
        field_750 = 1;
        return;

    case 707:
        zero_motion();
        return;

    case 708:
        field_730 = 0;
        velocity_x = 0;
        return;

    case 721:
        field_740 = 0;
        field_730 = 0;
        zero_motion();
        landing_slide = 0;
        return;

    case 722:
    case 730:
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        return;

    case 740:
        collision_result = 0;
        zero_motion();
        field_730 = 0;
        field_73c = 0;
        field_732 = 0;
        field_736 = 0;
        return;

    case 797:
        zero_motion();
        velocity_x = 12.0f;
        field_730 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case 798:
        zero_motion();
        field_730 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
