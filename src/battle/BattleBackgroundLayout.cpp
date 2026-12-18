#include "BattleBackgroundLayout.hpp"
#include "battle/animation/EffectSprite.hpp"

namespace th105 {

void BattleBackgroundLayoutView::place_sprite(
    CSpriteEx *sprite,
    float x_scale,
    float y_scale)
{
    float y = 420.0 / scale_14 - (bottom + top) * y_scale;
    float x = (640.0 - (right + left)) * x_scale + 320.0 / scale_14;
    sprite->translate(x, y, 0.0f);
    sprite->scale_x(scale_14);
    sprite->scale_y(scale_14);
}

void BattleBackgroundLayoutView::set_runtime_scalar(float value)
{
    runtime_scalar = value;
}

} // namespace th105
