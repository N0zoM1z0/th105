#include "NetworkOwners.hpp"
#include "input/BattleControlWord.hpp"

namespace th105 {

int CNetworkClient::send_packet(IPacket *packet, int option)
{
    return transport.send_client(
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        &packet->result.value);
}

// Select publishes the client's setup; only the fighter categories and the
// local combo buttons belong to this side.
void CNetworkClient::import_setup(const MatchSetup *source)
{
    setup_lock.enter();
    setup.sides[1].transition_link->direct_combo_buttons =
        local_link->direct_combo_buttons;
    for (int side = 0; side < 2; ++side)
        setup.sides[side].fighter_category = source->sides[side].fighter_category;
    ack_pending = 1;
    setup_lock.leave();
}

// The delay grows with the average distance between the server's frame count
// and the client's acknowledged count, from delay up to 10 frames.
void CNetworkServer::update_delay(int)
{
    const unsigned int distance = input_packet.frame_count - acked_frame_count;
    if (distance < 10 && input_packet.frame_count > 0) {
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
    CCriticalSection *lock = &packet_lock;
    lock->enter();
    struct InputWindow { unsigned frame_count, limit; };
    const InputWindow window = {input_packet.frame_count,
        static_cast<unsigned int>(adaptive_delay + 3)};
    if (window.frame_count - acked_frame_count > window.limit) {
        unsigned char *buffer = packet_buffer;
        IPacket *packet = &input_packet;
        transport.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result.value);
    } else {
        const unsigned short current = (server_input = input->resolved_mask & BATTLE_PLAYER_INPUT_MASK);
        input_packet.frame_count = window.frame_count + 1u;
        const unsigned short previous_value = client_input;
        input_packet.inputs.push_front(previous_value);
        input_packet.inputs.push_front(current);
        while (input_packet.inputs.size() >
               2 * (input_packet.frame_count - acked_frame_count)) {
            input_packet.inputs.pop_back();
            input_packet.inputs.pop_back();
        }

        unsigned char *buffer = packet_buffer;
        IPacket *packet = &input_packet;
        transport.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result.value);
        update_delay(0);

        input_lock.enter();
        const short current_output = current;
        endpoints[0].delayed_inputs.push_back(current_output);
        const short previous_output = previous_value;
        endpoints[1].delayed_inputs.push_back(previous_output);
        input_lock.leave();
    }
    lock->leave();
}

} // namespace th105
