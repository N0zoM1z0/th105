#include "network/NetworkProtocol.hpp"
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
        if (packet[0] == SessionRequestReplay) {
            CDPP_REQ_REPLAY request;
            request.first_frame = *reinterpret_cast<const unsigned int *>(packet + 1);
            request.match_serial = packet[5];
            dispatch_replay_request(slot, &request);
        }
        return;
    }

    switch (packet[0]) {
    case SessionScene: {
        CCriticalSection *critical = &packet_lock;
        critical->enter();
        scene_packets[1].parse(packet);
        if (scene_packets[0].scene == scene_packets[1].scene) {
            CDPP_SCENE_ACK request;
            request.scene = scene_packets[0].scene;
            send_packet(0, &request, 0x50);
        }
        critical->leave();
        break;
    }
    case SessionSceneAck: {
        CCriticalSection *critical = &packet_lock;
        critical->enter();
        scene_packets[1].parse(packet);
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
    case SessionDelay: {
        unsigned char value = packet[1];
        CCriticalSection *critical = &packet_lock;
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
