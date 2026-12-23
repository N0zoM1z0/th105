#pragma once

#include "engine/Sprite.hpp"
#include <list>
#include <stddef.h>

namespace th105 {

enum AfterimageBlendMode {
    AfterimageBlendAlpha = 0,
    AfterimageBlendAdditive = 1,
    AfterimageBlendSubtract = 2,
};

struct AfterimageSample {
    CSpriteEx sprite;
    signed char blend_mode;
};

typedef char
    AfterimageSample_sprite_size[(offsetof(AfterimageSample, blend_mode) == 0xe8) ? 1 : -1];

struct AfterimageTrail {
    std::list<AfterimageSample> entries;
    signed char period;
    signed short alpha_divisor;
    unsigned color_mask;

    AfterimageTrail();
    signed char set_period(signed char value);
    int set_color_mask(int value);
    void pop_front_if_any();
    void render_afterimages();
    void enqueue(const CSpriteEx *source, signed char blend);
};

} // namespace th105
