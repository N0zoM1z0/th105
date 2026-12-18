#pragma once

#include <deque>
#include <string>
#include <stddef.h>
#include "engine/Sprite.hpp"

namespace th105 {

class ProfileInputManagerLifetime {
public:
    ProfileInputManagerLifetime();
    virtual ~ProfileInputManagerLifetime();
    virtual void update_player_input_counters_from_raw();
    unsigned char storage_004[0x5c];
};

class ProfileInputManagerExLifetime : public ProfileInputManagerLifetime {
public:
    ProfileInputManagerExLifetime() : ProfileInputManagerLifetime()
    {
        use_injected_input = false;
        injected_mask = 0;
    }
    // RTTI table6C1154 has two entries: deleting dtor and update409F70.
    virtual void update_player_input_counters_from_raw();
    unsigned short injected_mask;
    unsigned short resolved_mask;
    bool use_injected_input;
    unsigned char reserved_065[3];
};

struct ProfileMenuBaseDataLifetime {
    unsigned int texture;
    CSprite sprite_004;
    std::string string_098;
    std::string string_0b4;
    ProfileInputManagerExLifetime input_0d0;
    ProfileInputManagerExLifetime *input_owner;
    unsigned char flag_13c;
    unsigned char reserved_13d[3];
    unsigned char block_140[0x34];
    unsigned char block_174[0x34];
    unsigned char flag_1a8;
    unsigned char reserved_1a9[3];
    std::deque<unsigned short> decks_1ac[20];

    ProfileMenuBaseDataLifetime();
    void initialize_defaults();
    int load_character_deck(std::deque<short> *, int);
};

} // namespace th105
