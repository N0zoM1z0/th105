// JP1.06a53A1D0: complete independently reviewed Character initializer.
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/youmu/YoumuActions.hpp"

using namespace th105;

void Youmu::finalize_action()
{
    if (phantom_spawn_requested == 0) {
        float payload[3] = {0, 0, 0};
        spawn_owned_object_via_manager(PHANTOM_OBJECT, static_cast<float>(position_x - facing * 600),
                           static_cast<float>(position_y + 100.0),
                           static_cast<unsigned char>(facing), -1, payload, 3);
        phantom_spawn_requested = 1;
    }

    unsigned char hit_reload;
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.0f;
        return;

    case FighterFlight:
        velocity_x = 0;
        work_short_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 95.0f;
        work_float_0 = 14.5f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
    case FighterAttack2A:
    case YoumuAttackFar2A:
    case FighterAttackAAA:
    case FighterAttackAAAA:
    case YoumuAttackAAAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case FighterAttack6A:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case FighterAttack3A:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        return;

    case FighterDashAttackA:
    case FighterAirAttack2A:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case FighterAirAttackA:
    case FighterAirAttack8A:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case FighterAirAttack6A:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        work_float_0 = 0;
        work_short_0 = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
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
        pending_pose.mimic_hit_reload = 1;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
    case FighterShotC:
    case FighterShot6C:
    case FighterShot2C:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterAirShotB:
        attack_state.collision_result = th105::CollisionHitConfirm;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterDashShotB:
        velocity_x = 14.0f;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        acceleration_y = 0;
        pending_pose.mimic_hit_reload = 1;
        return;

    case FighterAirShotC:
    case FighterAirShot6C:
    case FighterAirShot2C:
        acceleration_y = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterDashShotC:
        velocity_x = 14.0f;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        return;

    case YoumuSkillHanshaGekaiZan:
    case YoumuSkillHanshaGekaiZan + SkillStrong:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case YoumuSkillKekkaFuzaZan:
    case YoumuSkillKekkaFuzaZan + SkillStrong:
    case FighterSkillActionFirst + 10:
    case FighterSkillActionFirst + 11:
    case YoumuSkillYorimashiNoBaku:
    case YoumuSkillYorimashiNoBaku + SkillStrong:
    case YoumuSkillAshikiTama:
    case YoumuSkillAshikiTama + SkillStrong:
    case YoumuSkillKushibiHanshin:
    case YoumuSkillKushibiHanshin + SkillStrong:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case YoumuSkillGengetsuZan:
    case YoumuSkillGengetsuZan + SkillStrong:
    case YoumuSkillShoujiRutenZan:
    case YoumuSkillShoujiRutenZan + SkillStrong:
    case YoumuSkillShinshouZan:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case YoumuSkillFushiOriMuken:
    case YoumuSkillFushiOriMuken + SkillStrong: {
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        signed char sequence = skill_levels[5];
        work_flag_0 = 1;
        if (sequence >= 2) {
            select_sequence(static_cast<short>(sequence));
        }
        return;
    }

    case YoumuSkillFushiOriMuken + 4:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        return;

    case YoumuSkillKeiganKen:
    case YoumuSkillKeiganKen + SkillStrong:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case YoumuSkillShinshouZan + SkillStrong:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        pending_pose.mimic_hit_reload = 3;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case YoumuSpellGenseiZan:
    case YoumuSpellMiraiEigouZan:
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        pending_pose.mimic_hit_reload = 1;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case YoumuSpellMeisouZan:
        hit_reload = 5;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = hit_reload;
        pending_pose.mimic_hit_reload = hit_reload;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case YoumuSpellMeishinJikouZan:
        hit_reload = 6;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = hit_reload;
        pending_pose.mimic_hit_reload = hit_reload;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    // Keep the reset-only cases after both hit reloads for VC8 tail merging.
    case YoumuSpellYuumeiNoKurin:
    case YoumuSpellYuumeiGumonji:
    case YoumuSpellOukaSenSen:
    case YoumuSpellJoubutsuTokudatsuZan:
    case YoumuTennyoGaeshiPattern:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        return;

    case YoumuSenSenSankaPattern:
    case YoumuSoumokuJoubutsuZanPatternA:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_0 = 0;
        return;

    case FighterStoryEntrance:
        zero_velocity_acceleration();
        dispatch_indexed_event_member(SystemSoundDash);
        velocity_x = 17.5f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 1.2f;
        return;

    case FighterStoryAltEntrance:
        zero_velocity_acceleration();
        dispatch_indexed_event_member(SystemSoundDash);
        velocity_x = 17.5f;
        work_short_0 = 0;
        velocity_y = 0;
        acceleration_y = 1.2f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
