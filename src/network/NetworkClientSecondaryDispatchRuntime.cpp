#include "network/NetworkProtocol.hpp"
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
    case SessionScene: {
        CCriticalSection *critical = &packet_lock;
        critical->enter();
        scene_packets[0].parse(packet);
        if (scene_packets[0].scene == scene_packets[1].scene) {
            CDPP_SCENE_ACK request;
            request.scene = scene_packets[1].scene;
            send_packet(&request, 0x50);
        }
        critical->leave();
        break;
    }
    case SessionSceneAck: {
        CCriticalSection *critical = &packet_lock;
        critical->enter();
        scene_packets[0].parse(packet);
        critical->leave();
        break;
    }
    case SessionInput: {
        CDPP_INPUT request;
        request.parse(packet);
        consume_input(&request);
        break;
    }
    case SessionTerminate: {
        CDPP_TERMINATE request;
        send_simple_packet(&request, 0x50);
        CCriticalSection *critical = &packet_lock;
        critical->enter();
        terminated = 1;
        critical->leave();
        break;
    }
    case SessionAckInfo: {
        CDPP_ACK_INFO request;
        request.parse(packet);
        consume_ack_info(&request);
        break;
    }
    case SessionRequestInfo:
        send_ack_info_if_ready();
        break;
    case SessionReplay:
    case SessionReplayAlternate: {
        CDPP_REPLAY request;
        request.parse(packet);
        consume_replay(&request);
        break;
    }
    default:
        break;
    }
}

} // namespace th105
