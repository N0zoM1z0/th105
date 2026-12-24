// 0x00554D50: starting state of each action (velocity, hit state, timers).
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/remilia/RemiliaActions.hpp"

using namespace th105;

void Remilia::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 6.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -6.5f;
        return;

    case FighterFlight:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 75.0f;
        speed_0 = 25.0f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
    case FighterAttack2A:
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
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        velocity_x = 17.5f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        return;

    case FighterAirAttackA:
    case RemiliaAirAttackAA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirAttack2A:
    case FighterAirAttack8A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 99;
        attack_state.collision_result = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    case FighterAttackAA:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttackAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 2;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
    case FighterShotC:
    case FighterShot6C:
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
        velocity_x = 17.5f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirShot4B:
        carry_dash_momentum = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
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
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot6C:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        acceleration_y = 0;
        button_held = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot2C:
        button_held = 1;
        attack_state.collision_result = 0;
        return;

    case FighterDashShotC:
        velocity_x = 17.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case RemiliaSkillDemonLordWalk:
    case RemiliaSkillDemonLordWalk + SkillStrong:
        attack_state.skill_index = RemiliaLevelDemonLordWalk;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case RemiliaSkillVampireClaw:
    case RemiliaSkillVampireClaw + SkillStrong: {
        attack_state.skill_index = RemiliaLevelVampireClaw;
        zero_velocity_acceleration();
        short sequence = sequence_0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        select_sequence(sequence);
        return;
    }

    case RemiliaSkillServantFlier:
    case RemiliaSkillServantFlier + SkillStrong:
        attack_state.skill_index = RemiliaLevelServantFlier;
        button_held = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case RemiliaSkillChainGang:
    case RemiliaSkillChainGang + SkillStrong:
        attack_state.skill_index = RemiliaLevelChainGang;
        button_held = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case RemiliaSkillDemonsDinnerFork:
    case RemiliaSkillDemonsDinnerFork + SkillStrong:
        attack_state.skill_index = RemiliaLevelDemonsDinnerFork;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = CollisionHitConfirm;
        button_held = 1;
        return;

    case RemiliaSkillDemonLordCradle:
    case RemiliaSkillDemonLordCradle + SkillStrong:
        work_short_0 = 0;
        attack_state.remaining_hits = 4;
        attack_state.skill_index = RemiliaLevelDemonLordCradle;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case RemiliaSkillDemonLordCradle + SkillAirborne:
    case RemiliaSkillRocketKickUp + SkillAirborne:
        attack_state.skill_index = RemiliaLevelDemonLordCradle;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 0;
        return;

    case RemiliaSkillRocketKickUp:
    case RemiliaSkillRocketKickUp + SkillStrong:
        attack_state.skill_index = RemiliaLevelRocketKickUp;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 0;
        return;

    case RemiliaSkillDemonLordArrow:
    case RemiliaSkillDemonLordArrow + SkillStrong:
        attack_state.skill_index = RemiliaLevelDemonLordArrow;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        flag_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case RemiliaSkillSealingFear:
    case RemiliaSkillSealingFear + SkillStrong:
        attack_state.skill_index = RemiliaLevelSealingFear;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        button_held = 1;
        return;

    case RemiliaSkillSealingFear + SkillAirborne:
        attack_state.skill_index = RemiliaLevelSealingFear;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        acceleration_y = 0;
        button_held = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        count_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case RemiliaSpellRedNightlessCastle:
        offset_0 = 240.0f;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case RemiliaSpellHeartBreak:
    case RemiliaSpellSpearTheGungnir:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case RemiliaSpellDemonKingCradle:
    case RemiliaSpellDraculaCradle:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 20;
        zero_velocity_acceleration();
        return;

    case RemiliaSpellScarletDevil:
        attack_state.collision_result = CollisionHitConfirm;
        offset_0 = 320.0f;
        zero_velocity_acceleration();
        return;

    case RemiliaSpellBadLadyScramble:
        flag_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case RemiliaSpellMiserableFate:
    case RemiliaMiserableFatePattern:
    case RemiliaMiserableFatePatternB:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_float_2 = 0;
        return;

    case RemiliaSpellUnlisted208:
    case RemiliaSpellUnlisted210:
    case RemiliaSpellUnlisted211:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case RemiliaSpellUnlisted212:
    case RemiliaSpellUnlisted215:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        return;

    case RemiliaSpellUnlisted213:
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterStoryDashForward:
        zero_velocity_acceleration();
        return;

    case FighterStoryDashBack:
        velocity_x = 0;
        work_short_0 = 0;
        return;

    case FighterStoryLand:
        count_0 = 0;
        return;

    case RemiliaBombardNightPatternA:
    case RemiliaBombardNightPatternB:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case RemiliaVampireSwoopPatternA:
    case RemiliaVampireSwoopPatternB:
    case RemiliaRemiliaStalkerPattern:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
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
        velocity_x = 12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
