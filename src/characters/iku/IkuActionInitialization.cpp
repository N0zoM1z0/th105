// JP1.06a62FFF0: complete action initializer, independently reviewed.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Iku::finalize_action()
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
        work_float_0 = 10.0f;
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
        velocity_x = 8.5f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 306:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case 307:
    case 308:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        velocity_x = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        work_short_0 = 0;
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
        velocity_x = 12.5f;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case 409:
        acceleration_y = 0.35f;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case 410:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 411:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 412:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case 414:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
        work_short_3 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        attack_state.collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        return;

    case 416:
    case 417:
        acceleration_y = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        velocity_x *= 0.15f;
        attack_state.collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.15f;
        return;

    case 418:
        velocity_x = 10.5f;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case 500:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 4;
        return;

    case 501:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 6;
        return;

    case 505:
    case 506:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        return;

    case 520:
    case 521:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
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

    case 540:
    case 541:
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 547:
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        return;

    case 560:
    case 561:
    case 562:
    case 563:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 567:
    case 568:
        attack_state.skill_index = 7;
        work_short_2 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        attack_state.collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        attack_state.skill_index = 11;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 599:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case 600:
    case 602:
    case 606:
    case 650:
    case 710:
    case 720:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 601:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 99;
        return;

    case 603:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 605:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 6;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case CAST_MELEE_WARD:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 608:
    case 609:
    case 610:
    case 611:
    case 660:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 612:
    case 615:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 613:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 730:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_2 = 0;
        return;

    case 740:
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case 780:
        zero_velocity_acceleration();
        return;

    case STORY_REVEAL:
        work_float_0 = 13.0f;
        work_short_1 = 0;
        work_float_1 = 200.0f;
        work_short_0 = 0;
        return;

    case 797:
    case 798:
        velocity_x = 10.0f;
        velocity_y = -5.0f;
        acceleration_y = -0.12f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
