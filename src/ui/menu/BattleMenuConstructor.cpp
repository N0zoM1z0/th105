// Original JP1.06a CMenuBattle constructor at 0x00440B50.
#include "ui/menu/BattleMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/menu/MenuCursor.hpp"
#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif
#include "ui/design/UiPrimitives.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "battle/GameMode.hpp"
#include <vector>
extern "C" th105::CInputManager *g_active_menu_input;
extern "C" const char battle_menu_story_path[], battle_menu_normal_path[], battle_menu_practice_path[];
namespace th105 {
CMenuBattle::CMenuBattle(CBattleManagerBase *owner)
 : owner_74(owner)
{
 menu_entries.clear();
 if(get_game_mode()==GAME_MODE_STORY || get_game_mode()==GAME_MODE_ARCADE || get_game_mode()==GAME_MODE_VS_COM) {
  design.load(battle_menu_story_path);
  menu_entries.push_back(0);
  menu_entries.push_back(1);
  menu_entries.push_back(3);
  menu_entries.push_back(4);
  for(unsigned i=0;i<menu_entries.size();++i) {
   design.bind_object_alt(&items[i],100+10*i);
   items[i]->enabled=true;
  }
 } else if(get_game_mode()==GAME_MODE_SPELL_PRACTICE) {
  design.load(battle_menu_practice_path);
  menu_entries.push_back(0);
  menu_entries.push_back(1);
  menu_entries.push_back(4);
  for(unsigned i=0;i<menu_entries.size();++i) {
   design.bind_object_alt(&items[i],100+10*i);
   items[i]->enabled=true;
  }
 } else {
  design.load(battle_menu_normal_path);
  menu_entries.push_back(0);
  menu_entries.push_back(1);
  menu_entries.push_back(2);
  menu_entries.push_back(3);
  menu_entries.push_back(4);
  for(unsigned i=0;i<menu_entries.size();++i) {
   design.bind_object_alt(&items[i],100+10*i);
   items[i]->enabled=true;
  }
 }
 cursor_50.bind_vertical(g_active_menu_input,menu_entries.size(),0);
 state_04=0;
}
}
