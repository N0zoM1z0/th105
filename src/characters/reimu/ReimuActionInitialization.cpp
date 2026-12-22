// JP 1.06a Reimu action initializer at 0x491C40.
#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/reimu/ReimuActions.hpp"

using namespace th105;

void Reimu::finalize_action()
{
 switch (current_action) {
 case FighterWalkForward:velocity_x=4.5f;return;
 case FighterWalkBackward:velocity_x=-4.5f;return;
 case FighterAirHit:
  work_short_0=0;velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;
  if(velocity_x>0.0f)work_short_0=1;
  if(velocity_x<0.0f)work_short_0=-1;
  rotation_z=0;return;
 case FighterAirHitLaunched:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.5f;
  work_short_0=7;rotation_z=0;return;
 case FighterAirHitHeavyFall:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=1.3f;rotation_z=0;return;
 case FighterAirHitBlownBack:case FighterAirHitBlownBackGroundBounce:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;
  work_short_0=7;rotation_z=0;return;
 case FighterAirHitLaunchedWallBounce:case FighterAirHitBlownBackWallBounce:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;rotation_z=0;return;
 case FighterWallSlam:
  advance_secondary_event_effect_cycle();
  for (int i = 0; i < 5; ++i)
      emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0),
                  static_cast<unsigned char>(facing), 1);
  ++work_short_0;attack_state.hit_stop=5;default_center_x=0;default_center_y=85;
  emit_effect(CommonEffectWallImpact, static_cast<float>(position_x - facing * 50),
              static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
  emit_effect(CommonEffectWallBound, static_cast<float>(position_x - facing * 50),
              static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
  center_x=default_center_x;center_y=default_center_y;
  acceleration_y=velocity_y=velocity_x=0;
  publish_battle_layout_scalar(6.0f);dispatch_indexed_event_member(SystemSoundImpact);rotation_z=0;return;
 case FighterAirHitSpinning:
  default_center_x=0;velocity_x=-attack_state.hit_velocity_x;default_center_y=85;
  velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;center_x=0;center_y=85.0f;rotation_z=0;return;
 case FighterWallBounce:
  advance_secondary_event_effect_cycle();
  for (int i = 0; i < 5; ++i)
      emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0),
                  static_cast<unsigned char>(facing), 1);
  ++work_short_0;acceleration_y=velocity_y=velocity_x=0;
  publish_battle_layout_scalar(4.0f);dispatch_indexed_event_member(SystemSoundImpact);
  emit_effect(CommonEffectWallImpact, static_cast<float>(position_x - facing * 50),
              static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
  emit_effect(CommonEffectWallBound, static_cast<float>(position_x - facing * 50),
              static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
  rotation_z=0;return;
 case FighterGroundBounce:
  advance_secondary_event_effect_cycle();
  for (int i = 0; i < 5; ++i)
      emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0),
                  static_cast<unsigned char>(facing), 1);
  if (knockdown_effect_spawned == 0) {
   knockdown_effect_spawned = 1;
   spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
       static_cast<unsigned char>(facing), 1, 0, 0);
  }
  emit_effect(CommonEffectGroundBound,position_x,0,static_cast<unsigned char>(facing),-1);rotation_z=0;return;
 case FighterAirGuardCrush:
  velocity_x=-10.0f;velocity_y=14.0f;acceleration_y=0.5f;work_short_0=7;rotation_z=0;return;
 case FighterFlight:
  velocity_x=0;work_short_3=0;velocity_y=0;acceleration_y=0.6f;center_x=0;
  center_y=95.0f;work_float_0=10.0f;work_float_4=0;return;
 case FighterAttackA:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case FighterAttackFarA:case FighterAttackAA:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case FighterAttack6A:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  work_flag_0=1;attack_state.remaining_hits=1;carry_dash_momentum=0;attack_state.collision_result=0;orb_charge_locked=0;return;
 case FighterAttack2A:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=6;return;
 case FighterAttack3A:
     zero_velocity_acceleration();
     work_flag_0 = 1;
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case FighterDashAttackA:
     velocity_x = 15.0f;
     work_short_4 = 0;
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case FighterAirAttack6A:
  zero_velocity_acceleration();
 case FighterAirAttackA:
  work_short_0=0;attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case FighterAirAttack2A:case FighterAirAttack8A:
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case FighterAirDiveAttack:
  velocity_x=15.0f;work_short_0=0;acceleration_y=0.5f;attack_state.collision_result=0;
  orb_charge_locked=0;center_x=0;attack_state.remaining_hits=3;center_y=105.0f;return;
 case FighterAttackAAAA:
  if (static_cast<unsigned char>(carry_dash_momentum) == 0) {
   zero_velocity_acceleration();
   work_short_4 = 0;
   attack_state.remaining_hits = 1;
   carry_dash_momentum = 0;
   attack_state.collision_result = 0;
   orb_charge_locked = 0;
   return;
  }
  work_short_4 = 0;
  attack_state.remaining_hits = 1;
  carry_dash_momentum = 0;
  attack_state.collision_result = 0;
  orb_charge_locked = 0;
  return;
 case FighterShotB:case FighterShot6B:case FighterShotC:case FighterShot2C:
  attack_state.collision_result=0;zero_velocity_acceleration();work_short_3=work_short_1=work_short_0=work_short_4=0;
  work_flag_0=1;orb_charge_locked=1;return;
 case FighterShot2B:
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_4 = work_short_3 = work_short_1 = work_short_0 = 0;
     orb_charge_locked = 1;
     return;
 case FighterAirShotB:
 case FighterAirShot2B:
  acceleration_y = 0;
  work_short_2 = 0;
  attack_state.collision_result = 0;
  velocity_x *= 0.2f;
  velocity_y *= 0.2f;
  break;
 case FighterDashShotB:
  velocity_x = 14.0f;
  acceleration_y = velocity_y = 0;
  // Fall through to the shared flag reset.
 case FighterAttackAAA:
  attack_state.remaining_hits = 1;
  carry_dash_momentum = 0;
  attack_state.collision_result = 0;
  orb_charge_locked = 0;
  return;
 case FighterAirShotC:
 case FighterAirShot2C:
  attack_state.collision_result = 0;
  velocity_x *= 0.25;
  velocity_y *= 0.25;
  break;
 case FighterDashShotC:
     velocity_x = 8.5f;
     acceleration_y = velocity_y = 0;
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case ReimuSkillHakureiAmulet:case ReimuSkillHakureiAmulet + SkillStrong:
     attack_state.skill_index = 0;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_3 = work_short_1 = work_short_0 = 0;
     work_flag_0 = 1;
     orb_charge_locked = 1;
     return;
 case ReimuSkillHakureiAmulet + SkillAirborne:
 case ReimuSkillHakureiAmulet + SkillAirborneStrong:
 case ReimuSkillSpreadAmulet + SkillAirborne:
 case ReimuSkillSpreadAmulet + SkillAirborneStrong:
     attack_state.skill_index = 0;
     attack_state.collision_result = 0;
     velocity_x *= 0.25;
     velocity_y *= 0.25;
     work_short_3 = work_short_1 = work_short_0 = 0;
     work_flag_0 = 1;
     orb_charge_locked = 1;
     return;
 case ReimuSkillYoukaiBuster:case ReimuSkillYoukaiBuster + SkillStrong:
     attack_state.skill_index = 4;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_3 = work_short_1 = work_short_0 = 0;
     work_flag_0 = 1;
     orb_charge_locked = 1;
     return;
 case ReimuSkillYoukaiBuster + SkillAirborne:case ReimuSkillYoukaiBuster + SkillAirborneStrong:
  attack_state.skill_index=4;attack_state.collision_result=0;velocity_x*=0.25;velocity_y*=0.25;
  work_short_3=work_short_1=work_short_0=0;work_flag_0=1;orb_charge_locked=1;return;
 case ReimuSkillSpreadAmulet:case ReimuSkillSpreadAmulet + SkillStrong:
     attack_state.skill_index = 8;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_3 = work_short_1 = work_short_0 = 0;
     work_flag_0 = 1;
     orb_charge_locked = 1;
     return;
 case ReimuSkillKeiseijin:case ReimuSkillKeiseijin + SkillStrong:
  attack_state.skill_index=1;attack_state.collision_result=0;zero_velocity_acceleration();orb_charge_locked=1;return;
 case ReimuSkillKeiseijin + SkillAirborne:case ReimuSkillKeiseijin + SkillAirborneStrong:
  attack_state.skill_index=1;attack_state.collision_result=0;orb_charge_locked=1;velocity_x*=0.25;velocity_y*=0.25;return;
 case ReimuSkillKeibakujin:case ReimuSkillKeibakujin + SkillStrong:
     attack_state.skill_index = 5;
     work_short_4 = work_short_1 = work_short_0 = 0;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     return;
 case ReimuSkillJoochijin:case ReimuSkillJoochijin + SkillStrong:
  attack_state.skill_index=9;attack_state.collision_result=0;zero_velocity_acceleration();orb_charge_locked=1;return;
 case ReimuSkillAkuuketsu:
     attack_state.skill_index = 2;
     zero_velocity_acceleration();
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case ReimuSkillAkuuketsu + SkillStrong:
  attack_state.skill_index=2;zero_velocity_acceleration();attack_state.remaining_hits=99;work_short_2=work_short_0=0;
  carry_dash_momentum=0;attack_state.collision_result=0;orb_charge_locked=0;return;
 case ReimuSkillFuumaAkuuketsu:case ReimuSkillFuumaAkuuketsu + SkillStrong:
     attack_state.skill_index = 6;
     zero_velocity_acceleration();
     attack_state.remaining_hits = 1;
     attack_state.collision_result = th105::CollisionHitConfirm;
     carry_dash_momentum = 0;
     orb_charge_locked = 1;
     return;
 case ReimuSkillSetsunaAkuuketsu:case ReimuSkillSetsunaAkuuketsu + SkillStrong:
     attack_state.skill_index = 10;
     zero_velocity_acceleration();
     attack_state.remaining_hits = 0;
     attack_state.collision_result = 0;
     carry_dash_momentum = 0;
     orb_charge_locked = 1;
     return;
 case ReimuSkillShoutenkyaku:case ReimuSkillShoutenkyaku + SkillStrong:
     velocity_y = velocity_x = 0;
     attack_state.skill_index = 3;
     acceleration_y = 0;
     attack_state.remaining_hits = 1;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     if (skill_levels[3] >= 4)
         bullet_invulnerable_time = melee_invulnerable_time = 15;
     return;
 case ReimuSkillShouchiShoutenkyaku:case ReimuSkillShouchiShoutenkyaku + SkillStrong:
  velocity_y=velocity_x=0;work_short_1=work_short_0=0;acceleration_y=0;carry_dash_momentum=0;attack_state.collision_result=0;
  orb_charge_locked=0;attack_state.skill_index=7;attack_state.remaining_hits=1;work_flag_0=1;return;
 case ReimuSpellMusouMyouju:
 case ReimuSpellMusouFuuin:
 case FighterSpellActionFirst + 2:
 case FighterSpellActionFirst + 4:
 case FighterSpellActionFirst + 5:
 case ReimuSpellHappouKibakujin:
     work_short_1 = work_short_0 = 0;
     attack_state.collision_result = th105::CollisionHitConfirm;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     return;
 case ReimuSpellMeijuAntou:case ReimuSpellMeijuAntou + SpellAirborne:
     work_short_1 = work_short_0 = work_short_2 = 0;
     attack_state.collision_result = th105::CollisionHitConfirm;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     return;
 case ReimuSpellOnmyouHougyoku:
  work_short_4=work_short_1=work_short_0=0;attack_state.collision_result=th105::CollisionHitConfirm;zero_velocity_acceleration();
  dispatch_indexed_sequence_window(0, 2, 60);
  advance_secondary_event_effect_cycle();
  pending_time_stop = 40;
  dispatch_indexed_event_member(SystemSoundSpellDeclare);
  emit_effect(CommonEffectSpellCall, static_cast<float>(facing * 24 + position_x),
              static_cast<float>(position_y + 144.0), static_cast<unsigned char>(facing), 1);
  orb_charge_locked=1;return;
 case ReimuSpellOnmyouKishinGyoku:
  work_short_1=work_short_0=0;attack_state.collision_result=th105::CollisionHitConfirm;zero_velocity_acceleration();
  dispatch_indexed_sequence_window(0, 4, 60);
  advance_secondary_event_effect_cycle();
  pending_time_stop = 40;
  dispatch_indexed_event_member(SystemSoundSpellDeclare);
  emit_effect(CommonEffectSpellCall, static_cast<float>(facing * 24 + position_x),
              static_cast<float>(position_y + 144.0), static_cast<unsigned char>(facing), 1);
  orb_charge_locked=1;return;
 case FighterSpellActionFirst + 12:
     zero_velocity_acceleration();
     attack_state.collision_result = 0;
     carry_dash_momentum = 0;
     attack_state.remaining_hits = 5;
     orb_charge_locked = 1;
     return;
 case ReimuSpellTenhaFuujinkyaku:
  velocity_y=velocity_x=0;work_short_0=0;attack_state.collision_result=0;acceleration_y=0;orb_charge_locked=0;return;
 case FighterSpellActionFirst + 16:
     zero_velocity_acceleration();
     work_float_0 = 0;
     attack_state.collision_result = 0;
     attack_state.remaining_hits = 5;
     carry_dash_momentum = 0;
     orb_charge_locked = 1;
     return;
 case BEGIN_SEVEN_ORB_SPELL:
     zero_velocity_acceleration();
     work_float_0 = 0;
     orb_charges = orb_charge_ticks = 0;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case ReimuSpellMusouMyouju + SpellAirborne:case ReimuSpellMusouFuuin + SpellAirborne:
     work_short_1 = work_short_0 = 0;
     attack_state.collision_result = th105::CollisionHitConfirm;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     acceleration_y = 0.25f;
     return;
 case RELEASE_SEVEN_ORB_SPELL:
     work_short_2 = 0;
     work_float_0 = 0;
     work_short_1 = work_short_0 = 0;
     attack_state.collision_result = th105::CollisionHitConfirm;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     return;
 case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
     attack_state.remaining_hits = 1;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     dispatch_indexed_sequence_window(0, 1, 60);
     orb_charge_locked = 0;
     return;
 case FIGHTER_USE_GUARD_REVERSAL_CARD:
  attack_state.remaining_hits=1;attack_state.collision_result=0;carry_dash_momentum=0;zero_velocity_acceleration();
  emit_effect(CommonEffectGuardCancel,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  pending_time_stop=15;dispatch_indexed_sequence_window(0,1,60);orb_charge_locked=0;return;
 case ReimuYakuyokeKiganPatternA:
 case ReimuYakuyokeKiganPatternB:
 case ReimuOdoruOnmyouDamaPattern:
 case ReimuOdoruOnmyouDamaPatternB:
 case CAST_STORY_BOUNDARY_PATTERN:
 case ReimuNijuuDaiKekkaiPatternB:
 case ReimuShinreiHoujuPattern:
     zero_velocity_acceleration();
 case FighterStoryEntrance:work_short_0=0;return;
 case ReimuKyoukaiMikoPattern:
  zero_velocity_acceleration();work_short_0=0;set_story_card_banner(-1);story_spell_result_eligible=1;
  publish_texture_state(6,-1);restore_health_to_max();dispatch_indexed_event_member(SystemSoundSpellDeclare);return;
 case FighterStoryAltEntrance:
  zero_velocity_acceleration();velocity_x=12.0f;work_short_0=0;velocity_y=0;acceleration_y=0.5f;return;
 default:initialize_common_action_entry();return;
 }

 work_short_3 = work_short_1 = work_short_0 = work_short_4 = 0;
 work_flag_0 = 1;
 orb_charge_locked = 1;
 return;
}

namespace th105 {
}
