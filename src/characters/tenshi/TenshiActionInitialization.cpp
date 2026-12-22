// JP1.06a64A0A0: complete target-reviewed action initializer.
#include "characters/FighterCommandBits.hpp"
#include <cmath>
#include "battle/collision/CollisionResults.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/tenshi/TenshiActions.hpp"

using namespace th105;

void Tenshi::finalize_action()
{
    float hisou_no_ken_payload[3];
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.5f;
        return;

    case FighterFlight:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 12.0f;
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
        velocity_x = 13.5f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        return;

    case FighterAirAttackA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case FighterAirAttack2A:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirDiveAttack:
        work_short_0 = 0;
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 4;
        return;

    case FighterAttackAA:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case FighterAttackAAA:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case FighterShotB:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_float_2 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot6B:
    case FighterShot2B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case FighterAirShotB: {
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        hisou_no_ken_payload[0] = 0;
        hisou_no_ken_payload[1] = 0;
        hisou_no_ken_payload[2] = 2;
        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       hisou_no_ken_payload, 3);
        return;
    }

    case FighterAirShot2B: {
        float payload[3];
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       payload, 3);
        return;
    }

    case FighterDashShotB:
        velocity_x = 13.5f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 4;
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
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case FighterAirShotC: {
        float payload[3];
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       payload, 3);
        return;
    }

    case FighterAirShot6C: {
        float payload[3];
        attack_state.collision_result = 0;
        acceleration_y = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y,
                                       static_cast<unsigned char>(facing), -1,
                                       payload, 3);
        return;
    }

    case FighterAirShot2C:
        attack_state.collision_result = 0;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotC:
        velocity_x = 11.0f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case TenshiSkillKongiNoKen:
    case TenshiSkillKongiNoKen + SkillStrong:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        acceleration_y = 0.55f;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case TenshiSkillSixQuakes:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case TenshiSkillPunishmentPillar:
    case TenshiSkillPunishmentPillar + SkillStrong:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 99;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case SUMMON_SKILL_ORBITERS:
    case RELEASE_ONE_ORBITER:
    case RELEASE_ALL_ORBITERS:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case TenshiSkillHisouNoIkou:
        attack_state.skill_index = 2;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case TenshiSkillHisouNoIkou + SkillAirborne:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_flag_0 = 0;
        return;

    case TenshiSkillHeavenEarthPress:
    case TenshiSkillHeavenEarthPress + SkillStrong:
    case TenshiSkillHeavenEarthPress + SkillAirborne:
    case TenshiSkillHeavenEarthPress + SkillAirborneStrong: {
        attack_state.skill_index = 6;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        if (current_action == TenshiSkillHeavenEarthPress + SkillAirborne ||
            current_action == TenshiSkillHeavenEarthPress + SkillAirborneStrong) {
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            spawn_owned_object_via_manager(TenshiObjectHisouNoKenB, position_x, position_y,
                                           static_cast<unsigned char>(facing), -1,
                                           payload, 3);
        }
        return;
    }

    case TenshiSkillHisouNoKen:
    case TenshiSkillHisouNoKen + SkillStrong:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case TenshiSkillScarletThoughtSword:
    case TenshiSkillScarletThoughtSword + SkillStrong:
        attack_state.skill_index = 7;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 0;
        zero_velocity_acceleration();
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case TenshiSpellFujouDojouNoKen:
    case TenshiSpellSenyuuKourakuNoKen:
    case TenshiSpellMunenMusou:
    case TenshiSpellScarletWeatherRhapsody:
    case TenshiSpellScarletWeatherRhapsody + SpellAirborne:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case TenshiSpellHisouHiHisouNoKen:
    case TenshiSpellTenkeiKishouNoKen:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case TenshiSpellTendouZehiNoKen:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        return;

    case TenshiSpellKanameishiPress:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case FighterStoryIdle:
        return;

    case TenshiMotherEarthPattern: {
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        policy_y = 25.0f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        Character *peer = attack_state.opponent;
        float distance = static_cast<float>((position_x-peer->position_x) / 45.0);
        distance = static_cast<float>(std::fabs(distance));
        policy_x = distance;
        policy_scale = 0.5555555820465088f;
        return;
    }

    case TenshiEarthCalmingStoneAlternatePattern:
        face_opponent_and_flip_horizontal_velocity();
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_0 = 0;
        return;

    case TenshiEarthCalmingStonePattern:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case TenshiWorldOverlookPattern:
    case TenshiWorldOverlookFollowUp:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        return;

    case TenshiScarletWeatherRhapsodyTerrainStage: {
        float payload[3];
        work_float_4 = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        spawn_owned_object_via_manager(TenshiStoryObjectScarletWeatherRhapsody, static_cast<float>(position_x + facing * 30),
                                       static_cast<float>(position_y + 120.0),
                                       static_cast<unsigned char>(facing), 1,
                                       payload, 3);
        return;
    }

    case TenshiStoryCrashLanding:
        zero_velocity_acceleration();
        return;

    case TenshiStoryCameraRise:
        work_short_0 = 0;
        return;

    case FighterStoryEntranceLeap:
    case FighterStoryEntrance:
    case FighterStoryAltEntrance:
        work_short_0 = 0;
        velocity_x = 0;
        velocity_y = -15.0f;
        acceleration_y = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
