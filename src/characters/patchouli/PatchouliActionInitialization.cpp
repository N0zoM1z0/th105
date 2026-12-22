// JP1.06a51D650: complete target-reviewed action initialization.
#include "PatchouliActionInitialization.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"

using namespace th105;

void Patchouli::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.0f;
        return;

    case 197:
        velocity_x = 11.0f;
        return;

    case 198:
        velocity_x = -11.0f;
        return;

    case 214:
        reset_transform();
        velocity_x = 0;
        work_short_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        work_float_0 = 9.0f;
        work_float_4 = 0;
        return;

    case 300:
    case 301:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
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

    case 303:
    case 321:
    case 322:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 304:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 305:
        carry_dash_momentum = 0;
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 306:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        return;

    case 307:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_flag_0 = 1;
        acceleration_y = 0;
        return;

    case 308:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case 309:
        attack_state.remaining_hits = 0;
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
        work_short_0 = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        return;

    case 400:
    case 401:
    case 402:
    case 407:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case 404:
    case 406:
    case 409:
    case 415:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 408:
        velocity_y = 0;
        work_short_0 = 0;
        carry_dash_momentum = 0;
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        acceleration_y = 0;
        return;

    case 410:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case 411:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case 412:
        attack_state.collision_result = th105::CollisionHitConfirm;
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

    case 416:
        attack_state.collision_result = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case 418:
        velocity_x = 8.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case 500:
    case 501:
    case 502:
    case 503:
        work_flag_0 = 1;
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 505:
    case 506:
        attack_state.skill_index = 5;
        work_flag_0 = 1;
        zero_velocity_acceleration();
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
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case 525:
    case 526:
        attack_state.skill_index = 6;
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
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case 542:
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        return;

    case 545:
    case 546:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 560:
    case 561:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case 565:
    case 566:
        attack_state.skill_index = 8;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 567:
    case 568:
        attack_state.skill_index = 8;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case 580:
    case 581:
        attack_state.skill_index = 4;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case 585:
    case 586:
        attack_state.skill_index = 10;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case 600:
    case 604:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 601:
    case 651:
        work_short_0 = 0;
        work_float_0 = 10.0f;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case 602:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 99;
        zero_velocity_acceleration();
        return;

    case 603:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case CAST_ELEMENT_ORBS:
    case 606:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case 607:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        return;

    case 610:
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

    case FIGHTER_USE_SKILL_CARD: {
        emit_effect(71, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_4 = hand[0].record_id;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        const int card = work_short_4;
        switch (card) {
        case 100:
            if (++learned_skill_levels[0] == 0) {
                learned_skill_levels[0] = 1;
            }
            if (learned_skill_levels[0] >= 5) {
                learned_skill_levels[0] = 4;
            }
            learned_skill_levels[5] = -1;
            learned_skill_levels[10] = -1;
            break;

        case 101:
            if (++learned_skill_levels[1] == 0) {
                learned_skill_levels[1] = 1;
            }
            if (learned_skill_levels[1] >= 5) {
                learned_skill_levels[1] = 4;
            }
            learned_skill_levels[6] = -1;
            learned_skill_levels[11] = -1;
            break;

        case 102:
            if (++learned_skill_levels[2] == 0) {
                learned_skill_levels[2] = 1;
            }
            if (learned_skill_levels[2] >= 5) {
                learned_skill_levels[2] = 4;
            }
            learned_skill_levels[7] = -1;
            learned_skill_levels[12] = -1;
            break;

        case 103:
            if (++learned_skill_levels[3] == 0) {
                learned_skill_levels[3] = 1;
            }
            if (learned_skill_levels[3] >= 5) {
                learned_skill_levels[3] = 4;
            }
            learned_skill_levels[8] = -1;
            learned_skill_levels[13] = -1;
            break;

        case 104:
            if (++learned_skill_levels[4] == 0) {
                learned_skill_levels[4] = 1;
            }
            if (learned_skill_levels[4] >= 5) {
                learned_skill_levels[4] = 4;
            }
            learned_skill_levels[14] = -1;
            learned_skill_levels[9] = -1;
            break;

        case 105:
            if (++learned_skill_levels[5] == 0) {
                learned_skill_levels[5] = 1;
            }
            if (learned_skill_levels[5] >= 5) {
                learned_skill_levels[5] = 4;
            }
            learned_skill_levels[0] = -1;
            learned_skill_levels[10] = -1;
            break;

        case 106:
            if (++learned_skill_levels[6] == 0) {
                learned_skill_levels[6] = 1;
            }
            if (learned_skill_levels[6] >= 5) {
                learned_skill_levels[6] = 4;
            }
            learned_skill_levels[1] = -1;
            learned_skill_levels[11] = -1;
            break;

        case 107:
            if (++learned_skill_levels[7] == 0) {
                learned_skill_levels[7] = 1;
            }
            if (learned_skill_levels[7] >= 5) {
                learned_skill_levels[7] = 4;
            }
            learned_skill_levels[2] = -1;
            learned_skill_levels[12] = -1;
            break;

        case 108:
            if (++learned_skill_levels[8] == 0) {
                learned_skill_levels[8] = 1;
            }
            if (learned_skill_levels[8] >= 5) {
                learned_skill_levels[8] = 4;
            }
            learned_skill_levels[3] = -1;
            learned_skill_levels[13] = -1;
            break;

        case 109:
            if (++learned_skill_levels[9] == 0) {
                learned_skill_levels[9] = 1;
            }
            if (learned_skill_levels[9] >= 5) {
                learned_skill_levels[9] = 4;
            }
            learned_skill_levels[4] = -1;
            learned_skill_levels[14] = -1;
            break;

        case 110:
            if (++learned_skill_levels[10] == 0) {
                learned_skill_levels[10] = 1;
            }
            if (learned_skill_levels[10] >= 5) {
                learned_skill_levels[10] = 4;
            }
            learned_skill_levels[0] = -1;
            learned_skill_levels[5] = -1;
            break;

        case 111:
            if (++learned_skill_levels[11] == 0) {
                learned_skill_levels[11] = 1;
            }
            if (learned_skill_levels[11] >= 5) {
                learned_skill_levels[11] = 4;
            }
            learned_skill_levels[1] = -1;
            learned_skill_levels[6] = -1;
            break;

        case 112:
            if (++learned_skill_levels[12] == 0) {
                learned_skill_levels[12] = 1;
            }
            if (learned_skill_levels[12] >= 5) {
                learned_skill_levels[12] = 4;
            }
            learned_skill_levels[2] = -1;
            learned_skill_levels[7] = -1;
            break;

        case 113:
            if (++learned_skill_levels[13] == 0) {
                learned_skill_levels[13] = 1;
            }
            if (learned_skill_levels[13] >= 5) {
                learned_skill_levels[13] = 4;
            }
            learned_skill_levels[3] = -1;
            learned_skill_levels[8] = -1;
            break;

        case 114:
            if (++learned_skill_levels[14] == 0) {
                learned_skill_levels[14] = 1;
            }
            if (learned_skill_levels[14] >= 5) {
                learned_skill_levels[14] = 4;
            }
            learned_skill_levels[4] = -1;
            learned_skill_levels[9] = -1;
            break;
        }
        emit_effect(skill_card_activation_effect(card), position_x, position_y, 1, 1);
        dispatch_indexed_sequence_window(0, 1, 60);
        return;
    }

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
        zero_velocity_acceleration();
        work_float_1 = 0;
        return;

    case 720: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_velocity_acceleration();
        }
        return;
    }

    case 721: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_velocity_acceleration();
        }
        return;
    }

    case 730:
        zero_velocity_acceleration();
        story_spell_result_eligible = 1;
        set_story_card_banner(-1);
        publish_texture_state(2, -1);
        restore_health_to_max();
        control_step = 0;
        control_phase = 1;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
        dispatch_indexed_event_member(23);
        return;

    case 797:
        zero_velocity_acceleration();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    case 798:
        zero_velocity_acceleration();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
