// JP1.06a4B89C0: complete target-reviewed action initializer.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Marisa::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -5.0f;
        return;

    case 214:
        reset_transform();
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
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 302:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case 304:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 305:
        velocity_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        velocity_x = 17.5f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        return;

    case 306:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 307:
    case 308:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        zero_velocity_acceleration();
        return;

    case 310:
        work_short_0 = 0;
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 320:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 400:
    case 401:
    case 402:
    case 411:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 404:
    case 406:
    case 415:
        attack_state.collision_result = 0;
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
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        return;

    case 409:
        carry_dash_momentum = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 410:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 412:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 414:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 416:
        attack_state.collision_result = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case 418:
        velocity_x = 17.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 420:
    case 421:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        return;

    case 422:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        velocity_y *= 0.2f;
        return;

    case 430:
    case 431:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        return;

    case 432:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        velocity_y *= 0.2f;
        return;

    case 500:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        acceleration_y = 0.55f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case 504:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        velocity_x = 10.0f;
        carry_dash_momentum = 0;
        velocity_y = 10.0f;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        acceleration_y = 0.55f;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 505:
    case 506:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 510:
    case 512:
        attack_state.skill_index = 8;
        zero_velocity_acceleration();
        work_float_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case 520:
    case 521:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 99;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 525:
    case 526:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 530:
    case 531:
        attack_state.skill_index = 9;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 540:
    case 541:
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 542:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        return;

    case 545:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 547:
        attack_state.skill_index = 6;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        return;

    case 550:
    case 551:
        attack_state.skill_index = 10;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 560:
    case 561:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 562:
    case 563:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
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
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 567:
    case 568:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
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
        attack_state.skill_index = 11;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 572:
    case 573:
        attack_state.skill_index = 11;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 599:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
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
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 603: {
        float payload[3];
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10.0f;
            spawn_owned_object_via_manager(853, position_x, position_y, facing, -1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        return;
    }

    case 605:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 6;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 606:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 99;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 607:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 612:
    case SUMMON_ORBITERS:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 613:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 619:
    case 730:
    case 732:
        work_short_0 = 0;
        work_short_1 = 0;
        zero_velocity_acceleration();
        return;

    case 707:
    case 720:
    case 722:
        zero_velocity_acceleration();
        return;

    case 708:
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case 710:
    case 711:
        zero_velocity_acceleration();
        face_opponent_and_flip_horizontal_velocity();
        return;

    case 721:
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_4 = 0;
        work_short_3 = 0;
        return;

    case 731:
    case 733:
        work_short_0 = 0;
        work_float_0 = 0;
        work_short_1 = 0;
        zero_velocity_acceleration();
        return;

    case 797:
        work_short_0 = 0;
        dispatch_character_wave_handle(5);
        return;

    case 798:
        dispatch_character_wave_handle(5);
        zero_velocity_acceleration();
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
