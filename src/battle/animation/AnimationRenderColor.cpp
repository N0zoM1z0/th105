#include "AnimationRenderVirtuals.hpp"
#include "AttackObject.hpp"

using namespace th105;

void AnimationObject::render_color_mode()
{
    switch (color_mode) {
    case ColorModeNormal:
        sprite.finalize_render();
        return;
    case ColorModeGrayscale:
        sprite.render_luma(
            0.299f, 0.587f, 0.114f);
        return;
    case ColorModeTintWithAlpha:
        sprite.render_alpha_rgb(
            tint_alpha / 255.0,
            tint_red / 255.0,
            tint_green / 255.0,
            tint_blue / 255.0);
        return;
    case ColorModeTint:
        sprite.render_rgb(
            tint_red / 255.0,
            tint_green / 255.0,
            tint_blue / 255.0);
        return;
    case ColorModeGrayscaleTintWithAlpha:
        sprite.render_luma_alpha(
            0.299f, 0.587f, 0.114f,
            tint_alpha / 255.0,
            tint_red / 255.0,
            tint_green / 255.0,
            tint_blue / 255.0);
        return;
    default:
        return;
    }
}
