#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Sakuya::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -6.0f;
        return;

    case 214:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 75.0f;
        work_float_0 = 10.5f;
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
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case 304:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 305:
        velocity_y = 0;
        if (velocity_x < 12.5) {
            velocity_x = 12.5f;
        }
        acceleration_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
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
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        attack_state.remaining_hits = 1;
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
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 400:
    case 401:
    case 402:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 404:
    case 405:
    case 406:
        work_short_2 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 12.5f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 3;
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
        work_float_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case 411:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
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
        work_float_0 = 0;
        attack_state.collision_result = 0;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
    case 416:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        velocity_y *= 0.2f;
        return;

    case 418:
        if (velocity_x < 12.5) {
            velocity_x = 12.5f;
        }
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 500:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 501:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 5;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 502:
        attack_state.skill_index = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 503:
        attack_state.skill_index = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        attack_state.remaining_hits = 5;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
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
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 520:
    case 521:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        work_float_0 = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        return;

    case 525:
    case 526:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        work_float_0 = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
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
    case 543:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        attack_state.skill_index = 2;
        velocity_y *= 0.2f;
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
        work_flag_0 = 0;
        return;

    case 547:
    case 548:
        acceleration_y = 0;
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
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
        work_flag_0 = 1;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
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
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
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
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 601:
    case 602:
    case 605:
    case 607:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 603:
    case 604:
    case 608:
    case 609:
    case 610:
    case 611:
    case 720:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 606:
    case 656:
    case 710:
    case 711:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        return;

    case 612:
    case 615:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case 613:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 707:
        zero_velocity_acceleration();
        return;

    case 708:
        work_short_0 = 0;
        velocity_x = 0;
        return;

    case 721:
        work_float_1 = 0;
        work_short_0 = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        return;

    case 722:
    case 730:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        return;

    case 740:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        return;

    case 797:
        zero_velocity_acceleration();
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case 798:
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
