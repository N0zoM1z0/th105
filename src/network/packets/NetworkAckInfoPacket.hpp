#pragma once

#include "NetworkPacketBase.hpp"
#include <deque>
#include <stddef.h>

namespace th105 {

class NetworkAckInfoPacket40 : public NetworkPacketBase8 {
public:
    NetworkAckInfoPacket40() {}
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);

    // Each side's MatchSetup entries, then the stage, music and seed.
    unsigned char character_keys[2];
    unsigned char palettes[2];
    std::deque<unsigned short> decks[2];
    unsigned char combo_buttons[2];
    signed char stage;
    signed char bgm_id;
    unsigned int seed;
    unsigned char sequence;
    unsigned char reserved_03d[3];
};

typedef char NetworkAckInfoPacket40_size[
    sizeof(NetworkAckInfoPacket40) == 0x40 ? 1 : -1];

} // namespace th105
