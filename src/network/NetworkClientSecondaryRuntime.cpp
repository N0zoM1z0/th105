#include "NetworkOwners.hpp"
#include "network/packets/NetworkReplayRequestPacket.hpp"
#include <string.h>

namespace th105 {

#pragma pack(push, 1)
struct NetworkInboundReplay6 {
    unsigned char type_000;
    unsigned int value_001;
    unsigned char tag;
};
#pragma pack(pop)

// The server accepted this client: flag bit 0 makes it a watcher, bit 4 lets
// it relay to watchers. The payload is the server's profile record.
void CNetworkClient::on_accepted(unsigned code, const void *payload, unsigned)
{
    option_bits = code;
    if ((code & 1) != 0) {
        watching = 1;
        socket_3b4.peer_limit = 4;
    } else {
        watching = 0;
    }
    option_flag = static_cast<unsigned char>((code & 0x10u) > 0);
    memcpy(&profile, payload, 0x44);
    score_flags = profile.score_flags;
}

void CNetworkClient::on_rejected(unsigned code)
{
    option_bits = code;
}

// A watcher of this client asks for replay frames.
void CNetworkClient::on_peer_data(unsigned slot, const void *payload, int)
{
    const NetworkInboundReplay6 *packet =
        static_cast<const NetworkInboundReplay6 *>(payload);
    if (packet->type_000 == 11) {
        NetworkRequestReplay10 request;
        request.value_008 = packet->value_001;
        request.tag_00c = packet->tag;
        dispatch_replay_request(slot, &request);
    }
}

typedef char NetworkInboundReplay6_size_must_be_0x06[
    sizeof(NetworkInboundReplay6) == 0x06 ? 1 : -1];

} // namespace th105
