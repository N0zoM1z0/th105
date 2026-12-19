// JP1.06a deck category selection. Native callable1375 bytes; full owned
// COFF1396 including alignment and five-way table is independently equal.
#include <map>
#include "ui/design/DesignObjects.hpp"
#include <deque>
#include "battle/spell/SpellData.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "input/InputManager.hpp"
#include "ProfileDeckEdit.hpp"
#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif
extern "C" th105::CInputManager *g_active_menu_input;
namespace th105 {
// Lists the cards of a category: 0 all, 1 the common system cards, 2 and 3
// the character's cards of either kind, 4 the cards in the deck.
void CProfileDeckEdit::select_filter(signed char new_category)
{
 for (ProfileDeckCountMap::iterator it=counts.begin(); it!=counts.end();) {
  if (it->second==0) it=counts.erase(it);
  else ++it;
 }
 if (objects[7+category])
  objects[7+category]->enabled=false;
 switch(new_category) {
 case 0:
  filtered.clear();
  for(SpellRecordMap::iterator it=common_tree->begin();it!=common_tree->end();++it)
   filtered.push_back(it);
  for(SpellRecordMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   filtered.push_back(it);
  break;
 case 1:
  filtered.clear();
  for(SpellRecordMap::iterator it=common_tree->begin();it!=common_tree->end();++it)
   filtered.push_back(it);
  break;
 case 2:
  filtered.clear();
  for(SpellRecordMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   if(it->second.selector==1) filtered.push_back(it);
  break;
 case 3:
  filtered.clear();
  for(SpellRecordMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   if(it->second.selector==2) filtered.push_back(it);
  break;
 case 4:
  if(counts.empty()) {
   if(category==0) select_filter(3);
   else select_filter(0);
   return;
  }
  filtered.clear();
  for(SpellRecordMap::iterator it=common_tree->begin();it!=common_tree->end();++it)
   if(counts.find(static_cast<short>(it->first))!=counts.end()) filtered.push_back(it);
  for(SpellRecordMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   if(counts.find(static_cast<short>(it->first))!=counts.end()) filtered.push_back(it);
  break;
 }
 category=new_category;
 if(objects[7+category]) objects[7+category]->enabled=true;
 cursor_3e4.bind_vertical(g_active_menu_input, filtered.size(), 15);
 if(available_count_for_index(cursor_3e4.selection)) show_record(&filtered[cursor_3e4.selection]->second);
 else {
  objects[17]->enabled=false;
  objects[5]->enabled=false;
  objects[6]->enabled=false;
  objects[12]->enabled=false;
  objects[13]->enabled=false;
  objects[14]->enabled=false;
  objects[15]->enabled=false;
  objects[16]->enabled=false;
 }
}
}
