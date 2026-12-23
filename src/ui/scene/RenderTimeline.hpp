#pragma once

#include "battle/animation/EffectSprite.hpp"

#include <deque>
#include <stddef.h>

namespace th105 {

struct RenderTimelineEntry {
    // The loader pushes four-byte texture tokens, not sprites.
    std::deque<unsigned> texture_handles;
    std::deque<CSpriteEx> sprites;
    float translate_x;
    float translate_y;
    float uv_width;
    float uv_height;
    float scale_x;
    float scale_y;
    float rotation_z;
    // Base values are committed at segment endpoints, not updated on each draw.
    float translate_base_x;
    float translate_base_y;
    float uv_base_width;
    float uv_base_height;
    unsigned char alpha;
    unsigned char alpha_base;
    unsigned char red, red_base;
    unsigned char green, green_base;
    unsigned char blue, blue_base;
    float scale_base_x;
    float scale_base_y;
    float rotation_base_z;
    int blend_mode;
    int address_u;
    int address_v;
    unsigned frame_number;
    int frame_interval_ms;

    RenderTimelineEntry();
    ~RenderTimelineEntry();
    void render();
};

typedef char
    RenderTimelineEntry_deque_offset[offsetof(RenderTimelineEntry, sprites) == 0x14 ? 1 : -1];
typedef char RenderTimelineEntry_size[sizeof(RenderTimelineEntry) == 0x7c ? 1 : -1];
typedef char RenderTimelineEntry_translate_offset[offsetof(RenderTimelineEntry, translate_x) == 0x28
                                                      ? 1
                                                      : -1];
typedef char
    RenderTimelineEntry_alpha_offset[offsetof(RenderTimelineEntry, alpha) == 0x54 ? 1 : -1];
typedef char
    RenderTimelineEntry_color_offsets[offsetof(RenderTimelineEntry, alpha_base) == 0x55 &&
                                              offsetof(RenderTimelineEntry, red) == 0x56 &&
                                              offsetof(RenderTimelineEntry, red_base) == 0x57 &&
                                              offsetof(RenderTimelineEntry, green) == 0x58 &&
                                              offsetof(RenderTimelineEntry, green_base) == 0x59 &&
                                              offsetof(RenderTimelineEntry, blue) == 0x5a &&
                                              offsetof(RenderTimelineEntry, blue_base) == 0x5b
                                          ? 1
                                          : -1];
typedef char
    RenderTimelineEntry_sampler_offsets[offsetof(RenderTimelineEntry, blend_mode) == 0x68 &&
                                                offsetof(RenderTimelineEntry, address_u) == 0x6c &&
                                                offsetof(RenderTimelineEntry, address_v) == 0x70
                                            ? 1
                                            : -1];
typedef char RenderTimelineEntry_frame_offset[offsetof(RenderTimelineEntry, frame_number) == 0x74 &&
                                                      offsetof(RenderTimelineEntry,
                                                               frame_interval_ms) == 0x78
                                                  ? 1
                                                  : -1];

} // namespace th105
