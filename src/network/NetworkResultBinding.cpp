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

    unsigned char one = 1;
    links[0].manager = &endpoints[0].input_000;
    links[1].manager = &endpoints[1].input_000;
    adaptive_delay = one;
    delay = one;

    signed char minus_one = -1;
    scene_packets[1].scene = minus_one;
    scene_packets[0].scene = minus_one;
    input_packet.tag_00c = minus_one;
    ack_sequence = 0;
    reset_runtime();

    int zero = 0;
    replay_sequence = -1;
    recovery_frames = zero;
    replay_end = zero;
    create_name_texture();
}

} // namespace th105
