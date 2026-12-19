#include "NetworkOwners.hpp"

namespace th105 {

// The server's packet carries its and the client's input for every frame
// since the last one received, newest first.
void CNetworkClient::consume_input(const InputPacket24 *packet)
{
    packet_lock.enter();
    const unsigned int incoming = packet->sequence_008;
    const unsigned int previous = input_packet.sequence_008;
    if (incoming > previous && packet->tag_00c == scene_packets[1].scene) {
        unsigned int remaining = 2 * (incoming - previous);
        if (remaining <= packet->values_010.size()) {
            input_packet.sequence_008 = incoming;
            if (remaining != 0) {
                do {
                    input_lock.enter();
                    --remaining;
                    int value = static_cast<unsigned short>(
                        packet->values_010[remaining]);
                    endpoints[1].queue_068.push_back(static_cast<short>(value));
                    --remaining;
                    value = static_cast<unsigned short>(
                        packet->values_010[remaining]);
                    endpoints[0].queue_068.push_back(static_cast<short>(value));
                    input_lock.leave();
                } while (remaining != 0);
            }
        }
    }
    packet_lock.leave();
}

} // namespace th105
