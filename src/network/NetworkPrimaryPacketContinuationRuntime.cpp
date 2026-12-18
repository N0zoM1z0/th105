#include "NetworkWinsockSendClient.hpp"
#include "../engine/CriticalSectionWrapper.hpp"
#include "NetworkStateRecord.hpp"
#include "NetworkInputPacket.hpp"
#include "../input/InputManager.hpp"

#include <deque>
#include <stddef.h>

namespace th105 {

class NetworkPacketWithResult8 {
public:
    virtual unsigned int serialize(void *buffer);
    unsigned int result_004;
};

struct NetworkPeerByte5 {
    unsigned char reserved_000[4];
    unsigned char byte_004;
};

// Owner copy of one NetworkStateSide20, with its peer as a live pointer.
struct NetworkClientSideState20 {
    unsigned char reserved_00[6];
    unsigned char byte_06;
    unsigned char reserved_07[0x15];
    NetworkPeerByte5 *peer_1c;
};



class CNetworkClientPacketContinuationView {
public:
    int send_packet_with_result_44e6a0(
        NetworkPacketWithResult8 *packet, int option);
    void import_ack_info_tail_44e6d0(
        const NetworkStateRecord4C *source);

    unsigned char reserved_000[0x200];
    NetworkPeerByte5 *local_peer;
    unsigned char reserved_204[0x10];
    NetworkClientSideState20 sides[2];
    unsigned char reserved_254[8];
    CriticalSectionWrapper critical_25c;
    unsigned char reserved_278[0x12e];
    bool ack_pending;
    unsigned char reserved_3a7[0x0d];
    NetworkWinsockSendClientView sender;
    unsigned char packet_buffer[0x128];
};

int CNetworkClientPacketContinuationView::send_packet_with_result_44e6a0(
    NetworkPacketWithResult8 *packet, int option)
{
    return sender.send_client(
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        &packet->result_004);
}

void CNetworkClientPacketContinuationView::import_ack_info_tail_44e6d0(
    const NetworkStateRecord4C *source)
{
    critical_25c.enter();
    sides[1].peer_1c->byte_004 = local_peer->byte_004;
    for (int side = 0; side < 2; ++side)
        sides[side].byte_06 = source->sides[side].byte_06;
    ack_pending = 1;
    critical_25c.leave();
}

// Partial primary table. Entries 0x1c and 0x34 belong to the same server.
class NetworkServerInputVirtualBase {
public:
    virtual ~NetworkServerInputVirtualBase();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void publish_input_frame_44f9a0();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void update_adaptive_delay(int value);
};

class CNetworkServerInputPublishView : public NetworkServerInputVirtualBase {
public:
    virtual void publish_input_frame_44f9a0();
    virtual void update_adaptive_delay(int unused);

