#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/marisa/MarisaActions.hpp"

using namespace th105;

namespace th105 {
    extern int g_battle_difficulty;
    // Target-observed member widths and sequence vslots for this action root.
    // Every accessed offset is checked below; the opponent uses the same view.

} // namespace th105

__forceinline Character * Marisa::peer()
{
            return attack_state.opponent;
        }

__forceinline int Marisa::signed_facing()
{
            return facing;
        }

__forceinline bool Marisa::entry(short seq)
{
            return !sequence_time && !frame_timer && !frame_index && sequence_index==seq;
        }

__forceinline void Marisa::dash_dust(bool reverse)
{
            double base=position_x+50.0;
            emit_effect(
                CommonEffectDashLineAlternate, static_cast<float>(base - static_cast<float>(mt19937_next_u32() % 100u)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200u) + position_y),
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
        }

__forceinline void Marisa::dash_effects(bool reverse,double height,bool ahead)
{
    emit_effect(
        CommonEffectDashRing, ahead ? static_cast<float>(80 * facing + static_cast<double>(position_x)) : position_x,
        static_cast<float>(position_y + height),
        reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
    emit_effect(CommonEffectDashBurst, position_x, static_cast<float>(position_y + height),
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
    dispatch_indexed_event_member(SystemSoundDash);
        }

__forceinline void Marisa::decelerate(double step,bool clear)
{
            velocity_x=static_cast<float>(velocity_x-step);
            if(velocity_x<0.0f){
                velocity_x=0.0f;
                if(clear)carry_dash_momentum=0;
            }
        }

__forceinline void Marisa::spawn_offset(int object,int xoff,double height,float *packet,int count)
{
    spawn_owned_object_via_manager(
        object,
        xoff == 0  ? position_x
        : xoff < 0 ? static_cast<float>(position_x - static_cast<float>(-xoff * facing))
                   : static_cast<float>(xoff * facing + static_cast<double>(position_x)),
        height == 0.0  ? position_y
        : height < 0.0 ? static_cast<float>(position_y - (-height))
                       : static_cast<float>(position_y + height),
        facing, 1, packet, count);
        }

__forceinline void Marisa::aimed_story_polaris_unique(int xoff,double height)
{
            face_opponent_and_flip_horizontal_velocity();
            float dx=static_cast<float>((peer()->position_x-position_x)*signed_facing());
            float packet[3];
            angle_2=-atan2_degrees(peer()->position_y-position_y,dx);
            packet[0]=angle_2;
            packet[1]=15.0f;
            packet[2]=static_cast<float>(static_cast<unsigned>(selector_random_roll(4)));
            spawn_offset(MarisaStoryObjectPolarisUnique,xoff,height,packet,3);
            packet[2]=4.0f;
            spawn_offset(MarisaStoryObjectPolarisUnique,xoff,height,packet,3);
            dispatch_character_wave_handle(0);
        }

__forceinline void Marisa::spell_flash(int xoff,double height,int window)
{
            pending_time_stop=40;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall,
                        static_cast<float>(
                            xoff < 0 ? position_x - static_cast<float>(-xoff * signed_facing())
                                     : xoff * signed_facing() + static_cast<double>(position_x)),
                        static_cast<float>(position_y + height), static_cast<unsigned char>(facing),
                        1);
            dispatch_indexed_sequence_window(0,window,60);
            advance_secondary_event_effect_cycle();
        }

__forceinline void Marisa::meteonic_debris_burst(bool air,bool phase)
{
            if(count_0>0 && (sequence_index==2 || sequence_index==3)){
                if(count_0%4==1){
                    if(phase)charge_card_gauge(10);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    aim_short(-10,10);
                    dispatch_character_wave_handle(9);
                    if(!air)emit_effect(CommonEffectSmokeD,position_x,position_y,static_cast<unsigned char>(facing),-1);
                    if(air?flag_4==1:button_held==1){
                        double base=tilt_2+30.0;
                        float packet[3];
                        packet[0]=static_cast<float>(base-static_cast<float>(mt19937_next_u32()%60u));
                        packet[1]=15.0f;
                        packet[2]=static_cast<float>(static_cast<unsigned>(selector_random_roll(4)));
                        spawn_offset(MarisaObjectMeteonicDebris,44,85.0,packet,3);
                    }
                    else{
                        double base=tilt_2+30.0;
                        float packet[3];
                        packet[0]=static_cast<float>(base-static_cast<float>(mt19937_next_u32()%60u));
                        packet[1]=15.0f;
                        packet[2]=static_cast<float>(static_cast<unsigned>(selector_random_roll(4)));
                        spawn_offset(MarisaObjectMeteonicDebris,44,85.0,packet,3);
                    }
                }
                ++count_0;
            }
        }

__forceinline void Marisa::rising_trail()
{
            float packet[3];
            packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%60u)+95.0-30.0);
            float speed =
                static_cast<float>(static_cast<double>(static_cast<float>(
                                       static_cast<unsigned>(selector_random_roll(100)))) *
                                   static_cast<double>(0.1f));
            packet[1]=static_cast<float>(speed+10.0);
            packet[2]=static_cast<float>(mt19937_next_u32()&3u);
            spawn_offset(MarisaObjectWitchLeyLineA,40,51.0,packet,3);
        }

__forceinline void Marisa::aim_short(short low,short high)
{
            float dx=static_cast<float>((peer()->position_x-position_x)*signed_facing());
            tilt_2=static_cast<short>(-static_cast<short>(static_cast<int>(atan2_degrees(peer()->position_y-position_y,dx))));
            if(tilt_2<low)tilt_2=low;
            if(tilt_2>high)tilt_2=high;
        }

__forceinline void Marisa::shot_b_fan(int xoff,double height,int angle_step)
{
            if(count_0>0){
                ++count_0;
                if(!button_held){
                    if(count_0%3==1 && count_1<3){
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        charge_card_gauge(10);
                        float packet[3]={
                            static_cast<float>(tilt_2+angle_step*count_1),2.0f,0.0f
                        };
                        spawn_offset(MarisaObjectShotB,xoff,height,packet,3);
                        dispatch_character_wave_handle(0);
                        ++count_1;
                    }
                }
                else{
                    if(count_0%3==1 && count_1<5){
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        charge_card_gauge(10);
                        float packet[3]={
                            static_cast<float>(tilt_2+angle_step*count_1),2.0f,0.0f
                        };
                        spawn_offset(MarisaObjectShotB,xoff,height,packet,3);
                        dispatch_character_wave_handle(0);
                        ++count_1;
                    }
                }
            }
        }

__forceinline void Marisa::idle_motion()
{
            if(!carry_dash_momentum)zero_velocity_acceleration();
            else {
                if(velocity_x>0.0f){
                    velocity_x=static_cast<float>(velocity_x-0.5);
                    if(velocity_x<0.0f){
                        zero_velocity_acceleration();
                        carry_dash_momentum=0;
                    }
                }
                if(velocity_x<0.0f){
                    velocity_x=static_cast<float>(velocity_x+0.5);
                    if(velocity_x>0.0f){
                        zero_velocity_acceleration();
                        carry_dash_momentum=0;
                    }
                }
            }
        }

__forceinline void Marisa::ground_face()
{
            if(position_x>peer()->position_x)facing=255;
            if(position_x<peer()->position_x)facing=1;
        }

