#pragma once

#include "../input/InputManager.hpp"
#include "network/packets/NetworkInputPacket.hpp"
#include <deque>
#include <stddef.h>

namespace th105 {

class CDPP_SCENE : public IPacket {
public:
    CDPP_SCENE() {}
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);

    signed char scene;
};

struct NetworkInputEndpoint {
    NetworkInputEndpoint();
    ~NetworkInputEndpoint();
    // Feeds the next delayed input word to the injected input.
    void advance_delay_queue();

    CInputManagerEx input;
    std::deque<short> delayed_inputs;
};

typedef char NetworkMembersInputExtent[sizeof(NetworkInputEndpoint) == 0x7c ? 1 : -1];
typedef char NetworkMembersPacketExtent[sizeof(CDPP_INPUT) == 0x24 ? 1 : -1];
typedef char
    NetworkMembersEndpointQueue[offsetof(NetworkInputEndpoint, delayed_inputs) == 0x68 ? 1 : -1];

} // namespace th105