    unsigned char reserved_004[0x44];
    CriticalSectionWrapper critical_048;
    unsigned char reserved_064[0x18];
    unsigned short current_07c;
    unsigned short previous;
    signed char adaptive_delay;
    signed char base_delay;
    unsigned char reserved_082[0x0e];
    InputPacket24 input_packet;
    unsigned char reserved_0b4[0x28];
    CriticalSectionWrapper critical_0dc;
    unsigned char reserved_0f8[0x68];
    std::deque<short> output_a;
    unsigned char reserved_174[0x68];
    std::deque<short> output_b;
    unsigned char reserved_1f0[0x18];
    CInputManagerEx *input_208;
    unsigned char reserved_20c[0x1a8];
    NetworkWinsockSendClientView sender;
    // Send buffer start and intervening storage up to the sampling fields.
    unsigned char packet_buffer[0x12c];
    int sample_count;
    int sample_sum;
    unsigned int high_water;
};

void CNetworkServerInputPublishView::update_adaptive_delay(int)
{
    const unsigned int distance = input_packet.sequence_008 - high_water;
    if (distance < 10 && input_packet.sequence_008 > 0) {
        ++sample_count;
        sample_sum += distance;
        int result = sample_sum;
        if (sample_count > 0) {
            if (sample_count < 20000) {
                signed char candidate = static_cast<signed char>(
                    base_delay + result / sample_count);
                signed char lower = candidate > base_delay
                    ? candidate : base_delay;
                int chosen;
                if (lower > 10) {
                    chosen = 10;
                } else {
                    chosen = candidate > base_delay
                        ? candidate : base_delay;
                }
                adaptive_delay = static_cast<signed char>(chosen);
                return;
            }
        }
        if (sample_count > 20000) {
            sample_count = 0;
            sample_sum = 0;
        }
    }
}

void CNetworkServerInputPublishView::publish_input_frame_44f9a0()
{
    CriticalSectionWrapper *lock = &critical_048;
    lock->enter();
    struct InputWindow { unsigned sequence, limit; };
    const InputWindow window = {input_packet.sequence_008,
        static_cast<unsigned int>(adaptive_delay + 3)};
    if (window.sequence - high_water > window.limit) {
        unsigned char *buffer = packet_buffer;
        NetworkPacketBase8 *packet = &input_packet;
        sender.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result_004.value);
    } else {
        const short current = (current_07c = input_208->resolved_mask & 0x3ff);
        input_packet.sequence_008 = window.sequence + 1u;
        const short previous_value = static_cast<short>(previous);
        input_packet.values_010.push_front(previous_value);
        input_packet.values_010.push_front(current);
        while (input_packet.values_010.size() >
               2 * (input_packet.sequence_008 - high_water)) {
            input_packet.values_010.pop_back();
            input_packet.values_010.pop_back();
        }

        unsigned char *buffer = packet_buffer;
        NetworkPacketBase8 *packet = &input_packet;
        sender.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result_004.value);
        update_adaptive_delay(0);

        critical_0dc.enter();
        const short current_output = current;
        output_a.push_back(current_output);
        const short previous_output = previous_value;
        output_b.push_back(previous_output);
        critical_0dc.leave();
    }
    lock->leave();
}

typedef char NetworkStateRecord4C_size[
    sizeof(NetworkStateRecord4C) == 0x4c ? 1 : -1];
typedef char CNetworkClientPacketContinuationView_peer_offset[
    offsetof(CNetworkClientPacketContinuationView, local_peer) == 0x200
        ? 1 : -1];
typedef char CNetworkClientPacketContinuationView_critical_offset[
    offsetof(CNetworkClientPacketContinuationView, critical_25c) == 0x25c
        ? 1 : -1];
typedef char CNetworkClientPacketContinuationView_sender_offset[
    offsetof(CNetworkClientPacketContinuationView, sender) == 0x3b4
        ? 1 : -1];
typedef char CNetworkClientPacketContinuationView_buffer_offset[
    offsetof(CNetworkClientPacketContinuationView, packet_buffer) == 0x5b4
        ? 1 : -1];
typedef char CNetworkServerInputPublishView_sampling_offsets[
    offsetof(CNetworkServerInputPublishView, base_delay) == 0x81 &&
    offsetof(CNetworkServerInputPublishView, input_packet) + offsetof(InputPacket24, sequence_008) == 0x98 &&
    offsetof(CNetworkServerInputPublishView, sample_count) == 0x6e0 &&
    offsetof(CNetworkServerInputPublishView, sample_sum) == 0x6e4 ? 1 : -1];
typedef char CNetworkServerInputPublishView_history_offset[
    offsetof(CNetworkServerInputPublishView, input_packet) + offsetof(InputPacket24, values_010) == 0x0a0
        ? 1 : -1];
typedef char CNetworkServerInputPublishView_input_offset[
    offsetof(CNetworkServerInputPublishView, input_208) == 0x208
        ? 1 : -1];
typedef char CNetworkServerInputPublishView_buffer_offset[
    offsetof(CNetworkServerInputPublishView, packet_buffer) == 0x5b4
        ? 1 : -1];
typedef char CNetworkServerInputPublishView_high_water_offset[
    offsetof(CNetworkServerInputPublishView, high_water) == 0x6e8
        ? 1 : -1];

} // namespace th105

typedef char NetworkResolvedInputMaskOffset[offsetof(th105::CInputManagerEx,resolved_mask)==0x62?1:-1];
