// Manual source hypothesis for JP1.06a SakuyaObject slot28, 4E0D30.
#include "SakuyaObjectUpdate.hpp"
#include "battle/GlobalBattlePairState.hpp"
#include "characters/CharacterObjectRuntime.hpp"
#include "battle/Collision.hpp"
namespace th105 {
#define AT(p,t,o) (*reinterpret_cast<t *>(reinterpret_cast<unsigned char *>(p)+(o)))
#define D(x) static_cast<double>(x)
#define CORE reinterpret_cast<CharacterObjectRuntime *>(this)
#define MOTION reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this)+4)
#define MOVE() MOTION->set_oriented_components_f0_f4(spawn_params[0],spawn_params[1])
#define STEP() { position_x+=facing*velocity_x;position_y+=velocity_y; }
#define RETIRE() {--lifetime_330;return;}
#define FRAME_EXIT() {if(CORE->advance_frame_and_dispatch())--lifetime_330;return;}
#define OUTSIDE(xh,xl,yh,yl) (position_x>xh || position_x<xl || position_y>yh || position_y<yl)
#define CONTACT2468 (collision_result==2 || collision_result==4 || collision_result==6 || collision_result==8)
#define CONTACT24768 (collision_result==2 || collision_result==4 || collision_result==7 || collision_result==6 || collision_result==8)
#define WORDS(a) reinterpret_cast<const unsigned *>(a)
#define SPAWN(a,l,c) spawn_unparented(a,position_x,position_y,static_cast<unsigned char>(facing),l,WORDS(payload),c)
#define PARENTED(a,l,c) spawn_parented(a,position_x,position_y,static_cast<unsigned char>(facing),l,WORDS(payload),c)
#define random_float(limit) static_cast<float>(static_cast<unsigned>(selector_random_roll(limit)))

typedef char CheckSakuyaOwnerHealth[offsetof(Fighter, health) == 0x174 ? 1 : -1];
typedef char CheckSakuyaOwnerGate[offsetof(Fighter, time_stop) == 0x48c ? 1 : -1];
typedef char CheckSakuyaOwnerScalarModifiers[
    offsetof(Fighter, scalar_modifier_table_604) == 0x604 ? 1 : -1];

static __forceinline const Fighter &fighter_of(const SakuyaObjectUpdateView *owner)
{
 return *reinterpret_cast<const Fighter *>(owner);
}

__forceinline void SakuyaObjectUpdateView::advance_orbit()
{
 spawn_params[0] += 10.0;
 if (spawn_params[0] > 360.0f) spawn_params[0] -= 360.0;

 double facing_value = facing;
 position_x = static_cast<float>(
     lookup_orientation_cosine_quantized_abs(spawn_params[0]) * work_float_0 * facing_value +
     (facing_value * owner_character->velocity_x + owner_character->position_x));

 position_y = static_cast<float>(
     lookup_orientation_sine_quantized_abs(spawn_params[0]) * work_float_0 * 0.25 +
     (owner_character->position_y + 125.0 + owner_character->velocity_y));

 if (spawn_params[0] >= 0.0f && spawn_params[0] <= 180.0f) {
  draw_layer = -1;
 } else {
  draw_layer = 1;
 }
}

static __forceinline void spawn_805_child(
    SakuyaObjectUpdateView &object, const float (&parameters)[3])
{
 object.owner_character->spawn_owned(
     805, object.position_x, object.position_y, static_cast<unsigned char>(object.facing),
     -1, reinterpret_cast<const unsigned *>(parameters), 3);
}

static __forceinline void spawn_853_child(
    SakuyaObjectUpdateView &object, const float (&parameters)[4])
{
 object.spawn_unparented(853, object.position_x, object.position_y,
                         static_cast<unsigned char>(object.facing), 1,
                         reinterpret_cast<const unsigned *>(parameters), 4);
}

static __forceinline void advance_fade_scale(SakuyaObjectUpdateView &object)
{
 double const delta = object.work_float_0;
 object.scale_x = static_cast<float>(delta + object.scale_x);
 object.work_float_0 -= static_cast<double>(0.1f);
 if (object.work_float_0 <= 0.02f) object.work_float_0 = 0.02f;
}

void SakuyaObjectUpdateView::update_action_state()
{
 float *params;
 switch(current_action) {
 case 800:
  if(collision_result==5)RETIRE();
  if(sequence_index<=2) {
   if(frame_index<2 && emit_repeated(0,0,2))RETIRE();
   if(frame_index==0)MOVE();else velocity_y-=0.5;
   spawn_params[1]+=0.5;
   if(frame_index<2 && (collision_result==6 || collision_result==2 || collision_result==4 || collision_result==8)) {
    owner_character->dispatch_character_wave_handle(3);set_sequence_frame(2);
    const double scale = 0.5-random_float(30)*D(0.01f);
    velocity_x=-velocity_x*scale;velocity_y=static_cast<float>(random_float(30)*D(0.1f))+5.0;
   }
   if (frame_index == 2) {
    rotation_z -= 30.0;
    velocity_y -= 0.5;
    if (color_alpha <= 10) RETIRE();
    color_alpha -= 10;
   }
  }
  if(sequence_index==3 || sequence_index==7) {
   if(!parent_object)RETIRE();facing=parent_object->facing;if(parent_object->frame_index!=0)RETIRE();
   position_x=parent_object->position_x;position_y=parent_object->position_y;facing=parent_object->facing;
  }
  if(sequence_index>=4 && sequence_index<=6) {
   if(frame_index<2 && emit_repeated(0,0,4))RETIRE();
   if(frame_timer==0 && frame_index==0)replace_secondary(994,4.0f,5,2,2);
   if(frame_index<2 && (collision_result==2 || collision_result==4 || collision_result==8)) {
    owner_character->dispatch_character_wave_handle(3);set_sequence_frame(2);release_secondary();
    velocity_x=-velocity_x*(0.5-random_float(30)*D(0.01f));velocity_y=static_cast<float>(random_float(30)*D(0.1f))+5.0;
   }
   if (frame_index == 2) {
    rotation_z -= 30.0;
    velocity_y -= 0.5;
    if (color_alpha <= 10) RETIRE();
    color_alpha -= 10;
   }
  }
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(frame_timer==0 && frame_index==2)--lifetime_330;return;
 case 801:
  if(collision_result==5)RETIRE();
  switch(sequence_index){case 0:case 1:case 2: {
   if(frame_index<2 && emit_repeated(0,0,4))RETIRE();
   if(frame_timer==0 && frame_index==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index<2) {
    CORE->advance_state_six_counter_conditional(10);
    if(CONTACT2468) {remaining_hits=0;set_sequence_frame(2);owner_character->dispatch_character_wave_handle(3);sequence_time=0;release_secondary();velocity_x=-velocity_x*0.5;velocity_y=static_cast<float>(random_float(30)*D(0.1f))+5.0;return;}
   }
   if (frame_index == 2) {
    rotation_z -= 30.0;
    velocity_y -= 0.5;
    if (color_alpha <= 10) RETIRE();
    color_alpha -= 10;
   }
  } break; case 3: {
   if(!parent_object)RETIRE();facing=parent_object->facing;if(parent_object->frame_index!=0)RETIRE();position_x=parent_object->position_x;position_y=parent_object->position_y;facing=parent_object->facing;
  }
  break;}
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(frame_timer==0 && frame_index==2)--lifetime_330;return;
 case 802:
  if(collision_result==5)RETIRE();
  switch(sequence_index){case 0:case 1:case 2: {
   if(frame_timer==0 && frame_index==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index<=2 && emit_repeated(0,2,5))RETIRE();
   if(frame_index<3) {
    CORE->advance_state_six_counter_conditional(5);
    if(CONTACT2468) {remaining_hits=0;set_sequence_frame(4);owner_character->dispatch_character_wave_handle(3);release_secondary();velocity_x=-velocity_x*(0.5-random_float(30)*D(0.01f));velocity_y=static_cast<float>(random_float(30)*D(0.05f))+5.0;}
    if(frame_index==0 || frame_index==2)MOVE();
    if(frame_index==1)MOTION->set_oriented_components_f0_f4(spawn_params[0],static_cast<float>(spawn_params[1]*D(0.05f)));
   }
   if(frame_index==4) {rotation_z-=30.0;velocity_y-=0.5;if (color_alpha <= 10) RETIRE();color_alpha-=10;}
  } break; case 3: {
   if(!parent_object)RETIRE();facing=parent_object->facing;if(parent_object->frame_index!=2)RETIRE();position_x=parent_object->position_x;position_y=parent_object->position_y;facing=parent_object->facing;
  }
  break;}
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(frame_timer==0 && frame_index==3)--lifetime_330;
  if(sequence_index<=2 && frame_timer==0 && frame_index==2) {replace_secondary(994,4.0f,10,2,2);float payload[3]={spawn_params[0],0,3};PARENTED(802,-1,3);}return;
 case 803:
  if(collision_result==5)RETIRE();
  // VC8 shares the frame-index-1 update while retaining both alpha calls.
  switch(sequence_index) {
  case 0:case 1:
   if(frame_index==0 && emit_repeated(0,0,3))RETIRE();
   if(frame_timer==0 && frame_index==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index==0) {
    if(CONTACT24768) {release_secondary();set_sequence_frame(1);owner_character->dispatch_character_wave_handle(3);sequence_time=0;velocity_x=-velocity_x;velocity_y=static_cast<float>(random_float(40)*D(0.1f)+6.0);return;}
    if (remaining_hits <= 0) {
     work_float_1 -= 20.0;
     color_alpha = static_cast<unsigned char>(work_float_1);
     if (work_float_1 < 0) RETIRE();
     set_secondary_alpha(static_cast<unsigned char>(work_float_1));
    }
    else if(sequence_index==0 && velocity_y<0 && position_y<=stage_surface_height()) {owner_character->dispatch_character_wave_handle(3);velocity_y=-velocity_y;collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
   }
   if (frame_index == 1) {
    rotation_z += 30.0;
    velocity_y -= 0.5;
    if (position_y + velocity_y <= 0 && velocity_y < 0)
     velocity_y = -velocity_y * 0.5;
    if (sequence_time >= 30) {
     if (color_alpha <= 20) RETIRE();
     color_alpha -= 20;
    }
   }
   goto step803;
  case 2:
   if(!parent_object)RETIRE();facing=parent_object->facing;position_x=parent_object->position_x;position_y=parent_object->position_y;rotation_z=parent_object->rotation_z;
   if (!(parent_object->frame_index <= 0 && parent_object->remaining_hits > 0)) {
    if (color_alpha < 20) goto retire_803;
    color_alpha -= 20;
   }
   goto step803;
  case 3:case 4:
   if(frame_index==0 && emit_repeated(0,0,3))RETIRE();
   if(frame_timer==0 && frame_index==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index==0) {
    if(CONTACT24768) {release_secondary();next_sequence_frame();owner_character->dispatch_character_wave_handle(3);sequence_time=0;velocity_x=-velocity_x;velocity_y=static_cast<float>(random_float(40)*D(0.1f)+6.0);return;}
    if (remaining_hits <= 0) {
     work_float_1 -= 20.0;
     color_alpha = static_cast<unsigned char>(work_float_1);
     if (work_float_1 < 0) RETIRE();
     set_secondary_alpha(static_cast<unsigned char>(work_float_1));
    }
    else if(sequence_index==3) {
     if(facing*velocity_x>0 && position_x>=g_global_battle_setup_state.viewport_right_64) {owner_character->dispatch_character_wave_handle(3);velocity_x=-velocity_x;collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(facing*velocity_x<0 && position_x<=g_global_battle_setup_state.viewport_left_5c) {owner_character->dispatch_character_wave_handle(3);velocity_x=-velocity_x;collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    }
   }
   if (frame_index == 1) {
    rotation_z += 30.0;
    velocity_y -= 0.5;
    if (position_y + velocity_y <= 0 && velocity_y < 0)
     velocity_y = -velocity_y * 0.5;
    if (sequence_time >= 30) {
     if (color_alpha <= 20) RETIRE();
     color_alpha -= 20;
    }
   }
   goto step803;
  default:goto step803;
  }
 step803:
  STEP();
  if (CORE->advance_frame_and_dispatch()) {
  retire_803:
   --lifetime_330;
   return;
  }
  return;
 case 804: {
  if (collision_result == 5 ||
      (owner_character->current_action > 49 && owner_character->current_action < 150 &&
       sequence_index == 0)) {
   --lifetime_330;
   return;
  }

  if (sequence_time == 0 && frame_timer == 0 &&
      frame_index == 0 && sequence_index == 0) {
   remaining_hits = 1;
   work_short_0 = 0;
  }

  if (sequence_index == 0) {
   if (frame_index == 0) {
    rotation_z -= 30.0;
    spawn_params[1] -= 2.5;
    if (spawn_params[1] < 0) spawn_params[1] = 0;
   }
   if (frame_index == 1) {
    if (frame_timer == 0) {
     replace_secondary(994, 6.0f, 20, 1, 2);
     turn_heading(0, 180.0f, 100.0f);
    }
    spawn_params[1] += 2.5;
    rotation_z = spawn_params[0];
    MOTION->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
    if (collision_result == 6) {
     ++remaining_hits;
     collision_result = 0;
    }
    if (collision_result != 0) {
     if (remaining_hits > 0) {
      collision_result = 0;
     } else {
      next_sequence_block();
      scale_y = scale_x = 2.0f;
     }
    }
   }
   MOTION->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
   position_x += facing * velocity_x;
   position_y += velocity_y;
   if (frame_index == 1) {
    float payload[3] = {spawn_params[0], 0, 2};
    owner_character->spawn_owned(804, position_x, position_y, static_cast<unsigned char>(facing),
                           -1, reinterpret_cast<const unsigned *>(payload), 3);
   }
  }

  if (sequence_index == 1) {
   scale_x += D(0.1f);
   scale_y *= D(0.65f);
   MOTION->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
   position_x += facing * velocity_x;
   position_y += velocity_y;
  }
  if (position_x > 1680.0 || position_x < -400.0 || position_y > 960.0 || position_y < -120.0) {
   --lifetime_330;
   return;
  }
  if (CORE->advance_frame_and_dispatch()) --lifetime_330;
  if (sequence_time == 0 && frame_timer == 0 &&
      frame_index == 0 && sequence_index == 1) {
   --lifetime_330;
  }
  if (sequence_time == 0 && frame_timer == 0 &&
      frame_index == 0 && sequence_index == 2) {
   --lifetime_330;
  }
  return;
 }
 case 805: {
  if (collision_result == 5 ||
      (owner_character->current_action > 49 && owner_character->current_action < 150 &&
       frame_index < 2)) {
   --lifetime_330;
   return;
  }
  if (sequence_time == 0 && frame_timer == 0 &&
      frame_index == 0 && sequence_index == 0) {
   remaining_hits = 1;
   work_short_0 = 25;
   work_short_1 = 0;
  }

  if (sequence_index == 0) {
   work_short_1 += work_short_0;
   work_short_0 -= 5;
   if (work_short_0 < 0) work_short_0 = 0;

   SakuyaObjectUpdateView *owner = owner_character;
   double cosine = lookup_orientation_cosine_quantized_abs(spawn_params[0]);
   position_x = cosine * work_short_1 * facing + owner->position_x;
   double owner_y = owner->position_y;
   position_y = owner_y - lookup_orientation_sine_quantized_abs(spawn_params[0]) * work_short_1 + 130.0;

   if (owner_character->current_action == 540 && owner_character->sequence_index == 2) {
    next_sequence_block();
    replace_secondary(994, 6.0f, 10, 1, 2);
   }
   if (owner_character->current_action != 540) select_sequence(2);

   float payload[3] = {spawn_params[0], 0, 3};
   spawn_805_child(*this, payload);
  }

  if (sequence_index == 1) {
   MOTION->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
   spawn_params[1] += 1.0;
   position_x += facing * velocity_x;
   position_y += velocity_y;

   float payload[3] = {spawn_params[0], 0, 3};
   spawn_805_child(*this, payload);
   if (collision_result == 6) {
    ++remaining_hits;
    collision_result = 0;
   }
   if (collision_result != 0) {
    if (remaining_hits > 0) {
     collision_result = 0;
    } else {
     next_sequence_block();
    }
   }
  }

  if (sequence_index == 2) {
   release_secondary();
   if (color_alpha <= 10) {
    --lifetime_330;
    return;
   }
   color_alpha -= 10;
  }
  if (position_x > 1380.0f || position_x < -100.0 || position_y > 960.0 || position_y < -120.0) {
   --lifetime_330;
   return;
  }
  if (CORE->advance_frame_and_dispatch()) --lifetime_330;
  if (sequence_time == 0 && frame_timer == 0 &&
      frame_index == 0 && sequence_index == 3) {
   --lifetime_330;
  }
  return;
 }
 case 810:
  if(sequence_index<=1) {
   if(owner_character->current_action<500 || owner_character->current_action>503 || sequence_index>2){if(color_alpha>20)color_alpha-=20;else RETIRE();}
   else {position_x=facing*owner_character->velocity_x+owner_character->position_x;position_y=owner_character->velocity_y+owner_character->position_y;}
   rotation_z+=10.0;
  }
  if(sequence_index==2){rotation_z-=40.0;work_float_0+=15.0;if(work_float_0>spawn_params[1])work_float_0=spawn_params[1];
   if(owner_character->current_action<500 || owner_character->current_action>503 || owner_character->sequence_index>2){advance_orbit();if(color_alpha<=20)RETIRE();color_alpha-=20;}else {advance_orbit();}
  }
  if(sequence_index==3){rotation_z-=20.0;work_float_0+=15.0;if(work_float_0>spawn_params[1])work_float_0=spawn_params[1];
   if(owner_character->current_action<500 || owner_character->current_action>503 || owner_character->sequence_index>2){advance_orbit();if(color_alpha<=20)RETIRE();color_alpha-=20;}else {advance_orbit();}
  }
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1)--lifetime_330;return;
 case 811:
  if(collision_result==5 || reinterpret_cast<const SakuyaMotionView *>(reinterpret_cast<const unsigned char *>(this)+4)->is_outside_wide())RETIRE();
  if(sequence_index<=2 && frame_index<2 && emit_repeated(0,0,3))RETIRE();
  if(sequence_index==0 || sequence_index==1 || sequence_index==2) {
   if(frame_index==0) {
    if(CONTACT24768){next_sequence_frame();owner_character->dispatch_character_wave_handle(3);sequence_time=0;velocity_x=-velocity_x*0.5;velocity_y=static_cast<float>(random_float(40)*D(0.1f)+6.0);return;}
    if(remaining_hits<=0){work_float_1-=20.0;color_alpha=static_cast<unsigned char>(work_float_1);if(work_float_1<0)RETIRE();}
    else if(sequence_index<2) {
     if(facing*velocity_x>0 && position_x>=g_global_battle_setup_state.viewport_right_64){velocity_x=-velocity_x;owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(facing*velocity_x<0 && position_x<=g_global_battle_setup_state.viewport_left_5c){velocity_x=-velocity_x;owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(velocity_y>0 && position_y>=g_global_battle_setup_state.viewport_top_60){velocity_y=-velocity_y;owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    }
   }
   if(frame_index==1){rotation_z+=30.0;velocity_y-=0.5;if(position_y+velocity_y<=0 && velocity_y<0)velocity_y=-velocity_y*0.5;if(sequence_time>=30){if(color_alpha<=20)RETIRE();color_alpha-=20;}}
  }
  if(sequence_index==3){if(!parent_object)RETIRE();facing=parent_object->facing;position_x=parent_object->position_x;position_y=parent_object->position_y;rotation_z=parent_object->rotation_z;if(parent_object->remaining_hits<=0){if(color_alpha<20)RETIRE();color_alpha-=20;}if(parent_object->frame_index>0)RETIRE();}
  STEP();FRAME_EXIT();
 case 812:
  if(collision_result==5)RETIRE();
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==0)replace_secondary(994,6.0f,30,2,2);
  if(sequence_index==0){if(frame_index==0){if(emit_repeated(0,2,2))RETIRE();MOVE();CORE->advance_state_six_counter_conditional(10);if(collision_result==2 || collision_result==4 || collision_result==7 || collision_result==8){release_secondary();next_sequence_frame();owner_character->dispatch_character_wave_handle(3);sequence_time=0;velocity_x=-velocity_x*0.25;velocity_y=static_cast<float>(random_float(40)*D(0.1f)+6.0);return;}}
   else{velocity_y-=D(0.35f);rotation_z-=30.0;if (color_alpha <= 10) RETIRE();color_alpha-=10;}}
  if(sequence_index==1){if(!parent_object)RETIRE();facing=parent_object->facing;position_x=parent_object->position_x;position_y=parent_object->position_y;rotation_z=parent_object->rotation_z;if(parent_object->frame_index>0)RETIRE();}
  STEP();if(OUTSIDE(1680.0,-400.0,1000.0,-160.0f))RETIRE();
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1)--lifetime_330;return;
 case 813:
  if (sequence_index <= 5) {
   velocity_y -= D(0.1f);
   position_y += velocity_y;
   position_x += facing * velocity_x;
   if (work_short_0 < 5) rotation_z += work_short_3;
   if (work_short_0 > 4) rotation_z -= work_short_3;
   if (work_short_1 < 5) rotation_x += work_short_4;
   if (work_short_1 > 4) rotation_x -= work_short_4;
   if (work_short_2 < 5) rotation_y += work_short_4;
   if (work_short_2 > 4) rotation_y -= work_short_4;
   if (color_alpha <= 8) RETIRE();
   color_alpha -= 8;
  }
  if(sequence_index==6 || sequence_index==7){velocity_x*=D(0.9f);position_y+=velocity_y;position_x+=facing*velocity_x;if(frame_index>0){if (color_alpha <= 10) RETIRE();color_alpha-=10;}}
   if (sequence_index == 8) { work_float_0 -= D(0.2f); if (work_float_0 < 0.001f) work_float_0 = 0.01f; double const d = work_float_0; scale_y = scale_x = static_cast<float>(d + scale_x); if (sequence_time >= 5) { if (color_alpha <= 10) RETIRE(); color_alpha -= 10; } }
  if(sequence_index==9 || sequence_index==10){velocity_x*=D(0.9f);position_y+=velocity_y;position_x+=facing*velocity_x;if(color_alpha<=20)RETIRE();color_alpha-=20;}
  FRAME_EXIT();
 case 815:
  switch(sequence_index) {
  case 0:
   if(emit_repeated(0,1,2))RETIRE();rotation_z+=20.0;
   if (frame_index <= 1){params=spawn_params;work_float_0+=params[1];params[1]-=0.5;if(params[1]<=D(0.1f))params[1]=0.1f;work_float_1+=facing*6;
    position_x=work_short_0+lookup_orientation_cosine_quantized_abs(work_float_1+spawn_params[0])*work_float_0;
    position_y=work_short_1+lookup_orientation_sine_quantized_abs(spawn_params[0]+work_float_1)*work_float_0;
    if(frame_index==1){if(frame_timer==0){float child[3]={0,0,1};spawn_parented(815,position_x,position_y,static_cast<unsigned char>(facing),1,WORDS(child),3);child[1]=-15;child[2]=4;spawn_unparented(815,position_x,position_y,static_cast<unsigned char>(facing),1,WORDS(child),3);}
     if(CONTACT24768){set_sequence_frame(3);owner_character->dispatch_character_wave_handle(3);sequence_time=0;velocity_x=static_cast<float>(static_cast<unsigned>(selector_random_roll(16)-8));velocity_y=static_cast<float>(random_float(40)*D(0.1f)+6.0);return;}
     if(remaining_hits<=0){set_sequence_frame(2);return;}
    }
   }
   if(frame_index==2 || frame_index==3){if(frame_timer==0 && frame_index==2){velocity_x=static_cast<float>(static_cast<unsigned>(selector_random_roll(16)-8));velocity_y=static_cast<float>(random_float(40)*D(0.1f)+6.0);}velocity_y-=D(0.35f);rotation_z+=10.0;position_x+=facing*velocity_x;position_y+=velocity_y;if (color_alpha > 10) color_alpha-=10; else RETIRE();}break;
  case 1:
   rotation_z-=20.0;work_float_0+=15.0;if(!parent_object)RETIRE();facing=parent_object->facing;position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;if(parent_object->frame_index!=1)RETIRE();break;
  case 2:
   advance_fade_scale(*this);
   if(sequence_time<=3)scale_y+=0.5;else scale_y*=D(0.9f);
   if (sequence_time >= 5) {
    if (channel_111 >= 10) {
     channel_111 -= 10;
     channel_110 -= 10;
    } else {
     channel_111 = 0;
     channel_110 = 0;
     if (color_alpha >= 10) color_alpha -= 10;
     else RETIRE();
    }
   }
   break;
  case 3:
  case 4:
   advance_fade_scale(*this);
   scale_y = scale_x;
   rotation_z += spawn_params[1];
   spawn_params[1] *= D(0.95f);
   if (sequence_time >= 5) {
    if (channel_111 >= 10) {
     channel_111 -= 10;
     channel_110 -= 10;
    } else {
     channel_111 = 0;
     channel_110 = 0;
     if (color_alpha >= 10) color_alpha -= 10;
     else RETIRE();
    }
   }
   break;
  }
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1)--lifetime_330;return;
 case 816:
  if (collision_result == 5 ||
      (sequence_index <= 2 && frame_index < 2 && emit_repeated(1, 3, 5))) RETIRE();
  if (sequence_index == 0 || sequence_index == 1 || sequence_index == 2) {
   if (frame_timer == 0 && frame_index == 0)
    replace_secondary(994, 6.0f, 40, 2, 2);

   if (frame_index == 0) {
    if (CORE->advance_state_six_counter_conditional(15)) remaining_hits = 0;
    if (fighter_of(owner_character).scalar_modifier_table_604[5] <= 1 &&
        collision_result != 0) {
     remaining_hits = 0;
    }

    if (CONTACT24768 && remaining_hits <= 0) {
     next_sequence_frame();
     owner_character->dispatch_character_wave_handle(3);
     release_secondary();
     sequence_time = 0;
     velocity_x = -velocity_x;
     velocity_y = static_cast<float>(random_float(40) * D(0.1f) + 6.0);
     return;
    }

    if (remaining_hits <= 0 || OUTSIDE(1380.0f, -100.0, 900.0, -200.0)) {
     work_float_1 -= 20.0;
     color_alpha = static_cast<unsigned char>(work_float_1);
     if (work_float_1 < 0) RETIRE();
     set_secondary_alpha(static_cast<unsigned char>(work_float_1));
    } else if (sequence_index <= 2 && remaining_hits > 1) {
     if (facing * velocity_x > 0 && position_x >= g_global_battle_setup_state.viewport_right_64) {
      owner_character->dispatch_character_wave_handle(3);
      velocity_x = -velocity_x;
      if (collision_result == 0) --remaining_hits;
      collision_result = 0;
      rotation_z = -atan2_degrees(velocity_y, velocity_x);
     }
     if (facing * velocity_x < 0 && position_x <= g_global_battle_setup_state.viewport_left_5c) {
      owner_character->dispatch_character_wave_handle(3);
      velocity_x = -velocity_x;
      if (collision_result == 0) --remaining_hits;
      collision_result = 0;
      rotation_z = -atan2_degrees(velocity_y, velocity_x);
     }
     if (velocity_y > 0 && position_y >= g_global_battle_setup_state.viewport_top_60) {
      owner_character->dispatch_character_wave_handle(3);
      velocity_y = -velocity_y;
      if (collision_result == 0) --remaining_hits;
      collision_result = 0;
      rotation_z = -atan2_degrees(velocity_y, velocity_x);
     }
     if (velocity_y < 0 && position_y <= g_global_battle_setup_state.viewport_bottom_68) {
      owner_character->dispatch_character_wave_handle(3);
      velocity_y = -velocity_y;
      if (collision_result == 0) --remaining_hits;
      collision_result = 0;
      rotation_z = -atan2_degrees(velocity_y, velocity_x);
     }
    }
   }

   if (frame_index == 1) {
    rotation_z += 30.0;
    velocity_y -= 0.5;
    if (position_y + velocity_y <= 0 && velocity_y < 0) velocity_y = -velocity_y * 0.5;
    if (sequence_time >= 30) {
     if (color_alpha <= 20) RETIRE();
     color_alpha -= 20;
    }
   }
  }

  if (sequence_index == 3) {
   if (parent_object) {
    facing = parent_object->facing;
    position_x = facing * parent_object->velocity_x + parent_object->position_x;
    position_y = parent_object->velocity_y + parent_object->position_y;
    rotation_z = parent_object->rotation_z;
    if (parent_object->remaining_hits <= 0) {
     if (color_alpha < 20) RETIRE();
     color_alpha -= 20;
    }
    if (parent_object->frame_index > 0) RETIRE();
   } else {
    RETIRE();
   }
  }
  STEP();
  FRAME_EXIT();
 case 817:
  if(collision_result==5)RETIRE();
  switch(sequence_index){case 0:case 1:case 2:{
   if(frame_index<2 && emit_repeated(0,2,5))RETIRE();
   if(frame_timer==0 && frame_index==2){replace_secondary(994,4.0f,10,2,2);float payload[3]={spawn_params[0],0,3};PARENTED(817,-1,3);}
   if(frame_index<3){
    if(CONTACT2468){remaining_hits=0;owner_character->dispatch_character_wave_handle(3);set_sequence_frame(4);release_secondary();velocity_x=-velocity_x*(0.5-random_float(30)*D(0.01f));velocity_y=static_cast<float>(random_float(30)*D(0.05f))+5.0;}
    if(frame_index==0 || frame_index==2)MOVE();
    if(frame_index==1){velocity_x=0;velocity_y=0;
     if((owner_character->current_action==545 && owner_character->sequence_index==0 && owner_character->frame_index==8) || (owner_character->current_action==546 && owner_character->sequence_index==0 && owner_character->frame_index==8) || (owner_character->current_action==547 && owner_character->sequence_index==0 && owner_character->frame_index==8) || (owner_character->current_action==548 && owner_character->sequence_index==0 && owner_character->frame_index==8)){next_sequence_frame();return;}}
   }
   if(frame_index==4){rotation_z-=30.0;velocity_y-=0.5;if (color_alpha <= 10) RETIRE();color_alpha-=10;}
  }break; case 3:{if(!parent_object)RETIRE();facing=parent_object->facing;if(parent_object->frame_index!=2)RETIRE();position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;facing=parent_object->facing;}
  break;}
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();if(CORE->advance_frame_and_dispatch())--lifetime_330;if(frame_timer==0 && frame_index==3)--lifetime_330;return;
 case 818:
  if(collision_result==5)RETIRE();
  switch(sequence_index){case 0:{
   if(frame_index<2 && emit_repeated(0,0,3))RETIRE();
   if(frame_index==0)MOVE();
   if (frame_index == 1) {
    if (fighter_of(owner_character).time_stop <= 0) {
     next_sequence_frame();
     field_344 = 0;
     replace_secondary(994, 4.0f, 10, 2, 2);
     float payload[3] = {spawn_params[0], 0, 1};
     PARENTED(818, -1, 3);
     return;
    }
    MOTION->set_oriented_components_f0_f4(spawn_params[0], 0);
   }
   if(frame_index==2){if(CONTACT2468){remaining_hits=0;set_sequence_frame(4);owner_character->dispatch_character_wave_handle(3);release_secondary();velocity_x=-velocity_x*(0.5-random_float(30)*D(0.01f));velocity_y=static_cast<float>(random_float(30)*D(0.05f))+5.0;return;}if(collision_result!=0){next_sequence_frame();release_secondary();return;}MOVE();}
   if(frame_index==3){velocity_x=0;velocity_y=0;if(sequence_time>=20)RETIRE();}
   if (frame_index == 4) {
    rotation_z -= 5.0;
    velocity_y -= 0.5;
    if (color_alpha <= 10) RETIRE();
    color_alpha -= 10;
   }
  }break; case 1:{if(!parent_object)RETIRE();facing=parent_object->facing;if(parent_object->frame_index!=2)RETIRE();position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;facing=parent_object->facing;}
  break; case 2:{scale_x-=D(0.15f);if(scale_x<1)scale_x=1;scale_y=scale_x;if(sequence_time>=20)RETIRE();}
  break;}
  STEP();if(OUTSIDE(1580.0f,-300.0f,1200.0f,-300.0f))RETIRE();if(CORE->advance_frame_and_dispatch())RETIRE();
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1)RETIRE();if(frame_timer==0 && frame_index==3)RETIRE();return;
 case 849:
  switch(sequence_index){case 0:{position_x=owner_character->position_x;position_y=owner_character->position_y;if(owner_character->current_action!=308)RETIRE();}
  break; case 1:{position_x=owner_character->position_x;position_y=owner_character->position_y;if(owner_character->current_action!=304 && owner_character->current_action!=309)RETIRE();}
  break; case 2:{MOVE();params=spawn_params;params[1]-=0.5;if(params[1]<0.5f)params[1]=0.5f;position_x+=facing*velocity_x;position_y+=velocity_y*0.25;rotation_z+=work_float_1;scale_y=scale_x=static_cast<float>(scale_x+D(0.02f));if(sequence_time>=0){if(color_alpha<=5)RETIRE();color_alpha-=5;}position_x+=facing*velocity_x;position_y+=velocity_y*0.25;}
  break;}
  if(owner_character->update_delay_186!=0)return;if(CORE->advance_frame_and_dispatch())--lifetime_330;
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1)--lifetime_330;
  if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==2)--lifetime_330;return;
 case 850:
  if(collision_result==5)RETIRE();
  if(sequence_index==0){spawn_params[1]-=2.0;if(spawn_params[1]<1){spawn_params[1]=1;next_sequence_block();}MOVE();}
  if (sequence_index == 1) {
   rotation_z += 40.0;
   MOVE();
   if (sequence_time >= spawn_params[3]) {
    next_sequence_block();
    const float heading = -atan2_degrees(
        static_cast<float>(opponent->position_y + 100.0 - position_y),
        static_cast<float>(facing * (opponent->position_x - position_x)));
    spawn_params[0] = heading;
    rotation_z = heading;

    float children[4] = {spawn_params[0], 0, 4, 0};
    spawn_parented(850, position_x, position_y, static_cast<unsigned char>(facing), -1, WORDS(children), 4);
    children[2] = 5;
    spawn_parented(850, position_x, position_y, static_cast<unsigned char>(facing), -1, WORDS(children), 4);
    spawn_params[1] = 35.0f;
    return;
   }
  }
  if(sequence_index==2){spawn_params[1]+=D(0.2f);MOVE();if(OUTSIDE(1680.0,-400.0,1300.0f,-360.0f))RETIRE();}
  if(sequence_index==4){if(!parent_object)RETIRE();position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;rotation_z=parent_object->rotation_z;if(parent_object->frame_index>0)RETIRE();}
  if(sequence_index==5){if(!parent_object)RETIRE();position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;rotation_z=parent_object->rotation_z;scale_x+=D(0.1f);scale_y*=D(0.95f);if(parent_object->frame_index>0)RETIRE();}
  STEP();FRAME_EXIT();
 case 851:
  rotation_z+=0.25;if(AT(owner_character,short,0x7a6)<=0 || work_short_0!=0)work_short_0=1;else if(color_alpha<220)color_alpha+=25;else color_alpha=255;
  if(work_short_0==1){if(color_alpha>10)color_alpha-=10;else RETIRE();}return;
 case 852:
  if(sequence_index==0){scale_x+=D(0.1f);scale_y+=D(0.02f);}
  if(sequence_index==1 && ((owner_character->current_action>49 && owner_character->current_action<150) || owner_character->current_action!=602 || sequence_time>=15))RETIRE();
  STEP();FRAME_EXIT();
 case 853:
  if (collision_result == 5) {
   --lifetime_330;
   return;
  }
  if (sequence_index == 0) {
   rotation_z += 40.0;
   spawn_params[1] -= 1.0;
   if (spawn_params[1] < 0.5f) spawn_params[1] = 0.5f;
   MOTION->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
   if (sequence_time >= spawn_params[3]) {
    --lifetime_330;
    float child_parameters[4];
    child_parameters[1] = 30;
    child_parameters[2] = 1;
    child_parameters[3] = 90;
    owner_character->dispatch_character_wave_handle(13);

    float child_index = 0;
    do {
     child_parameters[0] = (spawn_params[0] + 15.0) - child_index * 15.0;
     spawn_853_child(*this, child_parameters);
     child_index += 1.0;
    } while (child_index < 3.0f);

    child_parameters[2] = 6;
    spawn_853_child(*this, child_parameters);
    child_parameters[2] = 7;
    spawn_853_child(*this, child_parameters);
   }
  }
  if (sequence_index == 1) {
   MOTION->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
   if (sequence_time >= spawn_params[3]) {
    next_sequence_block();
    float *parameters = spawn_params;
    parameters[0] = -atan2_degrees(
        static_cast<float>(opponent->position_y + 100.0 - position_y),
        static_cast<float>(facing * (opponent->position_x - position_x)));
    parameters[1] = 80.0f;
    rotation_z = parameters[0];
    return;
   }
  }
  if (sequence_index == 2) {
   MOVE();
   if (sequence_time >= 180) RETIRE();
  }
  if (sequence_index == 4) {
   if (!parent_object) RETIRE();
   position_x = facing * parent_object->velocity_x + parent_object->position_x;
   position_y = parent_object->velocity_y + parent_object->position_y;
   rotation_z = parent_object->rotation_z;
   if (parent_object->frame_index > 0) RETIRE();
  }
  if (sequence_index == 5) {
   if (!parent_object) RETIRE();
   position_x = facing * parent_object->velocity_x + parent_object->position_x;
   position_y = parent_object->velocity_y + parent_object->position_y;
   rotation_z = parent_object->rotation_z;
   scale_x += D(0.1f);
   scale_y *= D(0.95f);
   if (parent_object->frame_index > 0) RETIRE();
  }
  if (sequence_index == 6) {
   scale_y = scale_x = static_cast<float>(scale_x - D(0.01f));
   if (color_alpha <= 20) {
    --lifetime_330;
    return;
   }
   color_alpha -= 20;
   channel_110 -= 20;
   channel_111 -= 20;
  }
  if (sequence_index == 7) {
   scale_y = scale_x = static_cast<float>(scale_x + D(0.2f));
   if (color_alpha <= 30) RETIRE();
   color_alpha -= 30;
   channel_110 -= 30;
   channel_111 -= 30;
  }
  STEP();
  if (CORE->advance_frame_and_dispatch()) {
   --lifetime_330;
   return;
  }
  return;
 case 854:
  if (AT(owner_character, short, 0x7a4) <= 0 || work_short_0 != 0) {
   work_short_0 = 1;
  } else if (color_alpha < 220) {
   color_alpha += 25;
  } else {
   color_alpha = 255;
  }
  if (work_short_0 == 1) {
   if (color_alpha > 10) color_alpha -= 10;
   else RETIRE();
  }
  return;
 case 855:
  if(sequence_index==0){scale_x+=0.5;scale_y+=D(0.02f);}
  if(sequence_index==1){scale_x+=0.5;scale_y*=D(0.98f);spawn_params[1]+=1.0;MOVE();if(sequence_time>=120 || scale_y<=D(0.1f))RETIRE();}
  if(sequence_index==2 && ((owner_character->current_action>49 && owner_character->current_action<150) || owner_character->current_action!=605 || sequence_time>=40))RETIRE();
  STEP();if(CORE->advance_frame_and_dispatch())--lifetime_330;if(sequence_time==0 && frame_timer==0 && frame_index==0 && sequence_index==1)--lifetime_330;return;
 case 856:
  if(collision_result==5 || reinterpret_cast<const SakuyaMotionView *>(reinterpret_cast<const unsigned char *>(this)+4)->is_outside_wide())RETIRE();
  if(sequence_index<=2){
   if(frame_index==0){
    if(CONTACT24768){next_sequence_frame();owner_character->dispatch_character_wave_handle(3);sequence_time=0;velocity_x=-velocity_x*0.5;velocity_y=static_cast<float>(random_float(40)*D(0.1f)+6.0);return;}
    if(remaining_hits<=0){work_float_1-=20.0;color_alpha=static_cast<unsigned char>(work_float_1);if(work_float_1<0)RETIRE();}
    else if(sequence_index<1){
     if(facing*velocity_x>0 && position_x>=g_global_battle_setup_state.viewport_right_64){velocity_x=-velocity_x;owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(facing*velocity_x<0 && position_x<=g_global_battle_setup_state.viewport_left_5c){velocity_x=-velocity_x;owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(velocity_y>0 && position_y>=g_global_battle_setup_state.viewport_top_60){velocity_y=-velocity_y;owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(velocity_y<0 && position_y<=0){velocity_y=-velocity_y;owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    }
   }
   if(frame_index==1){rotation_z+=30.0;velocity_y-=0.5;if(position_y+velocity_y<=0 && velocity_y<0)velocity_y=-velocity_y*0.5;if(sequence_time>=30){if(color_alpha<=20)RETIRE();color_alpha-=20;}}
  }
  if(sequence_index==3){if(!parent_object)RETIRE();facing=parent_object->facing;position_x=parent_object->position_x;position_y=parent_object->position_y;rotation_z=parent_object->rotation_z;if(parent_object->remaining_hits<=0){if(color_alpha<20)RETIRE();color_alpha-=20;}if(parent_object->frame_index>0)RETIRE();}
  STEP();FRAME_EXIT();
 case 857:
  if(collision_result==5)RETIRE();
  if(sequence_index==0){if(frame_index==0)MOVE();else velocity_y-=0.5;spawn_params[1]+=0.5;
   if(frame_index<2 && (collision_result==6 || collision_result==2 || collision_result==4 || collision_result==7)){set_sequence_frame(2);velocity_x=-velocity_x*(0.5-random_float(30)*D(0.01f));velocity_y=static_cast<float>(random_float(30)*D(0.1f))+5.0;}
   if(frame_index==2){rotation_z-=30.0;velocity_y-=0.5;if(color_alpha <= 10)RETIRE();color_alpha-=10;}
  }
  if(sequence_index==1){if(frame_index==0)MOVE();else velocity_y-=0.5;spawn_params[1]+=0.5;
   if(frame_index<2){CORE->advance_state_six_counter_conditional(0);if(collision_result==2 || collision_result==4 || collision_result==7){set_sequence_frame(2);velocity_x=-velocity_x*(0.5-random_float(30)*D(0.01f));velocity_y=static_cast<float>(random_float(30)*D(0.1f))+5.0;}}
   if(frame_index==2){rotation_z-=30.0;velocity_y-=0.5;if(color_alpha <= 10)RETIRE();color_alpha-=10;}
  }
  if(sequence_index==2 || sequence_index==3){if(!parent_object)RETIRE();facing=parent_object->facing;if(parent_object->frame_index!=0)RETIRE();position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;facing=parent_object->facing;}
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();FRAME_EXIT();
 case 858:
  if(collision_result==5)RETIRE();
  if(sequence_index==0){if(sequence_time==0 && frame_timer==0 && frame_index==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index==0){
    if(facing*velocity_x>0 && position_x>=g_global_battle_setup_state.viewport_right_64 && sequence_time<=150){float child[4]={0,0,2,0};spawn_unparented(858,1280.0f,position_y,static_cast<unsigned char>(facing),1,WORDS(child),4);owner_character->dispatch_character_wave_handle(7);velocity_x=-velocity_x;collision_result=0;remaining_hits=1;rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    if(facing*velocity_x<0 && position_x<=g_global_battle_setup_state.viewport_left_5c && sequence_time<=150){float child[4]={0,0,2,0};spawn_unparented(858,0,position_y,static_cast<unsigned char>(facing),1,WORDS(child),4);owner_character->dispatch_character_wave_handle(7);velocity_x=-velocity_x;collision_result=0;remaining_hits=1;rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    if(velocity_y>0 && position_y>=g_global_battle_setup_state.viewport_top_60 && sequence_time<=150){float child[4]={0,0,2,0};spawn_unparented(858,position_x,position_y,static_cast<unsigned char>(facing),1,WORDS(child),4);owner_character->dispatch_character_wave_handle(7);velocity_y=-velocity_y;collision_result=0;remaining_hits=1;rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    if(velocity_y<0 && position_y<=0 && sequence_time<=150){float child[4]={0,0,2,0};spawn_unparented(858,position_x,position_y,static_cast<unsigned char>(facing),1,WORDS(child),4);owner_character->dispatch_character_wave_handle(7);velocity_y=-velocity_y;collision_result=0;remaining_hits=1;++work_short_0;rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
   }
   if(frame_index==1){rotation_z+=30.0;velocity_y-=0.5;if(position_y+velocity_y<=0 && velocity_y<0)velocity_y=-velocity_y*0.5;if(sequence_time>=30){if(color_alpha<=20)RETIRE();color_alpha-=20;}}
  }
  if(sequence_index==1){if(!parent_object)RETIRE();facing=parent_object->facing;position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;rotation_z=parent_object->rotation_z;if(parent_object->frame_index>0)RETIRE();}
  if(sequence_index==2){scale_y=scale_x=static_cast<float>(scale_x-D(0.01f));if(color_alpha<=20)RETIRE();color_alpha-=20;}
  if(sequence_index==3){scale_y=scale_x=static_cast<float>(scale_x+D(0.1f));if(color_alpha<=30)RETIRE();color_alpha-=30;}
  STEP();FRAME_EXIT();
 case 859:
  if(collision_result==5)RETIRE();
  switch(sequence_index){
  case 0:{
   rotation_z+=1.0;
   if(work_short_0==0){scale_x+=D(0.05f);if(scale_x>=1.0f){scale_x=1;scale_y=1;work_short_0=1;}scale_y=scale_x;}
   if(work_short_0==1){++work_short_1;if(work_short_1>=300)work_short_0=2;float radius=static_cast<float>(scale_x*90.0);double y_square=square_float_value(static_cast<float>(opponent->position_y+100.0-position_y));if(sqrt_float_value(static_cast<float>(square_float_value(opponent->position_x-position_x)+y_square))<radius)opponent->update_delay_186=2;}
   if(work_short_0==2){scale_y=scale_x=static_cast<float>(scale_x-D(0.025f));if(color_alpha <= 10)RETIRE();color_alpha-=10;}
   MOVE();spawn_params[1]*=D(0.9f);if(spawn_params[1]<1)spawn_params[1]=1;STEP();if(OUTSIDE(1480.0f,-200.0,1000.0,-260.0f))RETIRE();break;
  }
  case 1:rotation_z-=2.0;if(!parent_object)RETIRE();position_x=parent_object->position_x;position_y=parent_object->position_y;scale_x=parent_object->scale_x;scale_y=parent_object->scale_y;color_alpha=parent_object->color_alpha;break;
  case 2:rotation_z+=6.0;if(!parent_object)RETIRE();position_x=parent_object->position_x;position_y=parent_object->position_y;scale_x=parent_object->scale_x;scale_y=parent_object->scale_y;color_alpha=parent_object->color_alpha;break;
  case 3:
   rotation_z += 1.0;
   if (parent_object) {
    position_x = parent_object->position_x;
    position_y = parent_object->position_y;
    scale_x = parent_object->scale_x;
    scale_y = parent_object->scale_y;
    color_alpha = parent_object->color_alpha;
   } else RETIRE();
   break;
  case 4:
   advance_fade_scale(*this);
   if (sequence_time <= 3) scale_y += 0.5; else scale_y *= D(0.9f);
   if (sequence_time >= 5) {
    if (channel_111 >= 10) {
     channel_111 -= 10;
     channel_110 -= 10;
    } else {
     channel_111 = 0;
     channel_110 = 0;
     if (color_alpha >= 10) color_alpha -= 10;
     else RETIRE();
    }
   }
   break;
  case 5:case 6:
   advance_fade_scale(*this);
   scale_y = scale_x;
   rotation_z += spawn_params[1];
   spawn_params[1] *= D(0.95f);
   if (sequence_time >= 5) {
    if (channel_111 >= 10) {
     channel_111 -= 10;
     channel_110 -= 10;
    } else {
     channel_111 = 0;
     channel_110 = 0;
     if (color_alpha >= 10) color_alpha -= 10;
     else RETIRE();
    }
   }
   break;
  }
  FRAME_EXIT();
 case 900:
  if(collision_result==5 || reinterpret_cast<const SakuyaMotionView *>(reinterpret_cast<const unsigned char *>(this)+4)->is_outside_wide())RETIRE();
  if(sequence_index<=2){
   if(frame_index==0){CORE->advance_state_six_counter_conditional(3);
    if (fighter_of(owner_character).health <= 0 || CONTACT24768) {
     next_sequence_frame();
     owner_character->dispatch_character_wave_handle(3);
     sequence_time = 0;
     velocity_x = -velocity_x * 0.5;
     velocity_y = static_cast<float>(random_float(40) * D(0.1f) + 6.0);
     return;
    }
    if(remaining_hits<=0){work_float_1-=20.0;color_alpha=static_cast<unsigned char>(work_float_1);if(work_float_1<0)RETIRE();}
    else if(sequence_index==0 || (sequence_index==1 && (g_battle_difficulty==3 || g_battle_difficulty==2))){
     if(facing*velocity_x>0 && position_x>=g_global_battle_setup_state.viewport_right_64){velocity_x=-velocity_x;if(sequence_index==0){velocity_x*=0.5;velocity_y*=0.5;}owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(facing*velocity_x<0 && position_x<=g_global_battle_setup_state.viewport_left_5c){velocity_x=-velocity_x;if(sequence_index==0){velocity_x*=0.5;velocity_y*=0.5;}owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(velocity_y>0 && position_y>=g_global_battle_setup_state.viewport_top_60){velocity_y=-velocity_y;if(sequence_index==0){velocity_x*=0.5;velocity_y*=0.5;}owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
     if(velocity_y<0 && position_y<=0){velocity_y=-velocity_y;if(sequence_index==0){velocity_x*=0.5;velocity_y*=0.5;}owner_character->dispatch_character_wave_handle(3);collision_result=0;next_sequence_block();rotation_z=-atan2_degrees(velocity_y,velocity_x);}
    }
   }
   if(frame_index==1){rotation_z+=30.0;velocity_y-=0.5;if(position_y+velocity_y<=0 && velocity_y<0)velocity_y=-velocity_y*0.5;if(sequence_time>=30){if(color_alpha<=20)RETIRE();color_alpha-=20;}}
  }
  if(sequence_index==3){if(!parent_object)RETIRE();facing=parent_object->facing;position_x=parent_object->position_x;position_y=parent_object->position_y;rotation_z=parent_object->rotation_z;if(parent_object->remaining_hits<=0){if(color_alpha<20)RETIRE();color_alpha-=20;}if(parent_object->frame_index>0)RETIRE();}
  STEP();FRAME_EXIT();
 case 901:
  if(collision_result==5)RETIRE();
  switch(sequence_index){
  case 0:{
   rotation_z+=1.0;
   if(work_short_0==0){scale_x+=D(0.05f);if(scale_x>=1){scale_x=1;scale_y=1;work_short_0=1;}scale_y=scale_x;}
   if(work_short_0==1){++work_short_1;if(work_short_1>=600 || work_short_2>180)work_short_0=2;float radius=static_cast<float>(scale_x*90.0);double y_square=square_float_value(static_cast<float>(opponent->position_y+100.0-position_y));if(sqrt_float_value(static_cast<float>(square_float_value(opponent->position_x-position_x)+y_square))<radius){++work_short_2;opponent->update_delay_186=2;}}
   if(work_short_0==2){scale_y=scale_x=static_cast<float>(scale_x-D(0.025f));if(color_alpha <= 10)RETIRE();color_alpha-=10;}
   MOVE();spawn_params[1]*=D(0.9f);if(spawn_params[1]<1.5f)spawn_params[1]=1.5f;STEP();if(OUTSIDE(1480.0f,-200.0,1000.0,-260.0f))RETIRE();break;
  }
  case 1:
   rotation_z -= 2.0;
   if (parent_object) {
    position_x = parent_object->position_x;
    position_y = parent_object->position_y;
    scale_x = parent_object->scale_x;
    scale_y = parent_object->scale_y;
    color_alpha = parent_object->color_alpha;
   } else RETIRE();
   break;
  case 2:rotation_z+=6.0;if(!parent_object)RETIRE();position_x=parent_object->position_x;position_y=parent_object->position_y;scale_x=parent_object->scale_x;scale_y=parent_object->scale_y;color_alpha=parent_object->color_alpha;break;
  case 3:rotation_z+=1.0;if(!parent_object)RETIRE();position_x=parent_object->position_x;position_y=parent_object->position_y;scale_x=parent_object->scale_x;scale_y=parent_object->scale_y;color_alpha=parent_object->color_alpha;break;
  case 4:
   advance_fade_scale(*this);
   scale_y = sequence_time <= 3 ? scale_y + 0.5 : scale_y * D(0.9f);
   if (sequence_time >= 5) {
    if (channel_111 >= 10) {
     channel_111 -= 10;
     channel_110 -= 10;
    } else {
     channel_111 = 0;
     channel_110 = 0;
     if (color_alpha >= 10) color_alpha -= 10;
     else RETIRE();
    }
   }
   break;
  case 5:case 6:
   advance_fade_scale(*this);
   scale_y = scale_x;
   rotation_z += spawn_params[1];
   spawn_params[1] *= D(0.95f);
   if (sequence_time >= 5) {
    if (channel_111 >= 10) {
     channel_111 -= 10;
     channel_110 -= 10;
    } else {
     channel_111 = 0;
     channel_110 = 0;
     if (color_alpha >= 10) color_alpha -= 10;
     else RETIRE();
    }
   }
   break;
  case 7:
   if (frame_index < 2) {
    CORE->advance_state_six_counter_conditional(10);
    if (AT(owner_character, short, 0x174) <= 0 || CONTACT2468) {
     remaining_hits = 0;
     set_sequence_frame(2);
     owner_character->dispatch_character_wave_handle(3);
     sequence_time = 0;
     velocity_x = -velocity_x * (0.5 - random_float(30) * D(0.01f));
     velocity_y = static_cast<float>(random_float(30) * D(0.1f)) + 5.0;
     return;
    }
   }
   if (frame_index == 2) {
    rotation_z -= 30.0;
    velocity_y -= 0.5;
    if (color_alpha <= 10) RETIRE();
    color_alpha -= 10;
   }
   STEP();
   if (OUTSIDE(1480.0f, -200.0, 1000.0, -260.0f)) RETIRE();
   break;
  case 8:
   if(!parent_object)RETIRE();facing=parent_object->facing;if(parent_object->frame_index!=0)RETIRE();position_x=parent_object->position_x;position_y=parent_object->position_y;facing=parent_object->facing;break;
  }
  break;
 case 920:
  if(collision_result==5)RETIRE();
  switch(sequence_index){case 0:case 1:case 2:{
   if (frame_index < 2) {
    switch (g_battle_difficulty) {
    case 2:
    case 3:
     CORE->advance_state_six_counter_conditional(0);
     break;
    case 1:
     CORE->advance_state_six_counter_conditional(10);
     break;
    case 0:
     CORE->advance_state_six_counter_conditional(1);
     break;
    }
    if (fighter_of(owner_character).health <= 0 || CONTACT2468) {
     remaining_hits = 0;
     owner_character->dispatch_character_wave_handle(3);
     set_sequence_frame(2);
     release_secondary();
     velocity_x = -velocity_x * (0.5 - random_float(30) * D(0.01f));
     velocity_y = static_cast<float>(random_float(30) * D(0.05f)) + 5.0;
    }
    if (sequence_index == 0 || sequence_index == 1) {
     if (frame_index == 0) {
      if (AT(owner_character, short, 0x7a4) > 0) {
       velocity_x = 0;
       velocity_y = 0;
       if (AT(owner_character, short, 0x7a4) > 30) {
        rotation_z += work_float_0;
        remaining_hits = 0;
       }
       if (AT(owner_character, short, 0x7a4) == 30) {
        remaining_hits = 1;
        collision_result = 0;
        next_sequence_block();
        turn_heading(0, 360.0f, 100.0f);
        spawn_params[0] = (random_float(30) - 15.0) + spawn_params[0];
        rotation_z = spawn_params[0];
        spawn_params[1] = static_cast<float>(random_float(30) * D(0.1f) + 3.0);
        return;
       }
      } else {
       MOTION->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1] + work_float_1);
       work_float_1 *= D(0.85f);
       rotation_z = spawn_params[0];
      }
     } else {
      field_344 = 0;
     }
    }
    if(sequence_index==2){field_344=0;MOVE();rotation_z=spawn_params[0];}
   }
   if (frame_index == 2) {
    field_344 = 0;
    rotation_z -= 30.0;
    velocity_y -= 0.5;
    if (color_alpha <= 10) RETIRE();
    color_alpha -= 10;
   }
  }break; case 3:{if(!parent_object)RETIRE();facing=parent_object->facing;rotation_z=parent_object->rotation_z;if(parent_object->frame_index>1)RETIRE();position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;facing=parent_object->facing;}
  break;}
  STEP();if(position_x>1780.0 || position_x<-500.0 || position_y>1400.0f || position_y<-560.0f)RETIRE();
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(frame_timer==0 && frame_index==3)--lifetime_330;return;
 case 930:
  if(collision_result==5)RETIRE();
  switch(sequence_index){case 0:case 1:case 2:{
   if (frame_index < 2) {
    switch (sequence_index) {
    case 0:
     CORE->advance_state_six_counter_conditional(0);
     break;
    case 1:
     CORE->advance_state_six_counter_conditional(0);
     break;
    case 2:
     CORE->advance_state_six_counter_conditional(1);
     break;
    }
    if (fighter_of(owner_character).health <= 0 || CONTACT2468) {
     remaining_hits = 0;
     owner_character->dispatch_character_wave_handle(3);
     set_sequence_frame(2);
     release_secondary();
     velocity_x = -velocity_x * (0.5 - random_float(30) * D(0.01f));
     velocity_y = static_cast<float>(random_float(30) * D(0.05f)) + 5.0;
    }
    if(sequence_index==0 || sequence_index==1){if(frame_index==0){if(AT(owner_character,short,0x7a4)>0){remaining_hits=0;if(AT(owner_character,short,0x7a4)==60){next_sequence_block();return;}if(AT(owner_character,short,0x7a4)==1){remaining_hits=1;collision_result=0;}}}else field_344=0;}
    if(sequence_index==2){field_344=0;MOVE();rotation_z=spawn_params[0];}
   }
   if (frame_index == 2) {
    field_344 = 0;
    rotation_z -= 30.0;
    velocity_y -= 0.5;
    if (color_alpha <= 10) RETIRE();
    color_alpha -= 10;
   }
  }break; case 3:{if(!parent_object)RETIRE();facing=parent_object->facing;rotation_z=parent_object->rotation_z;if(parent_object->frame_index>1)RETIRE();position_x=facing*parent_object->velocity_x+parent_object->position_x;position_y=parent_object->velocity_y+parent_object->position_y;facing=parent_object->facing;}
  break;}
  if(AT(owner_character,short,0x7a4)==0)STEP();
  if((position_x>1780.0 || position_x<-500.0 || position_y>1400.0f || position_y<-560.0f))RETIRE();
  if(CORE->advance_frame_and_dispatch())--lifetime_330;if(frame_timer==0 && frame_index==3)--lifetime_330;return;
 case 980:update_ping_pong_motion();FRAME_EXIT();
 case 998:
  if(sequence_index==0){if(owner_character->current_action>153 && owner_character->current_action<158){position_x=facing*57+owner_character->position_x;position_y=owner_character->position_y+60.0;}if(owner_character->current_action>149 && owner_character->current_action<154){position_x=facing*57+owner_character->position_x;position_y=owner_character->position_y+94.0;}if(owner_character->current_action==158){position_x=facing*57+owner_character->position_x;position_y=owner_character->position_y+100.0;}if(owner_character->current_action<150 || owner_character->current_action>158){next_sequence_block();AT(owner_character,unsigned char,0x751)=0;}}
  if (sequence_index == 1) {
   if (color_alpha >= 10) {
    color_alpha -= 10;
    FRAME_EXIT();
   }
   RETIRE();
  }
  break;
 case 999:
  switch (sequence_index) {
  case 0:
  case 1:
  case 2:
   owner_character->position_x = position_x;
   if (position_x > 1480.0f || position_x < -200.0) RETIRE();
   if (sequence_index >= 1) velocity_y -= acceleration_y;
   break;
  case 4: {
   velocity_y -= D(0.35f);
   const double next_y = static_cast<double>(velocity_y) + position_y;
   if (next_y <= stage_surface_height()) {
    AT(owner_character, short, 0x78c) = 1;
    position_y = stage_surface_height();
    velocity_x = 0;
    velocity_y = 0;
    acceleration_y = 0;
    select_sequence(5);
    return;
   }
   break;
  }
  case 6:
   if (AT(owner_character, short, 0x78e) == 1) {
    next_sequence_block();
    facing = 1;
    return;
   }
   break;
  case 7:
  case 8:
   if (sequence_index >= 8) velocity_y -= acceleration_y;
   break;
  }
  position_x += facing * velocity_x;
  position_y += velocity_y;
  if (CORE->advance_frame_and_dispatch()) --lifetime_330;
  if (sequence_time == 0 && frame_timer == 0 &&
      frame_index == 0 && sequence_index == 1) {
   velocity_x = 15.0f;
   velocity_y = 15.0f;
   acceleration_y = 0.2f;
  }
  if (sequence_time == 0 && frame_timer == 0 &&
      frame_index == 0 && sequence_index == 8) {
   velocity_x = 15.0f;
   velocity_y = 15.0f;
   acceleration_y = 0.2f;
  }
  return;
 default:CORE->advance_frame_and_dispatch();return;
 }
 FRAME_EXIT();
}
#undef random_float
#undef AT
#undef D
#undef CORE
#undef MOTION
#undef MOVE
#undef STEP
#undef RETIRE
#undef FRAME_EXIT
#undef OUTSIDE
#undef CONTACT2468
#undef CONTACT24768
#undef WORDS
#undef SPAWN
#undef PARENTED
}
