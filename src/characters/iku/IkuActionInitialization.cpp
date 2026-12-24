// 0x0062FFF0: starting state of each action (velocity, hit state, timers).
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/iku/IkuActions.hpp"

using namespace th105;

void Iku::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -5.0f;
        return;

    case FighterFlight:
        reset_transform();
        velocity_x = 0;
        count_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        speed_0 = 10.0f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
    case FighterAttack2A:
    case FighterAttackAAA:
    case FighterAttackAAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttack6A:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        button_held = 1;
        return;

    case FighterAttack3A:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case FighterDashAttackA:
        velocity_y = 0;
        velocity_x = 8.5f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttackA:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
    case FighterAirAttack2A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        count_0 = 0;
        attack_state.remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case FighterAttackAA:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
        attack_state.collision_result = 0;
        acceleration_y = 0;
        button_held = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotB:
        velocity_x = 12.5f;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case FighterAirShot4B:
        acceleration_y = 0.35f;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case FighterShotC:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case FighterAirShotC:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot6C:
        work_short_3 = 0;
        acceleration_y = 0;
        button_held = 1;
        velocity_x *= 0.2f;
        attack_state.collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot2C:
    case IkuShot4C:
        acceleration_y = 0;
        work_short_3 = 0;
        button_held = 1;
        velocity_x *= 0.15f;
        attack_state.collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.15f;
        return;

    case FighterDashShotC:
        velocity_x = 10.5f;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case IkuSkillRyuugyoStrike:
        attack_state.skill_index = IkuLevelRyuugyoStrike;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        count_0 = 0;
        attack_state.remaining_hits = 4;
        return;

    case IkuSkillRyuugyoStrike + SkillStrong:
        attack_state.skill_index = IkuLevelRyuugyoStrike;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        count_0 = 0;
        attack_state.remaining_hits = 6;
        return;

    case IkuSkillRyuujinStrike:
    case IkuSkillRyuujinStrike + SkillStrong:
        attack_state.skill_index = IkuLevelRyuujinStrike;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        button_held = 1;
        return;

    case IkuSkillHagoromoWater:
    case IkuSkillHagoromoWater + SkillStrong:
        attack_state.skill_index = IkuLevelHagoromoWater;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case IkuSkillHagoromoWind:
    case IkuSkillHagoromoWind + SkillStrong:
        attack_state.skill_index = IkuLevelHagoromoWind;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case IkuSkillRyuugyoWrath:
    case IkuSkillRyuugyoWrath + SkillStrong:
        attack_state.skill_index = IkuLevelRyuugyoWrath;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 0;
        return;

    case IkuSkillRyuujinWrath:
    case IkuSkillRyuujinWrath + SkillStrong:
        attack_state.skill_index = IkuLevelRyuujinWrath;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case IkuSkillRyuujinWrath + SkillAirborne:
        attack_state.collision_result = 0;
        button_held = 0;
        attack_state.skill_index = IkuLevelRyuugyoWrath;
        attack_state.remaining_hits = 1;
        return;

    case IkuSkillStaticHomingBullet:
    case IkuSkillStaticHomingBullet + SkillStrong:
    case IkuSkillStaticHomingBullet + SkillAirborne:
    case IkuSkillStaticHomingBullet + SkillAirborneStrong:
        attack_state.skill_index = IkuLevelStaticHomingBullet;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case IkuSkillRyuujinLightning:
    case IkuSkillRyuujinLightning + SkillStrong:
        attack_state.skill_index = IkuLevelRyuujinLightning;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case IkuSkillRyuujinLightning + SkillAirborne:
    case IkuSkillRyuujinLightning + SkillAirborneStrong:
        attack_state.skill_index = IkuLevelRyuujinLightning;
        work_short_2 = 0;
        acceleration_y = 0;
        button_held = 1;
        velocity_x *= 0.2f;
        attack_state.collision_result = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        return;

    case IkuSkillDragonEye:
    case IkuSkillDragonEye + SkillStrong:
    case IkuSkillDragonEye + SkillAirborne:
    case IkuSkillDragonEye + SkillAirborneStrong:
        attack_state.skill_index = IkuLevelDragonEye;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        count_0 = 0;
        return;

    case IkuSpellRaikoDan:
    case IkuSpellElekiRyuuguu:
    case IkuSpellThunderFishSwarm:
    case IkuSpellRaikoDan + SpellAirborne:
    case IkuDragonEyesPattern:
    case IkuKaminariHomePattern:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case IkuSpellRyuugyoDrill:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        count_0 = 0;
        attack_state.remaining_hits = 99;
        return;

    case IkuSpellKouryuuBreath:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case IkuSpellUnlisted205:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 6;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case CAST_MELEE_WARD:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case IkuSpellUnlisted208:
    case IkuSpellThunderThornfish:
    case IkuSpellRyuuguuMessengerSwarm:
    case IkuSpellUnlisted211:
    case IkuSpellRyuuguuMessengerSwarm + SpellAirborne:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case IkuSpellUnlisted212:
    case IkuSpellUnlisted215:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case IkuSpellUnlisted213:
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case IkuThunderThornfishPattern:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_2 = 0;
        return;

    case IkuThunderGardenPattern:
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        count_0 = 0;
        return;

    case IkuStorySpiralDescent:
        zero_velocity_acceleration();
        return;

    case STORY_REVEAL:
        speed_0 = 13.0f;
        flag_1 = 0;
        height_1 = 200.0f;
        work_short_0 = 0;
        return;

    case FighterStoryEntrance:
    case FighterStoryAltEntrance:
        velocity_x = 10.0f;
        velocity_y = -5.0f;
        acceleration_y = -0.12f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
