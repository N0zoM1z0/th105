// JP 1.06a Reimu action initializer at 0x491C40.
#include "characters/RosterFighters.hpp"
#include "battle/collision/CollisionResults.hpp"

using namespace th105;

namespace th105 {
#define FIELD(type,offset) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this)+(offset)))
#define F(o) FIELD(float,o)
#define S(o) FIELD(short,o)
#define B(o) FIELD(unsigned char,o)
#define C(o) FIELD(signed char,o)
#define I(o) FIELD(int,o)
} // namespace th105

void Reimu::finalize_action()
{
 switch (current_action) {
 case FighterWalkForward:velocity_x=4.5f;return;
 case FighterWalkBackward:velocity_x=-4.5f;return;
 case 70:
  work_short_0=0;velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;
  if(velocity_x>0.0f)work_short_0=1;
  if(velocity_x<0.0f)work_short_0=-1;
  rotation_z=0;return;
 case 71:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.5f;
  work_short_0=7;rotation_z=0;return;
 case 72:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=1.3f;rotation_z=0;return;
 case 73:case 88:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;
  work_short_0=7;rotation_z=0;return;
 case 74:case 75:
  velocity_x=-attack_state.hit_velocity_x;velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;rotation_z=0;return;
 case 76:
  advance_secondary_event_effect_cycle();
  for(int i=0;i<5;++i)emit_effect(201,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  ++work_short_0;attack_state.hit_stop=5;default_center_x=0;default_center_y=85;
  emit_effect(38,static_cast<float>(position_x-facing*50),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  emit_effect(59,static_cast<float>(position_x-facing*50),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  center_x=default_center_x;center_y=default_center_y;
  acceleration_y=velocity_y=velocity_x=0;
  publish_battle_layout_scalar(6.0f);dispatch_indexed_event_member(22);rotation_z=0;return;
 case 77:
  default_center_x=0;velocity_x=-attack_state.hit_velocity_x;default_center_y=85;
  velocity_y=attack_state.hit_velocity_y;acceleration_y=0.8f;center_x=0;center_y=85.0f;rotation_z=0;return;
 case 78:
  advance_secondary_event_effect_cycle();
  for(int i=0;i<5;++i)emit_effect(201,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  ++work_short_0;acceleration_y=velocity_y=velocity_x=0;
  publish_battle_layout_scalar(4.0f);dispatch_indexed_event_member(22);
  emit_effect(38,static_cast<float>(position_x-facing*50),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  emit_effect(59,static_cast<float>(position_x-facing*50),static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  rotation_z=0;return;
 case 89:
  advance_secondary_event_effect_cycle();
  for(int i=0;i<5;++i)emit_effect(201,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  if (knockdown_effect_spawned == 0) {
   knockdown_effect_spawned = 1;
   spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
       static_cast<unsigned char>(facing), 1, 0, 0);
  }
  emit_effect(58,position_x,0,static_cast<unsigned char>(facing),-1);rotation_z=0;return;
 case 145:
  velocity_x=-10.0f;velocity_y=14.0f;acceleration_y=0.5f;work_short_0=7;rotation_z=0;return;
 case 214:
  velocity_x=0;work_short_3=0;velocity_y=0;acceleration_y=0.6f;center_x=0;
  center_y=95.0f;work_float_0=10.0f;work_float_4=0;return;
 case 300:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case 301:case 320:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case 302:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  work_flag_0=1;attack_state.remaining_hits=1;carry_dash_momentum=0;attack_state.collision_result=0;orb_charge_locked=0;return;
 case 303:
  if(static_cast<unsigned char>(carry_dash_momentum)==0)zero_velocity_acceleration();
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=6;return;
 case 304:
     zero_velocity_acceleration();
     work_flag_0 = 1;
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case 305:
     velocity_x = 15.0f;
     work_short_4 = 0;
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case 307:
  zero_velocity_acceleration();
 case 306:
  work_short_0=0;attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case 308:case 309:
  attack_state.collision_result=0;orb_charge_locked=0;attack_state.remaining_hits=1;return;
 case 310:
  velocity_x=15.0f;work_short_0=0;acceleration_y=0.5f;attack_state.collision_result=0;
  orb_charge_locked=0;center_x=0;attack_state.remaining_hits=3;center_y=105.0f;return;
 case 322:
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
 case 400:case 401:case 410:case 412:
  attack_state.collision_result=0;zero_velocity_acceleration();work_short_3=work_short_1=work_short_0=work_short_4=0;
  work_flag_0=1;orb_charge_locked=1;return;
 case 402:
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_4 = work_short_3 = work_short_1 = work_short_0 = 0;
     orb_charge_locked = 1;
     return;
 case 404:
 case 406:
  acceleration_y = 0;
  work_short_2 = 0;
  attack_state.collision_result = 0;
  velocity_x *= 0.2f;
  velocity_y *= 0.2f;
  break;
 case 408:
  velocity_x = 14.0f;
  acceleration_y = velocity_y = 0;
  // Fall through to the shared flag reset.
 case 321:
  attack_state.remaining_hits = 1;
  carry_dash_momentum = 0;
  attack_state.collision_result = 0;
  orb_charge_locked = 0;
  return;
 case 414:
 case 416:
  attack_state.collision_result = 0;
  velocity_x *= 0.25;
  velocity_y *= 0.25;
  break;
 case 418:
     velocity_x = 8.5f;
     acceleration_y = velocity_y = 0;
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case 500:case 501:
     attack_state.skill_index = 0;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_3 = work_short_1 = work_short_0 = 0;
     work_flag_0 = 1;
     orb_charge_locked = 1;
     return;
 case 502:case 503:case 512:case 513:
  attack_state.skill_index=0;attack_state.collision_result=0;velocity_x*=0.25;velocity_y*=0.25;
  work_short_3=work_short_1=work_short_0=0;work_flag_0=1;orb_charge_locked=1;return;
 case 505:case 506:
     attack_state.skill_index = 4;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_3 = work_short_1 = work_short_0 = 0;
     work_flag_0 = 1;
     orb_charge_locked = 1;
     return;
 case 507:case 508:
  attack_state.skill_index=4;attack_state.collision_result=0;velocity_x*=0.25;velocity_y*=0.25;
  work_short_3=work_short_1=work_short_0=0;work_flag_0=1;orb_charge_locked=1;return;
 case 510:case 511:
     attack_state.skill_index = 8;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     work_short_3 = work_short_1 = work_short_0 = 0;
     work_flag_0 = 1;
     orb_charge_locked = 1;
     return;
 case 520:case 521:
  attack_state.skill_index=1;attack_state.collision_result=0;zero_velocity_acceleration();orb_charge_locked=1;return;
 case 522:case 523:
  attack_state.skill_index=1;attack_state.collision_result=0;orb_charge_locked=1;velocity_x*=0.25;velocity_y*=0.25;return;
 case 525:case 526:
     attack_state.skill_index = 5;
     work_short_4 = work_short_1 = work_short_0 = 0;
     attack_state.collision_result = 0;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     return;
 case 530:case 531:
  attack_state.skill_index=9;attack_state.collision_result=0;zero_velocity_acceleration();orb_charge_locked=1;return;
 case 540:
     attack_state.skill_index = 2;
     zero_velocity_acceleration();
     attack_state.remaining_hits = 1;
     carry_dash_momentum = 0;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     return;
 case 541:
  attack_state.skill_index=2;zero_velocity_acceleration();attack_state.remaining_hits=99;work_short_2=work_short_0=0;
  carry_dash_momentum=0;attack_state.collision_result=0;orb_charge_locked=0;return;
 case 545:case 546:
     attack_state.skill_index = 6;
     zero_velocity_acceleration();
     attack_state.remaining_hits = 1;
     attack_state.collision_result = th105::CollisionHitConfirm;
     carry_dash_momentum = 0;
     orb_charge_locked = 1;
     return;
 case 550:case 551:
     attack_state.skill_index = 10;
     zero_velocity_acceleration();
     attack_state.remaining_hits = 0;
     attack_state.collision_result = 0;
     carry_dash_momentum = 0;
     orb_charge_locked = 1;
     return;
 case 560:case 561:
     velocity_y = velocity_x = 0;
     attack_state.skill_index = 3;
     acceleration_y = 0;
     attack_state.remaining_hits = 1;
     attack_state.collision_result = 0;
     orb_charge_locked = 0;
     if (skill_levels[3] >= 4)
         bullet_invulnerable_time = melee_invulnerable_time = 15;
     return;
 case 565:case 566:
  velocity_y=velocity_x=0;work_short_1=work_short_0=0;acceleration_y=0;carry_dash_momentum=0;attack_state.collision_result=0;
  orb_charge_locked=0;attack_state.skill_index=7;attack_state.remaining_hits=1;work_flag_0=1;return;
 case 600:case 601:case 602:case 604:case 605:case 606:
     work_short_1 = work_short_0 = 0;
     attack_state.collision_result = th105::CollisionHitConfirm;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     return;
 case 608:case 658:
     work_short_1 = work_short_0 = work_short_2 = 0;
     attack_state.collision_result = th105::CollisionHitConfirm;
     zero_velocity_acceleration();
     orb_charge_locked = 1;
     return;
 case 609:
  work_short_4=work_short_1=work_short_0=0;attack_state.collision_result=th105::CollisionHitConfirm;zero_velocity_acceleration();
  dispatch_indexed_sequence_window(0,2,60);advance_secondary_event_effect_cycle();pending_time_stop=40;dispatch_indexed_event_member(23);
  emit_effect(115,static_cast<float>(facing*24+position_x),static_cast<float>(position_y+144.0),static_cast<unsigned char>(facing),1);
  orb_charge_locked=1;return;
 case 610:
  work_short_1=work_short_0=0;attack_state.collision_result=th105::CollisionHitConfirm;zero_velocity_acceleration();
  dispatch_indexed_sequence_window(0,4,60);advance_secondary_event_effect_cycle();pending_time_stop=40;dispatch_indexed_event_member(23);
  emit_effect(115,static_cast<float>(facing*24+position_x),static_cast<float>(position_y+144.0),static_cast<unsigned char>(facing),1);
  orb_charge_locked=1;return;
 case 612:
     zero_velocity_acceleration();
     attack_state.collision_result = 0;
     carry_dash_momentum = 0;
     attack_state.remaining_hits = 5;
     orb_charge_locked = 1;
     return;
 case 614:
  velocity_y=velocity_x=0;work_short_0=0;attack_state.collision_result=0;acceleration_y=0;orb_charge_locked=0;return;
 case 616:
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
 case 650:case 651:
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
  emit_effect(69,position_x,static_cast<float>(position_y+100.0),static_cast<unsigned char>(facing),1);
  pending_time_stop=15;dispatch_indexed_sequence_window(0,1,60);orb_charge_locked=0;return;
 case 710:case 711:case 720:case 721:case CAST_STORY_BOUNDARY_PATTERN:case 731:case 740:
  zero_velocity_acceleration();
 case 797:work_short_0=0;return;
 case 760:
  zero_velocity_acceleration();work_short_0=0;set_story_card_banner(-1);story_spell_result_eligible=1;
  publish_texture_state(6,-1);restore_health_to_max();dispatch_indexed_event_member(23);return;
 case 798:
  zero_velocity_acceleration();velocity_x=12.0f;work_short_0=0;velocity_y=0;acceleration_y=0.5f;return;
 default:initialize_common_action_entry();return;
 }

 work_short_3 = work_short_1 = work_short_0 = work_short_4 = 0;
 work_flag_0 = 1;
 orb_charge_locked = 1;
 return;
}

namespace th105 {
#undef F
#undef S
#undef B
#undef C
#undef I
#undef FIELD
}
