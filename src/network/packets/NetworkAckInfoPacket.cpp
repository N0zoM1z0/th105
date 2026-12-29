#include "network/NetworkProtocol.hpp"
#include "NetworkAckInfoPacket.hpp"
#include <deque>
#include <stddef.h>
#include <string.h>
#include "battle/StageIds.hpp"

namespace th105 {

typedef char ack_size[sizeof(CDPP_ACK_INFO) == 0x40 ? 1 : -1];
typedef char ack_value[offsetof(CDPP_ACK_INFO, character_keys) == 0x08 ? 1 : -1];
typedef char ack_status[offsetof(CDPP_ACK_INFO, palettes) == 0x0a ? 1 : -1];
typedef char ack_deque[offsetof(CDPP_ACK_INFO, decks) == 0x0c ? 1 : -1];
typedef char ack_peer[offsetof(CDPP_ACK_INFO, combo_buttons) == 0x34 ? 1 : -1];
typedef char ack_tail[offsetof(CDPP_ACK_INFO, seed) == 0x38 ? 1 : -1];

unsigned int CDPP_ACK_INFO::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    *output++ = SessionAckInfo;
    for (int side = 0; side < 2; ++side) {
        *output++ = character_keys[side];
        *output++ = palettes[side];
        *output++ = decks[side].size();
        unsigned index = 0;
        if (decks[side].size() > 0) {
            do {
                const short &value = decks[side].at(index);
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
    *output++ = match_serial;
    return output - buffer;
}

void CDPP_ACK_INFO::parse(const unsigned char *input)
{
    const unsigned char *source = input + 1;
    for (int side = 0; side < 2; ++side) {
        character_keys[side] = *source++;
        palettes[side] = *source++;
        unsigned char count = *source++;
        decks[side].clear();
        if (count > 20) {
            stage = StageCollapsedShrine;
            bgm_id = BgmCollapsedShrine;
            return;
        }
        if (count > 0) {
            int remaining = count;
            do {
                short value;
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
    match_serial = *source;
}

} // namespace th105
