#include "NetworkOwners.hpp"
#include "network/packets/NetworkSimplePackets.hpp"
#include "network/transport/NetworkSendState.hpp"
#include "network/transport/NetworkWinsockPeerRemoval.hpp"
#include "network/transport/NetworkWinsockSendClient.hpp"

namespace th105 {

unsigned char CNetworkServer::disconnected()
{
    if (reinterpret_cast<NetworkSendStateView *>(&socket_3b4)->check(0)) {
        reinterpret_cast<NetworkWinsockPeerRemovalView *>(&socket_3b4)->remove_peer(0);
        return true;
    }
    return false;
}

void CNetworkServer::send_packet(
    unsigned int channel,
    NetworkPacketBase8 *packet,
    int option)
{
    sender().send_server(
        channel,
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        &packet->result_004.value);
}

// Resend input until the client has acknowledged all of it, then send the
// terminate packet until the client answers with its own.
unsigned char CNetworkServer::finish_session()
{
    CriticalSectionWrapper *critical = &packet_lock;
    critical->enter();
    unsigned char *buffer = packet_buffer;
    if (input_packet.sequence_008 != acked_sequence) {
        NetworkPacketBase8 *packet = &input_packet;
        sender().send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result_004.value);
        critical->leave();
        return 0;
    }

    NetworkTerminatePacket8 packet;
    NetworkTerminatePacket8 *request = &packet;
    sender().send_server(
        0,
        buffer,
        request->serialize(buffer),
        0x50,
        &request->result_004.value);
    const unsigned char pending = terminated;
    critical->leave();
    return pending;
}

} // namespace th105
