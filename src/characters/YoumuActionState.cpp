#include <stddef.h>

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32(void);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

class YoumuActionStateView;
float __fastcall stage_surface_height_at_x(YoumuActionStateView *fighter);
int __fastcall is_y_at_or_below_stage_surface(void *fighter);

struct FighterActionScratchView { void reset(); void set_velocity_polar(float, float); };

// Target-pinned Fighter prefix and sequence slots +8/+0C/+14/+1C.
// The opponent uses the same accessed layout; offsets below are checked by VC8.
class YoumuActionStateView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short, int);
    virtual int set_action_and_finalize(short);
    virtual int select_sequence(int);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short);

    unsigned char resolve_stage_surface_landing_transition();
    unsigned char advance_frame_and_dispatch();
    int has_crossed_stage_surface_while_descending();
    void zero_velocity_acceleration();
    void set_velocity_polar(float angle, float magnitude);
    void emit_fighter_effect_433cc0(int effect_code, float x, float y, unsigned char direction, int trailing_value);
    void publish_battle_layout_scalar(float value);
    void dispatch_indexed_event_member(unsigned index);
    void dispatch_character_wave_handle(unsigned index);
    void finalize_sequence_entry(int outcome);
    void dispatch_indexed_sequence_window_45c8b0(signed char relative_index, int outcome, int source_token);
    int configure_render_history(int countdown, signed char period, int color_mask);
    void publish_texture_state(signed char texture_index, short duration);
    int spawn_owned_object_via_manager(int object_id, float x, float y, signed char direction, signed char draw_layer, const void *payload, int payload_count);
    void consume_spirit(short amount, int floor_value);
    void advance_secondary_event_effect_cycle();
    int charge_card_gauge(int value);
    void face_opponent_and_flip_horizontal_velocity();
    unsigned char try_dispatch_directional_action_208_210(int option);
    void copy_action_word_176_to_174();
    void update_common_action_state();

    __forceinline void opening_brake(double amount, bool clear_motion) {
        if (velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - amount);
            if (velocity_x < 0.0f) {
                if (clear_motion) zero_velocity_acceleration();
                else velocity_x = 0.0f;
                if (clear_motion) landing_slide = 0;
            }
        }
        // Keep this second independent test after the first possible store/call.
        if (velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + amount);
            if (velocity_x > 0.0f) {
                if (clear_motion) zero_velocity_acceleration();
                else velocity_x = 0.0f;
                if (clear_motion) landing_slide = 0;
            }
        }
    }

    __forceinline bool sequence_entry(short sequence) {
        return sequence_time == 0 && frame_timer == 0
        && frame_index == 0 && sequence_index == sequence;
    }
    void dispatch_action_state_vslot28();

    unsigned char pad_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char pad_105[0x3];
    float center_x;
    float center_y;
    unsigned char pad_110[0xc];
    float scale_x;
    float scale_y;
    unsigned char pad_124[0x8];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x28];
    YoumuActionStateView * opponent;
    short health;
    unsigned char pad_176[0x6];
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1];
    short hit_stop;
    unsigned char pad_188[4];
    float hit_velocity_x;
    float hit_velocity_y;
    unsigned char pad_194[0x2ea];
    unsigned char landing_slide;
    unsigned char byte_47f;
    unsigned char pad_480[0x2];
    short spirit;
    unsigned char pad_484[0x6];
    short pending_time_stop;
    short time_stop;
    unsigned char pad_48e[0x1a];
    short melee_invulnerable_time;
    unsigned char pad_4aa[0x2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char pad_4b0[0x8];
    int weather;
    unsigned char pad_4bc[0x14];
    float card_gain_multiplier;
    unsigned char pad_4d4[0x134];
    signed char skill_level_4;
    unsigned char pad_609[0x4c];
    unsigned char byte_655;
    unsigned char pad_656[0x5e];
    int input_horizontal;
    int input_vertical;
    unsigned int input_a;
    unsigned int input_b;
    unsigned int input_c;
    int input_d;
    unsigned char pad_6cc[0x60];
    unsigned char fighter_category;
    unsigned char pad_72d[0x3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    unsigned char pad_738[0x4];
    float work_float_0;
    float work_float_1;
    unsigned char pad_744[0xc];
    unsigned char work_flag_0;
    unsigned char pad_751[0x13];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char pad_76e[0x32];
    short default_center_x;
    short default_center_y;
    unsigned char pad_7a4[0x29];
    unsigned char byte_7cd;
    unsigned char pad_7ce[0x17];
    unsigned char byte_7e5;
    short word_7e6;
    short word_7e8;
    short word_7ea;
    short word_7ec;
};

#define YOUMU_OFFSET(type, member, offset) typedef char offset_##type##_##member[offsetof(type, member) == offset ? 1 : -1]
YOUMU_OFFSET(YoumuActionStateView, position_x, 0xec);
YOUMU_OFFSET(YoumuActionStateView, position_y, 0xf0);
YOUMU_OFFSET(YoumuActionStateView, velocity_x, 0xf4);
YOUMU_OFFSET(YoumuActionStateView, velocity_y, 0xf8);
YOUMU_OFFSET(YoumuActionStateView, acceleration_y, 0x100);
YOUMU_OFFSET(YoumuActionStateView, facing, 0x104);
YOUMU_OFFSET(YoumuActionStateView, center_x, 0x108);
YOUMU_OFFSET(YoumuActionStateView, center_y, 0x10c);
YOUMU_OFFSET(YoumuActionStateView, scale_x, 0x11c);
YOUMU_OFFSET(YoumuActionStateView, scale_y, 0x120);
YOUMU_OFFSET(YoumuActionStateView, rotation_z, 0x12c);
YOUMU_OFFSET(YoumuActionStateView, current_action, 0x13c);
YOUMU_OFFSET(YoumuActionStateView, sequence_index, 0x13e);
YOUMU_OFFSET(YoumuActionStateView, frame_index, 0x140);
YOUMU_OFFSET(YoumuActionStateView, frame_timer, 0x142);
YOUMU_OFFSET(YoumuActionStateView, sequence_time, 0x144);
YOUMU_OFFSET(YoumuActionStateView, opponent, 0x170);
YOUMU_OFFSET(YoumuActionStateView, health, 0x174);
YOUMU_OFFSET(YoumuActionStateView, skill_index, 0x17c);
YOUMU_OFFSET(YoumuActionStateView, collision_result, 0x180);
YOUMU_OFFSET(YoumuActionStateView, remaining_hits, 0x184);
YOUMU_OFFSET(YoumuActionStateView, hit_stop, 0x186);
YOUMU_OFFSET(YoumuActionStateView, hit_velocity_x, 0x18c);
YOUMU_OFFSET(YoumuActionStateView, hit_velocity_y, 0x190);
YOUMU_OFFSET(YoumuActionStateView, time_stop, 0x48c);
YOUMU_OFFSET(YoumuActionStateView, landing_slide, 0x47e);
YOUMU_OFFSET(YoumuActionStateView, byte_47f, 0x47f);
YOUMU_OFFSET(YoumuActionStateView, spirit, 0x482);
YOUMU_OFFSET(YoumuActionStateView, pending_time_stop, 0x48a);
YOUMU_OFFSET(YoumuActionStateView, melee_invulnerable_time, 0x4a8);
YOUMU_OFFSET(YoumuActionStateView, bullet_invulnerable_time, 0x4ac);
YOUMU_OFFSET(YoumuActionStateView, graze_time, 0x4ae);
YOUMU_OFFSET(YoumuActionStateView, weather, 0x4b8);
YOUMU_OFFSET(YoumuActionStateView, card_gain_multiplier, 0x4d0);
YOUMU_OFFSET(YoumuActionStateView, skill_level_4, 0x608);
YOUMU_OFFSET(YoumuActionStateView, byte_655, 0x655);
YOUMU_OFFSET(YoumuActionStateView, input_horizontal, 0x6b4);
YOUMU_OFFSET(YoumuActionStateView, input_vertical, 0x6b8);
YOUMU_OFFSET(YoumuActionStateView, input_a, 0x6bc);
YOUMU_OFFSET(YoumuActionStateView, input_b, 0x6c0);
YOUMU_OFFSET(YoumuActionStateView, input_c, 0x6c4);
YOUMU_OFFSET(YoumuActionStateView, input_d, 0x6c8);
YOUMU_OFFSET(YoumuActionStateView, fighter_category, 0x72c);
YOUMU_OFFSET(YoumuActionStateView, work_short_0, 0x730);
YOUMU_OFFSET(YoumuActionStateView, work_short_1, 0x732);
YOUMU_OFFSET(YoumuActionStateView, work_short_2, 0x734);
YOUMU_OFFSET(YoumuActionStateView, work_short_3, 0x736);
YOUMU_OFFSET(YoumuActionStateView, work_float_0, 0x73c);
YOUMU_OFFSET(YoumuActionStateView, work_float_1, 0x740);
YOUMU_OFFSET(YoumuActionStateView, work_flag_0, 0x750);
YOUMU_OFFSET(YoumuActionStateView, control_word_0, 0x764);
YOUMU_OFFSET(YoumuActionStateView, control_word_1, 0x766);
YOUMU_OFFSET(YoumuActionStateView, control_delay, 0x768);
YOUMU_OFFSET(YoumuActionStateView, control_phase, 0x76a);
YOUMU_OFFSET(YoumuActionStateView, control_step, 0x76c);
YOUMU_OFFSET(YoumuActionStateView, default_center_x, 0x7a0);
YOUMU_OFFSET(YoumuActionStateView, default_center_y, 0x7a2);
YOUMU_OFFSET(YoumuActionStateView, byte_7cd, 0x7cd);
YOUMU_OFFSET(YoumuActionStateView, byte_7e5, 0x7e5);
YOUMU_OFFSET(YoumuActionStateView, word_7e6, 0x7e6);
YOUMU_OFFSET(YoumuActionStateView, word_7e8, 0x7e8);
YOUMU_OFFSET(YoumuActionStateView, word_7ea, 0x7ea);
YOUMU_OFFSET(YoumuActionStateView, word_7ec, 0x7ec);

extern int g_battle_difficulty;

void YoumuActionStateView::dispatch_action_state_vslot28()
{
    unsigned char *raw = reinterpret_cast<unsigned char *>(this);
    short v2;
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
    float payload_444[3]; // target contiguous three-float object-853 payload
    float payload_446[3]; // target contiguous +54/+58/+5C BYREF
    float payload_455[3]; // target contiguous +78/+7C/+80 BYREF
    float v458[3];
    float v459[3];
    float v461;
    int v462;
    float payload_463[3]; // target contiguous +B0/+B4/+B8 BYREF
    float payload_465[3]; // target contiguous +BC/+C0/+C4 BYREF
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
    v2 = word_7e8;
    if (v2 >= 1)
        word_7e8 = v2 - 1;
    if (word_7ea > 0)
    {
        if (word_7ec > 0)
            card_gain_multiplier = 0.0;
        --word_7ea;
        if (health <= 0 || opponent->health <= 0)
            word_7ea = 0;
        if (current_action >= 600)
        {
            if (current_action <= 699)
            {
                if (current_action == 602 || current_action == 605)
                {
                    if (!sequence_index)
                        word_7ea = 0;
                }
                else
                {
                    word_7ea = 0;
                }
            }
        }
    }
    else
    {
        word_7ec = 0;
    }
    if (hit_stop || opponent->time_stop) return;
    v5 = current_action;
    switch (v5)
    {
    case 0:
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f) landing_slide = 0;
        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    case 1:
        resolve_stage_surface_landing_transition();
        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) set_action_and_finalize(2);
        return;
    case 2:
        resolve_stage_surface_landing_transition();
        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    case 3:
        resolve_stage_surface_landing_transition();
        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) set_action_and_finalize(0);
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
            if ( !sequence_index && !landing_slide )
                zero_velocity_acceleration();
        }
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action_and_finalize(10);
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
        landing_slide = 0;
        return;
    case 7:
        if ( !sequence_index )
        {
            resolve_stage_surface_landing_transition();
            if ( !sequence_index && !landing_slide )
                zero_velocity_acceleration();
        }
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action_and_finalize(10);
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
        landing_slide = 0;
        return;
    case 8:
        if ( !sequence_index )
        {
            resolve_stage_surface_landing_transition();
            if ( !sequence_index && !landing_slide )
                zero_velocity_acceleration();
        }
        if ( sequence_index > 0 )
        {
            velocity_y = velocity_y - acceleration_y;
            if ( (unsigned char)has_crossed_stage_surface_while_descending() )
            {
                set_action_and_finalize(10);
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
        landing_slide = 0;
        return;
    case 9:
        if ( !acceleration_y )
            acceleration_y = 0.60000002;
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action_and_finalize(10);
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
                set_action_and_finalize(0);
            else
                set_action_and_finalize(2);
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
        if ( fighter_category == 2 )
        {
            set_action_and_finalize(700);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
            return;
        }
        set_action_and_finalize(0);
        if ( input_vertical > 0 )
            set_action_and_finalize(1);
    LABEL_117:
        if ( sequence_index == 3 && frame_index == 2 && !frame_timer )
        {
            if ( position_x > (double)opponent->position_x )
                facing = -1;
            if ( position_x < (double)opponent->position_x )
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
        if ( fighter_category == 2 )
        {
            set_action_and_finalize(700);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
            return;
        }
        else
        {
            set_action_and_finalize(0);
            if ( input_vertical > 0 )
                set_action_and_finalize(1);
        LABEL_140:
            if ( sequence_index == 3 && frame_index == 2 && !frame_timer )
            {
                if ( position_x > (double)opponent->position_x )
                    facing = -1;
                if ( position_x < (double)opponent->position_x )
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
        if ( fighter_category == 2 )
        {
            set_action_and_finalize(700);
            melee_invulnerable_time = 3;
            bullet_invulnerable_time = 3;
        }
        else
        {
            set_action_and_finalize(0);
            if ( input_vertical > 0 )
                set_action_and_finalize(1);
        LABEL_156:
            if ( !sequence_index && frame_index == 6 && !frame_timer )
            {
                if ( position_x > (double)opponent->position_x )
                    facing = -1;
                if ( position_x < (double)opponent->position_x )
                    facing = 1;
            }
        }
        return;
    case 200:
        resolve_stage_surface_landing_transition();
        landing_slide = 1;
        configure_render_history(3, 4, 16776960);
        advance_frame_and_dispatch();
        if ( sequence_index != 1 )
            goto LABEL_174;
        if ( !(sequence_time % 5) )
        {
            emit_fighter_effect_433cc0(
                124,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                (float)(mt19937_next_u32() % 0xC8) + position_y,
                (unsigned char)facing,
                1);
        }
        if ( input_vertical < 0 )
        {
            if ( input_horizontal * facing > 0 )
                set_action_and_finalize(212);
            else
                set_action_and_finalize(211);
            return;
        }
        ++work_short_0;
        if ((input_horizontal * facing <= 0 && work_short_0 > 5) || work_short_0 > 60)
        {
            set_action_and_finalize(204);
            return;
        }
    LABEL_174:
        if ( sequence_entry(1) )
        {
            velocity_x = 15.0;
            v211 = (unsigned char)facing;
            v187 = position_y + 80.0;
            v237 = (double)(30 * (char)v211) + position_x;
            emit_fighter_effect_433cc0(125, v237, v187, v211, 1);
            v238 = position_y + 80.0;
            emit_fighter_effect_433cc0(126, position_x, v238, facing, 1);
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
            emit_fighter_effect_433cc0(124,
                (position_x + 50.0) - (float)(mt19937_next_u32() % 100U),
                (float)(mt19937_next_u32() % 200U) + position_y,
                (unsigned char)-facing, 1);
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action_and_finalize(0);
            velocity_x = 0.0;
            return;
        }
        if ( !frame_timer && frame_index == 1 )
        {
            velocity_x = -25.0;
            v242 = position_y + 80.0;
            emit_fighter_effect_433cc0(125, position_x, v242, (unsigned char)-(unsigned char)facing, 1);
            v243 = position_y + 80.0;
            emit_fighter_effect_433cc0(126, position_x, v243, (unsigned char)-(unsigned char)facing, 1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    case 202:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action_and_finalize(10);
            return;
        }
        if ( (sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5) )
        {
            emit_fighter_effect_433cc0(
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
            emit_fighter_effect_433cc0(125, v247, v190, v214, 1);
            v248 = position_y + 110.0;
            emit_fighter_effect_433cc0(126, position_x, v248, facing, 1);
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
            set_action_and_finalize(10);
            return;
        }
        if ( sequence_index < 3 && !(sequence_time % 5) )
        {
            emit_fighter_effect_433cc0(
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
                emit_fighter_effect_433cc0(125, position_x, v251, (unsigned char)-(unsigned char)facing, 1);
                v252 = position_y + 120.0;
                emit_fighter_effect_433cc0(126, position_x, v252, (unsigned char)-(unsigned char)facing, 1);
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
            landing_slide = 0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action_and_finalize(0);
            landing_slide = 0;
        }
        return;
    case 208:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action_and_finalize(10);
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
        landing_slide = 0;
        emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        return;
    case 209:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action_and_finalize(10);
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
        landing_slide = 0;
        emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        return;
    case 210:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action_and_finalize(10);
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
                landing_slide = 0;
                emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
                return;
            }
        }
    case 211:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action_and_finalize(10);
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
                landing_slide = 0;
                emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
                return;
            }
        }
    case 212:
    case 221:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action_and_finalize(10);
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
            landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
            return;
        }
    case 214: {
            if (advance_frame_and_dispatch()) { set_action_and_finalize(9); return; }
            if (!sequence_time) {
                if (!frame_timer && !frame_index && sequence_index == 1)
                    dispatch_indexed_event_member(31);
                if (sequence_entry(6)) {
                    set_action_and_finalize(9); return;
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
                    if (weather == 0) work_float_1 = static_cast<float>(work_float_1 + 1.0);
                    else work_float_1 = static_cast<float>(work_float_1 + 0.25);
                }
                if (work_short_2 < 0) {
                    if (weather == 0) work_float_1 = static_cast<float>(work_float_1 - 1.0);
                    else work_float_1 = static_cast<float>(work_float_1 - 0.25);
                }
                velocity_x = lookup_orientation_cosine_quantized_abs(work_float_1) * work_float_0;
                velocity_y = lookup_orientation_sine_quantized_abs(work_float_1) * work_float_0;
                if (position_y > 680.0 && velocity_y > 0.0) velocity_y = 0.0f;
                if (weather == 0) consume_spirit(6, 1);
                else consume_spirit(12, 1);
                rotation_z = -work_float_1;
                if (velocity_x < 0.0) rotation_z = 180.0 - work_float_1;
                if (velocity_x < 0.0 && sequence_index == 1) select_sequence(3);
                if (velocity_x >= 0.0 && sequence_index == 3) select_sequence(1);
                if (velocity_x < 0.0 && sequence_index == 2) select_sequence(4);
                if (velocity_x >= 0.0 && sequence_index == 4) select_sequence(2);
                if (sequence_time % 5 == 1) {
                    emit_fighter_effect_433cc0(125,
                        lookup_orientation_cosine_quantized_abs(work_float_1) * 100.0 * facing + position_x,
                        lookup_orientation_sine_quantized_abs(work_float_1) * 100.0 + position_y + 100.0,
                        facing, 1);
                }
                if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                    if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                        reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
                        if (sequence_index == 1 || sequence_index == 2) {
                            if (facing == 1) {
                                if (position_x > opponent->position_x) {
                                    facing = -1;
                                    velocity_x = -velocity_x;
                                    select_sequence(6);
                                } else select_sequence(5);
                            } else {
                                if (position_x < opponent->position_x) {
                                    facing = -facing;
                                    velocity_x = -velocity_x;
                                    select_sequence(6);
                                } else select_sequence(5);
                            }
                        }
                        if (sequence_index == 3 || sequence_index == 4) {
                            if (facing == 1) {
                                if (position_x > opponent->position_x) {
                                    facing = -1;
                                    velocity_x = -velocity_x;
                                    select_sequence(5);
                                } else select_sequence(6);
                                return;
                            }
                            if (position_x < opponent->position_x) {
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
                    reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
                    set_action_and_finalize(215);
                } else {
                    set_action_and_finalize(10);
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
            set_action_and_finalize(0);
        return;
    case 220:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
        LABEL_99:
            set_action_and_finalize(10);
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
            landing_slide = 0;
            v216 = (unsigned char)facing;
            emit_fighter_effect_433cc0(63, position_x, position_y, v216, 1);
        }
        return;
    case 222:
        if ( !sequence_index )
            resolve_stage_surface_landing_transition();
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            set_action_and_finalize(10);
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
                landing_slide = 0;
                emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
                return;
            }
        }
    case 223:
        resolve_stage_surface_landing_transition();
        landing_slide = 1;
        advance_frame_and_dispatch();
        if ( sequence_index == 1 )
        {
            if ( !(sequence_time % 5) )
            {
                emit_fighter_effect_433cc0(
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
                set_action_and_finalize(204);
                return;
            }
        }
        if ( sequence_entry(1) )
        {
            velocity_x = 7.5;
            v219 = (unsigned char)facing;
            v194 = position_y + 80.0;
            v269 = (double)(30 * (char)v219) + position_x;
            emit_fighter_effect_433cc0(125, v269, v194, v219, 1);
            v270 = position_y + 80.0;
            emit_fighter_effect_433cc0(126, position_x, v270, facing, 1);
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
            emit_fighter_effect_433cc0(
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
            set_action_and_finalize(0);
            velocity_x = 0.0;
        }
        else if ( sequence_entry(1) )
        {
            velocity_x = -15.0;
            velocity_y = 5.0;
            acceleration_y = 0.75;
            v274 = position_y + 80.0;
            emit_fighter_effect_433cc0(125, position_x, v274, (unsigned char)-(unsigned char)facing, 1);
            v275 = position_y + 80.0;
            emit_fighter_effect_433cc0(126, position_x, v275, (unsigned char)-(unsigned char)facing, 1);
            dispatch_indexed_event_member(0x1Fu);
        }
        return;
    case 226:
        velocity_y = velocity_y - acceleration_y;
        if ( (unsigned char)has_crossed_stage_surface_while_descending() )
        {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action_and_finalize(10);
            return;
        }
        else
        {
            if ( (sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5) )
            {
                emit_fighter_effect_433cc0(
                    124,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    (unsigned char)facing,
                    1);
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action_and_finalize(9);
            if ( !sequence_index && !frame_timer && frame_index == 1 )
            {
                work_short_0 = 0;
                velocity_x = 10.0;
                velocity_y = 5.0;
                acceleration_y = 0.5;
                v222 = (unsigned char)facing;
                v197 = position_y + 110.0;
                v279 = (double)(80 * (char)v222) + position_x;
                emit_fighter_effect_433cc0(125, v279, v197, v222, 1);
                v280 = position_y + 110.0;
                emit_fighter_effect_433cc0(126, position_x, v280, facing, 1);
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
                emit_fighter_effect_433cc0(
                    124,
                    (position_x + 50.0) - (float)(mt19937_next_u32() % 0x64),
                    (float)(mt19937_next_u32() % 0xC8) + position_y,
                    (unsigned char)-(unsigned char)facing,
                    1);
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action_and_finalize(9);
            if ( !sequence_time )
            {
                if ( !frame_timer && !frame_index && sequence_index == 1 )
                {
                    velocity_x = -10.0;
                    velocity_y = 5.0;
                    acceleration_y = 0.5;
                    v283 = position_y + 120.0;
                    emit_fighter_effect_433cc0(125, position_x, v283, (unsigned char)-(unsigned char)facing, 1);
                    v284 = position_y + 120.0;
                    emit_fighter_effect_433cc0(126, position_x, v284, (unsigned char)-(unsigned char)facing, 1);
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
            set_action_and_finalize(10);
            return;
        }
    case 300:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_dispatch_directional_action_208_210(0) )
        {
            if ( landing_slide )
            {
                velocity_x = velocity_x - 0.5;
                if ( velocity_x < 0.0 )
                {
                    velocity_x = 0.0;
                    landing_slide = 0;
                }
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action_and_finalize(0);
            if ( !frame_timer && frame_index == 2 )
            {
                dispatch_indexed_event_member(0x1Cu);
                landing_slide = 0;
            }
        }
        return;

    case 301:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_dispatch_directional_action_208_210(0) )
            return;
        if ( landing_slide )
        {
            velocity_x = velocity_x - 0.5;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                landing_slide = 0;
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
            set_action_and_finalize(0);
        if ( !frame_timer && frame_index == 4 )
            velocity_x = 5.0;
        if ( !frame_timer && frame_index == 3 )
        {
            velocity_x = 10.0;
            dispatch_indexed_event_member(0x1Bu);
            landing_slide = 0;
        }
        if ( frame_index <= 3 )
            return;
        velocity_x = velocity_x - 1.0;
        if ( velocity_x < 0.0 )
            velocity_x = 0.0;
        return;
    case 302:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_dispatch_directional_action_208_210(1) )
            return;
        if ( !input_a )
            work_flag_0 = 0;
        if ( landing_slide )
        {
            velocity_x = velocity_x - 0.5;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch()) { set_action_and_finalize(0); return; }
        if (sequence_entry(1)) { set_action_and_finalize(0); return; }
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
                    emit_fighter_effect_433cc0(62, v291, v199, v59, 1);
                }
                else
                {
                    velocity_x = 20.0;
                    landing_slide = 0;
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
                    v475,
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
            landing_slide = 0;
            dispatch_indexed_event_member(0x1Du);
            v469[0] = 0.0;
            v469[1] = 0.0;
            v469[2] = 0.0;
            spawn_owned_object_via_manager(848,
                position_x,
                position_y,
                (unsigned char)facing,
                1,
                v469,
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
        if ( !(unsigned char)try_dispatch_directional_action_208_210(0) )
        {
            if ( (signed char)landing_slide > 0 )
            {
                velocity_x = velocity_x - 0.6000000238418579;
                if ( velocity_x < 0.0 )
                {
                    velocity_x = 0.0;
                    landing_slide = 0;
                }
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action_and_finalize(2);
            if ( !frame_timer && frame_index == 1 )
                dispatch_indexed_event_member(0x1Cu);
        }
        return;
    case 304:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_dispatch_directional_action_208_210(1) )
            return;
        if ( !input_a )
            work_flag_0 = 0;
        if ( landing_slide )
        {
            velocity_x = velocity_x - 0.5;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                landing_slide = 0;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( sequence_entry(1) )
        {
            set_action_and_finalize(0);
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
                    emit_fighter_effect_433cc0(62, v297, v200, v63, 1);
                }
                else
                {
                    velocity_x = 10.0;
                    landing_slide = 0;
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
                    v483,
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
            landing_slide = 0;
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
                v471,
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
        if ( (unsigned char)try_dispatch_directional_action_208_210(1) )
            return;
        if ( !sequence_time
            && !frame_timer
            && !frame_index
            && !sequence_index )
        {
            velocity_y = 0.0;
            velocity_x = 12.5;
            acceleration_y = 0.0;
            landing_slide = 0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            {
                set_action_and_finalize(0);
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
            set_action_and_finalize(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(9);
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
                set_action_and_finalize(0);
            if ( sequence_entry(1) )
            {
                set_action_and_finalize(9);
            }
            if ( !sequence_index )
            {
                if ( frame_index >= 3 && frame_index <= 5 )
                {
                    reinterpret_cast<FighterActionScratchView *>(raw + 4)->set_velocity_polar(15.0, work_float_0);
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
                set_action_and_finalize(10);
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
            set_action_and_finalize(0);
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
            set_action_and_finalize(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(9);
        if ( !frame_timer && frame_index == 3 )
        {
            dispatch_indexed_event_member(0x1Du);
            velocity_y = 16.0;
            velocity_x = 3.0;
            acceleration_y = 0.75;
        }
        if ( sequence_index == 1 && sequence_time >= 15 )
        {
            set_action_and_finalize(9);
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
            remaining_hits = 99;
            collision_result = 0;
        }
        if ( collision_result )
        {
            if ( (short)++work_short_0 > 5 )
            {
                collision_result = 0;
                work_short_0 = 0;
            }
        }
        if ( sequence_index == 1 )
        {
            if ( !sequence_time )
                velocity_x = 17.5;
            if ( !(sequence_time % 8) )
                dispatch_indexed_event_member(0x1Bu);
            if ( collision_result )
            {
                if ( (short)++work_short_0 > 5 )
                {
                    collision_result = 0;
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
                set_action_and_finalize(9);
                return;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action_and_finalize(9);
            return;
        }
        return;
    case 311:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_dispatch_directional_action_208_210(0) )
            return;
        if ( (signed char)landing_slide > 0 )
        {
            velocity_x = velocity_x - 0.6000000238418579;
            if ( velocity_x < 0.0 )
            {
                velocity_x = 0.0;
                landing_slide = 0;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(2);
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
        if ( (unsigned char)try_dispatch_directional_action_208_210(0) )
            return;
        if ( frame_index > 1 )
        {
            velocity_x = velocity_x - 2.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !frame_timer && frame_index == 2 )
        {
            dispatch_indexed_event_member(0x1Cu);
            landing_slide = 0;
        }
        return;
    case 321:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_dispatch_directional_action_208_210(1) )
        {
            if ( frame_index > 3 )
            {
                velocity_x = velocity_x - 0.5;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action_and_finalize(0);
            if ( !frame_timer && frame_index == 3 )
            {
                dispatch_indexed_event_member(0x1Cu);
                velocity_x = 7.5;
                landing_slide = 0;
            }
        }
        return;
    case 322:
        resolve_stage_surface_landing_transition();
        if ( !(unsigned char)try_dispatch_directional_action_208_210(1) )
        {
            if ( frame_index > 5 )
            {
                velocity_x = velocity_x - 3.0;
                if ( velocity_x < 0.0 )
                    velocity_x = 0.0;
            }
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action_and_finalize(0);
            if ( !frame_timer )
            {
                if ( frame_index == 5 )
                    velocity_x = 15.0;
                if ( !frame_timer && frame_index == 6 )
                {
                    dispatch_indexed_event_member(0x1Du);
                    landing_slide = 0;
                }
            }
        }
        return;
    case 323:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)try_dispatch_directional_action_208_210(1) )
            return;
        if ( frame_index > 3 )
        {
            velocity_x = velocity_x - 3.0;
            if ( velocity_x < 0.0 )
                velocity_x = 0.0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( frame_timer )
            return;
        if ( frame_index == 3 )
            velocity_x = 15.0;
        if ( frame_timer || frame_index != 2 )
            return;
        dispatch_indexed_event_member(0x1Du);
        landing_slide = 0;
        return;
    case 400:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_time )
            goto LABEL_778;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action_and_finalize(0);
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
            spawn_owned_object_via_manager(800, v311, v153, v174, 1, v495, 5);
        }
        return;
    case 401:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_time )
            goto LABEL_790;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action_and_finalize(0);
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
            spawn_owned_object_via_manager(800, v313, v154, v67, 1, v492, 5);
        }
        return;
    case 402:
        resolve_stage_surface_landing_transition();
        if ( sequence_index < 2 && !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(2);
        if ( sequence_time )
            goto LABEL_802;
        if ( frame_timer )
            return;
        if ( !frame_index && sequence_index == 1 )
        {
            set_action_and_finalize(0);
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
            spawn_owned_object_via_manager(800, v315, v155, v68, 1, v493, 5);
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
                byte_47f = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            {
                set_action_and_finalize(9);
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
            spawn_owned_object_via_manager(800, v317, v156, v69, 1, v494, 5);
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
                byte_47f = 0;
                {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            {
                set_action_and_finalize(9);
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
            spawn_owned_object_via_manager(800, v319, v157, v70, 1, v496, 5);
        }
        return;
    case 408:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.75;
        if ( velocity_x < 0.0 )
            velocity_x = 0.0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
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
            set_action_and_finalize(10);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if ( !(unsigned char)advance_frame_and_dispatch() )
            return;
        set_action_and_finalize(9);
        return;
    case 410:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            byte_7e5 = 1;
            word_7e6 = 1;
            consume_spirit(200, 60);
        }
        return;
    case 411:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 1 && sequence_time >= 15 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            charge_card_gauge(50);
            byte_7e5 = 1;
            word_7e6 = 2;
            consume_spirit(200, 60);
        }
        return;
    case 412:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            charge_card_gauge(50);
            byte_7e5 = 1;
            word_7e6 = 3;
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
                byte_47f = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( sequence_index < 2 && !input_c )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            byte_7e5 = 1;
            word_7e6 = 1;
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
            set_action_and_finalize(9);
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
                byte_47f = 0;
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
            set_action_and_finalize(0);
        if ( !sequence_index && !frame_timer && frame_index == 4 )
        {
            charge_card_gauge(50);
            byte_7e5 = 1;
            word_7e6 = 2;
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
            set_action_and_finalize(9);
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
                byte_47f = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ( sequence_index < 2 && !input_c )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            charge_card_gauge(50);
            byte_7e5 = 1;
            word_7e6 = 3;
            consume_spirit(200, 60);
        }
        v73 = sequence_time;
        if ( !v73 && !frame_timer && !frame_index && sequence_index == 4 )
        {
            set_action_and_finalize(9);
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
            set_action_and_finalize(0);
        if ( !frame_timer && frame_index == 6 )
    LABEL_843:
        dispatch_indexed_event_member(0x1Du);
        return;
    case 500:
        resolve_stage_surface_landing_transition();
        skill_index = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( frame_timer || frame_index != 3 )
            return;
        *(float *)&v462 = 0.0;
        v224 = &v462;
        v175 = (unsigned char)facing;
        v158 = position_y + 150.0;
        v323 = (double)(30 * (char)v175) + position_x;
        v76 = v323;
        v147 = v76;
        spawn_owned_object_via_manager(810, v147, v158, v175, 1, v224, 1);
        collision_result = 1;
        dispatch_character_wave_handle(3);
        emit_fighter_effect_433cc0(127,
            position_x,
            position_y,
            (unsigned char)facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case 501:
        resolve_stage_surface_landing_transition();
        skill_index = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( frame_timer || frame_index != 3 )
            return;
        v461 = 0.0;
        v224 = (int *)&v461;
        v175 = (unsigned char)facing;
        v158 = position_y + 150.0;
        v325 = (double)(30 * (char)v175) + position_x;
        v76 = v325;
        v147 = v76;
        spawn_owned_object_via_manager(810, v147, v158, v175, 1, v224, 1);
        collision_result = 1;
        dispatch_character_wave_handle(3);
        emit_fighter_effect_433cc0(127,
            position_x,
            position_y,
            (unsigned char)facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case 505:
        resolve_stage_surface_landing_transition();
        skill_index = 4;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( frame_timer || frame_index != 6 )
            return;
        payload_463[0] = 15.0;
        payload_463[1] = 0.0;
        payload_463[2] = 0.0;
        if ( skill_level_4 >= 2 )
            payload_463[2] = 3.0;
        v225 = (int *)payload_463;
        v176 = (unsigned char)facing;
        v159 = position_y;
        v326 = (double)(80 * (char)v176) + position_x;
        v77 = v326;
        v148 = v77;
        spawn_owned_object_via_manager(815, v148, v159, v176, 1, v225, 3);
        collision_result = 1;
        dispatch_character_wave_handle(7);
        emit_fighter_effect_433cc0(127,
            position_x,
            position_y,
            (unsigned char)facing,
            -1);
        consume_spirit(200, 120);
        charge_card_gauge(50);
        return;
    case 506:
        resolve_stage_surface_landing_transition();
        skill_index = 4;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( frame_timer || frame_index != 6 )
            return;
        payload_465[0] = 25.0;
        payload_465[1] = 0.0;
        payload_465[2] = 0.0;
        if ( skill_level_4 >= 2 )
            payload_465[2] = 3.0;
        v225 = (int *)payload_465;
        v176 = (unsigned char)facing;
        v159 = position_y;
        v327 = (double)(80 * (char)v176) + position_x;
        v77 = v327;
        v148 = v77;
        spawn_owned_object_via_manager(815, v148, v159, v176, 1, v225, 3);
        collision_result = 1;
        dispatch_character_wave_handle(7);
        emit_fighter_effect_433cc0(127,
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
        skill_index = 8;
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
                spawn_owned_object_via_manager(820, v329, v160, v80, 1, v489, 2);
            }
            ++work_short_0;
        }
        if ( sequence_index == 1 && sequence_time >= 16 || sequence_index == 2 && sequence_time >= 16 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(4) )
        {
            set_action_and_finalize(0);
            return;
        }
        return;
    case 520:
        if ( !sequence_index || sequence_index == 3 )
        {
            resolve_stage_surface_landing_transition();
        }
        skill_index = 1;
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
            set_action_and_finalize(0);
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
                v473,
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
            emit_fighter_effect_433cc0(127,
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
        skill_index = 1;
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
            emit_fighter_effect_433cc0(128, v331, position_y, v85, -1);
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
                set_action_and_finalize(0);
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
                        v488,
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
                        v467,
                        3);
                }
            }
            if ( sequence_entry(1) )
            {
                dispatch_character_wave_handle(4u);
                collision_result = 0;
                remaining_hits = 1;
                byte_7cd = 1;
                velocity_x = 15.0;
                velocity_y = 17.5;
                acceleration_y = 0.75;
                emit_fighter_effect_433cc0(127,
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
        skill_index = 5;
        if ( !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( sequence_entry(1) )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( sequence_entry(2) )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( sequence_entry(3) )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( sequence_entry(4) )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( !sequence_index || sequence_index == 2 || sequence_index == 3 || sequence_index == 4 )
        {
            if ( !frame_timer && frame_index == 2 )
            {
                consume_spirit(200, 120);
                charge_card_gauge(25);
                if ( !(unsigned char)is_y_at_or_below_stage_surface(reinterpret_cast<void *>(opponent)) )
                    remaining_hits = 0;
            }
            if ( collision_result == 1 )
            {
                next_sequence_block();
                opponent->set_action_and_finalize(100);
                opponent->zero_velocity_acceleration();
                opponent->facing = -facing;
                v334 = (double)(95 * facing) + position_x;
                opponent->position_x = v334;
                opponent->position_y = position_y;
            }
        }
        if ( sequence_index == 1 && !frame_timer )
        {
            if ( frame_index == 1 )
            {
                opponent->set_action_and_finalize(102);
                v335 = (double)(55 * facing) + position_x;
                opponent->position_x = v335;
            }
            if ( !frame_timer )
            {
                if ( frame_index == 2 )
                {
                    v336 = (double)(25 * facing) + position_x;
                    opponent->position_x = v336;
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 3 )
                    {
                        v337 = (double)(20 * facing) + position_x;
                        opponent->position_x = v337;
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 4 )
                        {
                            opponent->set_action_and_finalize(100);
                            v338 = (double)(25 * facing) + position_x;
                            opponent->position_x = v338;
                        }
                        if ( !frame_timer )
                        {
                            if ( frame_index == 5 )
                            {
                                if ( opponent->health <= 0 )
                                {
                                    opponent->position_x = (double)(45 * facing) + position_x;
                                    opponent->hit_velocity_x = -10.0;
                                    opponent->hit_velocity_y = 7.5;
                                    opponent->set_action_and_finalize(71);
                                    opponent->facing = -facing;
                                }
                                else
                                {
                                    opponent->set_action_and_finalize(53);
                                    v339 = (double)(45 * facing) + position_x;
                                    opponent->position_x = v339;
                                }
                            }
                            if ( !frame_timer && frame_index == 7 && work_flag_0 )
                            {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action_and_finalize(529);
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
        skill_index = 5;
        if ( !input_c )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
        {
            set_action_and_finalize(0);
            return;
        }

        if ( sequence_entry(1) )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( sequence_entry(2) )
        {
            set_action_and_finalize(0);
            return;
        }
        if (sequence_entry(3)) { set_action_and_finalize(0); return; }
        if (sequence_entry(4)) { set_action_and_finalize(0); return; }
        if ( !sequence_index || sequence_index == 2 || sequence_index == 3 || sequence_index == 4 )
        {
            if ( !frame_timer && frame_index == 2 )
            {
                consume_spirit(200, 120);
                charge_card_gauge(25);
                if ( !(unsigned char)is_y_at_or_below_stage_surface(reinterpret_cast<void *>(opponent)) )
                    remaining_hits = 0;
            }
            if ( collision_result == 1 )
            {
                next_sequence_block();
                opponent->set_action_and_finalize(100);
                opponent->zero_velocity_acceleration();
                opponent->facing = -facing;
                v340 = (double)(95 * facing) + position_x;
                opponent->position_x = v340;
                opponent->position_y = position_y;
            }
        }
        if ( sequence_index == 1 && !frame_timer )
        {
            if ( frame_index == 1 )
            {
                opponent->set_action_and_finalize(102);
                v341 = (double)(55 * facing) + position_x;
                opponent->position_x = v341;
            }
            if ( !frame_timer )
            {
                if ( frame_index == 2 )
                {
                    v342 = (double)(25 * facing) + position_x;
                    opponent->position_x = v342;
                }
                if ( !frame_timer )
                {
                    if ( frame_index == 3 )
                    {
                        v343 = (double)(20 * facing) + position_x;
                        opponent->position_x = v343;
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 4 )
                        {
                            // Target keeps the signed facing_value product as an integer FISUB operand.
                            v344 = position_x - (5 * facing);
                            opponent->position_x = v344;
                            opponent->facing = facing;
                        }
                        if ( !frame_timer )
                        {
                            if ( frame_index == 5 )
                            {
                                if ( opponent->health <= 0 )
                                {
                                    opponent->position_x = position_x - (25 * facing);
                                    opponent->hit_velocity_x = -10.0;
                                    opponent->hit_velocity_y = 7.5;
                                    opponent->set_action_and_finalize(71);
                                    opponent->facing = facing;
                                }
                                else
                                {
                                    opponent->set_action_and_finalize(53);
                                    v345 = position_x - (25 * facing);
                                    opponent->position_x = v345;
                                }
                            }
                            if ( !frame_timer && frame_index == 7 && work_flag_0 )
                            {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action_and_finalize(529);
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
            set_action_and_finalize(0);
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
                set_action_and_finalize(9);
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
        skill_index = 9;
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 2 )
            {
                consume_spirit(200, 120);
                charge_card_gauge(30);
                dispatch_character_wave_handle(0xAu);
            }
            if ( collision_result == 3 )
            {
                remaining_hits = 1;
                collision_result = 0;
                next_sequence_block();
                dispatch_character_wave_handle(0xBu);
                return;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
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
                        collision_result = 0;
                        remaining_hits = 1;
                        byte_7cd = 1;
                    }
                    if ( !frame_timer && frame_index == 12 )
                    {
                        v486[0] = 60.0;
                        v486[1] = 0.0;
                        v486[2] = 0.0;
                        v95 = (unsigned char)facing;
                        v161 = position_y + 115.0;
                        v348 = (double)(150 * (char)v95) + position_x;
                        spawn_owned_object_via_manager(821, v348, v161, v95, 1, v486, 3);
                    }
                }
            }
            return;
        }
        if ( sequence_index != 1 )
            return;
        {
            set_action_and_finalize(0);
            return;
        }
    case 540: {
            if (sequence_index == 0 || sequence_index == 1 ||
                (sequence_index == 2 && frame_index <= 2) || sequence_index == 4)
            resolve_stage_surface_landing_transition();
            skill_index = 2;
            if (!input_b) work_flag_0 = 0;
            if (advance_frame_and_dispatch()) set_action_and_finalize(0);
            if (sequence_entry(1) || sequence_entry(2) || sequence_entry(5)) {
                set_action_and_finalize(0); return;
            }
            if (sequence_index == 0) {
                if (frame_index >= 6) velocity_x -= 0.5;
                if (velocity_x < 0.0f) velocity_x = 0.0f;
                if (!frame_timer && frame_index == 4) {
                    consume_spirit(200, 120);
                    charge_card_gauge(25);
                    v477[0] = 0.0f; v477[1] = 0.0f; v477[2] = 0.0f;
                    spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, v477, 3);
                    velocity_x = 12.5f;
                    emit_fighter_effect_433cc0(128,
                        static_cast<float>(100 * facing) + position_x, position_y, facing, -1);
                    dispatch_character_wave_handle(5);
                }
            }
            if (sequence_index == 1) {
                if (frame_index >= 3) velocity_x -= 1.0;
                if (velocity_x < 0.0f) velocity_x = 0.0f;
                if (!frame_timer && frame_index == 3) {
                    v484[0] = 0.0f; v484[1] = 0.0f; v484[2] = 1.0f;
                    spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, v484, 3);
                    velocity_x = 12.5f;
                    emit_fighter_effect_433cc0(127, position_x, position_y, facing, -1);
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
                        emit_fighter_effect_433cc0(127, position_x, position_y, facing, -1);
                    }
                    if (!frame_timer && frame_index == 7) {
                        dispatch_character_wave_handle(6);
                        charge_card_gauge(25);
                        v479[0] = 0.0f; v479[1] = 0.0f; v479[2] = 2.0f;
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, v479, 3);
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
                        emit_fighter_effect_433cc0(127, position_x, position_y, facing, -1);
                    }
                    if (!frame_timer && frame_index == 7) {
                        dispatch_character_wave_handle(6);
                        charge_card_gauge(25);
                        v485[0] = 0.0f; v485[1] = 0.0f; v485[2] = 2.0f;
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, v485, 3);
                    }
                }
            }
            return;
        }
    case 545:
        resolve_stage_surface_landing_transition();
        skill_index = 6;
        if ( !input_b )
            work_flag_0 = 0;
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        v101 = sequence_time;
        if ( !v101 && !frame_timer && !frame_index && sequence_index == 1 )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( !sequence_index )
        {
            if ( frame_index <= 7 && !(sequence_time % 5) && velocity_x > 0.0 )
                emit_fighter_effect_433cc0(127,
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
                        v490,
                        4);
                }
                if ( !frame_timer && frame_index == 7 )
                    velocity_x = velocity_x * 0.5;
            }
        }
        return;
    case 546:
        resolve_stage_surface_landing_transition();
        skill_index = 6;
        if ( frame_index == 6 )
        {
            if ( collision_result )
            {
                if ( remaining_hits > 0 && (short)++work_short_0 >= 6 )
                {
                    collision_result = 0;
                    work_short_0 = 0;
                }
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        v102 = sequence_time;
        if ( !v102 && !frame_timer && !frame_index && sequence_index == 1 )
        {
            set_action_and_finalize(0);
            return;
        }
        if ( !sequence_index )
        {
            if ( frame_index <= 7 && !(sequence_time % 5) && velocity_x > 0.0 )
                emit_fighter_effect_433cc0(127,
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
                        v491,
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
                set_action_and_finalize(0);
            if ( !sequence_index && !frame_timer && frame_index == 5 )
            {
                byte_7e5 = 1;
                word_7e6 = 4;
                consume_spirit(200, 120);
                collision_result = 1;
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
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            byte_7e5 = 1;
            word_7e6 = 5;
            consume_spirit(200, 120);
            collision_result = 1;
            charge_card_gauge(50);
        }
        return;
    case 570:
    case 571:
        resolve_stage_surface_landing_transition();
        if ( sequence_index == 2 && sequence_time >= 24 )
        { next_sequence_block(); return; }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_entry(1) )
        {
            byte_7e5 = 1;
            word_7e6 = 6;
            consume_spirit(200, 120);
            collision_result = 1;
            charge_card_gauge(50);
        }
        return;
    case 600:
        if ( frame_index <= 6 || frame_index >= 11 )
            resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( work_short_0 )
            goto LABEL_1769;
        if ( collision_result == 1 )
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
                v481,
                3);
            dispatch_character_wave_handle(0x33u);
        }
        if ( work_short_0 || !collision_result )
        {
        LABEL_1769:
            if ( (unsigned char)advance_frame_and_dispatch() )
                set_action_and_finalize(0);
            if ( !sequence_index )
            {
                if ( !frame_timer && frame_index == 5 )
                {
                    pending_time_stop = 40;
                    dispatch_indexed_event_member(0x17u);
                    v104 = (unsigned char)facing;
                    v201 = position_y + 107.0;
                    v352 = (double)(20 * (char)v104) + position_x;
                    emit_fighter_effect_433cc0(115, v352, v201, v104, 1);
                    dispatch_indexed_sequence_window_45c8b0(0, 2, 0x3C);
                    advance_secondary_event_effect_cycle();
                }
                if ( !frame_timer && frame_index == 7 )
                {
                    velocity_x = 30.0;
                    int facing_600 = (unsigned char)facing;
                    v353 = (double)(200 * (char)facing_600) + position_x;
                    emit_fighter_effect_433cc0(128, v353, position_y, facing_600, -1);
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
                    reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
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
        if ( collision_result )
        {
            if ( remaining_hits > 0 && (short)++work_short_0 >= 2 )
            {
                work_short_0 = 0;
                collision_result = 0;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 2 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v110 = (unsigned char)facing;
                v202 = position_y + 87.0;
                v358 = (double)(63 * (char)v110) + position_x;
                emit_fighter_effect_433cc0(115, v358, v202, v110, 1);
                dispatch_indexed_sequence_window_45c8b0(0, 3, 0x3C);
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
                        v487,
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
                                    v177, -1, v458, 3);
                            }
                            else
                            {
                                v177 = (unsigned char)facing;
                                spawn_owned_object_via_manager(821,
                                    (float)((double)(150 * (char)v177) + position_x),
                                    position_y,
                                    v177, 1, v458, 3);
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
            set_action_and_finalize(0);
        if ( !sequence_time )
        {
            if ( !frame_timer && !frame_index && sequence_index == 1 )
            {
                sequence_time = 0;
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v380 = position_y + 100.0;
                emit_fighter_effect_433cc0(115, position_x, v380, facing, 1);
                dispatch_indexed_sequence_window_45c8b0(0, 2, 0x3C);
                advance_secondary_event_effect_cycle();
                dispatch_character_wave_handle(0x36u);
            }
            if ( sequence_entry(3) )
            {
                word_7ea = 240;
                word_7ec = 1;
                payload_446[0] = 0.0;
                payload_446[1] = 0.0;
                payload_446[2] = 0.0;
                v381 = position_y + 100.0;
                spawn_owned_object_via_manager(852,
                    position_x,
                    v381,
                    (unsigned char)facing,
                    1,
                    payload_446,
                    3);
                // Target converts each roll as unsigned before the float payload store.
                payload_446[0] = (float)(unsigned int)selector_random_roll(0x168u);
                payload_446[2] = 1.0;
                v382 = position_y + 100.0;
                spawn_owned_object_via_manager(852,
                    position_x,
                    v382,
                    (unsigned char)facing,
                    1,
                    payload_446,
                    3);
                payload_446[0] = (float)(unsigned int)selector_random_roll(0x168u);
                v383 = position_y + 100.0;
                spawn_owned_object_via_manager(852,
                    position_x,
                    v383,
                    (unsigned char)-(unsigned char)facing,
                    1,
                    payload_446,
                    3);
                // Target keeps one rounded float counter through this six-step loop.
                v360 = 0.0;
                do
                {
                    payload_446[0] = v360 * 60.0 + 30.0;
                    payload_446[1] = 15.0;
                    payload_446[2] = 2.0;
                    // The target sends unordered angles to the outside path as well.
                    if ( !(payload_446[0] >= 0.0 && payload_446[0] <= 180.0) )
                        spawn_owned_object_via_manager(821,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        -1,
                        payload_446,
                        3);
                    else
                        spawn_owned_object_via_manager(821,
                        position_x,
                        position_y,
                        (unsigned char)facing,
                        1,
                        payload_446,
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
            if (advance_frame_and_dispatch()) { set_action_and_finalize(0); return; }
            if (sequence_entry(1)) { set_action_and_finalize(0); return; }
            if (sequence_index == 0) {

                if ( collision_result == 1 )
                {
                    v468[0] = 0.0;
                    v468[1] = 0.0;
                    v468[2] = 0.0;
                    spawn_owned_object_via_manager(853,
                        position_x,
                        static_cast<float>(position_y + 100.0),
                        facing,
                        1,
                        v468,
                        3);
                    zero_velocity_acceleration();
                    next_sequence_block();
                    position_x = opponent->position_x;
                    reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
                    collision_result = 0;
                }
                if ( frame_index <= 8 && collision_result )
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
                        emit_fighter_effect_433cc0(115, v386, v204, v116, 1);
                        dispatch_indexed_sequence_window_45c8b0(0, 5, 0x3C);
                        advance_secondary_event_effect_cycle();
                    }
                    if ( !frame_timer )
                    {
                        if ( frame_index == 7 )
                        {
                            velocity_x = 40.0;
                            v387 = (double)(200 * facing) + position_x;
                            emit_fighter_effect_433cc0(128, v387, position_y, facing, -1);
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
                    reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
                }
            }
            if (sequence_index == 2) {
                if (sequence_time % 5 == 0) {
                    if (work_short_0 < 16) {
                        payload_444[0] = 0.0;
                        payload_444[1] = 0.0;
                        payload_444[2] = 2.0;
                        spawn_owned_object_via_manager(853,
                            opponent->position_x,
                            static_cast<float>(opponent->position_y + 100.0),
                            (unsigned char)facing,
                            1,
                            payload_444,
                            3);
                        payload_444[2] = 1.0;
                        v120 = work_short_0;
                        if ( !v120 || v120 == 8 )
                            payload_444[0] = 0.0;
                        v121 = work_short_0;
                        if ( v121 == 1 || v121 == 9 )
                            payload_444[0] = 180.0;
                        v122 = work_short_0;
                        if ( v122 == 2 || v122 == 10 )
                            payload_444[0] = 90.0;
                        v123 = work_short_0;
                        if ( v123 == 3 || v123 == 11 )
                            payload_444[0] = 270.0;
                        v124 = work_short_0;
                        if ( v124 == 4 || v124 == 12 )
                            payload_444[0] = 45.0;
                        v125 = work_short_0;
                        if ( v125 == 5 || v125 == 13 )
                            payload_444[0] = 225.0;
                        v126 = work_short_0;
                        if ( v126 == 6 || v126 == 14 )
                            payload_444[0] = 135.0;
                        v127 = work_short_0;
                        if ( v127 == 7 || v127 == 15 )
                            payload_444[0] = 315.0;
                        v389 = 90.0 - payload_444[0];
                        // Target adds peerY+100 before adding the sine contribution.
                        double v442 = lookup_orientation_sine_quantized_abs(v389) * 200.0 + (opponent->position_y + 100.0);
                        v390 = 90.0 - payload_444[0];
                        double v364 = lookup_orientation_cosine_quantized_abs(v390) * 200.0;
                        // Target prepares trailing spawn arguments before the remaining sine-Y/cosine-X calls.
                        spawn_owned_object_via_manager(853,
                            (v364 - lookup_orientation_cosine_quantized_abs(-payload_444[0]) * 150.0) * (double)facing
                            + opponent->position_x,
                            v442 - lookup_orientation_sine_quantized_abs(-payload_444[0]) * 150.0,
                            facing, 1, payload_444, 3);
                        payload_444[2] = 3.0;
                        // Target computes these coordinates within the spawn argument schedule.
                        spawn_owned_object_via_manager(853,
                            lookup_orientation_cosine_quantized_abs((float)(90.0 - payload_444[0])) * 250.0 * (double)facing
                            + opponent->position_x,
                            lookup_orientation_sine_quantized_abs((float)(90.0 - payload_444[0])) * 250.0
                            + (opponent->position_y + 100.0),
                            facing, 1, payload_444, 3);
                        ++work_short_0;
                    }
                }
                if (work_short_0 >= 16) next_sequence_block();
            }
            if ( sequence_index == 3 )
            {
                if ( !frame_timer && frame_index == 1 )
                {
                    remaining_hits = 1;
                    collision_result = 0;
                    velocity_x = 0.0;
                    velocity_y = 60.0;
                }
                if ( collision_result == 1 )
                {
                    v470[0] = -90.0;
                    v470[1] = 0.0;
                    v470[2] = 0.0;
                    spawn_owned_object_via_manager(853,
                        position_x,
                        static_cast<float>(position_y + 100.0),
                        (unsigned char)facing,
                        1,
                        v470,
                        3);
                    collision_result = 0;
                    remaining_hits = 0;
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
        if ( collision_result )
        {
            if ( remaining_hits > 0 && (short)++work_short_0 >= 2 )
            {
                work_short_0 = 0;
                collision_result = 0;
            }
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 2 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v129 = (unsigned char)facing;
                v205 = position_y + 87.0;
                v399 = (double)(63 * (char)v129) + position_x;
                emit_fighter_effect_433cc0(115, v399, v205, v129, 1);
                dispatch_indexed_sequence_window_45c8b0(0, 4, 0x3C);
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
                        v472,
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
                                    v459,
                                    3);
                            }
                            else
                            {
                                spawn_owned_object_via_manager(821,
                                    (double)(150 * (char)facing) + position_x,
                                    position_y,
                                    (unsigned char)facing,
                                    1,
                                    v459,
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
            float payload_452[3];
            resolve_stage_surface_landing_transition();
            publish_texture_state(3, 2);
            if ( sequence_index == 1 && sequence_time >= 16 )
            {
                next_sequence_block();
            }
            else
            {
                if ( (unsigned char)advance_frame_and_dispatch() )
                    set_action_and_finalize(0);
                if ( !sequence_time )
                {
                    if ( !frame_timer && !frame_index && sequence_index == 1 )
                    {
                        sequence_time = 0;
                        pending_time_stop = 40;
                        dispatch_indexed_event_member(0x17u);
                        v402 = position_y + 100.0;
                        emit_fighter_effect_433cc0(115, position_x, v402, facing, 1);
                        dispatch_indexed_sequence_window_45c8b0(0, 2, 0x3C);
                        advance_secondary_event_effect_cycle();
                        dispatch_character_wave_handle(0x36u);
                    }
                    if ( sequence_entry(3) )
                    {
                        word_7ea = 600;
                        payload_452[0] = 0.0;
                        payload_452[1] = 0.0;
                        payload_452[2] = 0.0;
                        v403 = position_y + 100.0;
                        spawn_owned_object_via_manager(855,
                            position_x,
                            v403,
                            (unsigned char)facing,
                            1,
                            payload_452,
                            3);
                        payload_452[0] = (float)(unsigned int)selector_random_roll(0x258u);
                        payload_452[2] = 1.0;
                        v404 = position_y + 100.0;
                        spawn_owned_object_via_manager(855,
                            position_x,
                            v404,
                            (unsigned char)facing,
                            1,
                            payload_452,
                            3);
                        payload_452[0] = (float)(unsigned int)selector_random_roll(0x168u);
                        v405 = position_y + 100.0;
                        spawn_owned_object_via_manager(855,
                            position_x,
                            v405,
                            (unsigned char)-(unsigned char)facing,
                            1,
                            payload_452,
                            3);
                        v366 = 0.0;
                        do
                        {
                            payload_452[0] = (float)(unsigned int)selector_random_roll(0x168u);
                            payload_452[1] = 0.0;
                            payload_452[2] = 2.0;
                            v406 = position_y + 100.0;
                            spawn_owned_object_via_manager(855,
                                position_x,
                                v406,
                                (unsigned char)facing,
                                1,
                                payload_452,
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
                payload_455[0] = 10.0 - (float)(unsigned int)selector_random_roll(0x2Du);
                payload_455[1] = 0.0;
                payload_455[2] = 2.0;
                v443 = position_y + 20.0;
                work_float_0 = v443 - (float)(unsigned int)selector_random_roll(0x28u);
                spawn_owned_object_via_manager(856,
                    (float)(unsigned int)selector_random_roll(100) + position_x - 50.0,
                    work_float_0,
                    facing,
                    (unsigned char)(2 * (position_y >= work_float_0) - 1),
                    payload_455, 3);
                payload_455[0] = 0.0;
                payload_455[1] = (double)work_short_0 * 0.0 + 45.0;
                payload_455[2] = 5.0;
                spawn_owned_object_via_manager(856,
                    position_x,
                    position_y,
                    (unsigned char)facing,
                    1,
                    payload_455,
                    3);
            }
            ++work_short_0;
        }
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !sequence_index )
        {
            if ( !frame_timer && frame_index == 5 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v134 = (unsigned char)facing;
                v208 = position_y + 107.0;
                v410 = (double)(20 * (char)v134) + position_x;
                emit_fighter_effect_433cc0(115, v410, v208, v134, 1);
                dispatch_indexed_sequence_window_45c8b0(0, 3, 0x3C);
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
                    emit_fighter_effect_433cc0(128, v411, position_y, v135, -1);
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
                reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
        }
        return;
    case 607:
        resolve_stage_surface_landing_transition();
        publish_texture_state(3, 2);
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !sequence_index && !frame_timer )
        {
            if ( frame_index == 3 )
            {
                pending_time_stop = 40;
                dispatch_indexed_event_member(0x17u);
                v412 = position_y + 90.0;
                emit_fighter_effect_433cc0(115, position_x, v412, facing, 1);
                dispatch_indexed_sequence_window_45c8b0(0, 4, 0x3C);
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
                spawn_owned_object_via_manager(857, v414, v168, v182, 1, v474, 3);
                dispatch_character_wave_handle(0x37u);
                publish_battle_layout_scalar(10.0);
            }
        }
        return;
    case 695:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( !sequence_index && !frame_timer && frame_index == 5 )
        {
            dispatch_indexed_event_member(0x37u);
            v415 = position_y + 100.0;
            emit_fighter_effect_433cc0(140, position_x, v415, facing, 1);
            v416 = position_y + 100.0;
            emit_fighter_effect_433cc0(140, position_x, v416, facing, 1);
            v417 = position_y + 100.0;
            emit_fighter_effect_433cc0(140, position_x, v417, facing, 1);
            v418 = position_y + 100.0;
            emit_fighter_effect_433cc0(141, position_x, v418, facing, -1);
            emit_fighter_effect_433cc0(142,
                position_x,
                position_y,
                (unsigned char)facing,
                -1);
        }
        return;
    case 696:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch()
            || sequence_entry(1) )
        {

            set_action_and_finalize(0);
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
            float payload_449[3];
            resolve_stage_surface_landing_transition();
            if (advance_frame_and_dispatch()) set_action_and_finalize(700);
            if (!sequence_index && !frame_timer && frame_index == 7) {
                payload_449[0] = -120.0f;
                payload_449[1] = 0.0f;
                payload_449[2] = 0.0f;
                spawn_owned_object_via_manager(900,
                    static_cast<float>(140 * facing) + position_x,
                    static_cast<float>(position_y + 20.0), facing, 1, payload_449, 3);
                if (g_battle_difficulty == 3) {
                    payload_449[0] = -95.0f;
                    payload_449[1] = 0.0f;
                    payload_449[2] = 0.0f;
                    spawn_owned_object_via_manager(900,
                        static_cast<float>(140 * facing) + position_x,
                        static_cast<float>(position_y + 20.0), facing, 1, payload_449, 3);
                }
                dispatch_character_wave_handle(12);
                for (float ray = 0.0f; ray < 8.0f; ray += 1.0f) {
                    payload_449[0] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(18))) + (ray * 45.0 + 22.5));
                    payload_449[1] = 20.0f;
                    payload_449[2] = 5.0f;
                    if (payload_449[0] >= 0.0f && payload_449[0] <= 180.0f) {
                        spawn_owned_object_via_manager(900,
                            static_cast<float>(140 * facing) + position_x,
                            position_y, facing, 1, payload_449, 3);
                    } else {
                        spawn_owned_object_via_manager(900,
                            static_cast<float>(140 * facing) + position_x,
                            position_y, facing, -1, payload_449, 3);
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
                        spawn_owned_object_via_manager(900, position_x, position_y, facing, 1, v460, 3);
                    else
                        spawn_owned_object_via_manager(900, position_x, position_y, facing, -1, v460, 3);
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
                v425 = opponent->position_y + 100.0;
                spawn_owned_object_via_manager(901,
                    opponent->position_x,
                    v425,
                    (unsigned char)facing,
                    1,
                    v476,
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
                    v478,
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
            set_action_and_finalize(700);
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
                set_action_and_finalize(700);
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
        emit_fighter_effect_433cc0(128, v428, position_y, facing, -1);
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
                reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
        }
        return;
    case 730:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(700);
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
                v480,
                3);
            dispatch_character_wave_handle(0x34u);
            goto LABEL_1593;
        }
        return;
    case 731:
        resolve_stage_surface_landing_transition();
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(700);
        if ( !sequence_index && !frame_timer && frame_index == 6 )
        {
            v482[0] = 0.0;
            v482[1] = 120.0;
            v482[2] = 6.0;
            v185 = (unsigned char)facing;
            v173 = position_y - 20.0;
            v431 = (double)(100 * (char)v185) + position_x;
            spawn_owned_object_via_manager(902, v431, v173, v185, 1, v482, 3);
            dispatch_character_wave_handle(0x37u);
        LABEL_1593:
            publish_battle_layout_scalar(10.0);
        }
        return;
    case 740:
        if ( (unsigned char)advance_frame_and_dispatch() )
            set_action_and_finalize(0);
        if ( sequence_index )
            goto LABEL_1720;
        if ( frame_timer )
            goto LABEL_1715;
        if ( frame_index == 7 )
        {
            velocity_x = 30.0;
            v226 = (unsigned char)facing;
            v432 = (double)(200 * (char)v226) + position_x;
            emit_fighter_effect_433cc0(128, v432, position_y, v226, -1);
            center_x = 35.0;
            center_y = 70.0;
            dispatch_character_wave_handle(0x32u);
            word_7e6 = 10;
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
                reinterpret_cast<FighterActionScratchView *>(raw + 4)->reset();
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
            set_action_and_finalize(700);
        if ( !sequence_index && !frame_timer && frame_index == 7 )
        {
            byte_655 = 1;
            finalize_sequence_entry(-1);
            publish_texture_state(2, -1);
            copy_action_word_176_to_174();
            control_step = 0;
            control_phase = 1;
            control_word_1 = 0;
            control_delay = 0;
            control_word_0 = 0;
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
        if (advance_frame_and_dispatch()) set_action_and_finalize(700);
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
            set_action_and_finalize(0);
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
            set_action_and_finalize(700);
        return;
    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}

} // namespace th105
