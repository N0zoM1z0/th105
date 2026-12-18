// JP1.06a 0x477830, exact.
#include "CommonFighterActionInitialization.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include "characters/CharacterEx.hpp"

namespace th105 {
#define DIR static_cast<unsigned char>(facing)
void CharacterEx::initialize_common_action_entry()
{
    switch (current_action) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (landing_slide == 0)
            zero_velocity_acceleration();
        return;

    case 6:
        if ((primary_command_flags&4) || (input_d>0 && input_vertical < 0 && input_horizontal == 0)) {
            set_action(208);
            return;
        }
        if (landing_slide == 0)
            zero_velocity_acceleration();
        acceleration_y = 0;
        return;

    case 7:
        if ((primary_command_flags&16) || (input_d>0 && input_vertical < 0 && facing*input_horizontal>0))
            set_action(209);
        else {
            if (landing_slide == 0)
                zero_velocity_acceleration();
            acceleration_y = 0;
        }
        return;

    case 8:
        if ((primary_command_flags&8) || (input_d>0 && input_vertical < 0 && facing*input_horizontal < 0))
            set_action(210);
        else {
            if (landing_slide == 0)
                zero_velocity_acceleration();
            acceleration_y = 0;
        }
        return;

    case 10:
        dispatch_indexed_event_member(30);
        zero_velocity_acceleration();
        return;

    case 50:
    case 57:
    case 63:
        velocity_x = -15.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case 51:
        velocity_x = -20.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case 53:
        work_short_0 = 0;
        work_short_1 = 0;
        // The raw case53 prefix falls into the separate case52 literal load.

    case 52:
        velocity_x = -25.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case 54:
    case 60:
    case 66:
        velocity_x = 0;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case 55:
    case 58:
    case 61:
    case 64:
    case 67:
        velocity_x = -20.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case 56:
    case 62:
        velocity_x = -10.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case 59:
    case 65:
        work_short_0 = 0;
        work_short_1 = 0;
        velocity_x = -25.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case 70:
        work_short_0 = 0;
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        if (velocity_x>0)
            work_short_0 = 1;
        if (velocity_x < 0)
            work_short_0 = -1;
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
        for (int i = 0; i < 5; ++i)
            emit_fighter_effect_433cc0(201, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        ++work_short_0;
        center_x = default_center_x;
        center_y = default_center_y;
        attack_state.hit_stop = 5;
        emit_fighter_effect_433cc0(38, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), DIR, 1);
        emit_fighter_effect_433cc0(59, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), DIR, 1);
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(2.0f);
        dispatch_indexed_event_member(22);
        rotation_z = 0;
        return;

    case 77:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        center_x = default_center_x;
        center_y = default_center_y;
        rotation_z = 0;
        return;

