#include "config/GameConfig.hpp"

#include "PlayerSlotRecord.hpp"
#include "ui/profile/GameConfigProfileStartup.hpp"

namespace th105 {

void __cdecl initialize_player_profiles_from_game_config()
{
    g_game_config.load_config();

    if (!g_player_slot_records[0].load_profile(
            g_game_config.profile_filenames[0].c_str()) &&
        !g_player_slot_records[0].load_profile("Profile1P.dat")) {
        g_player_slot_records[0].initialize_defaults();
        g_player_slot_records[0].save_to_profile("Profile1P.dat");
    }

    if (!g_player_slot_records[1].load_profile(
            g_game_config.profile_filenames[1].c_str()) &&
        !g_player_slot_records[1].load_profile("Profile2P.dat")) {
        g_player_slot_records[1].initialize_defaults();
        g_player_slot_records[1].save_to_profile("Profile2P.dat");
    }

    g_player_slot_records[0].set_name_color(160, 160, 255);
    g_player_slot_records[1].set_name_color(255, 128, 128);
}

} // namespace th105