namespace th105 {

}
// Original Japanese v1.06a action root at 0x004A3710.
// Canonical unit: exact-first-marisa-action-state.
    void Marisa::update_action() {
        default_center_x=0;
        default_center_y=106;
        if(orbit_lifetime_ticks>0){
            if ((current_action >= FighterSpellActionFirst && current_action != SUMMON_ORBITERS) ||
                (current_action == SUMMON_ORBITERS && !frame_index)) {
                orbit_lifetime_ticks=0;
                orbit_attack_ticks=0;
                orbit_command=ORBIT_IDLE;
                orbit_angle=0.0f;
                orbit_angular_step=0.0f;
            }
            --orbit_lifetime_ticks;
            --orbit_attack_ticks;
            if(attack_state.health<=0 || peer()->attack_state.health<=0){
                orbit_lifetime_ticks=0;
                orbit_attack_ticks=0;
                orbit_command=ORBIT_IDLE;
            }
            if(current_action >= FighterHitReactionFirst && current_action <= FighterHitReactionLast){
                orbit_attack_ticks=0;
                orbit_command=ORBIT_IDLE;
            }
            if(orbit_attack_ticks<=0){
                orbit_attack_ticks=0;
                orbit_command=ORBIT_IDLE;
            }
            if(!orbit_command){
                if(orbit_angular_step>3.0f){
                    orbit_angular_step=static_cast<float>(orbit_angular_step-static_cast<double>(0.1f));
                    if(orbit_angular_step<3.0f)orbit_angular_step=3.0f;
                }
                if(orbit_angular_step<3.0f){
                    orbit_angular_step=static_cast<float>(orbit_angular_step+static_cast<double>(0.1f));
                    if(orbit_angular_step>3.0f)orbit_angular_step=3.0f;
                }
            }
            if(orbit_command >= PICK_ORBITER_TO_FIRE && orbit_command <= FIRE_ORBITER_LAST){
                // Native 4A38CD/38FF compares the adjusted value with 3, then stores 12.
                if(orbit_angular_step>12.0f){
                    orbit_angular_step=static_cast<float>(orbit_angular_step-static_cast<double>(0.1f));
                    if(orbit_angular_step<3.0f)orbit_angular_step=12.0f;
                }
                if(orbit_angular_step<12.0f){
                    orbit_angular_step=static_cast<float>(orbit_angular_step+static_cast<double>(0.1f));
                    if(orbit_angular_step>3.0f)orbit_angular_step=12.0f;
                }
                if (orbit_attack_ticks % 5 == 0 && orbit_command == PICK_ORBITER_TO_FIRE &&
                    orbit_attack_ticks > 0)
                    orbit_command = static_cast<short>(
                        static_cast<unsigned>(selector_random_roll(4)) + FIRE_ORBITER_FIRST);
            }
            if(orbit_command==FIRE_ORBITER_BEAMS){
                if(orbit_angular_step>0.5f){
                    orbit_angular_step=static_cast<float>(orbit_angular_step-static_cast<double>(0.1f));
                    if(orbit_angular_step<0.5f)orbit_angular_step=0.5f;
                }
                if(orbit_angular_step<0.5f){
                    orbit_angular_step=static_cast<float>(orbit_angular_step+static_cast<double>(0.1f));
                    if(orbit_angular_step>0.5f)orbit_angular_step=0.5f;
                }
            }
            orbit_angle-=orbit_angular_step;
        }
        else{
            orbit_lifetime_ticks=0;
            orbit_attack_ticks=0;
            orbit_command=ORBIT_IDLE;
            orbit_angle=0.0f;
            orbit_angular_step=0.0f;
        }
        if(current_action==MarisaOrrerysUniversePattern){
            if(sequence_index==1){
                distance_1=static_cast<float>(distance_1+4.0);
                if(distance_1>=120.0)distance_1=120.0f;
                if(speed_2>3.0f){
                    speed_2=static_cast<float>(speed_2-static_cast<double>(0.1f));
                    if(speed_2<=3.0f)speed_2=3.0f;
                }
                if(speed_2<3.0f){
                    speed_2=static_cast<float>(speed_2+static_cast<double>(0.1f));
                    if(speed_2>=3.0f)speed_2=3.0f;
                }
                heading_0+=speed_2;
            }
            if(sequence_index>=2 && sequence_index<=5){
                if(speed_2>3.0f){
                    speed_2=static_cast<float>(speed_2-static_cast<double>(0.1f));
                    if(speed_2<=3.0f)speed_2=3.0f;
                }
                if(speed_2<3.0f){
                    speed_2=static_cast<float>(speed_2+static_cast<double>(0.1f));
                    if(speed_2>=3.0f)speed_2=3.0f;
                }
                heading_0+=speed_2;
            }
            if(sequence_index==6){
                // Native compares against 12 before adjustment, then clamps to 11.
                if(speed_2>12.0f){
                    speed_2=static_cast<float>(speed_2-static_cast<double>(0.1f));
                    if(speed_2<=11.0f)speed_2=11.0f;
                }
                if(speed_2<12.0f){
                    speed_2=static_cast<float>(speed_2+static_cast<double>(0.1f));
                    if(speed_2>=11.0f)speed_2=11.0f;
                }
                heading_0+=speed_2;
            }
            if(sequence_index==7){
                if(speed_2>0.5f){
                    speed_2=static_cast<float>(speed_2-static_cast<double>(0.1f));
                    if(speed_2<=0.5f)speed_2=0.5f;
                }
                if(speed_2<0.5f){
                    speed_2=static_cast<float>(speed_2+static_cast<double>(0.1f));
                    if(speed_2>=0.5f)speed_2=0.5f;
                }
                heading_0+=speed_2;
            }
        }
        if(current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 && !guard_barrier_spawned){
            guard_barrier_spawned=1;
            if (current_action > FighterHitReactionLast &&
                current_action < FighterCrouchingGuardFirst)
                spawn_offset(FighterObjectGuardBarrier, 57, 94.0, 0, 0);
            if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard)
                spawn_offset(FighterObjectGuardBarrier, 57, 60.0, 0, 0);
            if(current_action==FighterAirGuard)spawn_offset(FighterObjectGuardBarrier,57,100.0,0,0);
        }
        if(attack_state.hit_stop || peer()->time_stop)return;
        switch(current_action){
        case FighterStand:
            resolve_stage_surface_landing_transition();
            if(velocity_x==0.0f)carry_dash_momentum=0;
            idle_motion();
            break;
        case FighterCrouchDown:
            resolve_stage_surface_landing_transition();
            idle_motion();
            if(advance_frame_and_dispatch() && !frame_index)set_action(FighterCrouch);
            return;
        case FighterCrouch:
            resolve_stage_surface_landing_transition();
            idle_motion();
            break;
        case FighterStandUp:
            resolve_stage_surface_landing_transition();
            idle_motion();
            if(advance_frame_and_dispatch() && !frame_index)set_action(FighterStand);
            return;
        case FighterWalkForward:
            resolve_stage_surface_landing_transition();
            velocity_x=6.0f;
            break;
        case FighterWalkBackward:
            resolve_stage_surface_landing_transition();
            velocity_x=-5.0f;
            break;
        case FighterNeutralJump:
            {
                if(!sequence_index) {
                    resolve_stage_surface_landing_transition();
                    if(!sequence_index && !carry_dash_momentum)zero_velocity_acceleration();
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        set_action(FighterLand);
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                advance_frame_and_dispatch();
                if(entry(1)){
                    velocity_x=(0.0f);
                    velocity_y=16.0f;
                    acceleration_y=0.75f;
                    carry_dash_momentum=0;
                }
            }
            return;
        case FighterForwardJump:
            {
                if(!sequence_index) {
                    resolve_stage_surface_landing_transition();
                    if(!sequence_index && !carry_dash_momentum)zero_velocity_acceleration();
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        set_action(FighterLand);
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                advance_frame_and_dispatch();
                if(entry(1)){
                    velocity_x=(5.0f);
                    velocity_y=16.0f;
                    acceleration_y=0.75f;
                    carry_dash_momentum=0;
                }
            }
            return;
        case FighterBackwardJump:
            {
                if(!sequence_index) {
                    resolve_stage_surface_landing_transition();
                    if(!sequence_index && !carry_dash_momentum)zero_velocity_acceleration();
                }
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                        set_action(FighterLand);
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                advance_frame_and_dispatch();
                if(entry(1)){
                    velocity_x=(-4.0f);
                    velocity_y=16.0f;
                    acceleration_y=0.75f;
                    carry_dash_momentum=0;
                }
            }
            return;
        case FighterFall:
            if(acceleration_y==0.0f)acceleration_y=0.6f;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                set_action(FighterLand);
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            break;
        case FighterLand:
            resolve_stage_surface_landing_transition();
            zero_velocity_acceleration();
            if(advance_frame_and_dispatch()){
                if(input_vertical)set_action(FighterCrouch);
                else set_action(FighterStand);
            }
            return;
        case FighterGetUpForward:
            if((!sequence_index && frame_index<=4) || sequence_index==2)resolve_stage_surface_landing_transition();
            if(sequence_index<2)velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<2){
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(2);
                return;
            }
            if(advance_frame_and_dispatch()){
                if(fighter_category == FighterCategoryStoryOpponent){
                    set_action(FighterStoryIdle);
                    melee_invulnerable_time=3;
                    bullet_invulnerable_time=3;
                    return;
                }
                set_action(FighterStand);
                if(input_vertical>0)set_action(FighterCrouchDown);
            }
            if(sequence_index==2 && frame_index==3 && !frame_timer)ground_face();
            if(!sequence_index && frame_index==5 && !frame_timer){
                velocity_y=6.0f;
                velocity_x=14.5f;
                acceleration_y=0.5f;
            }
            return;
        case FighterGetUpBack:
            if((!sequence_index && frame_index<=3) || sequence_index==2)resolve_stage_surface_landing_transition();
            if(sequence_index<2)velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<2){
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(2);
                return;
            }
            if(advance_frame_and_dispatch()){
                if(fighter_category == FighterCategoryStoryOpponent){
                    set_action(FighterStoryIdle);
                    melee_invulnerable_time=3;
                    bullet_invulnerable_time=3;
                    return;
                }
                set_action(FighterStand);
                if(input_vertical>0)set_action(FighterCrouchDown);
            }
            if(sequence_index==2 && frame_index==3 && !frame_timer)ground_face();
            if(!sequence_index && frame_index==4 && !frame_timer){
                velocity_y=6.0f;
                velocity_x=-14.5f;
                acceleration_y=0.5f;
            }
            return;
        case FighterGetUp:
            resolve_stage_surface_landing_transition();
            if(advance_frame_and_dispatch()){
                if(fighter_category == FighterCategoryStoryOpponent){
                    set_action(FighterStoryIdle);
                    melee_invulnerable_time=3;
                    bullet_invulnerable_time=3;
                    return;
                }
                set_action(FighterStand);
                if(input_vertical>0)set_action(FighterCrouchDown);
            }
            if(!sequence_index && frame_index==12 && !frame_timer)ground_face();
            return;
        case FighterGroundDashForward:
            resolve_stage_surface_landing_transition();
            carry_dash_momentum=1;
            if(velocity_x>12.0f){
                velocity_x=static_cast<float>(velocity_x-0.5);
                if(velocity_x<12.0f)velocity_x=12.0f;
            }
            advance_frame_and_dispatch();
            if(sequence_index==1){
                if(sequence_time%5==0)dash_dust(false);
                if(input_vertical<0){
                    if(input_horizontal*signed_facing()>0)set_action(FighterDashHighJumpForward);
                    else set_action(FighterDashHighJump);
                    return;
                }
                ++count_0;
                if((input_horizontal*signed_facing()<=0 && count_0>5) || count_0>45){
                    set_action(FighterGroundDashForwardBrake);
                    return;
                }
            }
            if(!sequence_index && frame_index==3 && !frame_timer){
                velocity_x=15.0f;
                dash_effects(false,80.0,true);
            }
            return;
        case FighterGroundDashBack:
            if(!sequence_index || sequence_index==3)resolve_stage_surface_landing_transition();
            if(sequence_index==3){
                velocity_x=static_cast<float>(velocity_x+2.0);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && sequence_time%5==0)dash_dust(true);
            if(sequence_index<3){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    position_y=stage_surface_height_at_x(this);
                    select_sequence(3);
                    return;
                }
            }
            if(advance_frame_and_dispatch()){
                set_action(FighterStand);
                zero_velocity_acceleration();
                return;
            }
            if(entry(1)){
                velocity_x=-14.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,80.0,false);
            }
            return;
        case FighterAirDashForward:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                zero_velocity_acceleration();
                position_y=stage_surface_height_at_x(this);
                set_action(FighterLand);
                return;
            }
            if((sequence_index==1 || sequence_index==2) && sequence_time%5==0)dash_dust(false);
            advance_frame_and_dispatch();
            if(!sequence_index && !frame_timer && frame_index==2){
                work_short_0=0;
                velocity_x=11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(false,110.0,true);
            }
            if(entry(2))face_opponent_and_flip_horizontal_velocity();
            return;
        case FighterAirDashBack:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                zero_velocity_acceleration();
                position_y=stage_surface_height_at_x(this);
                set_action(FighterLand);
                return;
            }
            if(sequence_index<3 && sequence_time%5==0)dash_dust(true);
            advance_frame_and_dispatch();
            if(!sequence_index && !frame_timer && frame_index==3){
                velocity_x=-11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,120.0,false);
            }
            if(entry(2))face_opponent_and_flip_horizontal_velocity();
            return;
        case FighterGroundDashForwardBrake:
            resolve_stage_surface_landing_transition();
            velocity_x=static_cast<float>(velocity_x-0.5);
            if(velocity_x<0.0f){
                velocity_x=0.0f;
                carry_dash_momentum=0;
            }
            if(advance_frame_and_dispatch()){
                set_action(FighterStand);
                carry_dash_momentum=0;
            }
            return;
        case FighterHighJumpNeutral:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance_frame_and_dispatch();
                if(!entry(1))return;
                {
                    velocity_x=(0.0f);
                    velocity_y=(22.5f);
                    acceleration_y=(0.85f);
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case FighterDashHighJump:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance_frame_and_dispatch();
                if(!entry(1))return;
                {
                    velocity_x=(3.0f);
                    velocity_y=(22.5f);
                    acceleration_y=(0.85f);
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case FighterDashHighJumpForward:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance_frame_and_dispatch();
                if(!entry(1))return;
                {
                    velocity_x=(10.0f);
                    velocity_y=(16.0f);
                    acceleration_y=(0.7f);
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
            // Flight rate, release gates and facing reloads follow the complete target CFG.
        case FighterFlight:
            {
                if (advance_frame_and_dispatch()) {
                    set_action(FighterFall);
                    return;
                }
                if(entry(1))dispatch_indexed_event_member(SystemSoundDash);
                if(entry(6)){
                    set_action(FighterFall);
                    return;
                }
                if (input_vertical > 0) {
                    if (facing * input_horizontal > 0) heading_1 = -45;
                    else if (facing * input_horizontal < 0) heading_1 = -135;
                    else heading_1 = -90;
                }
                else if (input_vertical < 0) {
                    if (facing * input_horizontal > 0) heading_1 = 45;
                    else if (facing * input_horizontal < 0) heading_1 = 135;
                    else heading_1 = 90;
                }
                else {
                    if (facing * input_horizontal > 0) heading_1 = 0;
                    else if (facing * input_horizontal < 0) heading_1 = 180;
                }
                if (sequence_index == 5 || sequence_index == 6)                 velocity_y -= acceleration_y;
                if (sequence_index > 0 && sequence_index < 5) {
                    ++count_3;
                    turn_2 = static_cast<short>(heading_1 - static_cast<short>(static_cast<int>(angle_1)));
                    if (turn_2 > 180) turn_2 -= 360;
                    if (turn_2 < -180) turn_2 += 360;
                    if (turn_2 > 0) {
                        if (weather == WEATHER_SUNNY) angle_1 = static_cast<float>(angle_1 + 1.5);
                        else angle_1 = static_cast<float>(angle_1 + 0.5);
                    }
                    if (turn_2 < 0) {
                        if (weather == WEATHER_SUNNY) angle_1 = static_cast<float>(angle_1 - 1.5);
                        else angle_1 = static_cast<float>(angle_1 - 0.5);
                    }
                    velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
                    velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
                    if (position_y > 680.0 && velocity_y > 0.0) velocity_y = 0.0f;
                    speed_0 = static_cast<float>(speed_0 + static_cast<double>(0.3f));
                    if (speed_0 > 12.0f) speed_0 = 12.0f;
                    if (weather == WEATHER_SUNNY) consume_spirit(5, 1);
                    else consume_spirit(10, 1);
                    rotation_z = -angle_1;
                    if (velocity_x < 0.0) rotation_z = 180.0 - angle_1;
                    if (velocity_x < 0.0 && sequence_index == 1) select_sequence(3);
                    if (velocity_x >= 0.0 && sequence_index == 3) select_sequence(1);
                    if (velocity_x < 0.0 && sequence_index == 2) select_sequence(4);
                    if (velocity_x >= 0.0 && sequence_index == 4) select_sequence(2);
                    if (sequence_time % 5 == 1) {
                        emit_effect(CommonEffectDashRing,
                                    lookup_orientation_cosine_quantized_abs(angle_1) * 100.0 *
                                            facing +
                                        position_x,
                                    lookup_orientation_sine_quantized_abs(angle_1) * 100.0 +
                                        position_y + 100.0,
                                    facing, 1);
                    }
                    if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                        if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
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
            resolve_stage_surface_landing_transition();
            if(velocity_x>0.0f){
                velocity_x=static_cast<float>(velocity_x-0.75);
                if(velocity_x<0.0f)velocity_x=0.0f;
            }
            if(velocity_x<0.0f){
                velocity_x=static_cast<float>(velocity_x+0.75);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            return;
        case FighterBorderEscapeJump:
            {
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance_frame_and_dispatch();
                if(entry(1)) {
                    velocity_x=(0.0f);
                    velocity_y=(22.5f);
                    acceleration_y=(0.85f);
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case FighterHighJumpForward:
            case FighterBorderEscapeJumpForward:{
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance_frame_and_dispatch();
                if(entry(1)) {
                    velocity_x=(10.0f);
                    velocity_y=(18.0f);
                    acceleration_y=(0.85f);
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case FighterHighJumpBack:
            case FighterBorderEscapeJumpBack:{
                if(!sequence_index)resolve_stage_surface_landing_transition();
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
                if(static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y>0.0f)graze_time=2;
                if(sequence_index>0) {
                    velocity_y-=acceleration_y;
                    if(velocity_y<-20.0f)velocity_y=-20.0f;
                }
                if(sequence_index==1 && velocity_y<4.0f)select_sequence(2);
                advance_frame_and_dispatch();
                if(entry(1)) {
                    velocity_x=(-10.0f);
                    velocity_y=(18.0f);
                    acceleration_y=(0.85f);
                    carry_dash_momentum=0;
                    emit_effect(CommonEffectSuperJump,position_x,position_y,static_cast<unsigned char>(facing),1);
                }
            }
            return;
        case FighterGroundBorderEscapeForward:
            resolve_stage_surface_landing_transition();
            carry_dash_momentum=1;
            advance_frame_and_dispatch();
            if(!sequence_time && !frame_timer && !frame_index){
                if(sequence_index!=1)return;
                if(!count_0){
                    velocity_x=7.5f;
                    dash_effects(false,80.0,true);
                }
            }
            if(sequence_index==1){
                if(sequence_time%5==0)dash_dust(false);
                ++count_0;
                if((input_horizontal*signed_facing()<=0 && count_0>15) || count_0>45){
                    set_action(FighterGroundDashForwardBrake);
                    return;
                }
            }
            return;
        case FighterGroundBorderEscapeBack:
            if(!sequence_index || sequence_index==3)resolve_stage_surface_landing_transition();
            if(sequence_index==3){
                velocity_x=static_cast<float>(velocity_x+2.0);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && sequence_time%5==0)dash_dust(true);
            if(sequence_index<3){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    position_y=stage_surface_height_at_x(this);
                    select_sequence(3);
                    return;
                }
            }
            if(advance_frame_and_dispatch()){
                set_action(FighterStand);
                velocity_x=0.0f;
                acceleration_y=0.0f;
                return;
            }
            if(entry(1) && !flag_0){
                flag_0=1;
                velocity_x=-14.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,80.0,false);
            }
            return;
        case FighterAirBorderEscapeBack:
            if(sequence_index>=1)velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                zero_velocity_acceleration();
                position_y=stage_surface_height_at_x(this);
                set_action(FighterLand);
                return;
            }
            if(sequence_index>=2 && sequence_time%5==0)dash_dust(true);
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(entry(1)){
                velocity_x=-11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(true,120.0,false);
            }
            return;
        case FighterAirBorderEscapeForward:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                zero_velocity_acceleration();
                position_y=stage_surface_height_at_x(this);
                set_action(FighterLand);
                return;
            }
            if(sequence_index==1 && sequence_time%5==0)dash_dust(false);
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(entry(1)){
                work_short_0=0;
                velocity_x=11.0f;
                velocity_y=4.0f;
                acceleration_y=0.5f;
                dash_effects(false,110.0,true);
            }
            if(entry(2))face_opponent_and_flip_horizontal_velocity();
            return;
        case FighterAttackA:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(0))return;
            if(static_cast<unsigned char>(carry_dash_momentum))decelerate(0.5,true);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer && frame_index==4){
                dispatch_indexed_event_member(SystemSoundSwingLight);
                carry_dash_momentum=0;
            }
            return;
        case FighterAttackFarA:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(0))return;
            if(static_cast<unsigned char>(carry_dash_momentum))decelerate(0.5,true);
            if(frame_index>4)decelerate(1.5,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer){
                if(frame_index==3)velocity_x=30.0f;
                if(!frame_timer && frame_index==4){
                    velocity_x=10.0f;
                    dispatch_indexed_event_member(SystemSoundSwingLight);
                    carry_dash_momentum=0;
                }
            }
            if(frame_index>3)decelerate(0.5,false);
            return;
        case FighterAttack6A:
            if(sequence_index==0 || sequence_index==1 || sequence_index==4)resolve_stage_surface_landing_transition();
            if(frame_index<2 && !input_a)button_held=0;
            if(!sequence_index){
                if(velocity_x>0.0f)velocity_x=static_cast<float>(velocity_x-0.75);
                if(velocity_x<0.0f)velocity_x=0.0f;
            }
            if(entry(2)){
                dispatch_character_wave_handle(17);
                velocity_x=15.5f;
                velocity_y=6.5f;
                acceleration_y=0.55f;
            }
            if(entry(3)){
                dispatch_character_wave_handle(17);
                velocity_x=18.5f;
                velocity_y=7.5f;
                acceleration_y=0.55f;
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1){
                if(!button_held && sequence_time<2){
                    next_sequence_block();
                    return;
                }
                if(sequence_time>12){
                    select_sequence(3);
                    return;
                }
                if (sequence_time == 2)
                    emit_effect(CommonEffectShockwave, position_x,
                                static_cast<float>(position_y + 68.0),
                                static_cast<unsigned char>(facing), 1);
            }
            if(sequence_index==3 || sequence_index==2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    dispatch_character_wave_handle(18);
                    select_sequence(4);
                    position_y=stage_surface_height_at_x(this);
                    velocity_y=0.0f;
                    velocity_x=5.0f;
                    return;
                }
            }
            if(sequence_index==4)decelerate(0.5,false);
            return;
        case FighterAttack2A:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(0))return;
            if(static_cast<signed char>(carry_dash_momentum)>0)decelerate(static_cast<double>(0.6f),true);
            if(advance_frame_and_dispatch())set_action(FighterCrouch);
            if(!frame_timer && frame_index==3)dispatch_indexed_event_member(SystemSoundSwingLight);
            return;
        case FighterAttack3A:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(1))return;
            if(velocity_x>0.0f)decelerate(2.0,false);
            if(!input_a)button_held=0;
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                set_action(FighterStand);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==4){
                if(button_held==1){
                    next_sequence_block();
                    emit_effect(
                        CommonEffectShockwave,
                        static_cast<float>(75 * signed_facing() + static_cast<double>(position_x)),
                        static_cast<float>(position_y + 98.0), static_cast<unsigned char>(facing),
                        1);
                    return;
                }
                velocity_x=15.0f;
                dispatch_indexed_event_member(SystemSoundSwingMedium);
            }
            if(sequence_index==1 && !frame_timer){
                if(frame_index==1){
                    velocity_x=25.0f;
                    dispatch_indexed_event_member(SystemSoundSwingMedium);
                }
                if(!frame_timer && frame_index==4)velocity_x=0.0f;
            }
            return;
        case FighterDashAttackA:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(1))return;
            if(frame_index>4)decelerate(1.0,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer && frame_index==4)dispatch_indexed_event_member(SystemSoundSwingMedium);
            return;
        case FighterAirAttackA:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                set_action(FighterLand);
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(sequence_index==1 && sequence_time>12)next_sequence_block();
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(!sequence_index && frame_index==1 && !frame_timer)dispatch_indexed_event_member(SystemSoundSwingLight);
            return;
        case FighterAirAttack6A:
            if(!input_a)button_held=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                set_action(FighterLand);
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(entry(1)){
                set_action(FighterFall);
                return;
            }
            if(!sequence_index){
                if(!frame_timer && frame_index==3 && button_held==1){
                    next_sequence_block();
                    return;
                }
                if(!frame_timer && frame_index==5){
                    dispatch_character_wave_handle(1);
                    velocity_x=-8.0f;
                    velocity_y=7.0f;
                    acceleration_y=0.5f;
                    float packet[3]={
                        0.0f,0.0f,1.0f
                    };
                    spawn_offset(MarisaObjectMeleeB,67,110.0,packet,3);
                }
            }
            if(sequence_index==1){
                if(!frame_index){
                    if(!button_held && sequence_time<5){
                        select_sequence(0);
                        frame_index=3;
                        return;
                    }
                    if (sequence_time == 5)
                        emit_effect(CommonEffectShockwave,
                                    static_cast<float>(position_x -
                                                       static_cast<float>(70 * signed_facing())),
                                    static_cast<float>(position_y + 180.0),
                                    static_cast<unsigned char>(facing), 1);
                }
                if(!frame_timer && frame_index==3){
                    dispatch_character_wave_handle(1);
                    velocity_x=-8.0f;
                    velocity_y=7.0f;
                    acceleration_y=0.5f;
                    // The target writes only slots 0/1 while passing count 3.
                    float packet[3];
                    packet[0]=0.0f;
                    packet[1]=20.0f;
                    spawn_offset(MarisaObjectMeleeA,67,110.0,packet,3);
                }
            }
            return;
        case FighterAirAttack2A:
            if(!input_a)button_held=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                set_action(FighterLand);
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(entry(1)){
                set_action(FighterFall);
                return;
            }
            if(!sequence_index){
                if(!frame_timer && frame_index==3 && button_held==1){
                    next_sequence_block();
                    return;
                }
                if(!frame_timer && frame_index==5){
                    dispatch_character_wave_handle(1);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    float packet[3]={
                        60.0f,1.0f,1.0f
                    };
                    spawn_offset(MarisaObjectMeleeB,30,30.0,packet,3);
                }
            }
            if(sequence_index==1){
                if(!frame_index){
                    if(!button_held && sequence_time<5){
                        select_sequence(0);
                        frame_index=3;
                        return;
                    }
                    if (sequence_time == 5)
                        emit_effect(CommonEffectShockwave,
                                    static_cast<float>(position_x -
                                                       static_cast<float>(70 * signed_facing())),
                                    static_cast<float>(position_y + 180.0),
                                    static_cast<unsigned char>(facing), 1);
                }
                if(!frame_timer && frame_index==3){
                    dispatch_character_wave_handle(1);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    // The target writes only slots 0/1 while passing count 3.
                    float packet[3];
                    packet[0]=60.0f;
                    packet[1]=20.0f;
                    spawn_offset(MarisaObjectMeleeA,30,30.0,packet,3);
                }
            }
            return;
        case FighterAirAttack8A:
            velocity_y-=acceleration_y;
            velocity_x=static_cast<float>(velocity_x-static_cast<double>(0.3f));
            if(velocity_x<2.0f)velocity_x=2.0f;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                set_action(FighterLand);
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(!sequence_index && frame_index==3 && !frame_timer){
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                velocity_x=10.0f;
                velocity_y=15.0f;
                acceleration_y=0.85f;
            }
            return;
        case FighterAirDiveAttack:
            //4A74D4 TEST AH,5/JP rejects unordered values: clamp only ordered FX<0.
            if(sequence_index==2){
                decelerate(1.0,false);
                resolve_stage_surface_landing_transition();
            }
            else{
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    select_sequence(2);
                    position_y=stage_surface_height_at_x(this);
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    attack_state.collision_result=th105::CollisionHitConfirm;
                }
            }
            if(advance_frame_and_dispatch()){
                if(input_vertical>0){
                    set_action(FighterCrouch);
                    return;
                }
                set_action(FighterStandUp);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==7)dispatch_indexed_event_member(SystemSoundSwingHeavy);
            return;
        case FighterAttackAA:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(0))return;
            if(frame_index>1)decelerate(2.0,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer && frame_index==2){
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                carry_dash_momentum=0;
            }
            return;
        case FighterAttackAAA:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(0))return;
            if(frame_index>3)decelerate(0.5,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer && frame_index==3){
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                velocity_x=7.5f;
                carry_dash_momentum=0;
            }
            return;
        case FighterAttackAAAA:
            resolve_stage_surface_landing_transition();
            if(try_directional_high_jump(1))return;
            if(frame_index>5)decelerate(3.0,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer){
                if(frame_index==4){
                    velocity_x=15.0f;
                    float packet[3]={
                        0.0f,0.0f,0.0f
                    };
                    spawn_owned_object_via_manager(MarisaObjectMeleeB, position_x, position_y,
                                                   static_cast<unsigned char>(facing), 1,
                                                   packet, 3);
                }
                if(!frame_timer && frame_index==5){
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    carry_dash_momentum=0;
                }
            }
            return;
        case FighterShotB:
            resolve_stage_surface_landing_transition();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)button_held=0;
            shot_b_fan(94,102.0);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1){
                if((!button_held && sequence_time>=2 && sequence_time<5) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if (sequence_time == 5)
                    emit_effect(CommonEffectShockwave, static_cast<float>(position_x - 12 * signed_facing()),
                                static_cast<float>(position_y + 100.0),
                                static_cast<unsigned char>(facing), 1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                aim_short(-10,10);
                count_0=1;
                consume_spirit(200,45);
            }
            return;
        case FighterShot6B:
            resolve_stage_surface_landing_transition();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)button_held=0;
            shot_b_fan(96,130.0);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1){
                if((!button_held && sequence_time>=2 && sequence_time<5) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if (sequence_time == 5)
                    emit_effect(CommonEffectShockwave, static_cast<float>(position_x - 12 * signed_facing()),
                                static_cast<float>(position_y + 100.0),
                                static_cast<unsigned char>(facing), 1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                aim_short(-40,-20);
                count_0=1;
                consume_spirit(200,45);
            }
            return;
        case FighterShot2B:
            resolve_stage_surface_landing_transition();
            if(!input_b)button_held=0;
            if(count_0>=0){
                --count_0;
                if(!count_0 && sequence_index<4){
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(0);
                    charge_card_gauge(5);
                    float packet[3];
                    packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%30u)-15.0);
                    packet[1]=static_cast<float>(15+2*count_1);
                    packet[2]=static_cast<float>(static_cast<float>(mt19937_next_u32()&3u)+2.0);
                    spawn_offset(MarisaObjectShotB,87,67.0,packet,3);
                    count_0=4;
                    ++count_1;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterCrouch);
            if(sequence_index==3 && (!button_held || sequence_time>=30)){
                next_sequence_block();
                return;
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                count_0=1;
                consume_spirit(200,45);
                emit_effect(
                    CommonEffectShockwave, static_cast<float>(90 * signed_facing() + static_cast<double>(position_x)),
                    static_cast<float>(position_y + 70.0), static_cast<unsigned char>(facing), 1);
            }
            return;
        case FighterAirShotB:
            if(sequence_index==3)resolve_stage_surface_landing_transition();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)button_held=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<3){
                select_sequence(3);
                air_action_count=0;
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            shot_b_fan(80,115.0);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1){
                if((!button_held && sequence_time>=2 && sequence_time<=4) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if (sequence_time == 5)
                    emit_effect(CommonEffectShockwave, static_cast<float>(position_x - 25 * signed_facing()),
                                static_cast<float>(position_y + 125.0),
                                static_cast<unsigned char>(facing), 1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                velocity_x=-6.0f;
                velocity_y=6.0f;
                acceleration_y=0.5f;
                aim_short(-10,10);
                count_0=1;
                consume_spirit(200,45);
            }
            if(entry(3))set_action(FighterFall);
            return;
        case FighterAirShot2B:
            if(sequence_index==3)resolve_stage_surface_landing_transition();
            if((!sequence_index || (sequence_index==1 && sequence_time<=4)) && !input_b)button_held=0;
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<3){
                select_sequence(3);
                air_action_count=0;
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            shot_b_fan(69,87.0,10);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1){
                if((!button_held && sequence_time>=2 && sequence_time<=4) || sequence_time>15){
                    next_sequence_block();
                    return;
                }
                if (sequence_time == 5 && button_held == 1)
                    emit_effect(CommonEffectShockwave, static_cast<float>(position_x - 25 * signed_facing()),
                                static_cast<float>(position_y + 125.0),
                                static_cast<unsigned char>(facing), 1);
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                velocity_x=-6.0f;
                velocity_y=6.0f;
                acceleration_y=0.5f;
                aim_short(20,40);
                count_0=1;
                consume_spirit(200,45);
            }
            if(entry(3))set_action(FighterFall);
            return;
        case FighterDashShotB:
            resolve_stage_surface_landing_transition();
            decelerate(0.75,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer && frame_index==6){
                dispatch_character_wave_handle(1);
                float packet[3]={
                    0.0f,2.0f,1.0f
                };
                spawn_offset(MarisaObjectMeleeB,106,103.0,packet,3);
            }
            return;
        case FighterAirShot4B:
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                set_action(FighterLand);
                zero_velocity_acceleration();
                position_y=stage_surface_height_at_x(this);
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterFall);
            return;
        case FighterShotC:
            resolve_stage_surface_landing_transition();
            if(!input_c)button_held=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                aim_short(-20,20);
                dispatch_character_wave_handle(2);
                consume_spirit(200,60);
                attack_state.collision_result=th105::CollisionHitConfirm;
                charge_card_gauge(50);
                if(flag_4){
                    float packet[3]={
                        static_cast<float>(tilt_2),5.0f,1.0f
                    };
                    spawn_offset(MarisaObjectShotC,44,85.0,packet,3);
                }
                else{
                    float packet[3]={
                        static_cast<float>(tilt_2),5.0f,0.0f
                    };
                    spawn_offset(MarisaObjectShotC,44,85.0,packet,3);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1 && sequence_time>0){
                if((!button_held && sequence_time<=9) || sequence_time>=30){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==10){
                    emit_effect(
                        CommonEffectShockwave,
                        static_cast<float>(position_x - static_cast<float>(23 * signed_facing())),
                        static_cast<float>(position_y + 93.0), static_cast<unsigned char>(facing),
                        1);
                    flag_4=1;
                }
            }
            if(sequence_index==3 && sequence_time>20)next_sequence_block();
            return;
        case FighterShot6C:
            resolve_stage_surface_landing_transition();
            if(sequence_index<2 && !input_c)button_held=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                charge_card_gauge(50);
                aim_short(-10,10);
                dispatch_character_wave_handle(4);
                attack_state.collision_result=th105::CollisionHitConfirm;
                consume_spirit(200,60);
                if(flag_4==1)spawn_offset(MarisaObjectShot6C,44,85.0,0,0);
                else spawn_offset(MarisaObjectShot6C,44,85.0,0,0);
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if ((sequence_index == 1 && sequence_time > 4 &&
                 (!button_held || sequence_time > 25)) ||
                (sequence_index == 4 && sequence_time > 8))
                next_sequence_block();
            return;
        case FighterShot2C:
            resolve_stage_surface_landing_transition();
            if(sequence_index<2 && !input_c)flag_4=1;
            if(sequence_index==2 && frame_index==1 && !frame_timer){
                dispatch_character_wave_handle(7);
                float packet[3]={
                    0.0f,0.0f,0.0f
                };
                attack_state.collision_result=th105::CollisionHitConfirm;
                consume_spirit(200,60);
                charge_card_gauge(50);
                if(flag_4==1)spawn_offset(MarisaObjectShot2C,70,162.0,packet,3);
                else spawn_offset(MarisaObjectShot2C,70,162.0,packet,3);
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1 && sequence_time>4)next_sequence_block();
            return;
        case FighterAirShotC:
            if(sequence_index==5)resolve_stage_surface_landing_transition();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                select_sequence(5);
                air_action_count=0;
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(!input_c)button_held=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                consume_spirit(200,60);
                attack_state.collision_result=th105::CollisionHitConfirm;
                charge_card_gauge(50);
                aim_short(-40,40);
                dispatch_character_wave_handle(2);
                if(flag_4){
                    float packet[3]={
                        static_cast<float>(tilt_2),0.0f,1.0f
                    };
                    spawn_offset(MarisaObjectShotC,48,104.0,packet,3);
                }
                else{
                    float packet[3]={
                        static_cast<float>(tilt_2),0.0f,0.0f
                    };
                    spawn_offset(MarisaObjectShotC,48,104.0,packet,3);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(5)){
                set_action(FighterFall);
                return;
            }
            if(sequence_index==1){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.01f));
                if((!button_held && sequence_time<=9) || sequence_time>30){
                    next_sequence_block();
                    return;
                }
                if(sequence_time==10){
                    flag_4=1;
                    emit_effect(
                        CommonEffectShockwave,
                        static_cast<float>(position_x - static_cast<float>(23 * signed_facing())),
                        static_cast<float>(position_y + 107.0), static_cast<unsigned char>(facing),
                        1);
                }
            }
            if(sequence_index==3 && sequence_time>20){
                next_sequence_block();
                return;
            }
            if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            return;
        case FighterAirShot6C:
            if(sequence_index==6)resolve_stage_surface_landing_transition();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<6){
                select_sequence(6);
                air_action_count=0;
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(sequence_index<2 && !input_c)button_held=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                aim_short(-10,10);
                dispatch_character_wave_handle(4);
                attack_state.collision_result=th105::CollisionHitConfirm;
                consume_spirit(200,60);
                charge_card_gauge(50);
                if(flag_4==1){
                    float packet[3]={
                        static_cast<float>(tilt_2),2.0f,0.0f
                    };
                    spawn_offset(MarisaObjectShot6C,48,104.0,packet,3);
                }
                else{
                    float packet[3]={
                        static_cast<float>(tilt_2),2.0f,0.0f
                    };
                    spawn_offset(MarisaObjectShot6C,48,104.0,packet,3);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(6)){
                set_action(FighterFall);
                return;
            }
            if((sequence_index==1 && sequence_time>4 && (!button_held || sequence_time>25)) || (sequence_index==4 && sequence_time>8)){
                next_sequence_block();
                return;
            }
            if(sequence_index==5 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            return;
        case FighterAirShot2C:
            if(sequence_index==1)resolve_stage_surface_landing_transition();
            if(!sequence_index){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    next_sequence_block();
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                set_action(FighterFall);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                dispatch_character_wave_handle(2);
                velocity_x=-4.0f;
                velocity_y=8.0f;
                acceleration_y=0.5f;
                float packet[3]={
                    60.0f,0.0f,0.0f
                };
                attack_state.collision_result=th105::CollisionHitConfirm;
                consume_spirit(200,60);
                charge_card_gauge(50);
                spawn_offset(MarisaObjectShotC,30,30.0,packet,3);
            }
            return;
        case FighterDashShotC:
            resolve_stage_surface_landing_transition();
            decelerate(0.5,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer){
                if(frame_index==4){
                    float packet[3]={
                        0.0f,0.0f,0.0f
                    };
                    spawn_offset(MarisaObjectMeleeB,0,0.0,packet,3);
                }
                if(!frame_timer && frame_index==5){
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    carry_dash_momentum=0;
                }
            }
            return;
        case MarisaOrbiterShotB:
            resolve_stage_surface_landing_transition();
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1 && sequence_time>=2){
                next_sequence_block();
                return;
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                attack_state.collision_result=th105::CollisionHitConfirm;
                orbit_attack_ticks=40;
                orbit_command=PICK_ORBITER_TO_FIRE;
                flag_0=1;
                consume_spirit(200,60);
            }
            return;
        case MarisaOrbiterShot2B:
            resolve_stage_surface_landing_transition();
            if(advance_frame_and_dispatch())set_action(FighterCrouch);
            if(sequence_index==2 && !frame_timer && frame_index==2){
                attack_state.collision_result=th105::CollisionHitConfirm;
                orbit_attack_ticks=40;
                orbit_command=PICK_ORBITER_TO_FIRE;
                flag_0=1;
                consume_spirit(200,60);
            }
            return;
        case MarisaOrbiterAirShotB:
            if(sequence_index==3)resolve_stage_surface_landing_transition();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<3){
                select_sequence(3);
                air_action_count=0;
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(sequence_index==1 && sequence_time>=2){
                next_sequence_block();
                return;
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                attack_state.collision_result=th105::CollisionHitConfirm;
                velocity_x=-6.0f;
                velocity_y=6.0f;
                acceleration_y=0.5f;
                orbit_attack_ticks=40;
                orbit_command=PICK_ORBITER_TO_FIRE;
                flag_0=1;
                consume_spirit(200,60);
            }
            if(entry(3))set_action(FighterFall);
            return;
        case MarisaOrbiterShotC:
            resolve_stage_surface_landing_transition();
            if(sequence_index<2 && !input_c)button_held=0;
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                consume_spirit(200,120);
                orbit_attack_ticks=60;
                orbit_command=FIRE_ORBITER_BEAMS;
                attack_state.collision_result=th105::CollisionHitConfirm;
                charge_card_gauge(50);
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if((sequence_index==1 && sequence_time>16) || (sequence_index==3 && sequence_time>20))next_sequence_block();
            return;
        case MarisaOrbiterShot2C:
            resolve_stage_surface_landing_transition();
            if(advance_frame_and_dispatch())set_action(FighterCrouch);
            if(sequence_index==2 && !frame_timer && frame_index==2){
                attack_state.collision_result=th105::CollisionHitConfirm;
                orbit_attack_ticks=60;
                orbit_command=FIRE_ORBITER_BEAMS;
                flag_0=1;
                consume_spirit(200,120);
            }
            if(sequence_index==3 && sequence_time>20)next_sequence_block();
            return;
        case MarisaOrbiterAirShotC:
            if(sequence_index==5)resolve_stage_surface_landing_transition();
            velocity_y-=acceleration_y;
            if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                select_sequence(5);
                air_action_count=0;
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
            if(sequence_index==2 && frame_index==2 && !frame_timer){
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                orbit_attack_ticks=60;
                orbit_command=FIRE_ORBITER_BEAMS;
                charge_card_gauge(50);
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(5)){
                set_action(FighterFall);
                return;
            }
            if(sequence_index==1){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.01f));
                if(sequence_time>16){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==3 && sequence_time>20){
                next_sequence_block();
                return;
            }
            if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            return;
        case MarisaSkillWitchLeyLine:
            if(sequence_index==4)resolve_stage_surface_landing_transition();
            attack_state.skill_index=0;
            if(sequence_index==1){
                if(sequence_time>20){
                    set_action(MarisaSkillWitchLeyLine + 4);
                    return;
                }
                if(sequence_time%3==0){
                    float packet[3];
                    packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%60u)+180.0-30.0);
                    packet[1]=15.0f;
                    packet[2]=static_cast<float>(mt19937_next_u32()&3u);
                    spawn_offset(MarisaObjectWitchLeyLineA,-95,100.0,packet,3);
                }
                if (attack_state.collision_result != 0 &&
                    attack_state.collision_result != th105::CollisionHitConfirm &&
                    attack_state.collision_result != th105::CollisionReversalContact) {
                    next_sequence_block();
                    velocity_x=-5.0f;
                    velocity_y=10.0f;
                    acceleration_y=0.35f;
                    return;
                }
            }
            if(sequence_index==2 || sequence_index==3){
                velocity_y-=acceleration_y;
                velocity_x=static_cast<float>(static_cast<double>(0.1f)+velocity_x);
                if(velocity_x>-1.0f)velocity_x=-1.0f;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(4);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                float packet[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectWitchLeyLineB,109,84.0,packet,3);
                double y=position_y;
                if (stage_surface_height_at_x(this) == y)
                    emit_effect(
                        CommonEffectSmokeA,
                        static_cast<float>(200 * signed_facing() + static_cast<double>(position_x)),
                        position_y, static_cast<unsigned char>(facing), -1);
                velocity_x=20.0f;
                consume_spirit(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(6);
            }
            return;
        case MarisaSkillWitchLeyLine + 4:
            if(sequence_index==2)resolve_stage_surface_landing_transition();
            attack_state.skill_index=0;
            if(sequence_index==0 || sequence_index==1){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(2);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            return;
        case MarisaSkillRadialStrike:
            if(sequence_index==3)resolve_stage_surface_landing_transition();
            attack_state.skill_index=4;
            if(sequence_index==1 || sequence_index==2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(3);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                charge_card_gauge(50);
                // Four native stores at 4AA153/169/175/17C, while the request count is three.
                float packet[4]={
                    0.0f,27.5f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectRadialStrike,109,84.0,packet,3);
                emit_effect(
                    CommonEffectSmokeB,
                    static_cast<float>(200 * signed_facing() + static_cast<double>(position_x)),
                    position_y, static_cast<unsigned char>(facing), -1);
                velocity_x=-7.5f;
                velocity_y=10.0f;
                acceleration_y=0.55f;
                consume_spirit(200,120);
                dispatch_character_wave_handle(26);
            }
            return;
        case MarisaSkillRadialStrike + SkillStrong:
            if(sequence_index==3)resolve_stage_surface_landing_transition();
            attack_state.skill_index=4;
            if(sequence_index==1 || sequence_index==2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(3);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                charge_card_gauge(50);
                float packet[4]={
                    -30.0f,27.5f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectRadialStrike,109,84.0,packet,3);
                emit_effect(
                    CommonEffectSmokeB,
                    static_cast<float>(200 * signed_facing() + static_cast<double>(position_x)),
                    position_y, static_cast<unsigned char>(facing), -1);
                velocity_x=-7.5f;
                velocity_y=10.0f;
                acceleration_y=0.55f;
                consume_spirit(200,120);
                dispatch_character_wave_handle(26);
            }
            return;
        case MarisaSkillUpSweep:
            case MarisaSkillUpSweep + SkillAirborne:
            if(sequence_index==4)resolve_stage_surface_landing_transition();
            attack_state.skill_index=8;
            if(sequence_index==1 || sequence_index==2 || sequence_index==3){
                velocity_x=static_cast<float>(velocity_x-0.75);
                if(velocity_x<2.0f)velocity_x=2.0f;
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(4);
                    rotation_z=0.0f;
                }
                if(sequence_index==1){
                    unread_float_0=static_cast<float>(unread_float_0+2.0);
                    rotation_z=static_cast<float>(rotation_z-25.0);
                    if(rotation_z<-720.0f){
                        next_sequence_block();
                        rotation_z=0.0f;
                        return;
                    }
                }
                if(sequence_index==3 && sequence_time>=24){
                    set_action(FighterFall);
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                float packet[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectUpSweep,50,50.0,packet,3);
                packet[2]=1.0f;
                spawn_offset(MarisaObjectUpSweep,50,50.0,packet,3);
                velocity_x=17.5f;
                velocity_y=12.5f;
                acceleration_y=0.45f;
                consume_spirit(200,120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(6);
                center_x=0.0f;
                center_y=100.0f;
            }
            return;
        case MarisaSkillMiasmaSweep:
            if(!sequence_index || sequence_index==4)resolve_stage_surface_landing_transition();
            attack_state.skill_index=1;
            if(sequence_index==1){
                if(sequence_time>20)next_sequence_block();
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-0.75);
                decelerate(0.5,false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                next_sequence_block();
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                float packet[3]={
                    -85.0f,0.0f,1.0f
                };
                spawn_offset(MarisaObjectWitchLeyLineB,61,232.0,packet,3);
                emit_effect(CommonEffectSmokeB,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(5);
                consume_spirit(200,120);
                charge_card_gauge(50);
                velocity_x=12.5f;
                velocity_y=17.5f;
                acceleration_y=0.6f;
            }
            return;
        case MarisaSkillMiasmaSweep + SkillStrong:
            if(!sequence_index || sequence_index==4)resolve_stage_surface_landing_transition();
            attack_state.skill_index=1;
            if(sequence_index==1){
                if(sequence_time>20)next_sequence_block();
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-0.75);
                decelerate(static_cast<double>(0.4f),false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                next_sequence_block();
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                float packet[3]={
                    -85.0f,0.0f,1.0f
                };
                spawn_offset(MarisaObjectWitchLeyLineB,61,232.0,packet,3);
                emit_effect(CommonEffectSmokeB,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(5);
                consume_spirit(200,120);
                charge_card_gauge(50);
                velocity_x=15.0f;
                velocity_y=25.0f;
                acceleration_y=0.6f;
            }
            return;
        case MarisaSkillBaskySweeper:
            if(!sequence_index || sequence_index==4)resolve_stage_surface_landing_transition();
            attack_state.skill_index=5;
            if(sequence_index==1){
                if(sequence_time>20){
                    next_sequence_block();
                    velocity_y=static_cast<float>(velocity_y*0.5);
                }
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.55f));
                decelerate(0.5,false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                next_sequence_block();
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                float packet[3];
                packet[0]=-85.0f;
                packet[1]=0.0f;
                if(skill_levels[MarisaLevelBaskySweeper]>=4)packet[2]=5.0f;
                if(skill_levels[MarisaLevelBaskySweeper]<=3)packet[2]=4.0f;
                if(skill_levels[MarisaLevelBaskySweeper]<=1)packet[2]=3.0f;
                spawn_offset(MarisaObjectWitchLeyLineB,61,232.0,packet,3);
                emit_effect(CommonEffectSmokeB,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(28);
                consume_spirit(200,120);
                charge_card_gauge(50);
                velocity_x=7.0f;
                velocity_y=30.0f;
                acceleration_y=0.5f;
                attack_state.collision_result=th105::CollisionHitConfirm;
            }
            if(entry(3))attack_state.collision_result=th105::CollisionHitConfirm;
            return;
        case MarisaSkillBaskySweeper + SkillStrong:
            if(!sequence_index || sequence_index==4)resolve_stage_surface_landing_transition();
            attack_state.skill_index=5;
            if(sequence_index==1){
                if(sequence_time>30)next_sequence_block();
                if(sequence_time%3==0)rising_trail();
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.55f));
                decelerate(0.5,false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                next_sequence_block();
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                float packet[3]={
                    -85.0f,0.0f,3.0f
                };
                spawn_offset(MarisaObjectWitchLeyLineB,61,232.0,packet,3);
                emit_effect(CommonEffectSmokeB,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(28);
                consume_spirit(200,120);
                charge_card_gauge(50);
                velocity_x=25.0f;
                velocity_y=20.0f;
                acceleration_y=0.5f;
                attack_state.collision_result=th105::CollisionHitConfirm;
            }
            if(entry(3))attack_state.collision_result=th105::CollisionHitConfirm;
            return;
        case MarisaSkillStellarMissile:
            resolve_stage_surface_landing_transition();
            attack_state.skill_index=9;
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer && frame_index==5){
                float packet[3]={
                    -70.0f,30.0f,0.0f
                };
                spawn_offset(MarisaObjectStellarMissile,18,164.0,packet,3);
                emit_effect(CommonEffectSmokeB,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(30);
                consume_spirit(200,120);
                charge_card_gauge(50);
                attack_state.collision_result=th105::CollisionHitConfirm;
            }
            return;
        case MarisaSkillStellarMissile + SkillStrong:
            resolve_stage_surface_landing_transition();
            attack_state.skill_index=9;
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer && frame_index==5){
                float packet[3]={
                    -70.0f,50.0f,0.0f
                };
                spawn_offset(MarisaObjectStellarMissile,18,164.0,packet,3);
                emit_effect(CommonEffectSmokeB,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(30);
                consume_spirit(200,120);
                charge_card_gauge(50);
                attack_state.collision_result=th105::CollisionHitConfirm;
            }
            return;
        case MarisaSkillGroundStardust:
            resolve_stage_surface_landing_transition();
            attack_state.skill_index=2;
            if(sequence_index<=1 && !input_b)button_held=0;
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                set_action(FighterStand);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                charge_card_gauge(50);
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                float packet[3]={
                    4.0f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectGroundStardust,70,165.0,packet,3);
                dispatch_character_wave_handle(7);
            }
            if(sequence_index==1 && !frame_index && !button_held){
                select_sequence(0);
                frame_index=7;
            }
            return;
        case MarisaSkillGroundStardust + SkillStrong:
            resolve_stage_surface_landing_transition();
            attack_state.skill_index=2;
            if(sequence_index<=1 && !input_c)button_held=0;
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                set_action(FighterStand);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                charge_card_gauge(50);
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                float packet[3]={
                    10.0f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectGroundStardust,70,165.0,packet,3);
                dispatch_character_wave_handle(7);
            }
            if(sequence_index==1 && !frame_index && !button_held){
                select_sequence(0);
                frame_index=7;
            }
            return;
        case MarisaSkillGroundStardust + SkillAirborne:
            if(sequence_index==2)resolve_stage_surface_landing_transition();
            attack_state.skill_index=2;
            if(sequence_index<2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    zero_velocity_acceleration();
                    select_sequence(2);
                    position_y=stage_surface_height_at_x(this);
                    return;
                }
            }
            if(sequence_index<=1 && !input_b)button_held=0;
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(entry(1)){
                set_action(FighterFall);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==6){
                dispatch_character_wave_handle(7);
                velocity_x=-4.0f;
                velocity_y=8.0f;
                acceleration_y=0.5f;
                attack_state.collision_result=th105::CollisionHitConfirm;
                float packet[3]={
                    0.0f,0.0f,1.0f
                };
                spawn_offset(MarisaObjectGroundStardust,30,62.0,packet,3);
                consume_spirit(200,120);
                charge_card_gauge(50);
            }
            return;
        case MarisaSkillDevildomTorch:
            resolve_stage_surface_landing_transition();
            attack_state.skill_index=6;
            if(sequence_index<=1 && !input_b)button_held=0;
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                set_action(FighterStand);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==5){
                charge_card_gauge(50);
                consume_spirit(200,120);
                attack_state.collision_result=th105::CollisionHitConfirm;
                float packet=0.0f;
                spawn_offset(MarisaObjectDevildomTorchB,70,165.0,&packet,1);
                dispatch_character_wave_handle(7);
            }
            if(sequence_index==1 && !frame_index && !button_held){
                select_sequence(0);
                frame_index=7;
            }
            return;
        case MarisaSkillDevildomTorch + SkillAirborne:
            if(sequence_index==2)resolve_stage_surface_landing_transition();
            attack_state.skill_index=2;
            if(sequence_index<2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    zero_velocity_acceleration();
                    select_sequence(2);
                    position_y=stage_surface_height_at_x(this);
                    return;
                }
            }
            if(sequence_index<=1 && !input_b)button_held=0;
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(entry(1)){
                set_action(FighterFall);
                return;
            }
            if(!sequence_index){
                if(!frame_timer && frame_index==8 && button_held==1){
                    next_sequence_block();
                    return;
                }
                if(!frame_timer && frame_index==6){
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(7);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    spawn_offset(MarisaObjectDevildomTorchA,30,62.0,0,0);
                    consume_spirit(200,120);
                    charge_card_gauge(50);
                }
            }
            return;
        case FighterSkillSlot3First + 10:
            resolve_stage_surface_landing_transition();
            attack_state.skill_index=10;
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(!frame_timer && frame_index==5){
                float packet[3];
                packet[0]=-90.0f;
                packet[1]=20.0f;
                packet[2]=static_cast<float>(static_cast<unsigned>(selector_random_roll(6)));
                spawn_offset(MarisaObjectUnlistedSkillSlot3,53,124.0,packet,3);
            }
            return;
        case FighterSkillSlot3First + 11:
            resolve_stage_surface_landing_transition();
            attack_state.skill_index=10;
            if(advance_frame_and_dispatch())set_action(FighterFall);
            if(!frame_timer && frame_index==5){
                float packet[3];
                packet[0]=180.0f;
                packet[1]=20.0f;
                packet[2]=static_cast<float>(static_cast<unsigned>(selector_random_roll(6)));
                spawn_offset(MarisaObjectUnlistedSkillSlot3,53,124.0,packet,3);
            }
            return;
        case MarisaSkillMeteonicDebris:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=3;
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_b))button_held=0;
                meteonic_debris_burst(false,false);
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!button_held){
                            next_sequence_block();
                            return;
                        }
                        if (sequence_time == 10)
                            emit_effect(CommonEffectShockwave,
                                        static_cast<float>(
                                            position_x - static_cast<float>(23 * signed_facing())),
                                        static_cast<float>(position_y + (95.0)),
                                        static_cast<unsigned char>(facing), 1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectMeteonicDebris,-24,95.0,packet,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    count_0=1;
                    consume_spirit(200,120);
                    charge_card_gauge(50);
                }
                if(sequence_index==3 && ((sequence_time>10 && !button_held) || sequence_time>25)){
                    next_sequence_block();
                    return;
                }
            }
            return;
        case MarisaSkillMeteonicDebris + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=3;
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_c))button_held=0;
                meteonic_debris_burst(false,true);
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!button_held){
                            next_sequence_block();
                            return;
                        }
                        if (sequence_time == 10)
                            emit_effect(CommonEffectShockwave,
                                        static_cast<float>(
                                            position_x - static_cast<float>(23 * signed_facing())),
                                        static_cast<float>(position_y + (95.0)),
                                        static_cast<unsigned char>(facing), 1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectMeteonicDebris,-24,95.0,packet,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    count_0=1;
                    consume_spirit(200,120);
                }
                if(sequence_index==3 && ((sequence_time>10 && !button_held) || sequence_time>25)){
                    next_sequence_block();
                    return;
                }
            }
            return;
        case MarisaSkillMeteonicDebris + SkillAirborne:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=3;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                        select_sequence(5);
                        air_action_count=0;
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_b))button_held=0;
                meteonic_debris_burst(true,true);
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(5)){
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!button_held){
                            next_sequence_block();
                            return;
                        }
                        if (sequence_time == 10)
                            emit_effect(CommonEffectShockwave,
                                        static_cast<float>(
                                            position_x - static_cast<float>(23 * signed_facing())),
                                        static_cast<float>(position_y + (107.0)),
                                        static_cast<unsigned char>(facing), 1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectMeteonicDebris,-23,107.0,packet,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    count_0=1;
                    consume_spirit(200,120);
                }
                if(sequence_index==3 && ((sequence_time>10 && !button_held) || sequence_time>25)){
                    next_sequence_block();
                }
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case MarisaSkillMeteonicDebris + SkillAirborneStrong:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=3;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                        select_sequence(5);
                        air_action_count=0;
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                if((!sequence_index || (sequence_index==1 && sequence_time<=9)) && !(input_c))button_held=0;
                meteonic_debris_burst(true,true);
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(5)){
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1){
                    if(sequence_time>=4 && sequence_time<=10){
                        if(!button_held){
                            next_sequence_block();
                            return;
                        }
                        if (sequence_time == 10)
                            emit_effect(CommonEffectShockwave,
                                        static_cast<float>(
                                            position_x - static_cast<float>(23 * signed_facing())),
                                        static_cast<float>(position_y + (107.0)),
                                        static_cast<unsigned char>(facing), 1);
                    }
                    if(sequence_time>=25){
                        next_sequence_block();
                        return;
                    }
                }
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectMeteonicDebris,-23,107.0,packet,3);
                }
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    count_0=1;
                    consume_spirit(200,120);
                }
                if(sequence_index==3 && ((sequence_time>10 && !button_held) || sequence_time>25)){
                    next_sequence_block();
                }
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case MarisaSkillNarrowSpark:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=7;
                if(sequence_index<2 && !(input_b))button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    {
                        charge_card_gauge(50);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        dispatch_character_wave_handle(29);
                    }
                    aim_short(-10,10);
                    dispatch_character_wave_handle(4);
                    consume_spirit(200,60);
                    float packet[3];
                    packet[0]=0.0f;
                    packet[1]=0.0f;
                    if(skill_levels[MarisaLevelNarrowSpark]<=3)packet[2]=0.0f;
                    else packet[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(85.0);
                    if (flag_4 == 1)
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((44) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                    else
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((44) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectNarrowSpark,-24,95.0,packet,3);
                }
                if(sequence_index==1 && sequence_time>10 && (!button_held || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
            }
            return;
        case MarisaSkillNarrowSpark + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=7;
                if(sequence_index<2 && !(input_c))button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    {
                        charge_card_gauge(50);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                        dispatch_character_wave_handle(29);
                    }
                    aim_short(-10,10);
                    dispatch_character_wave_handle(4);
                    consume_spirit(200,60);
                    float packet[3];
                    packet[0]=0.0f;
                    packet[1]=0.0f;
                    if(skill_levels[MarisaLevelNarrowSpark]<=3)packet[2]=0.0f;
                    else packet[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(85.0);
                    if (flag_4 == 1)
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((44) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                    else
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((44) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectNarrowSpark,-24,95.0,packet,3);
                }
                if(sequence_index==1 && sequence_time>10 && (!button_held || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
            }
            return;
        case MarisaSkillNarrowSpark + SkillAirborne:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=7;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                        select_sequence(5);
                        air_action_count=0;
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                if(sequence_index<2 && !(input_b))button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    aim_short(-10,10);
                    {
                        dispatch_character_wave_handle(29);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                    }
                    consume_spirit(200,60);
                    charge_card_gauge(50);
                    float packet[3];
                    packet[0]=0.0f;
                    packet[1]=0.0f;
                    if(skill_levels[MarisaLevelNarrowSpark]<=3)packet[2]=0.0f;
                    else packet[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(104.0);
                    if (flag_4 == 1)
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((48) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                    else
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((48) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectNarrowSpark,-48,104.0,packet,3);
                }
                if(entry(5)){
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1 && sequence_time>10 && (!button_held || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case MarisaSkillNarrowSpark + SkillAirborneStrong:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=7;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                        select_sequence(5);
                        air_action_count=0;
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                if(sequence_index<2 && !(input_c))button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    aim_short(-10,10);
                    {
                        dispatch_character_wave_handle(29);
                        attack_state.collision_result=th105::CollisionHitConfirm;
                    }
                    consume_spirit(200,60);
                    charge_card_gauge(50);
                    float packet[3];
                    packet[0]=0.0f;
                    packet[1]=0.0f;
                    if(skill_levels[MarisaLevelNarrowSpark]<=3)packet[2]=0.0f;
                    else packet[2]=6.0f;
                    // Native 4AD134..4AD1D7 captures direction/Y before either request.
                    int direction=static_cast<unsigned char>(facing);
                    double y=position_y+(104.0);
                    if (flag_4 == 1)
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((48) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                    else
                        spawn_owned_object_via_manager(
                            MarisaObjectNarrowSpark,
                            static_cast<float>((48) * static_cast<signed char>(direction) +
                                               position_x),
                            y, direction, 1, packet, 3);
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(1)){
                    float packet[3]={
                        0.0f,0.0f,4.0f
                    };
                    spawn_offset(MarisaObjectNarrowSpark,-48,104.0,packet,3);
                }
                if(entry(5)){
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1 && sequence_time>10 && (!button_held || sequence_time>25))next_sequence_block();
                if(sequence_index==3 && sequence_time>40)next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case MarisaSkillGreenSpread:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=11;
                if(sequence_index<2 && !input_c)button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(34);
                    consume_spirit(200,60);
                    float packet[3]={
                        30.0f,0.0f,4.0f
                    };
                    if(flag_4==1){
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(10))next_sequence_block();
            }
            return;
        case MarisaSkillGreenSpread + SkillStrong:
            {
                resolve_stage_surface_landing_transition();
                attack_state.skill_index=11;
                if(sequence_index<2 && !input_c)button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(34);
                    consume_spirit(200,60);
                    float packet[3]={
                        45.0f,0.0f,4.0f
                    };
                    if(flag_4==1){
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(20))next_sequence_block();
            }
            return;
        case MarisaSkillGreenSpread + SkillAirborne:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=11;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                        select_sequence(5);
                        air_action_count=0;
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                if(sequence_index<2 && !input_c)button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(34);
                    consume_spirit(200,60);
                    float packet[3]={
                        30.0f,0.0f,4.0f
                    };
                    if(flag_4==1){
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-10.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(5)){
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(10))next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case MarisaSkillGreenSpread + SkillAirborneStrong:
            {
                if(sequence_index==5)resolve_stage_surface_landing_transition();
                attack_state.skill_index=11;
                {
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index<5){
                        select_sequence(5);
                        air_action_count=0;
                        position_y=stage_surface_height_at_x(this);
                        zero_velocity_acceleration();
                        return;
                    }
                }
                if(sequence_index<2 && !input_c)button_held=0;
                if(sequence_index==2 && frame_index==2 && !frame_timer){
                    charge_card_gauge(50);
                    attack_state.collision_result=th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(34);
                    consume_spirit(200,60);
                    float packet[3]={
                        45.0f,0.0f,4.0f
                    };
                    if(flag_4==1){
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                    else {
                        spawn_offset(MarisaObjectGreenSpread,44,85.0,packet,3);
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(n*5.0+20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                        {
                            float n=0.0f;
                            do{
                                packet[1]=static_cast<float>(-n*5.0-20.0);
                                if(skill_levels[MarisaLevelGreenSpread]<=3)packet[2]=0.0f;
                                else packet[2]=6.0f;
                                spawn_offset(MarisaObjectGreenSpread,48,104.0,packet,3);
                                n=static_cast<float>(n+1.0);
                            }
                            while(n<3.0f);
                        }
                    }
                }
                if(advance_frame_and_dispatch())set_action(FighterStand);
                if(entry(5)){
                    set_action(FighterFall);
                    return;
                }
                if(sequence_index==1 && sequence_time>2)next_sequence_block();
                if(sequence_index==3 && sequence_time>(20))next_sequence_block();
                if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.6f;
            }
            return;
        case FighterSkillActionLast:
            if(count_0>0 && frame_index<7 && count_0<12){
                random_2=static_cast<short>(mt19937_next_u32()%35u);
                float packet[3];
                packet[0]=static_cast<float>(-20-random_2);
                packet[1]=static_cast<float>(static_cast<short>(static_cast<short>(mt19937_next_u32()%5u)+10));
                packet[2]=0.0f;
                spawn_owned_object_via_manager(
                    MarisaObjectUnlistedSkill,
                    static_cast<float>((count_0 + 1) * signed_facing() * 20 +
                                       static_cast<double>(position_x)),
                    position_y, static_cast<unsigned char>(facing), 1,
                    packet, 3);
                packet[0]=static_cast<float>(mt19937_next_u32()%360u);
                packet[1]=0.0f;
                packet[2]=1.0f;
                spawn_owned_object_via_manager(
                    MarisaObjectShotC,
                    static_cast<float>((count_0 + 1) * signed_facing() * 20 +
                                       static_cast<double>(position_x)),
                    position_y, static_cast<unsigned char>(facing), 1,
                    packet, 3);
                if(count_0==1){
                    dispatch_character_wave_handle(0);
                    consume_spirit(200,120);
                }
                ++count_0;
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer && frame_index==5)count_0=1;
            return;
        case MarisaSpellMasterSpark:
            resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index==1){
                if(sequence_time>60){
                    next_sequence_block();
                    return;
                }
                if (sequence_time % 10 == 0)
                    emit_effect(
                        CommonEffectSmokeB,
                        static_cast<float>(position_x - static_cast<float>(100 * signed_facing())),
                        position_y, static_cast<unsigned char>(facing), -1);
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && frame_index==2 && !frame_timer)spell_flash(-23,94.0,3);
            if(entry(1)){
                spawn_offset(MarisaObjectSparkCharge,-80,130.0,0,0);
                dispatch_character_wave_handle(10);
                float packet[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectMasterSpark,25,87.0,packet,3);
                packet[2]=2.0f;
                spawn_offset(MarisaObjectMasterSpark,25,87.0,packet,3);
                packet[2]=4.0f;
                spawn_offset(MarisaObjectMasterSpark,25,87.0,packet,3);
            }
            return;
        case FighterSpellActionFirst + 1:
            resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index==1){
                if(sequence_time>90){
                    next_sequence_block();
                    return;
                }
                if (sequence_time % 10 == 0)
                    emit_effect(
                        CommonEffectSmokeB,
                        static_cast<float>(position_x - static_cast<float>(100 * signed_facing())),
                        position_y, static_cast<unsigned char>(facing), -1);
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && frame_index==2 && !frame_timer)spell_flash(-23,94.0,3);
            if(entry(1)){
                spawn_offset(MarisaObjectSparkCharge,-80,130.0,0,0);
                dispatch_character_wave_handle(10);
                float packet[3]={
                    0.0f,2.0f,0.0f
                };
                spawn_offset(MarisaObjectUnlistedSpell201,25,87.0,packet,3);
                packet[1]=-2.0f;
                spawn_offset(MarisaObjectUnlistedSpell201,25,87.0,packet,3);
                packet[1]=0.0f;
                packet[2]=2.0f;
                spawn_offset(MarisaObjectUnlistedSpell201,25,87.0,packet,3);
            }
            return;
        case MarisaSpellFinalSpark:
            resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index==1){
                if(sequence_time%10==0 && sequence_time<=90){
                    float packet[3]={
                        0.0f,0.0f,5.0f
                    };
                    spawn_offset(MarisaObjectFinalSpark,25,150.0,packet,3);
                    emit_effect(
                        CommonEffectSmokeB,
                        static_cast<float>(position_x - static_cast<float>(100 * signed_facing())),
                        position_y, static_cast<unsigned char>(facing), -1);
                }
                if(sequence_time>120){
                    next_sequence_block();
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(18,83.0,5);
            if(entry(1)){
                spawn_offset(MarisaObjectSparkCharge,-80,130.0,0,0);
                dispatch_character_wave_handle(11);
                float packet[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectFinalSpark,25,150.0,packet,3);
                packet[2]=2.0f;
                spawn_offset(MarisaObjectFinalSpark,25,150.0,packet,3);
                packet[2]=4.0f;
                spawn_offset(MarisaObjectFinalSpark,25,150.0,packet,3);
            }
            return;
        case MarisaSpellDragonMeteor:
            if(sequence_index==6)resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index==1)velocity_y-=acceleration_y;
            if(sequence_index==3){
                if(sequence_time%10==0 && sequence_time<=90){
                    float packet[3]={
                        aim_0,0.0f,5.0f
                    };
                    spawn_offset(MarisaObjectDragonMeteor,30,53.0,packet,3);
                }
                if (signed_facing() * input_horizontal > 0 || input_vertical < 0)
                    aim_0 = static_cast<float>(aim_0 - static_cast<double>(0.2f));
                if (signed_facing() * input_horizontal < 0 || input_vertical > 0)
                    aim_0 = static_cast<float>(aim_0 + static_cast<double>(0.2f));
                velocity_x=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-aim_0))*3.0);
                velocity_y=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-aim_0))*3.0);
                if(sequence_time>120){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==4 || sequence_index==5){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    select_sequence(6);
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(18,83.0,5);
            if(sequence_index==1 && !frame_timer){
                if(!frame_index){
                    velocity_x=-4.0f;
                    velocity_y=23.0f;
                    acceleration_y=0.6f;
                }
                if(!frame_timer && frame_index==9){
                    velocity_x=static_cast<float>(velocity_x*static_cast<double>(0.2f));
                    velocity_y=static_cast<float>(static_cast<double>(0.2f)*velocity_y);
                    acceleration_y=0.0f;
                    zero_velocity_acceleration();
                }
            }
            if(sequence_index==2 && !frame_timer && frame_index==2){
                dispatch_character_wave_handle(11);
                float packet[3];
                aim_0=60.0f;
                packet[0]=aim_0;
                packet[1]=0.0f;
                packet[2]=0.0f;
                spawn_offset(MarisaObjectDragonMeteor,30,53.0,packet,3);
                packet[2]=2.0f;
                spawn_offset(MarisaObjectDragonMeteor,30,53.0,packet,3);
                packet[2]=4.0f;
                spawn_offset(MarisaObjectDragonMeteor,30,53.0,packet,3);
            }
            if(sequence_index==4 && !frame_timer && frame_index==1)acceleration_y=0.5f;
            return;
        case FighterSpellActionFirst + 4:
            resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index==1 && sequence_time>120){
                next_sequence_block();
                return;
            }
            if(entry(1)){
                dispatch_character_wave_handle(10);
                float packet=0.0f;
                spawn_offset(MarisaObjectDragonMeteor,-25,150.0,&packet,1);
                packet=90.0f;
                spawn_offset(MarisaObjectDragonMeteor,-25,150.0,&packet,1);
                packet=180.0f;
                spawn_offset(MarisaObjectDragonMeteor,-25,150.0,&packet,1);
                packet=270.0f;
                spawn_offset(MarisaObjectDragonMeteor,-25,150.0,&packet,1);
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(-2,120.0,3);
            return;
        case MarisaSpellStardustReverie:
            if(sequence_index==4)resolve_stage_surface_landing_transition();
            if(sequence_index<2)publish_texture_state(5,2);
            if(attack_state.collision_result==th105::CollisionHitConfirm && !flag_1){
                flag_1=1;
                dispatch_character_wave_handle(14);
            }
            if(sequence_index==1){
                if ((classify_fighter_x_boundary() != 0 &&
                     attack_state.collision_result != th105::CollisionHitConfirm &&
                     ((facing == 1 && position_x > 640.0f) ||
                      (facing == -1 && position_x < 640.0f))) ||
                    (!attack_state.remaining_hits &&
                     attack_state.collision_result == th105::CollisionGuardContact)) {
                    next_sequence_block();
                    velocity_x=-2.5f;
                    velocity_y=15.0f;
                    acceleration_y=0.5f;
                }
                float packet[3];
                packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%60u)-30.0);
                packet[1]=static_cast<float>(mt19937_next_u32()%10u+15u);
                packet[2]=2.0f;
                spawn_owned_object_via_manager(
                    MarisaObjectWitchLeyLineA, static_cast<float>(position_x - static_cast<float>(90 * signed_facing())),
                    static_cast<float>(position_y + 95.0), static_cast<unsigned char>(-facing), 1,
                    packet, 3);
            }
            if(sequence_index==2 || sequence_index==3){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    select_sequence(4);
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer && frame_index==2){
                pending_time_stop=40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                dispatch_indexed_sequence_window(0,2,60);
                advance_secondary_event_effect_cycle();
                emit_effect(CommonEffectSpellCall, static_cast<float>(position_x - 0.0),
                            static_cast<float>(position_y + 70.0),
                            static_cast<unsigned char>(facing), 1);
            }
            if(entry(1)){
                attack_state.remaining_hits=20;
                velocity_x=30.0f;
                dispatch_character_wave_handle(13);
                float packet[3]={
                    0.0f,0.0f,0.0f
                };
                spawn_offset(MarisaObjectStardustReverie,0,0.0,packet,3);
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)))
                    emit_effect(CommonEffectSmokeB, position_x, 0.0f, static_cast<unsigned char>(facing), 1);
            }
            if(sequence_index==1 && !frame_timer){
                if(attack_state.collision_result!=0){
                    attack_state.collision_result=0;
                    velocity_x=10.0f;
                }
                else{
                    attack_state.collision_result=0;
                    velocity_x=25.0f;
                }
            }
            return;
        case MarisaSpellEscapeVelocity:
            if(!sequence_index || sequence_index==4)resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index==1){
                if(sequence_time>40)next_sequence_block();
                if(sequence_time%3==0){
                    float packet[3];
                    packet[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%60u)+95.0-30.0);
                    packet[1]=15.0f;
                    packet[2]=static_cast<float>(mt19937_next_u32()&3u);
                    spawn_offset(MarisaObjectWitchLeyLineA,40,51.0,packet,3);
                }
                if(attack_state.collision_result){
                    ++count_0;
                    if(count_0>3){
                        count_0=0;
                        attack_state.collision_result=0;
                    }
                }
            }
            if(sequence_index>0 && sequence_index<4){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.85f));
                decelerate(static_cast<double>(0.35f),false);
            }
            if(sequence_index==3 && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                next_sequence_block();
                position_y=stage_surface_height_at_x(this);
                zero_velocity_acceleration();
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer && frame_index==3){
                pending_time_stop=40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                dispatch_indexed_sequence_window(0,3,60);
                advance_secondary_event_effect_cycle();
                emit_effect(
                    CommonEffectSpellCall, static_cast<float>(66 * signed_facing() + static_cast<double>(position_x)),
                    static_cast<float>(position_y + 81.0), static_cast<unsigned char>(facing), 1);
            }
            if(entry(1)){
                float packet[3]={
                    -80.0f,0.0f,2.0f
                };
                spawn_offset(MarisaObjectWitchLeyLineB,61,232.0,packet,3);
                emit_effect(CommonEffectSmokeB,position_x,position_y,static_cast<unsigned char>(facing),-1);
                dispatch_character_wave_handle(15);
                velocity_x=15.0f;
                velocity_y=32.5f;
                acceleration_y=0.6f;
            }
            return;
        case MarisaSpellBlazingStar:
            if(sequence_index==4)resolve_stage_surface_landing_transition();
            if(sequence_index<3)publish_texture_state(5,2);
            if(sequence_index==1 && sequence_time>60){
                next_sequence_block();
                dispatch_character_wave_handle(16);
                float packet[3]={
                    0.0f,0.0f,3.0f
                };
                spawn_offset(MarisaObjectBlazingStar,-200,275.0,packet,3);
                packet[2]=4.0f;
                spawn_offset(MarisaObjectBlazingStar,-200,275.0,packet,3);
            }
            if(sequence_index==2 && flag_0==1){
                next_sequence_block();
                zero_velocity_acceleration();
                acceleration_y=0.5f;
                position_y=1600.0f;
            }
            if(sequence_index==3){
                velocity_y=static_cast<float>(velocity_y-0.5);
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    next_sequence_block();
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(1)){
                float packet[3]={
                    0.0f,0.0f,1.0f
                };
                spawn_offset(MarisaObjectBlazingStar,0,0.0,packet,3);
                pending_time_stop=40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                dispatch_indexed_sequence_window(0,5,60);
                advance_secondary_event_effect_cycle();
                emit_effect(
                    CommonEffectSpellCall, static_cast<float>(66 * signed_facing() + static_cast<double>(position_x)),
                    static_cast<float>(position_y + 81.0), static_cast<unsigned char>(facing), 1);
                velocity_x=-30.0f;
            }
            return;
        case MarisaSpellMeteonicShower:
            resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index<5 && count_0>0){
                if(sequence_index<=3 && count_0%4==1){
                    dispatch_character_wave_handle(19);
                    float packet[4];
                    packet[0]=static_cast<float>(static_cast<double>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))))-20.0);
                    packet[1]=10.0f;
                    packet[2]=static_cast<float>(static_cast<unsigned>(selector_random_roll(4)));
                    packet[3]=0.0f;
                    spawn_offset(MarisaObjectMeteonicShower,25,87.0,packet,4);
                }
                ++count_0;
            }
            if(sequence_index==1 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(sequence_index==3 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(5)){
                set_action(FighterStand);
                return;
            }
            if(entry(1))spell_flash(-23,94.0,1);
            if(entry(6))spell_flash(-25,106.0,1);
            if(sequence_index==2 && frame_index==2 && !frame_timer)count_0=1;
            if(sequence_index==7 && frame_index==2 && !frame_timer)count_0=1;
            return;
        case MarisaSpellMeteonicShower + SpellAirborne:
            if(sequence_index==5)resolve_stage_surface_landing_transition();
            else publish_texture_state(5,2);
            if(count_0>0){
                if(sequence_index<=3 && count_0%4==1){
                    dispatch_character_wave_handle(19);
                    float packet[4];
                    packet[0]=static_cast<float>(static_cast<double>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))))-20.0);
                    packet[1]=10.0f;
                    packet[2]=static_cast<float>(static_cast<unsigned>(selector_random_roll(4)));
                    packet[3]=0.0f;
                    spawn_offset(MarisaObjectMeteonicShower,25,107.0,packet,4);
                }
                ++count_0;
            }
            if(sequence_index==1 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(sequence_index==3 && sequence_time>40){
                next_sequence_block();
                return;
            }
            if(sequence_index==4){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    select_sequence(5);
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(5)){
                set_action(FighterFall);
                return;
            }
            if(entry(1))spell_flash(-23,106.0,1);
            if(sequence_index==2 && frame_index==2 && !frame_timer)count_0=1;
            if(sequence_index==4 && !frame_timer && frame_index==5)acceleration_y=0.3f;
            return;
        case MarisaSpellLuminousStrike:
            if(sequence_index==3)resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(sequence_index==1 || sequence_index==2){
                velocity_y-=acceleration_y;
                velocity_x=static_cast<float>(velocity_x+0.75);
                if(velocity_x>-1.0f)velocity_x=-1.0f;
                if(velocity_x>0.0f)velocity_x=0.0f;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(3);
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer && frame_index==9)spell_flash(-23,94.0,2);
            if(entry(1)){
                dispatch_character_wave_handle(20);
                float packet[4]={
                    0.0f,25.0f,0.0f,0.0f
                };
                velocity_x=-25.0f;
                velocity_y=10.0f;
                acceleration_y=0.5f;
                spawn_offset(MarisaObjectLuminousStrike,73,95.0,packet,4);
                emit_effect(
                    CommonEffectSmokeB,
                    static_cast<float>(200 * signed_facing() + static_cast<double>(position_x)),
                    position_y, static_cast<unsigned char>(facing), -1);
            }
            return;
        case FighterSpellActionFirst + 10:
            resolve_stage_surface_landing_transition();
            if(sequence_index==1){
                float packet[4]={
                    static_cast<float>((15*count_1+count_0)*6),10.0f,static_cast<float>(count_1%4),0.0f
                };
                spawn_offset(MarisaObjectUnlistedSpell210,28,185.0,packet,4);
                ++count_1;
                ++count_0;
                if(sequence_index==1 && sequence_time>60){
                    next_sequence_block();
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(5)){
                set_action(FighterStand);
                return;
            }
            if(!sequence_index && frame_index==2 && !frame_timer){
                pending_time_stop=40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, static_cast<float>(position_x - 20 * signed_facing()),
                            static_cast<float>(position_y + 80.0),
                            static_cast<unsigned char>(facing), 1);
                dispatch_indexed_sequence_window(0,1,60);
            }
            if(entry(6))spell_flash(-25,106.0,4);
            if(!sequence_index && frame_index==5 && !frame_timer){
                count_0=1;
                float packet[4]={
                    0.0f,0.0f,4.0f,0.0f
                };
                spawn_offset(MarisaObjectUnlistedSpell210,28,185.0,packet,4);
                packet[2]=5.0f;
                packet[3]=0.0f;
                spawn_offset(MarisaObjectUnlistedSpell210,28,185.0,packet,4);
            }
            if(sequence_index==7 && frame_index==2 && !frame_timer)count_0=1;
            return;
        case FighterSpellActionFirst + 12:
            resolve_stage_surface_landing_transition();
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index){
                if(!frame_timer && frame_index==5){
                    float packet[4]={
                        0.0f,0.0f,0.0f,0.0f
                    };
                    spawn_offset(MarisaObjectUnlistedSpell212,70,165.0,packet,4);
                    dispatch_character_wave_handle(7);
                }
                if(!sequence_index && frame_index==3 && !frame_timer){
                    pending_time_stop=40;
                    dispatch_indexed_event_member(SystemSoundSpellDeclare);
                    emit_effect(CommonEffectSpellCall, static_cast<float>(position_x - 22 * signed_facing()),
                                static_cast<float>(position_y + 104.0),
                                static_cast<unsigned char>(facing), 1);
                    dispatch_indexed_sequence_window(0,1,60);
                }
            }
            return;
        case FighterSpellActionFirst + 13:
            if(sequence_index==2)resolve_stage_surface_landing_transition();
            if(sequence_index<2){
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    zero_velocity_acceleration();
                    select_sequence(2);
                    position_y=stage_surface_height_at_x(this);
                    return;
                }
            }
            if(sequence_index==1 && sequence_time>20){
                set_action(FighterFall);
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer){
                if(frame_index==3){
                    velocity_x=0.0f;
                    velocity_y=0.0f;
                    acceleration_y=0.0f;
                    spell_flash(-46,150.0,1);
                }
                if(!frame_timer && frame_index==6){
                    dispatch_character_wave_handle(7);
                    velocity_x=-4.0f;
                    velocity_y=8.0f;
                    acceleration_y=0.5f;
                    float packet[4]={
                        0.0f,0.0f,1.0f,0.0f
                    };
                    spawn_offset(MarisaObjectUnlistedSpell212,30,62.0,packet,4);
                }
            }
            return;
        case SUMMON_ORBITERS:
            resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            {
                if(!sequence_index && !frame_timer && frame_index==7){
                    dispatch_character_wave_handle(24);
                    orbit_lifetime_ticks=600;
                    orbit_command=ORBIT_IDLE;
                    float packet[3];
                    float n=0.0f;
                    do{
                        packet[0]=static_cast<float>(90.0*n);
                        packet[1]=0.0f;
                        packet[2]=static_cast<float>(n+0.0);
                        spawn_owned_object_via_manager(ORBITER_OBJECT, position_x,
                                                       static_cast<float>(position_y + 100.0),
                                                       static_cast<unsigned char>(facing), -1,
                                                       packet, 3);
                        n=static_cast<float>(n+1.0);
                    }
                    while(n<4.0f);
                    for(int angle=0;angle<360;angle+=45){
                        packet[0] = static_cast<float>(
                            static_cast<double>(angle) + 30.0 +
                            static_cast<double>(static_cast<float>(
                                static_cast<unsigned>(selector_random_roll(40)))));
                        packet[1]=13.0f;
                        packet[2]=2.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                            spawn_owned_object_via_manager(MarisaObjectMeleeB, position_x, position_y, facing, 1,
                                                           packet,
                                                           3);
                        else spawn_owned_object_via_manager(MarisaObjectMeleeB,position_x,position_y,facing,-1,packet,3);
                    }
                }
                if(!sequence_index && frame_index==3 && !frame_timer)spell_flash(-36,83.0,2);
            }
            return;
        case MarisaSpellFruitfulMasterSpark:
            resolve_stage_surface_landing_transition();
            publish_texture_state(5,2);
            if ((sequence_index == 1 && sequence_time >= 45) ||
                (sequence_index == 4 && sequence_time >= 90) ||
                (sequence_index == 5 && sequence_time >= 40)) {
                next_sequence_block();
                return;
            }
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(entry(4))spawn_offset(MarisaObjectSparkCharge,-80,130.0,0,0);
            if(!sequence_index && !frame_timer){
                if(frame_index==3)spell_flash(-16,100.0,5);
                if(!frame_timer && frame_index==5){
                    float packet[3]={
                        0.0f,0.0f,11.0f
                    };
                    spawn_offset(MarisaObjectFruitfulMasterSpark,100,105.0,packet,3);
                    dispatch_character_wave_handle(10);
                    ++count_1;
                }
            }
            return;
        case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
            resolve_stage_surface_landing_transition();
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!sequence_index && !frame_timer && frame_index==4){
                dispatch_indexed_event_member(SystemSoundSpiritualStrike);
                emit_effect(CommonEffectSpiritualStrikeRing, position_x,
                            static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1);
                emit_effect(CommonEffectSpiritualStrikeRing, position_x,
                            static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1);
                emit_effect(CommonEffectSpiritualStrikeRing, position_x,
                            static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1);
                emit_effect(CommonEffectSpiritualStrikeAura, position_x,
                            static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), -1);
                emit_effect(CommonEffectSpiritualStrikeBanner,position_x,position_y,static_cast<unsigned char>(facing),-1);
            }
            return;
        case FIGHTER_USE_GUARD_REVERSAL_CARD:
            resolve_stage_surface_landing_transition();
            if(frame_index>5)decelerate(3.0,false);
            if(advance_frame_and_dispatch())set_action(FighterStand);
            if(!frame_timer){
                if(frame_index==4){
                    velocity_x=15.0f;
                    float packet[3]={
                        0.0f,0.0f,0.0f
                    };
                    spawn_offset(MarisaObjectMeleeB,0,0.0,packet,3);
                }
                if(!frame_timer && frame_index==5){
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    carry_dash_momentum=0;
                }
            }
            return;
        case FighterStoryDashForward:
            resolve_stage_surface_landing_transition();
            if(velocity_x>12.0f){
                velocity_x=static_cast<float>(velocity_x-0.5);
                if(velocity_x<12.0f)velocity_x=12.0f;
            }
            if(advance_frame_and_dispatch()){
                set_action(FighterStoryIdle);
                return;
            }
            if(!sequence_index && !frame_timer && frame_index==3){
                velocity_x=15.0f;
                dash_effects(false,80.0,true);
            }
            if(sequence_index==1){
                if(sequence_time%5==0)dash_dust(false);
                if(sequence_time>30){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==2)decelerate(0.5,false);
            return;
        case FighterStoryDashBack:
            if(!sequence_index || sequence_index==2)resolve_stage_surface_landing_transition();
            if(sequence_index==2){
                velocity_x=static_cast<float>(velocity_x+2.0);
                if(velocity_x>0.0f)velocity_x=0.0f;
            }
            if(!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))){
                if(sequence_time%5==0)dash_dust(true);
                // 4B256B narrows velocity before the QWORD prediction at 4B257F.
                velocity_y=static_cast<float>(velocity_y-0.5);
                double predicted=static_cast<double>(velocity_y)+position_y;
                if(stage_surface_height_at_x(this)>=predicted && velocity_y<0.0f){
                    velocity_y=0.0f;
                    position_y=stage_surface_height_at_x(this);
                    select_sequence(2);
                    return;
                }
            }
            if(advance_frame_and_dispatch()){
                set_action(FighterStoryIdle);
                return;
            }
            if(entry(1)){
                velocity_x=-14.0f;
                velocity_y=4.0f;
                dash_effects(true,80.0,false);
            }
            return;
        case MarisaPolarisUniquePatternA:
            resolve_stage_surface_landing_transition();
            if(advance_frame_and_dispatch())set_action(FighterStoryIdle);
            if(!sequence_index && !frame_timer && frame_index==5)aimed_story_polaris_unique(94,102.0);
            if(sequence_index==1 && sequence_time>60)next_sequence_block();
            return;
        case MarisaPolarisUniquePatternB:
            if(!sequence_index)resolve_stage_surface_landing_transition();
            else{
                velocity_y-=acceleration_y;
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    zero_velocity_acceleration();
                    position_y=stage_surface_height_at_x(this);
                    set_action(FighterStoryLand);
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStoryIdle);
            if(entry(1)){
                velocity_y=14.0f;
                velocity_x=static_cast<float>(static_cast<double>(static_cast<float>(static_cast<unsigned>(selector_random_roll(10))))-5.0);
                acceleration_y=0.3f;
            }
            if(sequence_index==1 && !frame_timer && frame_index==7){
                aimed_story_polaris_unique(72,88.0);
                velocity_x=-10.0f;
                velocity_y=5.0f;
                acceleration_y=0.3f;
            }
            if(sequence_index==2 && sequence_time>20)next_sequence_block();
            return;
        case MarisaOrrerysUniversePattern:
            if(!sequence_index && frame_index>=3)velocity_y-=acceleration_y;
            if(sequence_index==1){
                velocity_y=static_cast<float>(velocity_y*static_cast<double>(0.9f));
                velocity_x=static_cast<float>(static_cast<double>(0.9f)*velocity_x);
                if(sequence_time>=72){
                    select_sequence(4);
                    velocity_x=0.0f;
                    velocity_y=0.0f;
                    return;
                }
            }
            if(entry(2)){
                if (position_x < 640.0f)
                    target_x_4 =
                        static_cast<float>(static_cast<double>(static_cast<float>(
                                               static_cast<unsigned>(selector_random_roll(360)))) +
                                           700.0);
                else
                    target_x_4 = static_cast<float>(
                        580.0 - static_cast<double>(static_cast<float>(
                                    static_cast<unsigned>(selector_random_roll(360)))));
                target_y_3 =
                    static_cast<float>(static_cast<double>(static_cast<float>(
                                           static_cast<unsigned>(selector_random_roll(260)))) +
                                       60.0);
                if(position_x>target_x_4)facing=-1;
                else facing=1;
            }
            if(sequence_index==3){
                random_3=0;
                flag_4=0;
                velocity_x=static_cast<float>((target_x_4-position_x)*static_cast<double>(0.05f)*signed_facing());
                velocity_y=static_cast<float>((target_y_3-position_y)*static_cast<double>(0.05f));
                double dy=square_float_value(target_y_3-position_y);
                if(square_float_value(target_x_4-position_x)+dy<=900.0){
                    next_sequence_block();
                    return;
                }
            }
            if(sequence_index==4){
                random_3=0;
                flag_4=0;
            }
            if(sequence_index==5 && sequence_time>=20){
                flag_4=1;
                if(sequence_time%5==0)random_3=static_cast<short>(static_cast<short>(static_cast<unsigned>(selector_random_roll(6)))+1);
            }
            if(sequence_index==6 && sequence_time>=20)flag_4=1;
            if(sequence_index==7 && sequence_time>=60)flag_4=1;
            if(advance_frame_and_dispatch())set_action(FighterStoryIdle);
            if(!sequence_index && !frame_timer && frame_index==3){
                velocity_x=3.0f;
                velocity_y=14.0f;
                acceleration_y=0.3f;
            }
            if(entry(1)){
                float packet[3];
                switch(g_battle_difficulty){
                case DifficultyLunatic:
                    {
                        for(float n=0.0f;n<6.0f;n=static_cast<float>(n+1.0)){
                            packet[0]=static_cast<float>(60.0*n);
                            packet[1]=0.0f;
                            packet[2]=n;
                            spawn_offset(MarisaStoryObjectOrrerysUniverse,0,100.0,packet,3);
                        }
                    }
                    break;
                case DifficultyHard:
                    {
                        for(float n=0.0f;n<5.0f;n=static_cast<float>(n+1.0)){
                            packet[0]=static_cast<float>(72.0*n);
                            packet[1]=0.0f;
                            packet[2]=n;
                            spawn_offset(MarisaStoryObjectOrrerysUniverse,0,100.0,packet,3);
                        }
                    }
                    break;
                case DifficultyNormal:
                    {
                        for(float n=0.0f;n<4.0f;n=static_cast<float>(n+1.0)){
                            packet[0]=static_cast<float>(90.0*n);
                            packet[1]=0.0f;
                            packet[2]=n;
                            spawn_offset(MarisaStoryObjectOrrerysUniverse,0,100.0,packet,3);
                        }
                    }
                    break;
                case DifficultyEasy:
                    {
                        for(float n=0.0f;n<3.0f;n=static_cast<float>(n+1.0)){
                            packet[0]=static_cast<float>(120.0*n);
                            packet[1]=0.0f;
                            packet[2]=n;
                            spawn_offset(MarisaStoryObjectOrrerysUniverse,0,100.0,packet,3);
                        }
                    }
                    break;
                }
                heading_0=0.0f;
                distance_1=0.0f;
                speed_2=3.0f;
                work_short_0=0;
                work_short_1=0;
            }
            return;
        case MarisaFruitfulMasterSparkPatternA:
            resolve_stage_surface_landing_transition();
            if(sequence_index==1 && sequence_time>=30){
                next_sequence_block();
                return;
            }
            if(advance_frame_and_dispatch())set_action(MarisaFruitfulMasterSparkFollowUpA);
            if(!sequence_index && !frame_timer && frame_index==5){
                float packet[3]={
                    0.0f,0.0f,11.0f
                };
                spawn_offset(MarisaStoryObjectFruitfulMasterSpark,100,105.0,packet,3);
                dispatch_character_wave_handle(10);
                ++count_1;
            }
            return;
        case MarisaFruitfulMasterSparkFollowUpA:
            {
                resolve_stage_surface_landing_transition();
                if(sequence_index==1){
                    switch(g_battle_difficulty){
                    case DifficultyLunatic:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>8.0f)ramp_0=8.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case DifficultyHard:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>7.0)ramp_0=7.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case DifficultyNormal:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>6.0f)ramp_0=6.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case DifficultyEasy:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>4.0f)ramp_0=4.0f;
                        if(sequence_time>=60){
                            next_sequence_block();
                            return;
                        }
                        break;
                    }
                }
                else{
                    ramp_0=static_cast<float>(ramp_0-0.5);
                    if(ramp_0<0.0f)ramp_0=0.0f;
                }
                if(sequence_index==2 && sequence_time>=60){
                    next_sequence_block();
                    return;
                }
                outgoing_push_x=-ramp_0;
                if ((peer()->position_x > position_x && peer()->facing == 1) ||
                    (peer()->position_x < position_x && peer()->facing == -1))
                    outgoing_push_x = ramp_0;
                if(advance_frame_and_dispatch())set_action(FighterStoryIdle);
                if(entry(1))spawn_offset(MarisaObjectSparkCharge,-80,130.0,0,0);
            }
            return;
        case MarisaFruitfulMasterSparkPatternB:
            resolve_stage_surface_landing_transition();
            if(sequence_index==1 && sequence_time>=30){
                next_sequence_block();
                return;
            }
            if(advance_frame_and_dispatch())set_action(MarisaFruitfulMasterSparkFollowUpB);
            if(!sequence_index && !frame_timer && frame_index==5){
                float packet[3]={
                    -35.0f,0.0f,11.0f
                };
                spawn_offset(MarisaStoryObjectFruitfulMasterSpark,90,130.0,packet,3);
                dispatch_character_wave_handle(10);
                ++count_1;
            }
            return;
        case MarisaFruitfulMasterSparkFollowUpB:
            {
                resolve_stage_surface_landing_transition();
                if(sequence_index==1){
                    switch(g_battle_difficulty){
                    case DifficultyLunatic:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>8.0f)ramp_0=8.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case DifficultyHard:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>7.0)ramp_0=7.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case DifficultyNormal:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>6.0f)ramp_0=6.0f;
                        if(sequence_time>=90){
                            next_sequence_block();
                            return;
                        }
                        break;
                    case DifficultyEasy:
                        ramp_0=static_cast<float>(ramp_0+0.5);
                        if(ramp_0>4.0f)ramp_0=4.0f;
                        if(sequence_time>=60){
                            next_sequence_block();
                            return;
                        }
                        break;
                    }
                }
                else{
                    ramp_0=static_cast<float>(ramp_0-0.5);
                    if(ramp_0<0.0f)ramp_0=0.0f;
                }
                if(sequence_index==2 && sequence_time>=60){
                    next_sequence_block();
                    return;
                }
                outgoing_push_x=-ramp_0;
                if ((peer()->position_x > position_x && peer()->facing == 1) ||
                    (peer()->position_x < position_x && peer()->facing == -1))
                    outgoing_push_x = ramp_0;
                if(advance_frame_and_dispatch())set_action(FighterStoryIdle);
                if(entry(1))spawn_offset(MarisaObjectSparkCharge,-80,130.0,0,0);
            }
            return;
        case FighterStorySpellDeclare:
            if(advance_frame_and_dispatch())set_action(FighterStoryIdle);
            if(!sequence_index && !frame_timer && frame_index==5){
                story_spell_result_eligible=1;
                set_story_card_banner(-1);
                publish_texture_state(5,-1);
                restore_health_to_max();
                control_step=0;
                control_phase=1;
                cpu_input_plan=CPU_PLAN_UNSELECTED;
                control_delay=0;
                cpu_combo_roll=0;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
            }
            return;
        case FighterStoryEntranceLeap:
            if(!sequence_index){
                velocity_y=static_cast<float>(velocity_y-static_cast<double>(0.3f));
                if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                    select_sequence(1);
                    position_y=stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    return;
                }
            }
            if(advance_frame_and_dispatch())set_action(FighterStoryIdle);
            return;
        case FighterStoryEntrance:
            {
                if(!sequence_index){
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                        next_sequence_block();
                        position_y=stage_surface_height_at_x(this);
                        velocity_y=0.0f;
                        return;
                    }
                }
                if(sequence_index==1){
                    velocity_x=static_cast<float>(velocity_x-0.75);
                    if(velocity_x<=0.0f){
                        velocity_x=0.0f;
                        ++count_0;
                        if(count_0>=2){
                            next_sequence_block();
                            velocity_x=-5.0f;
                            velocity_y=5.0f;
                        }
                    }
                }
                if(sequence_index==2 || sequence_index==3){
                    velocity_y=static_cast<float>(velocity_y-0.25);
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(4);
                        dispatch_indexed_event_member(SystemSoundLand);
                        position_x=(480.0f);
                        return;
                    }
                }
                if(advance_frame_and_dispatch())set_action((0));
            }
            return;
        case FighterStoryAltEntrance:
            {
                if(!sequence_index){
                    velocity_y-=acceleration_y;
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                        next_sequence_block();
                        position_y=stage_surface_height_at_x(this);
                        velocity_y=0.0f;
                        return;
                    }
                }
                if(sequence_index==1){
                    velocity_x=static_cast<float>(velocity_x-0.75);
                    if(velocity_x<=0.0f){
                        velocity_x=0.0f;
                        ++count_0;
                        if(count_0>=2){
                            next_sequence_block();
                            velocity_x=-5.0f;
                            velocity_y=5.0f;
                        }
                    }
                }
                if(sequence_index==2 || sequence_index==3){
                    velocity_y=static_cast<float>(velocity_y-0.25);
                    if(static_cast<unsigned char>(has_crossed_stage_surface_while_descending())){
                        zero_velocity_acceleration();
                        position_y=stage_surface_height_at_x(this);
                        select_sequence(4);
                        dispatch_indexed_event_member(SystemSoundLand);
                        position_x=(800.0f);
                        return;
                    }
                }
                if(advance_frame_and_dispatch())set_action((700));
            }
            return;
        default:update_common_action_state();
            return;
        }
        advance_frame_and_dispatch();
    }

namespace th105 {
}
