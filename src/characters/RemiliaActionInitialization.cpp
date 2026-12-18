// JP1.06a554D50: complete action initializer, independently reviewed.
#include "RemiliaActionInitialization.hpp"

namespace th105 {

void RemiliaActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 6.5f;
        return;

    case 5:
        velocity_x = -6.5f;
        return;

    case 214:
        field_736 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 75.0f;
        field_73c = 25.0f;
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
        landing_slide = 0;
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
        velocity_x = 17.5f;
        remaining_hits = 1;
        acceleration_y = 0;
        return;

    case 306:
    case 325:
        field_730 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 307:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        field_750 = 1;
        return;

    case 308:
    case 309:
        remaining_hits = 1;
        collision_result = 0;
        field_750 = 1;
        return;

    case 310:
        velocity_x = 0;
        field_730 = 0;
        remaining_hits = 99;
        collision_result = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case 320:
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 321:
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 2;
        return;

    case 400:
    case 401:
    case 402:
    case 410:
    case 411:
        collision_result = 0;
        zero_motion();
        field_750 = 1;
        return;

    case 404:
    case 406:
        collision_result = 0;
        acceleration_y = 0;
        field_750 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 17.5f;
        landing_slide = 0;
        field_730 = 0;
        collision_result = 0;
        velocity_y = 0;
        remaining_hits = 1;
        return;

    case 409:
        landing_slide = 0;
        acceleration_y = 0.35f;
        field_730 = 0;
        collision_result = 0;
        remaining_hits = 1;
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
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        field_750 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
        collision_result = 0;
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        acceleration_y = 0;
        field_750 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 416:
        field_750 = 1;
        collision_result = 0;
        return;

    case 418:
        velocity_x = 17.5f;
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
        remaining_hits = 1;
        collision_result = 0;
        landing_slide = 0;
        return;

    case 505:
    case 506: {
        skill_index = 4;
        zero_motion();
        short sequence = static_cast<unsigned short>(field_730);
        remaining_hits = 1;
        collision_result = 0;
        landing_slide = 0;
        select_sequence(sequence);
        return;
    }

    case 520:
    case 521:
        skill_index = 1;
        field_750 = 1;
        zero_motion();
        collision_result = 1;
        landing_slide = 0;
        return;

    case 525:
    case 526:
        skill_index = 5;
        field_750 = 1;
        zero_motion();
        collision_result = 1;
        landing_slide = 0;
        return;

    case 530:
    case 531:
        skill_index = 9;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        collision_result = 1;
        field_750 = 1;
        return;

    case 540:
    case 541:
        field_730 = 0;
        remaining_hits = 4;
        skill_index = 2;
        collision_result = 0;
        zero_motion();
        field_750 = 1;
        return;

    case 542:
    case 547:
        skill_index = 2;
        remaining_hits = 1;
        collision_result = 0;
        field_750 = 0;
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

    case 560:
    case 561:
        skill_index = 3;
        remaining_hits = 1;
        collision_result = 0;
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
        zero_motion();
        remaining_hits = 1;
        field_750 = 1;
        return;

    case 567:
        skill_index = 7;
        collision_result = 0;
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        acceleration_y = 0;
        field_750 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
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
        field_73c = 240.0f;
        collision_result = 1;
        zero_motion();
        return;

    case 601:
    case 604:
        collision_result = 1;
        zero_motion();
        return;

    case 602:
    case 605:
        field_730 = 0;
        field_732 = 0;
        collision_result = 0;
        remaining_hits = 20;
        zero_motion();
        return;

    case 603:
        collision_result = 1;
        field_73c = 320.0f;
        zero_motion();
        return;

    case 606:
        field_730 = 0;
        field_732 = 0;
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        return;

    case 607:
    case 710:
    case 711:
        collision_result = 1;
        zero_motion();
        field_73c = 0;
        field_744 = 0;
        return;

    case 608:
    case 610:
    case 611:
        field_730 = 0;
        field_732 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 612:
    case 615:
        collision_result = 1;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
        field_736 = 0;
        field_738 = 0;
        field_750 = 1;
        return;

    case 613:
        collision_result = 0;
        field_750 = 1;
        return;

    case 707:
        zero_motion();
        return;

    case 708:
        velocity_x = 0;
        field_730 = 0;
        return;

    case 709:
        field_730 = 0;
        return;

    case 720:
    case 721:
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        field_730 = 0;
        return;

    case 730:
    case 731:
    case 740:
        collision_result = 0;
        remaining_hits = 0;
        zero_motion();
        field_730 = 0;
        field_732 = 0;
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
        velocity_x = 12.0f;
        field_730 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
