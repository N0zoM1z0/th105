#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/sakuya/SakuyaActions.hpp"

using namespace th105;

void Sakuya::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -6.0f;
        return;

    case FighterFlight:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 75.0f;
        work_float_0 = 10.5f;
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
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case FighterAttack3A:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case FighterDashAttackA:
        velocity_y = 0;
        if (velocity_x < 12.5) {
            velocity_x = 12.5f;
        }
        acceleration_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttackA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
    case FighterAirAttack8A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirAttack2A:
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.collision_result = 0;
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
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case FighterAirShotB:
    case FighterAirShot6B:
    case FighterAirShot2B:
        work_short_2 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotB:
        velocity_x = 12.5f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 3;
        return;

    case FighterAirShot4B:
        carry_dash_momentum = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterShotC:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case FighterAirShotC:
        work_float_0 = 0;
        attack_state.collision_result = 0;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot6C:
    case FighterAirShot2C:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotC:
        if (velocity_x < 12.5) {
            velocity_x = 12.5f;
        }
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case SakuyaSkillCloseUpMagic:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case SakuyaSkillCloseUpMagic + SkillStrong:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 5;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case SakuyaSkillCloseUpMagic + SkillAirborne:
        attack_state.skill_index = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case SakuyaSkillCloseUpMagic + SkillAirborneStrong:
        attack_state.skill_index = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        attack_state.remaining_hits = 5;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case SakuyaSkillCloseUpMagic + 4:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        velocity_x = 10.0f;
        carry_dash_momentum = 0;
        velocity_y = 10.0f;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        acceleration_y = 0.55f;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case SakuyaSkillPropellingSilver:
    case SakuyaSkillPropellingSilver + SkillStrong:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case SakuyaSkillBounceNoBounce:
    case SakuyaSkillBounceNoBounce + SkillStrong:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        work_float_0 = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        return;

    case SakuyaSkillSquareRicochet:
    case SakuyaSkillSquareRicochet + SkillStrong:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        work_float_0 = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 1;
        return;

    case SakuyaSkillMagicStarSword:
    case SakuyaSkillMagicStarSword + SkillStrong:
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case SakuyaSkillMagicStarSword + SkillAirborne:
    case SakuyaSkillMagicStarSword + SkillAirborneStrong:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        attack_state.skill_index = 2;
        velocity_y *= 0.2f;
        return;

    case SakuyaSkillRikenNoKen:
    case SakuyaSkillRikenNoKen + SkillStrong:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case SakuyaSkillRikenNoKen + SkillAirborne:
    case SakuyaSkillRikenNoKen + SkillAirborneStrong:
        acceleration_y = 0;
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case SakuyaSkillVanishingEverything:
    case SakuyaSkillVanishingEverything + SkillStrong:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case SakuyaSkillVanishingEverything + SkillAirborne:
        attack_state.skill_index = 3;
        work_short_3 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case SakuyaSkillPerfectMaid:
    case SakuyaSkillPerfectMaid + SkillStrong:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case SakuyaSpellKillingDoll:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case SakuyaSpellPrivateSquare:
    case SakuyaSpellInscribeRedSoul:
    case SakuyaSpellSoulSculpture:
    case SakuyaSpellEternalMeek:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case SakuyaSpellNightMistMurderer:
    case SakuyaSpellSakuyasWorld:
    case SakuyaSpellLuminesRicochet:
    case SakuyaSpellStopwatch:
    case FighterSpellActionFirst + 10:
    case FighterSpellActionFirst + 11:
    case SakuyaStopwatchPatternA:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case SakuyaSpellSilverBound:
    case SakuyaSpellSilverBound + SpellAirborne:
    case SakuyaSilverBoundPatternA:
    case SakuyaSilverBoundPatternB:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        return;

    case FighterSpellActionFirst + 12:
    case FighterSpellActionFirst + 15:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        return;

    case FighterSpellActionFirst + 13:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterStoryDashForward:
        zero_velocity_acceleration();
        return;

    case FighterStoryDashBack:
        work_short_0 = 0;
        velocity_x = 0;
        return;

    case SakuyaStopwatchPatternB:
        work_float_1 = 0;
        work_short_0 = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        return;

    case SakuyaStopwatchPatternC:
    case SakuyaMyKnifeRecursionPattern:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        return;

    case SakuyaSilverAcute360Pattern:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        return;

    case FighterStoryEntrance:
        zero_velocity_acceleration();
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case FighterStoryAltEntrance:
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
