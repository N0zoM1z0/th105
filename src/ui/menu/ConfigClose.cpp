#include "ui/menu/MenuConfig.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "config/GameConfig.hpp"

namespace th105 {

void close_config_menu()
{
    g_game_config.primary_profile_00.assign(g_player_slot_records[0].profile_filename, 0, std::string::npos);
    g_game_config.secondary_profile_1c.assign(g_player_slot_records[1].profile_filename, 0, std::string::npos);
    g_game_config.save_427390();
}

} // namespace th105
