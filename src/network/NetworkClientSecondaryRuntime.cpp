#include "network/NetworkProtocol.hpp"
#include "NetworkOwners.hpp"
#include "network/packets/NetworkReplayRequestPacket.hpp"
#include <string.h>

namespace th105 {

#pragma pack(push, 1)
struct NetworkInboundReplay {
    unsigned char opcode;
    unsigned int first_frame;
    unsigned char match_serial;
};
#pragma pack(pop)

// The server accepted this client: flag bit 0 makes it a watcher, bit 4 lets
// it relay to watchers. The payload is the server's profile record.
void CNetworkClient::on_accepted(unsigned code, const void *payload, unsigned)
{
    option_bits = code;
    if ((code & 1) != 0) {
        watching = 1;
        transport.peer_limit = 4;
    } else {
        watching = 0;
    }
    option_flag = static_cast<unsigned char>((code & 0x10u) > 0);
    memcpy(&profile, payload, sizeof(profile));
    score_flags = profile.score_flags;
}

void CNetworkClient::on_rejected(unsigned code)
{
    option_bits = code;
}

// A watcher of this client asks for replay frames.
void CNetworkClient::on_peer_data(unsigned slot, const void *payload, int)
{
    const NetworkInboundReplay *packet =
        static_cast<const NetworkInboundReplay *>(payload);
    if (packet->opcode == SessionRequestReplay) {
        CDPP_REQ_REPLAY request;
        request.first_frame = packet->first_frame;
        request.match_serial = packet->match_serial;
        dispatch_replay_request(slot, &request);
    }
}

typedef char NetworkInboundReplay_size_must_be_0x06[
    sizeof(NetworkInboundReplay) == 0x06 ? 1 : -1];

} // namespace th105
