// JP1.06a deck category selection. Native callable1375 bytes; full owned
// COFF1396 including alignment and five-way table is independently equal.
#include <map>
#include <deque>
#include "battle/SpellData.hpp"
#include "ui/UiPrimitives.hpp"
#include "ui/MenuCursor.hpp"
#include "input/InputManager.hpp"
#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/MenuCursorBindings.cpp"
#endif
extern "C" th105::CInputManager *g_active_menu_input;
namespace th105 {
typedef std::map<int, SpellRecordView> FilterSpellMap;
typedef std::map<short, signed char> FilterCountMap;
// Pointer-only view, never constructed. Unaccessed ranges retain native offsets.
struct ProfileDeckFilterView {
 unsigned char prefix_00[0x44];
 UiDesignObject *objects_44[20];
 unsigned char gap_94[0x3b8-0x94];
 FilterSpellMap *local_tree;
 FilterSpellMap *common_tree;
 FilterCountMap counts;
 std::deque<FilterSpellMap::iterator> filtered;
 unsigned char color_3e0, total;
 MenuCursorState cursor_3e4, cursor_3f8;
 signed char category_40c;
 void select_filter(signed char category);
 int available_count(int index);
 void show_record(SpellRecordView *record);
};
void ProfileDeckFilterView::select_filter(signed char category)
{
 for (FilterCountMap::iterator it=counts.begin(); it!=counts.end();) {
  if (it->second==0) it=counts.erase(it);
  else ++it;
 }
 if (objects_44[7+category_40c])
  objects_44[7+category_40c]->enabled=false;
 switch(category) {
 case 0:
  filtered.clear();
  for(FilterSpellMap::iterator it=common_tree->begin();it!=common_tree->end();++it)
   filtered.push_back(it);
  for(FilterSpellMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   filtered.push_back(it);
  break;
 case 1:
  filtered.clear();
  for(FilterSpellMap::iterator it=common_tree->begin();it!=common_tree->end();++it)
   filtered.push_back(it);
  break;
 case 2:
  filtered.clear();
  for(FilterSpellMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   if(it->second.selector==1) filtered.push_back(it);
  break;
 case 3:
  filtered.clear();
  for(FilterSpellMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   if(it->second.selector==2) filtered.push_back(it);
  break;
 case 4:
  if(counts.empty()) {
   if(category_40c==0) select_filter(3);
   else select_filter(0);
   return;
  }
  filtered.clear();
  for(FilterSpellMap::iterator it=common_tree->begin();it!=common_tree->end();++it)
   if(counts.find(static_cast<short>(it->first))!=counts.end()) filtered.push_back(it);
  for(FilterSpellMap::iterator it=local_tree->begin();it!=local_tree->end();++it)
   if(counts.find(static_cast<short>(it->first))!=counts.end()) filtered.push_back(it);
  break;
 }
 category_40c=category;
 if(objects_44[7+category_40c]) objects_44[7+category_40c]->enabled=true;
 cursor_3e4.bind_vertical(g_active_menu_input, filtered.size(), 15);
 if(available_count(cursor_3e4.selection)) show_record(&filtered[cursor_3e4.selection]->second);
 else {
  objects_44[17]->enabled=false;
  objects_44[5]->enabled=false;
  objects_44[6]->enabled=false;
  objects_44[12]->enabled=false;
  objects_44[13]->enabled=false;
  objects_44[14]->enabled=false;
  objects_44[15]->enabled=false;
  objects_44[16]->enabled=false;
 }
}
}
