#pragma once

namespace th105 {

// RTTI identifies IPacket as the offset-zero polymorphic base. The two concrete slots are serializer then parser; the shared void parser
// signature is inferred from implementations and unused return values.
// The result word is its own zero-initialized type; the base constructor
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
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);
    PacketResultWord result_004;
};

typedef char NetworkPacketBaseSize[sizeof(NetworkPacketBase8) == 8 ? 1 : -1];

} // namespace th105
