#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/youmu/YoumuActions.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32(void);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);



// Target-pinned Character prefix and sequence slots +8/+0C/+14/+1C.
// The opponent uses the same accessed layout; offsets below are checked by VC8.

} // namespace th105

__forceinline void Youmu::opening_brake(double amount, bool clear_motion)
{
        if (velocity_x > 0.0f) {
            velocity_x = (velocity_x - amount);
            if (velocity_x < 0.0f) {
                if (clear_motion) zero_velocity_acceleration();
                else velocity_x = 0.0f;
                if (clear_motion) carry_dash_momentum = 0;
            }
        }
        // Keep this second independent test after the first possible store/call.
        if (velocity_x < 0.0f) {
            velocity_x = (velocity_x + amount);
            if (velocity_x > 0.0f) {
                if (clear_motion) zero_velocity_acceleration();
                else velocity_x = 0.0f;
                if (clear_motion) carry_dash_momentum = 0;
            }
        }
    }

__forceinline bool Youmu::sequence_entry(short sequence)
{
        return sequence_time == 0 && frame_timer == 0
        && frame_index == 0 && sequence_index == sequence;
    }

namespace th105 {

extern int g_battle_difficulty;

} // namespace th105

void Youmu::update_action()
{
    short follow_ticks;
    int elapsed_time;
    short current_frame;
    short heading_step;
    int charge_time;
    float ray;
    float sweep;
    float second_ray;
    float second_sweep;
    double next_y;
    float ouka_sen_sen_params[3];
    float keigan_ken_params[3];
    float second_keigan_ken_params[3];
    float second_single_param;
    float single_param;
    float kekka_fuza_zan_params[3];
    float second_kekka_fuza_zan_params[3];
    float gengetsu_zan_params[3];
    float melee_params[3];
    float second_melee_params[3];
    float second_gengetsu_zan_params[3];
    float joubutsu_tokudatsu_zan_params[3];
    float third_melee_params[3];
    float hansha_gekai_zan_b_params[3];
    float second_hansha_gekai_zan_b_params[3];
    float story_soumoku_joubutsu_zan_params[3];
    float gensei_zan_params[3];
    float second_story_soumoku_joubutsu_zan_params[3];
    float fourth_melee_params[3];
    float third_keigan_ken_params[3];
    float meisou_zan_params[3];
    float third_gengetsu_zan_params[3];
    float unlisted_skill_params[3];
    float shinshou_zan_params[4];
    float second_shinshou_zan_params[4];
    float shot_b_params[5];
    float second_shot_b_params[5];
    float third_shot_b_params[5];
    float fourth_shot_b_params[5];
    float fifth_shot_b_params[5];

    default_center_x = 0;
    default_center_y = 90;
    follow_ticks = phantom_follow_opponent_ticks;
    if (follow_ticks >= 1)
        phantom_follow_opponent_ticks = follow_ticks - 1;
    if (phantom_mimic_ticks > 0)
    {
        if (mimic_no_card_gain > 0)
            card_gain_multiplier = 0.0;
        --phantom_mimic_ticks;
        if (attack_state.health <= 0 || attack_state.opponent->attack_state.health <= 0)
            phantom_mimic_ticks = 0;
        if (current_action >= FighterSpellActionFirst)
        {
            if (current_action <= FighterStoryIdle - 1)
            {
                if (current_action == YoumuSpellYuumeiNoKurin || current_action == YoumuSpellYuumeiGumonji)
                {
                    if (!sequence_index)
                        phantom_mimic_ticks = 0;
                }
                else
                {
                    phantom_mimic_ticks = 0;
                }
            }
        }
    }
    else
    {
        mimic_no_card_gain = 0;
    }
    if (attack_state.hit_stop || attack_state.opponent->time_stop) return;
    switch (current_action)
    {
    case FighterStand:
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f) carry_dash_momentum = 0;
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    case FighterCrouchDown:
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) set_action(FighterCrouch);
        return;
    case FighterCrouch:
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    case FighterStandUp:
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) set_action(FighterStand);
        return;
    case FighterWalkForward:
        resolve_stage_surface_landing_transition();
        velocity_x = 4.0;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.0;
        break;
    case FighterNeutralJump:
        if ( !sequence_index )
        {
            resolve_stage_surface_landing_transition();
            if ( !sequence_index && !carry_dash_momentum )
                zero_velocity_acceleration();
        }
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if ( sequence_time || frame_timer || frame_index || sequence_index != 1 )
            return;
        velocity_x = 0.0f;
        velocity_y = 16.0;
        acceleration_y = 0.8f;
        carry_dash_momentum = 0;
        return;
    case FighterForwardJump:
        if ( !sequence_index )
        {
            resolve_stage_surface_landing_transition();
            if ( !sequence_index && !carry_dash_momentum )
                zero_velocity_acceleration();
        }
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if ( sequence_time || frame_timer || frame_index || sequence_index != 1 )
            return;
        velocity_x = 6.5f;
        velocity_y = 16.0;
        acceleration_y = 0.8f;
        carry_dash_momentum = 0;
        return;
    case FighterBackwardJump:
        if ( !sequence_index )
        {
            resolve_stage_surface_landing_transition();
            if ( !sequence_index && !carry_dash_momentum )
                zero_velocity_acceleration();
        }
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if ( sequence_time || frame_timer || frame_index || sequence_index != 1 )
            return;
        velocity_x = -6.5f;
        velocity_y = 16.0;
        acceleration_y = 0.8f;
        carry_dash_momentum = 0;
        return;
    case FighterFall:
        if ( !acceleration_y )
            acceleration_y = 0.60000002;
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        break;
    case FighterLand:
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if ( advance_frame_and_dispatch() )
        {
            if ( !input_vertical )
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;
    case FighterGetUpForward:
        if ( !sequence_index || sequence_index == 3 )
            resolve_stage_surface_landing_transition();
        if ( sequence_index < 3 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(3);
                return;
            }
        }
        if ( !advance_frame_and_dispatch() )
            goto get_up_forward_frame_events;
        if ( fighter_category == FighterCategoryStoryOpponent )
        {
            set_action(FighterStoryIdle);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
            return;
        }
        set_action(FighterStand);
        if ( input_vertical > 0 )
            set_action(FighterCrouchDown);
    get_up_forward_frame_events:
        if ( sequence_index == 3 && frame_index == 2 && !frame_timer )
        {
            if ( position_x > attack_state.opponent->position_x )
                facing = -1;
            if ( position_x < attack_state.opponent->position_x )
                facing = 1;
        }
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 1 )
        {
            return;
        }
        velocity_y = 8.0;
        velocity_x = 13.5f;
        acceleration_y = 0.5;
        return;
    case FighterGetUpBack:
        if ( !sequence_index || sequence_index == 3 )
            resolve_stage_surface_landing_transition();
        if ( sequence_index < 3 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(3);
                return;
            }
        }
        if ( !advance_frame_and_dispatch() )
            goto get_up_back_frame_events;
        if ( fighter_category == FighterCategoryStoryOpponent )
        {
            set_action(FighterStoryIdle);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
            return;
        }
        else
        {
            set_action(FighterStand);
            if ( input_vertical > 0 )
                set_action(FighterCrouchDown);
        get_up_back_frame_events:
            if ( sequence_index == 3 && frame_index == 2 && !frame_timer )
            {
                if ( position_x > attack_state.opponent->position_x )
                    facing = -1;
                if ( position_x < attack_state.opponent->position_x )
                    facing = 1;
            }
            if ( sequence_entry(1) )
            {
                velocity_y = 8.0;
                velocity_x = -13.5f;
                acceleration_y = 0.5;
            }
        }
        return;
    case FighterGetUp:
        resolve_stage_surface_landing_transition();
        if ( !advance_frame_and_dispatch() )
            goto get_up_frame_events;
        if ( fighter_category == FighterCategoryStoryOpponent )
        {
            set_action(FighterStoryIdle);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
        }
        else
        {
            set_action(FighterStand);
            if ( input_vertical > 0 )
                set_action(FighterCrouchDown);
        get_up_frame_events:
            if ( !sequence_index && frame_index == 6 && !frame_timer )
            {
                if ( position_x > attack_state.opponent->position_x )
                    facing = -1;
                if ( position_x < attack_state.opponent->position_x )
                    facing = 1;
            }
        }
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        configure_render_history(3, 4, 16776960);
        advance_frame_and_dispatch();
        if ( sequence_index != 1 )
            goto guard_or_recovery_end_dash_events;
        if ( !(sequence_time % 5) )
        {
            emit_effect(
                CommonEffectDashLineAlternate,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                facing,
                1);
        }
        if ( input_vertical < 0 )
        {
            if ( input_horizontal * facing > 0 )
                set_action(FighterDashHighJumpForward);
            else
                set_action(FighterDashHighJump);
            return;
        }
        ++work_short_0;
        if ((input_horizontal * facing <= 0 && work_short_0 > 5) || work_short_0 > 60)
        {
            set_action(FighterGroundDashForwardBrake);
            return;
        }
    guard_or_recovery_end_dash_events:
        if ( sequence_entry(1) )
        {
            velocity_x = 15.0;
            emit_effect(CommonEffectDashRing, position_x + 30 * facing, position_y + 80.0, facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
    case FighterGroundDashBack:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x + 1.75;
        if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        if ( !(sequence_time % 5) )
        {
            emit_effect(CommonEffectDashLineAlternate,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 100U),
                (float)(mt19937_next_u32() % 200U) + position_y,
                (unsigned char)-facing, 1);
        }
        if ( advance_frame_and_dispatch() )
        {
            set_action(FighterStand);
            velocity_x = 0.0;
            return;
        }
        if ( !frame_timer && frame_index == 1 )
        {
            velocity_x = -25.0;
            emit_effect(CommonEffectDashRing, position_x, (position_y + 80.0), (unsigned char)-facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, (position_y + 80.0), (unsigned char)-facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
    case FighterAirDashForward:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ( (sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5) )
        {
            emit_effect(
                CommonEffectDashLineAlternate,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                facing,
                1);
        }
        advance_frame_and_dispatch();
        if ( !sequence_index && !frame_timer && frame_index == 1 )
        {
            velocity_x = 10.0;
            velocity_y = 5.0;
            acceleration_y = 0.5;
            emit_effect(CommonEffectDashRing, position_x + 80 * facing, position_y + 110.0, facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        if ( sequence_entry(2) )
        {
            face_opponent_and_flip_horizontal_velocity();
        }
        return;
    case FighterAirDashBack:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ( sequence_index < 3 && !(sequence_time % 5) )
        {
            emit_effect(
                CommonEffectDashLineAlternate,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                (unsigned char)-facing,
                1);
        }
        advance_frame_and_dispatch();
        if ( !sequence_time )
        {
            if ( !frame_timer && !frame_index && sequence_index == 1 )
            {
                velocity_x = -10.0;
                velocity_y = 5.0;
                acceleration_y = 0.5;
                emit_effect(CommonEffectDashRing, position_x, (position_y + 120.0), (unsigned char)-facing, 1);
                emit_effect(CommonEffectDashBurst, position_x, (position_y + 120.0), (unsigned char)-facing, 1);
                dispatch_indexed_event_member(SystemSoundDash);
            }
            if ( sequence_entry(2) )
            {
                face_opponent_and_flip_horizontal_velocity();
            }
        }
        return;
    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.75;
        if ( velocity_x < 0.0 )
        {
            velocity_x = 0.0;
            carry_dash_momentum = 0;
        }
        if ( advance_frame_and_dispatch() )
        {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    case FighterHighJumpNeutral:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)is_y_at_or_below_stage_surface(this) || velocity_y > 0.0 )
            graze_time = 2;
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( velocity_y < -20.0 )
                velocity_y = -20.0;
        }
        if ( sequence_index == 1 && velocity_y < 4.0 )
            select_sequence(2);
        advance_frame_and_dispatch();
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 1 )
        {
            return;
        }
        velocity_x = 0.0f;
        velocity_y = 23.0f;
        acceleration_y = 0.75f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterHighJumpForward:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)is_y_at_or_below_stage_surface(this) || velocity_y > 0.0 )
            graze_time = 2;
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( velocity_y < -20.0 )
                velocity_y = -20.0;
        }
        if ( sequence_index == 1 && velocity_y < 4.0 )
            select_sequence(2);
        advance_frame_and_dispatch();
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 1 )
        {
            return;
        }
        velocity_x = 11.0f;
        velocity_y = 17.5f;
        acceleration_y = 0.8f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    case FighterHighJumpBack:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)is_y_at_or_below_stage_surface(this) || velocity_y > 0.0 )
            graze_time = 2;
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( velocity_y < -20.0 )
                velocity_y = -20.0;
        }
        if ( sequence_index == 1 && velocity_y < 4.0 )
            select_sequence(2);
        advance_frame_and_dispatch();
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 1 )
        {
            return;
        }
        velocity_x = -11.0f;
        {
            velocity_y = 17.5f;
            acceleration_y = 0.8f;
            {
                carry_dash_momentum = 0;
                emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
                return;
            }
        }
    case FighterDashHighJump:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)is_y_at_or_below_stage_surface(this) || velocity_y > 0.0 )
            graze_time = 2;
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( velocity_y < -20.0 )
                velocity_y = -20.0;
        }
        if ( sequence_index == 1 && velocity_y < 4.0 )
            select_sequence(2);
        advance_frame_and_dispatch();
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 1 )
        {
            return;
        }
        velocity_x = 3.0f;
        {
            velocity_y = 23.0f;
            acceleration_y = 0.75f;
            {
                carry_dash_momentum = 0;
                emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
                return;
            }
        }
    case FighterDashHighJumpForward:
    case FighterBorderEscapeJumpForward:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)is_y_at_or_below_stage_surface(this) || velocity_y > 0.0 )
            graze_time = 2;
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( velocity_y < -20.0 )
                velocity_y = -20.0;
        }
        if ( sequence_index == 1 && velocity_y < 4.0 )
            select_sequence(2);
        advance_frame_and_dispatch();
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 1 )
        {
            return;
        }
        velocity_x = 11.0f;
        velocity_y = 17.5f;
        acceleration_y = 0.8f;
        {
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
            return;
        }
    case FighterFlight: {
            if (advance_frame_and_dispatch()) { set_action(FighterFall); return; }
            if (!sequence_time) {
                if (!frame_timer && !frame_index && sequence_index == 1)
                    dispatch_indexed_event_member(SystemSoundDash);
                if (sequence_entry(6)) {
                    set_action(FighterFall); return;
                }
            }
            if (input_vertical > 0) {
                if (facing * input_horizontal > 0) work_short_1 = -45;
                else if (facing * input_horizontal < 0) work_short_1 = -135;
                else work_short_1 = -90;
            } else if (input_vertical < 0) {
                if (facing * input_horizontal > 0) work_short_1 = 45;
                else if (facing * input_horizontal < 0) work_short_1 = 135;
                else work_short_1 = 90;
            } else {
                if (facing * input_horizontal > 0) work_short_1 = 0;
                else if (facing * input_horizontal < 0) work_short_1 = 180;
            }
            if (sequence_index == 5 || sequence_index == 6)
                velocity_y -= acceleration_y;
            if (sequence_index > 0 && sequence_index < 5) {
                ++work_short_3;
                work_short_2 = (work_short_1 - (static_cast<int>(work_float_1)));
                if (work_short_2 > 180) work_short_2 -= 360;
                if (work_short_2 < -180) work_short_2 += 360;
                if (work_short_2 > 0) {
                    if (weather == WEATHER_SUNNY) work_float_1 = (work_float_1 + 1.0);
                    else work_float_1 = (work_float_1 + 0.25);
                }
                if (work_short_2 < 0) {
                    if (weather == WEATHER_SUNNY) work_float_1 = (work_float_1 - 1.0);
                    else work_float_1 = (work_float_1 - 0.25);
                }
                velocity_x = lookup_orientation_cosine_quantized_abs(work_float_1) * work_float_0;
                velocity_y = lookup_orientation_sine_quantized_abs(work_float_1) * work_float_0;
                if (position_y > 680.0 && velocity_y > 0.0) velocity_y = 0.0f;
                if (weather == WEATHER_SUNNY) consume_spirit(6, 1);
                else consume_spirit(12, 1);
                rotation_z = -work_float_1;
                if (velocity_x < 0.0) rotation_z = 180.0 - work_float_1;
                if (velocity_x < 0.0 && sequence_index == 1) select_sequence(3);
                if (velocity_x >= 0.0 && sequence_index == 3) select_sequence(1);
                if (velocity_x < 0.0 && sequence_index == 2) select_sequence(4);
                if (velocity_x >= 0.0 && sequence_index == 4) select_sequence(2);
                if (sequence_time % 5 == 1) {
                    emit_effect(CommonEffectDashRing,
                        lookup_orientation_cosine_quantized_abs(work_float_1) * 100.0 * facing + position_x,
                        lookup_orientation_sine_quantized_abs(work_float_1) * 100.0 + position_y + 100.0,
                        facing, 1);
                }
                if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                    if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                        reset_transform();
                        if (sequence_index == 1 || sequence_index == 2) {
                            if (facing == 1) {
                                if (position_x > attack_state.opponent->position_x) {
                                    facing = -1;
                                    velocity_x = -velocity_x;
                                    select_sequence(6);
                                } else select_sequence(5);
                            } else {
                                if (position_x < attack_state.opponent->position_x) {
                                    facing = -facing;
                                    velocity_x = -velocity_x;
                                    select_sequence(6);
                                } else select_sequence(5);
                            }
                        }
                        if (sequence_index == 3 || sequence_index == 4) {
                            if (facing == 1) {
                                if (position_x > attack_state.opponent->position_x) {
                                    facing = -1;
                                    velocity_x = -velocity_x;
                                    select_sequence(5);
                                } else select_sequence(6);
                                return;
                            }
                            if (position_x < attack_state.opponent->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(5);
                            } else select_sequence(6);
                        }
                        return;
                    }
                }
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                acceleration_y = 0.0f;
                velocity_y = 0.0f;
                if (sequence_index < 5) {
                    reset_transform();
                    set_action(FighterFlightLanding);
                } else {
                    set_action(FighterLand);
                    zero_velocity_acceleration();
                }
            }
            return;
        }
    case FighterFlightLanding:
        resolve_stage_surface_landing_transition();
        if ( velocity_x > 0.0 )
        {
            velocity_x = velocity_x - 0.75;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( velocity_x < 0.0 )
        {
            velocity_x = velocity_x + 0.75;
            if ( velocity_x > 0.0 )
                velocity_x = 0.0;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        return;
    case FighterBorderEscapeJump:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( (unsigned char)is_y_at_or_below_stage_surface(this) || velocity_y > 0.0 )
            graze_time = 2;
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( velocity_y < -20.0 )
                velocity_y = -20.0;
        }
        if ( sequence_index == 1 && velocity_y < 4.0 )
            select_sequence(2);
        advance_frame_and_dispatch();
        if ( sequence_entry(1) )
        {
            velocity_x = 0.0;
            velocity_y = 23.0;
            acceleration_y = 0.75;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterBorderEscapeJumpBack:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)is_y_at_or_below_stage_surface(this) || velocity_y > 0.0 )
            graze_time = 2;
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( velocity_y < -20.0 )
                velocity_y = -20.0;
        }
        if ( sequence_index == 1 && velocity_y < 4.0 )
            select_sequence(2);
        advance_frame_and_dispatch();
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 1 )
        {
            return;
        }
        velocity_x = -11.0f;
        {
            velocity_y = 17.5f;
            acceleration_y = 0.8f;
            {
                carry_dash_momentum = 0;
                emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
                return;
            }
        }
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if ( sequence_index == 1 )
        {
            if ( !(sequence_time % 5) )
            {
                emit_effect(
                    CommonEffectDashLineAlternate,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    facing,
                    1);
            }
            ++work_short_0;
            if ( (input_horizontal * facing <= 0
                && work_short_0 > 15)
                || work_short_0 > 60 )
            {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if ( sequence_entry(1) )
        {
            velocity_x = 7.5;
            emit_effect(CommonEffectDashRing, position_x + 30 * facing, position_y + 80.0, facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
    case FighterGroundBorderEscapeBack:
        if ( !sequence_index || sequence_index == 3 )
        {
            resolve_stage_surface_landing_transition();
        }
        if ( sequence_index == 3 )
        {
            velocity_x = velocity_x + 2.0;
            if ( velocity_x > 0.0 )
                velocity_x = 0.0;
        }
        if ( !(unsigned char)is_y_at_or_below_stage_surface(this) && !(sequence_time % 5) )
        {
            emit_effect(
                CommonEffectDashLineAlternate,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                (unsigned char)-facing,
                1);
        }
        if ( sequence_index < 3
            && (velocity_y = velocity_y - acceleration_y, (unsigned char)has_crossed_stage_surface_while_descending()) )
        {
            velocity_y = 0.0;
            acceleration_y = 0.0;
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
        }
        else if ( advance_frame_and_dispatch() )
        {
            set_action(FighterStand);
            velocity_x = 0.0;
        }
        else if ( sequence_entry(1) )
        {
            velocity_x = -15.0;
            velocity_y = 5.0;
            acceleration_y = 0.75;
            emit_effect(CommonEffectDashRing, position_x, (position_y + 80.0), (unsigned char)-facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, (position_y + 80.0), (unsigned char)-facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        return;
    case FighterAirBorderEscapeForward:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        else
        {
            if ( (sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5) )
            {
                emit_effect(
                    CommonEffectDashLineAlternate,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    facing,
                    1);
            }
            if ( advance_frame_and_dispatch() )
                set_action(FighterFall);
            if ( !sequence_index && !frame_timer && frame_index == 1 )
            {
                work_short_0 = 0;
                velocity_x = 10.0;
                velocity_y = 5.0;
                acceleration_y = 0.5;
                emit_effect(CommonEffectDashRing, position_x + 80 * facing, position_y + 110.0, facing, 1);
                emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
                dispatch_indexed_event_member(SystemSoundDash);
            }
            if ( sequence_entry(2) )
            {
                face_opponent_and_flip_horizontal_velocity();
            }
        }
        return;
    case FighterAirBorderEscapeBack:
        velocity_y = velocity_y - acceleration_y;
        if ( !(unsigned char)has_crossed_stage_surface_while_descending() )
        {
            if ( sequence_index < 3 && !(sequence_time % 5) )
            {
                emit_effect(
                    CommonEffectDashLineAlternate,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    (unsigned char)-facing,
                    1);
            }
            if ( advance_frame_and_dispatch() )
                set_action(FighterFall);
            if ( !sequence_time )
            {
                if ( !frame_timer && !frame_index && sequence_index == 1 )
                {
                    velocity_x = -10.0;
                    velocity_y = 5.0;
                    acceleration_y = 0.5;
                    emit_effect(CommonEffectDashRing, position_x, (position_y + 120.0), (unsigned char)-facing, 1);
                    emit_effect(CommonEffectDashBurst, position_x, (position_y + 120.0), (unsigned char)-facing, 1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                if ( sequence_entry(2) )
                {
                    face_opponent_and_flip_horizontal_velocity();
                }
            }
            return;
        }
        else
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_directional_high_jump(0) )
        {
            if ( carry_dash_momentum )
            {
                velocity_x = velocity_x - 0.5;
                if ( velocity_x < 0.0 )
                {
                    velocity_x = 0.0;
                    carry_dash_momentum = 0;
                }
            }
            if ( advance_frame_and_dispatch() )
                set_action(FighterStand);
            if ( !frame_timer && frame_index == 2 )
            {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                carry_dash_momentum = 0;
            }
        }
        return;

    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(0) )
            return;
        if ( carry_dash_momentum )
        {
            velocity_x = velocity_x - 0.5;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        else
        {
        }
        if ( frame_index >= 4 )
        {
            velocity_x = velocity_x - 1.5;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !frame_timer && frame_index == 4 )
            velocity_x = 5.0;
        if ( !frame_timer && frame_index == 3 )
        {
            velocity_x = 10.0;
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        if ( frame_index <= 3 )
            return;
        velocity_x = velocity_x - 1.0;
        if ( velocity_x < 0.0 )
            velocity_x = 0.0;
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(1) )
            return;
        if ( !input_a )
            work_flag_0 = 0;
        if ( carry_dash_momentum )
        {
            velocity_x = velocity_x - 0.5;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch()) { set_action(FighterStand); return; }
        if (sequence_entry(1)) { set_action(FighterStand); return; }
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 4 )
            {
                if ( work_flag_0 == 1 )
                {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, position_x + 70 * facing, position_y + 106.0, facing, 1);
                }
                else
                {
                    velocity_x = 20.0;
                    carry_dash_momentum = 0;
                }
            }
            if ( !frame_timer && frame_index == 5 )
            {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                third_melee_params[0] = 0.0;
                third_melee_params[1] = 0.0;
                third_melee_params[2] = 0.0;
                spawn_owned_object_via_manager(YoumuObjectMelee,
                    position_x,
                    position_y,
                    facing,
                    1,
                    third_melee_params,
                    3);
            }
            if ( frame_index >= 5 )
            {
                velocity_x = velocity_x - 2.0;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
        }
        if ( sequence_index != 1 )
            return;
        if ( !frame_timer && frame_index == 2 )
        {
            velocity_x = 30.0;
            carry_dash_momentum = 0;
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            melee_params[0] = 0.0;
            melee_params[1] = 0.0;
            melee_params[2] = 0.0;
            spawn_owned_object_via_manager(YoumuObjectMelee,
                position_x,
                position_y,
                facing,
                1,
                melee_params,
                3);
        }
        if ( frame_index >= 2 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_directional_high_jump(0) )
        {
            if ( (signed char)carry_dash_momentum > 0 )
            {
                velocity_x = velocity_x - 0.6000000238418579;
                if ( velocity_x < 0.0 )
                {
                    velocity_x = 0.0;
                    carry_dash_momentum = 0;
                }
            }
            if ( advance_frame_and_dispatch() )
                set_action(FighterCrouch);
            if ( !frame_timer && frame_index == 1 )
                dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(1) )
            return;
        if ( !input_a )
            work_flag_0 = 0;
        if ( carry_dash_momentum )
        {
            velocity_x = velocity_x - 0.5;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        if ( advance_frame_and_dispatch() )
        {
            set_action(FighterStand);
            return;
        }
        if ( sequence_entry(1) )
        {
            set_action(FighterStand);
            return;
        }
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 5 )
            {
                if ( work_flag_0 == 1 )
                {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, (position_x - 95 * facing), position_y + 118.0, facing, 1);
                }
                else
                {
                    velocity_x = 10.0;
                    carry_dash_momentum = 0;
                }
            }
            if ( !frame_timer && frame_index == 6 )
            {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                fourth_melee_params[0] = 0.0;
                fourth_melee_params[1] = 0.0;
                fourth_melee_params[2] = 1.0;
                spawn_owned_object_via_manager(YoumuObjectMelee,
                    position_x,
                    position_y,
                    facing,
                    1,
                    fourth_melee_params,
                    3);
            }
            if ( frame_index >= 5 )
            {
                velocity_x = velocity_x - 2.0;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
        }
        if ( sequence_index != 1 )
            return;
        if ( !frame_timer && frame_index == 1 )
        {
            velocity_x = 15.0;
            carry_dash_momentum = 0;
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        if ( !frame_timer && frame_index == 2 )
        {
            second_melee_params[0] = 0.0;
            second_melee_params[1] = 0.0;
            second_melee_params[2] = 1.0;
            spawn_owned_object_via_manager(YoumuObjectMelee,
                position_x,
                position_y,
                facing,
                1,
                second_melee_params,
                3);
        }
        if ( frame_index >= 2 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(1) )
            return;
        if ( !sequence_time
            && !frame_timer
            && !frame_index
            && !sequence_index )
        {
            velocity_y = 0.0;
            velocity_x = 12.5;
            acceleration_y = 0.0;
            carry_dash_momentum = 0;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            {
                set_action(FighterStand);
                return;
            }
        }
        if ( sequence_index )
            goto dash_attack_a_decelerate;
        if ( !frame_timer && frame_index == 3 )
            dispatch_indexed_event_member(SystemSoundSwingMedium);
        if ( frame_index < 4 )
        {
        dash_attack_a_decelerate:
            ;
        }
        else
        {
            velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( sequence_index == 1 )
        {
            velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            if ( !frame_timer && frame_index == 4 )
            {
                velocity_x = 20.0;
                dispatch_indexed_event_member(SystemSoundSwingLight);
            }
        }
        return;
    case FighterAirAttackA:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterFall);
        if ( !frame_timer && frame_index == 3 )
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
    case FighterAirAttack6A:
        if ( sequence_index == 1 )
        {
            resolve_stage_surface_landing_transition();
            velocity_x = velocity_x - 0.699999988079071;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( sequence_index
            || (velocity_y = velocity_y - acceleration_y, !(unsigned char)has_crossed_stage_surface_while_descending()) )
        {
            if ( advance_frame_and_dispatch() )
                set_action(FighterStand);
            if ( sequence_entry(1) )
            {
                set_action(FighterFall);
            }
            if ( !sequence_index )
            {
                if ( frame_index >= 3 && frame_index <= 5 )
                {
                    set_velocity_polar(15.0, work_float_0);
                    work_float_0 = work_float_0 - 2.5;
                    if ( work_float_0 <= 2.0 )
                        work_float_0 = 2.0;
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 3 )
                    {
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                        work_float_0 = 30.0;
                    }
                    if ( !frame_timer && frame_index == 6 )
                        acceleration_y = 0.40000001;
                }
            }
        }
        else
        {
            select_sequence(1);
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0;
            acceleration_y = 0.0;
            velocity_x = velocity_x * 0.5;
        }
        return;
    case FighterAirAttack2A:
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action(FighterLand);
                {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
            }
        }
        if ( sequence_index == 1 && (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            select_sequence(2);
            {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            velocity_y = -40.0;
            velocity_x = 0.0;
        }
        return;
    case FighterAirAttack8A:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterFall);
        if ( !frame_timer && frame_index == 3 )
        {
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            velocity_y = 16.0;
            velocity_x = 3.0;
            acceleration_y = 0.75;
        }
        if ( sequence_index == 1 && sequence_time >= 15 )
        {
            set_action(FighterFall);
            return;
        }
        return;
    case FighterAirDiveAttack:
        if ( !sequence_time
            && !frame_timer
            && !frame_index
            && !sequence_index )
        {
            velocity_x = 0.0;
            velocity_y = 0.0;
            acceleration_y = 0.5;
            work_short_0 = 0;
            attack_state.remaining_hits = 99;
            attack_state.collision_result = 0;
        }
        if ( attack_state.collision_result )
        {
            if ( (short)++work_short_0 > 5 )
            {
                attack_state.collision_result = 0;
                work_short_0 = 0;
            }
        }
        if ( sequence_index == 1 )
        {
            if ( !sequence_time )
                velocity_x = 17.5;
            if ( !(sequence_time % 8) )
                dispatch_indexed_event_member(SystemSoundSwingLight);
            if ( attack_state.collision_result )
            {
                if ( (short)++work_short_0 > 5 )
                {
                    attack_state.collision_result = 0;
                    work_short_0 = 0;
                }
            }
            if ( sequence_time > 30 )
            {
                next_sequence_block();
                velocity_y = 6.0;
                velocity_x = velocity_x * 0.5;
            }
        }
        if ( sequence_index == 2 )
        {
            velocity_y = velocity_y - acceleration_y;
            next_y = velocity_y + position_y;
            if ( stage_surface_height_at_x(this) >= next_y )
            {
                velocity_y = 0.0;
                position_y = stage_surface_height_at_x(this);
                set_action(FighterFall);
                return;
            }
        }
        if ( advance_frame_and_dispatch() )
        {
            set_action(FighterFall);
            return;
        }
        return;
    case YoumuAttackFar2A:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(0) )
            return;
        if ( (signed char)carry_dash_momentum > 0 )
        {
            velocity_x = velocity_x - 0.6000000238418579;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterCrouch);
        if ( !frame_timer && frame_index == 2 )
        {
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            velocity_x = 10.0;
        }
        if ( frame_index >= 3 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(0) )
            return;
        if ( frame_index > 1 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !frame_timer && frame_index == 2 )
        {
            dispatch_indexed_event_member(SystemSoundSwingMedium);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_directional_high_jump(1) )
        {
            if ( frame_index > 3 )
            {
                velocity_x = velocity_x - 0.5;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( advance_frame_and_dispatch() )
                set_action(FighterStand);
            if ( !frame_timer && frame_index == 3 )
            {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                velocity_x = 7.5;
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_directional_high_jump(1) )
        {
            if ( frame_index > 5 )
            {
                velocity_x = velocity_x - 3.0;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( advance_frame_and_dispatch() )
                set_action(FighterStand);
            if ( !frame_timer )
            {
                if ( frame_index == 5 )
                    velocity_x = 15.0;
                if ( !frame_timer && frame_index == 6 )
                {
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    carry_dash_momentum = 0;
                }
            }
        }
        return;
    case YoumuAttackAAAAA:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(1) )
            return;
        if ( frame_index > 3 )
        {
            velocity_x = velocity_x - 3.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( frame_timer )
            return;
        if ( frame_index == 3 )
            velocity_x = 15.0;
        if ( frame_timer || frame_index != 2 )
            return;
        dispatch_indexed_event_member(SystemSoundSwingHeavy);
        carry_dash_momentum = 0;
        return;
    case FighterShotB:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_time )
            goto shot_b_fire;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action(FighterStand);
            return;
        }
    shot_b_fire:
        if ( !frame_timer && frame_index == 3 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            fourth_shot_b_params[0] = 35.0;
            fourth_shot_b_params[1] = 40.0;
            fourth_shot_b_params[2] = 0.0;
            fourth_shot_b_params[3] = 5.0;
            fourth_shot_b_params[4] = 0.0;
            spawn_owned_object_via_manager(YoumuObjectShotB, (position_x - 80 * facing),
                                           position_y + 210.0, facing, 1, fourth_shot_b_params,
                                           5);
        }
        return;
    case FighterShot6B:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_time )
            goto shot_6b_fire;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action(FighterStand);
            return;
        }
    shot_6b_fire:
        if ( !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            shot_b_params[0] = -35.0;
            shot_b_params[1] = 40.0;
            shot_b_params[2] = 0.0;
            shot_b_params[3] = 5.0;
            shot_b_params[4] = 0.0;
            spawn_owned_object_via_manager(YoumuObjectShotB, (position_x - 150 * facing),
                                           position_y + 25.0, facing, 1, shot_b_params, 5);
        }
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterCrouch);
        if ( sequence_time )
            goto shot_2b_fire;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action(FighterStand);
            return;
        }
    shot_2b_fire:
        if ( !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            second_shot_b_params[0] = -120.0;
            second_shot_b_params[1] = 30.0;
            second_shot_b_params[2] = 0.0;
            second_shot_b_params[3] = 5.0;
            second_shot_b_params[4] = -25.0;
            spawn_owned_object_via_manager(YoumuObjectShotB, position_x + 170 * facing,
                                           position_y + 25.0, facing, 1, second_shot_b_params,
                                           5);
        }
        return;
    case FighterAirShotB:
        if ( sequence_index == 1 )
            resolve_stage_surface_landing_transition();
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                next_sequence_block();
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            {
                set_action(FighterFall);
                return;
            }
        }
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            third_shot_b_params[0] = 70.0;
            third_shot_b_params[1] = 30.0;
            third_shot_b_params[2] = 0.0;
            third_shot_b_params[3] = 5.0;
            third_shot_b_params[4] = 10.0;
            spawn_owned_object_via_manager(YoumuObjectShotB, (position_x - 45 * facing),
                                           position_y + 225.0, facing, 1, third_shot_b_params,
                                           5);
        }
        return;
    case FighterAirShot2B:
        if ( sequence_index == 1 )
            resolve_stage_surface_landing_transition();
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                next_sequence_block();
                air_action_count = 0;
                {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            {
                set_action(FighterFall);
                return;
            }
        }
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            fifth_shot_b_params[0] = 70.0;
            fifth_shot_b_params[1] = 30.0;
            fifth_shot_b_params[2] = 0.0;
            fifth_shot_b_params[3] = 5.0;
            fifth_shot_b_params[4] = 60.0;
            spawn_owned_object_via_manager(YoumuObjectShotB, (position_x - 45 * facing),
                                           position_y + 225.0, facing, 1, fifth_shot_b_params,
                                           5);
        }
        return;
    case FighterDashShotB:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.75;
        if ( velocity_x < 0.0 )
            velocity_x = 0.0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !frame_timer )
        {
            if ( frame_index == 4 )
                velocity_x = 25.5;
            if ( !frame_timer && frame_index == 5 )
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        return;
    case FighterAirShot4B:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if ( !advance_frame_and_dispatch() )
            return;
        set_action(FighterFall);
        return;
    case FighterShotC:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        return;
    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 && sequence_time >= 15 )
        { next_sequence_block(); return; }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_DASH;
            consume_spirit(200, 60);
        }
        return;
    case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_DELAYED_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        return;
    case FighterAirShotC:
        if ( sequence_index == 4 )
            resolve_stage_surface_landing_transition();
        if ( sequence_index < 4 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                select_sequence(4);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( sequence_index < 2 && !input_c )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        elapsed_time = sequence_time;
        if ( elapsed_time || frame_timer || frame_index || sequence_index != 4 )
        {
            if ( sequence_index == 2 && elapsed_time >= 24 )
            {
                next_sequence_block();
                acceleration_y = 0.60000002;
            }
            return;
        }
        {
            set_action(FighterFall);
            return;
        }
    case FighterAirShot6C:
        if ( sequence_index == 3 )
            resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 && sequence_time >= 15 )
        {
            acceleration_y = 0.60000002;
            { next_sequence_block(); return; }
        }
        if ( sequence_index < 3 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                select_sequence(3);
                air_action_count = 0;
                {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
            }
        }
        if ( sequence_index < 2 && !input_c )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_DASH;
            consume_spirit(200, 60);
        }
        if ( sequence_time
            || frame_timer
            || frame_index
            || sequence_index != 3 )
        {
            return;
        }
        {
            set_action(FighterFall);
            return;
        }
    case FighterAirShot2C:
        if ( sequence_index == 4 )
            resolve_stage_surface_landing_transition();
        if ( sequence_index < 4 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                select_sequence(4);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( sequence_index < 2 && !input_c )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_DELAYED_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        elapsed_time = sequence_time;
        if ( !elapsed_time && !frame_timer && !frame_index && sequence_index == 4 )
        {
            set_action(FighterFall);
            return;
        }
        if ( sequence_index == 2 && elapsed_time >= 24 )
        {
            next_sequence_block();
            acceleration_y = 0.60000002;
        }
        return;
    case FighterDashShotC:
        resolve_stage_surface_landing_transition();
        if ( frame_index >= 8 )
        {
            velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !frame_timer && frame_index == 6 )
        dispatch_indexed_event_member(SystemSoundSwingHeavy);
        return;
    case YoumuSkillHanshaGekaiZan:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( frame_timer || frame_index != 3 )
            return;
        single_param = 0.0;
        spawn_owned_object_via_manager(YoumuObjectHanshaGekaiZanA, position_x + 30 * facing,
                                       position_y + 150.0, facing, 1, &single_param, 1);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(3);
        emit_effect(CommonEffectSmokeB,
            position_x,
            position_y,
            facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case YoumuSkillHanshaGekaiZan + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( frame_timer || frame_index != 3 )
            return;
        second_single_param = 0.0;
        spawn_owned_object_via_manager(YoumuObjectHanshaGekaiZanA, position_x + 30 * facing,
                                       (position_y + 150.0), facing, 1, &second_single_param, 1);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(3);
        emit_effect(CommonEffectSmokeB,
            position_x,
            position_y,
            facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case YoumuSkillKekkaFuzaZan:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( frame_timer || frame_index != 6 )
            return;
        kekka_fuza_zan_params[0] = 15.0;
        kekka_fuza_zan_params[1] = 0.0;
        kekka_fuza_zan_params[2] = 0.0;
        if ( skill_levels[4] >= 2 )
            kekka_fuza_zan_params[2] = 3.0;
        spawn_owned_object_via_manager(YoumuObjectKekkaFuzaZan, position_x + 80 * facing, position_y, facing, 1, kekka_fuza_zan_params, 3);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(7);
        emit_effect(CommonEffectSmokeB,
            position_x,
            position_y,
            facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case YoumuSkillKekkaFuzaZan + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( frame_timer || frame_index != 6 )
            return;
        second_kekka_fuza_zan_params[0] = 25.0;
        second_kekka_fuza_zan_params[1] = 0.0;
        second_kekka_fuza_zan_params[2] = 0.0;
        if ( skill_levels[4] >= 2 )
            second_kekka_fuza_zan_params[2] = 3.0;
        spawn_owned_object_via_manager(YoumuObjectKekkaFuzaZan, position_x + 80 * facing,
                                       position_y, facing, 1, second_kekka_fuza_zan_params, 3);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(7);
        emit_effect(CommonEffectSmokeB,
            position_x,
            position_y,
            facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case FighterSkillActionFirst + 10:
    case FighterSkillActionFirst + 11:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if ( sequence_index == 1 || sequence_index == 2 )
        {
            if ( !work_short_0 )
                consume_spirit(200, 120);
            if ( work_short_0 % 4 == 0 )
            {
                dispatch_character_wave_handle(0xDu);
                unlisted_skill_params[0] = 0.0;
                unlisted_skill_params[1] = work_short_0 + 30.0;
                unlisted_skill_params[2] = 0.0;
                spawn_owned_object_via_manager(YoumuObjectUnlistedSkill, position_x + 170 * facing,
                                               position_y + 74.0, facing, 1, unlisted_skill_params, 2);
            }
            ++work_short_0;
        }
        if ( sequence_index == 1 && sequence_time >= 16 || sequence_index == 2 && sequence_time >= 16 )
        { next_sequence_block(); return; }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(4) )
        {
            set_action(FighterStand);
            return;
        }
        return;
    case YoumuSkillGengetsuZan:
        if ( !sequence_index || sequence_index == 3 )
        {
            resolve_stage_surface_landing_transition();
        }
        attack_state.skill_index = 1;
        if ( !input_b )
            work_flag_0 = 0;
        if ( sequence_index == 1 || sequence_index == 2 )
        {
            velocity_x = velocity_x - 0.4000000059604645;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer && frame_index == 3 )
        {
            second_gengetsu_zan_params[0] = 0.0;
            second_gengetsu_zan_params[1] = 0.0;
            second_gengetsu_zan_params[2] = 0.0;
            spawn_owned_object_via_manager(YoumuObjectGengetsuZan,
                position_x,
                position_y,
                facing,
                1,
                second_gengetsu_zan_params,
                3);
        }
        if ( sequence_entry(1) )
        {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(4u);
            velocity_x = 15.0;
            velocity_y = 15.0;
            acceleration_y = 0.75;
            emit_effect(CommonEffectSmokeB,
                position_x,
                position_y,
                facing,
                -1);
        }
        return;
    case YoumuSkillGengetsuZan + SkillStrong:
        if ( !sequence_index || sequence_index == 3 )
        {
            resolve_stage_surface_landing_transition();
        }
        attack_state.skill_index = 1;
        if ( !input_b )
            work_flag_0 = 0;
        if ( sequence_time || frame_timer || frame_index )
            goto gengetsu_zan_strong_slow_down;
        if ( !sequence_index )
        {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 15.0;
            emit_effect(CommonEffectSmokeA, position_x + 200 * facing, position_y, facing, -1);
        gengetsu_zan_strong_slow_down:
            if ( !sequence_index )
            {
                velocity_x = velocity_x - 0.75;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
        }
        if ( sequence_index != 1 && sequence_index != 2 )
            goto gengetsu_zan_strong_frame_events;
        velocity_x = velocity_x - 0.4000000059604645;
        if ( velocity_x < 0.0 )
            velocity_x = 0.0;
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
        }
        else
        {
        gengetsu_zan_strong_frame_events:
            if ( advance_frame_and_dispatch() )
                set_action(FighterStand);
            if ( !sequence_index && !frame_timer )
            {
                if ( frame_index == 3 )
                {
                    dispatch_character_wave_handle(4u);
                    third_gengetsu_zan_params[0] = 0.0;
                    third_gengetsu_zan_params[1] = 0.0;
                    third_gengetsu_zan_params[2] = 1.0;
                    spawn_owned_object_via_manager(YoumuObjectGengetsuZan,
                        position_x,
                        position_y,
                        facing,
                        1,
                        third_gengetsu_zan_params,
                        3);
                }
                if ( !frame_timer && frame_index == 14 )
                {
                    gengetsu_zan_params[0] = 0.0;
                    gengetsu_zan_params[1] = 0.0;
                    gengetsu_zan_params[2] = 0.0;
                    spawn_owned_object_via_manager(YoumuObjectGengetsuZan,
                        position_x,
                        position_y,
                        facing,
                        1,
                        gengetsu_zan_params,
                        3);
                }
            }
            if ( sequence_entry(1) )
            {
                dispatch_character_wave_handle(4u);
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
                pending_pose.mimic_hit_reload = 1;
                velocity_x = 15.0;
                velocity_y = 17.5;
                acceleration_y = 0.75;
                emit_effect(CommonEffectSmokeB,
                    position_x,
                    position_y,
                    facing,
                    -1);
            }
        }
        return;
    case YoumuSkillFushiOriMuken:
        if (!sequence_index || sequence_index == 2 || sequence_index == 3 || sequence_index == 4 ||
            sequence_index == 1 && frame_index >= 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ( !input_b )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
        {
            set_action(FighterStand);
            return;
        }
        if ( sequence_entry(1) )
        {
            set_action(FighterStand);
            return;
        }
        if ( sequence_entry(2) )
        {
            set_action(FighterStand);
            return;
        }
        if ( sequence_entry(3) )
        {
            set_action(FighterStand);
            return;
        }
        if ( sequence_entry(4) )
        {
            set_action(FighterStand);
            return;
        }
        if ( !sequence_index || sequence_index == 2 || sequence_index == 3 || sequence_index == 4 )
        {
            if ( !frame_timer && frame_index == 2 )
            {
                consume_spirit(200, 120);
                charge_card_gauge(25);
                if ( !(unsigned char)is_y_at_or_below_stage_surface(attack_state.opponent) )
                    attack_state.remaining_hits = 0;
            }
            if ( attack_state.collision_result == th105::CollisionHitConfirm )
            {
                next_sequence_block();
                attack_state.opponent->set_action(FighterHeldDazed);
                attack_state.opponent->zero_velocity_acceleration();
                attack_state.opponent->facing = -facing;
                attack_state.opponent->position_x = (position_x + 95 * facing);
                attack_state.opponent->position_y = position_y;
            }
        }
        if ( sequence_index == 1 && !frame_timer )
        {
            if ( frame_index == 1 )
            {
                attack_state.opponent->set_action(FighterHeldDoubledOver);
                attack_state.opponent->position_x = (position_x + 55 * facing);
            }
            if ( !frame_timer )
            {
                if ( frame_index == 2 )
                {
                    attack_state.opponent->position_x = (position_x + 25 * facing);
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 3 )
                    {
                        attack_state.opponent->position_x = (position_x + 20 * facing);
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 4 )
                        {
                            attack_state.opponent->set_action(FighterHeldDazed);
                            attack_state.opponent->position_x = (position_x + 25 * facing);
                        }
                        if ( !frame_timer )
                        {
                            if ( frame_index == 5 )
                            {
                                if ( attack_state.opponent->attack_state.health <= 0 )
                                {
                                    attack_state.opponent->position_x = position_x + 45 * facing;
                                    attack_state.opponent->attack_state.hit_velocity_x = -10.0;
                                    attack_state.opponent->attack_state.hit_velocity_y = 7.5;
                                    attack_state.opponent->set_action(FighterAirHitLaunched);
                                    attack_state.opponent->facing = -facing;
                                }
                                else
                                {
                                    attack_state.opponent->set_action(FighterStandingHitFirst + 3);
                                    attack_state.opponent->position_x = (position_x + 45 * facing);
                                }
                            }
                            if ( !frame_timer && frame_index == 7 && work_flag_0 )
                            {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action(YoumuSkillFushiOriMuken + 4);
                            }
                        }
                    }
                }
            }
        }
        return;
    case YoumuSkillFushiOriMuken + SkillStrong:
        if ( !sequence_index || sequence_index == 1 && frame_index >= 6 )
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ( !input_c )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
        {
            set_action(FighterStand);
            return;
        }

        if ( sequence_entry(1) )
        {
            set_action(FighterStand);
            return;
        }
        if ( sequence_entry(2) )
        {
            set_action(FighterStand);
            return;
        }
        if (sequence_entry(3)) { set_action(FighterStand); return; }
        if (sequence_entry(4)) { set_action(FighterStand); return; }
        if ( !sequence_index || sequence_index == 2 || sequence_index == 3 || sequence_index == 4 )
        {
            if ( !frame_timer && frame_index == 2 )
            {
                consume_spirit(200, 120);
                charge_card_gauge(25);
                if ( !(unsigned char)is_y_at_or_below_stage_surface(attack_state.opponent) )
                    attack_state.remaining_hits = 0;
            }
            if ( attack_state.collision_result == th105::CollisionHitConfirm )
            {
                next_sequence_block();
                attack_state.opponent->set_action(FighterHeldDazed);
                attack_state.opponent->zero_velocity_acceleration();
                attack_state.opponent->facing = -facing;
                attack_state.opponent->position_x = (position_x + 95 * facing);
                attack_state.opponent->position_y = position_y;
            }
        }
        if ( sequence_index == 1 && !frame_timer )
        {
            if ( frame_index == 1 )
            {
                attack_state.opponent->set_action(FighterHeldDoubledOver);
                attack_state.opponent->position_x = (position_x + 55 * facing);
            }
            if ( !frame_timer )
            {
                if ( frame_index == 2 )
                {
                    attack_state.opponent->position_x = (position_x + 25 * facing);
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 3 )
                    {
                        attack_state.opponent->position_x = (position_x + 20 * facing);
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 4 )
                        {
                            // Target keeps the signed facing_value product as an integer FISUB operand.
                            attack_state.opponent->position_x = (position_x - (5 * facing));
                            attack_state.opponent->facing = facing;
                        }
                        if ( !frame_timer )
                        {
                            if ( frame_index == 5 )
                            {
                                if ( attack_state.opponent->attack_state.health <= 0 )
                                {
                                    attack_state.opponent->position_x = position_x - (25 * facing);
                                    attack_state.opponent->attack_state.hit_velocity_x = -10.0;
                                    attack_state.opponent->attack_state.hit_velocity_y = 7.5;
                                    attack_state.opponent->set_action(FighterAirHitLaunched);
                                    attack_state.opponent->facing = facing;
                                }
                                else
                                {
                                    attack_state.opponent->set_action(FighterStandingHitFirst + 3);
                                    attack_state.opponent->position_x = (position_x - (25 * facing));
                                }
                            }
                            if ( !frame_timer && frame_index == 7 && work_flag_0 )
                            {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action(YoumuSkillFushiOriMuken + 4);
                            }
                        }
                    }
                }
            }
        }
        return;
    case YoumuSkillFushiOriMuken + 4:
        if ( !sequence_index || sequence_index == 2 )
        {
            resolve_stage_surface_landing_transition();
        }
        if ( velocity_x > 0.0 )
        {
            velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( sequence_index == 1 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                position_y = stage_surface_height_at_x(this);
                velocity_x = velocity_x * 0.5;
                velocity_y = 0.0;
                { next_sequence_block(); return; }
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_time )
            goto fushi_ori_muken_plus4_frame_events;
        if ( !frame_timer && !frame_index && sequence_index == 1 )
        {
            velocity_x = 25.0;
            velocity_y = 8.5;
            acceleration_y = 0.85000002;
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        if ( sequence_time )
            goto fushi_ori_muken_plus4_frame_events;
        if ( !frame_timer )
        {
            if ( !frame_index && sequence_index == 2 )
            {
                set_action(FighterFall);
                return;
            }
        fushi_ori_muken_plus4_frame_events:
            if ( !frame_timer && frame_index == 4 )
                dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
        return;
    case YoumuSkillKeiganKen:
    case YoumuSkillKeiganKen + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 2 )
            {
                consume_spirit(200, 120);
                charge_card_gauge(30);
                dispatch_character_wave_handle(0xAu);
            }
            if ( attack_state.collision_result == th105::CollisionReversalContact )
            {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                next_sequence_block();
                dispatch_character_wave_handle(0xBu);
                return;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_time || frame_timer || frame_index )
        {
            if ( sequence_index == 1 && !frame_timer )
            {
                if ( frame_index == 10 )
                    velocity_x = 20.0;
                if ( !frame_timer )
                {
                    if ( frame_index == 11 )
                    {
                        velocity_x = 0.0;
                        dispatch_character_wave_handle(0xCu);
                        attack_state.collision_result = 0;
                        attack_state.remaining_hits = 1;
                        pending_pose.mimic_hit_reload = 1;
                    }
                    if ( !frame_timer && frame_index == 12 )
                    {
                        third_keigan_ken_params[0] = 60.0;
                        third_keigan_ken_params[1] = 0.0;
                        third_keigan_ken_params[2] = 0.0;
                        spawn_owned_object_via_manager(YoumuObjectKeiganKen, position_x + 150 * facing,
                                                       position_y + 115.0, facing, 1,
                                                       third_keigan_ken_params, 3);
                    }
                }
            }
            return;
        }
        if ( sequence_index != 1 )
            return;
        {
            set_action(FighterStand);
            return;
        }
    case YoumuSkillShoujiRutenZan: {
            float params[3];
            float second_shouji_ruten_zan_params[3];
            float shouji_ruten_zan_params[3];
            float third_shouji_ruten_zan_params[3];
            if (sequence_index == 0 || sequence_index == 1 ||
                (sequence_index == 2 && frame_index <= 2) || sequence_index == 4)
            resolve_stage_surface_landing_transition();
            attack_state.skill_index = 2;
            if (!input_b) work_flag_0 = 0;
            if (advance_frame_and_dispatch()) set_action(FighterStand);
            if (sequence_entry(1) || sequence_entry(2) || sequence_entry(5)) {
                set_action(FighterStand); return;
            }
            if (sequence_index == 0) {
                if (frame_index >= 6) velocity_x -= 0.5;
                if (velocity_x < 0.0f) velocity_x = 0.0f;
                if (!frame_timer && frame_index == 4) {
                    consume_spirit(200, 120);
                    charge_card_gauge(25);
                    params[0] = 0.0f; params[1] = 0.0f; params[2] = 0.0f;
                    spawn_owned_object_via_manager(YoumuObjectShoujiRutenZan, position_x, position_y, facing, 1, params, 3);
                    velocity_x = 12.5f;
                    emit_effect(CommonEffectSmokeA,
                        (100 * facing) + position_x, position_y, facing, -1);
                    dispatch_character_wave_handle(5);
                }
            }
            if (sequence_index == 1) {
                if (frame_index >= 3) velocity_x -= 1.0;
                if (velocity_x < 0.0f) velocity_x = 0.0f;
                if (!frame_timer && frame_index == 3) {
                    shouji_ruten_zan_params[0] = 0.0f; shouji_ruten_zan_params[1] = 0.0f; shouji_ruten_zan_params[2] = 1.0f;
                    spawn_owned_object_via_manager(YoumuObjectShoujiRutenZan, position_x, position_y, facing, 1, shouji_ruten_zan_params, 3);
                    velocity_x = 12.5f;
                    emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                    charge_card_gauge(25);
                    dispatch_character_wave_handle(5);
                }
            }
            if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4) {
                if (sequence_index < 4) velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(4);
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if (sequence_index == 2 && !frame_timer) {
                    if (frame_index == 3) {
                        velocity_x = 12.5f; velocity_y = 10.0f; acceleration_y = 0.75f;
                        emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                    }
                    if (!frame_timer && frame_index == 7) {
                        dispatch_character_wave_handle(6);
                        charge_card_gauge(25);
                        second_shouji_ruten_zan_params[0] = 0.0f; second_shouji_ruten_zan_params[1] = 0.0f; second_shouji_ruten_zan_params[2] = 2.0f;
                        spawn_owned_object_via_manager(YoumuObjectShoujiRutenZan, position_x,
                                                       position_y, facing, 1,
                                                       second_shouji_ruten_zan_params, 3);
                    }
                }
            }
            if (sequence_index == 6 || sequence_index == 7 || sequence_index == 8) {
                if (sequence_index == 6 || sequence_index == 7)
                    velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(8);
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if (sequence_index == 6 && !frame_timer) {
                    if (frame_index == 3) {
                        velocity_x = 5.0f; velocity_y = 21.0f; acceleration_y = 1.5f;
                        emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                    }
                    if (!frame_timer && frame_index == 7) {
                        dispatch_character_wave_handle(6);
                        charge_card_gauge(25);
                        third_shouji_ruten_zan_params[0] = 0.0f; third_shouji_ruten_zan_params[1] = 0.0f; third_shouji_ruten_zan_params[2] = 2.0f;
                        spawn_owned_object_via_manager(YoumuObjectShoujiRutenZan, position_x,
                                                       position_y, facing, 1,
                                                       third_shouji_ruten_zan_params, 3);
                    }
                }
            }
            return;
        }
    case YoumuSkillShinshouZan:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if ( !input_b )
            work_flag_0 = 0;
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
            set_action(FighterStand);
            return;
        }
        if ( !sequence_index )
        {
            if ( frame_index <= 7 && !(sequence_time % 5) && velocity_x > 0.0 )
                emit_effect(CommonEffectSmokeB,
                position_x,
                position_y,
                facing,
                -1);
            if ( frame_index > 6 )
                velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            if ( !frame_timer )
            {
                if ( frame_index == 5 )
                {
                    consume_spirit(200, 120);
                    charge_card_gauge(50);
                    velocity_x = 30.0;
                    dispatch_character_wave_handle(9u);
                    shinshou_zan_params[0] = 0.0;
                    shinshou_zan_params[1] = 0.0;
                    shinshou_zan_params[2] = 0.0;
                    shinshou_zan_params[3] = 1.0;
                    spawn_owned_object_via_manager(YoumuObjectShinshouZan,
                        position_x,
                        position_y,
                        facing,
                        1,
                        shinshou_zan_params,
                        4);
                }
                if ( !frame_timer && frame_index == 7 )
                    velocity_x = velocity_x * 0.5;
            }
        }
        return;
    case YoumuSkillShinshouZan + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if ( frame_index == 6 )
        {
            if ( attack_state.collision_result )
            {
                if ( attack_state.remaining_hits > 0 && (short)++work_short_0 >= 6 )
                {
                    attack_state.collision_result = 0;
                    work_short_0 = 0;
                }
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_time && !frame_timer && !frame_index && sequence_index == 1 )
        {
            set_action(FighterStand);
            return;
        }
        if ( !sequence_index )
        {
            if ( frame_index <= 7 && !(sequence_time % 5) && velocity_x > 0.0 )
                emit_effect(CommonEffectSmokeB,
                position_x,
                position_y,
                facing,
                -1);
            if ( frame_index > 6 )
                velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            if ( !frame_timer )
            {
                if ( frame_index == 5 )
                {
                    consume_spirit(200, 120);
                    charge_card_gauge(50);
                    velocity_x = 30.0;
                    dispatch_character_wave_handle(9u);
                    second_shinshou_zan_params[0] = 0.0;
                    second_shinshou_zan_params[1] = 0.0;
                    second_shinshou_zan_params[2] = 0.0;
                    second_shinshou_zan_params[3] = 1.5;
                    spawn_owned_object_via_manager(YoumuObjectShinshouZan,
                        position_x,
                        position_y,
                        facing,
                        1,
                        second_shinshou_zan_params,
                        4);
                }
                if ( !frame_timer && frame_index == 7 )
                    velocity_x = velocity_x * 0.5;
            }
        }
        return;
    case YoumuSkillYorimashiNoBaku:
    case YoumuSkillYorimashiNoBaku + SkillStrong:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 && sequence_time >= 15 )
        {
            next_sequence_block();
        }
        else
        {
            if ( advance_frame_and_dispatch() )
                set_action(FighterStand);
            if ( !sequence_index && !frame_timer && frame_index == 5 )
            {
                phantom_command_status = 1;
                phantom_command = PHANTOM_DASH_AND_FOLLOW;
                consume_spirit(200, 120);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(50);
            }
        }
        return;

    case YoumuSkillAshikiTama:
    case YoumuSkillAshikiTama + SkillStrong:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            phantom_command_status = 1;
            phantom_command = PHANTOM_SHOT_BARRAGE;
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
        }
        return;
    case YoumuSkillKushibiHanshin:
    case YoumuSkillKushibiHanshin + SkillStrong:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_entry(1) )
        {
            phantom_command_status = 1;
            phantom_command = PHANTOM_ANGLE_SWEEP;
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
        }
        return;
    case YoumuSpellGenseiZan:
        if ( frame_index <= 6 || frame_index >= 11 )
            resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( work_short_0 )
            goto spell_gensei_zan_frame_events;
        if ( attack_state.collision_result == th105::CollisionHitConfirm )
        {
            work_short_0 = 1;
            gensei_zan_params[0] = 0.0;
            gensei_zan_params[1] = 0.0;
            gensei_zan_params[2] = 0.0;
            spawn_owned_object_via_manager(YoumuObjectGenseiZan,
                position_x,
                (position_y + 100.0),
                facing,
                1,
                gensei_zan_params,
                3);
            dispatch_character_wave_handle(0x33u);
        }
        if ( work_short_0 || !attack_state.collision_result )
        {
        spell_gensei_zan_frame_events:
            if ( advance_frame_and_dispatch() )
                set_action(FighterStand);
            if ( !sequence_index )
            {
                if ( !frame_timer && frame_index == 5 )
                {
                    pending_time_stop = 40;
                    dispatch_indexed_event_member(SystemSoundSpellDeclare);
                    emit_effect(CommonEffectSpellCall, position_x + 20 * facing, position_y + 107.0, facing, 1);
                    dispatch_indexed_sequence_window(0, 2, 0x3C);
                    advance_secondary_event_effect_cycle();
                }
                if ( !frame_timer && frame_index == 7 )
                {
                    velocity_x = 30.0;
                    emit_effect(CommonEffectSmokeA, position_x + 200 * facing, position_y, facing, -1);
                    center_x = 35.0;
                    center_y = 70.0;
                    dispatch_character_wave_handle(0x32u);
                }
                if ( !frame_timer && frame_index == 9 )
                    velocity_x = 25.0;
                ;
                if ( frame_index == 7 )
                {
                    scale_x = scale_x + 0.2f;
                    scale_y = scale_y - 0.2f;
                    if ( scale_y < 0.0 )
                        scale_y = 0.0;
                    if ( scale_x > 3.0 )
                        scale_x = 3.0;
                }
                else
                {
                }
                if ( frame_index == 9 )
                {
                    scale_x = scale_x - 0.2f;
                    scale_y = 0.2f + scale_y;
                    if ( scale_y > 1.0 )
                        scale_y = 1.0;
                    if ( scale_x < 1.0 )
                        scale_x = 1.0;
                }
                else
                {
                }
                if ( frame_index >= 9 )
                {
                    velocity_x = velocity_x - 1.0;
                    if ( velocity_x < 0.0 )
                        velocity_x = 0.0;
                }
                if ( !frame_timer && frame_index == 10 )
                    reset_transform();
            }
        }
        else
        {
            work_short_0 = 1;
            set_sequence_frame(9);
            velocity_x = 25.0;
        }
        return;
    case YoumuSpellMeisouZan:
        resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( attack_state.collision_result )
        {
            if ( attack_state.remaining_hits > 0 && (short)++work_short_0 >= 2 )
            {
                work_short_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 2 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, position_x + 63 * facing, position_y + 87.0, facing, 1);
                dispatch_indexed_sequence_window(0, 3, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer )
            {
                if ( frame_index == 3 )
                {
                    meisou_zan_params[0] = 0.0;
                    meisou_zan_params[1] = 0.0;
                    meisou_zan_params[2] = 0.0;
                    spawn_owned_object_via_manager(YoumuObjectMeisouZan,
                        position_x,
                        position_y,
                        facing,
                        1,
                        meisou_zan_params,
                        3);
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 10 )
                        dispatch_character_wave_handle(0x34u);
                    if ( !frame_timer && frame_index == 11 )
                    {
                        ray = 0.0;
                        do
                        {
                            // Target adds 22.5 to index*45 before adding the unsigned random roll.
                            keigan_ken_params[0] = (float)(unsigned int)selector_random_roll(0x12u) + (ray * 45.0 + 22.5);
                            keigan_ken_params[1] = 20.0;
                            keigan_ken_params[2] = 2.0;
                            // The target sends unordered angles to the outside path as well.
                            if ( !(keigan_ken_params[0] >= 0.0 && keigan_ken_params[0] <= 180.0) )
                            {
                                spawn_owned_object_via_manager(YoumuObjectKeiganKen,
                                    (float)position_x + 175 * facing,
                                    position_y,
                                    facing, -1, keigan_ken_params, 3);
                            }
                            else
                            {
                                spawn_owned_object_via_manager(YoumuObjectKeiganKen,
                                    (float)position_x + 150 * facing,
                                    position_y,
                                    facing, 1, keigan_ken_params, 3);
                            }
                            ray = ray + 1.0;
                        }
                        while ( ray < 8.0 );
                    }
                }
            }
        }
        return;
    case YoumuSpellYuumeiNoKurin:
        float params[3];
        // Target action602 shares the sequence-advance return with action415.
        resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( sequence_index == 1 && sequence_time >= 40 )
        {
            { next_sequence_block(); return; }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_time )
        {
            if ( !frame_timer && !frame_index && sequence_index == 1 )
            {
                sequence_time = 0;
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, position_x, position_y + 100.0, facing, 1);
                dispatch_indexed_sequence_window(0, 2, 0x3C);
                advance_secondary_event_effect_cycle();
                dispatch_character_wave_handle(0x36u);
            }
            if ( sequence_entry(3) )
            {
                phantom_mimic_ticks = 240;
                mimic_no_card_gain = 1;
                params[0] = 0.0;
                params[1] = 0.0;
                params[2] = 0.0;
                spawn_owned_object_via_manager(YoumuObjectYuumeiNoKurin,
                    position_x,
                    (position_y + 100.0),
                    facing,
                    1,
                    params,
                    3);
                // Target converts each roll as unsigned before the float payload store.
                params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                params[2] = 1.0;
                spawn_owned_object_via_manager(YoumuObjectYuumeiNoKurin,
                    position_x,
                    (position_y + 100.0),
                    facing,
                    1,
                    params,
                    3);
                params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                spawn_owned_object_via_manager(YoumuObjectYuumeiNoKurin,
                    position_x,
                    (position_y + 100.0),
                    (unsigned char)-facing,
                    1,
                    params,
                    3);
                // Target keeps one rounded float counter through this six-step loop.
                sweep = 0.0;
                do
                {
                    params[0] = sweep * 60.0 + 30.0;
                    params[1] = 15.0;
                    params[2] = 2.0;
                    // The target sends unordered angles to the outside path as well.
                    if ( !(params[0] >= 0.0 && params[0] <= 180.0) )
                        spawn_owned_object_via_manager(YoumuObjectKeiganKen,
                        position_x,
                        position_y,
                        facing,
                        -1,
                        params,
                        3);
                    else
                        spawn_owned_object_via_manager(YoumuObjectKeiganKen,
                        position_x,
                        position_y,
                        facing,
                        1,
                        params,
                        3);
                    sweep = sweep + 1.0;
                }
                while ( sweep < 6.0 );
            }
        }
        return;
    case YoumuSpellMiraiEigouZan: {
            float params[3];
            float second_shouji_ruten_zan_params[3];
            float shouji_ruten_zan_params[3];
            publish_texture_state(3, 2);
            if ( sequence_index == 5 || !sequence_index && ((current_frame = frame_index, current_frame <= 6) || current_frame >= 10) )
                resolve_stage_surface_landing_transition();
            if (advance_frame_and_dispatch()) { set_action(FighterStand); return; }
            if (sequence_entry(1)) { set_action(FighterStand); return; }
            if (sequence_index == 0) {

                if ( attack_state.collision_result == th105::CollisionHitConfirm )
                {
                    second_shouji_ruten_zan_params[0] = 0.0;
                    second_shouji_ruten_zan_params[1] = 0.0;
                    second_shouji_ruten_zan_params[2] = 0.0;
                    spawn_owned_object_via_manager(YoumuObjectMiraiEigouZan,
                        position_x,
                        (position_y + 100.0),
                        facing,
                        1,
                        second_shouji_ruten_zan_params,
                        3);
                    zero_velocity_acceleration();
                    next_sequence_block();
                    position_x = attack_state.opponent->position_x;
                    reset_transform();
                    attack_state.collision_result = 0;
                }
                if ( frame_index <= 8 && attack_state.collision_result )
                {
                    set_sequence_frame(9);
                    velocity_x = 25.0;
                    return;
                }
                if ( frame_index <= 6 || frame_index >= 11 )
                    resolve_stage_surface_landing_transition();
                if ( !frame_timer )
                {
                    if ( frame_index == 5 )
                    {
                        pending_time_stop = 40;
                        dispatch_indexed_event_member(SystemSoundSpellDeclare);
                        emit_effect(CommonEffectSpellCall, position_x + 20 * facing, position_y + 107.0, facing, 1);
                        dispatch_indexed_sequence_window(0, 5, 0x3C);
                        advance_secondary_event_effect_cycle();
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 7 )
                        {
                            velocity_x = 40.0;
                            emit_effect(CommonEffectSmokeA, (position_x + 200 * facing), position_y, facing, -1);
                            center_x = 35.0;
                            center_y = 70.0;
                        }
                        if ( !frame_timer && frame_index == 9 )
                            velocity_x = 25.0;
                    }
                }
                if ( frame_index == 7 )
                {
                    scale_x = scale_x + 0.2f;
                    scale_y = scale_y - 0.2f;
                    if ( scale_y < 0.0 )
                        scale_y = 0.0;
                    if ( scale_x > 3.0 )
                        scale_x = 3.0;
                }
                else
                {
                }
                if ( frame_index == 9 )
                {
                    scale_x = scale_x - 0.2f;
                    scale_y = scale_y + 0.2f;
                    if ( scale_y > 1.0 )
                        scale_y = 1.0;
                    if ( scale_x < 1.0 )
                        scale_x = 1.0;
                }
                else
                {
                }
                if ( frame_index >= 9 )
                {
                    velocity_x = velocity_x - 1.0;
                    if ( velocity_x < 0.0 )
                        velocity_x = 0.0;
                }
                if ( !frame_timer && frame_index == 10 )
                {
                    reset_transform();
                }
            }
            if (sequence_index == 2) {
                if (sequence_time % 5 == 0) {
                    if (work_short_0 < 16) {
                        params[0] = 0.0;
                        params[1] = 0.0;
                        params[2] = 2.0;
                        spawn_owned_object_via_manager(YoumuObjectMiraiEigouZan,
                            attack_state.opponent->position_x,
                            (attack_state.opponent->position_y + 100.0),
                            facing,
                            1,
                            params,
                            3);
                        params[2] = 1.0;
                        heading_step = work_short_0;
                        if ( !heading_step || heading_step == 8 )
                            params[0] = 0.0;
                        heading_step = work_short_0;
                        if ( heading_step == 1 || heading_step == 9 )
                            params[0] = 180.0;
                        heading_step = work_short_0;
                        if ( heading_step == 2 || heading_step == 10 )
                            params[0] = 90.0;
                        heading_step = work_short_0;
                        if ( heading_step == 3 || heading_step == 11 )
                            params[0] = 270.0;
                        heading_step = work_short_0;
                        if ( heading_step == 4 || heading_step == 12 )
                            params[0] = 45.0;
                        heading_step = work_short_0;
                        if ( heading_step == 5 || heading_step == 13 )
                            params[0] = 225.0;
                        heading_step = work_short_0;
                        if ( heading_step == 6 || heading_step == 14 )
                            params[0] = 135.0;
                        heading_step = work_short_0;
                        if ( heading_step == 7 || heading_step == 15 )
                            params[0] = 315.0;
                        // Target adds peerY+100 before adding the sine contribution.
                        double orbit_y =
                            lookup_orientation_sine_quantized_abs((90.0 - params[0])) * 200.0 +
                            (attack_state.opponent->position_y + 100.0);
                        double orbit_x = lookup_orientation_cosine_quantized_abs((90.0 - params[0])) * 200.0;
                        // Target prepares trailing spawn arguments before the remaining sine-Y/cosine-X calls.
                        spawn_owned_object_via_manager(YoumuObjectMiraiEigouZan,
                            (orbit_x - lookup_orientation_cosine_quantized_abs(-params[0]) * 150.0) * facing
                            + attack_state.opponent->position_x,
                            orbit_y - lookup_orientation_sine_quantized_abs(-params[0]) * 150.0,
                            facing, 1, params, 3);
                        params[2] = 3.0;
                        // Target computes these coordinates within the spawn argument schedule.
                        spawn_owned_object_via_manager(YoumuObjectMiraiEigouZan,
                            lookup_orientation_cosine_quantized_abs((float)(90.0 - params[0])) * 250.0 * facing
                            + attack_state.opponent->position_x,
                            lookup_orientation_sine_quantized_abs((float)(90.0 - params[0])) * 250.0
                            + (attack_state.opponent->position_y + 100.0),
                            facing, 1, params, 3);
                        ++work_short_0;
                    }
                }
                if (work_short_0 >= 16) next_sequence_block();
            }
            if ( sequence_index == 3 )
            {
                if ( !frame_timer && frame_index == 1 )
                {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    velocity_x = 0.0;
                    velocity_y = 60.0;
                }
                if ( attack_state.collision_result == th105::CollisionHitConfirm )
                {
                    shouji_ruten_zan_params[0] = -90.0;
                    shouji_ruten_zan_params[1] = 0.0;
                    shouji_ruten_zan_params[2] = 0.0;
                    spawn_owned_object_via_manager(YoumuObjectMiraiEigouZan,
                        position_x,
                        (position_y + 100.0),
                        facing,
                        1,
                        shouji_ruten_zan_params,
                        3);
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 0;
                }
                if ( frame_index >= 3 )
                    velocity_y = velocity_y - 1.0;
            }
            if ( sequence_index == 4 )
                velocity_y = velocity_y - 1.0;
            if ( (sequence_index == 3 || sequence_index == 4) && (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
            }
            return;
        }
    case YoumuSpellMeishinJikouZan:
        float second_shouji_ruten_zan_params[3];
        resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( attack_state.collision_result )
        {
            if ( attack_state.remaining_hits > 0 && (short)++work_short_0 >= 2 )
            {
                work_short_0 = 0;
                attack_state.collision_result = 0;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 2 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, position_x + 63 * facing, position_y + 87.0, facing, 1);
                dispatch_indexed_sequence_window(0, 4, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer )
            {
                if ( frame_index == 3 )
                {
                    second_shouji_ruten_zan_params[0] = 0.0;
                    second_shouji_ruten_zan_params[1] = 0.0;
                    second_shouji_ruten_zan_params[2] = 0.0;
                    spawn_owned_object_via_manager(YoumuObjectMeishinJikouZan,
                        position_x,
                        position_y,
                        facing,
                        1,
                        second_shouji_ruten_zan_params,
                        3);
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 10 )
                        dispatch_character_wave_handle(0x35u);
                    if ( !frame_timer && frame_index == 11 )
                    {
                        second_ray = 0.0;
                        do
                        {
                            // Target adds 22.5 to index*45 before adding the unsigned random roll.
                            second_keigan_ken_params[0] = (float)(unsigned int)selector_random_roll(0x12u) + (second_ray * 45.0 + 22.5);
                            second_keigan_ken_params[1] = 20.0;
                            second_keigan_ken_params[2] = 2.0;
                            // The target sends unordered angles to the outside path as well.
                            if ( !(second_keigan_ken_params[0] >= 0.0 && second_keigan_ken_params[0] <= 180.0) )
                            {
                                spawn_owned_object_via_manager(YoumuObjectKeiganKen,
                                    position_x + 175 * facing,
                                    position_y,
                                    facing,
                                    -1,
                                    second_keigan_ken_params,
                                    3);
                            }
                            else
                            {
                                spawn_owned_object_via_manager(YoumuObjectKeiganKen,
                                    position_x + 150 * facing,
                                    position_y,
                                    facing,
                                    1,
                                    second_keigan_ken_params,
                                    3);
                            }
                            second_ray = second_ray + 1.0;
                        }
                        while ( second_ray < 8.0 );
                    }
                }
            }
        }
        return;
    case YoumuSpellYuumeiGumonji: {
            float yuumei_gumonji_params[3];
            resolve_stage_surface_landing_transition();
            publish_texture_state(3, 2);
            if ( sequence_index == 1 && sequence_time >= 16 )
            {
                next_sequence_block();
            }
            else
            {
                if ( advance_frame_and_dispatch() )
                    set_action(FighterStand);
                if ( !sequence_time )
                {
                    if ( !frame_timer && !frame_index && sequence_index == 1 )
                    {
                        sequence_time = 0;
                        pending_time_stop = 40;
                        dispatch_indexed_event_member(SystemSoundSpellDeclare);
                        emit_effect(CommonEffectSpellCall, position_x, position_y + 100.0, facing, 1);
                        dispatch_indexed_sequence_window(0, 2, 0x3C);
                        advance_secondary_event_effect_cycle();
                        dispatch_character_wave_handle(0x36u);
                    }
                    if ( sequence_entry(3) )
                    {
                        phantom_mimic_ticks = 600;
                        yuumei_gumonji_params[0] = 0.0;
                        yuumei_gumonji_params[1] = 0.0;
                        yuumei_gumonji_params[2] = 0.0;
                        spawn_owned_object_via_manager(YoumuObjectYuumeiGumonji,
                            position_x,
                            (position_y + 100.0),
                            facing,
                            1,
                            yuumei_gumonji_params,
                            3);
                        yuumei_gumonji_params[0] = (float)(unsigned int)selector_random_roll(0x258u);
                        yuumei_gumonji_params[2] = 1.0;
                        spawn_owned_object_via_manager(YoumuObjectYuumeiGumonji,
                            position_x,
                            (position_y + 100.0),
                            facing,
                            1,
                            yuumei_gumonji_params,
                            3);
                        yuumei_gumonji_params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                        spawn_owned_object_via_manager(YoumuObjectYuumeiGumonji,
                            position_x,
                            (position_y + 100.0),
                            (unsigned char)-facing,
                            1,
                            yuumei_gumonji_params,
                            3);
                        second_sweep = 0.0;
                        do
                        {
                            yuumei_gumonji_params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                            yuumei_gumonji_params[1] = 0.0;
                            yuumei_gumonji_params[2] = 2.0;
                            spawn_owned_object_via_manager(YoumuObjectYuumeiGumonji,
                                position_x,
                                (position_y + 100.0),
                                facing,
                                1,
                                yuumei_gumonji_params,
                                3);
                            second_sweep = second_sweep + 1.0;
                        }
                        while ( second_sweep < 6.0 );
                    }
                }
            }
            return;
        }
    case YoumuSpellOukaSenSen:
        if ( frame_index <= 6 || frame_index >= 11 )
            resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( frame_index >= 7 && frame_index <= 10 )
        {
            if ( work_short_0 % 2 == 0 )
            {
                ouka_sen_sen_params[0] = 10.0 - (float)(unsigned int)selector_random_roll(0x2Du);
                ouka_sen_sen_params[1] = 0.0;
                ouka_sen_sen_params[2] = 2.0;
                work_float_0 = (position_y + 20.0) - (float)(unsigned int)selector_random_roll(0x28u);
                spawn_owned_object_via_manager(YoumuObjectOukaSenSen,
                    (float)(unsigned int)selector_random_roll(100) + position_x - 50.0,
                    work_float_0,
                    facing,
                    (unsigned char)(2 * (position_y >= work_float_0) - 1),
                    ouka_sen_sen_params, 3);
                ouka_sen_sen_params[0] = 0.0;
                ouka_sen_sen_params[1] = work_short_0 * 0.0 + 45.0;
                ouka_sen_sen_params[2] = 5.0;
                spawn_owned_object_via_manager(YoumuObjectOukaSenSen,
                    position_x,
                    position_y,
                    facing,
                    1,
                    ouka_sen_sen_params,
                    3);
            }
            ++work_short_0;
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 5 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, position_x + 20 * facing, position_y + 107.0, facing, 1);
                dispatch_indexed_sequence_window(0, 3, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer )
            {
                if ( frame_index == 7 )
                {
                    dispatch_character_wave_handle(9u);
                    velocity_x = 30.0;
                    emit_effect(CommonEffectSmokeA, position_x + 200 * facing, position_y, facing, -1);
                    center_x = 35.0;
                    center_y = 70.0;
                }
                if ( !frame_timer && frame_index == 9 )
                    velocity_x = 25.0;
            }
            ;
            if ( frame_index == 7 )
            {
                scale_x = scale_x + 0.2f;
                scale_y = scale_y - 0.2f;
                if ( scale_y < 0.0 )
                    scale_y = 0.0;
                if ( scale_x > 3.0 )
                    scale_x = 3.0;
            }
            else
            {
            }
            if ( frame_index == 9 )
            {
                scale_x = scale_x - 0.2f;
                scale_y = 0.2f + scale_y;
                if ( scale_y > 1.0 )
                    scale_y = 1.0;
                if ( scale_x < 1.0 )
                    scale_x = 1.0;
            }
            else
            {
            }
            if ( frame_index >= 9 )
            {
                velocity_x = velocity_x - 1.0;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( !frame_timer && frame_index == 10 )
                reset_transform();
        }
        return;
    case YoumuSpellJoubutsuTokudatsuZan:
        resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 3 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, position_x, position_y + 90.0, facing, 1);
                dispatch_indexed_sequence_window(0, 4, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer && frame_index == 6 )
            {
                joubutsu_tokudatsu_zan_params[0] = 0.0;
                joubutsu_tokudatsu_zan_params[1] = 0.0;
                joubutsu_tokudatsu_zan_params[2] = 0.0;
                spawn_owned_object_via_manager(YoumuObjectJoubutsuTokudatsuZan,
                                               position_x + 50 * facing, (position_y - 20.0),
                                               facing, 1, joubutsu_tokudatsu_zan_params, 3);
                dispatch_character_wave_handle(0x37u);
                publish_battle_layout_scalar(10.0);
            }
        }
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            dispatch_indexed_event_member(SystemSoundSpiritualStrike);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeAura, position_x, position_y + 100.0, facing, -1);
            emit_effect(CommonEffectSpiritualStrikeBanner,
                position_x,
                position_y,
                facing,
                -1);
        }
        return;
    case FIGHTER_USE_GUARD_REVERSAL_CARD:
        resolve_stage_surface_landing_transition();
        if ( advance_frame_and_dispatch()
            || sequence_entry(1) )
        {

            set_action(FighterStand);
            return;
        }
        if ( sequence_index )
            return;
        if ( !frame_timer && frame_index == 4 )
            velocity_x = 20.0;
        if ( !frame_timer && frame_index == 5 )
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        if ( frame_index >= 5 )
        {
            // Target rounds the decrement to a dword before the sign comparison.
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case YoumuTennyoGaeshiPattern: {
            float second_shouji_ruten_zan_params[3];
            float story_tennyo_gaeshi_params[3];
            resolve_stage_surface_landing_transition();
            if (advance_frame_and_dispatch()) set_action(FighterStoryIdle);
            if (!sequence_index && !frame_timer && frame_index == 7) {
                story_tennyo_gaeshi_params[0] = -120.0f;
                story_tennyo_gaeshi_params[1] = 0.0f;
                story_tennyo_gaeshi_params[2] = 0.0f;
                spawn_owned_object_via_manager(YoumuStoryObjectTennyoGaeshi,
                    (140 * facing) + position_x,
                    position_y + 20.0, facing, 1, story_tennyo_gaeshi_params, 3);
                if (g_battle_difficulty == DifficultyLunatic) {
                    story_tennyo_gaeshi_params[0] = -95.0f;
                    story_tennyo_gaeshi_params[1] = 0.0f;
                    story_tennyo_gaeshi_params[2] = 0.0f;
                    spawn_owned_object_via_manager(YoumuStoryObjectTennyoGaeshi,
                        (140 * facing) + position_x,
                        position_y + 20.0, facing, 1, story_tennyo_gaeshi_params, 3);
                }
                dispatch_character_wave_handle(12);
                for (float ray = 0.0f; ray < 8.0f; ray += 1.0f) {
                    story_tennyo_gaeshi_params[0] = (static_cast<float>(static_cast<unsigned>(selector_random_roll(18))) + (ray * 45.0 + 22.5));
                    story_tennyo_gaeshi_params[1] = 20.0f;
                    story_tennyo_gaeshi_params[2] = 5.0f;
                    if (story_tennyo_gaeshi_params[0] >= 0.0f && story_tennyo_gaeshi_params[0] <= 180.0f) {
                        spawn_owned_object_via_manager(YoumuStoryObjectTennyoGaeshi,
                            (140 * facing) + position_x,
                            position_y, facing, 1, story_tennyo_gaeshi_params, 3);
                    } else {
                        spawn_owned_object_via_manager(YoumuStoryObjectTennyoGaeshi,
                            (140 * facing) + position_x,
                            position_y, facing, -1, story_tennyo_gaeshi_params, 3);
                    }
                }
            }
            if (sequence_index == 1 && !frame_timer && frame_index == 5) {
                float second_shouji_ruten_zan_params[3];
                work_short_0 = 1;
                dispatch_character_wave_handle(15);
                for (float ray = 0.0f; ray < 8.0f; ray += 1.0f) {
                    second_shouji_ruten_zan_params[0] =
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(18))) +
                         (ray * 45.0 + 22.5));
                    second_shouji_ruten_zan_params[1] = 20.0f;
                    second_shouji_ruten_zan_params[2] = 5.0f;
                    if (second_shouji_ruten_zan_params[0] >= 0.0f && second_shouji_ruten_zan_params[0] <= 180.0f)
                        spawn_owned_object_via_manager(YoumuStoryObjectTennyoGaeshi, position_x,
                                                       position_y, facing, 1,
                                                       second_shouji_ruten_zan_params, 3);
                    else
                        spawn_owned_object_via_manager(YoumuStoryObjectTennyoGaeshi, position_x,
                                                       position_y, facing, -1,
                                                       second_shouji_ruten_zan_params, 3);
                }
            }
            return;
        }
    case YoumuSenSenSankaPattern:
        if ( !sequence_index && frame_index <= 6 || sequence_index == 3 && frame_index >= 1 )
        {
            resolve_stage_surface_landing_transition();
        }
        if ( sequence_index == 1 )
        {
            if ( sequence_time == 30 )
            {
                hansha_gekai_zan_b_params[0] = 0.0;
                hansha_gekai_zan_b_params[1] = 20.0;
                hansha_gekai_zan_b_params[2] = 6.0;
                spawn_owned_object_via_manager(YoumuObjectHanshaGekaiZanB,
                    attack_state.opponent->position_x,
                    (attack_state.opponent->position_y + 100.0),
                    facing,
                    1,
                    hansha_gekai_zan_b_params,
                    3);
            }
            velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            if ( sequence_time >= 270 )
            {
                select_sequence(3);
                facing = -facing;
                velocity_x = 25.0;
            }
        }
        if ( sequence_index == 2 )
        {
            charge_time = sequence_time;
            // The target consumes +0x730/+0x734 as signed words (JGE at 0x538AD1).
            if ( charge_time >= 60
                && !(charge_time % work_short_1)
                && work_short_0 < work_short_2 )
            {
                second_hansha_gekai_zan_b_params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                second_hansha_gekai_zan_b_params[1] = 20.0;
                second_hansha_gekai_zan_b_params[2] = 8.0;
                spawn_owned_object_via_manager(
                    YoumuObjectHanshaGekaiZanB,
                    (float)(unsigned int)selector_random_roll(0x4B0u) + 40.0,
                    (float)(unsigned int)selector_random_roll(0x280u) + 100.0,
                    facing,
                    1,
                    second_hansha_gekai_zan_b_params,
                    3);
                ++work_short_0;
            }
            velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            if ( sequence_time >= 270 )
            {
                select_sequence(3);
                facing = -facing;
                velocity_x = 25.0;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStoryIdle);
        if ( sequence_time )
            goto sen_sen_sanka_pattern_rush_events;
        if ( !frame_timer
            && !frame_index
            && sequence_index == 1
            && (unsigned int)selector_random_roll(0x64u) <= 0x32u )
        {
            // Target physical branch order is 3, 2, 1, 0.
            switch ( g_battle_difficulty )
            {
            case DifficultyLunatic:
                work_short_1 = 10;
                work_short_2 = 20;
                break;
            case DifficultyHard:
                work_short_1 = 13;
                work_short_2 = 15;
                break;
            case DifficultyNormal:
                work_short_1 = 16;
                work_short_2 = 12;
                break;
            case DifficultyEasy:
                work_short_1 = 20;
                work_short_2 = 10;
                break;
            default:
                break;
            }
            work_short_1 = 10;
            work_short_2 = 20;
            select_sequence(2);
            return;
        }
        if ( sequence_entry(4) )
        {
            {
                set_action(FighterStoryIdle);
                return;
            }
        }
    sen_sen_sanka_pattern_rush_events:
        ;
        if ( sequence_index )
            goto sen_sen_sanka_pattern_recovery;
        if ( frame_timer )
            goto sen_sen_sanka_pattern_stretch;
        if ( frame_index != 7 )
            goto sen_sen_sanka_pattern_recovery;
        velocity_x = 30.0;
        emit_effect(CommonEffectSmokeA, (position_x + 200 * facing), position_y, facing, -1);
        center_x = 35.0;
        center_y = 70.0;
        dispatch_character_wave_handle(0x32u);
        ;
    sen_sen_sanka_pattern_stretch:
        if ( frame_index == 7 )
        {
            scale_x = scale_x + 0.2f;
            scale_y = scale_y - 0.2f;
            if ( scale_y < 0.0 )
                scale_y = 0.0;
            if ( scale_x > 3.0 )
                scale_x = 3.0;
        }
        else
        {
        sen_sen_sanka_pattern_recovery:
            ;
        }
        if ( sequence_index == 3 )
        {
            if ( frame_index )
            {
            }
            else
            {
                scale_x = scale_x - 0.2f;
                scale_y = 0.2f + scale_y;
                if ( scale_y > 1.0 )
                    scale_y = 1.0;
                if ( scale_x < 1.0 )
                    scale_x = 1.0;
            }
            if ( frame_index >= 2 )
            {
                velocity_x = velocity_x - 0.5;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( !frame_timer && frame_index == 1 )
                reset_transform();
        }
        return;
    case YoumuSoumokuJoubutsuZanPatternA:
        resolve_stage_surface_landing_transition();
        if ( advance_frame_and_dispatch() )
            set_action(FighterStoryIdle);
        if ( !sequence_index && !frame_timer && frame_index == 11 )
        {
            story_soumoku_joubutsu_zan_params[0] = 0.0;
            story_soumoku_joubutsu_zan_params[1] = 10.0;
            story_soumoku_joubutsu_zan_params[2] = 5.0;
            spawn_owned_object_via_manager(YoumuStoryObjectSoumokuJoubutsuZan,
                position_x + 100 * facing,
                position_y,
                facing,
                1,
                story_soumoku_joubutsu_zan_params,
                3);
            dispatch_character_wave_handle(0x34u);
            goto soumoku_joubutsu_zan_pattern_a_publish_layout;
        }
        return;
    case YoumuSoumokuJoubutsuZanPatternB:
        resolve_stage_surface_landing_transition();
        if ( advance_frame_and_dispatch() )
            set_action(FighterStoryIdle);
        if ( !sequence_index && !frame_timer && frame_index == 6 )
        {
            second_story_soumoku_joubutsu_zan_params[0] = 0.0;
            second_story_soumoku_joubutsu_zan_params[1] = 120.0;
            second_story_soumoku_joubutsu_zan_params[2] = 6.0;
            spawn_owned_object_via_manager(YoumuStoryObjectSoumokuJoubutsuZan,
                                           position_x + 100 * facing, (position_y - 20.0), facing,
                                           1, second_story_soumoku_joubutsu_zan_params, 3);
            dispatch_character_wave_handle(0x37u);
        soumoku_joubutsu_zan_pattern_a_publish_layout:
            publish_battle_layout_scalar(10.0);
        }
        return;
    case YoumuRoukanMindsEyePattern:
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        if ( sequence_index )
            goto roukan_minds_eye_pattern_return_to_center;
        if ( frame_timer )
            goto roukan_minds_eye_pattern_stretch;
        if ( frame_index == 7 )
        {
            velocity_x = 30.0;
            emit_effect(CommonEffectSmokeA, position_x + 200 * facing, position_y, facing, -1);
            center_x = 35.0;
            center_y = 70.0;
            dispatch_character_wave_handle(0x32u);
            phantom_command = PHANTOM_STORY_CENTER;
        roukan_minds_eye_pattern_stretch:
            if ( frame_index == 7 )
            {
                scale_x = scale_x + 0.2f;
                scale_y = scale_y - 0.2f;
                if ( scale_y < 0.0 )
                    scale_y = 0.0;
                if ( scale_x > 3.0 )
                    scale_x = 3.0;
            }
        }
    roukan_minds_eye_pattern_return_to_center:
        if ( sequence_index == 1 )
        {
            if ( !sequence_time && !frame_timer && !frame_index )
                reset_transform();
            velocity_x = (640.0 - position_x) / 30.0 * facing;
            velocity_y = (350.0 - position_y) / 30.0;
            if ( velocity_x > 30.0 )
                velocity_x = 30.0;
            if ( velocity_x < -30.0 )
                velocity_x = -30.0;
            if ( velocity_y > 30.0 )
                velocity_y = 30.0;
            if ( velocity_y < -30.0 )
                velocity_y = -30.0;
            if ( sequence_time >= 120 )
            { next_sequence_block(); return; }
        }
        if ( sequence_index == 2 )
        {
            position_x = 640.0;
            position_y = 350.0;
        }
        return;
    case FighterStorySpellDeclare:
        if ( advance_frame_and_dispatch() )
            set_action(FighterStoryIdle);
        if ( !sequence_index && !frame_timer && frame_index == 7 )
        {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            publish_texture_state(2, -1);
            restore_health_to_max();
            control_step = 0;
            control_phase = 1;
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            control_delay = 0;
            cpu_combo_roll = 0;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
        }
        return;
    case FighterStoryEntranceLeap:
        if (sequence_index == 0) {
            velocity_y -= 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                dispatch_indexed_event_member(SystemSoundLand);
                return;
            }
        }
        if (advance_frame_and_dispatch()) set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                dispatch_indexed_event_member(SystemSoundLand);
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0;
                return;
            }
        }
        if ( sequence_index == 1 )
        {
            velocity_x = velocity_x - 0.2f;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            if ( position_x > 480.0 )
            {
                position_x = 480.0;
                velocity_x = 0.0;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                dispatch_indexed_event_member(SystemSoundLand);
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0;
                return;
            }
        }
        if ( sequence_index == 1 )
        {
            velocity_x = velocity_x - 0.2f;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
            if ( position_x < 800.0 )
            {
                position_x = 800.0;
                velocity_x = 0.0;
            }
        }
        if ( advance_frame_and_dispatch() )
            set_action(FighterStoryIdle);
        return;
    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}
