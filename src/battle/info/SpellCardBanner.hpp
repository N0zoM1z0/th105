#pragma once

#include "engine/Sprite.hpp"

namespace th105 { struct SpellDeck; }

namespace th105 {

// A fighter's spell card banner on the HUD: the card frame and the
// declared card's name slide in, hold for duration frames and fade out.
struct SpellCardBanner {
    SpellDeck *spell_deck;
    CSprite frame_sprite;
    CSprite name_sprite;
    int elapsed;
    unsigned char alpha_primary;
    unsigned char alpha_secondary;
    unsigned char mirrored;
    unsigned char reserved_133;
    float x;
    float y;
    float velocity_x;
    float velocity_y;
    float name_scale;
    unsigned char reserved_148[4];
    unsigned char active;
    unsigned char reserved_14d[3];
    int duration;

    void bind(SpellDeck *deck, unsigned char side);
    // 0x00432DE0: show a card's name for hold_frames; 0 hides the banner.
    void show_spell_card(int record_id, int hold_frames);
    void render();
    void update();
};

typedef char SpellCardBanner_size_must_be_0x154[
    sizeof(SpellCardBanner) == 0x154 ? 1 : -1];

} // namespace th105
