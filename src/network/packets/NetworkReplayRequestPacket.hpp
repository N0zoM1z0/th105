#pragma once

#include "NetworkPacketBase.hpp"

namespace th105 {

class CDPP_REQ_REPLAY : public IPacket {
public:
    CDPP_REQ_REPLAY() {}
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);
    unsigned int first_frame;
    unsigned char match_serial;
};

} // namespace th105
