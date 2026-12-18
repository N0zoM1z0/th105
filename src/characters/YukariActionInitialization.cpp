// JP1.06a58A4F0: complete target-reviewed action initialization.
#include "YukariActionInitialization.hpp"

namespace th105 {

void YukariActionEntryView::initialize_action_entry()
{
    switch (current_action) {
    case 4:
        velocity_x = 4.5f;
        return;

    case 5:
        velocity_x = -4.5f;
        return;

    case 70:
        work_short_0 = 0;
        velocity_x = -hit_velocity_x;
        velocity_y = hit_velocity_y;
        acceleration_y = 0.8f;
        if (velocity_x>0.0f) {
            work_short_0 = 1;
        }
        if (velocity_x < 0.0f) {
            work_short_0 = -1;
        }
        rotation_z = 0;
        return;

    case 71:
        velocity_x = -hit_velocity_x;
        velocity_y = hit_velocity_y;
        acceleration_y = 0.5f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case 72:
        velocity_x = -hit_velocity_x;
        velocity_y = hit_velocity_y;
        acceleration_y = 1.3f;
        rotation_z = 0;
        return;

    case 73:
    case 88:
        velocity_x = -hit_velocity_x;
        velocity_y = hit_velocity_y;
        acceleration_y = 0.8f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case 74:
    case 75:
        velocity_x = -hit_velocity_x;
        velocity_y = hit_velocity_y;
        acceleration_y = 0.8f;
        rotation_z = 0;
        return;

    case 76:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        ++work_short_0;
        hit_stop = 5;
        default_center_x = 0;
        default_center_y = 85;
        emit_effect(38, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        emit_effect(59, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        center_x = default_center_x;
        center_y = default_center_y;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_layout_scalar(6.0f);
        dispatch_event(22);
        rotation_z = 0;
        return;

    case 77:
        default_center_x = 0;
        velocity_x = -hit_velocity_x;
        default_center_y = 85;
        velocity_y = hit_velocity_y;
        acceleration_y = 0.8f;
        center_x = 0;
        center_y = 85.0f;
        rotation_z = 0;
        return;

    case 78:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        ++work_short_0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_layout_scalar(4.0f);
        dispatch_event(22);
        emit_effect(38, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        emit_effect(59, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        rotation_z = 0;
        return;

    case 89:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        if (field_7a4 == 0) {
            field_7a4 = 1;
            spawn_owned_object(999, position_x, position_y, static_cast<unsigned char>(facing), 1, 0, 0);
        }
        emit_effect(58, position_x, 0, static_cast<unsigned char>(facing), -1);
        rotation_z = 0;
        return;

    case 145:
        velocity_x = -10.0f;
        velocity_y = 14.0f;
        acceleration_y = 0.5f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case 214:
        reinterpret_cast<YukariEntryScratchView *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
        velocity_x = 0;
        velocity_y = 0;
        work_short_3 = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 115.0f;
        work_float_0 = 10.0f;
        work_float_4 = 0;
        return;

    case 300:
        if (frame_timer == 0 && frame_index == 0) {
            if (landing_slide == 0) {
                zero_motion();
            }
            remaining_hits = 1;
            collision_result = 0;
        }
        if (landing_slide != 0) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0) {
                velocity_x = 0;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
        }
        if (frame_timer == 0 && frame_index == 3) {
            dispatch_event(27);
            landing_slide = 0;
        }
        return;

    case 301:
    case 303:
    case 320:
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
        velocity_y = 0;
        acceleration_y = 0;
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        landing_slide = 0;
        work_flag_0 = 1;
        return;

    case 305:
        velocity_x = 10.0f;
        collision_result = 0;
        landing_slide = 0;
        work_short_4 = 0;
        remaining_hits = 1;
        return;

    case 306:
    case 307:
    case 309:
        work_short_0 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 308:
        remaining_hits = 1;
        collision_result = 0;
        zero_motion();
        return;

    case 310:
        velocity_x = 15.0f;
        work_short_0 = 0;
        acceleration_y = 0.5f;
        collision_result = 0;
        center_x = 0;
        remaining_hits = 3;
        center_y = 105.0f;
        return;

    case 321:
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 322:
        zero_motion();
        remaining_hits = 1;
        collision_result = 0;
        return;

    case 400:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case 401:
    case 410:
    case 411:
    case 412:
        collision_result = 0;
        zero_motion();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 402:
        collision_result = 0;
        zero_motion();
        work_float_1 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 404:
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 406:
        work_float_1 = 0;
        acceleration_y = 0;
        velocity_x *= 0.1f;
        velocity_y *= 0.1f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        collision_result = 0;
        work_flag_0 = 1;
        return;

    case 408:
    case 418:
        velocity_x = 12.5f;
        velocity_y = 0;
        acceleration_y = 0;
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 414:
    case 415:
    case 416:
        collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 500:
    case 501:
    case 502:
    case 503:
        skill_index = 0;
        collision_result = 1;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 505:
    case 506:
        skill_index = 4;
        collision_result = 1;
        zero_motion();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 510:
    case 511:
        skill_index = 8;
        collision_result = 1;
        zero_motion();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 520:
    case 521:
        skill_index = 1;
        work_short_0 = 0;
        remaining_hits = 4;
        collision_result = 0;
        zero_motion();
        if (current_action == 520 && skill_level_1 >= 4) {
            melee_invulnerable_time = 2;
        }
        return;

    case 522:
    case 523:
        skill_index = 1;
        collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        return;

    case 525:
    case 526:
        skill_index = 5;
        work_short_0 = 0;
        remaining_hits = 0;
        collision_result = 1;
        zero_motion();
        work_flag_0 = 1;
        return;

    case 540:
    case 541:
    case 542:
    case 543:
        skill_index = 2;
        zero_motion();
        collision_result = 1;
        landing_slide = 0;
        return;

    case 545:
    case 546:
        skill_index = 6;
        zero_motion();
        remaining_hits = 1;
        collision_result = 1;
        landing_slide = 0;
        return;

    case 547:
    case 548:
        skill_index = 6;
        zero_motion();
        collision_result = 1;
        landing_slide = 0;
        return;

    case 560:
    case 561:
        skill_index = 3;
        zero_motion();
        work_float_1 = 0;
        remaining_hits = 0;
        collision_result = 0;
        work_short_0 = 0;
        return;

    case 562:
    case 563:
        skill_index = 3;
        zero_motion();
        work_float_1 = 0;
        remaining_hits = 0;
        collision_result = 0;
        work_short_0 = 0;
        return;

    case 565:
        skill_index = 7;
        zero_motion();
        landing_slide = 0;
        remaining_hits = 1;
        collision_result = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 566:
        skill_index = 7;
        zero_motion();
        landing_slide = 0;
        remaining_hits = 10;
        collision_result = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 600:
    case 601:
    case 602:
    case 603:
        collision_result = 1;
        zero_motion();
        return;

    case 604:
    case 605:
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 606:
    case 656:
        work_float_0 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        collision_result = 0;
        zero_motion();
        return;

    case 607:
    case 740:
    case 741:
    case 750:
        collision_result = 0;
        zero_motion();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        return;

    case 615:
        zero_motion();
        collision_result = 0;
        return;

    case 700:
    case 701:
        work_short_0 = 0;
        work_short_1 = 0;
        collision_result = 1;
        zero_motion();
        acceleration_y = 0.25f;
        return;

    case 708:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        collision_result = 1;
        zero_motion();
        return;

    case 710:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        zero_motion();
        return;

    case 720:
        zero_motion();
        work_short_0 = 0;
        work_short_4 = 0;
        collision_result = 0;
        remaining_hits = 1;
        return;

    case 721:
        zero_motion();
        work_short_0 = 0;
        landing_slide = 0;
        collision_result = 0;
        remaining_hits = 10;
        return;

    case 730:
        work_short_0 = 0;
        work_short_4 = 0;
        collision_result = 0;
        return;

    case 797: {
        float payload[3];
        zero_motion();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        spawn_owned_object(899, 360.0f, 100.0f, static_cast<unsigned char>(facing), -1, payload, 3);
        dispatch_character_wave_handle(1);
        return;
    }

    case 798: {
        float payload[3];
        zero_motion();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        spawn_owned_object(899, 920.0f, 100.0f, static_cast<unsigned char>(facing), -1, payload, 3);
        dispatch_character_wave_handle(1);
        return;
    }

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th105
