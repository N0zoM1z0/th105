#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/collision/Collision.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"

using namespace th105;

void Alice::finalize_action()
{
    int action = static_cast<short>(current_action);

    if (action <= FighterSkillActionFirst) {
        if (action != FighterSkillActionFirst) {
            switch (current_action) {
            case FighterWalkForward:
                velocity_x = 6.0f;
                return;

            case FighterWalkBackward:
                velocity_x = -6.0f;
                return;

            case FighterGetUpForward:
                zero_velocity_acceleration();
                velocity_x = 15.0f;
                return;

            case FighterGetUpBack:
            zero_velocity_acceleration();
            velocity_x = -15.0f;
            return;

            case FighterFlight:
            reset_transform();
            velocity_x = 0.0f;
            work_short_3 = 0;
            velocity_y = 0.0f;
            acceleration_y = 0.6000000238418579f;
            center_x = 0.0f;
            center_y = 95.0f;
            work_float_0 = 12.0f;
            work_float_4 = 0.0f;
            return;

            case FighterAttackA:
            case FighterAttack2A:
            case FighterAttackAAA:
            if (!carry_dash_momentum)
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            return;

            case FighterAttackFarA:
            case FighterAttack6A:
            if (!carry_dash_momentum)
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            return;

            case FighterAttack3A:
            carry_dash_momentum = 0;
            attack_state.remaining_hits = 0;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            return;

            case FighterDashAttackA:
            velocity_y = 0.0f;
            velocity_x = 15.0f;
            acceleration_y = 0.0f;
            // fall through
            case FighterAttackAA:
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
            attack_state.collision_result = 0;
            velocity_x = static_cast<float>(velocity_x * 0.25f);
            velocity_y = static_cast<float>(0.25f * velocity_y);
            return;

            case FighterAirAttack2A:
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.remaining_hits = 4;
            return;

            case FighterAirAttack8A:
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.remaining_hits = 4;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.0f;
            return;

            case FighterAirDiveAttack:
            velocity_x = 0.0f;
            work_short_0 = 0;
            velocity_y = 0.0f;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 99;
            acceleration_y = 0.5f;
            return;

            case FighterAttackAAAA:
            zero_velocity_acceleration();
            carry_dash_momentum = 0;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            work_flag_0 = 1;
            return;

            case FighterShotB:
            case FighterShot6B:
            case FighterShotC:
            case FighterShot6C:
            case FighterShot2C:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            work_flag_0 = 1;
            return;

            case FighterShot2B:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            return;

            case FighterAirShotB:
            case FighterAirShot2B:
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            work_short_4 = 0;
            work_flag_0 = 1;
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.6000000238418579f;
            return;

            case FighterDashShotB:
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            if (velocity_x < 7.5)
            velocity_x = 7.5f;
            return;

            case FighterAirShot4B:
            carry_dash_momentum = 0;
            acceleration_y = 0.3499999940395355f;
            work_short_0 = 0;
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            return;

            case FighterAirShotC:
            case FighterAirShot6C:
            case FighterAirShot2C:
            attack_state.collision_result = 0;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.5f;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            work_flag_0 = 1;
            return;

            case FighterDashShotC:
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            if (velocity_x < 10.0f)
            velocity_x = 10.0f;
            return;

            default:
                break;
            }
        } else {
            attack_state.collision_result = th105::CollisionHitConfirm;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            return;
        }
    } else {
        if (action <= FighterStoryEntrance) {
            switch (current_action) {
                case AliceSkillNingyouSousou + SkillStrong:
                case AliceSkillNingyouKisou:
                case AliceSkillNingyouKisou + SkillStrong:
                case AliceSkillNingyouOkisou:
                case AliceSkillNingyouOkisou + SkillStrong:
                attack_state.collision_result = th105::CollisionHitConfirm;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case AliceSkillNingyouKisou + SkillAirborne:
                case AliceSkillNingyouKisou + SkillAirborneStrong:
                acceleration_y = 0.0f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                velocity_x = static_cast<float>(velocity_x * 0.25f);
                velocity_y = static_cast<float>(0.25f * velocity_y);
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case AliceSkillNingyouMusou:
                case AliceSkillNingyouMusou + SkillStrong:
                case AliceSkillNingyouMusou + SkillAirborne:
                case AliceSkillNingyouMusou + SkillAirborneStrong:
                case AliceSkillNingyouKasou:
                case AliceSkillNingyouKasou + SkillStrong:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                work_flag_0 = 1;
                return;

                case AliceSkillOoedoKarakuriDoll:
                case AliceSkillOoedoKarakuriDoll + SkillStrong:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_flag_0 = 1;
                return;

                case AliceSkillNingyouOkisou + SkillAirborne:
                case AliceSkillNingyouOkisou + SkillAirborneStrong:
                acceleration_y = 0.0f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                velocity_x = static_cast<float>(velocity_x * 0.2f);
                velocity_y = static_cast<float>(0.2f * velocity_y);
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case AliceSkillNingyouSensou:
                case AliceSkillNingyouSensou + SkillStrong:
                case SUMMON_ORBIT_DOLL:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case AliceSkillNingyouSensou + SkillAirborne:
                case AliceSkillNingyouSensou + SkillAirborneStrong:
                attack_state.collision_result = 0;
                velocity_x = static_cast<float>(velocity_x * 0.25f);
                velocity_y = static_cast<float>(0.25f * velocity_y);
                acceleration_y = 0.5f;
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case COMMAND_PLACED_DOLLS:
                case FIRE_DOLL_CHAIN:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                return;

                case COMMAND_ONE_ORBIT_DOLL:
                case COMMAND_ALL_ORBIT_DOLLS:
                attack_state.collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                orbit_doll_command_pending = 1;
                return;

                case AliceSpellArtfulSacrifice:
                case AliceSpellLittleLegion:
                case AliceSpellReturnInanimateness:
                case AliceSpellDollsWar:
                case AliceSpellHollandDoll:
                case AliceSpellFutureBunraku:
                case SPELL_COMMAND_PLACED_DOLLS:
                work_short_0 = 0;
                work_short_1 = 0;
                attack_state.collision_result = th105::CollisionHitConfirm;
                zero_velocity_acceleration();
                return;

                case AliceSpellShanghaiDoll:
                case AliceSpellHouraiDoll:
                case AliceSpellSeekerDolls:
                attack_state.collision_result = th105::CollisionHitConfirm;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                orbit_doll_command_pending = 1;
                return;

                case AliceSuicideSquadPatternA:
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;

                case AliceSuicideSquadPatternB:
                zero_velocity_acceleration();
                work_short_0 = 1;
                return;

                case AliceSoldierOfCrossPatternA:
                case AliceSoldierOfCrossPatternB:
                case AliceSoullessFolkDancePattern:
                zero_velocity_acceleration();
                return;

            case FighterStoryEntrance:
                zero_velocity_acceleration();
                dispatch_indexed_event_member(SystemSoundDash);
                velocity_x = 12.0f;
                work_short_0 = 0;
                velocity_y = 0.0f;
                acceleration_y = 0.5f;
                return;

            default:
                break;
            }
        } else if (action == FighterStoryAltEntrance) {
            zero_velocity_acceleration();
            dispatch_indexed_event_member(SystemSoundDash);
            velocity_x = 12.0f;
            work_short_0 = 0;
            velocity_y = 0.0f;
            acceleration_y = 0.5f;
            return;
        }

    }

    initialize_common_action_entry();
}
