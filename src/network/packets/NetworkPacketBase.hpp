#pragma once

namespace th105 {

// The result word is its own zero-initialized type; the IPacket constructor
// also clears it, which is why the ACK constructor (0x0044DAC0) stores a
// register zero instead of an immediate.
struct PacketResultWord {
    PacketResultWord() : value(0) {}
    PacketResultWord &operator=(unsigned int result)
    {
        value = result;
        return *this;
    }
    unsigned int value;
};

struct IPacket {
    IPacket() { result = 0; }
    virtual unsigned int serialize(void *buffer) = 0;
    virtual void parse(const unsigned char *input) = 0;
    PacketResultWord result;
};

typedef char NetworkPacketBaseSize[sizeof(IPacket) == 8 ? 1 : -1];

} // namespace th105
