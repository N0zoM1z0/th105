// JP1.06a58A4F0: complete target-reviewed action initialization.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

void Yukari::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.5f;
        return;

    case 70:
        work_short_0 = 0;
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        if (velocity_x>0.0f) {
            work_short_0 = 1;
        }
        if (velocity_x < 0.0f) {
            work_short_0 = -1;
        }
        rotation_z = 0;
        return;

    case 71:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.5f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case 72:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 1.3f;
        rotation_z = 0;
        return;

    case 73:
    case 88:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case 74:
    case 75:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        rotation_z = 0;
        return;

    case 76:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        ++work_short_0;
        attack_state.hit_stop = 5;
        default_center_x = 0;
        default_center_y = 85;
        emit_effect(38, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        emit_effect(59, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        center_x = default_center_x;
        center_y = default_center_y;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(6.0f);
        dispatch_indexed_event_member(22);
        rotation_z = 0;
        return;

    case 77:
        default_center_x = 0;
        velocity_x = -attack_state.hit_velocity_x;
        default_center_y = 85;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        center_x = 0;
        center_y = 85.0f;
        rotation_z = 0;
        return;

    case 78:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        ++work_short_0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(4.0f);
        dispatch_indexed_event_member(22);
        emit_effect(38, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        emit_effect(59, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        rotation_z = 0;
        return;

    case 89:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        if (recovery_effect_spawned == 0) {
            recovery_effect_spawned = 1;
            spawn_owned_object_via_manager(RECOVERY_EFFECT, position_x, position_y, static_cast<unsigned char>(facing), 1, 0, 0);
        }
        emit_effect(58, position_x, 0, static_cast<unsigned char>(facing), -1);
        rotation_z = 0;
        return;

    case 145:
        velocity_x = -10.0f;
        velocity_y = 14.0f;
        acceleration_y = 0.5f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case 214:
        reset_transform();
        velocity_x = 0;
        velocity_y = 0;
        work_short_3 = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 115.0f;
        work_float_0 = 10.0f;
        work_float_4 = 0;
        return;

    case 300:
        if (frame_timer == 0 && frame_index == 0) {
            if (carry_dash_momentum == 0) {
                zero_velocity_acceleration();
            }
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (carry_dash_momentum != 0) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0) {
                velocity_x = 0;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
        }
        if (frame_timer == 0 && frame_index == 3) {
            dispatch_indexed_event_member(27);
            carry_dash_momentum = 0;
        }
        return;

    case 301:
    case 303:
    case 320:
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
        velocity_y = 0;
        acceleration_y = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_flag_0 = 1;
        return;

    case 305:
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case 306:
    case 307:
    case 309:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 308:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 310:
        velocity_x = 15.0f;
        work_short_0 = 0;
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        center_x = 0;
        attack_state.remaining_hits = 3;
        center_y = 105.0f;
        return;

    case 321:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 322:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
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
    case 410:
    case 411:
    case 412:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 402:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_float_1 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 404:
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 406:
        work_float_1 = 0;
        acceleration_y = 0;
        velocity_x *= 0.1f;
        velocity_y *= 0.1f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 408:
    case 418:
        velocity_x = 12.5f;
        velocity_y = 0;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 414:
    case 415:
    case 416:
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 500:
    case 501:
    case 502:
    case 503:
        attack_state.skill_index = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 505:
    case 506:
        attack_state.skill_index = 4;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 510:
    case 511:
        attack_state.skill_index = 8;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 520:
    case 521:
        attack_state.skill_index = 1;
        work_short_0 = 0;
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        if (current_action == 520 && skill_levels[1] >= 4) {
            melee_invulnerable_time = 2;
        }
        return;

    case 522:
    case 523:
        attack_state.skill_index = 1;
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        return;

    case 525:
    case 526:
        attack_state.skill_index = 5;
        work_short_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case OPEN_CAPTURE_GAP:
    case OPEN_RELEASE_GAP:
    case OPEN_AIR_CAPTURE_GAP:
    case OPEN_AIR_RELEASE_GAP:
        attack_state.skill_index = 2;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case CAST_PAIRED_ORB_B:
    case CAST_PAIRED_ORB_C:
        attack_state.skill_index = 6;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case CAST_AIR_PAIRED_ORB_B:
    case CAST_AIR_PAIRED_ORB_C:
        attack_state.skill_index = 6;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case 560:
    case 561:
        attack_state.skill_index = 3;
        zero_velocity_acceleration();
        work_float_1 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case 562:
    case 563:
        attack_state.skill_index = 3;
        zero_velocity_acceleration();
        work_float_1 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case 565:
        attack_state.skill_index = 7;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 566:
        attack_state.skill_index = 7;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 10;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case 600:
    case 601:
    case 602:
    case 603:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 604:
    case 605:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 606:
    case 656:
        work_float_0 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 607:
    case 740:
    case CAST_STORY_EDGE_BARRAGE:
    case STORY_FINALE:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        return;

    case 615:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        return;

    case 700:
    case 701:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        acceleration_y = 0.25f;
        return;

    case 708:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case 710:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        zero_velocity_acceleration();
        return;

    case 720:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_4 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 721:
        zero_velocity_acceleration();
        work_short_0 = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 10;
        return;

    case CAST_STORY_AMBUSH:
        work_short_0 = 0;
        work_short_4 = 0;
        attack_state.collision_result = 0;
        return;

    case 797: {
        float payload[3];
        zero_velocity_acceleration();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        spawn_owned_object_via_manager(899, 360.0f, 100.0f, static_cast<unsigned char>(facing), -1,
                                       reinterpret_cast<const unsigned *>(payload), 3);
        dispatch_character_wave_handle(1);
        return;
    }

    case 798: {
        float payload[3];
        zero_velocity_acceleration();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        spawn_owned_object_via_manager(899, 920.0f, 100.0f, static_cast<unsigned char>(facing), -1,
                                       reinterpret_cast<const unsigned *>(payload), 3);
        dispatch_character_wave_handle(1);
        return;
    }

    default:
        initialize_common_action_entry();
        return;
    }
}
