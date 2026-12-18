#include "engine/CriticalSectionWrapper.hpp"
#include "NetworkAckInfoPacket.hpp"
#include "network/transport/NetworkWinsockSendClient.hpp"

#include <deque>
#include <stddef.h>

namespace th105 {

struct NetworkPeerByte5 {
    unsigned char reserved_000[4];
    unsigned char byte_004;
};

class CNetworkClientAckSenderView {
public:
    void send_ack_info_if_ready();

    void *vfptr;
    unsigned char reserved_004[0x238];
    std::deque<short> queue_23c;
    NetworkPeerByte5 *peer_250;
    unsigned char reserved_254[8];
    CriticalSectionWrapper critical_25c;
    unsigned char reserved_278[0x12d];
    unsigned char gate_a;
    unsigned char gate_b;
    unsigned char reserved_3a7[0x0d];
    NetworkWinsockSendClientView send;
    unsigned char buffer_5b4[0x50];
};

typedef char CNetworkClientAckSender_queue_off[
    offsetof(CNetworkClientAckSenderView, queue_23c) == 0x23c ? 1 : -1];
typedef char CNetworkClientAckSender_critical_off[
    offsetof(CNetworkClientAckSenderView, critical_25c) == 0x25c ? 1 : -1];
typedef char CNetworkClientAckSender_gate_off[
    offsetof(CNetworkClientAckSenderView, gate_a) == 0x3a5 ? 1 : -1];
typedef char CNetworkClientAckSender_send_off[
    offsetof(CNetworkClientAckSenderView, send) == 0x3b4 ? 1 : -1];
typedef char CNetworkClientAckSender_buffer_off[
    offsetof(CNetworkClientAckSenderView, buffer_5b4) == 0x5b4 ? 1 : -1];

void CNetworkClientAckSenderView::send_ack_info_if_ready()
{
    CriticalSectionWrapper *lock = &critical_25c;
    lock->enter();
    const unsigned char ready = gate_a & gate_b;
    lock->leave();
    if (!ready)
        return;

    NetworkAckInfoPacket40 packet;
    lock->enter();
    packet.values_00c[1] = queue_23c;
    packet.peer_034[1] = peer_250->byte_004;
    NetworkPacketBase8 *request = &packet;
    send.send_client(
        buffer_5b4,
        request->serialize(buffer_5b4),
        0,
        0);
    lock->leave();
}

class CNetworkServerAckSenderView {
public:
    void send_ack_info_if_ready();

    void *vfptr;
    unsigned char reserved_004[0x20c];
    unsigned char tail_210;
    unsigned char tail_211;
    unsigned char reserved_212[2];
    unsigned char side0_value;
    unsigned char reserved_215[4];
    unsigned char side0_status;
    unsigned char reserved_21a[2];
    std::deque<short> side0_queue;
    NetworkPeerByte5 *side0_peer;
    unsigned char side1_value;
    unsigned char reserved_235[4];
    unsigned char side1_status;
    unsigned char reserved_23a[2];
    std::deque<short> side1_queue;
    NetworkPeerByte5 *side1_peer;
    unsigned int tail_254;
    unsigned char reserved_258[4];
    CriticalSectionWrapper critical_25c;
    unsigned char reserved_278[0x12e];
    unsigned char gate;
    unsigned char reserved_3a7[0x0d];
    NetworkWinsockSendClientView send;
    unsigned char buffer_5b4[0x50];
};

typedef char CNetworkServerAckSender_side0_off[
    offsetof(CNetworkServerAckSenderView, side0_value) == 0x214 ? 1 : -1];
typedef char CNetworkServerAckSender_critical_off[
    offsetof(CNetworkServerAckSenderView, critical_25c) == 0x25c ? 1 : -1];
typedef char CNetworkServerAckSender_gate_off[
    offsetof(CNetworkServerAckSenderView, gate) == 0x3a6 ? 1 : -1];
typedef char CNetworkServerAckSender_send_off[
    offsetof(CNetworkServerAckSenderView, send) == 0x3b4 ? 1 : -1];
typedef char CNetworkServerAckSender_buffer_off[
    offsetof(CNetworkServerAckSenderView, buffer_5b4) == 0x5b4 ? 1 : -1];

void CNetworkServerAckSenderView::send_ack_info_if_ready()
{
    CriticalSectionWrapper *lock = &critical_25c;
    lock->enter();
    const unsigned char ready = gate;
    lock->leave();
    if (!ready)
        return;

    NetworkAckInfoPacket40 packet;
    lock->enter();
    packet.value_008[0] = side0_value;
    packet.status_00a[0] = side0_status;
    packet.value_008[1] = side1_value;
    packet.status_00a[1] = side1_status;
    packet.values_00c[0] = side0_queue;
    packet.peer_034[0] = side0_peer->byte_004;
    packet.tail_036 = tail_210;
    packet.tail_037 = tail_211;
    packet.tail_038 = tail_254;
    NetworkPacketBase8 *request = &packet;
    send.send_server(
        0,
        buffer_5b4,
        request->serialize(buffer_5b4),
        0,
        0);
    lock->leave();
}

} // namespace th105
