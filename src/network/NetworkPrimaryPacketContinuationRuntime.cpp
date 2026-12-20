#include "NetworkOwners.hpp"
#include "input/BattleControlWord.hpp"

namespace th105 {

int CNetworkClient::send_packet(NetworkPacketBase8 *packet, int option)
{
    return transport.send_client(
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        &packet->result_004.value);
}

// Select publishes the client's setup; only the fighter categories and the
// local combo buttons belong to this side.
void CNetworkClient::import_setup(const MatchSetup *source)
{
    setup_lock.enter();
    setup.sides[1].transition_link->direct_combo_buttons =
        local_link->direct_combo_buttons;
    for (int side = 0; side < 2; ++side)
        setup.sides[side].fighter_category_06 = source->sides[side].fighter_category_06;
    ack_pending = 1;
    setup_lock.leave();
}

// The delay grows with the average distance between the server's sequence
// and the client's acknowledgements, from delay up to 10 frames.
void CNetworkServer::update_delay(int)
{
    const unsigned int distance = input_packet.sequence_008 - acked_sequence;
    if (distance < 10 && input_packet.sequence_008 > 0) {
        ++delay_samples;
        delay_sample_sum += distance;
        int result = delay_sample_sum;
        if (delay_samples > 0) {
            if (delay_samples < 20000) {
                signed char candidate = static_cast<signed char>(
                    delay + result / delay_samples);
                signed char lower = candidate > delay ? candidate : delay;
                int chosen;
                if (lower > 10) {
                    chosen = 10;
                } else {
                    chosen = candidate > delay ? candidate : delay;
                }
                adaptive_delay = static_cast<signed char>(chosen);
                return;
            }
        }
        if (delay_samples > 20000) {
            delay_samples = 0;
            delay_sample_sum = 0;
        }
    }
}

// Each frame pushes the server's and the client's input in front of the
// unacknowledged history and sends it; both inputs also enter the local
// delay queues.
void CNetworkServer::publish_input()
{
    CriticalSectionWrapper *lock = &packet_lock;
    lock->enter();
    struct InputWindow { unsigned sequence, limit; };
    const InputWindow window = {input_packet.sequence_008,
        static_cast<unsigned int>(adaptive_delay + 3)};
    if (window.sequence - acked_sequence > window.limit) {
        unsigned char *buffer = packet_buffer;
        NetworkPacketBase8 *packet = &input_packet;
        transport.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result_004.value);
    } else {
        const unsigned short current = (server_input = input->resolved_mask & BATTLE_PLAYER_INPUT_MASK);
        input_packet.sequence_008 = window.sequence + 1u;
        const unsigned short previous_value = client_input;
        input_packet.values_010.push_front(previous_value);
        input_packet.values_010.push_front(current);
        while (input_packet.values_010.size() >
               2 * (input_packet.sequence_008 - acked_sequence)) {
            input_packet.values_010.pop_back();
            input_packet.values_010.pop_back();
        }

        unsigned char *buffer = packet_buffer;
        NetworkPacketBase8 *packet = &input_packet;
        transport.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result_004.value);
        update_delay(0);

        input_lock.enter();
        const short current_output = current;
        endpoints[0].queue_068.push_back(current_output);
        const short previous_output = previous_value;
        endpoints[1].queue_068.push_back(previous_output);
        input_lock.leave();
    }
    lock->leave();
}

} // namespace th105
