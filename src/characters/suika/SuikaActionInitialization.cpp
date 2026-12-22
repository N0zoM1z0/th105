// JP1.06a Suika primary action initialization 0x5AD4A0; exact callable and complete 3171-byte payload.
#include "SuikaActionInitialization.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

void Suika::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 5.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -5.5f;
        return;

    case 214:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 72.0f;
        work_float_0 = 9.0f;
        work_float_4 = 0;
        return;

    case 300:
    case 301:
        work_flag_0 = 1;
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

    case 303:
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
        velocity_x = 9.0f;
        attack_state.remaining_hits = 2;
        return;

    case 306:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 307:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 308:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        if (velocity_x>8.0f) {
            velocity_x = 8.0f;
        }
        if (velocity_x < -8.0f) {
            velocity_x = -8.0f;
        }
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

    case 321:
    case 322:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 330:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        velocity_x *= 0.5;
        velocity_y = 6.0f;
        return;

    case 331:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 6;
        attack_state.collision_result = 0;
        return;

    case 400:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case 401:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 402:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 404:
    case 405:
    case 406:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_x = 10.0f;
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
    case 411:
    case 412:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 414:
    case 415:
    case 416:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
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
        work_flag_0 = 1;
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 505:
    case 506:
    case 507:
    case 508:
        attack_state.skill_index = 4;
        work_flag_0 = 1;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 520:
    case 521:
    case 522:
    case 523:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 525:
    case 526:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_short_0 = 0;
        return;

    case 530:
    case 531:
        attack_state.skill_index = 9;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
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
        attack_state.collision_result = 0;
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
        work_short_0 = 0;
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 0;
        return;

    case 560:
    case 561:
        attack_state.skill_index = 3;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        attack_state.skill_index = 7;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 567:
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

    case 599:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 600:
    case 650:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case 601:
    case SPIRIT_DRAIN_GRAB:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 602:
        work_short_0 = 0;
        work_float_0 = 1;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case 603:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case GIANT_FORM:
    case 730:
        work_short_0 = 0;
        work_float_0 = 2;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case 606:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case 607:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 608:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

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
    case 710:
    case 711:
    case 720:
        zero_velocity_acceleration();
        return;

    case 705:
        velocity_x = 6.0f;
        return;

    case 706:
        velocity_x = -6.0f;
        return;

    case 708:
        work_short_0 = 0;
        velocity_x = 0;
        return;

    case 709:
        work_short_0 = 0;
        return;

    case 740:
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_float_3 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 751:
        zero_velocity_acceleration();
        work_float_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case 795:
        work_float_0 = 200.0f;
        work_short_2 = 0;
        dispatch_character_wave_handle(19);
        return;

    case 797:
    case 798: {
        float payload[3];
        velocity_y = 3.0f;
        work_short_2 = 0;
        acceleration_y = 0.1f;
        dispatch_character_wave_handle(19);
        for (float index = 0; index < 8.0f; index += 1.0f) {
            payload[0] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + (index * 45.0 - 20.0));
            payload[1] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(12))) + 16.0);
            payload[2] = 0;
            spawn_owned_object_via_manager(999, position_x, static_cast<float>(position_y + 100.0),
                                           facing, 1, reinterpret_cast<const unsigned *>(payload),
                                           3);
        }
        return;
    }

    default:
        initialize_common_action_entry();
        return;
    }
}
