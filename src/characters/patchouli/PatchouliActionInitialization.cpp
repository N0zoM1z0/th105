// JP1.06a51D650: complete target-reviewed action initialization.
#include "PatchouliActionInitialization.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>

namespace th105 {

void PatchouliActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 4.0f;
        return;

    case 5:
        velocity_x = -4.0f;
        return;

    case 197:
        velocity_x = 11.0f;
        return;

    case 198:
        velocity_x = -11.0f;
        return;

    case 214:
        reinterpret_cast<PatchouliEntryScratchView *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
        velocity_x = 0;
        work_short_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        work_float_0 = 9.0f;
        work_float_4 = 0;
        return;

    case 300:
    case 301:
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        work_flag_0 = 1;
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

    case 303:
    case 321:
    case 322:
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 304:
        landing_slide = 0;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 305:
        landing_slide = 0;
        velocity_x = 10.0f;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 306:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 3;
        return;

    case 307:
        remaining_hits = 1;
        collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_flag_0 = 1;
        acceleration_y = 0;
        return;

    case 308:
        remaining_hits = 1;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        remaining_hits = 0;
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
        work_short_0 = 0;
        zero_motion();
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 3;
        return;

    case 400:
    case 401:
    case 402:
    case 407:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 404:
    case 406:
    case 409:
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
        velocity_y = 0;
        work_short_0 = 0;
        landing_slide = 0;
        velocity_x = 10.0f;
        collision_result = 0;
        remaining_hits = 3;
        acceleration_y = 0;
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

    case 411:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case 412:
        collision_result = 1;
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
        velocity_x = 8.5f;
        if (landing_slide == 0) {
            zero_motion();
        }
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 500:
    case 501:
    case 502:
    case 503:
        work_flag_0 = 1;
        skill_index = 0;
        zero_motion();
        landing_slide = 0;
        collision_result = 1;
        return;

    case 505:
    case 506:
        skill_index = 5;
        work_flag_0 = 1;
        zero_motion();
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
        collision_result = 1;
        return;

    case 525:
    case 526:
        skill_index = 6;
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
        collision_result = 0;
        work_flag_0 = 0;
        skill_index = 2;
        remaining_hits = 1;
        return;

    case 545:
    case 546:
        skill_index = 6;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 560:
    case 561:
        skill_index = 3;
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        skill_index = 8;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 567:
    case 568:
        skill_index = 8;
        collision_result = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 580:
    case 581:
        skill_index = 4;
        collision_result = 1;
        zero_motion();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case 585:
    case 586:
        skill_index = 10;
        collision_result = 0;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 600:
    case 604:
        collision_result = 0;
        zero_motion();
        return;

    case 601:
    case 651:
        work_short_0 = 0;
        work_float_0 = 10.0f;
        work_short_1 = 0;
        collision_result = 0;
        zero_motion();
        return;

    case 602:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 99;
        zero_motion();
        return;

    case 603:
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 0;
        zero_motion();
        return;

    case 605:
    case 606:
        zero_motion();
        collision_result = 0;
        landing_slide = 0;
        return;

    case 607:
        zero_motion();
        landing_slide = 0;
        return;

    case 610:
        collision_result = 1;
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

    case 690: {
        emit_effect(71, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_4 = (*reinterpret_cast<std::deque<FighterSequenceSlot> *>(reinterpret_cast<unsigned char *>(this) + 0x55c))[0].record_id_00;
        collision_result = 1;
        zero_motion();
        const int card = work_short_4;
        switch (card) {
        case 100:
            if (++field_624 == 0) {
                field_624 = 1;
            }
            if (field_624 >= 5) {
                field_624 = 4;
            }
            field_629 = -1;
            field_62e = -1;
            break;

        case 101:
            if (++field_625 == 0) {
                field_625 = 1;
            }
            if (field_625 >= 5) {
                field_625 = 4;
            }
            field_62a = -1;
            field_62f = -1;
            break;

        case 102:
            if (++field_626 == 0) {
                field_626 = 1;
            }
            if (field_626 >= 5) {
                field_626 = 4;
            }
            field_62b = -1;
            field_630 = -1;
            break;

        case 103:
            if (++field_627 == 0) {
                field_627 = 1;
            }
            if (field_627 >= 5) {
                field_627 = 4;
            }
            field_62c = -1;
            field_631 = -1;
            break;

        case 104:
            if (++field_628 == 0) {
                field_628 = 1;
            }
            if (field_628 >= 5) {
                field_628 = 4;
            }
            field_632 = -1;
            field_62d = -1;
            break;

        case 105:
            if (++field_629 == 0) {
                field_629 = 1;
            }
            if (field_629 >= 5) {
                field_629 = 4;
            }
            field_624 = -1;
            field_62e = -1;
            break;

        case 106:
            if (++field_62a == 0) {
                field_62a = 1;
            }
            if (field_62a >= 5) {
                field_62a = 4;
            }
            field_625 = -1;
            field_62f = -1;
            break;

        case 107:
            if (++field_62b == 0) {
                field_62b = 1;
            }
            if (field_62b >= 5) {
                field_62b = 4;
            }
            field_626 = -1;
            field_630 = -1;
            break;

        case 108:
            if (++field_62c == 0) {
                field_62c = 1;
            }
            if (field_62c >= 5) {
                field_62c = 4;
            }
            field_627 = -1;
            field_631 = -1;
            break;

        case 109:
            if (++field_62d == 0) {
                field_62d = 1;
            }
            if (field_62d >= 5) {
                field_62d = 4;
            }
            field_628 = -1;
            field_632 = -1;
            break;

        case 110:
            if (++field_62e == 0) {
                field_62e = 1;
            }
            if (field_62e >= 5) {
                field_62e = 4;
            }
            field_624 = -1;
            field_629 = -1;
            break;

        case 111:
            if (++field_62f == 0) {
                field_62f = 1;
            }
            if (field_62f >= 5) {
                field_62f = 4;
            }
            field_625 = -1;
            field_62a = -1;
            break;

        case 112:
            if (++field_630 == 0) {
                field_630 = 1;
            }
            if (field_630 >= 5) {
                field_630 = 4;
            }
            field_626 = -1;
            field_62b = -1;
            break;

        case 113:
            if (++field_631 == 0) {
                field_631 = 1;
            }
            if (field_631 >= 5) {
                field_631 = 4;
            }
            field_627 = -1;
            field_62c = -1;
            break;

        case 114:
            if (++field_632 == 0) {
                field_632 = 1;
            }
            if (field_632 >= 5) {
                field_632 = 4;
            }
            field_628 = -1;
            field_62d = -1;
            break;
        }
        emit_effect(static_cast<short>(reinterpret_cast<signed char *>(this)[0x5c0 + card] + 130), position_x, position_y, 1, 1);
        dispatch_sequence_window(0, 1, 60);
        return;
    }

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
        zero_motion();
        work_float_1 = 0;
        return;

    case 720: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_motion();
        }
        return;
    }

    case 721: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_motion();
        }
        return;
    }

    case 730:
        zero_motion();
        field_655 = 1;
        finalize_sequence_entry(-1);
        publish_texture_state(2, -1);
        copy_action_word_176_to_174();
        control_step = 0;
        control_phase = 1;
        control_word_1 = 0;
        control_delay = 0;
        control_word_0 = 0;
        dispatch_event(23);
        return;

    case 797:
        zero_motion();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    case 798:
        zero_motion();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
