#include "NetworkOwners.hpp"
#include "network/packets/NetworkAckInfoPacket.hpp"
#include "network/packets/NetworkReplayPacket.hpp"
#include "network/packets/NetworkReplayRequestPacket.hpp"
#include "network/transport/NetworkWinsockSendClient.hpp"

namespace th105 {

// A watcher asks for replay frames. One that has not seen this match's
// setup gets the ACK info first; otherwise up to 60 frames from its
// sequence go out, newest first.
void CNetworkBase::dispatch_replay_request(unsigned channel, const NetworkRequestReplay10 *request)
{
    if (request->tag_00c != ack_sequence) {
        NetworkAckInfoPacket40 packet;
        setup_lock.enter();
        for (int i=0;i<2;++i) {
            packet.character_keys[i]=setup.sides[i].character_key_00;
            packet.palettes[i]=setup.sides[i].palette;
            packet.decks[i]=setup.sides[i].deck;
            packet.combo_buttons[i]=setup.sides[i].transition_link->direct_combo_buttons;
        }
        packet.stage=setup.stage;
        packet.bgm_id=setup.bgm_id;
        packet.seed=setup.seed_48;
        packet.sequence=ack_sequence;
        NetworkPacketBase8 *view=&packet;
        sender().send_server(channel,packet_buffer,view->serialize(packet_buffer),0,0);
        setup_lock.leave();
    } else {
        ReplayPacket28 packet;
        packet.sequence_008=request->value_008;
        packet.tag_010=ack_sequence;
        packet.metadata=replay_end;
        input_lock.enter();
        for (unsigned i=request->value_008; i<request->value_008+60 && i<replay_values.size(); ++i) {
            packet.values_014.push_front(replay_values[i]);
            ++packet.sequence_008;
        }
        input_lock.leave();
        NetworkPacketBase8 *view=&packet;
        sender().send_server(channel,packet_buffer,view->serialize(packet_buffer),0xa0,0);
    }
}

} // namespace th105
