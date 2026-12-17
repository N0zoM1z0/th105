// JP1.06a 53CEA0: complete compiling hypothesis; not selected or exact.
// See docs/YOUMU_OBJECT_UPDATE_2026_10_25.md for reviewed facts and open questions.
#include "characters/YoumuObjectActionState.hpp"
namespace th105 {
#define D(v) static_cast<double>(v)
#define MOVE() motion_004.set_components(params_340[0],params_340[1])
#define STEP() do { x_ec+=facing_104*velocity_x_f4; y_f0+=velocity_y_f8; } while(0)
#define FRAME_EXIT() do { if(advance_frame()) retire(); return; } while(0)
#define RETIRE() do { retire(); return; } while(0)
#define SPAWN(a,l,c) spawn_unparented(a,x_ec,y_f0,static_cast<unsigned char>(facing_104),l,reinterpret_cast<const unsigned *>(payload),c)
#define SPAWN_AT(a,x,y,l,c) spawn_unparented(a,x,y,static_cast<unsigned char>(facing_104),l,reinterpret_cast<const unsigned *>(payload),c)
#define OUTSIDE(xhi,xlo,yhi,ylo) (x_ec>xhi || x_ec<xlo || y_f0>yhi || y_f0<ylo)
#define random_float(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
extern int g_battle_difficulty;
#define RADIAL_901(final_kind,hard_only) { \
 if(owner_348->word_174<=0) RETIRE(); \
 if(time_counter_144%2==0 && word_364<8) { \
  if(word_364==0) field_370=params_340[0]+90.0; \
  if(word_364==1) field_370=params_340[0]-90.0; \
  if(word_364==2) field_370=params_340[0]; \
  if(word_364==3) field_370=params_340[0]+180.0; \
  if(word_364==4) field_370=params_340[0]+45.0; \
  if(word_364==5) field_370=params_340[0]+135.0; \
  if(word_364==6) field_370=params_340[0]-45.0; \
  if(word_364==7) field_370=params_340[0]-135.0; \
  if(word_364%2==0) owner_348->dispatch_character_wave_handle(1); \
  payload[0]=90.0+field_370; payload[1]=0.5f; payload[2]=2; \
  SPAWN_AT(901,static_cast<float>(lookup_orientation_cosine_quantized_abs(-field_370)*100.0*facing_104+x_ec),static_cast<float>(lookup_orientation_sine_quantized_abs(-field_370)*100.0+y_f0),1,3); \
  ++word_364; \
 } \
 if(time_counter_144>=params_340[1]) { \
  payload[0]=0; payload[1]=0; payload[2]=0; SPAWN(901,1,3); \
  float fragments[3]; \
  for(int n=0;n<6;++n) { fragments[0]=random_float(360); fragments[1]=static_cast<float>(random_float(50)*D(0.1f))+10.0; fragments[2]=1; spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,reinterpret_cast<const unsigned *>(fragments),3); } \
  payload[1]=0.5f; payload[2]=final_kind; SPAWN(901,1,3); payload[2]=1; SPAWN(901,1,3); \
  if(!(hard_only) || g_battle_difficulty==3) { \
   for(int n=0;n<4;++n) { fragments[0]=random_float(360); fragments[1]=static_cast<float>(random_float(50)*D(0.1f))+5.0; fragments[2]=7; spawn_unparented(901,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,reinterpret_cast<const unsigned *>(fragments),3); } \
  } \
  owner_348->dispatch_character_wave_handle(4); RETIRE(); \
 } \
}
void YoumuObjectUpdateView::update_action_state()
{
 float payload[5];
 switch(action_id_13c) {
 case 800:
  if(state_180==5) RETIRE();
  if(sequence_index_13e==0) {
   if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) RETIRE();
   MOVE(); STEP();
   if(time_counter_144%2==0) {
    owner_348->dispatch_character_wave_handle(0);
    payload[0]=0; payload[1]=0; payload[2]=2; payload[3]=0; payload[4]=params_340[4];
    SPAWN(800,1,5); payload[2]=3; SPAWN(800,1,5); ++word_364;
   }
   if(word_364>=params_340[3]) RETIRE();
  }
  if(sequence_index_13e==1) {
   if(frame_index_140==0) {
    if(emit_repeated(0,0,3)) RETIRE();
    params_340[1]+=0.5;
    if(state_180!=0) { next_sequence_frame(); byte_184=0; }
    if(OUTSIDE(1380.0f,-100.0,1200.0f,-120.0)) RETIRE();
    MOVE(); STEP();
   } else {
    scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-D(0.01f));
    if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE();
   }
  }
  if(sequence_index_13e==2) {
   field_370+=5.0; if(field_370>90.0f) field_370=90;
   field_374-=D(0.005f);
   scale_y_120=scale_x_11c=static_cast<float>(lookup_orientation_cosine_quantized_abs(field_370)+field_374);
   if(time_counter_144>=18) { if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE(); }
   else { if(emit_repeated(0,0,3)) RETIRE(); }
   if(time_counter_144==18) { payload[0]=0; payload[1]=5; payload[2]=1; payload[3]=0; payload[4]=params_340[4]; SPAWN(800,1,5); }
  }
  if(sequence_index_13e==3) {
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+0.25);
   if(color_a_113>=20) color_a_113-=20; else RETIRE(); color_g_111-=20; color_r_112-=20;
  }
  FRAME_EXIT();
 case 801:
  if(state_180==5) RETIRE();
  if(sequence_index_13e==0) {
   if(frame_index_140==0) {
    if(emit_repeated(0,0,3)) RETIRE(); params_340[1]+=0.5;
    if(state_180!=0) { next_sequence_frame(); byte_184=0; }
    if(OUTSIDE(1380.0f,-100.0,1200.0f,-120.0)) RETIRE();
    MOVE(); STEP();
   } else {
    scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-D(0.01f));
    if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE();
   }
  }
  if(sequence_index_13e==1) {
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c*D(0.9f));
   if(time_counter_144==0) { payload[0]=params_340[0]; payload[1]=6; payload[2]=0; SPAWN(801,1,3); }
   if(time_counter_144>=0) { if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE(); }
  }
  if(sequence_index_13e==2) {
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+0.25);
   if(color_a_113>=40) color_a_113-=40; else RETIRE(); color_g_111-=40; color_r_112-=40;
  }
  FRAME_EXIT();
 case 810:
  byte_17c=0; if(state_180==5) RETIRE();
  if(sequence_index_13e==0) {
   if(state_180==6) { ++word_384; ++byte_184; state_180=0; }
   if(frame_index_140==5) {
    --word_364;
    if(byte_184==0 || word_364<=0 || ((owner_348->action_id_13c==500 || owner_348->action_id_13c==501) && owner_348->frame_index_140==0)) { next_sequence_frame(); return; }
   }
   if(emit_repeated(0,0,0)) RETIRE(); rotation_12c+=30.0;
  }
  if(sequence_index_13e==1) {
   if(state_180==6) { ++word_384; ++byte_184; state_180=0; }
   if(frame_index_140==5) {
    --word_364;
    if(state_180!=0 && ++word_366>=6) { word_366=0; state_180=0; }
    if(byte_184==0 || word_364<=0 || ((owner_348->action_id_13c==500 || owner_348->action_id_13c==501) && owner_348->frame_index_140==0)) { set_sequence_frame(7); return; }
    if(time_counter_144>=15) { next_sequence_frame(); return; }
   }
   if(frame_index_140==6) {
    --word_364;
    if(state_180!=0 && ++word_366>=6) { word_366=0; state_180=0; }
    if(byte_184==0 || word_364<=0 || ((owner_348->action_id_13c==500 || owner_348->action_id_13c==501) && owner_348->frame_index_140==0)) { next_sequence_frame(); return; }
   }
   if(emit_repeated(0,0,0)) RETIRE(); rotation_12c+=30.0;
  }
  velocity_x_f4*=D(0.95f); if(velocity_x_f4<D(0.1f)) velocity_x_f4=0.1f;
  x_ec+=facing_104*velocity_x_f4;
  if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
  return;
 case 811:
  byte_17c=1; if(state_180==5) RETIRE();
  if(sequence_index_13e==0) {
   if(owner_348->action_id_13c!=520 && owner_348->action_id_13c!=521) RETIRE();
   x_ec=facing_104*owner_348->velocity_x_f4+owner_348->x_ec; y_f0=owner_348->velocity_y_f8+owner_348->y_f0;
  }
  if(sequence_index_13e==1) {
   if(owner_348->action_id_13c!=520 && owner_348->action_id_13c!=521) RETIRE();
   x_ec=facing_104*owner_348->velocity_x_f4+owner_348->x_ec; y_f0=owner_348->velocity_y_f8+owner_348->y_f0;
  }
  if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
  return;
 case 812:
  byte_17c=2; if(state_180==5) RETIRE();
  if(sequence_index_13e==0) {
   if(owner_348->action_id_13c!=540) RETIRE();
   if(owner_348->sequence_index_13e==0) { x_ec=facing_104*owner_348->velocity_x_f4+owner_348->x_ec; y_f0=owner_348->velocity_y_f8+owner_348->y_f0; }
  }
  if(sequence_index_13e==1) {
   if(owner_348->action_id_13c!=540) RETIRE();
   if(owner_348->sequence_index_13e==1) { x_ec=facing_104*owner_348->velocity_x_f4+owner_348->x_ec; y_f0=owner_348->velocity_y_f8+owner_348->y_f0; }
  }
  if(sequence_index_13e==0) {
   if(owner_348->action_id_13c!=540) RETIRE();
   if(owner_348->sequence_index_13e==2 || owner_348->sequence_index_13e==7) { x_ec=facing_104*owner_348->velocity_x_f4+owner_348->x_ec; y_f0=owner_348->velocity_y_f8+owner_348->y_f0; }
  }
  if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
  return;
 case 813:
  switch(sequence_index_13e) {
  case 0:
   if(color_a_113<8) RETIRE();
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c*D(0.99f)); velocity_y_f8-=D(0.15f); color_a_113-=8; break;
  case 1:
   if(color_a_113<20) RETIRE(); rotation_12c+=15.0;
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.05f)); color_a_113-=20; break;
  }
  STEP(); FRAME_EXIT();
 case 815:
  byte_17c=4; if(state_180==5) RETIRE();
  if(sequence_index_13e<=1) {
   if(emit_repeated(0,3,5)) RETIRE();
   if(state_180==6) {
    if(++word_384<10) { ++byte_184; state_180=0; }
    else { byte_184=0; select_sequence(2); return; }
   }
   if(state_180!=0 && byte_184>0 && ++word_364>=7) { word_364=0; state_180=0; }
   velocity_x_f4-=0.5; if(velocity_x_f4<5.0f) velocity_x_f4=5;
   if(byte_184<=0 || time_counter_144>=120) { select_sequence(2); return; }
  }
  if(sequence_index_13e==2) { velocity_x_f4-=D(0.2f); if(velocity_x_f4<0.0f) velocity_x_f4=0; }
  if(sequence_index_13e<=4 && sequence_index_13e>=3) {
   if(emit_repeated(0,3,5)) RETIRE();
   if(state_180==6) {
    if(++word_384<10) { ++byte_184; state_180=0; }
    else { byte_184=0; select_sequence(5); return; }
   }
   if(state_180!=0 && byte_184>0 && ++word_364>=7) { word_364=0; state_180=0; }
   velocity_x_f4-=0.5; if(velocity_x_f4<5.0f) velocity_x_f4=5;
   if(byte_184<=0 || time_counter_144>=120) { select_sequence(5); return; }
  }
  if(sequence_index_13e==5) { velocity_x_f4-=D(0.2f); if(velocity_x_f4<0.0f) velocity_x_f4=0; }
  if(x_ec>1500.0f || x_ec<-300.0f) RETIRE();
  STEP(); if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==3) retire();
  return;
 case 817:
  if(word_364==0) {
   if((owner_348->action_id_13c!=545 && owner_348->action_id_13c!=546) || owner_348->frame_index_140>=7) { word_364=1; velocity_x_f4=owner_348->velocity_x_f4; }
   x_ec=owner_348->x_ec; y_f0=owner_348->y_f0;
  } else {
   if(velocity_x_f4<0.0f) velocity_x_f4=0;
   velocity_x_f4*=D(0.98f); x_ec+=facing_104*velocity_x_f4;
   if(color_a_113<10) RETIRE(); scale_y_120*=D(0.92f); scale_x_11c+=D(0.05f); color_a_113-=10;
  }
  FRAME_EXIT();
 case 818:
  switch(sequence_index_13e) {
  case 0:
   if(state_180==6) { ++word_384; ++byte_184; state_180=0; }
   publish_bounds_descriptor(static_cast<int>(scale_x_11c*-80.0),static_cast<int>(scale_y_120*80.0),static_cast<int>(scale_x_11c*80.0),static_cast<int>(scale_y_120*-80.0),0,0,0);
   if(color_a_113>=8) color_a_113-=8; else RETIRE(); if(color_a_113<=64) byte_184=0;
   scale_x_11c+=params_340[1]; params_340[1]-=D(0.15f); if(params_340[1]<0.02f) params_340[1]=0.02f; scale_y_120=scale_x_11c; break;
  case 1:
   if(color_a_113>=10) color_a_113-=10; else RETIRE(); rotation_12c+=field_370; field_370*=D(0.98f); scale_x_11c+=D(0.1f); scale_y_120*=D(0.85f); break;
  case 2:
   MOVE(); params_340[1]*=D(0.9f); scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c*D(0.98f));
   if(color_a_113>=10) color_a_113-=10; else RETIRE(); break;
  }
  STEP(); FRAME_EXIT();
 case 820:
  byte_17c=8; if(state_180==5) RETIRE();
  if(sequence_index_13e==0) {
   if(state_180==0) {
    if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
     for(int n=0;n<3;++n) emit_fighter_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
     RETIRE();
    }
    if(OUTSIDE(1380.0f,-100.0,800.0,-120.0)) RETIRE();
    MOVE();
   } else {
    scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-D(0.01f));
    if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE();
   }
  }
  STEP(); if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
  return;
 case 821:
  if(state_180==5 || (owner_348->action_id_13c!=565 && owner_348->action_id_13c!=566)) RETIRE();
  position_relative(150,115); if(advance_frame()) retire();
  if(frame_timer_142==0 && frame_index_140==3) scale_x_11c=6;
  return;
 case 823:
  if(state_180==5) RETIRE();
  switch(sequence_index_13e) {
  case 0:
   if(emit_repeated(0,1,5)) RETIRE(); advance_six(4);
   if(OUTSIDE(1480.0f,-200.0,1300.0f,-200.0)) RETIRE();
   if(time_counter_144%3==0) {
    payload[0]=random_float(360); payload[1]=random_float(60)*D(0.1f)+5.0; payload[2]=3; SPAWN(823,1,3);
   }
   if(byte_184<=0) {
    payload[0]=0; payload[1]=0; payload[2]=4; SPAWN(823,1,3);
    for(int n=0;n<6;++n) { payload[0]=random_float(360); payload[1]=random_float(60)*D(0.1f)+3.0; payload[2]=1; SPAWN(823,1,3); }
    RETIRE();
   }
   scale_y_120=scale_x_11c=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144*6.0))*D(0.2f)+D(0.8f));
   MOVE(); STEP(); break;
  case 1:
   field_370*=D(0.9f); if(field_370<=0.02f) field_370=0.02f;
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+field_370);
   if(time_counter_144>=2) { if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE(); }
   break;
  case 2:
   scale_x_11c+=D(0.01f); scale_y_120*=D(0.95f);
   if(color_a_113>=20) color_a_113-=20; else RETIRE(); break;
  case 3:
   MOVE(); params_340[1]*=D(0.9f); if(color_a_113>=10) color_a_113-=10; else RETIRE(); STEP(); break;
  case 4:
   MOVE(); params_340[1]*=D(0.9f); if(color_a_113>=10) color_a_113-=10; else RETIRE(); STEP(); break;
  }
  FRAME_EXIT();
 case 850:
  if(state_180==5) RETIRE();
  if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
  return;
 case 851:
  if(state_180==5 || owner_348->action_id_13c!=601) RETIRE();
  x_ec=facing_104*owner_348->velocity_x_f4+owner_348->x_ec; y_f0=owner_348->velocity_y_f8+owner_348->y_f0;
  if(owner_348->word_186==0) { if(advance_frame()) retire(); }
  return;
 case 852:
  switch(sequence_index_13e) {
  case 0:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.4f));
   if(time_counter_144>=5) { if(color_a_113>25) color_a_113-=25; else RETIRE(); color_g_111-=25; color_b_110-=25; } break;
  case 1:
   rotation_12c+=field_370; field_370*=D(0.98f); if(field_370<=D(0.1f)) field_370=0.1f;
   scale_y_120=scale_x_11c=static_cast<float>(field_374+scale_x_11c); field_374*=D(0.9f);
   if(color_a_113>5) color_a_113-=5; else RETIRE(); break;
  }
  FRAME_EXIT();
 case 853:
  if(state_180==5) RETIRE();
  if(sequence_index_13e==1) {
   motion_004.set_components(params_340[0],100); scale_x_11c+=D(0.2f); scale_y_120-=D(0.1f);
   if(scale_y_120<=0.0f) RETIRE(); STEP();
  }
  if(sequence_index_13e==3) {
   scale_x_11c+=D(0.1f); scale_y_120*=D(0.98f);
   if(time_counter_144>=5) { if(color_a_113>=10) color_a_113-=10; else RETIRE(); }
  }
  if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==3) retire();
  return;
 case 854:
  if(state_180==5 || owner_348->action_id_13c!=604) RETIRE();
  x_ec=facing_104*owner_348->velocity_x_f4+owner_348->x_ec; y_f0=owner_348->velocity_y_f8+owner_348->y_f0;
  if(owner_348->word_186==0) { if(advance_frame()) retire(); }
  return;
 case 855:
  switch(sequence_index_13e) {
  case 0:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.4f));
   if(time_counter_144>=15) { if(color_a_113>20) color_a_113-=20; else RETIRE(); color_g_111-=20; color_b_110-=20; }
   break;
  case 1:
   rotation_12c+=field_370; field_370*=D(0.98f); if(field_370<=D(0.1f)) field_370=0.1f;
   scale_y_120=scale_x_11c=static_cast<float>(field_374+scale_x_11c); field_374*=D(0.9f);
   if(color_a_113>5) color_a_113-=5; else RETIRE(); break;
  case 2:
   motion_004.set_components(params_340[0],6); scale_x_11c+=D(0.05f); scale_y_120*=D(0.99f);
   if(time_counter_144>=10) { if(color_a_113>5) color_a_113-=5; else RETIRE(); }
   STEP(); break;
  }
  FRAME_EXIT();
 case 856:
  switch(sequence_index_13e) {
  case 0:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(frame_index_140>=1) { if(color_a_113>=15) color_a_113-=15; else RETIRE(); } break;
  case 1:
   velocity_y_f8-=D(0.2f); velocity_x_f4*=D(0.98f); rotation_12c+=field_370; field_370*=D(0.95f);
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.001f));
   if(color_a_113>=5) { STEP(); color_a_113-=5; } else RETIRE(); break;
  case 2:
   scale_y_120+=field_370; field_370*=D(0.95f); scale_x_11c*=D(0.9f);
   if(time_counter_144>=5) { if(color_a_113>=15) color_a_113-=15; else RETIRE(); } break;
  case 4:
   advance_six(0); scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(color_a_113>=10) color_a_113-=10; else RETIRE(); break;
  case 5:
   if(owner_348->word_174<=0) RETIRE();
   if(time_counter_144>=params_340[1]) {
    payload[0]=0; payload[1]=0; payload[2]=4; SPAWN(856,1,3); payload[2]=0;
    SPAWN_AT(856,static_cast<float>(x_ec+100.0-random_float(200)),static_cast<float>(random_float(400)+y_f0),1,3);
    RETIRE();
   }
   break;
  }
  if(advance_frame()) retire();
  if(sequence_index_13e==0 && frame_timer_142==0 && frame_index_140==1) {
   for(int n=0;n<6;++n) { payload[0]=random_float(360); payload[1]=static_cast<float>(random_float(50)*D(0.1f))+5.0; payload[2]=1; SPAWN(856,1,3); }
  }
  return;
 case 857:
  switch(sequence_index_13e) {
  case 0: case 1: case 2:
   if(word_364%20==0 && sequence_index_13e<2) { payload[0]=0; payload[1]=0; payload[2]=3; SPAWN_AT(857,static_cast<float>(facing_104*110+x_ec),y_f0,1,3); }
   ++word_364; advance_six(0); advance_phase(0);
   if(state_180!=0 && ++word_366>=5) { word_366=0; byte_184=1; state_180=0; }
   if(sequence_index_13e<=1) {
    payload[0]=random_float(40)-100.0; payload[1]=random_float(25)+5.0; payload[2]=4;
    SPAWN_AT(857,static_cast<float>(facing_104*(random_float(150)+25.0)+x_ec),static_cast<float>(y_f0+50.0),1,3);
    position_relative(50,0);
    if(sequence_index_13e==1) {
     if(owner_348->action_id_13c!=607 || owner_348->frame_index_140>=10) { byte_184=0; next_sequence_block(); return; }
     else position_relative(50,0);
    }
   }
   break;
  case 3:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(color_a_113>=15) color_a_113-=15; else RETIRE(); break;
  case 4:
   velocity_y_f8-=D(0.4f); velocity_x_f4*=D(0.99f); rotation_12c+=field_370; field_370*=D(0.98f);
   if(time_counter_144>=60) { if(color_a_113>=10) color_a_113-=10; else RETIRE(); } STEP(); break;
  }
  if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==3) retire();
  return;
 case 899:
  target_170=owner_348->target_170;
  if(sequence_index_13e!=1 && sequence_index_13e!=4 && sequence_index_13e!=6 && sequence_index_13e!=7 && (owner_348->action_id_13c==602 || owner_348->action_id_13c==605)) {
   word_174=0; owner_348->word_7e6=0; select_sequence(6); word_364=0; word_344=1; return;
  }
  switch(sequence_index_13e) {
  case 0:
   color_a_113=owner_348->color_a_113; byte_17c=-1; owner_348->byte_7e5=0; facing_104=owner_348->facing_104;
   if(owner_348->action_id_13c==720 && (owner_348->sequence_index_13e==1 || owner_348->sequence_index_13e==2)) {
    velocity_x_f4+=1.5; velocity_y_f8=0;
    if(x_ec>1380.0f || x_ec<-100.0) velocity_x_f4=0;
   } else if(owner_348->word_7e8==0) {
    if(facing_104==1) velocity_x_f4=(owner_348->x_ec-100.0-x_ec)*D(0.025f);
    if(facing_104==-1) velocity_x_f4=(owner_348->x_ec+100.0-x_ec)*D(-0.025f);
    velocity_y_f8=(owner_348->y_f0+200.0-y_f0)*D(0.025f);
   } else {
    if(facing_104==1) velocity_x_f4=(target_170->x_ec-100.0-x_ec)*D(0.025f);
    if(facing_104==-1) velocity_x_f4=(target_170->x_ec+100.0-x_ec)*D(-0.025f);
    velocity_y_f8=(target_170->y_f0+200.0-y_f0)*D(0.025f);
   }
   word_364+=2; if(word_364>=360) word_364-=360;
   scale_y_120=scale_x_11c=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(word_364))*D(0.2f)+1.0);
   if(word_364%10==0) {
    payload[0]=0; payload[1]=0; payload[2]=1;
    SPAWN_AT(899,static_cast<float>(random_float(50)-25.0+x_ec),static_cast<float>(random_float(50)-25.0+y_f0),-1,3);
   }
   if(owner_348->word_7e6==1) { word_174=0; owner_348->word_7e6=0; select_sequence(2); word_364=0; owner_348->dispatch_character_wave_handle(1); return; }
   if(owner_348->word_7e6==2) {
    word_174=0; state_180=0; byte_33c=1; byte_184=1;
    params_340[0]=-atan2_degrees(static_cast<float>(target_170->y_f0-y_f0+100.0),static_cast<float>(facing_104*(target_170->x_ec-x_ec)));
    if(params_340[0]>10.0f) params_340[0]=10; if(params_340[0]<-10.0f) params_340[0]=-10; params_340[1]=40;
    owner_348->word_7e6=0; select_sequence(3); byte_17c=-1; word_364=0; owner_348->dispatch_character_wave_handle(2); return;
   }
   if(owner_348->word_7e6==3) { word_174=0; owner_348->word_7e6=0; select_sequence(5); word_364=0; owner_348->dispatch_character_wave_handle(1); return; }
   if(owner_348->word_7e6==4) {
    word_174=0; owner_348->word_7e6=0; byte_33c=1; byte_184=1; state_180=0;
    params_340[0]=-atan2_degrees(static_cast<float>(target_170->y_f0-y_f0+100.0),static_cast<float>(facing_104*(target_170->x_ec-x_ec)));
    if(params_340[0]>10.0f) params_340[0]=10; if(params_340[0]<-10.0f) params_340[0]=-10; params_340[1]=40;
    select_sequence(8); byte_17c=3; word_364=0; owner_348->dispatch_character_wave_handle(2); return;
   }
   if(owner_348->word_7e6==5) { word_174=0; owner_348->word_7e6=0; select_sequence(9); word_364=0; owner_348->dispatch_character_wave_handle(1); return; }
   if(owner_348->word_7e6==6) { word_174=0; owner_348->word_7e6=0; select_sequence(10); field_370=0; word_364=0; owner_348->dispatch_character_wave_handle(1); return; }
   if(owner_348->word_7e6==10) { select_sequence(11); word_364=0; return; }
   break;
  case 1:
   if(color_a_113>=13) color_a_113-=13; else RETIRE(); scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c*D(0.94f)); velocity_y_f8-=D(0.1f); break;
  case 2:
   owner_348->word_7e6=0; owner_348->byte_7e5=1; velocity_x_f4*=0.5; velocity_y_f8*=0.5;
   if(time_counter_144>=10 && time_counter_144%5==0 && word_364<=10) {
    owner_348->dispatch_character_wave_handle(0);
    payload[0]=static_cast<float>(word_364*20); payload[1]=0; payload[2]=1;
    SPAWN_AT(801,static_cast<float>(lookup_orientation_cosine_quantized_abs(-payload[0])*50.0*facing_104+x_ec),static_cast<float>(lookup_orientation_sine_quantized_abs(-payload[0])*50.0+y_f0),1,3);
    payload[0]=word_364*20+180.0;
    SPAWN_AT(801,static_cast<float>(lookup_orientation_cosine_quantized_abs(-payload[0])*50.0*facing_104+x_ec),static_cast<float>(lookup_orientation_sine_quantized_abs(-payload[0])*50.0+y_f0),1,3);
    ++word_364;
   }
   if((owner_348->action_id_13c>49 && owner_348->action_id_13c<150) || time_counter_144>=90) { owner_348->byte_7e5=0; select_sequence(0); word_364=0; return; }
   break;
  case 3:
   owner_348->word_7e6=0; advance_six(0);
   if(word_174<=-1) { byte_184=0; params_340[1]=0; velocity_x_f4=0; velocity_y_f8=0; select_sequence(0); byte_33c=-1; owner_348->byte_7e5=0; return; }
   if(time_counter_144>=14 || x_ec>1380.0f || x_ec<-100.0) {
    params_340[1]-=4.0;
    if(params_340[1]<=0.0f) { velocity_x_f4=0; velocity_y_f8=0; select_sequence(0); byte_33c=-1; owner_348->byte_7e5=0; return; }
   } else { payload[0]=params_340[1]; payload[1]=0; payload[2]=4; SPAWN(899,1,3); }
   MOVE(); break;
  case 4:
   if(color_a_113>=20) color_a_113-=20; else RETIRE(); rotation_12c+=15.0; scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.05f)); break;
  case 5:
   owner_348->word_7e6=0; owner_348->byte_7e5=1; velocity_x_f4*=0.5; velocity_y_f8*=0.5;
   if(time_counter_144>=30 && time_counter_144%5==0 && word_364<=17) {
    owner_348->dispatch_character_wave_handle(0);
    payload[0]=static_cast<float>(word_364*25); payload[1]=0; payload[2]=1;
    SPAWN_AT(801,static_cast<float>(lookup_orientation_cosine_quantized_abs(-payload[0])*50.0*facing_104+x_ec),static_cast<float>(lookup_orientation_sine_quantized_abs(-payload[0])*50.0+y_f0),1,3);
    payload[0]=word_364*25+180.0;
    SPAWN_AT(801,static_cast<float>(lookup_orientation_cosine_quantized_abs(-payload[0])*50.0*facing_104+x_ec),static_cast<float>(lookup_orientation_sine_quantized_abs(-payload[0])*50.0+y_f0),1,3);
    ++word_364;
   }
   if((owner_348->action_id_13c>49 && owner_348->action_id_13c<150) || time_counter_144>=90) { owner_348->byte_7e5=0; select_sequence(0); word_364=0; return; }
   break;
  case 6:
   owner_348->word_7e6=0; owner_348->byte_7e5=1; byte_33c=1;
   if(owner_348->action_id_13c!=602 && owner_348->action_id_13c!=605) { owner_348->byte_7e5=0; field_114=0; select_sequence(0); byte_33c=-1; word_364=0; return; }
   if(owner_348->word_7ea>0) { byte_33c=-1; color_a_113=128; select_sequence(7); return; }
   facing_104=owner_348->facing_104;
   if(facing_104==1) velocity_x_f4=(owner_348->x_ec-x_ec)*D(0.1f);
   if(facing_104==-1) velocity_x_f4=(owner_348->x_ec-x_ec)*D(-0.1f);
   velocity_y_f8=(owner_348->y_f0+100.0-y_f0)*D(0.1f); break;
  case 7:
   owner_348->word_7e6=0; owner_348->byte_7e5=1;
   if(owner_348->word_7ea>0) { field_114=1; apply_owner_record(10); return; }
   owner_348->byte_7e5=0; word_344=0; field_114=0; color_a_113=255; select_sequence(0); word_364=0; return;
  case 8:
   owner_348->word_7e6=0; advance_six(0);
   if(state_180==1) owner_348->word_7e8=180;
   if(time_counter_144>=14 || x_ec>1380.0f || x_ec<-100.0 || word_174<=(-1-owner_348->byte_607)*500) {
    byte_184=0; params_340[1]=0; velocity_x_f4=0; velocity_y_f8=0; select_sequence(0); byte_33c=-1; owner_348->byte_7e5=0; return;
   }
   payload[0]=params_340[1]; payload[1]=0; payload[2]=1; SPAWN(813,1,3);
   if(time_counter_144%2==0) {
    payload[0]=random_float(360); payload[1]=0; payload[2]=0;
    SPAWN_AT(813,static_cast<float>(x_ec+50.0-random_float(100)),static_cast<float>(y_f0+50.0-random_float(100)),1,3);
   }
   MOVE(); break;
  case 9:
   owner_348->word_7e6=0; owner_348->byte_7e5=1; velocity_x_f4*=0.5; velocity_y_f8*=0.5;
   if(time_counter_144>=10) {
    velocity_x_f4=0; velocity_y_f8=0;
    if(word_364<=4) {
     if(time_counter_144%7==0) {
      payload[0]=static_cast<float>(word_364*20); payload[1]=0.5f; if(owner_348->byte_60b>=3) payload[1]=0.6f;
      payload[2]=0; SPAWN(818,1,3); ++word_364;
     }
     if(time_counter_144%10==0) { payload[0]=random_float(360); payload[1]=0; payload[2]=1; SPAWN(818,1,3); }
     if(time_counter_144%2==0) { payload[0]=random_float(360); payload[1]=random_float(60)*D(0.1f)+10.0; payload[2]=2; SPAWN(818,1,3); }
    }
   }
   if((owner_348->action_id_13c>49 && owner_348->action_id_13c<150) || time_counter_144>=120) { owner_348->byte_7e5=0; select_sequence(0); word_364=0; return; }
   break;
  case 10:
   owner_348->word_7e6=0; owner_348->byte_7e5=1; velocity_x_f4*=0.5; velocity_y_f8*=0.5;
   if(time_counter_144>=5) {
    velocity_x_f4=0; velocity_y_f8=0;
    int limit;
    if(owner_348->byte_60f<=3) limit=3;
    if(owner_348->byte_60f<=1) limit=2;
    if(owner_348->byte_60f>=4) limit=4;
    if(word_364<=limit && time_counter_144%7==0) {
     payload[0]=30.0-field_370; payload[1]=15; payload[2]=0; SPAWN(823,1,3);
     ++word_364; field_370+=10.0; owner_348->dispatch_character_wave_handle(0);
    }
   }
   if((owner_348->action_id_13c>49 && owner_348->action_id_13c<150) || time_counter_144>=150) { owner_348->byte_7e5=0; select_sequence(0); word_364=0; return; }
   break;
  case 11:
   byte_17c=-1; owner_348->byte_7e5=0; facing_104=-1;
   velocity_x_f4=((640.0-x_ec)/30.0)*-1.0; velocity_y_f8=(350.0-y_f0)/30.0;
   if(velocity_x_f4>30.0) velocity_x_f4=30; if(velocity_x_f4<-30.0) velocity_x_f4=-30;
   if(velocity_y_f8>30.0) velocity_y_f8=30; if(velocity_y_f8<-30.0) velocity_y_f8=-30;
   word_364+=2; if(word_364>=360) word_364-=360;
   scale_y_120=scale_x_11c=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(word_364))*D(0.2f)+1.0);
   if(word_364%10==0) {
    payload[0]=0; payload[1]=0; payload[2]=1;
    SPAWN_AT(899,static_cast<float>(random_float(50)-25.0+x_ec),static_cast<float>(random_float(50)-25.0+y_f0),-1,3);
   }
   if(owner_348->action_id_13c!=740) { owner_348->word_7e6=0; select_sequence(0); return; }
   if(owner_348->sequence_index_13e==2) { next_sequence_block(); return; }
   break;
  case 12: {
   word_364+=2; if(word_364>=360) word_364-=360;
   scale_y_120=scale_x_11c=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(word_364))*D(0.2f)+1.0);
   if(word_364%10==0) {
    payload[0]=0; payload[1]=0; payload[2]=1;
    SPAWN_AT(899,static_cast<float>(random_float(50)-25.0+x_ec),static_cast<float>(random_float(50)-25.0+y_f0),-1,3);
   }
   if(owner_348->action_id_13c!=740) { owner_348->word_7e6=0; select_sequence(0); return; }
   velocity_x_f4=facing_104*((owner_348->x_ec-x_ec)/30.0); velocity_y_f8=(owner_348->y_f0-y_f0)/30.0;
   if(velocity_x_f4>30.0) velocity_x_f4=30; if(velocity_x_f4<-30.0) velocity_x_f4=-30;
   if(velocity_y_f8>30.0) velocity_y_f8=30; if(velocity_y_f8<-30.0) velocity_y_f8=-30;
   // Neither target switch assigns these locals for unsupported identifiers.
   // The source shape and out-of-range behavior remain under review.
   int period; float count;
   switch(g_battle_difficulty) { case 3: period=90; count=20; break; case 2: period=90; count=16; break; case 1: period=120; count=12; break; case 0: period=150; count=8; break; }
   if(time_counter_144%period==0) {
    float n=0;
    if(0.0<count) {
     do { payload[0]=n*360.0/count; payload[1]=random_float(15)*D(0.1f)+3.0; payload[2]=3; SPAWN(930,1,3); n+=1.0; } while(n<count);
    }
    payload[2]=7; SPAWN(930,1,3); owner_348->dispatch_character_wave_handle(1);
   }
   int period2;
   switch(g_battle_difficulty) { case 3: period2=120; break; case 2: period2=120; break; case 1: period2=120; break; case 0: period2=180; break; }
   if(time_counter_144%period2==0) {
    payload[0]=random_float(80)-40.0; payload[1]=0; payload[2]=0;
    SPAWN_AT(930,target_170->x_ec,static_cast<float>(target_170->y_f0+100.0),1,3); owner_348->dispatch_character_wave_handle(50);
   }
   break;
  }
  }
  STEP(); FRAME_EXIT();
 case 848:
  switch(sequence_index_13e) {
  case 0: if(owner_348->action_id_13c!=302) RETIRE(); position_relative(0,0); break;
  case 1: if(owner_348->action_id_13c!=304) RETIRE(); position_relative(0,0); break;
  }
  if(owner_348->word_186==0 && advance_frame()) RETIRE();
  if(frame_timer_142==0 && frame_index_140==0) retire();
  return;
 case 900:
  switch(sequence_index_13e) {
  case 0:
   scale_x_11c+=D(0.01f);
   if(word_364==0) {
    if(owner_348->word_174<=0) { word_364=2; return; }
    scale_y_120+=D(0.1f); if(scale_y_120>=1.0f) { scale_y_120=1; word_364=1; byte_184=1; }
   }
   if(word_364==1) {
    if(owner_348->word_174<=0 || time_counter_144>=90) { word_364=2; return; }
    publish_bounds_descriptor(0,10,static_cast<int>(scale_x_11c*330.0),-10,static_cast<short>(static_cast<int>(params_340[0])),0,0);
    advance_six(0); advance_phase(0);
    if(state_180!=0 && ++word_366>=10) { word_366=0; byte_184=1; state_180=0; }
    if(word_368==0 && owner_348->action_id_13c==710 && owner_348->word_730==1) {
     word_368=1;
     float x=static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0])*(scale_x_11c*300.0)*facing_104+x_ec);
     float y=static_cast<float>(scale_x_11c*300.0*lookup_orientation_sine_quantized_abs(-params_340[0])+y_f0);
     payload[0]=-atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y),static_cast<float>(facing_104*(target_170->x_ec-x)));
     payload[1]=2; payload[2]=1; SPAWN_AT(900,x,y,1,3);
     payload[1]=0.5f; payload[2]=4; SPAWN_AT(900,x,y,1,3);
     payload[1]=0.75f; payload[2]=4; SPAWN_AT(900,x,y,1,3);
     if(g_battle_difficulty!=0) {
      field_374=random_float(9); float count=(g_battle_difficulty==1)?10.0f:18.0f;
      float n=0;
      if(0.0<count) {
       do { payload[0]=static_cast<float>(n*(360.0/count)+field_374); payload[1]=5; payload[2]=2; SPAWN_AT(900,x,y,1,3); n+=1.0; } while(n<count);
      }
      payload[2]=3; SPAWN_AT(900,x,y,1,3);
     }
    }
   }
   if(word_364==2) { byte_184=0; scale_y_120*=D(0.98f); if(color_a_113>=15) color_a_113-=15; else RETIRE(); }
   break;
  case 1:
   scale_x_11c+=D(0.1f);
   if(word_364==0) {
    if(owner_348->word_174<=0) { word_364=2; return; }
    scale_y_120+=D(0.2f); if(scale_y_120>=1.0f) { scale_y_120=1; word_364=1; byte_184=1; }
   }
   if(word_364==1) {
    if(owner_348->word_174<=0 || time_counter_144>=90) { word_364=2; return; }
    publish_bounds_descriptor(0,10,static_cast<int>(scale_x_11c*330.0),-10,static_cast<short>(static_cast<int>(params_340[0])),0,0);
    advance_six(0); advance_phase(0);
    if(state_180!=0) { word_364=2; byte_184=0; }
   }
   if(word_364==2) { byte_184=0; scale_y_120*=D(0.99f); if(color_a_113>=5) color_a_113-=5; else RETIRE(); }
   MOVE(); STEP(); break;
  case 2:
   if(frame_index_140==0) {
    if(owner_348->word_174<=0) { next_sequence_frame(); byte_184=0; }
    params_340[1]+=D(0.01f);
    if(state_180!=0) { next_sequence_frame(); byte_184=0; }
    if(OUTSIDE(1380.0f,-100.0,1200.0f,-120.0)) RETIRE();
    MOVE(); STEP();
   } else {
    scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-D(0.01f));
    if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE();
   }
   break;
  case 3:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c*D(0.95f));
   if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE(); break;
  case 4:
   scale_x_11c+=params_340[1]; params_340[1]*=D(0.95f); scale_y_120=scale_x_11c;
   if(color_a_113>=10) color_a_113-=10; else RETIRE(); color_g_111-=10; color_r_112-=10; break;
  case 5:
   MOVE(); params_340[1]-=0.5; if(params_340[1]<0.5f) params_340[1]=0.5f;
   x_ec+=facing_104*velocity_x_f4; y_f0+=velocity_y_f8*0.25; rotation_12c=field_374+rotation_12c;
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.02f));
   if(time_counter_144>=0) { if(color_a_113>5) color_a_113-=5; else RETIRE(); } break;
  }
  FRAME_EXIT();
 case 901:
  switch(sequence_index_13e) {
  case 0:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.35f));
   if(color_a_113>=15) color_a_113-=15; else if(color_a_113<15) RETIRE(); break;
  case 1:
   velocity_y_f8-=D(0.2f); velocity_x_f4*=D(0.98f); rotation_12c+=field_370; field_370*=D(0.95f);
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.001f)); if(color_a_113>=5) color_a_113-=5; else RETIRE(); STEP(); break;
  case 2:
   MOVE(); STEP(); scale_x_11c+=D(0.1f); scale_y_120*=D(0.98f);
   if(time_counter_144<10) break; if(color_a_113>=20) color_a_113-=20; else RETIRE(); break;
  case 3: case 4:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+params_340[1]); params_340[1]*=D(0.95f); advance_six(0);
   if(color_a_113>=10) color_a_113-=10; else RETIRE(); break;
  case 5: RADIAL_901(3,0); break;
  case 6:
   if(owner_348->word_174<=0) RETIRE();
   if(time_counter_144%word_366==0 && word_364<word_368) {
    payload[0]=random_float(360); payload[1]=20; payload[2]=5; SPAWN(901,1,3);
    ++word_364; if(word_364>=word_368) RETIRE();
   }
   turn_heading(0,360,100); MOVE(); STEP(); break;
  case 7:
   if(frame_index_140==0) {
    if(owner_348->word_174<=0) { next_sequence_frame(); byte_184=0; }
    params_340[1]*=D(0.98f); if(params_340[1]<1.0f) params_340[1]=1;
    if(state_180!=0) { next_sequence_frame(); byte_184=0; }
    if(OUTSIDE(1380.0f,-100.0,1200.0f,-120.0)) RETIRE(); MOVE(); STEP();
   } else {
    scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-D(0.01f));
    if(color_a_113>=15) { color_g_111-=15; color_a_113-=15; color_r_112-=15; } else RETIRE();
   }
   break;
  case 8: RADIAL_901(4,1); break;
  }
  FRAME_EXIT();
 case 902:
  switch(sequence_index_13e) {
  case 0:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(frame_index_140>=1) { if(color_a_113>=15) color_a_113-=15; else RETIRE(); } break;
  case 1:
   velocity_y_f8-=D(0.1f); velocity_x_f4*=D(0.98f); rotation_12c+=field_370; field_370*=D(0.98f);
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.001f));
   if(time_counter_144>=120 || byte_184<=0) { if(color_a_113>=5) color_a_113-=5; else RETIRE(); } STEP(); break;
  case 2:
   scale_y_120+=field_370; field_370*=D(0.95f); scale_x_11c*=D(0.98f);
   if(time_counter_144>=5) { if(color_a_113>=5) color_a_113-=5; else RETIRE(); } break;
  case 3:
   scale_x_11c+=params_340[1]; params_340[1]*=D(0.95f); scale_y_120*=D(0.99f);
   if(time_counter_144>=10) { if(color_a_113>=10) color_a_113-=10; else RETIRE(); } break;
  case 4:
   advance_six(0); scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(color_a_113>=10) color_a_113-=10; else RETIRE(); break;
  case 5:
   if(owner_348->word_174<=0) RETIRE();
   if(time_counter_144%4==0) {
    payload[0]=10.0-random_float(45); payload[1]=0; payload[2]=2;
    field_370=static_cast<float>(y_f0+20.0-random_float(40));
    SPAWN_AT(902,static_cast<float>(random_float(100)+x_ec-50.0),field_370,static_cast<signed char>(2*(field_370<=y_f0)-1),3);
   }
   if(time_counter_144%5==0) {
    payload[0]=0; payload[1]=0; payload[2]=4; SPAWN(902,1,3); payload[2]=0;
    SPAWN_AT(902,static_cast<float>(x_ec+100.0-random_float(200)),static_cast<float>(random_float(200)+y_f0),1,3);
   }
   if(time_counter_144%10==0) {
    payload[0]=0; payload[1]=random_float(15)*D(0.01f)+D(0.2f); payload[2]=3;
    SPAWN_AT(902,static_cast<float>(x_ec+100.0-random_float(200)),y_f0,1,3);
   }
   MOVE(); STEP(); if(x_ec<-100.0 || x_ec>1380.0f) RETIRE(); break;
  case 6: case 7: case 8:
   if(word_364%20==0 && (sequence_index_13e==6 || sequence_index_13e==7)) {
    payload[0]=0; payload[1]=0; payload[2]=9; SPAWN_AT(902,static_cast<float>(facing_104*110+x_ec),y_f0,1,3);
   }
   ++word_364; advance_six(0); advance_phase(0);
   if(state_180!=0 && ++word_366>=15) { word_366=0; byte_184=1; state_180=0; }
   if(sequence_index_13e==7) {
    if(time_counter_144%5==0) {
     payload[0]=random_float(20)-90.0; payload[1]=random_float(15)+20.0; payload[2]=10;
     SPAWN_AT(902,static_cast<float>(facing_104*(random_float(150)+25.0)+x_ec),static_cast<float>(y_f0+50.0),1,3);
    }
    if(time_counter_144>=params_340[1] || owner_348->word_174<=0) { byte_184=0; next_sequence_block(); return; }
   }
   break;
  case 9:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(color_a_113>=15) color_a_113-=15; else RETIRE(); break;
  case 10:
   velocity_y_f8-=D(0.4f); if(velocity_y_f8<-3.0f) velocity_y_f8=-3;
   velocity_x_f4*=D(0.99f);
   if(field_370>0.0f && field_370<0.5f) field_370=0.5f;
   if(field_370<0.0f && field_370>-0.5f) field_370=-0.5f;
   rotation_12c+=field_370; field_370*=D(0.98f);
   if(time_counter_144>=300 || byte_184<=0 || owner_348->word_174<=0) { byte_184=0; if(color_a_113>=5) color_a_113-=5; else RETIRE(); } STEP(); break;
  }
  if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==9) RETIRE();
  if(sequence_index_13e==0 && frame_timer_142==0 && frame_index_140==1) {
   for(int n=0;n<3;++n) { payload[0]=-random_float(90)-45.0; payload[1]=static_cast<float>(random_float(70)*D(0.1f))+10.0; payload[2]=1; SPAWN(902,1,3); }
  }
  return;
 case 930:
  switch(sequence_index_13e) {
  case 0:
   if(word_364==0) {
    if(owner_348->word_174<=0) { word_364=1; return; }
    scale_x_11c+=D(0.2f); scale_y_120+=D(0.005f);
    if(time_counter_144>=60) {
     payload[0]=rotation_12c; payload[1]=0; payload[2]=6; SPAWN(930,1,3);
     owner_348->dispatch_character_wave_handle(51); scale_y_120=3; byte_184=1; next_sequence_block(); return;
    }
   } else {
    scale_y_120*=D(0.99f); if(color_a_113>=15) color_a_113-=15; else RETIRE();
   }
   break;
  case 1:
   velocity_y_f8*=D(0.9f); velocity_x_f4*=D(0.98f);
   if(time_counter_144>=10 || owner_348->word_174<=0) {
    owner_348->byte_7fc=0; if(color_a_113>=15) color_a_113-=15; else RETIRE();
   } else { owner_348->byte_7fc=1; owner_348->field_7f0=x_ec; owner_348->field_7f4=y_f0; owner_348->field_7f8=rotation_12c; }
   break;
  case 2:
   if(frame_index_140==0) {
    if(time_counter_144>=300 || byte_184<=0 || owner_348->word_174<=0) { next_sequence_frame(); byte_184=0; return; }
   } else {
    byte_184=0; scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c*D(0.95f)); velocity_x_f4=0; velocity_y_f8=0;
    if(color_a_113>=5) color_a_113-=5; else RETIRE();
   }
   if(x_ec<-100.0 || x_ec>1380.0f || y_f0<-200.0 || y_f0>1000.0) RETIRE(); STEP(); break;
  case 3:
   if(word_364==0) {
    if(g_battle_difficulty!=0 && owner_348->byte_7fc!=0) {
     float const dx=x_ec-owner_348->field_7f0,dy=y_f0-owner_348->field_7f4;
     double const yy=square_float_value(dy);
     double const distance=square_float_value(dx)+yy;
     double const sine_y=lookup_orientation_sine_quantized_abs(owner_348->field_7f8)*dy;
     float const projected=static_cast<float>(lookup_orientation_cosine_quantized_abs(owner_348->field_7f8)*dx+sine_y);
     if(distance-square_float_value(projected)<=2500.0) {
      float count;
      switch(g_battle_difficulty) { case 1: count=3; break; case 2: count=5; break; case 3: count=7; break; }
      payload[0]=0; payload[1]=0; payload[2]=4; SPAWN(930,1,3);
      int n=0;
      if(0.0<count) {
       do { payload[0]=random_float(360); payload[1]=random_float(20)*D(0.1f)+3.0; payload[2]=2; SPAWN(930,1,3); ++n; } while(n<count);
      }
      RETIRE();
     }
    }
    if(time_counter_144>=300 || byte_184<=0 || owner_348->word_174<=0) {
     payload[0]=0; payload[1]=0; payload[2]=4; SPAWN(930,1,3); scale_x_11c=2; word_364=1; scale_y_120=2;
    }
   } else {
    byte_184=0; scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c*D(0.95f)); velocity_x_f4=0; velocity_y_f8=0;
    if(color_a_113>=5) color_a_113-=5; else RETIRE();
   }
   if(x_ec<-100.0 || x_ec>1380.0f || y_f0<-200.0 || y_f0>1000.0) RETIRE(); STEP(); break;
  case 4:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(color_a_113>=10) color_a_113-=10; else RETIRE(); break;
  case 6:
   scale_x_11c+=0.5; scale_y_120+=field_370; field_370*=D(0.95f);
   if(color_a_113<5 || time_counter_144<15) RETIRE(); color_a_113-=5; break;
  case 7:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+D(0.2f));
   if(color_a_113>=15) color_a_113-=15; else RETIRE(); break;
  }
  FRAME_EXIT();
 case 980:
  update_ping_pong_motion(); FRAME_EXIT();
 case 999:
  switch(sequence_index_13e) {
  case 0: case 1: case 2:
   owner_348->x_ec=x_ec;
   if(x_ec>1480.0f || x_ec<-200.0) RETIRE();
   if(sequence_index_13e>=1) velocity_y_f8-=gravity_100; break;
  case 3: {
   velocity_y_f8-=D(0.1f); double const next_y=velocity_y_f8+D(y_f0);
   if(next_y<=stage_surface_height_at_x()) {
    owner_348->word_78c=1; y_f0=stage_surface_height_at_x(); velocity_x_f4=0; velocity_y_f8=0; gravity_100=0; select_sequence(4); return;
   }
   break;
  }
  case 5:
   if(owner_348->word_78e==1) { next_sequence_block(); facing_104=1; return; } break;
  case 6: case 7:
   if(sequence_index_13e>=7) velocity_y_f8-=gravity_100; break;
  }
  STEP(); if(advance_frame()) retire();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) { velocity_x_f4=17.5f; velocity_y_f8=15; gravity_100=0.2f; }
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==7) { velocity_x_f4=10; velocity_y_f8=14; gravity_100=0.05f; }
  break;
 default: advance_frame(); return;
 }
}
#undef RADIAL_901
#undef D
#undef MOVE
#undef STEP
#undef FRAME_EXIT
#undef RETIRE
#undef SPAWN
#undef SPAWN_AT
#undef OUTSIDE
}
