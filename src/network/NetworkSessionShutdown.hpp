#pragma once

#include "engine/TextureHandleValue.hpp"
#include "network/NetworkWinsockPeerRemoval.hpp"
#include <stddef.h>

namespace th105 {

// Shutdown-facing prefix only. The session is allocated by its concrete
// network mode and destroyed through its primary virtual deleting slot.
struct CNetworkBase {
    virtual ~CNetworkBase();

    unsigned char reserved_004[0x274];
    DesignTextureHandle texture_278;
    unsigned char reserved_27c[0x138];
    NetworkWinsockPeerRemovalView socket_3b4;
};

typedef char NetworkShutdownLayout[
    offsetof(CNetworkBase, texture_278) == 0x278 &&
    offsetof(CNetworkBase, socket_3b4) == 0x3b4 ? 1 : -1];

extern CNetworkBase *g_network_session;
extern "C" void __cdecl clear_network_session();

} // namespace th105
