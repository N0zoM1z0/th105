#include "network/packets/NetworkSimplePackets.hpp"
#include "network/transport/NetworkSendState.hpp"
#include "network/transport/NetworkWinsockSendClient.hpp"
#include "NetworkInputDelayQueue.hpp"
#include "../engine/CriticalSectionWrapper.hpp"
#include "network/packets/NetworkInputPacket.hpp"
#include "NetworkOwners.hpp"

#include <stddef.h>

template short &std::deque<short>::front();

namespace th105 {

unsigned char CNetworkClient::disconnected()
{
    int state = reinterpret_cast<NetworkSendStateView *>(&socket_3b4)->status();
    if (state == 0)
        return false;
    if (state == 2)
        return false;
    return state != 3;
}

// Keep sending the last input until the server's terminate packet arrives.
unsigned char CNetworkClient::finish_session()
{
    CriticalSectionWrapper *critical = &packet_lock;
    critical->enter();
    const unsigned char pending = terminated;
    critical->leave();
    if (pending)
        return true;

    critical->enter();
    NetworkPacketBase8 *packet = &input_packet;
    unsigned char *buffer = packet_buffer;
    sender().send_client(
        buffer, packet->serialize(buffer), 0x50, &packet->result_004.value);
    critical->leave();
    return false;
}

int CNetworkClient::send_delay(unsigned char value)
{
    delay = value;
    NetworkDelayPacket12 packet;
    NetworkDelayPacket12 *request = &packet;
    request->delay = value;
    return sender().send_client(
        packet_buffer, request->serialize(packet_buffer), 0, 0);
}

void NetworkInputDelayQueueView::advance_delay_queue()
{
    if (queue_068.live_count != 0) {
        ShortDeque8 *queue = &queue_068;
        injected_mask = *queue->front_checked();
        if (queue->live_count != 0) {
            ++queue->head_0c;
            if (queue->block_capacity * 8 <= queue->head_0c)
                queue->head_0c = 0;
            --queue->live_count;
            if (queue->live_count == 0)
                queue->head_0c = 0;
        }
    }
}

typedef char NetworkDelayPacket12_size[sizeof(NetworkDelayPacket12) == 0x0c ? 1 : -1];

} // namespace th105
