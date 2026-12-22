// JP1.06a62FFF0: complete action initializer, independently reviewed.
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
        work_short_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 10.0f;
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
        work_flag_0 = 1;
        return;

    case FighterAttack3A:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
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
        work_flag_0 = 1;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        work_short_0 = 0;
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
        work_flag_0 = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
        attack_state.collision_result = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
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
        work_flag_0 = 1;
        return;

    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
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
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot6C:
        work_short_3 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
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
        work_flag_0 = 1;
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
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 4;
        return;

    case IkuSkillRyuugyoStrike + SkillStrong:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 6;
        return;

    case IkuSkillRyuujinStrike:
    case IkuSkillRyuujinStrike + SkillStrong:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        return;

    case IkuSkillHagoromoWater:
    case IkuSkillHagoromoWater + SkillStrong:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case IkuSkillHagoromoWind:
    case IkuSkillHagoromoWind + SkillStrong:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case IkuSkillRyuugyoWrath:
    case IkuSkillRyuugyoWrath + SkillStrong:
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 0;
        return;

    case IkuSkillRyuujinWrath:
    case IkuSkillRyuujinWrath + SkillStrong:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case IkuSkillRyuujinWrath + SkillAirborne:
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        return;

    case IkuSkillStaticHomingBullet:
    case IkuSkillStaticHomingBullet + SkillStrong:
    case IkuSkillStaticHomingBullet + SkillAirborne:
    case IkuSkillStaticHomingBullet + SkillAirborneStrong:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case IkuSkillRyuujinLightning:
    case IkuSkillRyuujinLightning + SkillStrong:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case IkuSkillRyuujinLightning + SkillAirborne:
    case IkuSkillRyuujinLightning + SkillAirborneStrong:
        attack_state.skill_index = 7;
        work_short_2 = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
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
        attack_state.skill_index = 11;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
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
        work_short_0 = 0;
        attack_state.remaining_hits = 99;
        return;

    case IkuSpellKouryuuBreath:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case FighterSpellActionFirst + 5:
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

    case FighterSpellActionFirst + 8:
    case IkuSpellThunderThornfish:
    case IkuSpellRyuuguuMessengerSwarm:
    case FighterSpellActionFirst + 11:
    case IkuSpellRyuuguuMessengerSwarm + SpellAirborne:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case FighterSpellActionFirst + 12:
    case FighterSpellActionFirst + 15:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_4 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterSpellActionFirst + 13:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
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
        work_short_0 = 0;
        return;

    case IkuStorySpiralDescent:
        zero_velocity_acceleration();
        return;

    case STORY_REVEAL:
        work_float_0 = 13.0f;
        work_short_1 = 0;
        work_float_1 = 200.0f;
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
