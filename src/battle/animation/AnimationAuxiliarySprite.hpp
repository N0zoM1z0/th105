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
struct AuxiliarySpriteRuntimeView {
    void render_auxiliary();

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

typedef char AuxiliarySpriteRuntimeView_size[
    sizeof(AuxiliarySpriteRuntimeView) == 0x108 ? 1 : -1];
typedef char AuxiliarySpriteRuntimeView_x_offset[
    offsetof(AuxiliarySpriteRuntimeView, position_x) == 0xe8 ? 1 : -1];
typedef char AuxiliarySpriteRuntimeView_frame_x_offset[
    offsetof(AuxiliarySpriteRuntimeView, pivot_x) == 0xf0 ? 1 : -1];
typedef char AuxiliarySpriteRuntimeView_facing_offset[
    offsetof(AuxiliarySpriteRuntimeView, facing) == 0x104 ? 1 : -1];

} // namespace th105
