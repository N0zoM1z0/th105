#include "NetworkSimplePackets.hpp"
#include "NetworkBaseMembers.hpp"

namespace th105 {

unsigned int ScenePacket0C::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = 1;
    out[1] = payload_008[0];
    return 2;
}

void ScenePacket0C::parse(const unsigned char *in)
{
    payload_008[0] = in[1];
}

unsigned int SceneAckPacket0C::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = 2;
    out[1] = state_008;
    return 2;
}

unsigned int NetworkRequestInfo8::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = 5;
    return 1;
}

unsigned int NetworkDelayPacket12::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = 7;
    out[1] = delay_008;
    return 2;
}

unsigned int NetworkTerminatePacket8::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = 8;
    return 1;
}

} // namespace th105
