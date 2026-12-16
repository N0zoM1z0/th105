#include "AnimationSpriteFrame.hpp"
#include "SpriteTextureSetup.hpp"

namespace th105 {

void AnimationSpriteFrameView::apply_current_frame()
{
    int texture_height = static_cast<short>(frame_150->texture_height_bits_12);
    int texture_width = static_cast<short>(frame_150->texture_width_bits_10);
    int texture_y = static_cast<short>(frame_150->texture_y_bits_0e);
    int texture_x = static_cast<short>(frame_150->texture_x_bits_0c);
    unsigned texture = texture_handles_130->at(static_cast<short>(frame_150->texture_index_bits_0a));
    CSpriteEx *sprite = &sprite_004.sprite_000;
    sprite->set_texture_options(
        texture, texture_x, texture_y, texture_width, texture_height, 0, 0);
    sprite->reset_transform();

    switch (static_cast<signed char>(frame_150->tag_14)) {
    case 0:
        sprite->scale_x(2.0f);
        sprite->scale_y(2.0f);
        break;

    case 2: {
        FrameData *frame = frame_150;
        sprite->scale_xyz_pivots(
            frame->optional_mode_payload_18->shared_scale_08,
            frame->optional_mode_payload_18->shared_scale_0c,
            frame->optional_mode_payload_18->shared_scale_10,
            static_cast<short>(frame_150->pivot_x_bits_04),
            static_cast<short>(frame_150->pivot_y_bits_06), 0.0f);
        sprite->rotate_xyz(
            frame->optional_mode_payload_18->scale_14,
            frame->optional_mode_payload_18->scale_18,
            frame->optional_mode_payload_18->scale_1c,
            static_cast<short>(frame_150->pivot_x_bits_04),
            static_cast<short>(frame_150->pivot_y_bits_06), 0.0f);
        break;
    }
    }

    sprite->commit_transform();
}

} // namespace th105
