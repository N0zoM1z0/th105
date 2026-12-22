#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/sakuya/SakuyaActions.hpp"

using namespace th105;

namespace th105 {

    // Target-observed members for this root; opponent uses the same partial view.

} // namespace th105

__forceinline void Sakuya::idle_motion()
{
            if(!carry_dash_momentum)zero_velocity_acceleration();
            else {
                if(velocity_x>0.0) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0) {
                        zero_velocity_acceleration();
                        carry_dash_momentum=0;
                    }
                }
                if(velocity_x<0.0) {
                    velocity_x+=0.5;
                    if(velocity_x>0.0) {
                        zero_velocity_acceleration();
                        carry_dash_momentum=0;
                    }
                }
            }
        }

namespace th105 {

    extern int g_battle_difficulty;
    }
namespace th105 {
#define RANDOM_FLOAT(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define KNIFE(p, r, yoff, xoff)                                                                    \
    do {                                                                                           \
        if ((xoff) == 0.0)                                                                         \
            spawn_owned_object_via_manager(                                                        \
                800, lookup_orientation_cosine_quantized_abs(-(p)[0]) * (r) * facing + position_x, \
                lookup_orientation_sine_quantized_abs(-(p)[0]) * (r) + position_y + (yoff),        \
                static_cast<unsigned char>(facing), 1, p, 3);  \
        else                                                                                       \
            spawn_owned_object_via_manager(                                                        \
                800,                                                                               \
                (lookup_orientation_cosine_quantized_abs(-(p)[0]) * (r) + (xoff)) * facing +       \
                    position_x,                                                                    \
                lookup_orientation_sine_quantized_abs(-(p)[0]) * (r) + position_y + (yoff),        \
                static_cast<unsigned char>(facing), 1, p, 3);  \
    } while (0)
#define AIM_KNIVES()                                                                       \
    do {                                                                                   \
        float dx = (attack_state.opponent->position_x - position_x) * facing;              \
        work_float_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx); \
        if (work_float_2 < -10.0)                                                          \
            work_float_2 = -10.0;                                                          \
        if (work_float_2 > 10.0)                                                           \
            work_float_2 = 10.0;                                                           \
        work_short_0 = 1;                                                                  \
        consume_spirit(200, 45);                                                           \
    } while (0)
#define AIM_KNIVES_TAIL()                                                                  \
    do {                                                                                   \
        float dx = (attack_state.opponent->position_x - position_x) * facing;              \
        work_float_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx); \
        if (work_float_2 < -10.0)                                                          \
            work_float_2 = -10.0;                                                          \
        if (work_float_2 > 10.0)                                                           \
            work_float_2 = 10.0;                                                           \
        {                                                                                  \
            work_short_0 = 1;                                                              \
            consume_spirit(200, 45);                                                       \
            return;                                                                        \
        }                                                                                  \
    } while (0)
#define AIM_KNIVES_HIGH()                                                                  \
    do {                                                                                   \
        float dx = (attack_state.opponent->position_x - position_x) * facing;              \
        work_float_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx); \
        if (work_float_2 < 40.0)                                                           \
            work_float_2 = 40.0;                                                           \
        if (work_float_2 > 60.0)                                                           \
            work_float_2 = 60.0;                                                           \
        work_short_0 = 1;                                                                  \
        consume_spirit(200, 45);                                                           \
    } while (0)
#define AIM_KNIVES_HIGH_TAIL()                                                             \
    do {                                                                                   \
        float dx = (attack_state.opponent->position_x - position_x) * facing;              \
        work_float_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx); \
        if (work_float_2 < 40.0)                                                           \
            work_float_2 = 40.0;                                                           \
        if (work_float_2 > 60.0)                                                           \
            work_float_2 = 60.0;                                                           \
        {                                                                                  \
            work_short_0 = 1;                                                              \
            consume_spirit(200, 45);                                                       \
            return;                                                                        \
        }                                                                                  \
    } while (0)
#define SPELL_FLASH(x,y,cost) do { \
    pending_time_stop = 40; \
    continuous_time_stop_ticks = 0; \
    alternating_time_stop_ticks = 0; \
    dispatch_indexed_event_member(SystemSoundSpellDeclare); \
    emit_effect(CommonEffectSpellCall,x,y,static_cast<unsigned char>(facing),1); \
    dispatch_indexed_sequence_window(0,cost,60); \
    advance_secondary_event_effect_cycle(); \
} while (0)
#define ENTRY(n) (sequence_time==0&&frame_timer==0&&frame_index==0&&sequence_index==(n))
#define FRAME(n,f) (sequence_index==(n)&&frame_timer==0&&frame_index==(f))
#define ADVANCE_TO(n) do {if(advance_frame_and_dispatch())set_action(n);}while(0)
#define SMOKE(dir)                                                                          \
    do {                                                                                    \
        emit_effect(CommonEffectDashLineAlternate, position_x + 50.0 - static_cast<float>(mt19937_next_u32() % 100u), \
                    static_cast<float>(mt19937_next_u32() % 200u) + position_y, dir, 1);    \
    } while (0)
