#pragma once

#include "battle/animation/EffectSprite.hpp"

#include <deque>
#include <list>
#include <stddef.h>

namespace th105 {

struct RenderTimelineEntry {
    // Native loader pushes four-byte texture tokens; these are not sprites.
    std::deque<unsigned> texture_handles;
    std::deque<CSpriteEx> sprites;
    float translate_x;
    float translate_y;
    float uv_width;
    float uv_height;
    float scale_x;
    float scale_y;
    float rotation_z;
    float translate_secondary_x;
    float translate_secondary_y;
    float uv_secondary_width;
    float uv_secondary_height;
    unsigned char alpha;
    unsigned char flag_55;
    unsigned char red, color_57;
    unsigned char green, color_59;
    unsigned char blue, color_5b;
    float scale_secondary_x;
    float scale_secondary_y;
    float rotation_secondary_z;
    int blend_mode;
    int sampler_one;
    int sampler_two;
    unsigned frame;
    int duration;

    RenderTimelineEntry();
    ~RenderTimelineEntry();
    void render();
};

struct RenderTimelineList {
    unsigned char reserved_00[0x58];
    std::list<RenderTimelineEntry> entries;

    void render();
};

typedef char RenderTimelineEntry_deque_offset[
    offsetof(RenderTimelineEntry, sprites) == 0x14 ? 1 : -1];
typedef char RenderTimelineEntry_size[
    sizeof(RenderTimelineEntry) == 0x7c ? 1 : -1];
typedef char RenderTimelineEntry_translate_offset[
    offsetof(RenderTimelineEntry, translate_x) == 0x28 ? 1 : -1];
typedef char RenderTimelineEntry_alpha_offset[
    offsetof(RenderTimelineEntry, alpha) == 0x54 ? 1 : -1];
typedef char RenderTimelineEntry_color_offsets[
    offsetof(RenderTimelineEntry, red) == 0x56 &&
    offsetof(RenderTimelineEntry, green) == 0x58 &&
    offsetof(RenderTimelineEntry, blue) == 0x5a &&
    offsetof(RenderTimelineEntry, color_5b) == 0x5b ? 1 : -1];
typedef char RenderTimelineEntry_blend_offset[
    offsetof(RenderTimelineEntry, blend_mode) == 0x68 ? 1 : -1];
typedef char RenderTimelineEntry_frame_offset[
    offsetof(RenderTimelineEntry, frame) == 0x74 ? 1 : -1];
typedef char RenderTimelineList_entries_offset[
    offsetof(RenderTimelineList, entries) == 0x58 ? 1 : -1];

} // namespace th105
