#pragma once

#include "engine/Sprite.hpp"
#include <list>
#include <stddef.h>

namespace th105 {

enum PhaseBlendMode {
    PhaseBlendAlpha = 0,
    PhaseBlendAdditive = 1,
    PhaseBlendSubtract = 2,
};

struct PhaseRenderEntry {
    CSpriteEx sprite;
    signed char blend_mode;
};

typedef char
    PhaseRenderEntry_sprite_size[(offsetof(PhaseRenderEntry, blend_mode) == 0xe8) ? 1 : -1];

struct FighterPhaseRenderState {
    std::list<PhaseRenderEntry> entries;
    signed char period;
    signed short alpha_divisor;
    unsigned color_mask;

    FighterPhaseRenderState();
    signed char set_period(signed char value);
    int set_color_mask(int value);
    void pop_front_if_any();
    void render_afterimages();
    void enqueue(const CSpriteEx *source, signed char blend);
};

} // namespace th105
