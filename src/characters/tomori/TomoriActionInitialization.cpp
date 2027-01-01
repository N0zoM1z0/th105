#include "battle/collision/CollisionResults.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/tomori/Tomori.hpp"

using namespace th105;

void Tomori::arm_attack(int hits)
{
    attack_state.collision_result = CollisionNone;
    attack_state.remaining_hits = hits;
    pending.hit_reload = hits;
}

void Tomori::begin_cast(bool airborne)
{
    attack_state.collision_result = CollisionNone;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    button_held = 1;
    if (airborne) {
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0.0f;
    } else {
        zero_velocity_acceleration();
    }
}

void Tomori::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -6.0f;
        return;

    case FighterFlight:
        count_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 75.0f;
        speed_0 = 10.5f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
    case FighterAttack2A:
    case FighterAttackAAA:
    case FighterAttackAAAA:
        if (carry_dash_momentum == 0)
            zero_velocity_acceleration();
        arm_attack(1);
        return;

    case FighterAttackAA:
        carry_dash_momentum = 0;
        arm_attack(1);
        return;

    case FighterAttack6A:
    case FighterAttack3A:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        arm_attack(1);
        return;

    case FighterDashAttackA:
        velocity_y = 0;
        if (velocity_x < 13.5)
            velocity_x = 13.5f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        arm_attack(1);
        return;

    case FighterAirAttackA:
    case FighterAirAttack6A:
    case FighterAirAttack8A:
        arm_attack(1);
        return;

    case FighterAirAttack2A:
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        arm_attack(1);
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        count_0 = 0;
        velocity_y = 0;
        arm_attack(99);
        acceleration_y = 0.5f;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
    case FighterShotC:
    case FighterShot6C:
    case FighterShot2C:
        begin_cast(false);
        return;

    case FighterDashShotB:
    case FighterDashShotC:
        begin_cast(false);
        velocity_x = 13.0f;
        carry_dash_momentum = 0;
        return;

    case FighterAirShotB:
    case FighterAirShot6B:
    case FighterAirShot2B:
    case FighterAirShotC:
    case FighterAirShot6C:
    case FighterAirShot2C:
        begin_cast(true);
        return;

    case TomoriFox:
    case TomoriFox + 1:
    case TomoriBird:
    case TomoriBird + 1:
    case TomoriSetLamp:
    case TomoriTossLamp:
    case TomoriSwap:
    case TomoriSwap + 1:
    case TomoriNeedle:
    case TomoriNeedle + 1:
    case TomoriBlackout:
    case TomoriBlackout + 1:
        begin_cast(false);
        attack_state.collision_result = CollisionHitConfirm; // may be cancelled at once
        return;

    case TomoriAirBird:
    case TomoriAirBird + 1:
    case TomoriAirSetLamp:
    case TomoriAirTossLamp:
    case TomoriAirSwap:
    case TomoriAirSwap + 1:
    case TomoriAirNeedle:
    case TomoriAirNeedle + 1:
        begin_cast(true);
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case TomoriSpellCarousel:
    case TomoriSpellParade:
    case TomoriSpellYesterday:
    case TomoriSpellCurtain:
        begin_cast(false);
        attack_state.collision_result = CollisionHitConfirm;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
