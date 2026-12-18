#pragma once

#include "AnimationSpriteState.hpp"
#include "PatResourceContracts.hpp"
#include <stddef.h>
#include <vector>

namespace th105 {

// Shared AnimationObject prefix used by both PAT frame families.
struct AnimationSpriteFrameView {
    void apply_current_frame();
    void prepare_select_transform();

    void *primary_vptr_000;
    AnimationSpriteState sprite_state;
    std::vector<unsigned> *texture_handles_130;
    unsigned char unknown_134[0x1c];
    FrameData *frame_150;
};

typedef char AnimationSpriteFrameView_sprite_offset_must_be_0x04[
    offsetof(AnimationSpriteFrameView, sprite_state) == 0x04 ? 1 : -1];
typedef char AnimationSpriteFrameView_handles_offset_must_be_0x130[
    offsetof(AnimationSpriteFrameView, texture_handles_130) == 0x130 ? 1 : -1];
typedef char AnimationSpriteFrameView_frame_offset_must_be_0x150[
    offsetof(AnimationSpriteFrameView, frame_150) == 0x150 ? 1 : -1];

} // namespace th105
