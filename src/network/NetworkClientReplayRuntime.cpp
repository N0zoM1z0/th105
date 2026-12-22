#include "NetworkOwners.hpp"

namespace th105 {

// The server's packet carries its and the client's input for every frame
// since the last one received, newest first.
void CNetworkClient::consume_input(const CDPP_INPUT *packet)
{
    packet_lock.enter();
    const unsigned int incoming = packet->frame_count;
    const unsigned int previous = input_packet.frame_count;
    if (incoming > previous && packet->scene == scene_packets[1].scene) {
        unsigned int remaining = 2 * (incoming - previous);
        if (remaining <= packet->inputs.size()) {
            input_packet.frame_count = incoming;
            if (remaining != 0) {
                do {
                    input_lock.enter();
                    --remaining;
                    int value = static_cast<unsigned short>(
                        packet->inputs[remaining]);
                    endpoints[1].delayed_inputs.push_back(static_cast<short>(value));
                    --remaining;
                    value = static_cast<unsigned short>(
                        packet->inputs[remaining]);
                    endpoints[0].delayed_inputs.push_back(static_cast<short>(value));
                    input_lock.leave();
                } while (remaining != 0);
            }
        }
    }
    packet_lock.leave();
}

} // namespace th105
