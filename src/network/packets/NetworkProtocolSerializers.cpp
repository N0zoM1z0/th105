#include "network/NetworkProtocol.hpp"
#include "NetworkSimplePackets.hpp"
#include "network/NetworkBaseMembers.hpp"

namespace th105 {

unsigned int CDPP_SCENE::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = SessionScene;
    out[1] = scene;
    return 2;
}

void CDPP_SCENE::parse(const unsigned char *in)
{
    scene = in[1];
}

unsigned int CDPP_SCENE_ACK::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = SessionSceneAck;
    out[1] = scene;
    return 2;
}

unsigned int CDPP_REQ_INFO::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = SessionRequestInfo;
    return 1;
}

unsigned int CDPP_DELAY::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = SessionDelay;
    out[1] = delay;
    return 2;
}

unsigned int CDPP_TERMINATE::serialize(void *buffer)
{
    unsigned char *out = static_cast<unsigned char *>(buffer);
    out[0] = SessionTerminate;
    return 1;
}

} // namespace th105
