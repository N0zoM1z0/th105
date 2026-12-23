#include "battle/spell/SpellData.hpp"
#include "assets/TextFontOwner.hpp"
#include "battle/spell/CommonSpellStorage.hpp"

extern "C" const char common_spell_name[] = "common";
extern "C" const char common_spell_csv_path[] = "data/csv/common/spellcard.csv";
extern "C" const char common_spell_bar_path[] = "data/battle/cardbar.bmp";

namespace th105 {

unsigned g_spell_card_image_height;
unsigned g_spell_card_image_width;
SpellTextureHandles g_common_spell_image_handles;
DesignTextureHandle g_common_spell_extra_handle;
SpellRecordMap g_common_spell_tree;
TextFontOwner g_spell_name_atlas_font;

} // namespace th105
