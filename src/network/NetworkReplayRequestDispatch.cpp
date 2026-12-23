#include "NetworkOwners.hpp"
#include "network/packets/NetworkAckInfoPacket.hpp"
#include "network/packets/NetworkReplayPacket.hpp"
#include "network/packets/NetworkReplayRequestPacket.hpp"

namespace th105 {

// A watcher asks for replay frames. One that has not seen this match's
// setup gets the ACK info first; otherwise up to 60 frames from its
// first frame go out, newest first.
void CNetworkBase::dispatch_replay_request(unsigned channel, const CDPP_REQ_REPLAY *request)
{
    if (request->match_serial != match_serial) {
        CDPP_ACK_INFO packet;
        setup_lock.enter();
        for (int i = 0; i < 2; ++i) {
            packet.character_keys[i] = setup.sides[i].character_key;
            packet.palettes[i] = setup.sides[i].palette;
            packet.decks[i] = setup.sides[i].deck;
            packet.combo_buttons[i] = setup.sides[i].transition_link->direct_combo_buttons;
        }
        packet.stage = setup.stage;
        packet.bgm_id = setup.bgm_id;
        packet.seed = setup.seed;
        packet.match_serial = match_serial;
        IPacket *view = &packet;
        transport.send_server(channel, packet_buffer, view->serialize(packet_buffer), 0, 0);
        setup_lock.leave();
    } else {
        CDPP_REPLAY packet;
        packet.frame_count = request->first_frame;
        packet.match_serial = match_serial;
        packet.replay_end = replay_end;
        input_lock.enter();
        for (unsigned i = request->first_frame;
             i < request->first_frame + 60 && i < replay_values.size(); ++i) {
            packet.inputs.push_front(replay_values[i]);
            ++packet.frame_count;
        }
        input_lock.leave();
        IPacket *view = &packet;
        transport.send_server(channel, packet_buffer, view->serialize(packet_buffer), 0xa0, 0);
    }
}

} // namespace th105