    case 78:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i)
            emit_fighter_effect_433cc0(201, position_x, position_y, DIR, 1);
        ++work_short_0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(4.0f);
        dispatch_indexed_event_member(22);
        emit_fighter_effect_433cc0(38, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), DIR, 1);
        emit_fighter_effect_433cc0(59, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), DIR, 1);
        rotation_z = 0;
        return;

    case 89:
        advance_secondary_event_effect_cycle();
        emit_fighter_effect_433cc0(58, position_x, position_y, DIR, -1);
        for (int i = 0; i < 5; ++i)
            emit_fighter_effect_433cc0(201, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        rotation_z = 0;
        return;

    case 97:
        advance_secondary_event_effect_cycle();
        emit_fighter_effect_433cc0(58, position_x, position_y, DIR, -1);
        for (int i = 0; i < 5; ++i)
            emit_fighter_effect_433cc0(201, position_x, position_y, DIR, 1);
        rotation_z = 0;
        return;

    case 98:
        zero_velocity_acceleration();
        byte_47f = 0;
        work_short_0 = 0;
        return;

    case 99:
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_float_1 = 0;
        work_float_2 = 0;
        byte_47f = 0;
        work_float_3 = 0;
        work_short_0 = 0;
        work_float_4 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case 140:
        velocity_x = -11.0f;
        work_short_0 = 0;
        velocity_y = 0;
        rotation_z = 0;
        return;

    case 143:
    case 144:
        velocity_x = -12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        rotation_z = 0;
        return;

    case 145:
        velocity_x = -10.0f;
        velocity_y = 14.0f;
        acceleration_y = 0.5f;
        rotation_z = 0;
        return;

    case 149:
        velocity_x = -10.0f;
        velocity_y = 14.0f;
        acceleration_y = 0.5f;
        return;

    case 150:
    case 154:
        work_short_0 = 0;
        velocity_x = -6.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 151:
    case 155:
        work_short_0 = 0;
        velocity_x = -10.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 152:
    case 156:
        work_short_0 = 0;
        velocity_x = -13.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 153:
    case 157:
        work_short_0 = 0;
        velocity_x = -14.5f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 158:
        velocity_x = -6.0f;
        work_short_0 = 7;
        velocity_y = 14.0f;
        work_short_1 = 0;
        acceleration_y = 0.75f;
        return;

    case 159:
    case 163:
        work_short_0 = 0;
        velocity_x = -12.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 160:
    case 164:
        work_short_0 = 0;
        velocity_x = -20.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 161:
    case 165:
        work_short_0 = 0;
        velocity_x = -26.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 162:
    case 166:
        work_short_0 = 0;
        velocity_x = -29.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case 167:
        velocity_x = -6.0f;
        work_short_0 = 7;
        velocity_y = 8.0f;
        acceleration_y = 0.75f;
        return;

    case 180:
        zero_velocity_acceleration();
        velocity_x = 8.0f;
        velocity_y = 12.5f;
        acceleration_y = 0.75f;
        emit_fighter_effect_433cc0(61, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        rotation_z = 0;
        return;

    case 181:
        zero_velocity_acceleration();
        velocity_x = -8.0f;
        velocity_y = 12.5f;
        acceleration_y = 0.75f;
        emit_fighter_effect_433cc0(61, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        rotation_z = 0;
        return;

    case 197:
    case 198:
    case 199:
        zero_velocity_acceleration();
        return;

    case 200:
        landing_slide = 1;
        // The target case200 prefix joins the201..203 actual clear/reset tail.

    case 201:
    case 202:
    case 203:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 208:
    case 209:
    case 210:
    case 211:
    case 212:
        if (landing_slide == 0)
            zero_velocity_acceleration();
        acceleration_y = 0;
        return;

    case 220:
    case 221:
    case 222:
        zero_velocity_acceleration();
        emit_fighter_effect_433cc0(69, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        return;

    case 223:
        landing_slide = 1;
        zero_velocity_acceleration();
        emit_fighter_effect_433cc0(69, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 224:
        zero_velocity_acceleration();
        emit_fighter_effect_433cc0(69, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 225:
    case 226:
        zero_velocity_acceleration();
        emit_fighter_effect_433cc0(69, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case 690: {
        emit_fighter_effect_433cc0(71, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        if (hand_count>0) {
            work_short_4 = (*reinterpret_cast<std::deque<FighterSequenceSlot> *>(reinterpret_cast<unsigned char *>(this) + 0x55c))[0].record_id_00;
            attack_state.collision_result = 1;
            zero_velocity_acceleration();
            switch (work_short_4) {
            case 100:
                if (++skill_card_levels[0][0] == 0)
                    skill_card_levels[0][0] = 1;
                if (skill_card_levels[0][0] >= 5)
                    skill_card_levels[0][0] = 4;
                skill_card_levels[1][0] = -1;
                skill_card_levels[2][0] = -1;
                skill_card_levels[3][0] = -1;
                break;

            case 101:
                if (++skill_card_levels[0][1] == 0)
                    skill_card_levels[0][1] = 1;
                if (skill_card_levels[0][1] >= 5)
                    skill_card_levels[0][1] = 4;
                skill_card_levels[1][1] = -1;
                skill_card_levels[2][1] = -1;
                skill_card_levels[3][1] = -1;
                break;

            case 102:
                if (++skill_card_levels[0][2] == 0)
                    skill_card_levels[0][2] = 1;
                if (skill_card_levels[0][2] >= 5)
                    skill_card_levels[0][2] = 4;
                skill_card_levels[1][2] = -1;
                skill_card_levels[2][2] = -1;
                skill_card_levels[3][2] = -1;
                break;

            case 103:
                if (++skill_card_levels[0][3] == 0)
                    skill_card_levels[0][3] = 1;
                if (skill_card_levels[0][3] >= 5)
                    skill_card_levels[0][3] = 4;
                skill_card_levels[1][3] = -1;
                skill_card_levels[2][3] = -1;
                skill_card_levels[3][3] = -1;
                break;

            case 104:
                if (++skill_card_levels[1][0] == 0)
                    skill_card_levels[1][0] = 1;
                if (skill_card_levels[1][0] >= 5)
                    skill_card_levels[1][0] = 4;
                skill_card_levels[0][0] = -1;
                skill_card_levels[2][0] = -1;
                skill_card_levels[3][0] = -1;
                break;

            case 105:
                if (++skill_card_levels[1][1] == 0)
                    skill_card_levels[1][1] = 1;
                if (skill_card_levels[1][1] >= 5)
                    skill_card_levels[1][1] = 4;
                skill_card_levels[0][1] = -1;
                skill_card_levels[2][1] = -1;
                skill_card_levels[3][1] = -1;
                break;

            case 106:
                if (++skill_card_levels[1][2] == 0)
                    skill_card_levels[1][2] = 1;
                if (skill_card_levels[1][2] >= 5)
                    skill_card_levels[1][2] = 4;
                skill_card_levels[0][2] = -1;
                skill_card_levels[2][2] = -1;
                skill_card_levels[3][2] = -1;
                break;

            case 107:
                if (++skill_card_levels[1][3] == 0)
                    skill_card_levels[1][3] = 1;
                if (skill_card_levels[1][3] >= 5)
                    skill_card_levels[1][3] = 4;
                skill_card_levels[0][3] = -1;
                skill_card_levels[2][3] = -1;
                skill_card_levels[3][3] = -1;
                break;

            case 108:
                if (++skill_card_levels[2][0] == 0)
                    skill_card_levels[2][0] = 1;
                if (skill_card_levels[2][0] >= 5)
                    skill_card_levels[2][0] = 4;
                skill_card_levels[0][0] = -1;
                skill_card_levels[1][0] = -1;
                skill_card_levels[3][0] = -1;
                break;

            case 109:
                if (++skill_card_levels[2][1] == 0)
                    skill_card_levels[2][1] = 1;
                if (skill_card_levels[2][1] >= 5)
                    skill_card_levels[2][1] = 4;
                skill_card_levels[0][1] = -1;
                skill_card_levels[1][1] = -1;
                skill_card_levels[3][1] = -1;
                break;

            case 110:
                if (++skill_card_levels[2][2] == 0)
                    skill_card_levels[2][2] = 1;
                if (skill_card_levels[2][2] >= 5)
                    skill_card_levels[2][2] = 4;
                skill_card_levels[0][2] = -1;
                skill_card_levels[1][2] = -1;
                skill_card_levels[3][2] = -1;
                break;

            case 111:
                if (++skill_card_levels[2][3] == 0)
                    skill_card_levels[2][3] = 1;
                if (skill_card_levels[2][3] >= 5)
                    skill_card_levels[2][3] = 4;
                skill_card_levels[0][3] = -1;
                skill_card_levels[1][3] = -1;
                skill_card_levels[3][3] = -1;
                break;

            case 112:
                if (++skill_card_levels[3][0] == 0)
                    skill_card_levels[3][0] = 1;
                if (skill_card_levels[3][0] >= 5)
                    skill_card_levels[3][0] = 4;
                skill_card_levels[0][0] = -1;
                skill_card_levels[1][0] = -1;
                skill_card_levels[2][0] = -1;
                break;

            case 113:
                if (++skill_card_levels[3][1] == 0)
                    skill_card_levels[3][1] = 1;
                if (skill_card_levels[3][1] >= 5)
                    skill_card_levels[3][1] = 4;
                skill_card_levels[0][1] = -1;
                skill_card_levels[1][1] = -1;
                skill_card_levels[2][1] = -1;
                break;

            case 114:
                if (++skill_card_levels[3][2] == 0)
                    skill_card_levels[3][2] = 1;
                if (skill_card_levels[3][2] >= 5)
                    skill_card_levels[3][2] = 4;
                skill_card_levels[0][2] = -1;
                skill_card_levels[1][2] = -1;
                skill_card_levels[2][2] = -1;
                break;

            case 115:
                if (++skill_card_levels[3][3] == 0)
                    skill_card_levels[3][3] = 1;
                if (skill_card_levels[3][3] >= 5)
                    skill_card_levels[3][3] = 4;
                skill_card_levels[0][3] = -1;
                skill_card_levels[1][3] = -1;
                skill_card_levels[2][3] = -1;
                break;
            }
        }
        emit_fighter_effect_433cc0(static_cast<short>(reinterpret_cast<signed char *>(this)[0x5c0 + work_short_4] + 130), position_x, position_y, 1, 1);
        dispatch_indexed_sequence_window(0, 1, 60);
        return;
    }

    case 691:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 1;
        zero_velocity_acceleration();
        return;

    case 692:
        emit_fighter_effect_433cc0(71, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 1;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case 693:
        emit_fighter_effect_433cc0(71, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 1;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case 694:
        emit_fighter_effect_433cc0(71, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 1;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case 695:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case 696:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        landing_slide = 0;
        zero_velocity_acceleration();
        emit_fighter_effect_433cc0(69, position_x, static_cast<float>(position_y + 100.0), DIR, 1);
        pending_time_stop = 15;
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case 700:
        zero_velocity_acceleration();
        acceleration_y = 0;
        attack_state.collision_result = 1;
        return;

    case 701:
    case 702:
    case 703:
        zero_velocity_acceleration();
        acceleration_y = 0;
        return;

    case 704:
        if (acceleration_y == 0.0f)
            acceleration_y = 0.5f;
        return;

    case 705:
        zero_velocity_acceleration();
        velocity_x = motion_x;
        return;

    case 706:
        zero_velocity_acceleration();
        velocity_x = motion_y;
        return;

    case 709:
        dispatch_indexed_event_member(30);
        zero_velocity_acceleration();
        return;

    case 789:
        work_short_4 = 0;
        zero_velocity_acceleration();
        return;

    case 790:
        work_short_0 = 0;
        zero_velocity_acceleration();
        return;

    case 795:
        work_short_0 = 0;
        return;

    case 796:
    case 799:
        work_float_0 = 0;
        zero_velocity_acceleration();
        return;

    default:
        return;
    }
}
#undef DIR
}
