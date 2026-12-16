// Complete CFileList::finalize page/render preparation; canonical exact 1106/1106.
// Actual CTile copy lifetime is implicit over the corrected four-byte color base.
#include "ui/FileList.hpp"
#include "ui/Title.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/Tile.hpp"
#include <string.h>
extern "C" const char profile_ui_effect_label[];
extern template __declspec(noinline) void std::deque<unsigned>::push_back(const unsigned &);
extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

namespace th105 {
void CFileList::finalize()
{
 TextFontOwner194 owner;
 TextFontConfig128 config;
 strcpy_s(config.face_000,256,profile_ui_effect_label);
 config.height_108=14;
 config.weight_10c=300;
 config.colors_100[0]=255;
 config.colors_100[1]=160;
 config.colors_100[2]=255;
 config.colors_100[3]=160;
 config.colors_100[4]=255;
 config.colors_100[5]=255;
 config.spacing_x_120=0;
 config.spacing_y_124=2;
 config.outline_111=1;
 owner.configure(&config);
 std::string text;
 std::deque<std::string>::iterator current=rows_004.begin();
 for(unsigned i=0;i<handles_02c.size();++i)
  g_title_resource_manager.release_title_resource_handle(handles_02c[i]);
 handles_02c.clear();
 render_items_040.clear();
 if(current==rows_004.end())return;
 unsigned max_width=0;
 unsigned count=0;
 while(true) {
  unsigned width=format_item(&text,current);
  if(max_width<width)max_width=width;
  text.append("<br>",4);
  ++current;
  ++count;
  if(count>=16 || current==rows_004.end()) {
   DesignTextureHandle handle=g_title_resource_manager.create_text_texture(text.c_str(),&owner,max_width*7+4,256,0,0);
   handles_02c.push_back(handle.value);
   CTile tile;
   tile.set_texture(handle.value,0,0,max_width*7+4,16);
   render_items_040.push_back(tile);
   text.assign("",0u);
   count=0;
   max_width=0;
   if(current==rows_004.end())break;
  }
 }
}
}
