#include "network/packets/NetworkSimplePackets.hpp"
#include "../engine/CCriticalSection.hpp"
#include "network/packets/NetworkInputPacket.hpp"
#include "NetworkOwners.hpp"

#include <stddef.h>

template short &std::deque<short>::front();

namespace th105 {

unsigned char CNetworkClient::disconnected()
{
    int state = transport.status();
    if (state == 0)
        return false;
    if (state == 2)
        return false;
    return state != 3;
}

// Keep sending the last input until the server's terminate packet arrives.
unsigned char CNetworkClient::finish_session()
{
    CCriticalSection *critical = &packet_lock;
    critical->enter();
    const unsigned char pending = terminated;
    critical->leave();
    if (pending)
        return true;

    critical->enter();
    IPacket *packet = &input_packet;
    unsigned char *buffer = packet_buffer;
    transport.send_client(
        buffer, packet->serialize(buffer), 0x50, &packet->result.value);
    critical->leave();
    return false;
}

void CNetworkClient::update_delay(int value)
{
    delay = static_cast<signed char>(value);
    CDPP_DELAY packet;
    CDPP_DELAY *request = &packet;
    request->delay = static_cast<unsigned char>(value);
    transport.send_client(
        packet_buffer, request->serialize(packet_buffer), 0, 0);
}

void NetworkInputEndpoint::advance_delay_queue()
{
    if (delayed_inputs.size() != 0) {
        input.injected_mask = delayed_inputs.front();
        delayed_inputs.pop_front();
    }
}

typedef char CDPP_DELAY_size[sizeof(CDPP_DELAY) == 0x0c ? 1 : -1];

} // namespace th105
