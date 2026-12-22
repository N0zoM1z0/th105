#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterFighters.hpp"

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
            velocity_x = static_cast<float>(velocity_x - amount);
            if (velocity_x < 0.0f) {
                if (clear_motion) zero_velocity_acceleration();
                else velocity_x = 0.0f;
                if (clear_motion) carry_dash_momentum = 0;
            }
        }
        // Keep this second independent test after the first possible store/call.
        if (velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + amount);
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
    unsigned char *raw = reinterpret_cast<unsigned char *>(this);
    short follow_ticks;
    int v5;
    float v17; // target loads/stores single-precision field values
    int v59;
    int v63;
    int v67;
    int v68;
    int v69;
    int v70;
    int v71;
    int v73;
    double v76;
    double v77;
    int v80;
    int v85;
    int v95;
    int v101;
    int v102;
    int v104;
    int v110;
    short v114;
    int v116;
    short v120;
    short v121;
    short v122;
    short v123;
    short v124;
    short v125;
    short v126;
    short v127;
    int v129;
    int v134;
    int v135;
    int v141;
    float v147;
    float v148;
    float v153;
    float v154;
    float v155;
    float v156;
    float v157;
    float v158;
    float v159;
    float v160;
    float v161;
    float v168;
    float v173;
    int v174;
    int v175;
    int v176;
    int v177;
    int v182;
    int v185;
    float v187;
    float v190;
    float v194;
    float v197;
    float v199;
    float v200;
    float v201;
    float v202;
    float v204;
    float v205;
    float v208;
    int v211;
    int v214;
    int v216;
    int v219;
    int v222;
    int *v224;
    int *v225;
    int v226;
    float v237;
    float v238;
    float v242;
    float v243;
    float v247;
    float v248;
    float v251;
    float v252;
    float v269;
    float v270;
    float v274;
    float v275;
    float v279;
    float v280;
    float v283;
    float v284;
    float v291;
    float v297;
    float v311;
    float v313;
    float v315;
    float v317;
    float v319;
    float v323;
    float v325;
    float v326;
    float v327;
    float v329;
    float v331;
    float v334;
    float v335;
    float v336;
    float v337;
    float v338;
    float v339;
    float v340;
    float v341;
    float v342;
    float v343;
    float v344;
    float v345;
    float v348;
    float v350;
    float v352;
    float v353;
    float v358;
    float v359;
    float v360;
    float v365;
    float v366;
    float v380;
    float v381;
    float v382;
    float v383;
    float v386;
    float v387;
    float v389;
    float v390;
    float v399;
    float v402;
    float v403;
    float v404;
    float v405;
    float v406;
    float v410;
    float v411;
    float v412;
    float v414;
    float v415;
    float v416;
    float v417;
    float v418;
    float v425;
    float v428;
    float v429;
    float v431;
    float v432;
    double v441;
    double v443;
    float cross_slash_params[3]; // object 853 spawn parameters
    float scatter_slash_params[3];
    float wave_params[3];
    float v458[3];
    float v459[3];
    float v461;
    int v462;
    float dash_params[3];
    float high_dash_params[3];
    float v467[3];
    float v468[3];
    float v469[3];
    float v470[3];
    float v471[3];
    float v472[3];
    float v473[3];
    float v474[3];
    float v475[3];
    float v476[3];
    float v477[3];
    float v478[3];
    float v479[3];
    float v480[3];
    float v481[3];
    float v482[3];
    float v483[3];
    float v484[3];
    float v485[3];
    float v486[3];
    float v487[3];
    float v488[3];
    float v489[3];
    float v490[4];
    float v491[4];
    float v492[5];
    float v493[5];
    float v494[5];
    float v495[5];
    float v496[5];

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
        if (current_action >= 600)
        {
            if (current_action <= 699)
            {
                if (current_action == 602 || current_action == 605)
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
    v5 = current_action;
    switch (v5)
    {
    case 0:
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f) carry_dash_momentum = 0;
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    case 1:
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) set_action(2);
        return;
    case 2:
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    case 3:
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) set_action(0);
        return;
    case 4:
        resolve_stage_surface_landing_transition();
        velocity_x = 4.0;
        break;
    case 5:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.0;
        break;
    case 6:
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
                set_action(10);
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
    case 7:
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
                set_action(10);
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
    case 8:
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
                set_action(10);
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
    case 9:
        if ( !acceleration_y )
            acceleration_y = 0.60000002;
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        break;
    case 10:
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            if ( !input_vertical )
                set_action(0);
            else
                set_action(2);
        }
        return;
    case 197:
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
        if ( !(unsigned char)advance_frame_and_dispatch() )
            goto LABEL_117;
        if ( fighter_category == FighterCategoryStoryOpponent )
        {
            set_action(700);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
            return;
        }
        set_action(0);
        if ( input_vertical > 0 )
            set_action(1);
    LABEL_117:
        if ( sequence_index == 3 && frame_index == 2 && !frame_timer )
        {
            if ( position_x > (double)attack_state.opponent->position_x )
                facing = -1;
            if ( position_x < (double)attack_state.opponent->position_x )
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
        v17 = 13.5f;
        velocity_x = v17;
        acceleration_y = 0.5;
        return;
    case 198:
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
        if ( !(unsigned char)advance_frame_and_dispatch() )
            goto LABEL_140;
        if ( fighter_category == FighterCategoryStoryOpponent )
        {
            set_action(700);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
            return;
        }
        else
        {
            set_action(0);
            if ( input_vertical > 0 )
                set_action(1);
        LABEL_140:
            if ( sequence_index == 3 && frame_index == 2 && !frame_timer )
            {
                if ( position_x > (double)attack_state.opponent->position_x )
                    facing = -1;
                if ( position_x < (double)attack_state.opponent->position_x )
                    facing = 1;
            }
            if ( sequence_entry(1) )
            {
                velocity_y = 8.0;
                v17 = -13.5f;
                velocity_x = v17;
                acceleration_y = 0.5;
            }
        }
        return;
    case 199:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)advance_frame_and_dispatch() )
            goto LABEL_156;
        if ( fighter_category == FighterCategoryStoryOpponent )
        {
            set_action(700);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
        }
        else
        {
            set_action(0);
            if ( input_vertical > 0 )
                set_action(1);
        LABEL_156:
            if ( !sequence_index && frame_index == 6 && !frame_timer )
            {
                if ( position_x > (double)attack_state.opponent->position_x )
                    facing = -1;
                if ( position_x < (double)attack_state.opponent->position_x )
                    facing = 1;
            }
        }
        return;
    case 200:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        configure_render_history(3, 4, 16776960);
        advance_frame_and_dispatch();
        if ( sequence_index != 1 )
            goto LABEL_174;
        if ( !(sequence_time % 5) )
        {
            emit_effect(
                124,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                (unsigned char)facing,
                1);
        }
        if ( input_vertical < 0 )
        {
            if ( input_horizontal * facing > 0 )
                set_action(212);
            else
                set_action(211);
            return;
        }
        ++work_short_0;
        if ((input_horizontal * facing <= 0 && work_short_0 > 5) || work_short_0 > 60)
        {
            set_action(204);
            return;
        }
    LABEL_174:
        if ( sequence_entry(1) )
        {
            velocity_x = 15.0;
            v211 = (unsigned char)facing;
            v187 = position_y + 80.0;
            v237 = (double)(30 * (char)v211) + position_x;
            emit_effect(125, v237, v187, v211, 1);
            v238 = position_y + 80.0;
            emit_effect(126, position_x, v238, facing, 1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    case 201:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x + 1.75;
        if ( velocity_x > 0.0 )
            velocity_x = 0.0;
        if ( !(sequence_time % 5) )
        {
            emit_effect(124,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 100U),
                (float)(mt19937_next_u32() % 200U) + position_y,
                (unsigned char)-facing, 1);
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action(0);
            velocity_x = 0.0;
            return;
        }
        if ( !frame_timer && frame_index == 1 )
        {
            velocity_x = -25.0;
            v242 = position_y + 80.0;
            emit_effect(125, position_x, v242, (unsigned char)-(unsigned char)facing, 1);
            v243 = position_y + 80.0;
            emit_effect(126, position_x, v243, (unsigned char)-(unsigned char)facing, 1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    case 202:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(10);
            return;
        }
        if ( (sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5) )
        {
            emit_effect(
                124,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                (unsigned char)facing,
                1);
        }
        advance_frame_and_dispatch();
        if ( !sequence_index && !frame_timer && frame_index == 1 )
        {
            velocity_x = 10.0;
            velocity_y = 5.0;
            acceleration_y = 0.5;
            v214 = (unsigned char)facing;
            v190 = position_y + 110.0;
            v247 = (double)(80 * (char)v214) + position_x;
            emit_effect(125, v247, v190, v214, 1);
            v248 = position_y + 110.0;
            emit_effect(126, position_x, v248, facing, 1);
            dispatch_indexed_event_member(0x1Fu);
        }
        if ( sequence_entry(2) )
        {
            face_opponent_and_flip_horizontal_velocity();
        }
        return;
    case 203:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(10);
            return;
        }
        if ( sequence_index < 3 && !(sequence_time % 5) )
        {
            emit_effect(
                124,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                (unsigned char)-(unsigned char)facing,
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
                v251 = position_y + 120.0;
                emit_effect(125, position_x, v251, (unsigned char)-(unsigned char)facing, 1);
                v252 = position_y + 120.0;
                emit_effect(126, position_x, v252, (unsigned char)-(unsigned char)facing, 1);
                dispatch_indexed_event_member(0x1Fu);
            }
            if ( sequence_entry(2) )
            {
                face_opponent_and_flip_horizontal_velocity();
            }
        }
        return;
    case 204:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.75;
        if ( velocity_x < 0.0 )
        {
            velocity_x = 0.0;
            carry_dash_momentum = 0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action(0);
            carry_dash_momentum = 0;
        }
        return;
    case 208:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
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
        emit_effect(63, position_x, position_y, facing, 1);
        return;
    case 209:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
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
        emit_effect(63, position_x, position_y, facing, 1);
        return;
    case 210:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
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
                emit_effect(63, position_x, position_y, facing, 1);
                return;
            }
        }
    case 211:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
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
                emit_effect(63, position_x, position_y, facing, 1);
                return;
            }
        }
    case 212:
    case 221:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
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
            emit_effect(63, position_x, position_y, facing, 1);
            return;
        }
    case 214: {
            if (advance_frame_and_dispatch()) { set_action(9); return; }
            if (!sequence_time) {
                if (!frame_timer && !frame_index && sequence_index == 1)
                    dispatch_indexed_event_member(31);
                if (sequence_entry(6)) {
                    set_action(9); return;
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
                work_short_2 = static_cast<short>(work_short_1 - static_cast<short>(static_cast<int>(work_float_1)));
                if (work_short_2 > 180) work_short_2 -= 360;
                if (work_short_2 < -180) work_short_2 += 360;
                if (work_short_2 > 0) {
                    if (weather == WEATHER_SUNNY) work_float_1 = static_cast<float>(work_float_1 + 1.0);
                    else work_float_1 = static_cast<float>(work_float_1 + 0.25);
                }
                if (work_short_2 < 0) {
                    if (weather == WEATHER_SUNNY) work_float_1 = static_cast<float>(work_float_1 - 1.0);
                    else work_float_1 = static_cast<float>(work_float_1 - 0.25);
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
                    emit_effect(125,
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
                    set_action(215);
                } else {
                    set_action(10);
                    zero_velocity_acceleration();
                }
            }
            return;
        }
    case 215:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        return;
    case 220:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
        LABEL_99:
            set_action(10);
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
            v216 = (unsigned char)facing;
            emit_effect(63, position_x, position_y, v216, 1);
        }
        return;
    case 222:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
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
                emit_effect(63, position_x, position_y, facing, 1);
                return;
            }
        }
    case 223:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if ( sequence_index == 1 )
        {
            if ( !(sequence_time % 5) )
            {
                emit_effect(
                    124,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    (unsigned char)facing,
                    1);
            }
            ++work_short_0;
            if ( (input_horizontal * facing <= 0
                && work_short_0 > 15)
                || work_short_0 > 60 )
            {
                set_action(204);
                return;
            }
        }
        if ( sequence_entry(1) )
        {
            velocity_x = 7.5;
            v219 = (unsigned char)facing;
            v194 = position_y + 80.0;
            v269 = (double)(30 * (char)v219) + position_x;
            emit_effect(125, v269, v194, v219, 1);
            v270 = position_y + 80.0;
            emit_effect(126, position_x, v270, facing, 1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    case 224:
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
                124,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                (unsigned char)-(unsigned char)facing,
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
        else if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action(0);
            velocity_x = 0.0;
        }
        else if ( sequence_entry(1) )
        {
            velocity_x = -15.0;
            velocity_y = 5.0;
            acceleration_y = 0.75;
            v274 = position_y + 80.0;
            emit_effect(125, position_x, v274, (unsigned char)-(unsigned char)facing, 1);
            v275 = position_y + 80.0;
            emit_effect(126, position_x, v275, (unsigned char)-(unsigned char)facing, 1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    case 226:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(10);
            return;
        }
        else
        {
            if ( (sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5) )
            {
                emit_effect(
                    124,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    (unsigned char)facing,
                    1);
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(9);
            if ( !sequence_index && !frame_timer && frame_index == 1 )
            {
                work_short_0 = 0;
                velocity_x = 10.0;
                velocity_y = 5.0;
                acceleration_y = 0.5;
                v222 = (unsigned char)facing;
                v197 = position_y + 110.0;
                v279 = (double)(80 * (char)v222) + position_x;
                emit_effect(125, v279, v197, v222, 1);
                v280 = position_y + 110.0;
                emit_effect(126, position_x, v280, facing, 1);
                dispatch_indexed_event_member(0x1Fu);
            }
            if ( sequence_entry(2) )
            {
                face_opponent_and_flip_horizontal_velocity();
            }
        }
        return;
    case 225:
        velocity_y = velocity_y - acceleration_y;
        if ( !(unsigned char)has_crossed_stage_surface_while_descending() )
        {
            if ( sequence_index < 3 && !(sequence_time % 5) )
            {
                emit_effect(
                    124,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    (unsigned char)-(unsigned char)facing,
                    1);
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(9);
            if ( !sequence_time )
            {
                if ( !frame_timer && !frame_index && sequence_index == 1 )
                {
                    velocity_x = -10.0;
                    velocity_y = 5.0;
                    acceleration_y = 0.5;
                    v283 = position_y + 120.0;
                    emit_effect(125, position_x, v283, (unsigned char)-(unsigned char)facing, 1);
                    v284 = position_y + 120.0;
                    emit_effect(126, position_x, v284, (unsigned char)-(unsigned char)facing, 1);
                    dispatch_indexed_event_member(0x1Fu);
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
            set_action(10);
            return;
        }
    case 300:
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
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(0);
            if ( !frame_timer && frame_index == 2 )
            {
                dispatch_indexed_event_member(0x1Cu);
                carry_dash_momentum = 0;
            }
        }
        return;

    case 301:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !frame_timer && frame_index == 4 )
            velocity_x = 5.0;
        if ( !frame_timer && frame_index == 3 )
        {
            velocity_x = 10.0;
            dispatch_indexed_event_member(0x1Bu);
            carry_dash_momentum = 0;
        }
        if ( frame_index <= 3 )
            return;
        velocity_x = velocity_x - 1.0;
        if ( velocity_x < 0.0 )
            velocity_x = 0.0;
        return;
    case 302:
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
        if (advance_frame_and_dispatch()) { set_action(0); return; }
        if (sequence_entry(1)) { set_action(0); return; }
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 4 )
            {
                if ( work_flag_0 == 1 )
                {
                    next_sequence_block();
                    v59 = (unsigned char)facing;
                    v199 = position_y + 106.0;
                    v291 = (double)(70 * (char)v59) + position_x;
                    emit_effect(62, v291, v199, v59, 1);
                }
                else
                {
                    velocity_x = 20.0;
                    carry_dash_momentum = 0;
                }
            }
            if ( !frame_timer && frame_index == 5 )
            {
                dispatch_indexed_event_member(0x1Du);
                v475[0] = 0.0;
                v475[1] = 0.0;
                v475[2] = 0.0;
                spawn_owned_object_via_manager(848,
                    position_x,
                    position_y,
                    (unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(v475),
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
            dispatch_indexed_event_member(0x1Du);
            v469[0] = 0.0;
            v469[1] = 0.0;
            v469[2] = 0.0;
            spawn_owned_object_via_manager(848,
                position_x,
                position_y,
                (unsigned char)facing,
                1,
                reinterpret_cast<const unsigned *>(v469),
                3);
        }
        if ( frame_index >= 2 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case 303:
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
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(2);
            if ( !frame_timer && frame_index == 1 )
                dispatch_indexed_event_member(0x1Cu);
        }
        return;
    case 304:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action(0);
            return;
        }
        if ( sequence_entry(1) )
        {
            set_action(0);
            return;
        }
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 5 )
            {
                if ( work_flag_0 == 1 )
                {
                    next_sequence_block();
                    v63 = (unsigned char)facing;
                    v200 = position_y + 118.0;
                    v297 = position_x - 95 * (char)v63;
                    emit_effect(62, v297, v200, v63, 1);
                }
                else
                {
                    velocity_x = 10.0;
                    carry_dash_momentum = 0;
                }
            }
            if ( !frame_timer && frame_index == 6 )
            {
                dispatch_indexed_event_member(0x1Du);
                v483[0] = 0.0;
                v483[1] = 0.0;
                v483[2] = 1.0;
                spawn_owned_object_via_manager(848,
                    position_x,
                    position_y,
                    (unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(v483),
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
            dispatch_indexed_event_member(0x1Du);
        }
        if ( !frame_timer && frame_index == 2 )
        {
            v471[0] = 0.0;
            v471[1] = 0.0;
            v471[2] = 1.0;
            spawn_owned_object_via_manager(848,
                position_x,
                position_y,
                (unsigned char)facing,
                1,
                reinterpret_cast<const unsigned *>(v471),
                3);
        }
        if ( frame_index >= 2 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case 305:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            {
                set_action(0);
                return;
            }
        }
        if ( sequence_index )
            goto LABEL_636;
        if ( !frame_timer && frame_index == 3 )
            dispatch_indexed_event_member(0x1Cu);
        if ( frame_index < 4 )
        {
        LABEL_636:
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
                dispatch_indexed_event_member(0x1Bu);
            }
        }
        return;
    case 306:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(9);
        if ( !frame_timer && frame_index == 3 )
            dispatch_indexed_event_member(0x1Bu);
        return;
    case 307:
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
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(0);
            if ( sequence_entry(1) )
            {
                set_action(9);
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
                        dispatch_indexed_event_member(0x1Du);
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
    case 308:
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action(10);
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            dispatch_indexed_event_member(0x1Du);
            velocity_y = -40.0;
            velocity_x = 0.0;
        }
        return;
    case 309:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(9);
        if ( !frame_timer && frame_index == 3 )
        {
            dispatch_indexed_event_member(0x1Du);
            velocity_y = 16.0;
            velocity_x = 3.0;
            acceleration_y = 0.75;
        }
        if ( sequence_index == 1 && sequence_time >= 15 )
        {
            set_action(9);
            return;
        }
        return;
    case 310:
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
                dispatch_indexed_event_member(0x1Bu);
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
            v441 = velocity_y + position_y;
            if ( stage_surface_height_at_x(this) >= v441 )
            {
                velocity_y = 0.0;
                position_y = stage_surface_height_at_x(this);
                set_action(9);
                return;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action(9);
            return;
        }
        return;
    case 311:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(2);
        if ( !frame_timer && frame_index == 2 )
        {
            dispatch_indexed_event_member(0x1Du);
            velocity_x = 10.0;
        }
        if ( frame_index >= 3 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case 320:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(0) )
            return;
        if ( frame_index > 1 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !frame_timer && frame_index == 2 )
        {
            dispatch_indexed_event_member(0x1Cu);
            carry_dash_momentum = 0;
        }
        return;
    case 321:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_directional_high_jump(1) )
        {
            if ( frame_index > 3 )
            {
                velocity_x = velocity_x - 0.5;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(0);
            if ( !frame_timer && frame_index == 3 )
            {
                dispatch_indexed_event_member(0x1Cu);
                velocity_x = 7.5;
                carry_dash_momentum = 0;
            }
        }
        return;
    case 322:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_directional_high_jump(1) )
        {
            if ( frame_index > 5 )
            {
                velocity_x = velocity_x - 3.0;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(0);
            if ( !frame_timer )
            {
                if ( frame_index == 5 )
                    velocity_x = 15.0;
                if ( !frame_timer && frame_index == 6 )
                {
                    dispatch_indexed_event_member(0x1Du);
                    carry_dash_momentum = 0;
                }
            }
        }
        return;
    case 323:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_directional_high_jump(1) )
            return;
        if ( frame_index > 3 )
        {
            velocity_x = velocity_x - 3.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( frame_timer )
            return;
        if ( frame_index == 3 )
            velocity_x = 15.0;
        if ( frame_timer || frame_index != 2 )
            return;
        dispatch_indexed_event_member(0x1Du);
        carry_dash_momentum = 0;
        return;
    case 400:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_time )
            goto LABEL_778;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action(0);
            return;
        }
    LABEL_778:
        if ( !frame_timer && frame_index == 3 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            v495[0] = 35.0;
            v495[1] = 40.0;
            v495[2] = 0.0;
            v495[3] = 5.0;
            v495[4] = 0.0;
            v174 = (unsigned char)facing;
            v153 = position_y + 210.0;
            v311 = position_x - 80 * (char)v174;
            spawn_owned_object_via_manager(800, v311, v153, v174, 1, reinterpret_cast<const unsigned *>(v495), 5);
        }
        return;
    case 401:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_time )
            goto LABEL_790;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action(0);
            return;
        }
    LABEL_790:
        if ( !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            v492[0] = -35.0;
            v492[1] = 40.0;
            v492[2] = 0.0;
            v492[3] = 5.0;
            v492[4] = 0.0;
            v67 = (unsigned char)facing;
            v154 = position_y + 25.0;
            v313 = position_x - 150 * (char)v67;
            spawn_owned_object_via_manager(800, v313, v154, v67, 1, reinterpret_cast<const unsigned *>(v492), 5);
        }
        return;
    case 402:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(2);
        if ( sequence_time )
            goto LABEL_802;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action(0);
            return;
        }
    LABEL_802:
        if ( !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            v493[0] = -120.0;
            v493[1] = 30.0;
            v493[2] = 0.0;
            v493[3] = 5.0;
            v493[4] = -25.0;
            v68 = (unsigned char)facing;
            v155 = position_y + 25.0;
            v315 = (double)(170 * (char)v68) + position_x;
            spawn_owned_object_via_manager(800, v315, v155, v68, 1, reinterpret_cast<const unsigned *>(v493), 5);
        }
        return;
    case 404:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            {
                set_action(9);
                return;
            }
        }
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            v494[0] = 70.0;
            v494[1] = 30.0;
            v494[2] = 0.0;
            v494[3] = 5.0;
            v494[4] = 10.0;
            v69 = (unsigned char)facing;
            v156 = position_y + 225.0;
            v317 = position_x - 45 * (char)v69;
            spawn_owned_object_via_manager(800, v317, v156, v69, 1, reinterpret_cast<const unsigned *>(v494), 5);
        }
        return;
    case 406:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            {
                set_action(9);
                return;
            }
        }
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            consume_spirit(200, 45);
            charge_card_gauge(50);
            v496[0] = 70.0;
            v496[1] = 30.0;
            v496[2] = 0.0;
            v496[3] = 5.0;
            v496[4] = 60.0;
            v70 = (unsigned char)facing;
            v157 = position_y + 225.0;
            v319 = position_x - 45 * (char)v70;
            spawn_owned_object_via_manager(800, v319, v157, v70, 1, reinterpret_cast<const unsigned *>(v496), 5);
        }
        return;
    case 408:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.75;
        if ( velocity_x < 0.0 )
            velocity_x = 0.0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !frame_timer )
        {
            if ( frame_index == 4 )
                velocity_x = 25.5;
            if ( !frame_timer && frame_index == 5 )
                dispatch_indexed_event_member(0x1Du);
        }
        return;
    case 409:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action(10);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if ( !(unsigned char)advance_frame_and_dispatch() )
            return;
        set_action(9);
        return;
    case 410:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        return;
    case 411:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 && sequence_time >= 15 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_DASH;
            consume_spirit(200, 60);
        }
        return;
    case 412:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_DELAYED_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        return;
    case 414:
        v71 = 4;
        if ( sequence_index == v71 )
            resolve_stage_surface_landing_transition();
        if ( sequence_index < v71 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                select_sequence(v71);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( sequence_index < 2 && !input_c )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        v73 = sequence_time;
        if ( v73 || frame_timer || frame_index || sequence_index != 4 )
        {
            if ( sequence_index == 2 && v73 >= 24 )
            {
                next_sequence_block();
                acceleration_y = 0.60000002;
            }
            return;
        }
        {
            set_action(9);
            return;
        }
    case 415:
        v71 = 3;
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
                select_sequence(v71);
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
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
            set_action(9);
            return;
        }
    case 416:
        v71 = 4;
        if ( sequence_index == v71 )
            resolve_stage_surface_landing_transition();
        if ( sequence_index < v71 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                select_sequence(v71);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( sequence_index < 2 && !input_c )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            phantom_command_status = 1;
            phantom_command = PHANTOM_DELAYED_SPIRAL_SHOT;
            consume_spirit(200, 60);
        }
        v73 = sequence_time;
        if ( !v73 && !frame_timer && !frame_index && sequence_index == 4 )
        {
            set_action(9);
            return;
        }
        if ( sequence_index == 2 && v73 >= 24 )
        {
            next_sequence_block();
            acceleration_y = 0.60000002;
        }
        return;
    case 418:
        resolve_stage_surface_landing_transition();
        if ( frame_index >= 8 )
        {
            velocity_x = velocity_x - 1.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !frame_timer && frame_index == 6 )
    LABEL_843:
        dispatch_indexed_event_member(0x1Du);
        return;
    case 500:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( frame_timer || frame_index != 3 )
            return;
        *(float *)&v462 = 0.0;
        v224 = &v462;
        v175 = (unsigned char)facing;
        v158 = position_y + 150.0;
        v323 = (double)(30 * (char)v175) + position_x;
        v76 = v323;
        v147 = v76;
        spawn_owned_object_via_manager(810, v147, v158, v175, 1, reinterpret_cast<const unsigned *>(v224), 1);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(3);
        emit_effect(127,
            position_x,
            position_y,
            (unsigned char)facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case 501:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( frame_timer || frame_index != 3 )
            return;
        v461 = 0.0;
        v224 = (int *)&v461;
        v175 = (unsigned char)facing;
        v158 = position_y + 150.0;
        v325 = (double)(30 * (char)v175) + position_x;
        v76 = v325;
        v147 = v76;
        spawn_owned_object_via_manager(810, v147, v158, v175, 1, reinterpret_cast<const unsigned *>(v224), 1);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(3);
        emit_effect(127,
            position_x,
            position_y,
            (unsigned char)facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case 505:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( frame_timer || frame_index != 6 )
            return;
        dash_params[0] = 15.0;
        dash_params[1] = 0.0;
        dash_params[2] = 0.0;
        if ( skill_levels[4] >= 2 )
            dash_params[2] = 3.0;
        v225 = (int *)dash_params;
        v176 = (unsigned char)facing;
        v159 = position_y;
        v326 = (double)(80 * (char)v176) + position_x;
        v77 = v326;
        v148 = v77;
        spawn_owned_object_via_manager(815, v148, v159, v176, 1, reinterpret_cast<const unsigned *>(v225), 3);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(7);
        emit_effect(127,
            position_x,
            position_y,
            (unsigned char)facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case 506:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( frame_timer || frame_index != 6 )
            return;
        high_dash_params[0] = 25.0;
        high_dash_params[1] = 0.0;
        high_dash_params[2] = 0.0;
        if ( skill_levels[4] >= 2 )
            high_dash_params[2] = 3.0;
        v225 = (int *)high_dash_params;
        v176 = (unsigned char)facing;
        v159 = position_y;
        v327 = (double)(80 * (char)v176) + position_x;
        v77 = v327;
        v148 = v77;
        spawn_owned_object_via_manager(815, v148, v159, v176, 1, reinterpret_cast<const unsigned *>(v225), 3);
        attack_state.collision_result = th105::CollisionHitConfirm;
        dispatch_character_wave_handle(7);
        emit_effect(127,
            position_x,
            position_y,
            (unsigned char)facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case 510:
    case 511:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if ( sequence_index == 1 || sequence_index == 2 )
        {
            if ( !work_short_0 )
                consume_spirit(200, 120);
            if ( work_short_0 % 4 == 0 )
            {
                dispatch_character_wave_handle(0xDu);
                v489[0] = 0.0;
                v489[1] = (double)work_short_0 + 30.0;
                v489[2] = 0.0;
                v80 = (unsigned char)facing;
                v160 = position_y + 74.0;
                v329 = (double)(170 * (char)v80) + position_x;
                spawn_owned_object_via_manager(820, v329, v160, v80, 1, reinterpret_cast<const unsigned *>(v489), 2);
            }
            ++work_short_0;
        }
        if ( sequence_index == 1 && sequence_time >= 16 || sequence_index == 2 && sequence_time >= 16 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(4) )
        {
            set_action(0);
            return;
        }
        return;
    case 520:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer && frame_index == 3 )
        {
            v473[0] = 0.0;
            v473[1] = 0.0;
            v473[2] = 0.0;
            spawn_owned_object_via_manager(811,
                position_x,
                position_y,
                (unsigned char)facing,
                1,
                reinterpret_cast<const unsigned *>(v473),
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
            emit_effect(127,
                position_x,
                position_y,
                (unsigned char)facing,
                -1);
        }
        return;
    case 521:
        if ( !sequence_index || sequence_index == 3 )
        {
            resolve_stage_surface_landing_transition();
        }
        attack_state.skill_index = 1;
        if ( !input_b )
            work_flag_0 = 0;
        if ( sequence_time || frame_timer || frame_index )
            goto LABEL_1020;
        if ( !sequence_index )
        {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 15.0;
            v85 = (unsigned char)facing;
            v331 = (double)(200 * (char)v85) + position_x;
            emit_effect(128, v331, position_y, v85, -1);
        LABEL_1020:
            if ( !sequence_index )
            {
                velocity_x = velocity_x - 0.75;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
        }
        if ( sequence_index != 1 && sequence_index != 2 )
            goto LABEL_1770;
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
        LABEL_1770:
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(0);
            if ( !sequence_index && !frame_timer )
            {
                if ( frame_index == 3 )
                {
                    dispatch_character_wave_handle(4u);
                    v488[0] = 0.0;
                    v488[1] = 0.0;
                    v488[2] = 1.0;
                    spawn_owned_object_via_manager(811,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(v488),
                        3);
                }
                if ( !frame_timer && frame_index == 14 )
                {
                    v467[0] = 0.0;
                    v467[1] = 0.0;
                    v467[2] = 0.0;
                    spawn_owned_object_via_manager(811,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(v467),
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
                emit_effect(127,
                    position_x,
                    position_y,
                    (unsigned char)facing,
                    -1);
            }
        }
        return;
    case 525:
        if ( !sequence_index || sequence_index == 2 || sequence_index == 3 || sequence_index == 4 || sequence_index == 1 && frame_index >= 6 )
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ( !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action(0);
            return;
        }
        if ( sequence_entry(1) )
        {
            set_action(0);
            return;
        }
        if ( sequence_entry(2) )
        {
            set_action(0);
            return;
        }
        if ( sequence_entry(3) )
        {
            set_action(0);
            return;
        }
        if ( sequence_entry(4) )
        {
            set_action(0);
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
                attack_state.opponent->set_action(100);
                attack_state.opponent->zero_velocity_acceleration();
                attack_state.opponent->facing = -facing;
                v334 = (double)(95 * facing) + position_x;
                attack_state.opponent->position_x = v334;
                attack_state.opponent->position_y = position_y;
            }
        }
        if ( sequence_index == 1 && !frame_timer )
        {
            if ( frame_index == 1 )
            {
                attack_state.opponent->set_action(102);
                v335 = (double)(55 * facing) + position_x;
                attack_state.opponent->position_x = v335;
            }
            if ( !frame_timer )
            {
                if ( frame_index == 2 )
                {
                    v336 = (double)(25 * facing) + position_x;
                    attack_state.opponent->position_x = v336;
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 3 )
                    {
                        v337 = (double)(20 * facing) + position_x;
                        attack_state.opponent->position_x = v337;
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 4 )
                        {
                            attack_state.opponent->set_action(100);
                            v338 = (double)(25 * facing) + position_x;
                            attack_state.opponent->position_x = v338;
                        }
                        if ( !frame_timer )
                        {
                            if ( frame_index == 5 )
                            {
                                if ( attack_state.opponent->attack_state.health <= 0 )
                                {
                                    attack_state.opponent->position_x = (double)(45 * facing) + position_x;
                                    attack_state.opponent->attack_state.hit_velocity_x = -10.0;
                                    attack_state.opponent->attack_state.hit_velocity_y = 7.5;
                                    attack_state.opponent->set_action(71);
                                    attack_state.opponent->facing = -facing;
                                }
                                else
                                {
                                    attack_state.opponent->set_action(53);
                                    v339 = (double)(45 * facing) + position_x;
                                    attack_state.opponent->position_x = v339;
                                }
                            }
                            if ( !frame_timer && frame_index == 7 && work_flag_0 )
                            {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action(529);
                            }
                        }
                    }
                }
            }
        }
        return;
    case 526:
        if ( !sequence_index || sequence_index == 1 && frame_index >= 6 )
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ( !input_c )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action(0);
            return;
        }

        if ( sequence_entry(1) )
        {
            set_action(0);
            return;
        }
        if ( sequence_entry(2) )
        {
            set_action(0);
            return;
        }
        if (sequence_entry(3)) { set_action(0); return; }
        if (sequence_entry(4)) { set_action(0); return; }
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
                attack_state.opponent->set_action(100);
                attack_state.opponent->zero_velocity_acceleration();
                attack_state.opponent->facing = -facing;
                v340 = (double)(95 * facing) + position_x;
                attack_state.opponent->position_x = v340;
                attack_state.opponent->position_y = position_y;
            }
        }
        if ( sequence_index == 1 && !frame_timer )
        {
            if ( frame_index == 1 )
            {
                attack_state.opponent->set_action(102);
                v341 = (double)(55 * facing) + position_x;
                attack_state.opponent->position_x = v341;
            }
            if ( !frame_timer )
            {
                if ( frame_index == 2 )
                {
                    v342 = (double)(25 * facing) + position_x;
                    attack_state.opponent->position_x = v342;
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 3 )
                    {
                        v343 = (double)(20 * facing) + position_x;
                        attack_state.opponent->position_x = v343;
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 4 )
                        {
                            // Target keeps the signed facing_value product as an integer FISUB operand.
                            v344 = position_x - (5 * facing);
                            attack_state.opponent->position_x = v344;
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
                                    attack_state.opponent->set_action(71);
                                    attack_state.opponent->facing = facing;
                                }
                                else
                                {
                                    attack_state.opponent->set_action(53);
                                    v345 = position_x - (25 * facing);
                                    attack_state.opponent->position_x = v345;
                                }
                            }
                            if ( !frame_timer && frame_index == 7 && work_flag_0 )
                            {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action(529);
                            }
                        }
                    }
                }
            }
        }
        return;
    case 529:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_time )
            goto LABEL_1174;
        if ( !frame_timer && !frame_index && sequence_index == 1 )
        {
            velocity_x = 25.0;
            velocity_y = 8.5;
            acceleration_y = 0.85000002;
            dispatch_indexed_event_member(0x1Du);
        }
        if ( sequence_time )
            goto LABEL_1174;
        if ( !frame_timer )
        {
            if ( !frame_index && sequence_index == 2 )
            {
                set_action(9);
                return;
            }
        LABEL_1174:
            if ( !frame_timer && frame_index == 4 )
                dispatch_indexed_event_member(0x1Cu);
        }
        return;
    case 530:
    case 531:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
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
                        v486[0] = 60.0;
                        v486[1] = 0.0;
                        v486[2] = 0.0;
                        v95 = (unsigned char)facing;
                        v161 = position_y + 115.0;
                        v348 = (double)(150 * (char)v95) + position_x;
                        spawn_owned_object_via_manager(821, v348, v161, v95, 1, reinterpret_cast<const unsigned *>(v486), 3);
                    }
                }
            }
            return;
        }
        if ( sequence_index != 1 )
            return;
        {
            set_action(0);
            return;
        }
    case 540: {
            if (sequence_index == 0 || sequence_index == 1 ||
                (sequence_index == 2 && frame_index <= 2) || sequence_index == 4)
            resolve_stage_surface_landing_transition();
            attack_state.skill_index = 2;
            if (!input_b) work_flag_0 = 0;
            if (advance_frame_and_dispatch()) set_action(0);
            if (sequence_entry(1) || sequence_entry(2) || sequence_entry(5)) {
                set_action(0); return;
            }
            if (sequence_index == 0) {
                if (frame_index >= 6) velocity_x -= 0.5;
                if (velocity_x < 0.0f) velocity_x = 0.0f;
                if (!frame_timer && frame_index == 4) {
                    consume_spirit(200, 120);
                    charge_card_gauge(25);
                    v477[0] = 0.0f; v477[1] = 0.0f; v477[2] = 0.0f;
                    spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, reinterpret_cast<const unsigned *>(v477), 3);
                    velocity_x = 12.5f;
                    emit_effect(128,
                        static_cast<float>(100 * facing) + position_x, position_y, facing, -1);
                    dispatch_character_wave_handle(5);
                }
            }
            if (sequence_index == 1) {
                if (frame_index >= 3) velocity_x -= 1.0;
                if (velocity_x < 0.0f) velocity_x = 0.0f;
                if (!frame_timer && frame_index == 3) {
                    v484[0] = 0.0f; v484[1] = 0.0f; v484[2] = 1.0f;
                    spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, reinterpret_cast<const unsigned *>(v484), 3);
                    velocity_x = 12.5f;
                    emit_effect(127, position_x, position_y, facing, -1);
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
                        emit_effect(127, position_x, position_y, facing, -1);
                    }
                    if (!frame_timer && frame_index == 7) {
                        dispatch_character_wave_handle(6);
                        charge_card_gauge(25);
                        v479[0] = 0.0f; v479[1] = 0.0f; v479[2] = 2.0f;
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, reinterpret_cast<const unsigned *>(v479), 3);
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
                        emit_effect(127, position_x, position_y, facing, -1);
                    }
                    if (!frame_timer && frame_index == 7) {
                        dispatch_character_wave_handle(6);
                        charge_card_gauge(25);
                        v485[0] = 0.0f; v485[1] = 0.0f; v485[2] = 2.0f;
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, reinterpret_cast<const unsigned *>(v485), 3);
                    }
                }
            }
            return;
        }
    case 545:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if ( !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        v101 = sequence_time;
        if ( !v101 && !frame_timer && !frame_index && sequence_index == 1 )
        {
            set_action(0);
            return;
        }
        if ( !sequence_index )
        {
            if ( frame_index <= 7 && !(sequence_time % 5) && velocity_x > 0.0 )
                emit_effect(127,
                position_x,
                position_y,
                (unsigned char)facing,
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
                    v490[0] = 0.0;
                    v490[1] = 0.0;
                    v490[2] = 0.0;
                    v490[3] = 1.0;
                    spawn_owned_object_via_manager(817,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(v490),
                        4);
                }
                if ( !frame_timer && frame_index == 7 )
                    velocity_x = velocity_x * 0.5;
            }
        }
        return;
    case 546:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        v102 = sequence_time;
        if ( !v102 && !frame_timer && !frame_index && sequence_index == 1 )
        {
            set_action(0);
            return;
        }
        if ( !sequence_index )
        {
            if ( frame_index <= 7 && !(sequence_time % 5) && velocity_x > 0.0 )
                emit_effect(127,
                position_x,
                position_y,
                (unsigned char)facing,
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
                    v491[0] = 0.0;
                    v491[1] = 0.0;
                    v491[2] = 0.0;
                    v491[3] = 1.5;
                    spawn_owned_object_via_manager(817,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(v491),
                        4);
                }
                if ( !frame_timer && frame_index == 7 )
                    velocity_x = velocity_x * 0.5;
            }
        }
        return;
    case 560:
    case 561:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 && sequence_time >= 15 )
        {
            next_sequence_block();
        }
        else
        {
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(0);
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

    case 565:
    case 566:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            phantom_command_status = 1;
            phantom_command = PHANTOM_SHOT_BARRAGE;
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
        }
        return;
    case 570:
    case 571:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_entry(1) )
        {
            phantom_command_status = 1;
            phantom_command = PHANTOM_ANGLE_SWEEP;
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
        }
        return;
    case 600:
        if ( frame_index <= 6 || frame_index >= 11 )
            resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( work_short_0 )
            goto LABEL_1769;
        if ( attack_state.collision_result == th105::CollisionHitConfirm )
        {
            work_short_0 = 1;
            v481[0] = 0.0;
            v481[1] = 0.0;
            v481[2] = 0.0;
            v350 = position_y + 100.0;
            spawn_owned_object_via_manager(850,
                position_x,
                v350,
                (unsigned char)facing,
                1,
                reinterpret_cast<const unsigned *>(v481),
                3);
            dispatch_character_wave_handle(0x33u);
        }
        if ( work_short_0 || !attack_state.collision_result )
        {
        LABEL_1769:
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action(0);
            if ( !sequence_index )
            {
                if ( !frame_timer && frame_index == 5 )
                {
                    pending_time_stop = 40;
                    dispatch_indexed_event_member(0x17u);
                    v104 = (unsigned char)facing;
                    v201 = position_y + 107.0;
                    v352 = (double)(20 * (char)v104) + position_x;
                    emit_effect(115, v352, v201, v104, 1);
                    dispatch_indexed_sequence_window(0, 2, 0x3C);
                    advance_secondary_event_effect_cycle();
                }
                if ( !frame_timer && frame_index == 7 )
                {
                    velocity_x = 30.0;
                    int face_opponent = (unsigned char)facing;
                    v353 = (double)(200 * (char)face_opponent) + position_x;
                    emit_effect(128, v353, position_y, face_opponent, -1);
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
                    scale_x = scale_x - static_cast<double>(0.2f);
                    scale_y = static_cast<double>(0.2f) + scale_y;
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
    case 601:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 2 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v110 = (unsigned char)facing;
                v202 = position_y + 87.0;
                v358 = (double)(63 * (char)v110) + position_x;
                emit_effect(115, v358, v202, v110, 1);
                dispatch_indexed_sequence_window(0, 3, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer )
            {
                if ( frame_index == 3 )
                {
                    v487[0] = 0.0;
                    v487[1] = 0.0;
                    v487[2] = 0.0;
                    spawn_owned_object_via_manager(851,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(v487),
                        3);
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 10 )
                        dispatch_character_wave_handle(0x34u);
                    if ( !frame_timer && frame_index == 11 )
                    {
                        v359 = 0.0;
                        do
                        {
                            // Target adds 22.5 to index*45 before adding the unsigned random roll.
                            v458[0] = (float)(unsigned int)selector_random_roll(0x12u) + (v359 * 45.0 + 22.5);
                            v458[1] = 20.0;
                            v458[2] = 2.0;
                            // The target sends unordered angles to the outside path as well.
                            if ( !(v458[0] >= 0.0 && v458[0] <= 180.0) )
                            {
                                v177 = (unsigned char)facing;
                                spawn_owned_object_via_manager(821,
                                    (float)((double)(175 * (char)v177) + position_x),
                                    position_y,
                                    v177, -1, reinterpret_cast<const unsigned *>(v458), 3);
                            }
                            else
                            {
                                v177 = (unsigned char)facing;
                                spawn_owned_object_via_manager(821,
                                    (float)((double)(150 * (char)v177) + position_x),
                                    position_y,
                                    v177, 1, reinterpret_cast<const unsigned *>(v458), 3);
                            }
                            v359 = v359 + 1.0;
                        }
                        while ( v359 < 8.0 );
                    }
                }
            }
        }
        return;
    case 602:
        // Target action602 shares the sequence-advance return with action415.
        resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( sequence_index == 1 && sequence_time >= 40 )
        {
            { next_sequence_block(); return; }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_time )
        {
            if ( !frame_timer && !frame_index && sequence_index == 1 )
            {
                sequence_time = 0;
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v380 = position_y + 100.0;
                emit_effect(115, position_x, v380, facing, 1);
                dispatch_indexed_sequence_window(0, 2, 0x3C);
                advance_secondary_event_effect_cycle();
                dispatch_character_wave_handle(0x36u);
            }
            if ( sequence_entry(3) )
            {
                phantom_mimic_ticks = 240;
                mimic_no_card_gain = 1;
                scatter_slash_params[0] = 0.0;
                scatter_slash_params[1] = 0.0;
                scatter_slash_params[2] = 0.0;
                v381 = position_y + 100.0;
                spawn_owned_object_via_manager(852,
                    position_x,
                    v381,
                    (unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(scatter_slash_params),
                    3);
                // Target converts each roll as unsigned before the float payload store.
                scatter_slash_params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                scatter_slash_params[2] = 1.0;
                v382 = position_y + 100.0;
                spawn_owned_object_via_manager(852,
                    position_x,
                    v382,
                    (unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(scatter_slash_params),
                    3);
                scatter_slash_params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                v383 = position_y + 100.0;
                spawn_owned_object_via_manager(852,
                    position_x,
                    v383,
                    (unsigned char)-(unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(scatter_slash_params),
                    3);
                // Target keeps one rounded float counter through this six-step loop.
                v360 = 0.0;
                do
                {
                    scatter_slash_params[0] = v360 * 60.0 + 30.0;
                    scatter_slash_params[1] = 15.0;
                    scatter_slash_params[2] = 2.0;
                    // The target sends unordered angles to the outside path as well.
                    if ( !(scatter_slash_params[0] >= 0.0 && scatter_slash_params[0] <= 180.0) )
                        spawn_owned_object_via_manager(821,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        -1,
                        reinterpret_cast<const unsigned *>(scatter_slash_params),
                        3);
                    else
                        spawn_owned_object_via_manager(821,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(scatter_slash_params),
                        3);
                    v360 = v360 + 1.0;
                }
                while ( v360 < 6.0 );
            }
        }
        return;
    case 603: {
            publish_texture_state(3, 2);
            if ( sequence_index == 5 || !sequence_index && ((v114 = frame_index, v114 <= 6) || v114 >= 10) )
                resolve_stage_surface_landing_transition();
            if (advance_frame_and_dispatch()) { set_action(0); return; }
            if (sequence_entry(1)) { set_action(0); return; }
            if (sequence_index == 0) {

                if ( attack_state.collision_result == th105::CollisionHitConfirm )
                {
                    v468[0] = 0.0;
                    v468[1] = 0.0;
                    v468[2] = 0.0;
                    spawn_owned_object_via_manager(853,
                        position_x,
                        static_cast<float>(position_y + 100.0),
                        facing,
                        1,
                        reinterpret_cast<const unsigned *>(v468),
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
                        dispatch_indexed_event_member(0x17u);
                        v116 = (unsigned char)facing;
                        v204 = position_y + 107.0;
                        v386 = (double)(20 * (char)v116) + position_x;
                        emit_effect(115, v386, v204, v116, 1);
                        dispatch_indexed_sequence_window(0, 5, 0x3C);
                        advance_secondary_event_effect_cycle();
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 7 )
                        {
                            velocity_x = 40.0;
                            v387 = (double)(200 * facing) + position_x;
                            emit_effect(128, v387, position_y, facing, -1);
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
                        cross_slash_params[0] = 0.0;
                        cross_slash_params[1] = 0.0;
                        cross_slash_params[2] = 2.0;
                        spawn_owned_object_via_manager(853,
                            attack_state.opponent->position_x,
                            static_cast<float>(attack_state.opponent->position_y + 100.0),
                            (unsigned char)facing,
                            1,
                            reinterpret_cast<const unsigned *>(cross_slash_params),
                            3);
                        cross_slash_params[2] = 1.0;
                        v120 = work_short_0;
                        if ( !v120 || v120 == 8 )
                            cross_slash_params[0] = 0.0;
                        v121 = work_short_0;
                        if ( v121 == 1 || v121 == 9 )
                            cross_slash_params[0] = 180.0;
                        v122 = work_short_0;
                        if ( v122 == 2 || v122 == 10 )
                            cross_slash_params[0] = 90.0;
                        v123 = work_short_0;
                        if ( v123 == 3 || v123 == 11 )
                            cross_slash_params[0] = 270.0;
                        v124 = work_short_0;
                        if ( v124 == 4 || v124 == 12 )
                            cross_slash_params[0] = 45.0;
                        v125 = work_short_0;
                        if ( v125 == 5 || v125 == 13 )
                            cross_slash_params[0] = 225.0;
                        v126 = work_short_0;
                        if ( v126 == 6 || v126 == 14 )
                            cross_slash_params[0] = 135.0;
                        v127 = work_short_0;
                        if ( v127 == 7 || v127 == 15 )
                            cross_slash_params[0] = 315.0;
                        v389 = 90.0 - cross_slash_params[0];
                        // Target adds peerY+100 before adding the sine contribution.
                        double v442 = lookup_orientation_sine_quantized_abs(v389) * 200.0 + (attack_state.opponent->position_y + 100.0);
                        v390 = 90.0 - cross_slash_params[0];
                        double v364 = lookup_orientation_cosine_quantized_abs(v390) * 200.0;
                        // Target prepares trailing spawn arguments before the remaining sine-Y/cosine-X calls.
                        spawn_owned_object_via_manager(853,
                            (v364 - lookup_orientation_cosine_quantized_abs(-cross_slash_params[0]) * 150.0) * (double)facing
                            + attack_state.opponent->position_x,
                            v442 - lookup_orientation_sine_quantized_abs(-cross_slash_params[0]) * 150.0,
                            facing, 1, reinterpret_cast<const unsigned *>(cross_slash_params), 3);
                        cross_slash_params[2] = 3.0;
                        // Target computes these coordinates within the spawn argument schedule.
                        spawn_owned_object_via_manager(853,
                            lookup_orientation_cosine_quantized_abs((float)(90.0 - cross_slash_params[0])) * 250.0 * (double)facing
                            + attack_state.opponent->position_x,
                            lookup_orientation_sine_quantized_abs((float)(90.0 - cross_slash_params[0])) * 250.0
                            + (attack_state.opponent->position_y + 100.0),
                            facing, 1, reinterpret_cast<const unsigned *>(cross_slash_params), 3);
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
                    v470[0] = -90.0;
                    v470[1] = 0.0;
                    v470[2] = 0.0;
                    spawn_owned_object_via_manager(853,
                        position_x,
                        static_cast<float>(position_y + 100.0),
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(v470),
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
    case 604:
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 2 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v129 = (unsigned char)facing;
                v205 = position_y + 87.0;
                v399 = (double)(63 * (char)v129) + position_x;
                emit_effect(115, v399, v205, v129, 1);
                dispatch_indexed_sequence_window(0, 4, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer )
            {
                if ( frame_index == 3 )
                {
                    v472[0] = 0.0;
                    v472[1] = 0.0;
                    v472[2] = 0.0;
                    spawn_owned_object_via_manager(854,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        reinterpret_cast<const unsigned *>(v472),
                        3);
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 10 )
                        dispatch_character_wave_handle(0x35u);
                    if ( !frame_timer && frame_index == 11 )
                    {
                        v365 = 0.0;
                        do
                        {
                            // Target adds 22.5 to index*45 before adding the unsigned random roll.
                            v459[0] = (float)(unsigned int)selector_random_roll(0x12u) + (v365 * 45.0 + 22.5);
                            v459[1] = 20.0;
                            v459[2] = 2.0;
                            // The target sends unordered angles to the outside path as well.
                            if ( !(v459[0] >= 0.0 && v459[0] <= 180.0) )
                            {
                                spawn_owned_object_via_manager(821,
                                    (double)(175 * (char)facing) + position_x,
                                    position_y,
                                    (unsigned char)facing,
                                    -1,
                                    reinterpret_cast<const unsigned *>(v459),
                                    3);
                            }
                            else
                            {
                                spawn_owned_object_via_manager(821,
                                    (double)(150 * (char)facing) + position_x,
                                    position_y,
                                    (unsigned char)facing,
                                    1,
                                    reinterpret_cast<const unsigned *>(v459),
                                    3);
                            }
                            v365 = v365 + 1.0;
                        }
                        while ( v365 < 8.0 );
                    }
                }
            }
        }
        return;
    case 605: {
            float flurry_params[3];
            resolve_stage_surface_landing_transition();
            publish_texture_state(3, 2);
            if ( sequence_index == 1 && sequence_time >= 16 )
            {
                next_sequence_block();
            }
            else
            {
                if ( (unsigned char)advance_frame_and_dispatch() )
                    set_action(0);
                if ( !sequence_time )
                {
                    if ( !frame_timer && !frame_index && sequence_index == 1 )
                    {
                        sequence_time = 0;
                        pending_time_stop = 40;
                        dispatch_indexed_event_member(0x17u);
                        v402 = position_y + 100.0;
                        emit_effect(115, position_x, v402, facing, 1);
                        dispatch_indexed_sequence_window(0, 2, 0x3C);
                        advance_secondary_event_effect_cycle();
                        dispatch_character_wave_handle(0x36u);
                    }
                    if ( sequence_entry(3) )
                    {
                        phantom_mimic_ticks = 600;
                        flurry_params[0] = 0.0;
                        flurry_params[1] = 0.0;
                        flurry_params[2] = 0.0;
                        v403 = position_y + 100.0;
                        spawn_owned_object_via_manager(855,
                            position_x,
                            v403,
                            (unsigned char)facing,
                            1,
                            reinterpret_cast<const unsigned *>(flurry_params),
                            3);
                        flurry_params[0] = (float)(unsigned int)selector_random_roll(0x258u);
                        flurry_params[2] = 1.0;
                        v404 = position_y + 100.0;
                        spawn_owned_object_via_manager(855,
                            position_x,
                            v404,
                            (unsigned char)facing,
                            1,
                            reinterpret_cast<const unsigned *>(flurry_params),
                            3);
                        flurry_params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                        v405 = position_y + 100.0;
                        spawn_owned_object_via_manager(855,
                            position_x,
                            v405,
                            (unsigned char)-(unsigned char)facing,
                            1,
                            reinterpret_cast<const unsigned *>(flurry_params),
                            3);
                        v366 = 0.0;
                        do
                        {
                            flurry_params[0] = (float)(unsigned int)selector_random_roll(0x168u);
                            flurry_params[1] = 0.0;
                            flurry_params[2] = 2.0;
                            v406 = position_y + 100.0;
                            spawn_owned_object_via_manager(855,
                                position_x,
                                v406,
                                (unsigned char)facing,
                                1,
                                reinterpret_cast<const unsigned *>(flurry_params),
                                3);
                            v366 = v366 + 1.0;
                        }
                        while ( v366 < 6.0 );
                    }
                }
            }
            return;
        }
    case 606:
        if ( frame_index <= 6 || frame_index >= 11 )
            resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( frame_index >= 7 && frame_index <= 10 )
        {
            if ( work_short_0 % 2 == 0 )
            {
                wave_params[0] = 10.0 - (float)(unsigned int)selector_random_roll(0x2Du);
                wave_params[1] = 0.0;
                wave_params[2] = 2.0;
                v443 = position_y + 20.0;
                work_float_0 = v443 - (float)(unsigned int)selector_random_roll(0x28u);
                spawn_owned_object_via_manager(856,
                    (float)(unsigned int)selector_random_roll(100) + position_x - 50.0,
                    work_float_0,
                    facing,
                    (unsigned char)(2 * (position_y >= work_float_0) - 1),
                    reinterpret_cast<const unsigned *>(wave_params), 3);
                wave_params[0] = 0.0;
                wave_params[1] = (double)work_short_0 * 0.0 + 45.0;
                wave_params[2] = 5.0;
                spawn_owned_object_via_manager(856,
                    position_x,
                    position_y,
                    (unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(wave_params),
                    3);
            }
            ++work_short_0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 5 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v134 = (unsigned char)facing;
                v208 = position_y + 107.0;
                v410 = (double)(20 * (char)v134) + position_x;
                emit_effect(115, v410, v208, v134, 1);
                dispatch_indexed_sequence_window(0, 3, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer )
            {
                if ( frame_index == 7 )
                {
                    dispatch_character_wave_handle(9u);
                    velocity_x = 30.0;
                    v135 = (unsigned char)facing;
                    v411 = (double)(200 * (char)v135) + position_x;
                    emit_effect(128, v411, position_y, v135, -1);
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
                scale_x = scale_x - static_cast<double>(0.2f);
                scale_y = static_cast<double>(0.2f) + scale_y;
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
    case 607:
        resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 3 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v412 = position_y + 90.0;
                emit_effect(115, position_x, v412, facing, 1);
                dispatch_indexed_sequence_window(0, 4, 0x3C);
                advance_secondary_event_effect_cycle();
            }
            if ( !frame_timer && frame_index == 6 )
            {
                v474[0] = 0.0;
                v474[1] = 0.0;
                v474[2] = 0.0;
                v182 = (unsigned char)facing;
                v168 = position_y - 20.0;
                v414 = (double)(50 * (char)v182) + position_x;
                spawn_owned_object_via_manager(857, v414, v168, v182, 1, reinterpret_cast<const unsigned *>(v474), 3);
                dispatch_character_wave_handle(0x37u);
                publish_battle_layout_scalar(10.0);
            }
        }
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            dispatch_indexed_event_member(0x37u);
            v415 = position_y + 100.0;
            emit_effect(140, position_x, v415, facing, 1);
            v416 = position_y + 100.0;
            emit_effect(140, position_x, v416, facing, 1);
            v417 = position_y + 100.0;
            emit_effect(140, position_x, v417, facing, 1);
            v418 = position_y + 100.0;
            emit_effect(141, position_x, v418, facing, -1);
            emit_effect(142,
                position_x,
                position_y,
                (unsigned char)facing,
                -1);
        }
        return;
    case FIGHTER_USE_GUARD_REVERSAL_CARD:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch()
            || sequence_entry(1) )
        {

            set_action(0);
            return;
        }
        if ( sequence_index )
            return;
        if ( !frame_timer && frame_index == 4 )
            velocity_x = 20.0;
        if ( !frame_timer && frame_index == 5 )
            dispatch_indexed_event_member(0x1Du);
        if ( frame_index >= 5 )
        {
            // Target rounds the decrement to a dword before the sign comparison.
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        return;
    case 710: {
            float ray_params[3];
            resolve_stage_surface_landing_transition();
            if (advance_frame_and_dispatch()) set_action(700);
            if (!sequence_index && !frame_timer && frame_index == 7) {
                ray_params[0] = -120.0f;
                ray_params[1] = 0.0f;
                ray_params[2] = 0.0f;
                spawn_owned_object_via_manager(900,
                    static_cast<float>(140 * facing) + position_x,
                    static_cast<float>(position_y + 20.0), facing, 1, reinterpret_cast<const unsigned *>(ray_params), 3);
                if (g_battle_difficulty == 3) {
                    ray_params[0] = -95.0f;
                    ray_params[1] = 0.0f;
                    ray_params[2] = 0.0f;
                    spawn_owned_object_via_manager(900,
                        static_cast<float>(140 * facing) + position_x,
                        static_cast<float>(position_y + 20.0), facing, 1, reinterpret_cast<const unsigned *>(ray_params), 3);
                }
                dispatch_character_wave_handle(12);
                for (float ray = 0.0f; ray < 8.0f; ray += 1.0f) {
                    ray_params[0] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(18))) + (ray * 45.0 + 22.5));
                    ray_params[1] = 20.0f;
                    ray_params[2] = 5.0f;
                    if (ray_params[0] >= 0.0f && ray_params[0] <= 180.0f) {
                        spawn_owned_object_via_manager(900,
                            static_cast<float>(140 * facing) + position_x,
                            position_y, facing, 1, reinterpret_cast<const unsigned *>(ray_params), 3);
                    } else {
                        spawn_owned_object_via_manager(900,
                            static_cast<float>(140 * facing) + position_x,
                            position_y, facing, -1, reinterpret_cast<const unsigned *>(ray_params), 3);
                    }
                }
            }
            if (sequence_index == 1 && !frame_timer && frame_index == 5) {
                float v460[3];
                work_short_0 = 1;
                dispatch_character_wave_handle(15);
                for (float ray = 0.0f; ray < 8.0f; ray += 1.0f) {
                    v460[0] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(18))) + (ray * 45.0 + 22.5));
                    v460[1] = 20.0f;
                    v460[2] = 5.0f;
                    if (v460[0] >= 0.0f && v460[0] <= 180.0f)
                        spawn_owned_object_via_manager(900, position_x, position_y, facing, 1, reinterpret_cast<const unsigned *>(v460), 3);
                    else
                        spawn_owned_object_via_manager(900, position_x, position_y, facing, -1, reinterpret_cast<const unsigned *>(v460), 3);
                }
            }
            return;
        }
    case 720:
        if ( !sequence_index && frame_index <= 6 || sequence_index == 3 && frame_index >= 1 )
        {
            resolve_stage_surface_landing_transition();
        }
        if ( sequence_index == 1 )
        {
            if ( sequence_time == 30 )
            {
                v476[0] = 0.0;
                v476[1] = 20.0;
                v476[2] = 6.0;
                v425 = attack_state.opponent->position_y + 100.0;
                spawn_owned_object_via_manager(901,
                    attack_state.opponent->position_x,
                    v425,
                    (unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(v476),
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
            v141 = sequence_time;
            // The target consumes +0x730/+0x734 as signed words (JGE at 0x538AD1).
            if ( v141 >= 60
                && !(v141 % work_short_1)
                && work_short_0 < work_short_2 )
            {
                v478[0] = (float)(unsigned int)selector_random_roll(0x168u);
                v478[1] = 20.0;
                v478[2] = 8.0;
                spawn_owned_object_via_manager(
                    901,
                    (float)(unsigned int)selector_random_roll(0x4B0u) + 40.0,
                    (float)(unsigned int)selector_random_roll(0x280u) + 100.0,
                    (unsigned char)facing,
                    1,
                    reinterpret_cast<const unsigned *>(v478),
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(700);
        if ( sequence_time )
            goto LABEL_1674;
        if ( !frame_timer
            && !frame_index
            && sequence_index == 1
            && (unsigned int)selector_random_roll(0x64u) <= 0x32u )
        {
            // Target physical branch order is 3, 2, 1, 0.
            switch ( g_battle_difficulty )
            {
            case 3:
                work_short_1 = 10;
                work_short_2 = 20;
                break;
            case 2:
                work_short_1 = 13;
                work_short_2 = 15;
                break;
            case 1:
                work_short_1 = 16;
                work_short_2 = 12;
                break;
            case 0:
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
                set_action(700);
                return;
            }
        }
    LABEL_1674:
        ;
        if ( sequence_index )
            goto LABEL_1683;
        if ( frame_timer )
            goto LABEL_1678;
        if ( frame_index != 7 )
            goto LABEL_1683;
        velocity_x = 30.0;
        v428 = (double)(200 * facing) + position_x;
        emit_effect(128, v428, position_y, facing, -1);
        center_x = 35.0;
        center_y = 70.0;
        dispatch_character_wave_handle(0x32u);
        ;
    LABEL_1678:
        if ( frame_index == 7 )
        {
            scale_x = scale_x + static_cast<double>(0.2f);
            scale_y = scale_y - static_cast<double>(0.2f);
            if ( scale_y < 0.0 )
                scale_y = 0.0;
            if ( scale_x > 3.0 )
                scale_x = 3.0;
        }
        else
        {
        LABEL_1683:
            ;
        }
        if ( sequence_index == 3 )
        {
            if ( frame_index )
            {
            }
            else
            {
                scale_x = scale_x - static_cast<double>(0.2f);
                scale_y = static_cast<double>(0.2f) + scale_y;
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
    case 730:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(700);
        if ( !sequence_index && !frame_timer && frame_index == 11 )
        {
            v480[0] = 0.0;
            v480[1] = 10.0;
            v480[2] = 5.0;
            int facing_value = (unsigned char)facing;
            v429 = (double)(100 * (char)facing_value) + position_x;
            spawn_owned_object_via_manager(902,
                v429,
                position_y,
                facing_value,
                1,
                reinterpret_cast<const unsigned *>(v480),
                3);
            dispatch_character_wave_handle(0x34u);
            goto LABEL_1593;
        }
        return;
    case 731:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(700);
        if ( !sequence_index && !frame_timer && frame_index == 6 )
        {
            v482[0] = 0.0;
            v482[1] = 120.0;
            v482[2] = 6.0;
            v185 = (unsigned char)facing;
            v173 = position_y - 20.0;
            v431 = (double)(100 * (char)v185) + position_x;
            spawn_owned_object_via_manager(902, v431, v173, v185, 1, reinterpret_cast<const unsigned *>(v482), 3);
            dispatch_character_wave_handle(0x37u);
        LABEL_1593:
            publish_battle_layout_scalar(10.0);
        }
        return;
    case 740:
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        if ( sequence_index )
            goto LABEL_1720;
        if ( frame_timer )
            goto LABEL_1715;
        if ( frame_index == 7 )
        {
            velocity_x = 30.0;
            v226 = (unsigned char)facing;
            v432 = (double)(200 * (char)v226) + position_x;
            emit_effect(128, v432, position_y, v226, -1);
            center_x = 35.0;
            center_y = 70.0;
            dispatch_character_wave_handle(0x32u);
            phantom_command = PHANTOM_STORY_CENTER;
        LABEL_1715:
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
    LABEL_1720:
        if ( sequence_index == 1 )
        {
            if ( !sequence_time && !frame_timer && !frame_index )
                reset_transform();
            velocity_x = (640.0 - position_x) / 30.0 * (double)facing;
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
    case 770:
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(700);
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
            dispatch_indexed_event_member(0x17u);
        }
        return;
    case 795:
        if (sequence_index == 0) {
            velocity_y -= 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                dispatch_indexed_event_member(30);
                return;
            }
        }
        if (advance_frame_and_dispatch()) set_action(700);
        return;
    case 797:
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                dispatch_indexed_event_member(0x1Eu);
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(0);
        return;
    case 798:
        if ( !sequence_index )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                dispatch_indexed_event_member(0x1Eu);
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
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action(700);
        return;
    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}
