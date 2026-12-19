#include "BattleCamera.hpp"
#include "battle/animation/EffectSprite.hpp"

namespace th105 {

void BattleCamera::place_background_sprite(
    CSpriteEx *sprite,
    float x_parallax,
    float y_parallax)
{
    float y = 420.0 / scale - (shake_y + center_y) * y_parallax;
    float x = (640.0 - (shake_x + center_x)) * x_parallax + 320.0 / scale;
    sprite->translate(x, y, 0.0f);
    sprite->scale_x(scale);
    sprite->scale_y(scale);
}

void BattleCamera::start_shake(float amplitude)
{
    shake_amplitude = amplitude;
}

} // namespace th105
