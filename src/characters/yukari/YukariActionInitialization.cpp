// JP1.06a58A4F0: complete target-reviewed action initialization.
#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/yukari/YukariActions.hpp"

using namespace th105;

void Yukari::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.5f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.5f;
        return;

    case FighterAirHit:
        work_short_0 = 0;
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        if (velocity_x>0.0f) {
            work_short_0 = 1;
        }
        if (velocity_x < 0.0f) {
            work_short_0 = -1;
        }
        rotation_z = 0;
        return;

    case FighterAirHitLaunched:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.5f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case FighterAirHitHeavyFall:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 1.3f;
        rotation_z = 0;
        return;

    case FighterAirHitBlownBack:
    case FighterAirHitBlownBackGroundBounce:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case FighterAirHitLaunchedWallBounce:
    case FighterAirHitBlownBackWallBounce:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        rotation_z = 0;
        return;

    case FighterWallSlam:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        ++work_short_0;
        attack_state.hit_stop = 5;
        default_center_x = 0;
        default_center_y = 85;
        emit_effect(CommonEffectWallImpact, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectWallBound, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        center_x = default_center_x;
        center_y = default_center_y;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(6.0f);
        dispatch_indexed_event_member(SystemSoundImpact);
        rotation_z = 0;
        return;

    case FighterAirHitSpinning:
        default_center_x = 0;
        velocity_x = -attack_state.hit_velocity_x;
        default_center_y = 85;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        center_x = 0;
        center_y = 85.0f;
        rotation_z = 0;
        return;

    case FighterWallBounce:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        ++work_short_0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(4.0f);
        dispatch_indexed_event_member(SystemSoundImpact);
        emit_effect(CommonEffectWallImpact, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectWallBound, static_cast<float>(position_x - facing * 50),
                    static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        rotation_z = 0;
        return;

    case FighterGroundBounce:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i) {
            emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        }
        if (recovery_effect_spawned == 0) {
            recovery_effect_spawned = 1;
            spawn_owned_object_via_manager(RECOVERY_EFFECT, position_x, position_y, static_cast<unsigned char>(facing), 1, 0, 0);
        }
        emit_effect(CommonEffectGroundBound, position_x, 0, static_cast<unsigned char>(facing), -1);
        rotation_z = 0;
        return;

    case FighterAirGuardCrush:
        velocity_x = -10.0f;
        velocity_y = 14.0f;
        acceleration_y = 0.5f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case FighterFlight:
        reset_transform();
        velocity_x = 0;
        velocity_y = 0;
        work_short_3 = 0;
        acceleration_y = 0.6f;
        center_x = 0;
        center_y = 115.0f;
        work_float_0 = 10.0f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
        if (frame_timer == 0 && frame_index == 0) {
            if (carry_dash_momentum == 0) {
                zero_velocity_acceleration();
            }
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (carry_dash_momentum != 0) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0) {
                velocity_x = 0;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
        }
        if (frame_timer == 0 && frame_index == 3) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;

    case FighterAttackFarA:
    case FighterAttack2A:
    case FighterAttackAA:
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
        velocity_y = 0;
        acceleration_y = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_flag_0 = 1;
        return;

    case FighterDashAttackA:
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttackA:
    case FighterAirAttack6A:
    case FighterAirAttack8A:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttack2A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case FighterAirDiveAttack:
        velocity_x = 15.0f;
        work_short_0 = 0;
        acceleration_y = 0.5f;
        attack_state.collision_result = 0;
        center_x = 0;
        attack_state.remaining_hits = 3;
        center_y = 105.0f;
        return;

    case FighterAttackAAA:
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttackAAAA:
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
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
    case FighterShotC:
    case FighterShot6C:
    case FighterShot2C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot2B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_float_1 = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case FighterAirShotB:
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirShot2B:
        work_float_1 = 0;
        acceleration_y = 0;
        velocity_x *= 0.1f;
        velocity_y *= 0.1f;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_2 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterDashShotB:
    case FighterDashShotC:
        velocity_x = 12.5f;
        velocity_y = 0;
        acceleration_y = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirShotC:
    case FighterAirShot6C:
    case FighterAirShot2C:
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        work_short_4 = 0;
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case YukariSkillTamatebako:
    case YukariSkillTamatebako + SkillStrong:
    case YukariSkillTamatebako + SkillAirborne:
    case YukariSkillTamatebako + SkillAirborneStrong:
        attack_state.skill_index = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case YukariSkillItarutokoroSeizan:
    case YukariSkillItarutokoroSeizan + SkillStrong:
        attack_state.skill_index = 4;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case YukariSkillMiwakuNoEsa:
    case YukariSkillMiwakuNoEsa + SkillStrong:
        attack_state.skill_index = 8;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_3 = 0;
        work_short_1 = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case YukariSkillZenjiYouchou:
    case YukariSkillZenjiYouchou + SkillStrong:
        attack_state.skill_index = 1;
        work_short_0 = 0;
        attack_state.remaining_hits = 4;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        if (current_action == YukariSkillZenjiYouchou && skill_levels[1] >= 4) {
            melee_invulnerable_time = 2;
        }
        return;

    case YukariSkillZenjiYouchou + SkillAirborne:
    case YukariSkillZenjiYouchou + SkillAirborneStrong:
        attack_state.skill_index = 1;
        attack_state.collision_result = 0;
        velocity_x *= 0.25;
        velocity_y *= 0.25;
        return;

    case YukariSkillGensouManjiGasa:
    case YukariSkillGensouManjiGasa + SkillStrong:
        attack_state.skill_index = 5;
        work_short_0 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case OPEN_CAPTURE_GAP:
    case OPEN_RELEASE_GAP:
    case OPEN_AIR_CAPTURE_GAP:
    case OPEN_AIR_RELEASE_GAP:
        attack_state.skill_index = 2;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case CAST_PAIRED_ORB_B:
    case CAST_PAIRED_ORB_C:
        attack_state.skill_index = 6;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 1;
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case CAST_AIR_PAIRED_ORB_B:
    case CAST_AIR_PAIRED_ORB_C:
        attack_state.skill_index = 6;
        zero_velocity_acceleration();
        attack_state.collision_result = th105::CollisionHitConfirm;
        carry_dash_momentum = 0;
        return;

    case YukariSkillGensouKyousouAna:
    case YukariSkillGensouKyousouAna + SkillStrong:
        attack_state.skill_index = 3;
        zero_velocity_acceleration();
        work_float_1 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case YukariSkillGensouKyousouAna + SkillAirborne:
    case YukariSkillGensouKyousouAna + SkillAirborneStrong:
        attack_state.skill_index = 3;
        zero_velocity_acceleration();
        work_float_1 = 0;
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        return;

    case YukariSkillNikutaiBunkaiKi:
        attack_state.skill_index = 7;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case YukariSkillNikutaiBunkaiKi + SkillStrong:
        attack_state.skill_index = 7;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 10;
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_flag_0 = 1;
        return;

    case YukariSpellShijuuKekkai:
    case YukariSpellRanYakumo:
    case YukariSpellDimensionBoundary:
    case YukariSpellCharmingShijuuKekkai:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YukariSpellChen:
    case YukariSpellKyakkanKekkai:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YukariSpellHikouchuuNest:
    case YukariSpellHikouchuuNest + SpellAirborne:
        work_float_0 = 0;
        work_short_0 = 0;
        work_short_4 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case YukariSpellAddictiveBait:
    case YukariFrenziedFlyerPattern:
    case CAST_STORY_EDGE_BARRAGE:
    case STORY_FINALE:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        return;

    case YukariSpellAbandonedStation:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        return;

    case FighterStoryIdle:
    case FighterStoryJump:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        acceleration_y = 0.25f;
        return;

    case FighterStoryDashBack:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case YukariDopplerEffectPattern:
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        zero_velocity_acceleration();
        return;

    case YukariSplitEverythingPatternA:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_4 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case YukariSplitEverythingPatternB:
        zero_velocity_acceleration();
        work_short_0 = 0;
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 10;
        return;

    case CAST_STORY_AMBUSH:
        work_short_0 = 0;
        work_short_4 = 0;
        attack_state.collision_result = 0;
        return;

    case FighterStoryEntrance: {
        float payload[3];
        zero_velocity_acceleration();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        spawn_owned_object_via_manager(YukariStoryObjectEntrance, 360.0f, 100.0f, static_cast<unsigned char>(facing), -1,
                                       payload, 3);
        dispatch_character_wave_handle(1);
        return;
    }

    case FighterStoryAltEntrance: {
        float payload[3];
        zero_velocity_acceleration();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        work_short_0 = 0;
        spawn_owned_object_via_manager(YukariStoryObjectEntrance, 920.0f, 100.0f, static_cast<unsigned char>(facing), -1,
                                       payload, 3);
        dispatch_character_wave_handle(1);
        return;
    }

    default:
        initialize_common_action_entry();
        return;
    }
}
