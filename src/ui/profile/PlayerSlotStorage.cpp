#include "PlayerSlotRecord.hpp"
#include "ui/profile/PlayerSlotStorage.hpp"

extern "C" const char profile_name_empty[] = "";
extern "C" const char profile_directory_prefix[] = "profile/";
// Shift-JIS face name used by the native profile text renderer.
extern "C" const char profile_ui_effect_label[] =
    "\x82\x6c\x82\x72 \x83\x53\x83\x56\x83\x62\x83\x4e";

namespace th105 {

PlayerSlotRecord g_player_slot_records[2];

} // namespace th105
