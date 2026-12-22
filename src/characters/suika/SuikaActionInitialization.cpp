// JP1.06a Suika primary action initialization 0x5AD4A0; exact callable and complete 3171-byte payload.
#include "characters/FighterCommandBits.hpp"
#include "SuikaActionInitialization.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"

using namespace th105;

void Suika::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 5.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -5.5f;
        return;

    case FighterFlight:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 72.0f;
        work_float_0 = 9.0f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
        work_flag_0 = 1;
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

    case FighterAttack2A:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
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
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        velocity_x = 9.0f;
        attack_state.remaining_hits = 2;
        return;

    case FighterAirAttackA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterAirAttack2A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        if (velocity_x>8.0f) {
            velocity_x = 8.0f;
        }
        if (velocity_x < -8.0f) {
            velocity_x = -8.0f;
        }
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

    case FighterAttackAAA:
    case FighterAttackAAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case SuikaLeapAttack:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        velocity_x *= 0.5;
        velocity_y = 6.0f;
        return;

    case SuikaRollAttack:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 6;
        attack_state.collision_result = 0;
        return;

    case FighterShotB:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot6B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot2B:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot6B:
    case FighterAirShot2B:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotB:
        velocity_x = 10.0f;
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
    case FighterShot6C:
    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterAirShotC:
    case FighterAirShot6C:
    case FighterAirShot2C:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterDashShotC:
        velocity_x = 17.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case SuikaSkillYoukiMitsu:
    case SuikaSkillYoukiMitsu + SkillStrong:
        work_flag_0 = 1;
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case SuikaSkillGanKiDama:
    case SuikaSkillGanKiDama + SkillStrong:
    case SuikaSkillGanKiDama + SkillAirborne:
    case SuikaSkillGanKiDama + SkillAirborneStrong:
        attack_state.skill_index = 4;
        work_flag_0 = 1;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case SuikaSkillJireiMitsu:
    case SuikaSkillJireiMitsu + SkillStrong:
    case SuikaSkillJireiMitsu + SkillAirborne:
    case SuikaSkillJireiMitsu + SkillAirborneStrong:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case SuikaSkillJireiSo:
    case SuikaSkillJireiSo + SkillStrong:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_short_0 = 0;
        return;

    case SuikaSkillHiOni:
    case SuikaSkillHiOni + SkillStrong:
        attack_state.skill_index = 9;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case SuikaSkillYoukiSo:
    case SuikaSkillYoukiSo + SkillStrong:
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case SuikaSkillYoukiSo + SkillAirborne:
        attack_state.collision_result = 0;
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        work_flag_0 = 0;
        return;

    case SuikaSkillEnmu:
    case SuikaSkillEnmu + SkillStrong:
        work_short_0 = 0;
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 0;
        return;

    case SuikaSkillSuiki:
    case SuikaSkillSuiki + SkillStrong:
        attack_state.skill_index = 3;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case SuikaSkillSoki:
    case SuikaSkillSoki + SkillStrong:
        attack_state.skill_index = 7;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case SuikaSkillSoki + SkillAirborne:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case SuikaSpellTogakushiyamaNage:
    case SuikaSpellTogakushiyamaNage + SpellAirborne:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case SuikaSpellKibakuNoJutsu:
    case SPIRIT_DRAIN_GRAB:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case SuikaSpellMissingPower:
        work_short_0 = 0;
        work_float_0 = 1;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case SuikaSpellTajikaraNage:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case GIANT_FORM:
    case SuikaMissingPurplePowerPattern:
        work_short_0 = 0;
        work_float_0 = 2;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case SuikaSpellUnshuuMusan:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case SuikaSpellRinkaJutsu:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case SuikaSpellOoeyamaMinagoroshi:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case FighterSpellActionFirst + 10:
    case FighterSpellActionFirst + 11:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case FighterSpellActionFirst + 12:
    case FighterSpellActionFirst + 15:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterSpellActionFirst + 13:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterStoryIdle:
        return;

    case FighterStoryJump:
    case FighterStoryJump + 1:
    case FighterStoryJump + 2:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        return;

    case FighterStoryFall:
    case FighterStoryDashForward:
    case SuikaOniDeepBreathPatternA:
    case SuikaOniDeepBreathPatternB:
    case SuikaActiveJireiPattern:
        zero_velocity_acceleration();
        return;

    case FighterStoryWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterStoryWalkBackward:
        velocity_x = -6.0f;
        return;

    case FighterStoryDashBack:
        work_short_0 = 0;
        velocity_x = 0;
        return;

    case FighterStoryLand:
        work_short_0 = 0;
        return;

    case SuikaMouMouMeiMuPattern:
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_float_3 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case SuikaMillionOniFollowUp:
        zero_velocity_acceleration();
        work_float_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case FighterStoryEntranceLeap:
        work_float_0 = 200.0f;
        work_short_2 = 0;
        dispatch_character_wave_handle(19);
        return;

    case FighterStoryEntrance:
    case FighterStoryAltEntrance: {
        float payload[3];
        velocity_y = 3.0f;
        work_short_2 = 0;
        acceleration_y = 0.1f;
        dispatch_character_wave_handle(19);
        for (float index = 0; index < 8.0f; index += 1.0f) {
            payload[0] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + (index * 45.0 - 20.0));
            payload[1] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(12))) + 16.0);
            payload[2] = 0;
            spawn_owned_object_via_manager(FighterObjectStoryCarrier, position_x, static_cast<float>(position_y + 100.0),
                                           facing, 1, payload,
                                           3);
        }
        return;
    }

    default:
        initialize_common_action_entry();
        return;
    }
}
