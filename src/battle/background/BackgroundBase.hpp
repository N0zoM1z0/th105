#pragma once

#include "battle/animation/EffectSprite.hpp"
#include "engine/TextureHandleValue.hpp"

#include <stddef.h>
#include <vector>

namespace th105 {

// The polymorphic base of background rendering: a scalar deleting destructor
// and five pure phase and render slots.
struct BackgroundBase {
    virtual ~BackgroundBase();
    virtual void update() = 0;
    virtual void render_front() = 0;
    virtual void render_middle() = 0;
    virtual void render_back() = 0;
    virtual void apply_stage_projection(CSpriteEx *sprite) = 0;

    enum FadeState { FADE_IN = 0, FADE_OPAQUE = 1, FADE_OUT = 2, FADE_TRANSPARENT = 3 };

    std::vector<DesignTextureHandle> tile_texture_handles;
    std::vector<CEffectSprite> tile_sprites;
    std::vector<DesignTextureHandle> detail_texture_handles;
    std::vector<CEffectSprite> detail_sprites;
    float draw_offset_x;
    float draw_offset_y;
    float fade_alpha;
    float rgb_adjust_red;
    float rgb_adjust_green;
    float rgb_adjust_blue;
    int fade_state;
    float fade_alpha_delta;

    BackgroundBase();
    void initialize_common(int background_id, int variant);
    void set_transition(int state, float alpha_delta);
    void step_transition();
    void render_base_sprites();

    void set_rgb_adjustment(float red, float green, float blue)
    {
        rgb_adjust_red = red;
        rgb_adjust_green = green;
        rgb_adjust_blue = blue;
    }

    void set_draw_offset(float x, float y)
    {
        draw_offset_x = x;
        draw_offset_y = y;
    }
};

typedef char BackgroundBase_tile_texture_handles_offset_must_be_0x04
    [offsetof(BackgroundBase, tile_texture_handles) == 0x04 ? 1 : -1];
typedef char BackgroundBase_tile_sprites_offset_must_be_0x14
    [offsetof(BackgroundBase, tile_sprites) == 0x14 ? 1 : -1];
typedef char BackgroundBase_detail_texture_handles_offset_must_be_0x24
    [offsetof(BackgroundBase, detail_texture_handles) == 0x24 ? 1 : -1];
typedef char BackgroundBase_detail_sprites_offset_must_be_0x34
    [offsetof(BackgroundBase, detail_sprites) == 0x34 ? 1 : -1];
typedef char BackgroundBase_draw_offset_x_offset_must_be_0x44
    [offsetof(BackgroundBase, draw_offset_x) == 0x44 ? 1 : -1];
typedef char
    BackgroundBase_color_offsets[offsetof(BackgroundBase, fade_alpha) == 0x4c &&
                                         offsetof(BackgroundBase, rgb_adjust_red) == 0x50 &&
                                         offsetof(BackgroundBase, rgb_adjust_green) == 0x54 &&
                                         offsetof(BackgroundBase, rgb_adjust_blue) == 0x58
                                     ? 1
                                     : -1];
typedef char BackgroundBase_fade_state_offset_must_be_0x5c
    [offsetof(BackgroundBase, fade_state) == 0x5c ? 1 : -1];
typedef char BackgroundBase_fade_alpha_delta_offset_must_be_0x60
    [offsetof(BackgroundBase, fade_alpha_delta) == 0x60 ? 1 : -1];
typedef char BackgroundBase_size_must_be_0x64[sizeof(BackgroundBase) == 0x64 ? 1 : -1];

} // namespace th105
