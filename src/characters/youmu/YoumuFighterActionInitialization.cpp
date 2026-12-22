// JP1.06a53A1D0: complete independently reviewed Character initializer.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Youmu::finalize_action()
{
    if (phantom_spawn_requested == 0) {
        float payload[3] = {0, 0, 0};
        spawn_owned_object_via_manager(PHANTOM_OBJECT, static_cast<float>(position_x - facing * 600),
                           static_cast<float>(position_y + 100.0),
                           static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(payload), 3);
        phantom_spawn_requested = 1;
    }

    unsigned char hit_reload;
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.0f;
        return;

    case 214:
        velocity_x = 0;
        work_short_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 14.5f;
        work_float_4 = 0;
        return;

    case 300:
    case 301:
    case 303:
    case 311:
    case 321:
    case 322:
    case 323:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case 302:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case 304:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        return;

    case 305:
    case 308:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case 306:
    case 309:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case 307:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        work_float_0 = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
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
        pending_pose.mimic_hit_reload = 1;
        return;

    case 400:
    case 401:
    case 402:
    case 410:
    case 411:
    case 412:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 404:
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 408:
        velocity_x = 14.0f;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        pending_pose.mimic_hit_reload = 1;
        return;

    case 414:
    case 415:
    case 416:
        acceleration_y = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 418:
        velocity_x = 14.0f;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case 500:
    case 501:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 505:
    case 506:
    case 510:
    case 511:
    case 560:
    case 561:
    case 565:
    case 566:
    case 570:
    case 571:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 520:
    case 521:
    case 540:
    case 541:
    case 545:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 525:
    case 526: {
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        signed char sequence = skill_levels[5];
        work_flag_0 = 1;
        if (sequence >= 2) {
            select_sequence(static_cast<short>(sequence));
        }
        return;
    }

    case 529:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        return;

    case 530:
    case 531:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 546:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        pending_pose.mimic_hit_reload = 3;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 600:
    case 603:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case 601:
        hit_reload = 5;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = hit_reload;
        pending_pose.mimic_hit_reload = hit_reload;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case 604:
        hit_reload = 6;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = hit_reload;
        pending_pose.mimic_hit_reload = hit_reload;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    // Keep the reset-only cases after both hit reloads for VC8 tail merging.
    case 602:
    case 605:
    case 606:
    case 607:
    case 710:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case 720:
    case 730:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_0 = 0;
        return;

    case 797:
        zero_velocity_acceleration();
        dispatch_indexed_event_member(31);
        velocity_x = 17.5f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 1.2f;
        return;

    case 798:
        zero_velocity_acceleration();
        dispatch_indexed_event_member(31);
        velocity_x = 17.5f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 1.2f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
