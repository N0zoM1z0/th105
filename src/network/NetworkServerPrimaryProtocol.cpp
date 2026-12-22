#include "NetworkOwners.hpp"
#include "network/packets/NetworkSimplePackets.hpp"

namespace th105 {

unsigned char CNetworkServer::disconnected()
{
    if (transport.peer_disconnected(0)) {
        transport.remove_peer(0);
        return true;
    }
    return false;
}

void CNetworkServer::send_packet(
    unsigned int channel,
    IPacket *packet,
    int option)
{
    transport.send_server(
        channel,
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        &packet->result.value);
}

// Resend input until the client has acknowledged all of it, then send the
// terminate packet until the client answers with its own.
unsigned char CNetworkServer::finish_session()
{
    CCriticalSection *critical = &packet_lock;
    critical->enter();
    unsigned char *buffer = packet_buffer;
    if (input_packet.frame_count != acked_frame_count) {
        IPacket *packet = &input_packet;
        transport.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result.value);
        critical->leave();
        return 0;
    }

    CDPP_TERMINATE packet;
    CDPP_TERMINATE *request = &packet;
    transport.send_server(
        0,
        buffer,
        request->serialize(buffer),
        0x50,
        &request->result.value);
    const unsigned char pending = terminated;
    critical->leave();
    return pending;
}

} // namespace th105
