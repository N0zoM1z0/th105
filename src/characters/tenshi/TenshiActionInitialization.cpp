// JP1.06a64A0A0: complete target-reviewed action initializer.
#include <cmath>
#include "battle/collision/CollisionResults.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

void Tenshi::finalize_action()
{
    float payload404[3];
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.5f;
        return;

    case 214:
        work_short_3 = 0;
        velocity_x = 0;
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
        velocity_x = 13.5f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        return;

    case 306:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 307:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case 308:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 310:
        work_short_0 = 0;
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 4;
        return;

    case 320:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 321:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case 400:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_flag_0 = 1;
        return;

    case 401:
    case 402:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 404: {
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        payload404[0] = 0;
        payload404[1] = 0;
        payload404[2] = 2;
        spawn_owned_object_via_manager(848, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       reinterpret_cast<const unsigned *>(payload404), 3);
        return;
    }

    case 406: {
        float payload[3];
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object_via_manager(848, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       reinterpret_cast<const unsigned *>(payload), 3);
        return;
    }

    case 408:
        velocity_x = 13.5f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 4;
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
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 412:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 414: {
        float payload[3];
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object_via_manager(848, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       reinterpret_cast<const unsigned *>(payload), 3);
        return;
    }

    case 415: {
        float payload[3];
        attack_state.collision_result = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object_via_manager(848, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       reinterpret_cast<const unsigned *>(payload), 3);
        return;
    }

    case 416:
        attack_state.collision_result = 0;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 418:
        velocity_x = 11.0f;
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
        carry_dash_momentum = 0;
        acceleration_y = 0.55f;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 505:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 520:
    case 521:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 99;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case SUMMON_SKILL_ORBITERS:
    case RELEASE_ONE_ORBITER:
    case RELEASE_ALL_ORBITERS:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 540:
        attack_state.skill_index = 2;
        attack_state.collision_result = th105::CollisionHitConfirm;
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
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 0;
        return;

    case 545:
    case 546:
    case 547:
    case 548: {
        attack_state.skill_index = 6;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        if (current_action == 547 || current_action == 548) {
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            spawn_owned_object_via_manager(848, position_x, position_y,
                                           static_cast<unsigned char>(facing), -1,
                                           reinterpret_cast<const unsigned *>(payload), 3);
        }
        return;
    }

    case 560:
    case 561:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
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
        attack_state.remaining_hits = 0;
        zero_velocity_acceleration();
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
    case 603:
    case 606:
    case 607:
    case 657:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case 601:
    case 604:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case 602:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        return;

    case 605:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case 700:
        return;

    case 720: {
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        policy_y = 25.0f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        Character *peer = attack_state.opponent;
        float distance = static_cast<float>((position_x-peer->position_x) / 45.0);
        distance = static_cast<float>(std::fabs(distance));
        policy_x = distance;
        policy_scale = 0.5555555820465088f;
        return;
    }

    case 730:
        face_opponent_and_flip_horizontal_velocity();
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_0 = 0;
        return;

    case 731:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 740:
    case 741:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        return;

    case 750: {
        float payload[3];
        work_float_4 = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        spawn_owned_object_via_manager(940, static_cast<float>(position_x + facing * 30),
                                       static_cast<float>(position_y + 120.0),
                                       static_cast<unsigned char>(facing), 1,
                                       reinterpret_cast<const unsigned *>(payload), 3);
        return;
    }

    case 780:
        zero_velocity_acceleration();
        return;

    case 788:
        work_short_0 = 0;
        return;

    case 795:
    case 797:
    case 798:
        work_short_0 = 0;
        velocity_x = 0;
        velocity_y = -15.0f;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
