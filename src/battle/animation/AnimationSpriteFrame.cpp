#include "AttackObject.hpp"
#include "battle/animation/EffectSprite.hpp"

using namespace th105;

void AnimationObject::apply_current_frame()
{
    int texture_height = static_cast<short>(render_frame->texture_height_bits);
    int texture_width = static_cast<short>(render_frame->texture_width_bits);
    int texture_y = static_cast<short>(render_frame->texture_y_bits);
    int texture_x = static_cast<short>(render_frame->texture_x_bits);
    DesignTextureHandle texture = texture_handles->at(static_cast<short>(render_frame->texture_index_bits));
    CSpriteEx *frame_sprite = &sprite;
    frame_sprite->set_texture_options(
        texture, texture_x, texture_y, texture_width, texture_height, 0, 0);
    frame_sprite->reset_transform();

    switch (static_cast<signed char>(render_frame->render_style)) {
    case PAT_FRAME_DOUBLE_SCALE:
        frame_sprite->scale_x(2.0f);
        frame_sprite->scale_y(2.0f);
        break;

    case PAT_FRAME_CUSTOM_RENDER: {
        FrameData *frame = render_frame;
        frame_sprite->scale_xyz_pivots(
            frame->render_options->scale_x,
            frame->render_options->scale_y,
            frame->render_options->scale_z,
            static_cast<short>(render_frame->pivot_x_bits),
            static_cast<short>(render_frame->pivot_y_bits), 0.0f);
        frame_sprite->rotate_xyz(
            frame->render_options->rotation_x,
            frame->render_options->rotation_y,
            frame->render_options->rotation_z,
            static_cast<short>(render_frame->pivot_x_bits),
            static_cast<short>(render_frame->pivot_y_bits), 0.0f);
        break;
    }
    }

    frame_sprite->commit_transform();
}
