#include "PlayerSlotRecord.hpp"
#include "ui/profile/DefaultPlayerProfiles.hpp"

namespace th105 {

void __cdecl initialize_default_player_profiles()
{
    PlayerSlotRecord *player1 = &g_player_slot_records[0];
    if (!player1->reload_profile() && !player1->load_profile("Profile1P.dat")) {
        player1->initialize_defaults();
        player1->save_to_profile("Profile1P.dat");
    }

    PlayerSlotRecord *player2 = &g_player_slot_records[1];
    if (!player2->reload_profile() && !player2->load_profile("Profile2P.dat")) {
        player2->initialize_defaults();
        player2->save_to_profile("Profile2P.dat");
    }

    player1->set_name_color(160, 160, 255);
    player2->set_name_color(255, 128, 128);
}

} // namespace th105
