#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/udonge/UdongeActions.hpp"

using namespace th105;

// JP1.06a 0x005D0E60 Udonge action entry: one switch; the 404 and 650 epilogue scheduling remains nonexact.
// Evidence and finite controls: docs/UDONGE_ACTION_ENTRY_2026_10_24.md.
void Udonge::finalize_action()
{
    float payload[3];
        switch (current_action) {
        case FighterWalkForward: velocity_x=4.0f; return;
        case FighterWalkBackward: velocity_x=-4.0f; return;
        case FighterStandingHitFirst:
        case FighterAlternateStandingHitFirst + 1:
        case FighterCrouchingHitFirst + 1:
            velocity_x = -15.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterStandingHitFirst + 1:
            velocity_x = -20.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterStandingHitFirst + 3: work_short_0=0; work_short_1=0;
        case FighterStandingHitFirst + 2:
            velocity_x = -25.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterStandingHitFirst + 4:
        case FighterAlternateStandingHitFirst + 4:
        case FighterCrouchingHitFirst + 4:
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterStandingHitFirst + 5:
        case FighterAlternateStandingHitFirst + 2:
        case FighterAlternateStandingHitFirst + 5:
        case FighterCrouchingHitFirst + 2:
        case FighterCrouchingHitFirst + 5:
            velocity_x = -20.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterAlternateStandingHitFirst:
        case FighterCrouchingHitFirst:
            velocity_x = -10.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterAlternateStandingHitFirst + 3:
        case FighterCrouchingHitFirst + 3:
            work_short_0 = 0;
            work_short_1 = 0;
            velocity_x = -25.0f;
            velocity_y = 0.0f;
            attack_state.hit_velocity_x = 0.0f;
            attack_state.hit_velocity_y = 0.0f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterAirHit:
            work_short_0=0; velocity_x=-attack_state.hit_velocity_x; velocity_y=attack_state.hit_velocity_y; acceleration_y=0.8f;
            if (velocity_x>0.0f) work_short_0=1;
            if (velocity_x<0.0f) work_short_0=-1;
            rotation_z=0.0f; reset_action_visual_state(); return;
        case FighterAirHitLaunched:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 0.5f;
            work_short_0 = 7;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterAirHitHeavyFall:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 1.3f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterAirHitBlownBack: case FighterAirHitBlownBackGroundBounce:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 0.8f;
            work_short_0 = 7;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterAirHitLaunchedWallBounce: case FighterAirHitBlownBackWallBounce:
            velocity_x = -attack_state.hit_velocity_x;
            velocity_y = attack_state.hit_velocity_y;
            acceleration_y = 0.8f;
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterWallSlam: {
            advance_secondary_event_effect_cycle();
            int n=5;
            do {
                emit_effect(CommonEffectSmallOrb, position_x,
                            static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1);
            } while (--n);
            ++work_short_0;
            center_x = static_cast<float>(default_center_x);
            center_y = static_cast<float>(default_center_y);
            attack_state.hit_stop = 5;
            emit_effect(CommonEffectWallImpact, position_x - facing * 50,
                        static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing),
                        1);
            emit_effect(CommonEffectWallBound, position_x - facing * 50,
                        static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing),
                        1);
            velocity_x=0.0f; velocity_y=0.0f; acceleration_y=0.0f;
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(SystemSoundImpact);
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        }
        case FighterAirHitSpinning:
            velocity_x=-attack_state.hit_velocity_x; velocity_y=attack_state.hit_velocity_y; acceleration_y=0.8f;
            center_x = static_cast<float>(default_center_x);
            center_y = static_cast<float>(default_center_y);
            rotation_z = 0.0f;
            reset_action_visual_state();
            return;
        case FighterWallBounce: {
            advance_secondary_event_effect_cycle();
            int n=5;
            do { emit_effect(CommonEffectSmallOrb,position_x,position_y,static_cast<unsigned char>(facing),1); } while (--n);
            ++work_short_0; velocity_x=0.0f; velocity_y=0.0f; acceleration_y=0.0f;
            publish_battle_layout_scalar(4.0f); dispatch_indexed_event_member(SystemSoundImpact);
            emit_effect(CommonEffectWallImpact, position_x - facing * 50,
                        static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing),
                        1);
            emit_effect(CommonEffectWallBound, position_x - facing * 50,
                        static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing),
                        1);
            rotation_z=0.0f; reset_action_visual_state(); return;
        }
        case FighterGroundBounce: {
            advance_secondary_event_effect_cycle();
            emit_effect(CommonEffectGroundBound, position_x, 0.0f,
                        static_cast<unsigned char>(facing), -1);
            int n=5;
            do {
                emit_effect(CommonEffectSmallOrb, position_x,
                            static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1);
            } while (--n);
            rotation_z=0.0f; reset_action_visual_state(); return;
        }
        case FighterGroundImpact: {
            advance_secondary_event_effect_cycle();
            emit_effect(CommonEffectGroundBound, position_x, 0.0f,
                        static_cast<unsigned char>(facing), -1);
            int n=5;
            do { emit_effect(CommonEffectSmallOrb,position_x,position_y,static_cast<unsigned char>(facing),1); } while (--n);
            rotation_z=0.0f; reset_action_visual_state(); return;
        }
        case FighterKnockedDown:
            zero_velocity_acceleration(); air_action_count=0; work_short_0=0; reset_action_visual_state(); return;
        case FighterDefeated:
            zero_velocity_acceleration(); work_float_0=0.0f; work_float_1=0.0f; work_float_2=0.0f;
            air_action_count=0; work_float_3=0.0f; work_short_0=0; work_short_1=0; work_float_4=0.0f;
            work_short_2=0; work_short_3=0; work_short_4=0; return;
        case FighterGroundStagger:
            velocity_x=-11.0f; work_short_0=0; velocity_y=0.0f; rotation_z=0.0f; reset_action_visual_state(); return;
        case FighterGroundGuardCrush: case FighterGroundGuardCrushAlternate:
            velocity_x=-12.0f; work_short_0=0; velocity_y=0.0f; rotation_z=0.0f; reset_action_visual_state(); return;
        case FighterAirGuardCrush:
            velocity_x=-10.0f; velocity_y=14.0f; acceleration_y=0.5f; rotation_z=0.0f; reset_action_visual_state(); return;
        case FighterStoryCardCrush:
            velocity_x=-10.0f; velocity_y=14.0f; acceleration_y=0.5f; reset_action_visual_state(); return;
        case FighterFlight:
            velocity_x=0.0f; work_short_3=0; velocity_y=0.0f; acceleration_y=0.6f;
            center_x=0.0f; center_y=95.0f; work_float_0=9.0f; work_float_4=0.0f; return;
        case FighterAttackA: case FighterAttackFarA:
            if (!static_cast<unsigned char>(carry_dash_momentum))
                zero_velocity_acceleration();
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            return;
        case FighterAttack6A:
            if (!static_cast<unsigned char>(carry_dash_momentum))
                zero_velocity_acceleration();
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case FighterAttack2A: case FighterAttackAAA: case FighterAttackAAAA:
            if (!static_cast<unsigned char>(carry_dash_momentum))
                zero_velocity_acceleration();
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            return;
        case FighterAttack3A:
            carry_dash_momentum = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_flag_0 = 1;
            return;
        case FighterDashAttackA: velocity_y=0.0f; velocity_x=12.5f; acceleration_y=0.0f;
        case FighterAttackAA: carry_dash_momentum=0; attack_state.collision_result=0; attack_state.remaining_hits=1; return;
        case FighterAirAttackA: work_short_0=0; attack_state.collision_result=0; attack_state.remaining_hits=1; return;
        case FighterAirAttack6A:
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            work_flag_0 = 1;
            velocity_x *= 0.2f;
            velocity_y = 0.2f * velocity_y;
            acceleration_y = 0.0f;
            return;
        case FighterAirAttack2A: {
            acceleration_y=0.5f;
            payload[0]=velocity_x; payload[1]=velocity_y; payload[2]=5.0f;
            work_flag_0=1; attack_state.remaining_hits=1; attack_state.collision_result=0; opacity=0;
            spawn_owned_object_via_manager(UdongeObjectMeleeA, position_x, position_y,
                                           static_cast<unsigned char>(facing), 1,
                                           payload, 3);
            work_short_0=0; velocity_y=5.5f; return;
        }
        case FighterAirAttack8A: work_flag_0=1; attack_state.remaining_hits=1; attack_state.collision_result=0; return;
        case FighterAirDiveAttack:
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            work_short_0 = 0;
            attack_state.collision_result = 0;
            acceleration_y = 0.5f;
            attack_state.remaining_hits = 99;
            return;
        case FighterShotB:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_flag_0 = 1;
            return;
        case FighterShot6B: case FighterShot2B: case FighterShot6C:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_flag_0 = 1;
            return;
        case FighterAirShotB:
        case FighterAirShot2B:
            acceleration_y = 0.0f;
            attack_state.collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            velocity_x *= 0.2f;
            work_flag_0 = 1;
            velocity_y = 0.2f * velocity_y;
            return;
        case FighterDashShotB:
            velocity_x = 17.5f;
            velocity_y = 0.0f;
            carry_dash_momentum = 0;
            work_short_0 = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            return;
        case FighterAirShot4B:
            acceleration_y = 0.35f;
            carry_dash_momentum = 0;
            work_short_0 = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            return;
        case FighterShotC:
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            work_flag_0 = 1;
            return;
        case FighterShot2C:
            attack_state.collision_result=0; zero_velocity_acceleration(); return;
        case FighterAirShotC: case FighterAirShot6C: case FighterAirShot2C:
            work_short_0=0; work_short_1=0; work_short_3=0; velocity_x*=0.25f; attack_state.collision_result=th105::CollisionHitConfirm;
            work_flag_0=1; velocity_y=0.25f*velocity_y; acceleration_y=0.0f; return;
        case FighterDashShotC:
            velocity_x=12.0f; attack_state.collision_result=0; carry_dash_momentum=0; attack_state.remaining_hits=1; return;
        case UdongeSkillMindExplosion:
        case UdongeSkillMindExplosion + SkillStrong:
            attack_state.skill_index = 0;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillMindBending:
        case UdongeSkillMindBending + SkillStrong:
            attack_state.skill_index = 4;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillMindDropping:
        case UdongeSkillMindDropping + SkillStrong:
            attack_state.skill_index = 8;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillIllusionaryBlast:
        case UdongeSkillIllusionaryBlast + SkillStrong:
            attack_state.skill_index = 1;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillEyesightCleaning: case UdongeSkillEyesightCleaning + SkillStrong:
            work_float_0 = 0.0f;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.skill_index = 5;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillEyesightCleaning + SkillAirborne: case UdongeSkillEyesightCleaning + SkillAirborneStrong:
            work_float_0=0.0f; work_short_0=0; acceleration_y=0.0f; work_short_1=0; attack_state.skill_index=5;
            velocity_x*=0.1f; velocity_y=0.1f*velocity_y; attack_state.collision_result=0; carry_dash_momentum=0; work_flag_0=1; return;
        case UdongeSkillEyesightCleaning + 4: zero_velocity_acceleration(); carry_dash_momentum=0; return;
        case UdongeSkillRippleVision:
        case UdongeSkillRippleVision + SkillStrong:
            attack_state.skill_index = 9;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillFieldUltraRed: case UdongeSkillFieldUltraRed + SkillStrong:
            attack_state.skill_index = 2;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillFieldUltraViolet: case UdongeSkillFieldUltraViolet + SkillStrong:
            attack_state.skill_index = 6;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillUnderSenseBreak: case UdongeSkillUnderSenseBreak + SkillStrong:
            attack_state.skill_index = 10;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_2 = 0;
            work_short_3 = 0;
            work_flag_0 = 1;
            if (skill_levels[10]>=4) { graze_time=2; work_short_3=1; } return;
        case UdongeSkillDisbeliefAspect: case UdongeSkillDisbeliefAspect + SkillStrong:
            attack_state.skill_index = 3;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_flag_0 = 1;
            return;
        case UdongeSkillDisorderEye:
        case UdongeSkillDisorderEye + SkillStrong:
        case UdongeSkillDisorderEye + SkillAirborne:
        case UdongeSkillDisorderEye + SkillAirborneStrong:
            attack_state.skill_index=7; attack_state.collision_result=0; zero_velocity_acceleration(); work_float_0=0.0f;
            work_short_0=0; work_float_1=0.0f; work_flag_0=1; return;
        case UdongeSpellCorollaVision: case UdongeSpellDemotivation: case UdongeSpellDiscarder: case UdongeSpellGasWeaveBall:
            zero_velocity_acceleration(); attack_state.collision_result=0; carry_dash_momentum=0; return;
        case UdongeSpellMindStarmine:
        case UdongeSpellLunaticRedEyes:
        case UdongeSpellMindStarmine + SpellAirborne:
        case UdongeSpellLunaticRedEyes + SpellAirborne:
            work_short_0=0; work_short_1=0; attack_state.collision_result=th105::CollisionHitConfirm; zero_velocity_acceleration(); return;
        case UdongeSpellCrownVision:
            zero_velocity_acceleration(); work_short_0=0; attack_state.collision_result=0; carry_dash_momentum=0; return;
        case UdongeSpellKokushiMusouPill:
            zero_velocity_acceleration(); attack_state.collision_result=0; carry_dash_momentum=0; work_short_0=0; return;
        case UdongeSpellCorollaVision + SpellAirborne:
            acceleration_y = 0.0f;
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            velocity_x *= 0.1f;
            velocity_y = 0.1f * velocity_y;
            return;
        case FighterStoryIdle: return;
        case FighterStoryJump: case FighterStoryJump + 1: case FighterStoryJump + 2:
            if (static_cast<unsigned char>(carry_dash_momentum)) return; zero_velocity_acceleration(); return;
        case FighterStoryFall: case FighterStoryDashForward: zero_velocity_acceleration(); return;
        case FighterStoryWalkForward: velocity_x=6.0f; return;
        case FighterStoryWalkBackward: velocity_x=-6.0f; return;
        case FighterStoryDashBack: velocity_x=0.0f;
        case FighterStoryLand: work_short_0=0; return;
        case UdongeObsessionerPattern:
            work_float_0 = 0.0f;
            work_short_0 = 0;
            work_short_1 = 0;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeBluffBarragePatternA:
            attack_state.collision_result=0; zero_velocity_acceleration(); work_short_0=0; work_short_1=0; work_short_2=0; return;
        case UdongeBluffBarragePatternB:
            work_float_0 = 0.0f;
            work_short_0 = 0;
            work_short_1 = 0;
            attack_state.skill_index = 5;
            zero_velocity_acceleration();
            attack_state.collision_result = 0;
            carry_dash_momentum = 0;
            work_flag_0 = 1;
            return;
        case UdongeParallelCrossPattern:
            zero_velocity_acceleration(); work_float_0=0.0f; work_short_0=0; work_short_1=0; work_short_2=0; work_short_3=0; return;
        case FighterStoryEntrance: case FighterStoryAltEntrance:
            zero_velocity_acceleration(); velocity_y=0.0f; opacity=0; work_short_0=0; dispatch_character_wave_handle(9); return;
        default: initialize_common_action_entry(); return;
        }
}

namespace th105 {
}
