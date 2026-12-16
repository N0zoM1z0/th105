#pragma once

namespace th105 {

// IPacket is the offset-zero interface. Only the concrete packet classes
// publish tables for its serializer and parser slots. The result word is
// its own zero-initialized type; the base constructor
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

struct NetworkPacketBase8 {
    NetworkPacketBase8() { result_004 = 0; }
    virtual unsigned int serialize(void *buffer) = 0;
    virtual void parse(const unsigned char *input) = 0;
    PacketResultWord result_004;
};

typedef char NetworkPacketBaseSize[sizeof(NetworkPacketBase8) == 8 ? 1 : -1];

} // namespace th105
