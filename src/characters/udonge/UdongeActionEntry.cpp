#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

// JP1.06a 0x005D0E60 Udonge action entry: one switch; the 404 and 650 epilogue scheduling remains nonexact.
// Evidence and finite controls: docs/UDONGE_ACTION_ENTRY_2026_10_24.md.
namespace th105 {
#define FIELD(type,o) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this)+(o)))
#define F(o) FIELD(float,o)
#define S(o) FIELD(short,o)
#define B(o) FIELD(unsigned char,o)
#define C(o) FIELD(signed char,o)
#define I(o) FIELD(int,o)
} // namespace th105

void Udonge::finalize_action()
{
    float payload[3];
        switch (current_action) {
        case FighterWalkForward: velocity_x=4.0f; return;
        case FighterWalkBackward: velocity_x=-4.0f; return;
        case 50:
        case 57:
        case 63:
            velocity_x = -15.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 51:
            velocity_x = -20.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 53: work_short_0=0; work_short_1=0;
        case 52:
            velocity_x = -25.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 54:
        case 60:
        case 66:
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 55:
        case 58:
        case 61:
        case 64:
        case 67:
            velocity_x = -20.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 56:
        case 62:
            velocity_x = -10.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 59:
        case 65:
            work_short_0 = 0;
            work_short_1 = 0;
            velocity_x = -25.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 70:
            work_short_0=0; velocity_x=-attack_state.hit_velocity_x; velocity_y=attack_state.hit_velocity_y; acceleration_y=0.8f;
            if (velocity_x>0.0f) work_short_0=1;
            if (velocity_x<0.0f) work_short_0=-1;
            rotation_z=0.0f; reset_action_visual_state(); return;
        case 71:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 0.5f;
            work_short_0 = 7;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 72:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 1.3f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 73: case 88:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 0.8f;
            work_short_0 = 7;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 74: case 75:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 0.8f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 76: {
            advance_secondary_event_effect_cycle();
            int n=5;
            do { emit_effect(201,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1); } while (--n);
            ++work_short_0;
            center_x = static_cast<float>(default_center_x);
            center_y = static_cast<float>(default_center_y);
            attack_state.hit_stop = 5;
            emit_effect(38,position_x-facing*50,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
            emit_effect(59,position_x-facing*50,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
            velocity_x=0.0f; velocity_y=0.0f; acceleration_y=0.0f;
            publish_battle_layout_scalar(2.0f); dispatch_indexed_event_member(22); rotation_z=0.0f; reset_action_visual_state(); return;
        }
        case 77:
            velocity_x=-attack_state.hit_velocity_x; velocity_y=attack_state.hit_velocity_y; acceleration_y=0.8f;
            center_x = static_cast<float>(default_center_x);
            center_y = static_cast<float>(default_center_y);
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case 78: {
            advance_secondary_event_effect_cycle();
            int n=5;
            do { emit_effect(201,position_x,position_y,static_cast<unsigned char>(facing),1); } while (--n);
            ++work_short_0; velocity_x=0.0f; velocity_y=0.0f; acceleration_y=0.0f;
            publish_battle_layout_scalar(4.0f); dispatch_indexed_event_member(22);
            emit_effect(38,position_x-facing*50,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
            emit_effect(59,position_x-facing*50,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
            rotation_z=0.0f; reset_action_visual_state(); return;
        }
        case 89: {
            advance_secondary_event_effect_cycle(); emit_effect(58,position_x,0.0f,static_cast<unsigned char>(facing),-1);
            int n=5;
            do { emit_effect(201,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1); } while (--n);
            rotation_z=0.0f; reset_action_visual_state(); return;
        }
        case 97: {
            advance_secondary_event_effect_cycle(); emit_effect(58,position_x,0.0f,static_cast<unsigned char>(facing),-1);
            int n=5;
            do { emit_effect(201,position_x,position_y,static_cast<unsigned char>(facing),1); } while (--n);
            rotation_z=0.0f; reset_action_visual_state(); return;
        }
        case 98:
            zero_velocity_acceleration(); air_action_count=0; work_short_0=0; reset_action_visual_state(); return;
        case 99:
            zero_velocity_acceleration(); work_float_0=0.0f; work_float_1=0.0f; work_float_2=0.0f;
            air_action_count=0; work_float_3=0.0f; work_short_0=0; work_short_1=0; work_float_4=0.0f;
            work_short_2=0; work_short_3=0; work_short_4=0; return;
        case 140:
            velocity_x=-11.0f; work_short_0=0; velocity_y=0.0f; rotation_z=0.0f; reset_action_visual_state(); return;
        case 143: case 144:
            velocity_x=-12.0f; work_short_0=0; velocity_y=0.0f; rotation_z=0.0f; reset_action_visual_state(); return;
        case 145:
            velocity_x=-10.0f; velocity_y=14.0f; acceleration_y=0.5f; rotation_z=0.0f; reset_action_visual_state(); return;
        case 149:
            velocity_x=-10.0f; velocity_y=14.0f; acceleration_y=0.5f; reset_action_visual_state(); return;
        case 214:
            velocity_x=0.0f; work_short_3=0; velocity_y=0.0f; acceleration_y=0.6f;
            center_x=0.0f; center_y=95.0f; work_float_0=9.0f; work_float_4=0.0f; return;
        case 300: case 301:
            if (!static_cast<unsigned char>(carry_dash_momentum))
                zero_velocity_acceleration();
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            return;
        case 302:
            if (!static_cast<unsigned char>(carry_dash_momentum))
                zero_velocity_acceleration();
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 303: case 321: case 322:
            if (!static_cast<unsigned char>(carry_dash_momentum))
                zero_velocity_acceleration();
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
        case 305: velocity_y=0.0f; velocity_x=12.5f; acceleration_y=0.0f;
        case 320: carry_dash_momentum=0; attack_state.collision_result=0; attack_state.remaining_hits=1; return;
        case 306: work_short_0=0; attack_state.collision_result=0; attack_state.remaining_hits=1; return;
        case 307:
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            work_flag_0 = 1;
            velocity_x *= 0.2f;
            velocity_y = 0.2f * velocity_y;
            acceleration_y = 0.0f;
            return;
        case 308: {
            acceleration_y=0.5f;
            payload[0]=velocity_x; payload[1]=velocity_y; payload[2]=5.0f;
            work_flag_0=1; attack_state.remaining_hits=1; attack_state.collision_result=0; opacity=0;
            spawn_owned_object_via_manager(848, position_x, position_y,
                                           static_cast<unsigned char>(facing), 1,
                                           reinterpret_cast<const unsigned *>(payload), 3);
            work_short_0=0; velocity_y=5.5f; return;
        }
        case 309: work_flag_0=1; attack_state.remaining_hits=1; attack_state.collision_result=0; return;
        case 310:
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            work_short_0 = 0;
            attack_state.collision_result = 0;
            acceleration_y = 0.5f;
            attack_state.remaining_hits = 99;
            return;
        case 400:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_flag_0 = 1;
            return;
        case 401: case 402: case 411:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_flag_0 = 1;
            return;
        case 404:
        case 406:
            acceleration_y = 0.0f;
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            velocity_x *= 0.2f;
            work_flag_0 = 1;
            velocity_y = 0.2f * velocity_y;
            return;
        case 408:
            velocity_x = 17.5f;
            velocity_y = 0.0f;
            carry_dash_momentum = 0;
            work_short_0 = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            return;
        case 409:
            acceleration_y = 0.35f;
            carry_dash_momentum = 0;
            work_short_0 = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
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
        case 412:
            attack_state.collision_result=0; zero_velocity_acceleration(); return;
        case 414: case 415: case 416:
            work_short_0=0; work_short_1=0; work_short_3=0; velocity_x*=0.25f; attack_state.collision_result=th105::CollisionHitConfirm;
            work_flag_0=1; velocity_y=0.25f*velocity_y; acceleration_y=0.0f; return;
        case 418:
            velocity_x=12.0f; attack_state.collision_result=0; carry_dash_momentum=0; attack_state.remaining_hits=1; return;
        case 500:
        case 501:
            attack_state.skill_index = 0;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 505:
        case 506:
            attack_state.skill_index = 4;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 510:
        case 511:
            attack_state.skill_index = 8;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 520:
        case 521:
            attack_state.skill_index = 1;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 525: case 526:
            work_float_0 = 0.0f;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.skill_index = 5;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 527: case 528:
            work_float_0=0.0f; work_short_0=0; acceleration_y=0.0f; work_short_1=0; attack_state.skill_index=5;
            velocity_x*=0.1f; velocity_y=0.1f*velocity_y; attack_state.collision_result=0; carry_dash_momentum=0; work_flag_0=1; return;
        case 529: zero_velocity_acceleration(); carry_dash_momentum=0; return;
        case 530:
        case 531:
            attack_state.skill_index = 9;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 540: case 541:
            attack_state.skill_index = 2;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_flag_0 = 1;
            return;
        case 545: case 546:
            attack_state.skill_index = 6;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_flag_0 = 1;
            return;
        case 550: case 551:
            attack_state.skill_index = 10;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_short_3 = 0;
            work_flag_0 = 1;
            if (skill_levels[10]>=4) { graze_time=2; work_short_3=1; } return;
        case 560: case 561:
            attack_state.skill_index = 3;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_flag_0 = 1;
            return;
        case 565: case 566: case 567: case 568:
            attack_state.skill_index=7; attack_state.collision_result=0; zero_velocity_acceleration(); work_float_0=0.0f;
            work_short_0=0; work_float_1=0.0f; work_flag_0=1; return;
        case 600: case 606: case 607: case 608:
            zero_velocity_acceleration(); attack_state.collision_result=0; carry_dash_momentum=0; return;
        case 602: case 605: case 652: case 655:
            work_short_0=0; work_short_1=0; attack_state.collision_result=th105::CollisionHitConfirm; zero_velocity_acceleration(); return;
        case 603:
            zero_velocity_acceleration(); work_short_0=0; attack_state.collision_result=0; carry_dash_momentum=0; return;
        case 609:
            zero_velocity_acceleration(); attack_state.collision_result=0; carry_dash_momentum=0; work_short_0=0; return;
        case 650:
            acceleration_y = 0.0f;
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            velocity_x *= 0.1f;
            velocity_y = 0.1f * velocity_y;
            return;
        case 700: return;
        case 701: case 702: case 703:
            if (static_cast<unsigned char>(carry_dash_momentum)) return; zero_velocity_acceleration(); return;
        case 704: case 707: zero_velocity_acceleration(); return;
        case 705: velocity_x=6.0f; return;
        case 706: velocity_x=-6.0f; return;
        case 708: velocity_x=0.0f;
        case 709: work_short_0=0; return;
        case 710:
            work_float_0 = 0.0f;
            work_short_0 = 0;
            work_short_1 = 0;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 725:
            attack_state.collision_result=0; zero_velocity_acceleration(); work_short_0=0; work_short_1=0; work_short_2=0; return;
        case 726:
            work_float_0 = 0.0f;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.skill_index = 5;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case 730:
            zero_velocity_acceleration(); work_float_0=0.0f; work_short_0=0; work_short_1=0; work_short_2=0; work_short_3=0; return;
        case 797: case 798:
            zero_velocity_acceleration(); velocity_y=0.0f; opacity=0; work_short_0=0; dispatch_character_wave_handle(9); return;
        default: initialize_common_action_entry(); return;
        }
}

namespace th105 {
#undef I
#undef C
#undef B
#undef S
#undef F
#undef FIELD
}
