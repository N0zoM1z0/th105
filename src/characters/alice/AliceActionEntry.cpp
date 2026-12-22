#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/collision/Collision.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

void Alice::finalize_action()
{
    int action = static_cast<short>(current_action);

    if (action <= 500) {
        if (action != 500) {
            switch (current_action) {
            case FighterWalkForward:
                velocity_x = 6.0f;
                return;

            case FighterWalkBackward:
                velocity_x = -6.0f;
                return;

            case 197:
                zero_velocity_acceleration();
                velocity_x = 15.0f;
                return;

            case 198:
            zero_velocity_acceleration();
            velocity_x = -15.0f;
            return;

            case 214:
            reset_transform();
            velocity_x = 0.0f;
            work_short_3 = 0;
            velocity_y = 0.0f;
            acceleration_y = 0.6000000238418579f;
            center_x = 0.0f;
            center_y = 95.0f;
            work_float_0 = 12.0f;
            work_float_4 = 0.0f;
            return;

            case 300:
            case 303:
            case 321:
            if (!carry_dash_momentum)
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            return;

            case 301:
            case 302:
            if (!carry_dash_momentum)
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            return;

            case 304:
            carry_dash_momentum = 0;
            attack_state.remaining_hits = 0;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            return;

            case 305:
            velocity_y = 0.0f;
            velocity_x = 15.0f;
            acceleration_y = 0.0f;
            // fall through
            case 320:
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
            attack_state.collision_result = 0;
            velocity_x = static_cast<float>(velocity_x * 0.25f);
            velocity_y = static_cast<float>(0.25f * velocity_y);
            return;

            case 308:
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.remaining_hits = 4;
            return;

            case 309:
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.remaining_hits = 4;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.0f;
            return;

            case 310:
            velocity_x = 0.0f;
            work_short_0 = 0;
            velocity_y = 0.0f;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 99;
            acceleration_y = 0.5f;
            return;

            case 322:
            zero_velocity_acceleration();
            carry_dash_momentum = 0;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            work_flag_0 = 1;
            return;

            case 400:
            case 401:
            case 410:
            case 411:
            case 412:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            work_flag_0 = 1;
            return;

            case 402:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            return;

            case 404:
            case 406:
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            work_short_4 = 0;
            work_flag_0 = 1;
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.6000000238418579f;
            return;

            case 408:
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            if (velocity_x < 7.5)
            velocity_x = 7.5f;
            return;

            case 409:
            carry_dash_momentum = 0;
            acceleration_y = 0.3499999940395355f;
            work_short_0 = 0;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            return;

            case 414:
            case 415:
            case 416:
            attack_state.collision_result = 0;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.5f;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            work_flag_0 = 1;
            return;

            case 418:
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            if (velocity_x < 10.0f)
            velocity_x = 10.0f;
            return;

            default:
                break;
            }
        } else {
            attack_state.collision_result = th105::CollisionHitConfirm;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            return;
        }
    } else {
        if (action <= 797) {
            switch (current_action) {
                case 501:
                case 505:
                case 506:
                case 540:
                case 541:
                attack_state.collision_result = th105::CollisionHitConfirm;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 507:
                case 508:
                acceleration_y = 0.0f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                velocity_x = static_cast<float>(velocity_x * 0.25f);
                velocity_y = static_cast<float>(0.25f * velocity_y);
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 520:
                case 521:
                case 522:
                case 523:
                case 525:
                case 526:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                work_flag_0 = 1;
                return;

                case 530:
                case 531:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_flag_0 = 1;
                return;

                case 542:
                case 543:
                acceleration_y = 0.0f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                velocity_x = static_cast<float>(velocity_x * 0.2f);
                velocity_y = static_cast<float>(0.2f * velocity_y);
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 545:
                case 546:
                case SUMMON_ORBIT_DOLL:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 547:
                case 548:
                attack_state.collision_result = 0;
                velocity_x = static_cast<float>(velocity_x * 0.25f);
                velocity_y = static_cast<float>(0.25f * velocity_y);
                acceleration_y = 0.5f;
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case COMMAND_PLACED_DOLLS:
                case FIRE_DOLL_CHAIN:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                return;

                case COMMAND_ONE_ORBIT_DOLL:
                case COMMAND_ALL_ORBIT_DOLLS:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                orbit_doll_command_pending = 1;
                return;

                case 600:
                case 601:
                case 603:
                case 604:
                case 607:
                case 608:
                case SPELL_COMMAND_PLACED_DOLLS:
                work_short_0 = 0;
                work_short_1 = 0;
                attack_state.collision_result = th105::CollisionHitConfirm;
                zero_velocity_acceleration();
                return;

                case 602:
                case 605:
                case 606:
                attack_state.collision_result = th105::CollisionHitConfirm;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                orbit_doll_command_pending = 1;
                return;

                case 710:
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;

                case 711:
                zero_velocity_acceleration();
                work_short_0 = 1;
                return;

                case 720:
                case 721:
                case 730:
                zero_velocity_acceleration();
                return;

            case 797:
                zero_velocity_acceleration();
                dispatch_indexed_event_member(31);
                velocity_x = 12.0f;
                work_short_0 = 0;
                velocity_y = 0.0f;
                acceleration_y = 0.5f;
                return;

            default:
                break;
            }
        } else if (action == 798) {
            zero_velocity_acceleration();
            dispatch_indexed_event_member(31);
            velocity_x = 12.0f;
            work_short_0 = 0;
            velocity_y = 0.0f;
            acceleration_y = 0.5f;
            return;
        }

    }

    initialize_common_action_entry();
}
