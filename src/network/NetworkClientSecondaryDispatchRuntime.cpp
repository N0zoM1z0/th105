#include "NetworkOwners.hpp"
#include "network/packets/NetworkSimplePackets.hpp"
#include "network/packets/NetworkReplayPacket.hpp"
#include "network/packets/NetworkAckInfoPacket.hpp"

namespace th105 {

// Packets from the server.
void CNetworkClient::on_primary_data(const void *payload, int)
{
    const unsigned char *packet = static_cast<const unsigned char *>(payload);
    switch (packet[0]) {
    case 1: {
        CriticalSectionWrapper *critical = &packet_lock;
        critical->enter();
        scene_packets[0].parse(packet);
        if (scene_packets[0].scene == scene_packets[1].scene) {
            SceneAckPacket0C request;
            request.state_008 = scene_packets[1].scene;
            send_packet(&request, 0x50);
        }
        critical->leave();
        break;
    }
    case 2: {
        CriticalSectionWrapper *critical = &packet_lock;
        critical->enter();
        scene_packets[0].parse(packet);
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
        NetworkTerminatePacket8 request;
        send_simple_packet(&request, 0x50);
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
    case 9:
    case 10: {
        ReplayPacket28 request;
        request.parse(packet);
        consume_replay(&request);
        break;
    }
    default:
        break;
    }
}

} // namespace th105
