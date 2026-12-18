#include "AnimationRenderVirtuals.hpp"
#include "AttackObject.hpp"

using namespace th105;

void AnimationObject::render_color_mode()
{
    switch (color_mode) {
    case 0:
        sprite.finalize_render();
        return;
    case 1:
        reinterpret_cast<SpriteRenderEffectView *>(&sprite)->render_luma(
            0.299f, 0.587f, 0.114f);
        return;
    case 3:
        reinterpret_cast<SpriteRenderEffectView *>(&sprite)->render_alpha_rgb(
            static_cast<float>(static_cast<double>(tint_alpha) / 255.0),
            static_cast<float>(static_cast<double>(tint_red) / 255.0),
            static_cast<float>(static_cast<double>(tint_green) / 255.0),
            static_cast<float>(static_cast<double>(tint_blue) / 255.0));
        return;
    case 4:
        reinterpret_cast<SpriteRenderEffectView *>(&sprite)->render_rgb(
            static_cast<float>(static_cast<double>(tint_red) / 255.0),
            static_cast<float>(static_cast<double>(tint_green) / 255.0),
            static_cast<float>(static_cast<double>(tint_blue) / 255.0));
        return;
    case 5:
        reinterpret_cast<SpriteRenderEffectView *>(&sprite)->render_luma_alpha(
            0.299f, 0.587f, 0.114f,
            static_cast<float>(static_cast<double>(tint_alpha) / 255.0),
            static_cast<float>(static_cast<double>(tint_red) / 255.0),
            static_cast<float>(static_cast<double>(tint_green) / 255.0),
            static_cast<float>(static_cast<double>(tint_blue) / 255.0));
        return;
    default:
        return;
    }
}
