#include "battle/spell/SpellData.hpp"
#include "assets/TextFontOwner.hpp"

extern "C" const char common_spell_name[] = "common";
extern "C" const char common_spell_csv_path[] = "data/csv/common/spellcard.csv";
extern "C" const char common_spell_bar_path[] = "data/battle/cardbar.bmp";

namespace th105 {

unsigned g_spell_texture_upload_state;
unsigned g_spell_texture_load_state;
SpellTextureHandles g_common_spell_image_handles;
DesignTextureHandle g_common_spell_extra_handle;
SpellRecordMap g_common_spell_tree;
TextFontOwner194 g_spell_composite_upload_state;

} // namespace th105
