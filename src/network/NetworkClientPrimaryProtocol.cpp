#include "network/packets/NetworkSimplePackets.hpp"
#include "network/transport/NetworkSendState.hpp"
#include "network/transport/NetworkWinsockSendClient.hpp"
#include "NetworkInputDelayQueue.hpp"
#include "../engine/CriticalSectionWrapper.hpp"
#include "network/packets/NetworkInputPacket.hpp"
#include "NetworkBaseMembers.hpp"

#include <stddef.h>

template short &std::deque<short>::front();

namespace th105 {

struct CNetworkClientPrimaryProtocolView {
    unsigned char send_state_ready();
    bool send_if_needed();
    int send_delay(unsigned char value);

    unsigned char reserved_000[0x48];
    CriticalSectionWrapper critical_048;
    ScenePacket0C packet_064;
    ScenePacket0C packet_070;
    unsigned char reserved_07c[4];
    unsigned char reserved_080;
    unsigned char delay_081;
    unsigned char reserved_082[0x0e];
    InputPacket24 input_packet;
    unsigned char reserved_0b4[0x2f3];
    unsigned char pending_3a7;
    unsigned char reserved_3a8[0x0c];
    NetworkWinsockSendClientView send;
    unsigned char buffer_5b4[0x50];
};

unsigned char CNetworkClientPrimaryProtocolView::send_state_ready()
{
    int state = reinterpret_cast<NetworkSendStateView *>(&send)->status();
    if (state == 0)
        return false;
    if (state == 2)
        return false;
    return state != 3;
}

bool CNetworkClientPrimaryProtocolView::send_if_needed()
{
    CriticalSectionWrapper *critical = &critical_048;
    critical->enter();
    const unsigned char pending = pending_3a7;
    critical->leave();
    if (pending)
        return true;

    critical->enter();
    NetworkPacketBase8 *packet = &input_packet;
    unsigned char *buffer = buffer_5b4;
    send.send_client(
        buffer, packet->serialize(buffer), 0x50, &packet->result_004.value);
    critical->leave();
    return false;
}

int CNetworkClientPrimaryProtocolView::send_delay(unsigned char value)
{
    delay_081 = value;
    NetworkDelayPacket12 packet;
    NetworkDelayPacket12 *request = &packet;
    request->delay = value;
    return send.send_client(
        buffer_5b4, request->serialize(buffer_5b4), 0, 0);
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
typedef char ClientCriticalOff[
    offsetof(CNetworkClientPrimaryProtocolView, critical_048) == 0x48 ? 1 : -1];
typedef char ClientDelayOff[
    offsetof(CNetworkClientPrimaryProtocolView, delay_081) == 0x81 ? 1 : -1];
typedef char ClientSendOff[
    offsetof(CNetworkClientPrimaryProtocolView, send) == 0x3b4 ? 1 : -1];
typedef char ClientBufferOff[
    offsetof(CNetworkClientPrimaryProtocolView, buffer_5b4) == 0x5b4 ? 1 : -1];

} // namespace th105
