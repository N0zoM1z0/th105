// Complete JP1.06a4231A0 hypothesis, including natural member unwinding.
#include "SelectConstructor.hpp"
#include "battle/GameMode.hpp"
#include "network/NetworkOwners.hpp"
#include "ui/design/DesignObjects.hpp"
#include "assets/CBitmapData.hpp"
#include "assets/PaletteData.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "battle/fighter/CharacterPolicyMaps.hpp"
#include "config/ScoreData.hpp"
#include "input/InputSelection.hpp"
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
void CSpriteEx::set_texture(th105::DesignTextureHandle handle,int x,int y,int width,int height)
{
 set_texture_options(handle,x,y,width,height,0,0);
}
#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/design/DesignObjectLookup.cpp"
#endif

namespace th105 {
#define AT(p,t,o) (*reinterpret_cast<t *>(reinterpret_cast<unsigned char *>(p)+(o)))
CSelect::CSelect()
 : background_2b4(0),names_34c(0),random_names_3f4(0),field_60c(0),
   pictures(),names_19f8(),music_2ccc(0)
{
 unsigned width,height;
 char path[260];char name[128];
 background_2b4=g_title_resource_manager.load_texture(select_ctor_bg,&width,&height);
 background_2b8.set_texture(background_2b4,0,0,width,height);
 names_34c=g_title_resource_manager.load_texture(select_ctor_names,&width,&height);
 names_350.set_texture(names_34c,0,0,256,64);
 random_names_3f4=g_title_resource_manager.load_texture(select_ctor_rnd_names,&width,&height);
 random_names_3f8.set_texture(random_names_3f4,0,0,256,64);
 character_design.load(select_ctor_character_design);
 int flags;
 CNetworkBase *network=get_network_session();
 if(network) {
  player_names[0]=&network->sprites[0];player_names[1]=&network->sprites[1];
  flags=network->score_flags;locked=false;
 } else {
  player_names[0]=&get_player_slot_record(0)->name_sprite;
  player_names[1]=&get_player_slot_record(1)->name_sprite;
  flags=get_score_data()->flags_04;locked=flags==0;
 }
 for(int i=0;i<16;++i) { character_design.bind_object_alt(&slots_5bc[i],i+100);slots_5bc[i]->enabled=true; }
 if(locked) { slots_5bc[13]->enabled=false;slots_5bc[14]->enabled=false; }
 if(flags&0x100) {
  for(int i=0;i<16;++i) { choices.push_back(select_ids_6208[i]);variants.push_back(select_ids_6248[i]);extras.push_back(select_ids_6288[i]); }
 } else if(flags!=0) {
  for(int i=0;i<7;++i) { choices.push_back(select_ids_6208[i]);variants.push_back(select_ids_6248[i]);int extra=-1;extras.push_back(extra); }
 } else {
  for(int i=0;i<5;++i) { choices.push_back(select_ids_6208[i]);variants.push_back(select_ids_6248[i]);int extra=-1;extras.push_back(extra); }
 }
 choice_count=choices.size();
 for(int i=0;i<2;++i) {
  wsprintfA(path,select_ctor_cursor_format,i+1);
  cursor_textures[i]=g_title_resource_manager.load_texture(path,&width,&height);
  cursor_images[i].set_texture(cursor_textures[i],0,0,width,height);
  character_design.find_object(&slots_5fc[i],i+200);
  character_design.bind_object_alt(&slots_604[i],i+300);
 }
 character_design.find_object(&anchor,400);
 back_textures[0]=g_title_resource_manager.load_texture(select_ctor_back1,&width,&height);
 back_textures[1]=g_title_resource_manager.load_texture(select_ctor_back2,&width,&height);
 for(int i=0;i<2;++i) {
  back_images[i].set_texture(back_textures[i],0,0,width,height);
  back_images[i].reset_transform();back_images[i].translate(anchor->position_x,anchor->position_y,0);
 }
 background_design.load(select_ctor_bg_design);
 for(int i=0;i<choice_count;++i) {
  wsprintfA(path,select_ctor_bg_picture_format,choices[i]);
  pictures[i]=g_title_resource_manager.load_texture(path,&width,&height);
  picture_images[i].set_texture(pictures[i],0,0,width,height);
  wsprintfA(path,select_ctor_bg_name_format,choices[i]);
  names_19f8[i]=g_title_resource_manager.load_texture(path,&width,&height);
  name_images[i].set_texture(names_19f8[i],0,0,width,height);
 }
 music_2ccc=g_title_resource_manager.load_texture(select_ctor_music,&width,&height);
 music_2cd0.set_texture(music_2ccc,0,0,512,16);
 background_design.find_object(&background_anchor_2cc4,100);
 background_design.find_object(&background_anchor_2cc8,200);
 background_design.find_object(&music_anchor,300);
 for(int i=0;i<3;++i) background_design.bind_object_alt(&slots_2cb8[i],i+500);
 slots_2cb8[0]->enabled=true;slots_2cb8[1]->enabled=true;
 field_2d84=0;field_2d80=0;field_2d7c=0;guide_mix=0;field_7f4=0;
 if(static_cast<int>(get_game_mode())==GAME_MODE_NETWORK_SERVER || static_cast<int>(get_game_mode())==GAME_MODE_NETWORK_CLIENT) { guides[0].load(3);guides[1].load(4); }
 else { guides[0].load(90);guides[1].load(91); }
 for(int i=0;i<15;++i) {
  wsprintfA(name,select_ctor_palette_format,character_key_to_name(i),0);
  g_bootstrap_mode.load_palette(name, &g_texture_palette, BitmapArgb1555);
  wsprintfA(name,select_ctor_stand_format,character_key_to_name(i));
  SelectEffectCall *manager=reinterpret_cast<SelectEffectCall *>(&effects[i][0]);
  manager->load_04(name,0);
  manager->spawn_0c(0,static_cast<float>(slots_604[0]->position_x+32.0),static_cast<float>(slots_604[0]->position_y+8.0),1,0,0);
  manager->spawn_0c(0,static_cast<float>(slots_604[1]->position_x+32.0),static_cast<float>(slots_604[1]->position_y+8.0),1,1,0);
 }
}
#undef AT
}
