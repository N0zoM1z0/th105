// JP1.06a56C840: complete target-reviewed action initializer.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Yuyuko::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.0f;
        return;

    case FighterWalkBackward:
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
        velocity_x = 12.0f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        return;

    case 306:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 307:
    case 309:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 308:
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        velocity_x = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case 320:
        carry_dash_momentum = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 321:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case 400:
    case 401:
    case 411:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 402:
    case 410:
    case 412:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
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
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 14.5f;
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

    case 414:
    case 416:
        acceleration_y = 0;
        attack_state.collision_result = 0;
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
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 418:
        velocity_x = 15.0f;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case 500:
    case 501:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 502:
    case 503:
        attack_state.skill_index = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 505:
    case 506:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 507:
    case 508:
        attack_state.skill_index = 4;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 510:
    case 511:
        attack_state.skill_index = 8;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        return;

    case 512:
    case 513:
        velocity_x *= 0.2f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.skill_index = 8;
        attack_state.collision_result = th105::CollisionHitConfirm;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        work_float_1 = 0;
        return;

    case 520:
    case 521:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case 522:
    case 523:
        velocity_x *= 0.2f;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.skill_index = 1;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        return;

    case 525:
    case 526:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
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

    case 545:
    case 546:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 547:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        return;

    case 560:
    case 561:
        attack_state.skill_index = 3;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 562:
        attack_state.skill_index = 3;
        work_short_3 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 565:
    case 566:
    case 567:
        attack_state.skill_index = 7;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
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
    case 602:
    case 605:
    case 606:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 601:
    case 604:
    case 608:
    case 610:
    case 611:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 651:
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        velocity_x *= 0.2f;
        return;

    case 603:
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 607:
    case 657:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 612:
    case 615:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 613:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 700:
        return;

    case 701:
    case 702:
    case 703:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        return;

    case 704:
    case 707:
        zero_velocity_acceleration();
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
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 720:
    case ENTER_STORY_HOVER:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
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

    case STORY_HOVER:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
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
