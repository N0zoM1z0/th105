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
    setup.sides[0].character_key_00 = source->sides[0].character_key_00;
    setup.sides[0].palette = source->sides[0].palette;
    setup.sides[0].fighter_category_06 = source->sides[0].fighter_category_06;
    setup.sides[1].character_key_00 = source->sides[1].character_key_00;
    setup.sides[1].palette = source->sides[1].palette;
    setup.sides[1].fighter_category_06 = source->sides[1].fighter_category_06;
    setup.stage = source->stage;
    setup.bgm_id = source->bgm_id;
    setup.seed_48 = source->seed_48;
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
        ++ack_sequence;
        if (ack_sequence == 0)
            ack_sequence = 1;
        replay_values.clear();
        input_lock.leave();

        setup_lock.enter();
        destination->sides[0].character_key_00 = setup.sides[0].character_key_00;
        destination->sides[0].player_index = setup.sides[0].player_index;
        destination->sides[0].palette = setup.sides[0].palette;
        destination->sides[0].fighter_category_06 = setup.sides[0].fighter_category_06;
        destination->sides[0].deck = setup.sides[0].deck;
        destination->sides[0].transition_link = setup.sides[0].transition_link;
        destination->sides[1].character_key_00 = setup.sides[1].character_key_00;
        destination->sides[1].player_index = setup.sides[1].player_index;
        destination->sides[1].palette = setup.sides[1].palette;
        destination->sides[1].fighter_category_06 = setup.sides[1].fighter_category_06;
        destination->sides[1].deck = setup.sides[1].deck;
        destination->sides[1].transition_link = setup.sides[1].transition_link;
        destination->bgm_id = setup.bgm_id;
        destination->stage = setup.stage;
        destination->seed_48 = setup.seed_48;
        export_pending = 0;
        setup_lock.leave();
        return true;
    }
    return false;
}

// The client's input packet acknowledges the server's frames up to its
// sequence; its first value is the client's input.
void CNetworkServer::consume_input(const InputPacket24 *packet)
{
    packet_lock.enter();
    if (packet->sequence_008 <= input_packet.sequence_008 &&
        packet->tag_00c == scene_packets[0].scene) {
        if (!packet->values_010.empty())
            client_input = packet->values_010[0];
        else
            client_input = 0;
        const unsigned int sequence = packet->sequence_008;
        if (acked_sequence < sequence)
            acked_sequence = sequence;
    }
    packet_lock.leave();
}

} // namespace th105
