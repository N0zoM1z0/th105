#include "AnimationRenderVirtuals.hpp"

namespace th105 {

void AnimationRenderObjectView::render_group_callback(signed char group)
{
    if (group != render_group_33c)
        return;

    if (aux_sprite) {
        aux_sprite->render_auxiliary();
        if (secondary_renderer_338)
            secondary_renderer_338->render_secondary();
        AnimationRenderObjectView::render_main();
        aux_sprite->finish_render_pass();
        return;
    }

    if (secondary_renderer_338)
        secondary_renderer_338->render_secondary();
    AnimationRenderObjectView::render_main();
}

} // namespace th105
