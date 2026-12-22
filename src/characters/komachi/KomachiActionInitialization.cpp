// JP1.06a5F6700: complete action initializer, independently reviewed.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Komachi::finalize_action()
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
    case 309:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        acceleration_y = 0.5f;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case 320:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 400:
    case 401:
    case 402:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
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
        attack_state.collision_result = th105::CollisionHitConfirm;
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

    case 410:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 411:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case REQUEST_ORB_BURSTS:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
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
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case 415:
    case 416:
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        work_short_1 = 0;
        work_short_3 = 0;
        velocity_y *= 0.2f;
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
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 505:
    case 506:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        return;

    case 507:
    case 508:
        velocity_x *= 0.1f;
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.skill_index = 4;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        velocity_y *= 0.1f;
        acceleration_y = 0;
        return;

    case 510:
    case 511:
        attack_state.skill_index = 8;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 520:
    case 521:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 525:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 8;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 526:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 12;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 540:
    case 541:
    case 542:
    case 543:
        attack_state.skill_index = 2;
        work_short_4 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
        attack_state.skill_index = 6;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 550:
        work_float_0 = 0;
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 10;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 551:
        attack_state.remaining_hits = 1;
        work_float_0 = 1;
        attack_state.skill_index = 10;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 560:
    case 561:
        attack_state.skill_index = 3;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        attack_state.skill_index = 7;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 599:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 600:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case 601:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case 602:
    case 605:
    case 606:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 603:
        work_short_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 604:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 611:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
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

    case 710:
    case 720:
    case 730:
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case 711:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 732:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case 797:
        zero_velocity_acceleration();
        dispatch_indexed_event_member(31);
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case 798:
        zero_velocity_acceleration();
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
