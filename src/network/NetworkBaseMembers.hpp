#pragma once

#include "../input/InputManager.hpp"
#include "network/packets/NetworkInputPacket.hpp"
#include <deque>
#include <stddef.h>

namespace th105 {

class ScenePacket0C : public NetworkPacketBase8 {
public:
    ScenePacket0C() {}
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);

    signed char scene;
    unsigned char reserved_009[3];
};

struct NetworkInputEndpoint7C {
    NetworkInputEndpoint7C();
    ~NetworkInputEndpoint7C();
    // Feeds the next delayed input word to the injected input.
    void advance_delay_queue();

    CInputManagerEx input_000;
    std::deque<short> queue_068;
};

typedef char NetworkMembersInputExtent[sizeof(NetworkInputEndpoint7C) == 0x7c ? 1 : -1];
typedef char NetworkMembersPacketExtent[sizeof(InputPacket24) == 0x24 ? 1 : -1];
typedef char NetworkMembersEndpointQueue[offsetof(NetworkInputEndpoint7C, queue_068) == 0x68 ? 1 : -1];

} // namespace th105
