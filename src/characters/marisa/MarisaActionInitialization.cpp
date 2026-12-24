// 0x004B89C0: starting state of each action (velocity, hit state, timers).
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/marisa/MarisaActions.hpp"

using namespace th105;

void Marisa::finalize_action()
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
        speed_0 = 12.0f;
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
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        velocity_x = 17.5f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        return;

    case FighterAirAttackA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
    case FighterAirAttack2A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 1;
        zero_velocity_acceleration();
        return;

    case FighterAirDiveAttack:
        work_short_0 = 0;
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttackAA:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
    case FighterAirShot6C:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        acceleration_y = 0;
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

    case FighterShotC:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        flag_4 = 0;
        button_held = 1;
        return;

    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        flag_4 = 0;
        return;

    case FighterAirShotC:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        flag_4 = 0;
        button_held = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot2C:
        attack_state.collision_result = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterDashShotC:
        velocity_x = 17.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case MarisaOrbiterShotB:
    case MarisaOrbiterShot2B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        return;

    case MarisaOrbiterAirShotB:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        flag_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        velocity_y *= 0.2f;
        return;

    case MarisaOrbiterShotC:
    case MarisaOrbiterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        return;

    case MarisaOrbiterAirShotC:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        orbit_attack_ticks = 0;
        orbit_command = ORBIT_IDLE;
        velocity_y *= 0.2f;
        return;

    case MarisaSkillWitchLeyLine:
        attack_state.skill_index = MarisaLevelWitchLeyLine;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        acceleration_y = 0.55f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case MarisaSkillWitchLeyLine + SkillFollowUp:
        attack_state.skill_index = MarisaLevelWitchLeyLine;
        zero_velocity_acceleration();
        velocity_x = 10.0f;
        carry_dash_momentum = 0;
        velocity_y = 10.0f;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        acceleration_y = 0.55f;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case MarisaSkillRadialStrike:
    case MarisaSkillRadialStrike + SkillStrong:
        attack_state.skill_index = MarisaLevelRadialStrike;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case MarisaSkillUpSweep:
    case MarisaSkillUpSweep + SkillAirborne:
        attack_state.skill_index = MarisaLevelUpSweep;
        zero_velocity_acceleration();
        work_float_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case MarisaSkillMiasmaSweep:
    case MarisaSkillMiasmaSweep + SkillStrong:
        attack_state.skill_index = MarisaLevelMiasmaSweep;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 99;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case MarisaSkillBaskySweeper:
    case MarisaSkillBaskySweeper + SkillStrong:
        attack_state.skill_index = MarisaLevelBaskySweeper;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case MarisaSkillStellarMissile:
    case MarisaSkillStellarMissile + SkillStrong:
        attack_state.skill_index = MarisaLevelStellarMissile;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case MarisaSkillGroundStardust:
    case MarisaSkillGroundStardust + SkillStrong:
        attack_state.skill_index = MarisaLevelGroundStardust;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 0;
        return;

    case MarisaSkillGroundStardust + SkillAirborne:
        attack_state.skill_index = MarisaLevelGroundStardust;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 0;
        return;

    case MarisaSkillDevildomTorch:
        attack_state.skill_index = MarisaLevelDevildomTorch;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 0;
        return;

    case MarisaSkillDevildomTorch + SkillAirborne:
        attack_state.skill_index = MarisaLevelDevildomTorch;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 0;
        return;

    case MarisaSkillSlot2Form2:
    case MarisaSkillSlot2Form2 + SkillStrong:
        attack_state.skill_index = MarisaLevelSlot2Form2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 0;
        return;

    case MarisaSkillMeteonicDebris:
    case MarisaSkillMeteonicDebris + SkillStrong:
        attack_state.skill_index = MarisaLevelMeteonicDebris;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case MarisaSkillMeteonicDebris + SkillAirborne:
    case MarisaSkillMeteonicDebris + SkillAirborneStrong:
        attack_state.skill_index = MarisaLevelMeteonicDebris;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case MarisaSkillNarrowSpark:
    case MarisaSkillNarrowSpark + SkillStrong:
        attack_state.skill_index = MarisaLevelNarrowSpark;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case MarisaSkillNarrowSpark + SkillAirborne:
    case MarisaSkillNarrowSpark + SkillAirborneStrong:
        attack_state.skill_index = MarisaLevelNarrowSpark;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case MarisaSkillGreenSpread:
    case MarisaSkillGreenSpread + SkillStrong:
        attack_state.skill_index = MarisaLevelGreenSpread;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case MarisaSkillGreenSpread + SkillAirborne:
    case MarisaSkillGreenSpread + SkillAirborneStrong:
        attack_state.skill_index = MarisaLevelGreenSpread;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        acceleration_y = 0;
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

    case MarisaSpellMasterSpark:
    case MarisaSpellUnlisted201:
    case MarisaSpellFinalSpark:
    case MarisaSpellMeteonicShower:
    case MarisaSpellUnlisted210:
    case MarisaSpellLuminousStrike:
    case MarisaSpellMeteonicShower + SpellAirborne:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case MarisaSpellDragonMeteor: {
        float params[3];
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        if (!has_crossed_stage_surface_while_descending()) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamScale1] = 0;
            params[SpawnParamVariant] = 10.0f;
            spawn_owned_object_via_manager(MarisaObjectDragonMeteor, position_x, position_y, facing,
                                           -1, params, 3);
        }
        return;
    }

    case MarisaSpellStardustReverie:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 6;
        zero_velocity_acceleration();
        flag_1 = 0;
        work_short_2 = 0;
        return;

    case MarisaSpellEscapeVelocity:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 99;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        count_0 = 0;
        return;

    case MarisaSpellBlazingStar:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        flag_0 = 0;
        return;

    case MarisaSpellUnlisted212:
    case SUMMON_ORBITERS:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        button_held = 1;
        return;

    case MarisaSpellUnlisted213:
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case MarisaSpellFruitfulMasterSpark:
    case MarisaFruitfulMasterSparkPatternA:
    case MarisaFruitfulMasterSparkPatternB:
        work_short_0 = 0;
        work_short_1 = 0;
        zero_velocity_acceleration();
        return;

    case FighterStoryDashForward:
    case MarisaOrrerysUniversePattern:
    case MarisaOrrerysUniversePatternC:
        zero_velocity_acceleration();
        return;

    case FighterStoryDashBack:
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case MarisaPolarisUniquePatternA:
    case MarisaPolarisUniquePatternB:
        zero_velocity_acceleration();
        face_opponent_and_flip_horizontal_velocity();
        return;

    case MarisaOrrerysUniversePatternB:
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_4 = 0;
        work_short_3 = 0;
        return;

    case MarisaFruitfulMasterSparkFollowUpA:
    case MarisaFruitfulMasterSparkFollowUpB:
        work_short_0 = 0;
        work_float_0 = 0;
        work_short_1 = 0;
        zero_velocity_acceleration();
        return;

    case FighterStoryEntrance:
        count_0 = 0;
        play_character_sound(5);
        return;

    case FighterStoryAltEntrance:
        play_character_sound(5);
        zero_velocity_acceleration();
        velocity_x = 15.0f;
        count_0 = 0;
        velocity_y = 0;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
