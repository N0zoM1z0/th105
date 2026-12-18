// JP1.06a4B89C0: complete target-reviewed action initializer.
#include "MarisaActionInitialization.hpp"

namespace th105 {

void MarisaActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 6.0f;
        return;

    case 5:
        velocity_x = -5.0f;
        return;

    case 214:
        reinterpret_cast<MarisaEntryScratchView *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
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
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        zero_motion();
        return;

    case 310:
        work_short_0 = 0;
        acceleration_y = 0.5f;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 320:
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 400:
    case 401:
    case 402:
    case 411:
        collision_result = 0;
        zero_motion();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 404:
    case 406:
    case 415:
        collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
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
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 412:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 414:
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 416:
        collision_result = 0;
        work_short_4 = 0;
        remaining_hits = 1;
        return;

    case 418:
        velocity_x = 17.5f;
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 420:
    case 421:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        field_7a8 = 0;
        field_7a4 = 0;
        return;

    case 422:
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        field_7a8 = 0;
        field_7a4 = 0;
        velocity_y *= 0.2f;
        return;

    case 430:
    case 431:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        field_7a8 = 0;
        field_7a4 = 0;
        return;

    case 432:
        acceleration_y = 0;
        collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        field_7a8 = 0;
        field_7a4 = 0;
        velocity_y *= 0.2f;
        return;

    case 500:
        skill_index = 0;
        zero_motion();
        collision_result = 0;
        acceleration_y = 0.55f;
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 1;
        return;

    case 504:
        skill_index = 0;
        zero_motion();
        velocity_x = 10.0f;
        landing_slide = 0;
        velocity_y = 10.0f;
        work_short_0 = 0;
        remaining_hits = 1;
        acceleration_y = 0.55f;
        collision_result = 1;
        return;

    case 505:
    case 506:
        skill_index = 4;
        zero_motion();
        landing_slide = 0;
        work_short_0 = 0;
        remaining_hits = 1;
        collision_result = 1;
        return;

    case 510:
    case 512:
        skill_index = 8;
        zero_motion();
        work_float_0 = 0;
        remaining_hits = 0;
        collision_result = 0;
        landing_slide = 0;
        return;

    case 520:
    case 521:
        skill_index = 1;
        zero_motion();
        remaining_hits = 99;
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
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

    case 530:
    case 531:
        skill_index = 9;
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
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 542:
        skill_index = 2;
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 0;
        return;

    case 545:
        skill_index = 6;
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 547:
        skill_index = 6;
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 0;
        return;

    case 550:
    case 551:
        skill_index = 10;
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 560:
    case 561:
        skill_index = 3;
        collision_result = 0;
        zero_motion();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 562:
    case 563:
        skill_index = 3;
        collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 565:
    case 566:
        skill_index = 7;
        collision_result = 0;
        zero_motion();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 567:
    case 568:
        skill_index = 7;
        collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 570:
    case 571:
        skill_index = 11;
        collision_result = 0;
        zero_motion();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 572:
    case 573:
        skill_index = 11;
        collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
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
    case 601:
    case 602:
    case 608:
    case 610:
    case 611:
    case 658:
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 603: {
        float payload[3];
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10.0f;
            spawn_owned_object(853, position_x, position_y, facing, -1, payload, 3);
        }
        return;
    }

    case 605:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 6;
        zero_motion();
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 606:
        zero_motion();
        remaining_hits = 99;
        collision_result = 0;
        landing_slide = 0;
        work_short_0 = 0;
        return;

    case 607:
        zero_motion();
        landing_slide = 0;
        work_short_0 = 0;
        return;

    case 612:
    case 615:
        collision_result = 1;
        zero_motion();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 613:
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 619:
    case 730:
    case 732:
        work_short_0 = 0;
        work_short_1 = 0;
        zero_motion();
        return;

    case 707:
    case 720:
    case 722:
        zero_motion();
        return;

    case 708:
        zero_motion();
        work_short_0 = 0;
        return;

    case 710:
    case 711:
        zero_motion();
        face_opponent_and_flip_horizontal_velocity();
        return;

    case 721:
        zero_motion();
        work_short_1 = 0;
        work_short_4 = 0;
        work_short_3 = 0;
        return;

    case 731:
    case 733:
        work_short_0 = 0;
        work_float_0 = 0;
        work_short_1 = 0;
        zero_motion();
        return;

    case 797:
        work_short_0 = 0;
        dispatch_character_wave_handle(5);
        return;

    case 798:
        dispatch_character_wave_handle(5);
        zero_motion();
        velocity_x = 15.0f;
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
