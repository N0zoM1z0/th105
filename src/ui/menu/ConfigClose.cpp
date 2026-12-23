#include "ui/menu/MenuConfig.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "config/GameConfig.hpp"
#include "ui/menu/ConfigClose.hpp"

namespace th105 {

void close_config_menu()
{
    g_game_config.player1_profile_filename.assign(g_player_slot_records[0].profile_filename, 0,
                                                  std::string::npos);
    g_game_config.player2_profile_filename.assign(g_player_slot_records[1].profile_filename, 0,
                                                  std::string::npos);
    g_game_config.save_config();
}

} // namespace th105
