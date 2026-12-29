#pragma once

#include "NetworkPacketBase.hpp"
#include <deque>

namespace th105 {

class CDPP_INPUT : public IPacket {
public:
    CDPP_INPUT() {}
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);
    unsigned int frame_count;
    signed char scene;
    std::deque<unsigned short> inputs;
};

} // namespace th105
