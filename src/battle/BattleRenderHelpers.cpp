#include "BattleRenderHelpers.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"

#include <list>

namespace th105 {

void BattleCamera::apply_to_sprite(CSpriteEx *sprite)
{
    sprite->translate(offset_x, offset_y, 0.0f);
    sprite->scale_x(scale);
    sprite->scale_y(scale);
}

// 0x00466AB0: hand the sprite to the topmost background renderer.
void BattleObjectManager::apply_stage_projection(CSpriteEx *sprite)
{
    if (!active_backgrounds.empty())
        active_backgrounds.back()->apply_stage_projection(sprite);
}

} // namespace th105
