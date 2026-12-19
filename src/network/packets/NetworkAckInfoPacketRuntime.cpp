#include "NetworkAckInfoPacket.hpp"
#include <deque>
#include <stddef.h>
#include <string.h>

namespace th105 {

typedef char ack_size[sizeof(NetworkAckInfoPacket40)==0x40?1:-1];
typedef char ack_value[offsetof(NetworkAckInfoPacket40,character_keys)==0x08?1:-1];
typedef char ack_status[offsetof(NetworkAckInfoPacket40,palettes)==0x0a?1:-1];
typedef char ack_deque[offsetof(NetworkAckInfoPacket40,decks)==0x0c?1:-1];
typedef char ack_peer[offsetof(NetworkAckInfoPacket40,combo_buttons)==0x34?1:-1];
typedef char ack_tail[offsetof(NetworkAckInfoPacket40,seed)==0x38?1:-1];

unsigned int NetworkAckInfoPacket40::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    *output++ = 4;
    for (int side = 0; side < 2; ++side) {
        *output++ = character_keys[side];
        *output++ = palettes[side];
        *output++ = static_cast<unsigned char>(decks[side].size());
        unsigned index = 0;
        if (decks[side].size() > 0) {
            do {
                const unsigned short &value = decks[side].at(index);
                memcpy(output, &value, sizeof(value));
                output += 2;
                ++index;
            } while (index < decks[side].size());
        }
        *output++ = combo_buttons[side];
    }
    *output++ = stage;
    *output++ = bgm_id;
    memcpy(output, &seed, sizeof(seed));
    output += 4;
    *output++ = sequence;
    return static_cast<unsigned int>(output - static_cast<unsigned char *>(buffer));
}

void NetworkAckInfoPacket40::parse(const unsigned char *input)
{
    const unsigned char *source = input + 1;
    for (int side = 0; side < 2; ++side) {
        character_keys[side] = *source++;
        palettes[side] = *source++;
        unsigned char count = *source++;
        decks[side].clear();
        if (count > 20) {
            stage = 0;
            bgm_id = 0;
            return;
        }
        if (count > 0) {
            int remaining = count;
            do {
                unsigned short value;
                memcpy(&value, source, sizeof(value));
                decks[side].push_back(value);
                source += 2;
            } while (--remaining);
        }
        combo_buttons[side] = *source++;
    }
    stage = *source++;
    bgm_id = *source++;
    memcpy(&seed, source, sizeof(seed));
    source += 4;
    sequence = *source;
}

} // namespace th105
