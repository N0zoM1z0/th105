#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"

using namespace th105;

// 0x0056C840: starting state of each action (velocity, hit state, timers).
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
        count_3 = 0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        speed_0 = 9.0f;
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
        button_held = 1;
        return;

    case FighterAirAttack2A:
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        count_0 = 0;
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
        button_held = 1;
        return;

    case FighterShot2B:
    case FighterShotC:
    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        button_held = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
        work_short_3 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        button_held = 1;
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
        button_held = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot6C:
        work_short_2 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        button_held = 1;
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
        attack_state.skill_index = YuyukoLevelYuukochou;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case YuyukoSkillYuukochou + SkillAirborne:
    case YuyukoSkillYuukochou + SkillAirborneStrong:
        attack_state.skill_index = YuyukoLevelYuukochou;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case YuyukoSkillKoushiNoRei:
    case YuyukoSkillKoushiNoRei + SkillStrong:
        attack_state.skill_index = YuyukoLevelKoushiNoRei;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case YuyukoSkillKoushiNoRei + SkillAirborne:
    case YuyukoSkillKoushiNoRei + SkillAirborneStrong:
        attack_state.skill_index = YuyukoLevelKoushiNoRei;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case YuyukoSkillSphereBloom:
    case YuyukoSkillSphereBloom + SkillStrong:
        attack_state.skill_index = YuyukoLevelSphereBloom;
        zero_velocity_acceleration();
        attack_state.collision_result = CollisionHitConfirm;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_float_1 = 0;
        return;

    case YuyukoSkillSphereBloom + SkillAirborne:
    case YuyukoSkillSphereBloom + SkillAirborneStrong:
        velocity_x *= 0.2f;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.skill_index = YuyukoLevelSphereBloom;
        attack_state.collision_result = CollisionHitConfirm;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        work_float_1 = 0;
        return;

    case YuyukoSkillMishouNoHikari:
    case YuyukoSkillMishouNoHikari + SkillStrong:
        attack_state.skill_index = YuyukoLevelMishouNoHikari;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case YuyukoSkillMishouNoHikari + SkillAirborne:
    case YuyukoSkillMishouNoHikari + SkillAirborneStrong:
        velocity_x *= 0.2f;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.skill_index = YuyukoLevelMishouNoHikari;
        velocity_y *= 0.2f;
        acceleration_y = 0;
        return;

    case YuyukoSkillAgehaYari:
    case YuyukoSkillAgehaYari + SkillStrong:
        attack_state.skill_index = YuyukoLevelAgehaYari;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case YuyukoSkillShikkaiHoukou:
    case YuyukoSkillShikkaiHoukou + SkillStrong:
        attack_state.skill_index = YuyukoLevelShikkaiHoukou;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 0;
        return;

    case YuyukoSkillYuureiNoKanmitsu:
    case YuyukoSkillYuureiNoKanmitsu + SkillStrong:
        attack_state.skill_index = YuyukoLevelYuureiNoKanmitsu;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        return;

    case YuyukoSkillYuureiNoKanmitsu + SkillAirborne:
        attack_state.skill_index = YuyukoLevelShikkaiHoukou;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        button_held = 0;
        return;

    case YuyukoSkillKochouYumeNoMai:
    case YuyukoSkillKochouYumeNoMai + SkillStrong:
        attack_state.skill_index = YuyukoLevelKochouYumeNoMai;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case YuyukoSkillKochouYumeNoMai + SkillAirborne:
        attack_state.skill_index = YuyukoLevelKochouYumeNoMai;
        work_short_3 = 0;
        work_short_1 = 0;
        acceleration_y = 0;
        count_0 = 0;
        attack_state.collision_result = 0;
        button_held = 1;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case YuyukoSkillSakasaByoubu:
    case YuyukoSkillSakasaByoubu + SkillStrong:
    case YuyukoSkillSakasaByoubu + SkillAirborne:
        attack_state.skill_index = YuyukoLevelSakasaByoubu;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        button_held = 1;
        return;

    case FighterSkillActionLast:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        count_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case YuyukoSpellGhastlyDream:
    case YuyukoSpellMujuNoYume:
    case YuyukoSpellMujuPromissoryNote:
    case YuyukoSpellChouNoHane:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YuyukoSpellYomotsuHirasaka:
    case YuyukoSpellGensoukyouYomigaeri:
    case YuyukoSpellYuugaYuugatou:
    case YuyukoSpellUnlisted210:
    case YuyukoSpellUnlisted211:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YuyukoSpellYomotsuHirasaka + SpellAirborne:
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_y *= 0.2f;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        velocity_x *= 0.2f;
        return;

    case YuyukoSpellKashoNoEimin:
        flag_0 = 0;
        work_float_1 = 0;
        count_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YuyukoSpellAgehaShisou:
    case YuyukoSpellAgehaShisou + SpellAirborne:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        return;

    case YuyukoSpellUnlisted212:
    case YuyukoSpellUnlisted215:
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        button_held = 1;
        return;

    case YuyukoSpellUnlisted213:
        attack_state.collision_result = 0;
        button_held = 1;
        return;

    case FighterStoryIdle:
        return;

    case FighterStoryJump:
    case FighterStoryJumpForward:
    case FighterStoryJumpBack:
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
        count_0 = 0;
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
        saved_y_1 = position_y;
        radius_2 = 0;
        return;

    case FighterStoryEntrance:
        work_short_0 = 0;
        play_character_sound(50);
        return;

    case FighterStoryAltEntrance:
        work_short_0 = 0;
        play_character_sound(50);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
