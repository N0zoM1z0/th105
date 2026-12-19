#include "BattleRenderHelpers.hpp"
#include "battle/animation/EffectSprite.hpp"

#include <list>

namespace th105 {

void BattleCamera::apply_to_sprite(CSpriteEx *sprite)
{
    sprite->translate(offset_x, offset_y, 0.0f);
    sprite->scale_x(scale);
    sprite->scale_y(scale);
}

void BattleObjectManagerRenderView::dispatch_render_sprite(CSpriteEx *sprite)
{
    std::list<BackgroundBase *> &renderers =
        *reinterpret_cast<std::list<BackgroundBase *> *>(
            reinterpret_cast<unsigned char *>(this) + 0x28);
    if (!renderers.empty())
        renderers.back()->render_sprite(sprite);
}

} // namespace th105
