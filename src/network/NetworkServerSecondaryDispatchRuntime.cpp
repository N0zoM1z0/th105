#include "NetworkOwners.hpp"
#include "network/packets/NetworkSimplePackets.hpp"
#include "network/packets/NetworkReplayRequestPacket.hpp"
#include "network/packets/NetworkAckInfoPacket.hpp"

namespace th105 {

// Packets from the client (slot 0) and replay requests from watchers.
void CNetworkServer::on_peer_data(unsigned slot, const void *payload, int)
{
    const unsigned char *packet = static_cast<const unsigned char *>(payload);
    if (slot > 0) {
        if (packet[0] == 11) {
            NetworkRequestReplay10 request;
            request.value_008 = *reinterpret_cast<const unsigned int *>(packet + 1);
            request.tag_00c = packet[5];
            dispatch_replay_request(slot, &request);
        }
        return;
    }

    switch (packet[0]) {
    case 1: {
        CriticalSectionWrapper *critical = &packet_lock;
        critical->enter();
        scene_packets[1].parse(packet);
        if (scene_packets[0].scene == scene_packets[1].scene) {
            SceneAckPacket0C request;
            request.state_008 = scene_packets[0].scene;
            send_packet(0, &request, 0x50);
        }
        critical->leave();
        break;
    }
    case 2: {
        CriticalSectionWrapper *critical = &packet_lock;
        critical->enter();
        scene_packets[1].parse(packet);
        critical->leave();
        break;
    }
    case 3: {
        InputPacket24 request;
        request.parse(packet);
        consume_input(&request);
        break;
    }
    case 8: {
        CriticalSectionWrapper *critical = &packet_lock;
        critical->enter();
        terminated = 1;
        critical->leave();
        break;
    }
    case 4: {
        NetworkAckInfoPacket40 request;
        request.parse(packet);
        consume_ack_info(&request);
        break;
    }
    case 5:
        send_ack_info_if_ready();
        break;
    case 7: {
        unsigned char value = packet[1];
        CriticalSectionWrapper *critical = &packet_lock;
        critical->enter();
        delay = static_cast<signed char>(value);
        critical->leave();
        break;
    }
    default:
        break;
    }
}

} // namespace th105
