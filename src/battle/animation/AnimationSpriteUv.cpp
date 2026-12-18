#include "AnimationRenderVirtuals.hpp"

namespace th105 {

void AnimationRenderObjectView::set_sprite_uv_size(float width, float height)
{
    sprite_state.sprite.set_uv_size(width, height);
}

} // namespace th105
