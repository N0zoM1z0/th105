// 0x00617000: starting state of each action (velocity, hit state, timers).
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/aya/AyaActions.hpp"

using namespace th105;

void Aya::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 5.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -5.5f;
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
    case FighterAttackAA:
    case FighterAttackAAA:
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
        velocity_x = 0;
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
        velocity_x = 17.5f;
        acceleration_y = 0;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        return;

    case FighterAirAttackA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack6A:
        velocity_x = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.collision_result = 0;
        acceleration_y = 0;
        attack_state.remaining_hits = 1;
        speed_0 = 25.0f;
        return;

    case FighterAirAttack2A:
        attack_state.remaining_hits = 1;
        velocity_x = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        count_0 = 0;
        velocity_y = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case FighterAttackAAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        velocity_x = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShotC:
    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case FighterShot2B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        acceleration_y = 0.5f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case FighterDashShotB: {
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 0) {
            velocity_x = 17.5f;
            carry_dash_momentum = 0;
            work_short_0 = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 0;
            attack_state.collision_result = 0;
        }
        float speed = velocity_x - 0.5;
        velocity_x = speed;
        if (speed < 0) {
            velocity_x = 0;
        }
        if (advance_animation()) {
            set_action(FighterStand);
        }
        if (frame_timer == 0 && frame_index == 6) {
            play_character_sound(27);
        }
        return;
    }

    case FighterAirShot4B:
        carry_dash_momentum = 0;
        acceleration_y = 0.35f;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 0;
        return;

    case FighterAirShotC:
    case FighterAirShot2C:
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 1;
        return;

    case FighterAirShot6C:
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        button_held = 0;
        return;

    case FighterDashShotC:
        velocity_y = 0;
        acceleration_y = 0;
        speed_0 = 25.0f;
        attack_state.remaining_hits = 1;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        return;

    case AyaSkillShippuusen:
        attack_state.skill_index = AyaLevelShippuusen;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case AyaSkillShippuusen + SkillAirborne:
        attack_state.skill_index = AyaLevelShippuusen;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case AyaSkillReppuusen:
    case AyaSkillReppuusen + SkillStrong:
        attack_state.skill_index = AyaLevelReppuusen;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case AyaSkillReppuusen + SkillAirborne:
    case AyaSkillReppuusen + SkillAirborneStrong:
        attack_state.skill_index = AyaLevelReppuusen;
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case AyaSkillSlot0Form2:
        attack_state.skill_index = AyaLevelSlot0Form2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        return;

    case AyaSkillShissoufuubi:
    case AyaSkillShissoufuubi + SkillStrong:
    case AyaSkillShissoufuubi + SkillAirborne:
    case AyaSkillShissoufuubi + SkillAirborneStrong:
        attack_state.skill_index = AyaLevelShissoufuubi;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case AyaSkillShissouYuubi:
    case AyaSkillShissouYuubi + SkillStrong:
    case AyaSkillShissouYuubi + SkillAirborne:
    case AyaSkillShissouYuubi + SkillAirborneStrong:
        attack_state.skill_index = NoSkillIndex;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case AyaSkillShissouYuubi + SkillFollowUp:
        attack_state.skill_index = NoSkillIndex;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        return;

    case AyaSkillTenguNameshi:
    case AyaSkillTenguNameshi + SkillStrong:
    case AyaSkillTenguNameshi + SkillAirborne:
    case AyaSkillTenguNameshi + SkillAirborneStrong:
        attack_state.skill_index = AyaLevelTenguNameshi;
        zero_velocity_acceleration();
        attack_state.collision_result = CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case AyaSkillTenguTachiTsumuji:
        attack_state.skill_index = AyaLevelTenguTachiTsumuji;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_x *= 0.25;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        velocity_y *= 0.25;
        return;

    case AyaSkillTenguDownburst:
        attack_state.skill_index = AyaLevelTenguDownburst;
        attack_state.remaining_hits = 1;
        velocity_x = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        return;

    case AyaSkillTenguDownburst + SkillStrong:
        velocity_x = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        velocity_y = 0;
        attack_state.skill_index = AyaLevelTenguDownburst;
        return;

    case AyaSkillTenguDrum:
    case AyaSkillTenguDrum + SkillStrong:
    case AyaSkillTenguDrum + SkillAirborne:
    case AyaSkillTenguDrum + SkillAirborneStrong:
        attack_state.skill_index = AyaLevelTenguDrum;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case AyaSkillTenguDrum + SkillFollowUp:
        attack_state.skill_index = AyaLevelTenguDrum;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        return;

    case AyaSkillAnyaNoTsubute:
    case AyaSkillAnyaNoTsubute + SkillStrong:
        attack_state.skill_index = AyaLevelAnyaNoTsubute;
        work_short_0 = 0;
        work_short_1 = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        return;

    case AyaSkillKamaitachiVeiling:
    case AyaSkillKamaitachiVeiling + SkillAirborne:
        attack_state.skill_index = AyaLevelKamaitachiVeiling;
        work_short_0 = 0;
        work_short_1 = 0;
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        return;

    case AyaSpellMomijiSenpuu:
    case AyaSpellTensonKourin:
    case AyaSpellNingenKinsei:
    case AyaSpellUnlisted204:
    case AyaSpellTenguDouKaifuu:
    case AyaSpellKamaitachiBailing:
    case AyaSpellKamaitachiBailing + SpellAirborne:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case AyaSpellTenguMacroburst:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        acceleration_y = 0;
        work_short_0 = 0;
        velocity_x *= 0.25;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        velocity_y *= 0.25;
        return;

    case AyaSpellGensouFuubi:
        delay_0 = 0;
        steer_0 = 0;
        count_1 = 0;
        delay_2 = 0;
        count_3 = 0;
        count_4 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        zero_velocity_acceleration();
        return;

    case AyaSpellSarutahikoGuidance:
    case AyaSpellSarutahikoGuidance + SpellAirborne:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        return;

    case AyaSarutahikoGuidancePattern:
    case AyaHyouyouSenPatternA:
    case AyaHyouyouSenPatternB:
    case AyaToriiTsumujiPattern:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        zero_velocity_acceleration();
        return;

    case AyaGensouFuubiPattern:
        angle_0 = 0;
        flag_0 = 0;
        angle_1 = 0;
        count_1 = 0;
        work_float_2 = 0;
        delay_2 = 0;
        work_float_3 = 0;
        count_3 = 0;
        interval_4 = 0;
        work_float_4 = 0;
        zero_velocity_acceleration();
        return;

    case AyaStoryDownburst:
        zero_velocity_acceleration();
        return;

    case FighterStoryEntrance:
        zero_velocity_acceleration();
        velocity_x = 6.0f;
        velocity_y = -30.0f;
        work_short_0 = 0;
        play_character_sound(14);
        return;

    case FighterStoryAltEntrance:
        zero_velocity_acceleration();
        velocity_x = 6.0f;
        velocity_y = -30.0f;
        work_short_0 = 0;
        play_character_sound(14);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
