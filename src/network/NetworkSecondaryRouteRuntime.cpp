#include "NetworkOwners.hpp"
#include <string.h>

namespace th105 {

// A watcher connecting through this client gets the profile record when
// relaying is allowed.
int CNetworkClient::route_payload(unsigned, int *code, const unsigned char *packet,
    int, void **data, unsigned short *length)
{
    if (packet[0] != 0) {
        *code = static_cast<unsigned char>(option_flag);
        return 9;
    }
    if (option_flag == 0) {
        *code = 0;
        return 9;
    }
    *code = 17;
    *data = &profile;
    *length = sizeof(profile);
    return 0;
}

// Slot 0 is the joining player, who sends its name; later slots are
// watchers, admitted once a player has joined and watching is allowed.
int CNetworkServer::route_payload(unsigned slot, int *code, const unsigned char *packet,
    int, void **data, unsigned short *length)
{
    if (slot > 0) {
        if (packet[0]) {
            *code = -1;
            return 9;
        }
        if (!option_flag) {
            *code = 0;
            return 9;
        }
        if (!peer_joined) {
            *code = 1;
            return 9;
        }
        *code = 17;
    } else {
        if (peer_joined) {
            *code = -1;
            return 9;
        }
        if (!packet[0]) {
            *code = option_flag != 0;
            return 9;
        }
        signed char count = static_cast<signed char>(packet[1]);
        if (static_cast<unsigned char>(count) < 0x20 && count > 0) {
            strncpy_s(
                profile.names[1],
                0x20,
                reinterpret_cast<const char *>(packet + 2),
                count);
            const bool option = option_flag != 0;
            peer_joined = 1;
            *code = option ? 0x10 : 0;
        } else {
            *code = -1;
            return 9;
        }
    }

    profile.score_flags = score_flags;
    *data = &profile;
    *length = sizeof(profile);
    return 0;
}

} // namespace th105
