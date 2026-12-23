#include "NetworkOwners.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"

namespace th105 {

// Binds the local player's input and profile for a match: the two endpoints
// become the match's input links, both scenes start unknown (-1).
void CNetworkBase::bind_result_input(CInputManager *input_manager, PlayerSlotRecord *player)
{
    local_input = static_cast<CInputManagerEx *>(input_manager);
    input = static_cast<CInputManagerEx *>(input_manager);
    local_link = &player->input_link;

    links[0].manager = &endpoints[0].input;
    links[1].manager = &endpoints[1].input;
    adaptive_delay = 1;
    delay = 1;

    scene_packets[1].scene = -1;
    scene_packets[0].scene = -1;
    input_packet.scene = -1;
    match_serial = 0;
    reset_runtime();

    replay_frames_received = -1;
    recovery_frames = 0;
    replay_end = 0;
    create_name_texture();
}

} // namespace th105
