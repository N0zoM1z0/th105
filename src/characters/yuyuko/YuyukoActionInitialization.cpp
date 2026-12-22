// JP1.06a56C840: complete target-reviewed action initializer.
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"

using namespace th105;

void Yuyuko::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.0f;
        return;

    case FighterFlight:
        work_short_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 9.0f;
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
        velocity_x = 12.0f;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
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
        attack_state.remaining_hits = 4;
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
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttackAAA:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot2B:
    case FighterShotC:
    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
        work_short_3 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotB:
        velocity_x = 14.5f;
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

    case FighterAirShotC:
    case FighterAirShot2C:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot6C:
        work_short_2 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotC:
        velocity_x = 15.0f;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case YuyukoSkillYuukochou:
    case YuyukoSkillYuukochou + SkillStrong:
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case YuyukoSkillYuukochou + SkillAirborne:
    case YuyukoSkillYuukochou + SkillAirborneStrong:
        attack_state.skill_index = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case YuyukoSkillKoushiNoRei:
    case YuyukoSkillKoushiNoRei + SkillStrong:
        attack_state.skill_index = 4;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case YuyukoSkillKoushiNoRei + SkillAirborne:
    case YuyukoSkillKoushiNoRei + SkillAirborneStrong:
        attack_state.skill_index = 4;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case YuyukoSkillSphereBloom:
    case YuyukoSkillSphereBloom + SkillStrong:
        attack_state.skill_index = 8;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        return;

    case YuyukoSkillSphereBloom + SkillAirborne:
    case YuyukoSkillSphereBloom + SkillAirborneStrong:
        velocity_x *= 0.2f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.skill_index = 8;
        attack_state.collision_result = th105::CollisionHitConfirm;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        work_float_1 = 0;
        return;

    case YuyukoSkillMishouNoHikari:
    case YuyukoSkillMishouNoHikari + SkillStrong:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case YuyukoSkillMishouNoHikari + SkillAirborne:
    case YuyukoSkillMishouNoHikari + SkillAirborneStrong:
        velocity_x *= 0.2f;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.skill_index = 1;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        return;

    case YuyukoSkillAgehaYari:
    case YuyukoSkillAgehaYari + SkillStrong:
        attack_state.skill_index = 5;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case YuyukoSkillShikkaiHoukou:
    case YuyukoSkillShikkaiHoukou + SkillStrong:
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case YuyukoSkillYuureiNoKanmitsu:
    case YuyukoSkillYuureiNoKanmitsu + SkillStrong:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case YuyukoSkillYuureiNoKanmitsu + SkillAirborne:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        return;

    case YuyukoSkillKochouYumeNoMai:
    case YuyukoSkillKochouYumeNoMai + SkillStrong:
        attack_state.skill_index = 3;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case YuyukoSkillKochouYumeNoMai + SkillAirborne:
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

    case YuyukoSkillSakasaByoubu:
    case YuyukoSkillSakasaByoubu + SkillStrong:
    case YuyukoSkillSakasaByoubu + SkillAirborne:
        attack_state.skill_index = 7;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case YuyukoSpellGhastlyDream:
    case YuyukoSpellMujuNoYume:
    case YuyukoSpellMujuPromissoryNote:
    case YuyukoSpellChouNoHane:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YuyukoSpellYomotsuHirasaka:
    case YuyukoSpellGensoukyouYomigaeri:
    case YuyukoSpellYuugaYuugatou:
    case FighterSpellActionFirst + 10:
    case FighterSpellActionFirst + 11:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YuyukoSpellYomotsuHirasaka + SpellAirborne:
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        velocity_x *= 0.2f;
        return;

    case YuyukoSpellKashoNoEimin:
        work_short_0 = 0;
        work_float_1 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YuyukoSpellAgehaShisou:
    case YuyukoSpellAgehaShisou + SpellAirborne:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case FighterSpellActionFirst + 12:
    case FighterSpellActionFirst + 15:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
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
        zero_velocity_acceleration();
        return;

    case FighterStoryWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterStoryWalkBackward:
        velocity_x = -6.0f;
        return;

    case FighterStoryDashBack:
        velocity_x = 0;
        work_short_0 = 0;
        return;

    case FighterStoryLand:
        work_short_0 = 0;
        return;

    case YuyukoMeikaiMysterySpotPattern:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case YuyukoChouNoHanePatternA:
    case ENTER_STORY_HOVER:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_0 = 0;
        return;

    case YuyukoChouNoHanePatternB:
        velocity_x = 4.0f;
        work_short_0 = 0;
        return;

    case YuyukoChouNoHanePatternC:
        work_short_0 = 0;
        velocity_x = -4.0f;
        return;

    case STORY_HOVER:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_short_0 = 0;
        work_float_1 = position_y;
        work_float_2 = 0;
        return;

    case FighterStoryEntrance:
        work_short_0 = 0;
        dispatch_character_wave_handle(50);
        return;

    case FighterStoryAltEntrance:
        work_short_0 = 0;
        dispatch_character_wave_handle(50);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
