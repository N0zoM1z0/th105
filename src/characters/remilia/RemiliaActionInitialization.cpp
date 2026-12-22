// JP1.06a554D50: complete action initializer, independently reviewed.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Remilia::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -6.5f;
        return;

    case 214:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 75.0f;
        work_float_0 = 25.0f;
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
    case 325:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 307:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 308:
    case 309:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        velocity_x = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 99;
        attack_state.collision_result = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case 320:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 321:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 2;
        return;

    case 400:
    case 401:
    case 402:
    case 410:
    case 411:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 404:
    case 406:
        attack_state.collision_result = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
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

    case 415:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 416:
        work_flag_0 = 1;
        attack_state.collision_result = 0;
        return;

    case 418:
        velocity_x = 17.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 500:
    case 501:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case 505:
    case 506: {
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        short sequence = static_cast<unsigned short>(work_short_0);
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        select_sequence(sequence);
        return;
    }

    case 520:
    case 521:
        attack_state.skill_index = 1;
        work_flag_0 = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case 525:
    case 526:
        attack_state.skill_index = 5;
        work_flag_0 = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case 530:
    case 531:
        attack_state.skill_index = 9;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        return;

    case 540:
    case 541:
        work_short_0 = 0;
        attack_state.remaining_hits = 4;
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 542:
    case 547:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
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
        work_flag_0 = 0;
        return;

    case 560:
    case 561:
        attack_state.skill_index = 3;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case 567:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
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
        work_float_0 = 240.0f;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 601:
    case 604:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 602:
    case 605:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 20;
        zero_velocity_acceleration();
        return;

    case 603:
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_float_0 = 320.0f;
        zero_velocity_acceleration();
        return;

    case 606:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case 607:
    case 710:
    case 711:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_float_2 = 0;
        return;

    case 608:
    case 610:
    case 611:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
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

    case 707:
        zero_velocity_acceleration();
        return;

    case 708:
        velocity_x = 0;
        work_short_0 = 0;
        return;

    case 709:
        work_short_0 = 0;
        return;

    case 720:
    case 721:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case 730:
    case 731:
    case 740:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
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
