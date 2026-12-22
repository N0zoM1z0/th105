#pragma once

#include "NetworkPacketBase.hpp"
#include <deque>
#include <stddef.h>

namespace th105 {

class CDPP_ACK_INFO : public IPacket {
public:
    CDPP_ACK_INFO() {}
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input);

    // Each side's MatchSetup entries, then the stage, music and seed.
    unsigned char character_keys[2];
    unsigned char palettes[2];
    std::deque<short> decks[2];
    unsigned char combo_buttons[2];
    signed char stage;
    signed char bgm_id;
    unsigned int seed;
    unsigned char match_serial;
};

typedef char CDPP_ACK_INFO_size[
    sizeof(CDPP_ACK_INFO) == 0x40 ? 1 : -1];

} // namespace th105
