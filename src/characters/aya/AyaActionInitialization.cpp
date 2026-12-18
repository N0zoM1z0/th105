// JP1.06a617000: complete action initializer, independently reviewed.
#include "AyaActionInitialization.hpp"

namespace th105 {

void AyaActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 5.5f;
        return;

    case 5:
        velocity_x = -5.5f;
        return;

    case 214:
        reinterpret_cast<AyaEntryScratchView *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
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
    case 320:
    case 321:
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
        velocity_x = 0;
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
        velocity_x = 17.5f;
        acceleration_y = 0;
        remaining_hits = 1;
        landing_slide = 0;
        collision_result = 0;
        return;

    case 306:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 307:
        velocity_x = 0;
        work_short_0 = 0;
        velocity_y = 0;
        collision_result = 0;
        acceleration_y = 0;
        remaining_hits = 1;
        work_float_0 = 25.0f;
        return;

    case 308:
        remaining_hits = 1;
        velocity_x = 0;
        collision_result = 0;
        velocity_y = 0;
        return;

    case 309:
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 310:
        velocity_x = 0;
        work_short_0 = 0;
        velocity_y = 0;
        collision_result = 0;
        remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case 322:
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        landing_slide = 0;
        velocity_x = 0;
        remaining_hits = 1;
        return;

    case 400:
    case 401:
    case 410:
    case 412:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 402:
        collision_result = 0;
        zero_motion();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 404:
    case 406:
        collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        acceleration_y = 0.5f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 408: {
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
            velocity_x = 17.5f;
            landing_slide = 0;
            work_short_0 = 0;
            remaining_hits = 1;
            velocity_y = 0;
            collision_result = 0;
        }
        float speed = static_cast<float>(velocity_x - 0.5);
        velocity_x = speed;
        if (speed < 0) {
            velocity_x = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(0);
        }
        if (frame_timer == 0 && frame_index == 6) {
            dispatch_character_wave_handle(27);
        }
        return;
    }

    case 409:
        landing_slide = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 411:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 0;
        return;

    case 414:
    case 416:
        acceleration_y = 0.5f;
        collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 415:
        acceleration_y = 0.5f;
        collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 0;
        return;

    case 418:
        velocity_y = 0;
        acceleration_y = 0;
        work_float_0 = 25.0f;
        remaining_hits = 1;
        landing_slide = 0;
        collision_result = 0;
        return;

    case 500:
        skill_index = 0;
        collision_result = 0;
        zero_motion();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 502:
        skill_index = 0;
        collision_result = 0;
        zero_motion();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 505:
    case 506:
        skill_index = 4;
        collision_result = 0;
        zero_motion();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 507:
    case 508:
        skill_index = 4;
        collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 510:
        skill_index = 8;
        collision_result = 0;
        zero_motion();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 520:
    case 521:
    case 522:
    case 523:
        skill_index = 1;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 1;
        return;

    case 525:
    case 526:
    case 527:
    case 528:
        skill_index = 255;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        remaining_hits = 1;
        return;

    case 529:
        skill_index = 255;
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        remaining_hits = 1;
        return;

    case 530:
    case 531:
    case 532:
    case 533:
        skill_index = 9;
        zero_motion();
        collision_result = 1;
        landing_slide = 0;
        return;

    case 540:
        skill_index = 2;
        collision_result = 0;
        zero_motion();
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_x *= 0.25;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        velocity_y *= 0.25;
        return;

    case 545:
        skill_index = 6;
        remaining_hits = 1;
        velocity_x = 0;
        collision_result = 0;
        velocity_y = 0;
        return;

    case 546:
        velocity_x = 0;
        remaining_hits = 0;
        collision_result = 0;
        velocity_y = 0;
        skill_index = 6;
        return;

    case 550:
    case 551:
    case 552:
    case 553:
        skill_index = 10;
        work_short_0 = 0;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        return;

    case 554:
        skill_index = 10;
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 560:
    case 561:
        skill_index = 3;
        work_short_0 = 0;
        work_short_1 = 0;
        zero_motion();
        collision_result = 0;
        return;

    case 565:
    case 567:
        skill_index = 7;
        work_short_0 = 0;
        work_short_1 = 0;
        zero_motion();
        collision_result = 0;
        return;

    case 600:
    case 601:
    case 602:
    case 604:
    case 605:
    case 611:
    case 661:
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 603:
        collision_result = 0;
        zero_motion();
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_x *= 0.25;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        velocity_y *= 0.25;
        return;

    case 606:
        work_short_0 = 0;
        work_float_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        collision_result = 0;
        remaining_hits = 1;
        zero_motion();
        return;

    case 612:
    case 662:
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 1;
        return;

    case 710:
    case 720:
    case 721:
    case 730:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        zero_motion();
        return;

    case 740:
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_short_2 = 0;
        work_float_3 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_float_4 = 0;
        zero_motion();
        return;

    case 791:
        zero_motion();
        return;

    case 797:
        zero_motion();
        velocity_x = 6.0f;
        velocity_y = -30.0f;
        work_short_0 = 0;
        dispatch_character_wave_handle(14);
        return;

    case 798:
        zero_motion();
        velocity_x = 6.0f;
        velocity_y = -30.0f;
        work_short_0 = 0;
        dispatch_character_wave_handle(14);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
