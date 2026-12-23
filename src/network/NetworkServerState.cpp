#include "NetworkOwners.hpp"

namespace th105 {

// The setup Select publishes for the next match; the peer's side comes from
// its ACK info.
void CNetworkServer::import_setup(const MatchSetup *source)
{
    setup_lock.enter();
    setup.sides[0].deck = source->sides[0].deck;
    setup.sides[0].transition_link->direct_combo_buttons =
        local_link->direct_combo_buttons;
    setup.sides[0].character_key = source->sides[0].character_key;
    setup.sides[0].palette = source->sides[0].palette;
    setup.sides[0].fighter_category = source->sides[0].fighter_category;
    setup.sides[1].character_key = source->sides[1].character_key;
    setup.sides[1].palette = source->sides[1].palette;
    setup.sides[1].fighter_category = source->sides[1].fighter_category;
    setup.stage = source->stage;
    setup.bgm_id = source->bgm_id;
    setup.seed = source->seed;
    ack_pending = 1;
    setup_lock.leave();
}

bool CNetworkServer::export_setup(MatchSetup *destination)
{
    setup_lock.enter();
    const unsigned char pending = export_pending;
    setup_lock.leave();
    if (pending) {
        input_lock.enter();
        ++match_serial;
        if (match_serial == 0)
            match_serial = 1;
        replay_values.clear();
        input_lock.leave();

        setup_lock.enter();
        destination->sides[0].character_key = setup.sides[0].character_key;
        destination->sides[0].player_index = setup.sides[0].player_index;
        destination->sides[0].palette = setup.sides[0].palette;
        destination->sides[0].fighter_category = setup.sides[0].fighter_category;
        destination->sides[0].deck = setup.sides[0].deck;
        destination->sides[0].transition_link = setup.sides[0].transition_link;
        destination->sides[1].character_key = setup.sides[1].character_key;
        destination->sides[1].player_index = setup.sides[1].player_index;
        destination->sides[1].palette = setup.sides[1].palette;
        destination->sides[1].fighter_category = setup.sides[1].fighter_category;
        destination->sides[1].deck = setup.sides[1].deck;
        destination->sides[1].transition_link = setup.sides[1].transition_link;
        destination->bgm_id = setup.bgm_id;
        destination->stage = setup.stage;
        destination->seed = setup.seed;
        export_pending = 0;
        setup_lock.leave();
        return true;
    }
    return false;
}

// The client's input packet acknowledges the server's frames up to its
// frame count; its first value is the client's input.
void CNetworkServer::consume_input(const CDPP_INPUT *packet)
{
    packet_lock.enter();
    if (packet->frame_count <= input_packet.frame_count &&
        packet->scene == scene_packets[0].scene) {
        if (!packet->inputs.empty())
            client_input = packet->inputs[0];
        else
            client_input = 0;
        const unsigned int acked = packet->frame_count;
        if (acked_frame_count < acked)
            acked_frame_count = acked;
    }
    packet_lock.leave();
}

} // namespace th105
