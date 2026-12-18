// JP1.06a5F6700: complete action initializer, independently reviewed.
#include "KomachiActionInitialization.hpp"

namespace th105 {

void KomachiActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 6.0f;
        return;

    case 5:
        velocity_x = -5.0f;
        return;

    case 214:
        reinterpret_cast<KomachiEntryScratchView *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
        velocity_x = 0;
        work_short_3 = 0;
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
        landing_slide = 0;
        collision_result = 0;
        velocity_x = 17.5f;
        remaining_hits = 1;
        acceleration_y = 0;
        return;

    case 306:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 307:
    case 308:
    case 309:
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        acceleration_y = 0.5f;
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 320:
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 400:
    case 401:
    case 402:
        collision_result = 1;
        zero_motion();
        work_float_0 = 0;
        work_float_1 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case 404:
    case 405:
    case 406:
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_short_2 = 0;
        acceleration_y = 0;
        collision_result = 1;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 17.5f;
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

    case 410:
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 411:
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 412:
        collision_result = 1;
        zero_motion();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 414:
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_x *= 0.2f;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        collision_result = 1;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
    case 416:
        acceleration_y = 0;
        work_short_0 = 0;
        collision_result = 1;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        work_short_1 = 0;
        work_short_3 = 0;
        velocity_y *= 0.2f;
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
        remaining_hits = 0;
        landing_slide = 0;
        collision_result = 1;
        return;

    case 505:
    case 506:
        skill_index = 4;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        collision_result = 1;
        work_flag_0 = 1;
        return;

    case 507:
    case 508:
        velocity_x *= 0.1f;
        remaining_hits = 0;
        landing_slide = 0;
        skill_index = 4;
        collision_result = 1;
        work_flag_0 = 1;
        velocity_y *= 0.1f;
        acceleration_y = 0;
        return;

    case 510:
    case 511:
        skill_index = 8;
        zero_motion();
        remaining_hits = 0;
        landing_slide = 0;
        collision_result = 1;
        return;

    case 520:
    case 521:
        skill_index = 1;
        zero_motion();
        collision_result = 1;
        landing_slide = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 525:
        skill_index = 5;
        zero_motion();
        remaining_hits = 8;
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        return;

    case 526:
        skill_index = 5;
        zero_motion();
        remaining_hits = 12;
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        return;

    case 540:
    case 541:
    case 542:
    case 543:
        skill_index = 2;
        work_short_4 = 0;
        collision_result = 1;
        zero_motion();
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
        skill_index = 6;
        collision_result = 1;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 550:
        work_float_0 = 0;
        remaining_hits = 1;
        skill_index = 10;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 551:
        remaining_hits = 1;
        work_float_0 = 1;
        skill_index = 10;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 560:
    case 561:
        skill_index = 3;
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        skill_index = 7;
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 599:
        collision_result = 1;
        zero_motion();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 600:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        return;

    case 601:
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        return;

    case 602:
    case 605:
    case 606:
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 603:
        work_short_0 = 0;
        remaining_hits = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 604:
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 611:
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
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

    case 710:
    case 720:
    case 730:
        zero_motion();
        work_short_0 = 0;
        return;

    case 711:
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 732:
        zero_motion();
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 797:
        zero_motion();
        dispatch_indexed_event_member(31);
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case 798:
        zero_motion();
        dispatch_indexed_event_member(31);
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
