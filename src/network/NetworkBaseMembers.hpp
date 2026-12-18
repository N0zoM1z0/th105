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

    unsigned char payload[4];
};

typedef InputPacket24 InputPacket24ConstructorView;

struct NetworkInputEndpoint7C {
    NetworkInputEndpoint7C();
    ~NetworkInputEndpoint7C();

    CInputManagerEx input_000;
    std::deque<short> queue_068;
};

struct NetworkQueueSlot20 {
    unsigned int sequence;
    unsigned char side;
    unsigned char reserved_005[3];
    std::deque<short> queue;
    void *input_01c;
};

// The native EH action receives owner+20C and destroys two slots at+8.
// Keep this real nested lifetime; the following eight parent bytes remain opaque.
struct NetworkQueuePair48 {
    unsigned char prefix_00[8];
    NetworkQueueSlot20 slots[2];
};

typedef char NetworkMembersInputExtent[sizeof(NetworkInputEndpoint7C) == 0x7c ? 1 : -1];
typedef char NetworkMembersPacketExtent[sizeof(InputPacket24ConstructorView) == 0x24 ? 1 : -1];
typedef char NetworkMembersQueueExtent[sizeof(NetworkQueueSlot20) == 0x20 ? 1 : -1];
typedef char NetworkMembersEndpointQueue[offsetof(NetworkInputEndpoint7C, queue_068) == 0x68 ? 1 : -1];
typedef char NetworkMembersSlotQueue[offsetof(NetworkQueueSlot20, queue) == 8 ? 1 : -1];
typedef char NetworkMembersPairSlots[offsetof(NetworkQueuePair48, slots) == 8 ? 1 : -1];

} // namespace th105
