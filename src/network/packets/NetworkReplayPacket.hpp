#pragma once

#include "NetworkPacketBase.hpp"
#include <deque>

namespace th105 {

class CDPP_REPLAY : public IPacket {
public:
    CDPP_REPLAY() {}
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);
    unsigned int frame_count;
    unsigned int replay_end;
    unsigned char match_serial;
    std::deque<unsigned short> inputs;
};

} // namespace th105
