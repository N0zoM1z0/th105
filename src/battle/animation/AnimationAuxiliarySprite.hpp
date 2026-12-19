#pragma once

#include "engine/Sprite.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

#include <stddef.h>
#include <vector>

namespace th105 {

//45CD70 allocates108h, constructs this CSpriteEx member at zero, and writes
// the frame offsets/scales/angle below. Youmu entry code accesses x/y/facing.
// Composition reproduces the observed CSpriteEx RTTI and ordinary lifetime;
// it does not claim recovery of the original wrapper's source declaration.
struct AuxiliarySprite {
    void render_auxiliary();
    // 0x004350F0: close the render pass (restores mode 1, advances the pass).
    void finish_render_pass();

    CSpriteEx sprite;
    float position_x;
    float position_y;
    float pivot_x;
    float pivot_y;
    float scale_x;
    float scale_y;
    float rotation;
    signed char facing;
};

typedef char AuxiliarySprite_size[
    sizeof(AuxiliarySprite) == 0x108 ? 1 : -1];
typedef char AuxiliarySprite_x_offset[
    offsetof(AuxiliarySprite, position_x) == 0xe8 ? 1 : -1];
typedef char AuxiliarySprite_frame_x_offset[
    offsetof(AuxiliarySprite, pivot_x) == 0xf0 ? 1 : -1];
typedef char AuxiliarySprite_facing_offset[
    offsetof(AuxiliarySprite, facing) == 0x104 ? 1 : -1];

} // namespace th105