#define FALL_LAND()                                                                     \
    do {                                                                                \
        velocity_y -= acceleration_y;                                                   \
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { \
            set_action(FighterLand);                                                             \
            position_y = stage_surface_height_at_x(this);                               \
            zero_velocity_acceleration();                                               \
            return;                                                                     \
        }                                                                               \
    } while (0)
} // namespace th105

    void Sakuya::update_action() {
        // Out-of-range difficulty retains the target's uninitialized stack read.
        int threshold;
        default_center_x=0;
        default_center_y=94;
        if(current_action > FighterHitReactionLast&&current_action < FighterAirGuard + 1&&!work_flag_1) {
            work_flag_1=1;
            if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst)
                spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x, position_y + 94.0,
                                               static_cast<unsigned char>(facing), 1, 0, 0);
            if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard)
                spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x, position_y + 60.0,
                                               static_cast<unsigned char>(facing), 1, 0, 0);
            if (current_action == FighterAirGuard)
                spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x, position_y + 100.0,
                                               static_cast<unsigned char>(facing), 1, 0, 0);
        }
        // These durations are advanced even when hit stop skips the action below.
        if (alternating_time_stop_ticks > 0) {
            if (attack_state.opponent->attack_state.health <= 0 ||
                attack_state.health <= 0 || is_in_hit_reaction(this))
                alternating_time_stop_ticks = 0;
            if (current_action >= FighterSpellActionFirst && current_action <= FighterSpellActionLast &&
                (current_action != SakuyaSpellPrivateSquare || sequence_index < 4))
                alternating_time_stop_ticks = 0;
            if (!(alternating_time_stop_ticks % 2))
                pending_time_stop = 1;
            --alternating_time_stop_ticks;
        }
        if (continuous_time_stop_ticks > 0) {
            if (attack_state.opponent->attack_state.health <= 0 || attack_state.health <= 0) {
                continuous_time_stop_ticks = 0;
                attack_state.opponent->color_mode = ColorModeNormal;
            }
            if (current_action >= FighterSpellActionFirst && current_action <= FighterSpellActionLast &&
                (current_action != SakuyaSpellSakuyasWorld || sequence_index < 4)) {
                continuous_time_stop_ticks = 0;
                attack_state.opponent->color_mode = ColorModeNormal;
            }
            melee_invulnerable_time = 2;
            bullet_invulnerable_time = 2;
            pending_time_stop = 2;
            attack_state.opponent->color_mode = ColorModeGrayscale;
            --continuous_time_stop_ticks;
            if (continuous_time_stop_ticks <= 0)
                attack_state.opponent->color_mode = ColorModeNormal;
        }
        if(attack_state.hit_stop||attack_state.opponent->time_stop)return;
        switch(current_action) {
            case FighterStand:
            {
                resolve_stage_surface_landing_transition();
                if(velocity_x==0.0)carry_dash_momentum=0;
                idle_motion();
                break;
            }
            case FighterCrouchDown:
            {
                resolve_stage_surface_landing_transition();
                idle_motion();
                if(advance_frame_and_dispatch()&&!frame_index)set_action(FighterCrouch);
                return;
            }
            case FighterCrouch:
            {
                resolve_stage_surface_landing_transition();
                idle_motion();
                break;
            }
            case FighterStandUp:
            {
                resolve_stage_surface_landing_transition();
                idle_motion();
                if(advance_frame_and_dispatch()&&!frame_index)set_action(FighterStand);
                return;
            }
            case FighterWalkForward:
            {
                resolve_stage_surface_landing_transition();
                velocity_x=6.0;
                break;
            }
            case FighterWalkBackward:
            {
                resolve_stage_surface_landing_transition();
                velocity_x=-6.0;
                break;
            }
            case FighterNeutralJump:
            {
                if(!sequence_index) {
                    resolve_stage_surface_landing_transition();
                    if(!sequence_index&&!carry_dash_momentum)zero_velocity_acceleration();
                }
                if(sequence_index>0) {
                    FALL_LAND();
                }
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=0.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                return;
            }
            case FighterForwardJump:
            {
                if(!sequence_index) {
                    resolve_stage_surface_landing_transition();
                    if(!sequence_index&&!carry_dash_momentum)zero_velocity_acceleration();
                }
                if(sequence_index>0) {
                    FALL_LAND();
                }
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=5.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                return;
            }
            case FighterBackwardJump:
            {
                if(!sequence_index) {
                    resolve_stage_surface_landing_transition();
                    if(!sequence_index&&!carry_dash_momentum)zero_velocity_acceleration();
                }
                if(sequence_index>0) {
                    FALL_LAND();
                }
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=-5.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                return;
            }
            case FighterFall:
            {
                if(acceleration_y==0.0)acceleration_y=0.6f;
                FALL_LAND();
                break;
            }
            case FighterLand:
            {
                resolve_stage_surface_landing_transition();
                zero_velocity_acceleration();
                if(advance_frame_and_dispatch()) {
                    if(input_vertical==0)set_action(FighterStand);
                    else set_action(FighterCrouch);
                }
                return;
            }
            case FighterGetUpForward:
            {
                if((!sequence_index&&frame_index<=3)||sequence_index==2)resolve_stage_surface_landing_transition();
                if(sequence_index<2) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(2);
                        return;
                    }
                }
                if(advance_frame_and_dispatch()) {
                    if(fighter_category == FighterCategoryStoryOpponent) {
                        set_action(FighterStoryIdle);
                        melee_invulnerable_time=3;
                        bullet_invulnerable_time=3;
                        return;
                    }
                    set_action(FighterStand);
                    if(input_vertical>0)set_action(FighterCrouchDown);
                }
                if((sequence_index==2&&frame_index==1&&frame_timer==0)) {
                    if(position_x>attack_state.opponent->position_x)facing=-1;
                    if(position_x<attack_state.opponent->position_x)facing=1;
                }
                if((sequence_index==0&&frame_index==4&&frame_timer==0)) {
                    velocity_y=8.0;
                    velocity_x=12.5;
                    acceleration_y=0.7f;
                }
                return;
            }
            case FighterGetUpBack:
            {
                if((!sequence_index&&frame_index<=3)||sequence_index==2)resolve_stage_surface_landing_transition();
                if(sequence_index<2) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(2);
                        return;
                    }
                }
                if(advance_frame_and_dispatch()) {
                    if(fighter_category == FighterCategoryStoryOpponent) {
                        set_action(FighterStoryIdle);
                        melee_invulnerable_time=3;
                        bullet_invulnerable_time=3;
                        return;
                    }
                    set_action(FighterStand);
                    if(input_vertical>0)set_action(FighterCrouchDown);
                }
                if((sequence_index==2&&frame_index==3&&frame_timer==0)) {
                    if(position_x>attack_state.opponent->position_x)facing=-1;
                    if(position_x<attack_state.opponent->position_x)facing=1;
                }
                if((sequence_index==0&&frame_index==4&&frame_timer==0)) {
                    velocity_y=8.0;
                    velocity_x=-12.5;
                    acceleration_y=0.7f;
                }
                return;
            }
            case FighterGetUp:
            {
                resolve_stage_surface_landing_transition();
                if(advance_frame_and_dispatch()) {
                    if(fighter_category == FighterCategoryStoryOpponent) {
                        set_action(FighterStoryIdle);
                        melee_invulnerable_time=3;
                        bullet_invulnerable_time=3;
                        return;
                    }
                    set_action(FighterStand);
                    if(input_vertical>0)set_action(FighterCrouchDown);
                }
                if((sequence_index==0&&frame_index==9&&frame_timer==0)) {
                    if(position_x>attack_state.opponent->position_x)facing=-1;
                    if(position_x<attack_state.opponent->position_x)facing=1;
                }
                return;
            }
            case FighterGroundDashForward:
            {
                resolve_stage_surface_landing_transition();
                carry_dash_momentum=1;
                if(velocity_x>11.0) {
                    velocity_x-=0.75;
                    if(velocity_x<11.0)velocity_x=11.0;
                }
                advance_frame_and_dispatch();
                if(sequence_index==1) {
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(facing));
                    }
                    if(input_vertical<0) {
                        if(input_horizontal*facing>0)set_action(FighterDashHighJumpForward);
                        else set_action(FighterDashHighJump);
                        return;
                    }
                    ++work_short_0;
                    if((input_horizontal*facing<=0&&work_short_0>5)||work_short_0>45) {
                        set_action(FighterGroundDashForwardBrake);
                        return;
                    }
                }
                if((sequence_index==0&&frame_index==3&&frame_timer==0)) {
                    velocity_x=15.0;
                    emit_effect(CommonEffectDashRing,80*facing+position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    emit_effect(CommonEffectDashBurst,position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                return;
            }
            case FighterGroundDashBack:
            {
                if(!sequence_index||sequence_index==3)resolve_stage_surface_landing_transition();
                if(sequence_index==3) {
                    velocity_x+=2.0;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=0.0;
                if(!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
                    velocity_x+=10.0;
                    if(velocity_x>-10.0)velocity_x=-10.0;
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                    }
                }
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        velocity_y=0.0;
                        acceleration_y=0.0;
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(3);
                        return;
                    }
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStand);
                    velocity_x=0.0;
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=-50.0;
                if(ENTRY(1)) {
                    velocity_y=4.0;
                    acceleration_y=0.6f;
                    velocity_x=-30.0;
                    emit_effect(CommonEffectDashRing, position_x, position_y + 80.0,
                                static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1);
                    emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0,
                                static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                return;
            }
            case FighterAirDashForward:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    set_action(FighterLand);
                    return;
                }
                if((sequence_index==1||sequence_index==2)&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(facing));
                }
                advance_frame_and_dispatch();
                if((sequence_index==0&&frame_timer==0&&frame_index==2)) {
                    work_short_0=0;
                    velocity_x=11.0;
                    velocity_y=5.0;
                    acceleration_y=0.6f;
                    emit_effect(CommonEffectDashRing,80*facing+position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    emit_effect(CommonEffectDashBurst,position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                if(ENTRY(2))face_opponent_and_flip_horizontal_velocity();
                return;
            }
            case FighterAirDashBack:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    set_action(FighterLand);
                    return;
                }
                if(sequence_index<3&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                }
                advance_frame_and_dispatch();
                if(!sequence_time) {
                    if(ENTRY(1)) {
                        velocity_x=-11.0;
                        velocity_y=5.0;
                        acceleration_y=0.6f;
                        emit_effect(CommonEffectDashRing, position_x, position_y + 120.0,
                                    static_cast<unsigned char>(-static_cast<unsigned char>(facing)),
                                    1);
                        emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0,
                                    static_cast<unsigned char>(-static_cast<unsigned char>(facing)),
                                    1);
                        dispatch_indexed_event_member(SystemSoundDash);
                    }
                    if(ENTRY(2))face_opponent_and_flip_horizontal_velocity();
                }
                return;
            }
            case FighterGroundDashForwardBrake:
            {
                resolve_stage_surface_landing_transition();
                velocity_x-=0.5;
                if(velocity_x<0.0) {
                    velocity_x=0.0;
                    carry_dash_momentum=0;
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStand);
                    carry_dash_momentum=0;
                }
                return;
            }
            case FighterHighJumpNeutral:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=0.0;
                velocity_y=20.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case FighterHighJumpForward:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=10.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case FighterDashHighJump:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=2.5;
                velocity_y=20.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case FighterDashHighJumpForward:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=10.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case FighterFlight:
            {
                if (advance_frame_and_dispatch()) {
                    set_action(FighterFall);
                    return;
                }
                if(ENTRY(1))dispatch_indexed_event_member(SystemSoundDash);
                if(ENTRY(6)) {
                    set_action(FighterFall);
                    return;
                }
                if (input_vertical > 0) {
                    if (facing * input_horizontal > 0) work_short_1 = -45;
                    else if (facing * input_horizontal < 0) work_short_1 = -135;
                    else work_short_1 = -90;
                }
                else if (input_vertical < 0) {
                    if (facing * input_horizontal > 0) work_short_1 = 45;
                    else if (facing * input_horizontal < 0) work_short_1 = 135;
                    else work_short_1 = 90;
                }
                else {
                    if (facing * input_horizontal > 0) work_short_1 = 0;
                    else if (facing * input_horizontal < 0) work_short_1 = 180;
                }
                if (sequence_index == 5 || sequence_index == 6)                 velocity_y -= acceleration_y;
                if (sequence_index > 0 && sequence_index < 5) {
                    ++work_short_3;
                    work_short_2 = static_cast<short>(work_short_1 - static_cast<short>(static_cast<int>(work_float_1)));
                    if (work_short_2 > 180) work_short_2 -= 360;
                    if (work_short_2 < -180) work_short_2 += 360;
                    if (work_short_2 > 0) {
                        if (weather == WEATHER_SUNNY) work_float_1 = static_cast<float>(work_float_1 + 1.0);
                        else work_float_1 = static_cast<float>(work_float_1 + 0.5);
                    }
                    if (work_short_2 < 0) {
                        if (weather == WEATHER_SUNNY) work_float_1 = static_cast<float>(work_float_1 - 1.0);
                        else work_float_1 = static_cast<float>(work_float_1 - 0.5);
                    }
                    velocity_x = lookup_orientation_cosine_quantized_abs(work_float_1) * work_float_0;
                    velocity_y = lookup_orientation_sine_quantized_abs(work_float_1) * work_float_0;
                    if (position_y > 680.0 && velocity_y > 0.0) velocity_y = 0.0f;
                    work_float_0 = static_cast<float>(work_float_0 + static_cast<double>(0.3f));
                    if (work_float_0 > 12.0f) work_float_0 = 12.0f;
                    if (weather == WEATHER_SUNNY) consume_spirit(5, 1);
                    else consume_spirit(10, 1);
                    rotation_z = -work_float_1;
                    if (velocity_x < 0.0) rotation_z = 180.0 - work_float_1;
                    if (velocity_x < 0.0 && sequence_index == 1) select_sequence(3);
                    if (velocity_x >= 0.0 && sequence_index == 3) select_sequence(1);
                    if (velocity_x < 0.0 && sequence_index == 2) select_sequence(4);
                    if (velocity_x >= 0.0 && sequence_index == 4) select_sequence(2);
                    if (sequence_time % 5 == 1) {
                        emit_effect(CommonEffectDashRing,
                                    lookup_orientation_cosine_quantized_abs(work_float_1) * 100.0 *
                                            facing +
                                        position_x,
                                    lookup_orientation_sine_quantized_abs(work_float_1) * 100.0 +
                                        position_y + 100.0,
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
                                    }
                                    else select_sequence(5);
                                }
                                else {
                                    if (position_x < attack_state.opponent->position_x) {
                                        facing = -facing;
                                        velocity_x = -velocity_x;
                                        select_sequence(6);
                                    }
                                    else select_sequence(5);
                                }
                            }
                            if (sequence_index == 3 || sequence_index == 4) {
                                if (facing == 1) {
                                    if (position_x > attack_state.opponent->position_x) {
                                        facing = -1;
                                        velocity_x = -velocity_x;
                                        select_sequence(5);
                                    }
                                    else select_sequence(6);
                                    return;
                                }
                                if (position_x < attack_state.opponent->position_x) {
                                    facing = -facing;
                                    velocity_x = -velocity_x;
                                    select_sequence(5);
                                }
                                else select_sequence(6);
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
                    }
                    else {
                        set_action(FighterLand);
                        zero_velocity_acceleration();
                    }
                }
                return;
            }
            case FighterFlightLanding:
            {
                resolve_stage_surface_landing_transition();
                if(velocity_x>0.0) {
                    velocity_x-=0.75;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                if(velocity_x<0.0) {
                    velocity_x+=0.75;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                ADVANCE_TO(FighterStand);
                return;
            }
            case FighterBorderEscapeJump:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance_frame_and_dispatch();
                if(ENTRY(1)) {
                    velocity_x=0.0;
                    velocity_y=20.0;
                    acceleration_y=0.7f;
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
                return;
            }
            case FighterBorderEscapeJumpForward:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance_frame_and_dispatch();
                if(!ENTRY(1))return;
                velocity_x=10.0;
                velocity_y=15.0;
                acceleration_y=0.7f;
                carry_dash_momentum=0;
                emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                return;
            }
            case FighterHighJumpBack:
            case FighterBorderEscapeJumpBack:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))||velocity_y>0.0)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0)velocity_y=-20.0;
                }
                if(sequence_index==1&&velocity_y<4.0)select_sequence(2);
                advance_frame_and_dispatch();
                if(ENTRY(1)) {
                    velocity_x=-10.0;
                    velocity_y=15.0;
                    acceleration_y=0.7f;
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
                return;
            }
            case FighterGroundBorderEscapeForward:
            {
                resolve_stage_surface_landing_transition();
                carry_dash_momentum=1;
                advance_frame_and_dispatch();
                if(sequence_index==1) {
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(facing));
                    }
                    ++work_short_0;
                    if((input_horizontal*facing<=0&&work_short_0>13)||work_short_0>45) {
                        set_action(FighterGroundDashForwardBrake);
                        return;
                    }
                }
                if((sequence_index==0&&frame_index==3&&frame_timer==0)) {
                    velocity_x=7.5;
                    emit_effect(CommonEffectDashRing,80*facing+position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    emit_effect(CommonEffectDashBurst,position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                return;
            }
            case FighterGroundBorderEscapeBack:
            {
                if(!sequence_index||sequence_index==3)resolve_stage_surface_landing_transition();
                if(sequence_index==3) {
                    velocity_x+=2.0;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=0.0;
                if(!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
                    velocity_x+=10.0;
                    if(velocity_x>-10.0)velocity_x=-10.0;
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                    }
                }
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        velocity_y=0.0;
                        acceleration_y=0.0;
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(3);
                        return;
                    }
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStand);
                    velocity_x=0.0;
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))velocity_x=-50.0;
                if(ENTRY(1)) {
                    velocity_y=4.0;
                    acceleration_y=0.6f;
                    velocity_x=-30.0;
                    emit_effect(CommonEffectDashRing, position_x, position_y + 80.0,
                                static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1);
                    emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0,
                                static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                return;
            }
            case FighterAirBorderEscapeBack:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    set_action(FighterLand);
                    return;
                }
                if(sequence_index<3&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                }
                if(advance_frame_and_dispatch())set_action(FighterFall);
                if(!sequence_time) {
                    if(ENTRY(1)) {
                        velocity_x=-11.0;
                        velocity_y=5.0;
                        acceleration_y=0.6f;
                        emit_effect(CommonEffectDashRing, position_x, position_y + 120.0,
                                    static_cast<unsigned char>(-static_cast<unsigned char>(facing)),
                                    1);
                        emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0,
                                    static_cast<unsigned char>(-static_cast<unsigned char>(facing)),
                                    1);
                        dispatch_indexed_event_member(SystemSoundDash);
                    }
                    if(ENTRY(2))face_opponent_and_flip_horizontal_velocity();
                }
                return;
            }
            case FighterAirBorderEscapeForward:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    set_action(FighterLand);
                    return;
                }
                if((sequence_index==1||sequence_index==2)&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(facing));
                }
                if(advance_frame_and_dispatch())set_action(FighterFall);
                if((sequence_index==0&&frame_timer==0&&frame_index==2)) {
                    work_short_0=0;
                    velocity_x=11.0;
                    velocity_y=5.0;
                    acceleration_y=0.6f;
                    emit_effect(CommonEffectDashRing,80*facing+position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    emit_effect(CommonEffectDashBurst,position_x,position_y+110.0,static_cast<unsigned char>(facing),1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                if(ENTRY(2))face_opponent_and_flip_horizontal_velocity();
                return;
            }
            case FighterAttackA:
            {
                resolve_stage_surface_landing_transition();
                if(try_directional_high_jump(0))return;
                if(static_cast<unsigned char>(carry_dash_momentum)) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0) {
                        velocity_x=0.0;
                        carry_dash_momentum=0;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==3) {
                    dispatch_indexed_event_member(SystemSoundSwingLight);
                    carry_dash_momentum=0;
                }
                return;
            }
            case FighterAttack6A:
            {
                if(try_directional_high_jump(1))return;
                if(!sequence_index||sequence_index==2||sequence_index==4)resolve_stage_surface_landing_transition();
                if(sequence_index==1) {
                    velocity_y-=acceleration_y;
                    if(sequence_time>=25)resolve_stage_surface_landing_transition();
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    velocity_x-=0.75;
                    if(velocity_x<3.0)velocity_x=3.0;
                    if(sequence_time>=24) {
                        velocity_x=5.0;
                        velocity_y=-25.0;
                    }
                }
                if(sequence_index<2) {
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(2);
                        return;
                    }
                }
                else if(sequence_index==3&&static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(4);
                    dispatch_indexed_event_member(SystemSoundImpact);
                    publish_battle_layout_scalar(2.0f);
                    emit_effect(CommonEffectGroundBound,135*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                    return;
                }
                if(!input_a)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(sequence_time)return;
                if(!frame_timer&&!frame_index&&sequence_index==3)set_action(FighterStand);
                if(ENTRY(1)) {
                    velocity_x=15.0;
                    velocity_y=4.0;
                    acceleration_y=0.85f;
                }
                return;
            }
            case FighterAttack2A:
            {
                resolve_stage_surface_landing_transition();
                if(try_directional_high_jump(0))return;
                if(static_cast<signed char>(carry_dash_momentum)>0) {
                    velocity_x-=static_cast<double>(0.6f);
                    if(velocity_x<0.0) {
                        velocity_x=0.0;
                        carry_dash_momentum=0;
                    }
                }
                ADVANCE_TO(FighterCrouch);
                if(!frame_timer&&frame_index==4)dispatch_indexed_event_member(SystemSoundSwingMedium);
                return;
            }
            case FighterAttack3A:
            {
                if (sequence_index == 0 || (sequence_index == 2 && sequence_time >= 30) ||
                    sequence_index == 3 || sequence_index == 4 ||
                    (sequence_index == 6 && sequence_time >= 30) || sequence_index == 7)
                    resolve_stage_surface_landing_transition();
                if(sequence_index==1||sequence_index==2) {
                    velocity_y-=acceleration_y;
                    velocity_x-=0.5;
                    if(velocity_x<5.0)velocity_x=5.0;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(3);
                        return;
                    }
                }
                if(sequence_index==5||sequence_index==6) {
                    velocity_y-=acceleration_y;
                    velocity_x-=0.5;
                    if(velocity_x<7.0)velocity_x=7.0;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(7);
                        return;
                    }
                }
                if(!input_a)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    velocity_x=13.5;
                    velocity_y=12.5;
                    acceleration_y=1.0;
                }
                if(!sequence_time) {
                    if(ENTRY(4))set_action(FighterStand);
                    if(ENTRY(5)) {
                        velocity_x=15.5;
                        velocity_y=13.5;
                        acceleration_y=1.0;
                    }
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==4)&&work_flag_0) {
                    select_sequence(4);
                    emit_effect(CommonEffectShockwave,position_x-17*facing,position_y+72.0,static_cast<unsigned char>(facing),1);
                    return;
                }
                if(sequence_index==1&&!frame_timer) {
                    if(frame_index==1) {
                        float request[3]= {
                            0.0f,1.0f,1.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectMelee, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    if(!frame_timer) {
                        if(frame_index==2)dispatch_indexed_event_member(SystemSoundSwingHeavy);
                        if(!frame_timer&&frame_index==4)attack_state.collision_result=0;
                    }
                }
                if(sequence_index!=5)return;
                if(!frame_timer&&frame_index==1) {
                    float request[3]= {
                        0.0f,1.0f,1.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectMelee, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                if(frame_timer)return;
                if(frame_index==2)dispatch_indexed_event_member(SystemSoundSwingHeavy);
                if(!frame_timer&&frame_index==4)attack_state.collision_result=0;
                return;
            }
            case FighterDashAttackA:
            {
                resolve_stage_surface_landing_transition();
                if(try_directional_high_jump(1))return;
                if(frame_index>4) {
                    velocity_x-=1.0;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==3)dispatch_indexed_event_member(SystemSoundSwingMedium);
                return;
            }
            case FighterAirAttackA:
            {
                FALL_LAND();
                ADVANCE_TO(FighterFall);
                if(!frame_timer&&frame_index==5)dispatch_indexed_event_member(SystemSoundSwingMedium);
                return;
            }
            case FighterAirAttack6A:
            {
                if(!input_a)work_flag_0=0;
                FALL_LAND();
                ADVANCE_TO(FighterFall);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==2))dispatch_indexed_event_member(SystemSoundSwingHeavy);
                return;
            }
            case FighterAirAttack2A:
            {
                if(!input_a)work_flag_0=0;
                FALL_LAND();
                ADVANCE_TO(FighterFall);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==6) {
                    dispatch_indexed_event_member(SystemSoundSwingMedium);
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectMelee, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                if(!frame_timer&&frame_index==9)acceleration_y=0.6f;
                return;
            }
            case FighterAirAttack8A:
            {
                if(!input_a)work_flag_0=0;
                FALL_LAND();
                ADVANCE_TO(FighterFall);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==2) {
                    acceleration_y=0.8f;
                    velocity_y=12.0;
                }
                if(frame_timer)return;
                if(frame_index==4) {
                    float request[3]= {
                        0.0f,0.0f,1.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectMelee, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                if(!frame_timer&&frame_index==5)dispatch_indexed_event_member(SystemSoundSwingHeavy);
                return;
            }
            case FighterAirDiveAttack:
            {
                if(attack_state.collision_result&&++work_short_0>5) {
                    attack_state.collision_result=0;
                    work_short_0=0;
                }
                if(sequence_index==1) {
                    if(!sequence_time)velocity_x=15.0;
                    if(!(sequence_time%8))dispatch_indexed_event_member(SystemSoundSwingLight);
                    if(attack_state.collision_result&&++work_short_0>5) {
                        attack_state.collision_result=0;
                        work_short_0=0;
                    }
                    if(sequence_time>30) {
                        next_sequence_block();
                        velocity_y=6.0;
                        velocity_x*=0.5;
                    }
                }
                if(sequence_index==2) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        velocity_y=0.0;
                        position_y=stage_surface_height_at_x(this);
                        set_action(FighterFall);
                        return;
                    }
                }
                ADVANCE_TO(FighterFall);
                return;
            }
            case FighterAttackAA:
            {
                resolve_stage_surface_landing_transition();
                if(try_directional_high_jump(0))return;
                if(frame_index>1) {
                    velocity_x-=2.0;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==2) {
                    dispatch_indexed_event_member(SystemSoundSwingMedium);
                    carry_dash_momentum=0;
                }
                return;
            }
            case FighterAttackFarA:
            case FighterAttackAAA:
            {
                resolve_stage_surface_landing_transition();
                if(try_directional_high_jump(0))return;
                if(static_cast<unsigned char>(carry_dash_momentum)) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0) {
                        velocity_x=0.0;
                        carry_dash_momentum=0;
                    }
                }
                if(frame_index>=4) {
                    velocity_x-=1.5;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==3) {
                    velocity_x=20.0;
                    carry_dash_momentum=0;
                }
                if(!frame_timer&&frame_index==4) {
                    velocity_x=5.0;
                    dispatch_indexed_event_member(SystemSoundSwingMedium);
                }
                return;
            }
            case FighterAttackAAAA:
            {
                resolve_stage_surface_landing_transition();
                if(try_directional_high_jump(1))return;
                velocity_x-=0.5;
                if(velocity_x<0.0)velocity_x=0.0;
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==3) {
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    carry_dash_momentum=0;
                }
                return;
            }
            case FighterShotB:
            {
                resolve_stage_surface_landing_transition();
                if(!input_b)work_flag_0=0;
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            attack_state.collision_result=th105::CollisionHitConfirm;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2-4.0+work_short_2*2+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,40.0,125.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(!(work_short_1%3)&&work_short_2<7) {
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2-4.0+work_short_2*2+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,40.0,125.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,position_x-40*facing,position_y+136.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==6) {
                        AIM_KNIVES();
                    }
                }
                if(FRAME(1,3)) {
                    AIM_KNIVES();
                }
                return;
            }
            case FighterShot6B:
            {
                resolve_stage_surface_landing_transition();
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==5&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==7) {
                        dispatch_character_wave_handle(0);
                        consume_spirit(200,60);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        charge_card_gauge(50);
                        for(int i=0,y=0;y<100;++i,y+=20) {
                            float request[3];
                            request[0]=2.0-i;
                            request[1]=25.0f;
                            request[2]=4.0f;
                            spawn_owned_object_via_manager(
                                SakuyaObjectShot6B, 77 * facing + position_x, position_y + 40.0 + y,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                    }
                }
                if(FRAME(1,7)) {
                    dispatch_character_wave_handle(0);
                    consume_spirit(200,60);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    charge_card_gauge(50);
                    for(int i=0,y=0;y<105;++i,y+=15) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=25.0f;
                        request[2]=4.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectShot6B, 77 * facing + position_x, position_y + 25.0 + y,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                }
                return;
            }
            case FighterShot2B:
            {
                resolve_stage_surface_landing_transition();
                if(!input_b)work_flag_0=0;
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            attack_state.collision_result=th105::CollisionHitConfirm;
                            for(int i=-50;i<-35;i+=5) {
                                float request[3];
                                request[0]=i-work_short_2*6;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,70.0,75.0,50.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(!(work_short_1%3)&&work_short_2<5) {
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2-4.0+work_short_2*2+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,40.0,125.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(FighterCrouch);
                if(ENTRY(1)) {
                    set_action(FighterCrouch);
                    return;
                }
                if(FRAME(0,5)) {
                    work_short_0=1;
                    consume_spirit(200,45);
                }
                return;
            }
            case FighterAirShotB:
            {
                if(sequence_index==2)resolve_stage_surface_landing_transition();
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<2) {
                    select_sequence(2);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            attack_state.collision_result=th105::CollisionHitConfirm;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,80.0,100.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(sequence_index==1&&!(work_short_1%3)&&work_short_2<7) {
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,80.0,100.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(ENTRY(2)) {
                    set_action(FighterFall);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,30*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==5) {
                        velocity_x=-6.0;
                        velocity_y=9.0;
                        acceleration_y=0.7f;
                        AIM_KNIVES();
                    }
                }
                if(FRAME(1,2)) {
                    velocity_x=-6.0;
                    velocity_y=9.0;
                    acceleration_y=0.7f;
                    AIM_KNIVES_TAIL();
                }
                return;
            }
            case FighterAirShot6B:
            {
                if(sequence_index==2)resolve_stage_surface_landing_transition();
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<2) {
                    select_sequence(2);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            attack_state.collision_result=th105::CollisionHitConfirm;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,80.0,100.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(!(work_short_1%3)&&work_short_2<5) {
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,80.0,100.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(ENTRY(2)) {
                    set_action(FighterFall);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,30*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==5) {
                        velocity_x=-6.0;
                        velocity_y=9.0;
                        acceleration_y=0.7f;
                        AIM_KNIVES();
                    }
                }
                if(FRAME(1,2)) {
                    velocity_x=-6.0;
                    velocity_y=9.0;
                    acceleration_y=0.7f;
                    AIM_KNIVES_TAIL();
                }
                return;
            }
            case FighterAirShot2B:
            {
                if(sequence_index==2)resolve_stage_surface_landing_transition();
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<2) {
                    select_sequence(2);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(work_short_0==1) {
                    if(!sequence_index) {
                        if(!(work_short_1%3)&&work_short_2<5) {
                            attack_state.collision_result=th105::CollisionHitConfirm;
                            for(int i=0;i<15;i+=5) {
                                float request[3];
                                request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                                request[1]=5.0f;
                                request[2]=0.0f;
                                KNIFE(request,80.0,100.0,0.0);
                            }
                            charge_card_gauge(10);
                            dispatch_character_wave_handle(0);
                            ++work_short_2;
                        }
                    }
                    else if(sequence_index==1&&!(work_short_1%3)&&work_short_2<7) {
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        for(int i=0;i<15;i+=5) {
                            float request[3];
                            request[0]=work_float_2+4.0-static_cast<float>(work_short_2*2)+i-5.0;
                            request[1]=5.0f;
                            request[2]=0.0f;
                            KNIFE(request,80.0,100.0,0.0);
                        }
                        charge_card_gauge(10);
                        dispatch_character_wave_handle(0);
                        ++work_short_2;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(ENTRY(2)) {
                    set_action(FighterFall);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,30*facing+position_x,position_y+130.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==5) {
                        velocity_x=-6.0;
                        velocity_y=9.0;
                        acceleration_y=0.7f;
                        AIM_KNIVES_HIGH();
                    }
                }
                if(FRAME(1,2)) {
                    velocity_x=-4.0;
                    velocity_y=12.0;
                    acceleration_y=0.7f;
                    AIM_KNIVES_HIGH_TAIL();
                }
                return;
            }
            case FighterDashShotB:
            {
                resolve_stage_surface_landing_transition();
                if(frame_index>=4)velocity_x-=0.5;
                if(velocity_x<0.0)velocity_x=0.0;
                if(attack_state.collision_result)work_short_0=1;
                ADVANCE_TO(FighterStand);
                if(sequence_index||frame_timer)return;
                if(frame_index==2)dispatch_indexed_event_member(SystemSoundSwingHeavy);
                if(frame_timer)return;
                if(frame_index==4)attack_state.collision_result=0;
                if(frame_timer)return;
                if(frame_index==5)attack_state.collision_result=0;
                if(!frame_timer&&frame_index==6&&work_short_0==1)attack_state.collision_result=th105::CollisionHitConfirm;
                return;
            }
            case FighterAirShot4B:
            {
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    return;
                }
                ADVANCE_TO(FighterFall);
                return;
            }
            case FighterShotC:
            {
                resolve_stage_surface_landing_transition();
                if(!input_c)work_flag_0=0;
                if(!sequence_index&&work_short_0>0) {
                    if(work_short_0%2==1&&work_short_0<=13) {
                        work_float_0+=3.0;
                        dispatch_character_wave_handle(1);
                        float request[3];
                        request[0]=30.0-work_float_0;
                        request[1]=20.0f;
                        request[2]=0.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectShotCB,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 80.0 + 20.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-request[0]) * 80.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(FRAME(0,4)) {
                    work_short_0=1;
                    consume_spirit(200,60);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    charge_card_gauge(50);
                }
                if(FRAME(1,7)) {
                    dispatch_character_wave_handle(1);
                    consume_spirit(200,60);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=absolute_scalar_float(i-3.0);
                        request[1]=35.0-request[1];
                        request[2]=0.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectShotCA, 77 * facing + position_x, position_y + 25.0 + i * 15.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                }
                return;
            }
            case FighterShot6C:
            {
                resolve_stage_surface_landing_transition();
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==5&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==7) {
                        dispatch_character_wave_handle(2);
                        consume_spirit(200,60);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        charge_card_gauge(50);
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            float request[3];
                            request[0]=2.0-i;
                            request[1]=30.0-absolute_scalar_float(2.0-i)*2.0;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaObjectShotCA, 77 * facing + position_x, position_y + 40.0 + i * 20.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                    }
                }
                if(FRAME(1,7)) {
                    dispatch_character_wave_handle(2);
                    consume_spirit(200,60);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=absolute_scalar_float(i-3.0);
                        request[1]=35.0-request[1];
                        request[2]=0.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectShotCA, 77 * facing + position_x, position_y + 25.0 + i * 15.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                }
                return;
            }
            case FighterShot2C:
            {
                resolve_stage_surface_landing_transition();
                if(sequence_index<2&&!input_c)work_short_4=1;
                ADVANCE_TO(FighterCrouch);
                if(ENTRY(1))set_action(FighterCrouch);
                if(!FRAME(0,5))return;
                dispatch_character_wave_handle(2);
                attack_state.collision_result=th105::CollisionHitConfirm;
                consume_spirit(200,60);
                charge_card_gauge(50);
                for(float i=0.0f;i<5.0f;i+=1.0) {
                    float request[3];
                    request[0]=0.0f;
                    request[1]=absolute_scalar_float(2.0-i);
                    request[1]=40.0-request[1];
                    request[2]=0.0f;
                    spawn_owned_object_via_manager(SakuyaObjectShot2C, 100 * facing + position_x,
                                                   20.0 + position_y + i * 20.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                return;
            }
            case FighterAirShotC:
            {
                if(sequence_index==2)resolve_stage_surface_landing_transition();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<2) {
                    select_sequence(2);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(!input_c)work_flag_0=0;
                if(!sequence_index&&work_short_0>0) {
                    if(work_short_0%2==1&&work_short_0<=13) {
                        work_float_0+=3.0;
                        dispatch_character_wave_handle(1);
                        float request[3];
                        request[0]=work_float_0+5.0;
                        request[1]=20.0f;
                        request[2]=3.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectShotCB,
                            lookup_orientation_cosine_quantized_abs(-request[0]) * 80.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-request[0]) * 80.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(ENTRY(2)) {
                    set_action(FighterFall);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==5) {
                        work_short_0=1;
                        consume_spirit(200,60);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        charge_card_gauge(50);
                    }
                    if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                }
                if(sequence_index!=1||frame_timer)return;
                if(frame_index==2) {
                    work_short_0=1;
                    consume_spirit(200,60);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    charge_card_gauge(50);
                }
                if(!frame_timer&&frame_index==4)acceleration_y=0.5f;
                return;
            }
            case FighterAirShot6C:
            {
                if(sequence_index==2)resolve_stage_surface_landing_transition();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<2) {
                    select_sequence(2);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(ENTRY(2)) {
                    set_action(FighterFall);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer) {
                        if(frame_index==5) {
                            dispatch_character_wave_handle(2);
                            consume_spirit(200,60);
                            attack_state.collision_result=th105::CollisionHitConfirm;
                            charge_card_gauge(50);
                            for(float i=0.0f;i<5.0f;i+=1.0) {
                                float request[3];
                                request[0]=2.0-i;
                                request[1]=30.0-absolute_scalar_float(2.0-i)*2.0;
                                request[2]=0.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaObjectShotCA, 80 * facing + position_x, position_y + 60.0 + i * 20.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                        }
                        if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                    }
                }
                if(sequence_index!=1||frame_timer)return;
                if(frame_index==2) {
                    dispatch_character_wave_handle(2);
                    consume_spirit(200,60);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=3.0-i;
                        request[1]=absolute_scalar_float(i-3.0);
                        request[1]=35.0-request[1];
                        request[2]=0.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectShotCA, 80 * facing + position_x, position_y + 60.0 + i * 20.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                }
                if(!frame_timer&&frame_index==4)acceleration_y=0.5f;
                return;
            }
            case FighterAirShot2C:
            {
                if(sequence_index==2)resolve_stage_surface_landing_transition();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<2) {
                    select_sequence(2);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(ENTRY(2)) {
                    set_action(FighterFall);
                    return;
                }
                if(!sequence_index&&!frame_timer) {
                    if(frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,position_x-6*facing,position_y+203.0,static_cast<unsigned char>(facing),1);
                    }
                    if(!frame_timer&&frame_index==6) {
                        dispatch_character_wave_handle(2);
                        consume_spirit(200,60);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        charge_card_gauge(50);
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            float request[3];
                            request[0]=60.0-i*2.0;
                            request[1]=30.0-absolute_scalar_float(2.0-i)*2.0;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaObjectShotCA, (i * 20.0 + 10.0) * facing + position_x,
                                30.0 + position_y + i * 6.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        velocity_x=-5.0;
                        velocity_y=10.0;
                        acceleration_y=0.5f;
                    }
                }
                if(FRAME(1,2)) {
                    dispatch_character_wave_handle(2);
                    consume_spirit(200,60);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    charge_card_gauge(50);
                    for(float i=0.0f;i<7.0;i+=1.0) {
                        float request[3];
                        request[0]=60.0-i*2.0;
                        request[1]=30.0-absolute_scalar_float(2.0-i)*2.0;
                        request[2]=0.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectShotCA, (i * 20.0 + 10.0) * facing + position_x,
                            30.0 + position_y + i * 6.0, static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    velocity_x=-5.0;
                    velocity_y=10.0;
                    acceleration_y=0.5f;
                }
                return;
            }
            case FighterDashShotC:
            {
                resolve_stage_surface_landing_transition();
                if(frame_index<=4)velocity_x-=0.5;
                if(frame_index>=7)velocity_x-=0.75;
                if(velocity_x<0.0)velocity_x=0.0;
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==4) {
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    velocity_x=20.0;
                    carry_dash_momentum=0;
                }
                return;
            }
            case SakuyaSkillCloseUpMagic:
            {
                if(!sequence_index||sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    work_float_0-=1.5;
                    if(work_float_0<2.0)work_float_0=2.0;
                    set_velocity_polar(-50.0f,work_float_0);
                    if(sequence_index==2) {
                        if(attack_state.collision_result&&attack_state.remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            attack_state.collision_result=0;
                        }
                        if(sequence_time>=35)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(5);
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=150.0f;
                    request[2]=2.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[2]=3.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                emit_effect(CommonEffectSmokeA,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                consume_spirit(200,120);
                dispatch_character_wave_handle(10);
                charge_card_gauge(50);
                work_float_0=22.0;
                acceleration_y=0.6f;
                set_velocity_polar(-50.0f,work_float_0);
                return;
            }
            case SakuyaSkillCloseUpMagic + SkillStrong:
            {
                if(!sequence_index||sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    work_float_0-=1.5;
                    if(work_float_0<2.0)work_float_0=2.0;
                    set_velocity_polar(-50.0f,work_float_0);
                    if(sequence_index==2) {
                        if(attack_state.collision_result&&attack_state.remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            attack_state.collision_result=0;
                        }
                        if(sequence_time>=45)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(5);
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=200.0f;
                    request[2]=2.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[2]=3.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                emit_effect(CommonEffectSmokeA,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                consume_spirit(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(10);
                work_float_0=30.0;
                acceleration_y=0.6f;
                set_velocity_polar(-50.0f,work_float_0);
                return;
            }
            case SakuyaSkillCloseUpMagic + SkillAirborne:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    if(sequence_index==2) {
                        if(attack_state.collision_result&&attack_state.remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            attack_state.collision_result=0;
                        }
                        if(sequence_time>=35)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(5);
                        return;
                    }
                    if(sequence_index==4&&sequence_time>=20) {
                        set_action(FighterFall);
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=150.0f;
                    request[2]=2.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[2]=3.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()))
                    emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y,
                                static_cast<unsigned char>(facing), -1);
                consume_spirit(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(10);
                acceleration_y=0.6f;
                return;
            }
            case SakuyaSkillCloseUpMagic + SkillAirborneStrong:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=0;
                if(sequence_index==1||sequence_index==2) {
                    if(sequence_index==2) {
                        if(attack_state.collision_result&&attack_state.remaining_hits>0&&++work_short_0>=10) {
                            work_short_0=0;
                            attack_state.collision_result=0;
                        }
                        if(sequence_time>=35)next_sequence_block();
                    }
                }
                if(sequence_index==3||sequence_index==4) {
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        select_sequence(5);
                        return;
                    }
                    if(sequence_index==4&&sequence_time>=30) {
                        set_action(FighterFall);
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                for(float i=0.0f;i<6.0f;i+=1.0) {
                    float request[3];
                    request[0]=i*60.0;
                    request[1]=150.0f;
                    request[2]=2.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[2]=3.0f;
                    spawn_owned_object_via_manager(SakuyaObjectCloseUpMagic, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()))
                    emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y,
                                static_cast<unsigned char>(facing), -1);
                consume_spirit(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(10);
                acceleration_y=0.6f;
                return;
            }
            case SakuyaSkillPropellingSilver:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=4;
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                float request[3];
                for(float i=0.0f;i<3.0f;i+=1.0) {
                    request[0]=i*120.0;
                    request[1]=14.0f;
                    request[2]=0.0f;
                    spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                for(float i=0.0f;i<3.0f;i+=1.0) {
                    request[0]=i*120.0+60.0;
                    request[1]=14.0f;
                    request[2]=0.0f;
                    spawn_owned_object_via_manager(
                        SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                        static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1,
                        request, 3);
                }
                request[0]=RANDOM_FLOAT(360);
                request[1]=15.0f;
                request[2]=2.0f;
                spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=15.0f;
                request[2]=3.0f;
                spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=-15.0f;
                request[2]=4.0f;
                spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                emit_effect(CommonEffectSmokeA,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                consume_spirit(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(14);
                return;
            }
            case SakuyaSkillPropellingSilver + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=4;
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                float request[3];
                for(float i=0.0f;i<4.0f;i+=1.0) {
                    request[0]=i*90.0;
                    request[1]=15.0f;
                    request[2]=0.0f;
                    spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                for(float i=0.0f;i<4.0f;i+=1.0) {
                    request[0]=i*90.0+45.0;
                    request[1]=15.0f;
                    request[2]=0.0f;
                    spawn_owned_object_via_manager(
                        SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                        static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1,
                        request, 3);
                }
                request[0]=RANDOM_FLOAT(360);
                request[1]=15.0f;
                request[2]=2.0f;
                spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=15.0f;
                request[2]=3.0f;
                spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=-15.0f;
                request[2]=4.0f;
                spawn_owned_object_via_manager(SakuyaObjectPropellingSilver, position_x, position_y + 118.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                emit_effect(CommonEffectSmokeA,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                consume_spirit(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(14);
                return;
            }
            case SakuyaSkillBounceNoBounce:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=1;
                if(!input_b)work_flag_0=0;
                if(work_short_0==1) {
                    float limit;
                    if(skill_levels[1]==0)limit=3.0f;
                    if(skill_levels[1]>=1)limit=4.0f;
                    if(skill_levels[1]>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        request[1]=14.0-work_float_0;
                        request[2]=0.0f;
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            request[0]=i*5.0-5.0-70.0-work_float_0*3.0;
                            spawn_owned_object_via_manager(
                                SakuyaObjectBounceNoBounce,
                                (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 +
                                 15.0) * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-request[0]) * 70.0 +
                                    position_y + 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                if(work_short_0==2) {
                    float limit;
                    if(skill_levels[1]==0)limit=3.0f;
                    if(skill_levels[1]>=1)limit=4.0f;
                    if(skill_levels[1]>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            request[0]=-70.0-work_float_0*3.0-i*5.0;
                            request[1]=14.0-work_float_0;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaObjectBounceNoBounce,
                                (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 +
                                 15.0) * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-request[0]) * 70.0 +
                                    position_y + 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        work_short_0=1;
                        dispatch_character_wave_handle(11);
                        consume_spirit(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    work_short_0=2;
                    dispatch_character_wave_handle(11);
                    consume_spirit(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case SakuyaSkillBounceNoBounce + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=1;
                if(!input_c)work_flag_0=0;
                if(work_short_0==1) {
                    float limit;
                    if(skill_levels[1]==0)limit=3.0f;
                    if(skill_levels[1]>=1)limit=4.0f;
                    if(skill_levels[1]>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        request[1]=14.0-work_float_0;
                        request[2]=0.0f;
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            request[0]=i*5.0-5.0-135.0-work_float_0*3.0;
                            spawn_owned_object_via_manager(
                                SakuyaObjectBounceNoBounce,
                                (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 -
                                 20.0) * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-request[0]) * 70.0 +
                                    position_y + 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                if(work_short_0==2) {
                    float limit;
                    if(skill_levels[1]==0)limit=3.0f;
                    if(skill_levels[1]>=1)limit=4.0f;
                    if(skill_levels[1]>=4)limit=5.0f;
                    if(!(work_short_1%2)&&(work_float_0<limit)) {
                        float request[3];
                        request[1]=14.0-work_float_0;
                        request[2]=0.0f;
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            request[0]=i*5.0-5.0-135.0-work_float_0*3.0;
                            spawn_owned_object_via_manager(
                                SakuyaObjectBounceNoBounce,
                                (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 -
                                 20.0) * facing +
                                    position_x,
                                lookup_orientation_sine_quantized_abs(-request[0]) * 70.0 +
                                    position_y + 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        work_float_0+=1.0;
                    }
                    ++work_short_1;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        work_short_0=1;
                        dispatch_character_wave_handle(11);
                        consume_spirit(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    work_short_0=2;
                    dispatch_character_wave_handle(11);
                    consume_spirit(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case SakuyaSkillSquareRicochet:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=5;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        float request[4]= {
                            -45.0f,15.0f,0.0f,0.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectSquareRicochet,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 - 20.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(45.0f) * 70.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 4);
                        dispatch_character_wave_handle(11);
                        consume_spirit(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    float request[4]= {
                        -45.0f,15.0f,0.0f,1.0f
                    };
                    spawn_owned_object_via_manager(
                        SakuyaObjectSquareRicochet,
                        (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 - 20.0) *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(45.0f) * 70.0 + position_y + 100.0,
                        static_cast<unsigned char>(facing), 1,
                        request, 4);
                    dispatch_character_wave_handle(11);
                    consume_spirit(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case SakuyaSkillSquareRicochet + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=5;
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==4&&work_flag_0) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave,15*facing+position_x,position_y+90.0,static_cast<unsigned char>(facing),1);
                        return;
                    }
                    if(!frame_timer&&frame_index==5) {
                        float request[4]= {
                            -135.0f,15.0f,0.0f,0.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectSquareRicochet,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 + 15.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(135.0f) * 70.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 4);
                        dispatch_character_wave_handle(11);
                        consume_spirit(200,120);
                        charge_card_gauge(50);
                    }
                }
                if(FRAME(1,2)) {
                    float request[4]= {
                        -135.0f,15.0f,0.0f,1.0f
                    };
                    spawn_owned_object_via_manager(
                        SakuyaObjectSquareRicochet,
                        (lookup_orientation_cosine_quantized_abs(-request[0]) * 70.0 + 15.0) *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(135.0f) * 70.0 + position_y + 100.0,
                        static_cast<unsigned char>(facing), 1,
                        request, 4);
                    dispatch_character_wave_handle(11);
                    consume_spirit(200,120);
                    charge_card_gauge(50);
                }
                return;
            }
            case SakuyaSkillMagicStarSword:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=2;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(FRAME(0,7)) {
                    charge_card_gauge(50);
                    consume_spirit(200,120);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_levels[2]>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=2.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-2.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=5.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-5.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=5.5f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-5.5f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=4.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-4.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-2.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(2.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-5.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(5.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-5.5f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(5.5f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-4.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(4.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(sequence_index==1&&!frame_index&&!work_flag_0) {
                    select_sequence(0);
                    frame_index=7;
                }
                return;
            }
            case SakuyaSkillMagicStarSword + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=2;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(FRAME(0,7)) {
                    charge_card_gauge(50);
                    consume_spirit(200,120);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_levels[2]>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=3.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-3.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=8.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-8.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=10.0f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-10.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=11.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-11.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-3.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(3.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-8.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(8.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-10.0f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(10.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-11.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(11.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(sequence_index==1&&!frame_index&&!work_flag_0) {
                    select_sequence(0);
                    frame_index=7;
                }
                return;
            }
            case SakuyaSkillMagicStarSword + SkillAirborne:
            {
                if(sequence_index==1)resolve_stage_surface_landing_transition();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<1) {
                    select_sequence(1);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==5) {
                    charge_card_gauge(50);
                    consume_spirit(200,120);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_levels[2]>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=2.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-2.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=5.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-5.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=5.5f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-5.5f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=4.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-4.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-2.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(2.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-5.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(5.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-5.5f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(5.5f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-4.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(4.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                return;
            }
            case SakuyaSkillMagicStarSword + SkillAirborneStrong:
            {
                if(sequence_index==1)resolve_stage_surface_landing_transition();
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<1) {
                    select_sequence(1);
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(!input_c)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index||frame_timer)return;
                if(frame_index==5) {
                    charge_card_gauge(50);
                    consume_spirit(200,120);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    float request[3];
                    request[2]=0.0f;
                    if(skill_levels[2]>=4)work_float_0=1.15f;
                    else work_float_0=1.0f;
                    {
                        request[0]=3.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-3.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=8.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-8.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=10.0f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-10.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=11.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(-11.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-3.0f;
                        request[1]=work_float_0*30.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(3.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-8.0f;
                        request[1]=work_float_0*27.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(8.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-10.0f;
                        request[1]=work_float_0*24.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(10.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    {
                        request[0]=-11.0f;
                        request[1]=work_float_0*21.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectMagicStarSword,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(11.0f) * 200.0 + position_y +
                                100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    dispatch_character_wave_handle(12);
                }
                if(!frame_timer&&frame_index==7)acceleration_y=0.5f;
                return;
            }
            case SakuyaSkillRikenNoKen:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=6;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                charge_card_gauge(50);
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_levels[6]) {
                    case 1:
                    {
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0 + 45.0) * 150.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 60.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<2.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0 + 22.5) * 150.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 40.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 30.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                (i * 40.0 + position_y) - 20.0, static_cast<unsigned char>(facing),
                                1, request, 3);
                        }
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case SakuyaSkillRikenNoKen + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=6;
                if(!input_b)work_flag_0=0;
                ADVANCE_TO(FighterStand);
                if(!ENTRY(1))return;
                charge_card_gauge(50);
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_levels[6]) {
                    case 1:
                    {
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0 + 22.5) * 150.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 40.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<3.0;i+=1.0) {
                            request[0]=30.0-i*30.0;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(30.0 + 60.0 * i) * 120.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 60.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y + 20.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 60.0) * 120.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y + 40.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 36.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0) * 120.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y + 20.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[0]=90.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(30.0 * i) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                (i * 40.0 + position_y) - 20.0, static_cast<unsigned char>(facing),
                                1, request, 3);
                        }
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 36.0) * 120.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case SakuyaSkillRikenNoKen + SkillAirborne:
            {
                if(sequence_index==4)resolve_stage_surface_landing_transition();
                attack_state.skill_index=6;
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<4) {
                    air_action_count=0;
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    select_sequence(4);
                    return;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(4)) {
                    set_action(FighterFall);
                    return;
                }
                if(!ENTRY(1))return;
                velocity_x=-10.0;
                velocity_y=5.0;
                acceleration_y=0.5f;
                charge_card_gauge(50);
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_levels[6]) {
                    case 1:
                    {
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0 + 45.0) * 150.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 60.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<2.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0 + 22.5) * 150.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 40.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<3.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 30.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                (i * 40.0 + position_y) - 20.0, static_cast<unsigned char>(facing),
                                1, request, 3);
                        }
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen, (RANDOM_FLOAT(100) + 50.0 + 0.0) * facing + position_x,
                                RANDOM_FLOAT(250) + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case SakuyaSkillRikenNoKen + SkillAirborneStrong:
            {
                if(sequence_index==4)resolve_stage_surface_landing_transition();
                attack_state.skill_index=6;
                if(!input_b)work_flag_0=0;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<4) {
                    air_action_count=0;
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    select_sequence(4);
                    return;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(4)) {
                    set_action(FighterFall);
                    return;
                }
                if(!ENTRY(1))return;
                velocity_x=-10.0;
                velocity_y=5.0;
                acceleration_y=0.5f;
                charge_card_gauge(50);
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                float request[3]= {
                    0.0f,15.0f,0.0f
                };
                switch(skill_levels[6]) {
                    case 1:
                    {
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0 + 22.5) * 150.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 40.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<3.0;i+=1.0) {
                            request[0]=30.0-i*30.0;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(30.0 + 60.0 * i) * 120.0 -
                                 50.0) * facing +
                                    position_x,
                                i * 40.0 + position_y + 60.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 2:
                    {
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y + 20.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<4.0;i+=1.0) {
                            request[0]=45.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 60.0) * 120.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y + 40.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 3:
                    {
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 36.0) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[0]=60.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 45.0) * 120.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y + 20.0, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case 4:
                    {
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[0]=90.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(30.0 * i) * 150.0 - 50.0) *
                                        facing +
                                    position_x,
                                (i * 40.0 + position_y) - 20.0, static_cast<unsigned char>(facing),
                                1, request, 3);
                        }
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[0]=75.0-30.0*i;
                            spawn_owned_object_via_manager(
                                SakuyaObjectRikenNoKen,
                                (lookup_orientation_sine_quantized_abs(i * 36.0) * 120.0 - 50.0) *
                                        facing +
                                    position_x,
                                i * 40.0 + position_y, static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(15);
                return;
            }
            case SakuyaSkillVanishingEverything:
            {
                if(!sequence_index||sequence_index==4)resolve_stage_surface_landing_transition();
                attack_state.skill_index=3;
                if(ENTRY(2)) {
                    velocity_x=0.0;
                    velocity_y=0.0;
                }
                if(sequence_index==1&&sequence_time>=10) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    next_sequence_block();
                    velocity_x=750.0;
                    velocity_y=30.0;
                    if(skill_levels[3]>=4)velocity_y=15.0;
                    acceleration_y=0.25f;
                    dispatch_character_wave_handle(13);
                    return;
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        next_sequence_block();
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(!sequence_time) {
                    if(ENTRY(3)) {
                        float request[3]= {
                            0.0f,0.0f,8.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y + 100.0, static_cast<unsigned char>(facing),
                            1, request, 3);
                        request[0]=10.0f;
                        request[2]=9.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            request, 3);
                        request[0]=-10.0f;
                        request[2]=10.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    if(ENTRY(1)) {
                        charge_card_gauge(50);
                        consume_spirit(200,120);
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            float request[3]= {
                                0.0f,0.0f,i
                            };
                            spawn_owned_object_via_manager(
                                SakuyaObjectVanishingEverythingB, position_x - 8 * facing, position_y + 115.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                    }
                }
                if(sequence_index>=3&&skill_levels[3]>=4)melee_invulnerable_time=2;
                return;
            }
            case SakuyaSkillVanishingEverything + SkillStrong:
            {
                if(!sequence_index||sequence_index==4)resolve_stage_surface_landing_transition();
                attack_state.skill_index=3;
                if(ENTRY(2)) {
                    velocity_x=0.0;
                    velocity_y=0.0;
                }
                if(sequence_index==1&&sequence_time>=10) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    next_sequence_block();
                    velocity_x=-750.0;
                    velocity_y=30.0;
                    if(skill_levels[3]>=4)velocity_y=15.0;
                    acceleration_y=0.25f;
                    dispatch_character_wave_handle(13);
                    return;
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        next_sequence_block();
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(!sequence_time) {
                    if(ENTRY(3)) {
                        float request[3]= {
                            0.0f,0.0f,8.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y + 100.0, static_cast<unsigned char>(facing),
                            1, request, 3);
                        request[0]=10.0f;
                        request[2]=9.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            request, 3);
                        request[0]=-10.0f;
                        request[2]=10.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    if(ENTRY(1)) {
                        charge_card_gauge(50);
                        consume_spirit(200,120);
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            float request[3]= {
                                0.0f,0.0f,i
                            };
                            spawn_owned_object_via_manager(
                                SakuyaObjectVanishingEverythingB, position_x - 8 * facing, position_y + 115.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                    }
                }
                if(sequence_index>=3&&skill_levels[3]>=4)melee_invulnerable_time=2;
                return;
            }
            case SakuyaSkillVanishingEverything + SkillAirborne:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=3;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<5) {
                    select_sequence(5);
                    acceleration_y=0.0;
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(sequence_index<2&&!input_c)work_flag_0=0;
                if(work_short_0>0&&(sequence_index==2||sequence_index==3)) {
                    if(work_short_0%4==1) {
                        charge_card_gauge(10);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        {
                            float dx=(attack_state.opponent->position_x-position_x)*facing;
                            work_short_2 = -static_cast<short>(static_cast<int>(
                                atan2_degrees(attack_state.opponent->position_y - position_y, dx)));
                            if(work_short_2<-10)work_short_2=-10;
                            if(work_short_2>10)work_short_2=10;
                        }
                        dispatch_character_wave_handle(9);
                        if(work_short_4==1) {
                            float request[3];
                            double angle=work_short_2+30.0;
                            request[0]=angle-static_cast<float>(mt19937_next_u32()%60u);
                            request[1]=15.0f;
                            request[2]=RANDOM_FLOAT(4);
                            spawn_owned_object_via_manager(
                                SakuyaObjectVanishingEverythingA, 44 * facing + position_x, position_y + 85.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        else {
                            float request[3];
                            double angle=work_short_2+30.0;
                            request[0]=angle-static_cast<float>(mt19937_next_u32()%60u);
                            request[1]=15.0f;
                            request[2]=RANDOM_FLOAT(4);
                            spawn_owned_object_via_manager(
                                SakuyaObjectVanishingEverythingA, 44 * facing + position_x, position_y + 85.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(5)) {
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1&&sequence_time>4&&(!work_flag_0||sequence_time>25))next_sequence_block();
                if(ENTRY(1)) {
                    if (work_flag_0 == 1)
                        emit_effect(CommonEffectShockwave, position_x - 23 * facing,
                                    position_y + 107.0, static_cast<unsigned char>(facing), 1);
                    float request[3]= {
                        0.0f,0.0f,4.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingA, position_x - 23 * facing,
                                                   position_y + 107.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                if((sequence_index==2&&frame_index==2&&frame_timer==0)) {
                    work_short_0=1;
                    consume_spirit(200,120);
                }
                if(sequence_index==3&&((sequence_time>10&&!work_flag_0)||sequence_time>25))next_sequence_block();
                if(FRAME(4,5))acceleration_y=0.6f;
                return;
            }
            case SakuyaSkillPerfectMaid:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=7;
                if(!sequence_index&&attack_state.collision_result==th105::CollisionReversalContact) {
                    float request[3]= {
                        0.0f,20.0f,2.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectPerfectMaidA,position_x,position_y+200.0,1,1,request,3);
                    pending_time_stop=60;
                    next_sequence_block();
                    dispatch_character_wave_handle(16);
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(ENTRY(2)) {
                    float request[3];
                    request[1]=20.0f;
                    request[2]=0.0f;
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+176.0;
                        float angle=-i*18.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectPerfectMaidA,
                            lookup_orientation_cosine_quantized_abs(angle) * 300.0 * facing +
                                attack_state.opponent->position_x,
                            lookup_orientation_sine_quantized_abs(angle) * 300.0 +
                                attack_state.opponent->position_y + 100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+184.0;
                        float angle=-i*18.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectPerfectMaidA,
                            lookup_orientation_cosine_quantized_abs(angle) * 400.0 * facing +
                                attack_state.opponent->position_x,
                            lookup_orientation_sine_quantized_abs(angle) * 400.0 +
                                attack_state.opponent->position_y + 100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    dispatch_character_wave_handle(2);
                    position_x=150*facing+attack_state.opponent->position_x;
                    position_y=stage_surface_height_at_x(this);
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    charge_card_gauge(50);
                    consume_spirit(200,120);
                }
                return;
            }
            case SakuyaSkillPerfectMaid + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=7;
                if(!sequence_index&&attack_state.collision_result==th105::CollisionReversalContact) {
                    float request[3]= {
                        0.0f,20.0f,2.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectPerfectMaidA,position_x,position_y+200.0,1,1,request,3);
                    pending_time_stop=60;
                    next_sequence_block();
                    dispatch_character_wave_handle(16);
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    set_action(FighterStand);
                    return;
                }
                if(ENTRY(2)) {
                    float request[3];
                    request[1]=20.0f;
                    request[2]=0.0f;
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+176.0;
                        float angle=-i*18.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectPerfectMaidA,
                            lookup_orientation_cosine_quantized_abs(angle) * 300.0 * facing +
                                attack_state.opponent->position_x,
                            lookup_orientation_sine_quantized_abs(angle) * 300.0 +
                                attack_state.opponent->position_y + 100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    for(float i=0.0f;i<20.0f;i+=1.0) {
                        request[0]=i*18.0+184.0;
                        float angle=-i*18.0;
                        spawn_owned_object_via_manager(
                            SakuyaObjectPerfectMaidA,
                            lookup_orientation_cosine_quantized_abs(angle) * 400.0 * facing +
                                attack_state.opponent->position_x,
                            lookup_orientation_sine_quantized_abs(angle) * 400.0 +
                                attack_state.opponent->position_y + 100.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    dispatch_character_wave_handle(2);
                    position_x=150*facing+attack_state.opponent->position_x;
                    position_y=stage_surface_height_at_x(this);
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    charge_card_gauge(50);
                    consume_spirit(200,120);
                }
                return;
            }
            case SakuyaSkillPerfectMaid + SkillAirborne:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=7;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())&&sequence_index<5) {
                    select_sequence(5);
                    acceleration_y=0.0;
                    air_action_count=0;
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(sequence_index<2&&!input_c)work_flag_0=0;
                if((sequence_index==2&&frame_index==2&&frame_timer==0)) {
                    {
                        float dx=(attack_state.opponent->position_x-position_x)*facing;
                        work_short_2=-static_cast<short>(static_cast<int>(atan2_degrees(attack_state.opponent->position_y-position_y,dx)));
                        if(work_short_2<-10)work_short_2=-10;
                        if(work_short_2>10)work_short_2=10;
                    }
                    dispatch_character_wave_handle(29);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    consume_spirit(200,60);
                    charge_card_gauge(50);
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    if (work_short_4 == 1)
                        spawn_owned_object_via_manager(
                            SakuyaObjectPerfectMaidB, 48 * facing + position_x, position_y + 104.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    else
                        spawn_owned_object_via_manager(
                            SakuyaObjectPerfectMaidB, 48 * facing + position_x, position_y + 104.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1)) {
                    float request[3]= {
                        0.0f,0.0f,4.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectPerfectMaidB, position_x - 48 * facing,
                                                   position_y + 104.0,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                }
                if(ENTRY(5)) {
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1&&sequence_time>10&&(!work_flag_0||sequence_time>25))next_sequence_block();
                if(sequence_index==3&&sequence_time>40)next_sequence_block();
                if((sequence_index==4&&frame_timer==0&&frame_index==5))acceleration_y=0.6f;
                return;
            }
            case FighterSkillActionLast:
            {
                if(work_short_0>0&&frame_index<7&&work_short_0<12) {
                    work_short_2=static_cast<short>(mt19937_next_u32()%35u);
                    float request[3];
                    request[0]=-20-work_short_2;
                    request[1]=static_cast<short>(mt19937_next_u32()%5u+10);
                    request[2]=0.0f;
                    spawn_owned_object_via_manager(
                        SakuyaObjectUnlistedSkill, (work_short_0 + 1) * facing * 20 + position_x, position_y,
                        static_cast<unsigned char>(facing), 1,
                        request, 3);
                    request[0]=static_cast<float>(mt19937_next_u32()%360u);
                    request[1]=0.0f;
                    request[2]=1.0f;
                    spawn_owned_object_via_manager(
                        SakuyaObjectShotCA, (work_short_0 + 1) * facing * 20 + position_x, position_y,
                        static_cast<unsigned char>(facing), 1,
                        request, 3);
                    if(work_short_0==1) {
                        dispatch_character_wave_handle(0);
                        consume_spirit(200,120);
                    }
                    ++work_short_0;
                }
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==5)work_short_0=1;
                return;
            }
            case SakuyaSpellKillingDoll:
            {
                resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1) {
                    if(sequence_time>35) {
                        next_sequence_block();
                        return;
                    }
                    if(!(sequence_time%2)&&sequence_time<=30) {
                        float request[4];
                        request[0]=sequence_time*12+90.0;
                        request[1]=15.0f;
                        request[2]=0.0f;
                        request[3]=90.0f;
                        {
                            spawn_owned_object_via_manager(
                                SakuyaObjectKillingDoll,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 4);
                        }
                        request[0]=sequence_time*12+270.0;
                        {
                            spawn_owned_object_via_manager(
                                SakuyaObjectKillingDoll,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 4);
                        }
                    }
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1))dispatch_character_wave_handle(50);
                if(FRAME(0,3)) {
                    SPELL_FLASH(position_x-23*facing,position_y+158.0,2);
                }
                return;
            }
            case SakuyaSpellPrivateSquare:
            {
                resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==4&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(FighterStand);
                if(ENTRY(2)) {
                    SPELL_FLASH(26*facing+position_x,position_y+88.0,3);
                }
                if(ENTRY(4)) {
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    spawn_owned_object_via_manager(ALTERNATING_STOP_SCREEN_EFFECT, 640.0f, 480.0f,
                                                   1, -2,
                                                   request, 3);
                    dispatch_character_wave_handle(52);
                    alternating_time_stop_ticks = 300;
                }
                return;
            }
            case SakuyaSpellInscribeRedSoul:
            {
                if(!sequence_index||sequence_index==4)resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1) {
                    if(!(sequence_time%4)) {
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectInscribeRedSoul, 60 * facing + position_x, position_y + 130.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                        request[2]=1.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectInscribeRedSoul, 60 * facing + position_x, position_y + 130.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                        dispatch_character_wave_handle(54);
                    }
                    if(sequence_time>90) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2||sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(4);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    SPELL_FLASH(30*facing+position_x,position_y+85.0,3);
                }
                if(ENTRY(1)) {
                    velocity_x=0.5f;
                    velocity_y=1.0f;
                    acceleration_y=0.5f;
                }
                return;
            }
            case SakuyaSpellNightMistMurderer:
            {
                resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1&&sequence_time>60) {
                    next_sequence_block();
                    return;
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(1))dispatch_character_wave_handle(51);
                if((sequence_index==0&&frame_timer==0&&frame_index==3)) {
                    SPELL_FLASH(position_x-23*facing,position_y+158.0,4);
                }
                if(!ENTRY(1))return;
                float request[4];
                request[1]=15.0f;
                request[2]=0.0f;
                for(float i=0.0f;i<12.0f;i+=1.0) {
                    float angle=30.0*i;
                    request[0]=angle+15.0;
                    request[3]=i*4.0+60.0;
                    spawn_owned_object_via_manager(
                        SakuyaObjectNightMistMurderer,
                        lookup_orientation_cosine_quantized_abs(-request[0]) * 20.0 * facing +
                            position_x,
                        position_y + 150.0 +
                            lookup_orientation_sine_quantized_abs(-request[0]) * 20.0,
                        static_cast<unsigned char>(facing), 1,
                        request, 4);
                }
                return;
            }
            case SakuyaSpellSakuyasWorld:
            {
                resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1&&sequence_time>=60) {
                    next_sequence_block();
                    SPELL_FLASH(26*facing+position_x,position_y+88.0,5);
                }
                if(sequence_index==4&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(FighterStand);
                if(ENTRY(4)) {
                    float request[3]= {
                        0.0f,0.0f,0.0f
                    };
                    spawn_owned_object_via_manager(CONTINUOUS_STOP_SCREEN_EFFECT, 640.0f, 480.0f, 1,
                                                   -2, request,
                                                   3);
                    dispatch_character_wave_handle(53);
                    pending_time_stop=40;
                    continuous_time_stop_ticks = 300;
                }
                return;
            }
            case SakuyaSpellSoulSculpture:
            {
                if(!sequence_index||sequence_index==4)resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1) {
                    if(!(sequence_time%4)) {
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectSoulSculpture, 60 * facing + position_x, position_y + 130.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                        request[2]=1.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectSoulSculpture, position_x - 640 * facing, position_y + 300.0 - RANDOM_FLOAT(400),
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                        request[2]=2.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectSoulSculpture, 60 * facing + position_x, position_y + 130.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                        dispatch_character_wave_handle(54);
                    }
                    if(sequence_time>90) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2||sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(4);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    SPELL_FLASH(30*facing+position_x,position_y+85.0,3);
                }
                if(ENTRY(1)) {
                    velocity_x=0.5f;
                    velocity_y=0.9f;
                    acceleration_y=0.5f;
                }
                return;
            }
            case SakuyaSpellSilverBound:
            {
                resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1&&sequence_time>36) {
                    next_sequence_block();
                    return;
                }
                ADVANCE_TO(FighterStand);
                if(sequence_index||frame_timer)return;
                if(frame_index==3) {
                    SPELL_FLASH(position_x-23*facing,position_y+158.0,2);
                }
                if(frame_timer||frame_index!=8)return;
                dispatch_character_wave_handle(15);
                for(float i=0.0f;i<30.0;i+=1.0) {
                    float request[4];
                    request[0]=i*12.0;
                    request[1]=6.0f;
                    request[2]=0.0f;
                    spawn_owned_object_via_manager(
                        SakuyaObjectSilverBound,
                        lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 * facing +
                            position_x,
                        position_y + 150.0 +
                            lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                        static_cast<unsigned char>(facing), 1,
                        request, 3);
                }
                return;
            }
            case SakuyaSpellEternalMeek:
            {
                if(!sequence_index||sequence_index==4)resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1) {
                    if(!(sequence_time%2)) {
                        float request[3];
                        request[0]=RANDOM_FLOAT(60);
                        request[0]-=30.0;
                        if(!(sequence_time%10)) {
                            request[1]=RANDOM_FLOAT(50)*static_cast<double>(0.1f)+15.0;
                            request[2]=1.0f;
                            dispatch_character_wave_handle(2);
                        }
                        else {
                            request[1]=RANDOM_FLOAT(50)*static_cast<double>(0.1f)+10.0;
                            request[2]=0.0f;
                        }
                        spawn_owned_object_via_manager(
                            SakuyaObjectEternalMeek,
                            (lookup_orientation_cosine_quantized_abs(-request[0]) * 200.0 - 100.0) *
                                    facing +
                                position_x,
                            position_y + 110.0 +
                                lookup_orientation_sine_quantized_abs(-request[0]) * 200.0,
                            static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    if(sequence_time>90) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2||sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(4);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if((sequence_index==0&&frame_timer==0&&frame_index==4)) {
                    SPELL_FLASH(30*facing+position_x,position_y+85.0,3);
                }
                if(ENTRY(1)) {
                    velocity_x=0.5f;
                    velocity_y=0.9f;
                    acceleration_y=0.5f;
                }
                return;
            }
            case SakuyaSpellLuminesRicochet:
            {
                resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                ADVANCE_TO(FighterStand);
                if(sequence_index||frame_timer)return;
                if(frame_index==3) {
                    SPELL_FLASH(position_x-35*facing,position_y+155.0,2);
                }
                if(frame_timer||frame_index!=6)return;
                float request[4];
                request[0]=2.0f;
                if(input_vertical)request[0]=88.0f;
                request[1]=100.0f;
                request[2]=0.0f;
                request[3]=14.0f;
                spawn_owned_object_via_manager(SakuyaObjectLuminesRicochet, 100 * facing + position_x, position_y + 110.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 4);
                dispatch_character_wave_handle(15);
                return;
            }
            case SakuyaSpellStopwatch:
            {
                resolve_stage_surface_landing_transition();
                publish_texture_state(5,2);
                if(sequence_index==1&&sequence_time>=40)next_sequence_block();
                if(sequence_index==4&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(FighterStand);
                if(sequence_time)return;
                if(!frame_timer&&!frame_index&&sequence_index==2) {
                    pending_time_stop=40;
                    dispatch_indexed_event_member(SystemSoundSpellDeclare);
                    emit_effect(CommonEffectSpellCall,26*facing+position_x,position_y+88.0,static_cast<unsigned char>(facing),1);
                    dispatch_indexed_sequence_window(0,4,60);
                    continuous_time_stop_ticks = 0;
                    alternating_time_stop_ticks = 0;
                    advance_secondary_event_effect_cycle();
                }
                if(!ENTRY(4))return;
                float request[3]= {
                    0.0f,25.0f,0.0f
                };
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-180.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-60.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-120.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=60.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=120.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=30.0f;
                request[1]=5.0f;
                request[2]=0.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-150.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-30.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=-90.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=90.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=150.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch,position_x,position_y+130.0,1,-1,request,3);
                request[0]=RANDOM_FLOAT(360);
                request[1]=15.0f;
                request[2]=4.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch, position_x, position_y + 130.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=15.0f;
                request[2]=5.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch, position_x, position_y + 130.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=-15.0f;
                request[2]=6.0f;
                spawn_owned_object_via_manager(SakuyaObjectStopwatch, position_x, position_y + 130.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                emit_effect(CommonEffectSmokeA,200*facing+position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(53);
                return;
            }
            case SakuyaSpellSilverBound + SpellAirborne:
            {
                publish_texture_state(5,2);
                if(sequence_index==1&&sequence_time>36) {
                    next_sequence_block();
                    return;
                }
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(3);
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                if(ENTRY(3)) {
                    set_action(FighterFall);
                    return;
                }
                if(!sequence_index) {
                    if(!frame_timer&&frame_index==3) {
                        SPELL_FLASH(position_x-23*facing,position_y+158.0,2);
                    }
                    if(!frame_timer&&frame_index==8) {
                        for(float i=0.0f;i<30.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=6.0f;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaObjectSilverBound,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                    }
                }
                if((sequence_index==2&&frame_timer==0&&frame_index==1))acceleration_y=0.5f;
                return;
            }
            case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
            {
                resolve_stage_surface_landing_transition();
                ADVANCE_TO(FighterStand);
                if(!(sequence_index==0&&frame_timer==0&&frame_index==8))return;
                dispatch_indexed_event_member(SystemSoundSpiritualStrike);
                emit_effect(CommonEffectSpiritualStrikeRing,position_x,position_y+100.0,static_cast<unsigned char>(facing),1);
                emit_effect(CommonEffectSpiritualStrikeRing,position_x,position_y+100.0,static_cast<unsigned char>(facing),1);
                emit_effect(CommonEffectSpiritualStrikeRing,position_x,position_y+100.0,static_cast<unsigned char>(facing),1);
                emit_effect(CommonEffectSpiritualStrikeAura,position_x,position_y+100.0,static_cast<unsigned char>(facing),-1);
                emit_effect(CommonEffectSpiritualStrikeBanner,position_x,position_y,static_cast<unsigned char>(facing),-1);
                return;
            }
            case FIGHTER_USE_GUARD_REVERSAL_CARD:
            {
                resolve_stage_surface_landing_transition();
                velocity_x-=0.5;
                if(velocity_x<0.0)velocity_x=0.0;
                ADVANCE_TO(FighterStand);
                if(!frame_timer&&frame_index==3) {
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    carry_dash_momentum=0;
                }
                return;
            }
            case FighterStoryDashForward:
            {
                if(velocity_x>12.0) {
                    velocity_x-=0.5;
                    if(velocity_x<12.0)velocity_x=12.0;
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStoryIdle);
                    return;
                }
                if(FRAME(0,3)) {
                    velocity_x=15.0;
                    emit_effect(CommonEffectDashRing,80*facing+position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    emit_effect(CommonEffectDashBurst,position_x,position_y+80.0,static_cast<unsigned char>(facing),1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                if(sequence_index==1) {
                    if(!(sequence_time%5)) {
                        SMOKE(static_cast<unsigned char>(facing));
                    }
                    if(sequence_time>30) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==2) {
                    velocity_x-=0.5;
                    if(velocity_x<0.0)velocity_x=0.0;
                }
                return;
            }
            case FighterStoryDashBack:
            {
                if(sequence_index==2) {
                    resolve_stage_surface_landing_transition();
                    velocity_x+=2.0;
                    if(velocity_x>0.0)velocity_x=0.0;
                }
                if(!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))&&!(sequence_time%5)) {
                    SMOKE(static_cast<unsigned char>(-static_cast<unsigned char>(facing)));
                }
                if(sequence_index<2) {
                    velocity_y-=0.5;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        velocity_y=0.0;
                        acceleration_y=0.0;
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(2);
                        return;
                    }
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStoryIdle);
                    return;
                }
                if(ENTRY(1)) {
                    velocity_x=-14.0;
                    velocity_y=4.0;
                    emit_effect(CommonEffectDashRing, position_x, position_y + 80.0,
                                static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1);
                    emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0,
                                static_cast<unsigned char>(-static_cast<unsigned char>(facing)), 1);
                    dispatch_indexed_event_member(SystemSoundDash);
                }
                return;
            }
            // These count-three packets reserve four floats; the fourth stays unwritten.
            case SakuyaSilverBoundPatternA:
            {
                resolve_stage_surface_landing_transition();
                if(sequence_index==1&&sequence_time>90) {
                    next_sequence_block();
                    return;
                }
                ADVANCE_TO(FighterStoryIdle);
                if(!FRAME(0,7))return;
                dispatch_character_wave_handle(15);
                switch(g_battle_difficulty) {
                    case DifficultyLunatic:
                    {
                        for(float i=0.0f;i<30.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=8.0f;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectSilverBound,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<10.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=6.0f;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectSilverBound,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case DifficultyHard:
                    {
                        for(float i=0.0f;i<30.0;i+=1.0) {
                            float request[4];
                            request[0]=i*12.0;
                            request[1]=8.0f;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectSilverBound,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case DifficultyNormal:
                    {
                        for(float i=0.0f;i<20.0;i+=1.0) {
                            float request[4];
                            request[0]=i*18.0;
                            request[1]=8.0f;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectSilverBound,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case DifficultyEasy:
                    {
                        for(float i=0.0f;i<15.0;i+=1.0) {
                            float request[4];
                            request[0]=i*24.0;
                            request[1]=6.0f;
                            request[2]=0.0f;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectSilverBound,
                                lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                        facing +
                                    position_x,
                                position_y + 150.0 +
                                    lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                }
                return;
            }
            case SakuyaSilverBoundPatternB:
            {
                if(sequence_index==4&&sequence_time>90) {
                    next_sequence_block();
                    return;
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(sequence_index<5&&velocity_y<0.0) {
                        velocity_y=0.0;
                        velocity_x=0.0;
                    }
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        set_action(FighterStoryLand);
                        return;
                    }
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStoryFall);
                    acceleration_y=0.25f;
                    return;
                }
                if(ENTRY(1)) {
                    velocity_x=policy_x;
                    velocity_y=policy_y;
                    acceleration_y=policy_scale;
                }
                if(FRAME(3,7)) {
                    acceleration_y=0.0;
                    dispatch_character_wave_handle(15);
                    switch(g_battle_difficulty) {
                        case DifficultyLunatic:
                        {
                            for(float i=0.0f;i<30.0;i+=1.0) {
                                float request[4];
                                request[0]=i*12.0;
                                request[1]=8.0f;
                                request[2]=0.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectSilverBound,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            for(float i=0.0f;i<10.0;i+=1.0) {
                                float request[4];
                                request[0]=i*12.0;
                                request[1]=6.0f;
                                request[2]=0.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectSilverBound,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            break;
                        }
                        case DifficultyHard:
                        {
                            for(float i=0.0f;i<30.0;i+=1.0) {
                                float request[4];
                                request[0]=i*12.0;
                                request[1]=8.0f;
                                request[2]=0.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectSilverBound,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            break;
                        }
                        case DifficultyNormal:
                        {
                            for(float i=0.0f;i<20.0;i+=1.0) {
                                float request[4];
                                request[0]=i*18.0;
                                request[1]=8.0f;
                                request[2]=0.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectSilverBound,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            break;
                        }
                        case DifficultyEasy:
                        {
                            for(float i=0.0f;i<15.0;i+=1.0) {
                                float request[4];
                                request[0]=i*24.0;
                                request[1]=6.0f;
                                request[2]=0.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectSilverBound,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            break;
                        }
                    }
                }
                if(FRAME(5,1))acceleration_y=0.25f;
                return;
            }
            case SakuyaStopwatchPatternA:
            {
                resolve_stage_surface_landing_transition();
                if(sequence_index==1&&sequence_time>=40)next_sequence_block();
                if(sequence_index==3&&sequence_time>=45)next_sequence_block();
                ADVANCE_TO(FighterStoryIdle);
                if(!ENTRY(3))return;
                dispatch_character_wave_handle(53);
                float request[3]= {
                    RANDOM_FLOAT(360),15.0f,4.0f
                };
                spawn_owned_object_via_manager(SakuyaStoryObjectStopwatch, position_x, position_y + 130.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=15.0f;
                request[2]=5.0f;
                spawn_owned_object_via_manager(SakuyaStoryObjectStopwatch, position_x, position_y + 130.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                request[1]=-15.0f;
                request[2]=6.0f;
                spawn_owned_object_via_manager(SakuyaStoryObjectStopwatch, position_x, position_y + 130.0,
                                               static_cast<unsigned char>(facing), 1,
                                               request, 3);
                float angle;
                switch(g_battle_difficulty) {
                    case DifficultyLunatic:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=RANDOM_FLOAT(360);
                        for(float i=0.0f;i<8.0f;i+=1.0) {
                            request[0]=i*45.0+angle;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectStopwatch, position_x, position_y + 130.0, 1, -1,
                                request, 3);
                        }
                        return;
                    }
                    case DifficultyHard:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=RANDOM_FLOAT(360);
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            request[0]=i*60.0+angle;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectStopwatch, position_x, position_y + 130.0, 1, -1,
                                request, 3);
                        }
                        return;
                    }
                    case DifficultyNormal:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=RANDOM_FLOAT(360);
                        for(float i=0.0f;i<5.0f;i+=1.0) {
                            request[0]=i*72.0+angle;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectStopwatch, position_x, position_y + 130.0, 1, -1,
                                request, 3);
                        }
                        return;
                    }
                    case DifficultyEasy:
                    {
                        request[1]=15.0f;
                        request[2]=0.0f;
                        angle=RANDOM_FLOAT(360);
                        for(float i=0.0f;i<4.0f;i+=1.0) {
                            request[0]=i*90.0+angle;
                            spawn_owned_object_via_manager(
                                SakuyaStoryObjectStopwatch, position_x, position_y + 130.0, 1, -1,
                                request, 3);
                        }
                        return;
                    }
                }
                return;
            }
            case SakuyaStopwatchPatternB:
            {
                if(sequence_index==4&&sequence_time>60) {
                    next_sequence_block();
                    return;
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(sequence_index<5&&velocity_y<0.0) {
                        velocity_y=0.0;
                        velocity_x=0.0;
                    }
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        set_action(FighterStoryLand);
                        return;
                    }
                }
                if(work_short_0==1&&!(sequence_time%4)) {
                    float request[3];
                    switch(g_battle_difficulty) {
                        case DifficultyLunatic:
                        if(work_float_1<10.0f) {
                            float dx=(attack_state.opponent->position_x-position_x)*facing;
                            work_float_2=-atan2_degrees(attack_state.opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                double offset=i*15.0;
                                request[0]=offset+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectStopwatch,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                        case DifficultyHard:
                        if(work_float_1<8.0f) {
                            float dx=(attack_state.opponent->position_x-position_x)*facing;
                            work_float_2=-atan2_degrees(attack_state.opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                request[0]=i*15.0+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectStopwatch,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                        case DifficultyNormal:
                        if(work_float_1<6.0f) {
                            float dx=(attack_state.opponent->position_x-position_x)*facing;
                            work_float_2=-atan2_degrees(attack_state.opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                request[0]=i*15.0+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectStopwatch,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                        case DifficultyEasy:
                        if(work_float_1<4.0f) {
                            float dx=(attack_state.opponent->position_x-position_x)*facing;
                            work_float_2=-atan2_degrees(attack_state.opponent->position_y-position_y,dx);
                            for(float i=0.0f;i<3.0f;i+=1.0) {
                                request[0]=i*15.0+(work_float_2-15.0);
                                request[1]=15.0-work_float_1;
                                request[2]=7.0f;
                                spawn_owned_object_via_manager(
                                    SakuyaStoryObjectStopwatch,
                                    lookup_orientation_cosine_quantized_abs(-request[0]) * 100.0 *
                                            facing +
                                        position_x,
                                    position_y + 150.0 +
                                        lookup_orientation_sine_quantized_abs(-request[0]) * 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                            }
                            work_float_1+=1.0;
                        }
                        break;
                    }
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStoryFall);
                    acceleration_y=0.25f;
                    return;
                }
                if(ENTRY(1)) {
                    velocity_x=policy_x;
                    velocity_y=policy_y;
                    acceleration_y=policy_scale;
                }
                if(FRAME(3,7)) {
                    acceleration_y=0.0;
                    dispatch_character_wave_handle(1);
                    work_short_0=1;
                }
                if(FRAME(5,1))acceleration_y=0.25f;
                return;
            }
            case SakuyaStopwatchPatternC:
            {
                if(!sequence_index||sequence_index==4)resolve_stage_surface_landing_transition();
                if(ENTRY(2)) {
                    velocity_x=0.0;
                    velocity_y=0.0;
                }
                if(sequence_index==1&&sequence_time>=10) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    next_sequence_block();
                    if(facing==1) {
                        if(position_x>640.0)velocity_x=-250.0-RANDOM_FLOAT(450);
                        else velocity_x=RANDOM_FLOAT(450)+250.0;
                    }
                    else {
                        if(position_x>640.0)velocity_x=RANDOM_FLOAT(450)+250.0;
                        else velocity_x=-250.0-RANDOM_FLOAT(450);
                    }
                    velocity_y=30.0;
                    acceleration_y=0.25f;
                    dispatch_character_wave_handle(13);
                    return;
                }
                if(sequence_index==3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        next_sequence_block();
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        return;
                    }
                }
                ADVANCE_TO(FighterStoryIdle);
                if(!sequence_time) {
                    if(ENTRY(3)) {
                        float request[3]= {
                            0.0f,0.0f,8.0f
                        };
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y + 100.0, static_cast<unsigned char>(facing),
                            1, request, 3);
                        request[0]=10.0f;
                        request[2]=9.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            request, 3);
                        request[0]=-10.0f;
                        request[2]=10.0f;
                        spawn_owned_object_via_manager(
                            SakuyaObjectVanishingEverythingB, position_x, position_y, static_cast<unsigned char>(facing), 1,
                            request, 3);
                    }
                    if(ENTRY(1)) {
                        for(float i=0.0f;i<6.0f;i+=1.0) {
                            float request[3]= {
                                0.0f,0.0f,i
                            };
                            spawn_owned_object_via_manager(
                                SakuyaObjectVanishingEverythingB, position_x - 8 * facing, position_y + 115.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                    }
                }
                return;
            }
            case SakuyaMyKnifeRecursionPattern:
            {
                resolve_stage_surface_landing_transition();
                if(sequence_index==1) {
                    if(sequence_time==40) {
                        dispatch_character_wave_handle(53);
                        continuous_time_stop_ticks = 60;
                        attack_state.opponent->color_mode=ColorModeGrayscale;
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn_owned_object_via_manager(
                            CONTINUOUS_STOP_SCREEN_EFFECT, 640.0f, 480.0f, 1, -2,
                            request, 3);
                    }
                    if(sequence_time>=100) {
                        next_sequence_block();
                        return;
                    }
                }
                if(sequence_index==4&&sequence_time>=75)next_sequence_block();
                ADVANCE_TO(FighterStoryIdle);
                if(!ENTRY(3))return;
                float request[3];
                request[0]=0.0f;
                switch(g_battle_difficulty) {
                    case DifficultyLunatic:
                    {
                        request[2]=0.0f;
                        for(float i=0.0f;i<8.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 100.0,
                                (i * 30.0 + (position_y - 20.0) + RANDOM_FLOAT(20)) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 50.0,
                                (i * 30.0 + (position_y - 5.0) + RANDOM_FLOAT(20)) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case DifficultyHard:
                    {
                        request[2]=1.0f;
                        for(float i=0.0f;i<8.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 100.0,
                                (i * 30.0 + (position_y - 20.0) + RANDOM_FLOAT(20)) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<7.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 50.0,
                                (i * 30.0 + (position_y - 5.0) + RANDOM_FLOAT(20)) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case DifficultyNormal:
                    {
                        request[2]=1.0f;
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 100.0,
                                (i * 30.0 + (position_y + 10.0) + RANDOM_FLOAT(20)) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 50.0,
                                (i * 30.0 + (position_y + 25.0) + RANDOM_FLOAT(20)) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                    case DifficultyEasy:
                    {
                        request[2]=1.0f;
                        for(float i=0.0f;i<6.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            double row=i*30.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 100.0,
                                RANDOM_FLOAT(20) + (position_y + 10.0 + row) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        for(float i=0.0f;i<5.0;i+=1.0) {
                            request[1]=RANDOM_FLOAT(30)*static_cast<double>(0.1f)+3.0;
                            double row=i*30.0;
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_VOLLEY, (RANDOM_FLOAT(200) + position_x) - 50.0,
                                (position_y + 25.0 + row + RANDOM_FLOAT(20)) - 10.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        break;
                    }
                }
                dispatch_character_wave_handle(55);
                return;
            }
            case SakuyaSilverAcute360Pattern:
            {
                resolve_stage_surface_landing_transition();
                if(sequence_index==1) {
                    switch(g_battle_difficulty) {
                        case DifficultyLunatic:
                        threshold=60;
                        break;
                        case DifficultyHard:
                        threshold=70;
                        break;
                        case DifficultyNormal:
                        threshold=70;
                        break;
                        case DifficultyEasy:
                        threshold=70;
                        break;
                    }
                    if(sequence_time>=threshold) {
                        next_sequence_block();
                        dispatch_character_wave_handle(53);
                        continuous_time_stop_ticks = 60;
                        attack_state.opponent->color_mode=ColorModeGrayscale;
                        float request[3]= {
                            0.0f,0.0f,0.0f
                        };
                        spawn_owned_object_via_manager(
                            CONTINUOUS_STOP_SCREEN_EFFECT, 640.0f, 480.0f, 1, -2,
                            request, 3);
                        return;
                    }
                }
                if(sequence_index==3) {
                    if(sequence_time>=60)next_sequence_block();
                    if(!(sequence_time%2)&&work_float_0<20.0f) {
                        float mode;
                        switch(g_battle_difficulty) {
                            case DifficultyLunatic:
                            mode=0.0f;
                            break;
                            case DifficultyHard:
                            mode=1.0f;
                            break;
                            case DifficultyNormal:
                            mode=1.0f;
                            break;
                            case DifficultyEasy:
                            mode=2.0f;
                            break;
                        }
                        float request[3];
                        request[0]=work_float_0*18.0;
                        request[1]=3.0f;
                        request[2]=mode;
                        {
                            spawn_owned_object_via_manager(
                                TIME_STOP_KNIFE_RING,
                                lookup_orientation_cosine_quantized_abs(180.0 - request[0]) *
                                        350.0 * facing +
                                    attack_state.opponent->position_x,
                                lookup_orientation_sine_quantized_abs(180.0 - request[0]) * 350.0 +
                                    attack_state.opponent->position_y + 100.0,
                                static_cast<unsigned char>(facing), 1,
                                request, 3);
                        }
                        dispatch_character_wave_handle(0);
                        switch(g_battle_difficulty) {
                            case DifficultyHard:
                            case DifficultyLunatic:
                            {
                                request[0]=work_float_0*18.0+9.0;
                                request[1]=3.0f;
                                request[2]=mode;
                                spawn_owned_object_via_manager(
                                    TIME_STOP_KNIFE_RING,
                                    lookup_orientation_cosine_quantized_abs(180.0 - request[0]) *
                                            400.0 * facing +
                                        attack_state.opponent->position_x,
                                    lookup_orientation_sine_quantized_abs(180.0 - request[0]) *
                                            400.0 +
                                        attack_state.opponent->position_y + 100.0,
                                    static_cast<unsigned char>(facing), 1,
                                    request, 3);
                                break;
                            }
                        }
                        work_float_0+=1.0;
                    }
                }
                if(sequence_index==4&&sequence_time>=8)next_sequence_block();
                ADVANCE_TO(FighterStoryIdle);
                return;
            }
            case FighterStorySpellDeclare:
            {
                ADVANCE_TO(FighterStoryIdle);
                if(!FRAME(0,7))return;
                story_spell_result_eligible=1;
                set_story_card_banner(-1);
                publish_texture_state(2,-1);
                restore_health_to_max();
                control_step=0;
                control_phase=1;
                cpu_input_plan=CPU_PLAN_UNSELECTED;
                control_delay=0;
                cpu_combo_roll=0;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                return;
            }
            case FighterStoryEntranceLeap:
            {
                if(!sequence_index) {
                    velocity_y-=static_cast<double>(0.3f);
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        dispatch_indexed_event_member(SystemSoundLand);
                        select_sequence(1);
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                ADVANCE_TO(FighterStoryIdle);
                return;
            }
            case FighterStoryEntrance:
            {
                if(sequence_index<3) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        dispatch_indexed_event_member(SystemSoundLand);
                        select_sequence(3);
                        position_x=480.0f;
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                ADVANCE_TO(FighterStand);
                return;
            }
            case FighterStoryAltEntrance:
            {
                if(sequence_index==1&&sequence_time>=60) {
                    next_sequence_block();
                    return;
                }
                if(advance_frame_and_dispatch()) {
                    set_action(FighterStoryIdle);
                    return;
                }
                if((sequence_index==0&&frame_timer==0&&frame_index==1)) {
                    float request[3]= {
                        10.0f,0.0f,6.0f
                    };
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    request[0]=-10.0f;
                    request[2]=7.0f;
                    spawn_owned_object_via_manager(SakuyaObjectVanishingEverythingB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   request, 3);
                    dispatch_character_wave_handle(13);
                }
                return;
            }
            default:
            update_common_action_state();
            return;
        }
        advance_frame_and_dispatch();
    }

namespace th105 {
}
